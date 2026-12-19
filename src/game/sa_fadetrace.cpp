// [sa] Foliage fade / streaming trace (issue #58). See sa_fadetrace.h.
//
// SA_FADETRACE=<file> turns it on (nothing hooked when unset). Lines (one per event, whitespace separated):
//  F <fr> t=<ms> cpos=... r=... f=... u=... pl=... pv=... cfov=.. f110=.. f114=.. f170=.. dfov=.. lod=.. gen=.. lsc=.. far=.. tfar=..
//          mem=<used>/<avail> vis=<n>/<n> act=<i> mode=<m> f88=<b> f90=<b>   one per game frame (after CCamera::Process)
//  A <fr> t=<ms> id=<id> pres=<0|1> a=<prev>-><new> st=<prev>-><new> refs=<n> mi=<hex> | <state>
//  E <fr> id=<id> ent=<hex> pos=x,y,z d=<dist> cam=... rel=<right,forward,up of the entity from the camera>
//  M <fr> id=<id> ra=<hex> | <state>
//  Q <fr> id=<id> flags=<n> ra=<hex> st=<before>-><after> | <state>
//  L <fr> ra=<hex> pos=x,y,z | <state>
//  B <fr> ra=<hex> area=<n> | <state>
//  S <fr> size=<n> ra=<hex> | <state>
//  R <fr> flags=<n> ra=<hex> ret=<n> | <state>
//  D <fr> size=<n> ra=<hex> | <state>
#include "game/sa_fadetrace.h"
#include "game/sa_addr.h"
#include "game/sa_guest.h"
#include "game/sa_hook.h"
#include "game/sa_wideids.h"
#include "util/env.h"

#include "runtime/ps2_control.h"
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

namespace gtasa::fadetrace
{
    namespace
    {
        using ::gtasa::addr::kCameraMatrix;
        using ::gtasa::addr::kFnLoadScene;
        using ::gtasa::addr::kFnRemoveBuildingsNotInArea;
        using ::gtasa::addr::kFnRemoveModel;
        using ::gtasa::addr::kFnRequestModel;
        using ::gtasa::addr::kLodDistMult;
        using ::gtasa::addr::kNumVisible;
        using ::gtasa::addr::kNumVisibleLods;
        using ::gtasa::addr::kPlayersPed;
        using ::gtasa::addr::kTheCamera;
        using ::gtasa::addr::worldrender::display::kDrawFov;
        using ::gtasa::addr::worldrender::drawdist::kFnDeleteBehindCamera;
        using ::gtasa::addr::worldrender::drawdist::kFnMakeSpaceFor;
        using ::gtasa::addr::worldrender::drawdist::kFnRemoveLeastUsed;
        using ::gtasa::addr::worldrender::drawdist::kLodDistScale;
        using ::gtasa::addr::worldrender::drawdist::kMemAvailable;
        using ::gtasa::addr::worldrender::drawdist::kMemUsed;
        using ::gtasa::addr::kFarClipPlane;
        using ::gtasa::addr::kGp;
        using ::gtasa::addr::worldrender::world::kTimeCycleFarClip;
        using ::gtasa::wideids::kModelInfoPtrs;
        using ::gtasa::wideids::kStreamingInfo;

        constexpr int kFirst = 615, kLast = 906, kCount = kLast - kFirst + 1;

        uint8_t *g_ram = nullptr;
        FILE *g_file = nullptr;
        std::atomic<uint64_t> g_frame{0};
        std::chrono::steady_clock::time_point g_t0{};
        uint64_t msNow()
        {
            return static_cast<uint64_t>(
                std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - g_t0).count());
        }
        PS2Runtime::RecompiledFunction g_origCam = nullptr, g_origReq = nullptr, g_origRem = nullptr, g_origLoadScene = nullptr,
            g_origRemBld = nullptr, g_origMakeSpace = nullptr, g_origRemLru = nullptr, g_origDelBehind = nullptr;

        uint8_t g_prevPresent[kCount], g_prevAlpha[kCount], g_prevState[kCount];
        uint16_t g_prevRefs[kCount];
        bool g_baseline = false;

        bool rdok(uint32_t a, uint32_t n) { return g_ram && sa_guest::inRam(a, n); }
        uint32_t rd32m(uint32_t a) { return sa_guest::rd32Masked(g_ram, a); }
        float rdfm(uint32_t a)
        {
            const uint32_t b = rd32m(a);
            float f;
            std::memcpy(&f, &b, 4);
            return f;
        }
        uint32_t rd8m(uint32_t a)
        {
            a &= 0x1FFFFFFFu;
            return rdok(a, 1) ? g_ram[a] : 0u;
        }
        uint32_t rd16m(uint32_t a)
        {
            uint16_t v = 0;
            a &= 0x1FFFFFFFu;
            if (rdok(a, 2))
                std::memcpy(&v, g_ram + a, 2);
            return v;
        }

        struct St
        {
            float cx, cy, cz, rx, ry, rz, fx, fy, fz, ux, uy, uz;
            float px, py, pz, vx, vy, vz;
            float camFov, f110, f114, f170, cdrawFov, lodMult, genMult, lodScale, farClip, tcycFar;
            uint32_t memUsed, memAvail, vis, visLods;
            int active, mode;
            uint32_t f88, f90;
        };

        St readSt()
        {
            St s{};
            const uint32_t cm = kCameraMatrix;
            s.rx = rdfm(cm + 0x00); s.ry = rdfm(cm + 0x04); s.rz = rdfm(cm + 0x08);
            s.fx = rdfm(cm + 0x10); s.fy = rdfm(cm + 0x14); s.fz = rdfm(cm + 0x18);
            s.ux = rdfm(cm + 0x20); s.uy = rdfm(cm + 0x24); s.uz = rdfm(cm + 0x28);
            s.cx = rdfm(cm + 0x30); s.cy = rdfm(cm + 0x34); s.cz = rdfm(cm + 0x38);
            const uint32_t a = rd8m(kTheCamera + 0x59u);
            s.active = a <= 2u ? static_cast<int>(a) : 0;
            const uint32_t cam = kTheCamera + 0x174u + 0x238u * static_cast<uint32_t>(s.active);
            s.mode = static_cast<int16_t>(rd16m(cam + 0x0Cu));
            s.camFov = rdfm(cam + 0xB4u);
            s.f110 = rdfm(kTheCamera + 0x110u);
            s.f114 = rdfm(kTheCamera + 0x114u);
            s.f170 = rdfm(kTheCamera + 0x170u);
            s.cdrawFov = rdfm(kDrawFov);
            s.lodMult = rdfm(kLodDistMult);
            s.genMult = rdfm(kTheCamera + 0xF4u);
            s.lodScale = rdfm(kLodDistScale);
            s.farClip = rdfm(kFarClipPlane);
            s.tcycFar = rdfm(kTimeCycleFarClip);
            s.memUsed = rd32m(kMemUsed);
            s.memAvail = rd32m(kMemAvailable);
            s.vis = rd32m(kNumVisible);
            s.visLods = rd32m(kNumVisibleLods);
            s.f88 = rd8m(kGp + 0xF88u);
            s.f90 = rd8m(kGp + 0xF90u);
            const uint32_t ped = rd32m(kPlayersPed) & 0x1FFFFFFFu;
            uint32_t ent = ped;
            if (ped && rdok(ped, 0x600))
            {
                if (rd32m(ped + 0x4A4u) & 0x100u)
                {
                    const uint32_t veh = rd32m(ped + 0x5CCu) & 0x1FFFFFFFu;
                    if (veh && rdok(veh, 0x100))
                        ent = veh;
                }
            }
            if (ent && rdok(ent, 0x60))
            {
                const uint32_t mat = rd32m(ent + 0x14u) & 0x1FFFFFFFu;
                const bool hasMat = mat && rdok(mat, 0x40);
                for (int i = 0; i < 3; ++i)
                {
                    float *pp = i == 0 ? &s.px : i == 1 ? &s.py : &s.pz;
                    *pp = hasMat ? rdfm(mat + 0x30u + 4u * static_cast<uint32_t>(i)) : rdfm(ent + 4u + 4u * static_cast<uint32_t>(i));
                    float *vv = i == 0 ? &s.vx : i == 1 ? &s.vy : &s.vz;
                    *vv = rdfm(ent + 0x44u + 4u * static_cast<uint32_t>(i));
                }
            }
            return s;
        }

        void fmtSt(char *b, size_t n, const St &s)
        {
            std::snprintf(b, n,
                          "c=%.1f,%.1f,%.1f cfov=%.2f tc=%.2f/%.2f/%.2f dfov=%.2f lod=%.3f lsc=%.3f far=%.1f mem=%.2f/%.2f "
                          "vis=%u/%u act=%d mode=%d f88=%u f90=%u pl=%.1f,%.1f,%.1f",
                          s.cx, s.cy, s.cz, s.camFov, s.f110, s.f114, s.f170, s.cdrawFov, s.lodMult, s.lodScale, s.farClip,
                          s.memUsed / 1048576.0, s.memAvail / 1048576.0, s.vis, s.visLods, s.active, s.mode, s.f88, s.f90, s.px, s.py, s.pz);
        }

        void logState(const char *line)
        {
            if (!g_file)
                return;
            char sb[512];
            const St s = readSt();
            fmtSt(sb, sizeof(sb), s);
            std::fprintf(g_file, "%s | %s\n", line, sb);
        }

        template <typename... Args>
        void logFadeEvent(const char *fmt, Args... args)
        {
            if (!g_file)
                return;
            char line[192];
            std::snprintf(line, sizeof(line), fmt, args...);
            logState(line);
        }

        template <typename Fn, typename... Args>
        void tracedCall(Fn orig, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, const char *fmt, Args... args)
        {
            const uint32_t ra = GPR_U32(ctx, 31);
            const uint64_t fr = g_frame.load();
            const uint64_t t = msNow();
            orig(rdram, ctx, runtime);
            logFadeEvent(fmt, static_cast<unsigned long long>(fr), static_cast<unsigned long long>(t), ra, args...);
        }

        void logEnt(uint32_t id, const St &s, uint64_t fr)
        {
            // buildings (gp+0x830, 0x38), objects (gp+0x834, 0x19C), dummies (gp+0x838, 0x38): elements inline in CPool
            struct PoolDef { uint32_t gpOff, stride; const char *tag; };
            static const PoolDef defs[3] = {{0x830u, 0x38u, "b"}, {0x834u, 0x19Cu, "o"}, {0x838u, 0x38u, "d"}};
            int found = 0;
            for (const PoolDef &pd : defs)
            {
                const uint32_t pool = rd32m(kGp + pd.gpOff) & 0x1FFFFFFFu;
                if (!pool || !rdok(pool, 12))
                    continue;
                const uint32_t objs = rd32m(pool) & 0x1FFFFFFFu;
                const uint32_t flags = rd32m(pool + 4u) & 0x1FFFFFFFu;
                const uint32_t size = std::min<uint32_t>(rd32m(pool + 8u), 60000u);
                if (!objs || !flags || !rdok(objs, pd.stride) || !rdok(flags, 1))
                    continue;
                for (uint32_t i = 0; i < size && found < 4; ++i)
                {
                    if (!rdok(flags + i, 1) || (g_ram[flags + i] & 0x80u))
                        continue;
                    const uint32_t ent = objs + pd.stride * i;
                    if (!rdok(ent, 0x40))
                        continue;
                    if (static_cast<int16_t>(rd16m(ent + 0x22u)) != static_cast<int16_t>(id))
                        continue;
                    const uint32_t mat = rd32m(ent + 0x14u) & 0x1FFFFFFFu;
                    const bool hasMat = mat && rdok(mat, 0x40);
                    const float ex = hasMat ? rdfm(mat + 0x30u) : rdfm(ent + 4u);
                    const float ey = hasMat ? rdfm(mat + 0x34u) : rdfm(ent + 8u);
                    const float ez = hasMat ? rdfm(mat + 0x38u) : rdfm(ent + 12u);
                    const float dx = ex - s.cx, dy = ey - s.cy, dz = ez - s.cz;
                    const float d = std::sqrt(dx * dx + dy * dy + dz * dz);
                    const float sx = dx * s.rx + dy * s.ry + dz * s.rz; // right
                    const float sy = dx * s.fx + dy * s.fy + dz * s.fz; // forward (depth)
                    const float sz = dx * s.ux + dy * s.uy + dz * s.uz; // up
                    std::fprintf(g_file, "E %llu id=%u p=%s ent=%08x pos=%.1f,%.1f,%.1f d=%.1f cam=(%.1f,%.1f,%.1f) rel=(%.1f,%.1f,%.1f)\n",
                                 static_cast<unsigned long long>(fr), id, pd.tag, ent, ex, ey, ez, d, s.cx, s.cy, s.cz, sx, sy, sz);
                    ++found;
                }
            }
        }

        void scanVeg(uint64_t fr, const St &s)
        {
            char sb[512];
            if (!g_baseline)
            {
                fmtSt(sb, sizeof(sb), s);
                int presentCount = 0, fading = 0;
                for (int i = 0; i < kCount; ++i)
                {
                    const int id = kFirst + i;
                    const uint32_t mi = rd32m(kModelInfoPtrs + 4u * static_cast<uint32_t>(id)) & 0x1FFFFFFFu;
                    const bool present = mi && rdok(mi, 0x20);
                    const uint32_t alpha = present ? rd8m(mi + 0x0Cu) : 0xFFu;
                    const uint32_t st = rd8m(kStreamingInfo + 12u * static_cast<uint32_t>(id) + 6u) & 7u;
                    g_prevPresent[i] = present ? 1 : 0;
                    g_prevAlpha[i] = static_cast<uint8_t>(alpha);
                    g_prevState[i] = static_cast<uint8_t>(st);
                    g_prevRefs[i] = present ? static_cast<uint16_t>(rd16m(mi + 8u)) : 0u;
                    if (present)
                        ++presentCount;
                    if (present && alpha != 0xFFu)
                        ++fading;
                }
                g_baseline = true;
                std::fprintf(g_file, "I %llu t=%llu veg_present=%d fading=%d | %s\n", static_cast<unsigned long long>(fr), static_cast<unsigned long long>(msNow()), presentCount, fading, sb);
                return;
            }
            for (int i = 0; i < kCount; ++i)
            {
                const int id = kFirst + i;
                const uint32_t mi = rd32m(kModelInfoPtrs + 4u * static_cast<uint32_t>(id)) & 0x1FFFFFFFu;
                const bool present = mi && rdok(mi, 0x20);
                const uint32_t alpha = present ? rd8m(mi + 0x0Cu) : 0xFFu;
                const uint32_t st = rd8m(kStreamingInfo + 12u * static_cast<uint32_t>(id) + 6u) & 7u;
                const uint32_t refs = present ? rd16m(mi + 8u) : 0u;
                const bool changed = (present ? 1 : 0) != g_prevPresent[i] || alpha != g_prevAlpha[i] || st != g_prevState[i];
                if (changed && g_file)
                {
                    fmtSt(sb, sizeof(sb), s);
                    std::fprintf(g_file, "A %llu t=%llu id=%d pres=%u->%u a=%u->%u st=%u->%u refs=%u->%u mi=%08x | %s\n",
                                 static_cast<unsigned long long>(fr), static_cast<unsigned long long>(msNow()), id, g_prevPresent[i], present ? 1u : 0u, g_prevAlpha[i], alpha,
                                 g_prevState[i], st, g_prevRefs[i], refs, mi, sb);
                    if (present || g_prevPresent[i])
                        logEnt(static_cast<uint32_t>(id), s, fr);
                }
                g_prevPresent[i] = present ? 1 : 0;
                g_prevAlpha[i] = static_cast<uint8_t>(alpha);
                g_prevState[i] = static_cast<uint8_t>(st);
                g_prevRefs[i] = static_cast<uint16_t>(refs);
            }
        }

        PS2_GUEST_CC void fadeCameraProcessHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            g_origCam(rdram, ctx, runtime);
            if (g_checkpointUnwind || !g_file)
                return;
            const uint64_t fr = g_frame.load() + 1;
            g_frame.store(fr);
            const St s = readSt();
            {
                std::fprintf(g_file,
                             "F %llu t=%llu cpos=%.2f,%.2f,%.2f r=%.4f,%.4f,%.4f f=%.4f,%.4f,%.4f u=%.4f,%.4f,%.4f pl=%.2f,%.2f,%.2f pv=%.2f,%.2f,%.2f "
                             "cfov=%.2f f110=%.2f f114=%.2f f170=%.2f dfov=%.2f lod=%.3f gen=%.3f lsc=%.3f far=%.1f tfar=%.1f "
                             "mem=%u/%u vis=%u/%u act=%d mode=%d f88=%u f90=%u\n",
                             static_cast<unsigned long long>(fr), static_cast<unsigned long long>(msNow()), s.cx, s.cy, s.cz, s.rx, s.ry, s.rz, s.fx, s.fy, s.fz, s.ux, s.uy, s.uz, s.px,
                             s.py, s.pz, s.vx, s.vy, s.vz, s.camFov, s.f110, s.f114, s.f170, s.cdrawFov, s.lodMult, s.genMult, s.lodScale,
                             s.farClip, s.tcycFar, s.memUsed, s.memAvail, s.vis, s.visLods, s.active, s.mode, s.f88, s.f90);
            }
            scanVeg(fr, s);
            if ((fr & 15u) == 0u)
                std::fflush(g_file);
        }

        PS2_GUEST_CC void fadeRemoveModelHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t id = GPR_U32(ctx, 4);
            const uint32_t ra = GPR_U32(ctx, 31);
            const uint64_t fr = g_frame.load();
            const bool veg = id >= static_cast<uint32_t>(kFirst) && id <= static_cast<uint32_t>(kLast);
            uint32_t stBefore = 0, alphaBefore = 0;
            if (veg)
            {
                stBefore = rd8m(kStreamingInfo + 12u * id + 6u) & 7u;
                const uint32_t mi = rd32m(kModelInfoPtrs + 4u * id) & 0x1FFFFFFFu;
                alphaBefore = (mi && rdok(mi, 0x20)) ? rd8m(mi + 0x0Cu) : 0xFFu;
            }
            g_origRem(rdram, ctx, runtime);
            if (veg)
                logFadeEvent("M %llu t=%llu id=%u ra=%08x st=%u a=%u", static_cast<unsigned long long>(fr),
                        static_cast<unsigned long long>(msNow()), id, ra, stBefore, alphaBefore);
        }

        PS2_GUEST_CC void fadeRequestModelHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t id = GPR_U32(ctx, 4);
            const uint32_t flags = GPR_U32(ctx, 5);
            const uint32_t ra = GPR_U32(ctx, 31);
            const uint64_t fr = g_frame.load();
            const bool veg = id >= static_cast<uint32_t>(kFirst) && id <= static_cast<uint32_t>(kLast);
            uint32_t stBefore = 0, stAfter = 0;
            if (veg)
                stBefore = rd8m(kStreamingInfo + 12u * id + 6u) & 7u;
            g_origReq(rdram, ctx, runtime);
            if (veg)
            {
                stAfter = rd8m(kStreamingInfo + 12u * id + 6u) & 7u;
                if (stBefore != stAfter && (stBefore == 0u || stAfter == 0u))
                    logFadeEvent("Q %llu t=%llu id=%u flags=%u ra=%08x st=%u->%u", static_cast<unsigned long long>(fr),
                            static_cast<unsigned long long>(msNow()), id, flags, ra, stBefore, stAfter);
            }
        }

        PS2_GUEST_CC void loadSceneHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t vp = GPR_U32(ctx, 4);
            const float x = rdfm(vp), y = rdfm(vp + 4u), z = rdfm(vp + 8u);
            tracedCall(g_origLoadScene, rdram, ctx, runtime, "L %llu t=%llu ra=%08x pos=%.1f,%.1f,%.1f", x, y, z);
        }

        PS2_GUEST_CC void removeBuildingsHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t area = GPR_U32(ctx, 4);
            tracedCall(g_origRemBld, rdram, ctx, runtime, "B %llu t=%llu ra=%08x area=%u", area);
        }

        PS2_GUEST_CC void fadeMakeSpaceHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t size = GPR_U32(ctx, 4);
            tracedCall(g_origMakeSpace, rdram, ctx, runtime, "S %llu t=%llu ra=%08x size=%u", size);
        }

        PS2_GUEST_CC void fadeRemoveLruHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t flags = GPR_U32(ctx, 4);
            g_origRemLru(rdram, ctx, runtime);
            const uint32_t ret = GPR_U32(ctx, 2) & 0xFFu;
            logFadeEvent("R %llu t=%llu ra=%08x flags=%u ret=%u", static_cast<unsigned long long>(g_frame.load()),
                         static_cast<unsigned long long>(msNow()), GPR_U32(ctx, 31), flags, ret);
        }

        PS2_GUEST_CC void deleteBehindHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            const uint32_t size = GPR_U32(ctx, 4);
            tracedCall(g_origDelBehind, rdram, ctx, runtime, "D %llu t=%llu ra=%08x size=%u", size);
        }

    }

    void install(PS2Runtime &runtime)
    {
        const char *path = sa_env::nonEmpty("SA_FADETRACE");
        if (!path)
            return;
        g_ram = runtime.memory().getRDRAM();
        g_file = std::fopen(path, "w");
        if (!g_file)
        {
            std::fprintf(stderr, "[fadetrace] cannot write %s\n", path);
            return;
        }
        std::setvbuf(g_file, nullptr, _IOFBF, 1 << 20);
        g_t0 = std::chrono::steady_clock::now();
        std::fprintf(stderr, "[fadetrace] writing %s\n", path);
        bool ok = true;
        ok &= sa_hook::replace(runtime, ::gtasa::addr::kFnCameraProcess, &fadeCameraProcessHook, g_origCam, "fadetrace", nullptr);
        ok &= sa_hook::replace(runtime, kFnRequestModel, &fadeRequestModelHook, g_origReq, "fadetrace", nullptr);
        ok &= sa_hook::replace(runtime, kFnRemoveModel, &fadeRemoveModelHook, g_origRem, "fadetrace", nullptr);
        ok &= sa_hook::replace(runtime, kFnLoadScene, &loadSceneHook, g_origLoadScene, "fadetrace", nullptr);
        ok &= sa_hook::replace(runtime, kFnRemoveBuildingsNotInArea, &removeBuildingsHook, g_origRemBld, "fadetrace", nullptr);
        ok &= sa_hook::replace(runtime, kFnMakeSpaceFor, &fadeMakeSpaceHook, g_origMakeSpace, "fadetrace", nullptr);
        ok &= sa_hook::replace(runtime, kFnRemoveLeastUsed, &fadeRemoveLruHook, g_origRemLru, "fadetrace", nullptr);
        ok &= sa_hook::replace(runtime, kFnDeleteBehindCamera, &deleteBehindHook, g_origDelBehind, "fadetrace", nullptr);
        if (!ok)
            std::fprintf(stderr, "[fadetrace] some hooks failed\n");
        ps2control::addCommand("fadetrace", [](const std::string &, ps2control::Reply reply) {
            if (g_file)
                std::fflush(g_file);
            reply(std::string("ok frames=") + std::to_string(g_frame.load()));
        });
    }
}
