# GTA-SA-PS2-RECOMPILED TECHNICAL REFERENCE

> **Project:** gta-sa-ps2-recompiled (Grand Theft Auto: San Andreas, PlayStation 2 version, statically recompiled to native code)
> **Purpose:** The authoritative lookup for externally defined facts this project depends on: the one supported disc image, the build entry points and dependency requirements, the released Linux AppImage and the toolchain it carries, the game runtime's settings and diagnostics, the repository's gates and conventions, this bench, and the upstream repository state.
> **Authority:** Per `.ai/core.md`, consult this file before looking anything up online, and open the record behind any fact before acting on it. A record is authoritative to the extent of its `status` and cited `sources`. When a better or newer source is found online, add or revise a record and notify the user.

This file records what an outside source (a repository document, a tool, an upstream project, or a measurement on this bench) says, plus observations that confirm or refute it. It does not record project history, build results, or discussion; those belong in `core-log.md`. It does not record project design choices unless an external fact forces them.

The schema is inherited from the Tang family's reference format. This project is a C++/Python host recompilation of a PS2 game with no FPGA and no companion firmware: `DISC`, `BUILD`, `PACKAGE`, `RUNTIME`, `REPO`, `HOST` and `UPSTREAM` replace the embedded record kinds.

---

## 1. AI operating rules

```yaml
schema_version: 1

record_kinds:
  - DISC      # the supported PS2 disc image and what the tools read from it
  - BUILD     # build entry points, toolchain and dependency requirements of this tree
  - PACKAGE   # the released Linux AppImage, its AppRun interface and the toolchain it carries
  - RUNTIME   # game binary behaviour, settings, logs and diagnostics observed on this bench
  - REPO      # repository conventions, gates and layout that constrain changes
  - HOST      # this bench: OS, CPU, GPU, driver, session and sandbox restrictions
  - UPSTREAM  # upstream repository state and the contributions filed from this fork

statuses:
  VERIFIED:   "Primary source cited AND confirmed on this project's hardware or tools."
  SOURCED:    "Primary source cited; not yet confirmed on this project's hardware or tools."
  INFERRED:   "Derived from secondary sources, reverse inspection, or consistent observation; no primary source. Flag before relying on it."

rules:
  - "One fact or one tightly coupled fact group per record."
  - "Every record cites at least one source with enough detail to re-check it: repository path plus symbol, file and line, tool version, upstream item number, or measurement on this bench with its core-log entry."
  - "Separate what the source says (statement) from what it means for this project (consequence)."
  - "Diagnostic or implementation limits chosen by this project are never recorded as standard or device limits. A limit this port or this bench imposes is not a limit of the game, the AppImage or the platform."
  - "A record holds what is true now. When a fact changes or proves wrong, edit the record in place: revise statement and consequence, update verified_date and sources, and end verification with 'Revised <date> (core-log entry N): <what changed>'. Git and core-log.md keep the history; this file does not."
  - "Before acting on a record, check that the code paths and symbols it cites still exist; fix the record in the same cycle if they do not."
  - "Never reuse a record_id. When a record is folded into another, or split, move its id to the retired-id table in section 8 with the record that now holds its facts, after checking that every fact still true has been carried across."
  - "An INFERRED record must say how it was inferred, in verification."
  - "A fact that came from measurement on this bench is a source: cite the core-log entry and the tool that produced it."
  - "The disc image and game data never enter the repository (docs/DISC.md, CONTRIBUTING.md); generated*/ code, build output and the cache are never committed."
  - "Do not edit a header under third_party/PS2Recomp/ps2xRuntime/include to fix a host-only build problem: tools/pack_abi_check.py hashes those headers into the released pack interface id (REP-002). Host-only helpers go in ps2xRuntime/host_include."
  - "The .ai folder is RESTRICTED project memory; only the user may change .ai/core.md (core.md). A core-syntax.md audit is required before every commit that changes anything under .ai/ other than core-syntax.md."
  - "Only the aquasock account is pushed to from this fork; the upstream repository batinium/gta-sa-ps2-recompiled is read-only except through pull requests (core.md)."
```

---

## 2. Topic catalog

```yaml
- topic_id: DISC
  name: "The supported disc image"
  description: "Which PS2 disc is accepted, how it is identified, its checksum, and the rules that keep it out of the repository."

- topic_id: BLD
  name: "Building the game"
  description: "Linux toolchain and package requirements, the build entry points, what they produce, and where build output and logs live."

- topic_id: PKG
  name: "The released Linux AppImages"
  description: "The 0.1.2 and v0.1.3-preview1 Linux x64 AppImages, their AppRun interface, the bundled toolchain and sysroot they carry, their bundled FFmpeg, the size_t build defect and the glibc floor."

- topic_id: RUN
  name: "Game runtime and diagnostics"
  description: "Run log format and frame counters, the Look setting defaults, the pipeline warm-up line, and observed behaviour of the game binary on this bench."

- topic_id: REP
  name: "Repository conventions and gates"
  description: "Contribution rules, the pre-merge gate set and the pack interface id that forbids header edits."

- topic_id: HST
  name: "This bench"
  description: "The Linux desktop this project has been built and tested on, and its sandbox restrictions."

- topic_id: UPR
  name: "Upstream repository and filed contributions"
  description: "Repository identities, branch state, and the discussions, issues and pull requests filed from this fork."
```

---

## 3. Active routing

| Question | Read |
|---|---|
| Which disc image is accepted, and how is it checked | `DISC-001` |
| What did `tools/sa_disc.py check` say about this bench's image | `DISC-001` |
| Where should the disc image be stored, and why does a slow disk stall the game | `DISC-002` |
| Which packages and tool versions does the Linux source build need | `BLD-001` |
| Which commands build the launcher and the game, and what do they write where | `BLD-002` |
| What does the AppImage's `AppRun` accept, and where does its data live | `PKG-001` |
| Which toolchain, sysroot and libstdc++ does the 0.1.2 AppImage carry | `PKG-001` |
| Why does `AppRun prepare` with the 0.1.2 AppImage fail on `size_t` in `ps2_vu1.h` | `PKG-002` |
| How was the AppImage build fixed, and why was the header not edited | `PKG-002`, `REP-002` |
| Does the AppImage need FFmpeg installed; which FFmpeg decodes the boot movies | `PKG-003` |
| What happens on a computer with glibc older than 2.35 | `PKG-004` |
| Does the v0.1.3-preview1 test AppImage build and play the game on this PC | `PKG-005` |
| How does a run log mark the frame counter and the movie and display events | `RUN-001` |
| What do the Look settings change, and what are the first-install defaults on a computer | `RUN-002` |
| Why does `[gs-hw] 46 draw pipelines made ahead in ...` show 10 ms or 300 ms | `RUN-003` |
| Why do palms and trees flicker at a distance | `RUN-004` |
| What are the contribution rules and the gate names | `REP-001` |
| Why does editing a runtime header fail the `pack_abi` gate | `REP-002`, `PKG-002` |
| Which OS, GPU and driver is this bench, and why can FUSE not be used | `HST-001` |
| What repository state and filed issues/PRs does the fork have | `UPR-001` |

---

## 4. Fast lookup index

One line per live record, in the order of section 5. Retired ids are in section 8.

```yaml
DISC-001: "The only supported disc is Grand Theft Auto: San Andreas, PS2, USA v1.03 (SLUS_20946): SYSTEM.CNF names cdrom0:\\SLUS_20946;1 and the ELF SHA-1 must be f5f1965481d93dc1ff9d25a09ccc3fab0bede3bf; a plain ISO of about 4.5 GB; tools/sa_disc.py check verifies it"
DISC-002: "The game reads the ISO while it plays (CDSTREAM.IRX, IOPAUDIO.IRX -> ps2_iop_host.cpp readDiscSectors -> IsoImage::readBytes, a memcpy from an mmap(MAP_SHARED) of the file, src/disc/iso_image.cpp); an uncached page is a synchronous read on the game thread, so keep the ISO on a local SSD: on a sleeping USB HDD 12 stalls of 456-661 ms game_ms in 10 min, on an NVMe 0 in 7 min"
BLD-001: "The Linux source build needs clang 19+ with lld, CMake, Ninja, git, Python 3, glslangValidator, wayland-protocols >= 1.32 and the SDL3 dependencies, plus Vulkan/FreeType/fontconfig headers for the launcher; tools/build.py --check-deps prints the missing packages and the apt/dnf/pacman command"
BLD-002: "tools/build.py --launcher builds GTASALauncher; tools/build.py --recompile <iso> recompiles from the disc into generated-sa/ and builds build/sa (ThinLTO + shipped profile) with iso= written to build/sa.ini; run logs are build/logs/game-<date>.log (5 kept, 8 MB each)"
PKG-001: "The 0.1.2 Linux x64 AppImage is 176,204,280 bytes (sha256 c37692d0...c982): AppRun offers launcher, prepare|play, --check-deps, doctor, --tool NAME ARGS, --version; it bundles clang 20.1.8, CMake 4.4.5, Ninja 1.13.2, Python 3.12.16 and an Ubuntu 22.04 sysroot (glibc 2.35, libstdc++ 12.3.0); data home is ~/.local/share/gta-sa-recompiled with the source copied to <home>/source"
PKG-002: "The 0.1.2 x64 AppImage as released stops at 609/1353 with ps2_vu1.h:332: error: unknown type name 'size_t' (bundled clang 20.1.8 + libstdc++ 12); upstream fixed it in eaac995 (included in 526a24b) by adding a global Linux C++ -include cstddef in CMakeLists.txt, and PR #54's targeted extension of the earlier SA_VU1_SOURCES block to _sa_fast_sources and ps2_vu1_fast.cpp was closed as superseded; the header itself must not change (pack ABI)"
PKG-003: "With the bundled toolchain (AppImage) tools/toolchain.py sets SA_FFMPEG=bundled and ps2xRuntime/CMakeLists.txt builds FFmpeg 7.1.2 from deps/ffmpeg-7.1.2.tar.xz static (MPEG-2 decoder + parser + swscale, libavcodec 61); the AppImage-built sa links only libm, libstdc++, libgcc_s and libc, and the boot movies decode through it with SA_SKIP_MOVIES=0"
PKG-004: "The 0.1.2 AppImage as released had no glibc check: on Ubuntu 20.04.5 (glibc 2.31) --version copied the source and exited 0, --check-deps and doctor falsely reported the bundled clang usable (it needs GLIBC_2.34), and prepare wrote 271 MB before failing in CMake; PR #59 (branch fix/appimage-glibc-check, d1c7d0d), merged upstream as b9dbc1c on 2026-12-19, makes AppRun check getconf GNU_LIBC_VERSION (fallback ldd --version) and refuse glibc below 2.35 or unknown before writing the data home, and the v0.1.3-preview1 image carries that check"
PKG-005: "v0.1.3-preview1 Linux x64 AppImage (tag 4de4253, 176,396,792 bytes, sha256 05f58a43...851e) fixes #52's size_t build failure and #60's liburing issue; on this bench AppRun prepare built sa from the NVMe disc in 1356 steps / 4m43s and the operator played two sessions with saves and clean exits (pass)"
RUN-001: "A run writes game-<YYYYMMDD-HHMMSS>.log (5 kept, 8 MB each) under logs/ next to sa.ini; header holds build id, non-default settings, SA_/PS2X_ environment and GPU; lines are <seconds> [tag]; [sa-heap] trace f<N> every 30 s gives the frame counter N; [MPEG] movie start/end, [present] window, [platform] full screen, [settings] Alt+Enter, [exit] settings menu mark their events"
RUN-002: "The Look settings are in src/settings/look.cpp: PS2 sets lod/view/foliage/light 100, aniso 0, MSAA off, motion blur/heat haze/glow/film grain on, distant lights off; PC-like sets lod/view 125, light 300, aniso 8 on a computer (2 on a phone), MSAA 4 only with a separate card; a new computer install starts at the PC-like distances (125%)"
RUN-003: "gs_hw.cpp warmPipelines creates the 46 draw pipelines in the first frames unless PS2X_HW_WARM_PIPELINES=0 and logs '[gs-hw] 46 draw pipelines made ahead in <ms>'; on this bench warm source builds took 10.4-11.8 ms (first ever 280.2 ms) while the AppImage build took 301.8 ms at 108.8 s with a cold driver cache; the link to the observed post-intro stutter is not established"
RUN-004: "Upstream issue #58 reports trees flickering; reproduced on this bench at 100% detail/view, 75% or 100% foliage: the game's own IsOnScreen (0x231500) flips visible/invisible for vegetation when the collision sphere crosses a side plane (never far; IsOccluded 0; SA_EE_VERIFY 0 differed); the flicker persists with SA_HORPLUS=0 and with the foliage wrapper inactive; in the issue video a palm vanishes in one frame and reappears as a 12-15 frame alpha fade-in from reload, like the PS2 reference clip fades in but unlike it the model is unloaded mid-view; in the trainer free camera (fixed FOV 70, camera vectors replaced after CCam::Process) the user cannot reproduce the flicker and the trees fade correctly; cause still open; revised 2026-12-19 (core-log entry 17): the transparent-list fade runs in 0x2922B0 with alpha = clamp((20 + min(dd*lod, far) - d)/band, 0, 1), where dd is the model draw distance (150 palms), lod the camera LOD multiplier and d the alpha-list node distance; SA_FADETRACE hooks on 0x292170/0x271130/0x2922B0 show each palm inserted with the foliage wrapper's scaled distance D/(lod*0.75) from 0x271d44 until 150, then with the true distance D from 0x27295c (palm 00f6ed18 150.19 -> 112.35 at frame 2339; 00f6edc0 150.14 -> 96.75 at 2602-2603 with computed alpha jumping 0.00 -> 1.00 at lod 0.862), so the fade is smooth at FOV 70 / lod 1 (150 matches dd*lod) and pops to solid while accelerating as FOV rises to 81 and lod falls; revised 2026-12-19 (core-log entry 18): fixed in src/game/sa_foliage.cpp with alphaDrawHook on kFnAlphaDraw (0x2922B0) pinning kLodDistMult to 1.0 for vegetation the foliage wrapper owns, the value setupHook used; traced fixed runs showed zero alpha drops above 0.3 across all vegetation (flips at alpha 0.93-1.00 before and 1.00 after), the reverted build reproduced 12 one-frame 0.29-1.00 pops in the same scripted drive, and the operator recorded the resolved and unresolved runs in OBS; at foliage distance settings above 100 percent the raw solid-path node distance vs dd*lod remains an open related case"
REP-001: "CONTRIBUTING.md and docs/AI_CONTRIBUTING.md: no game data in the repo, one small task per pull request, run sh tools/hooks/pre-merge-gates.sh (15 commit gates since upstream c5feb1e: duplicates, shared_code, parked, platform_rules, docs, offline_setup, features, i18n, old_python, env_switches, shaders, privacy_hosts, pack_abi, tool_key_texts, package_paths), say what was run and skipped and that an AI was used; maintainer re-tests in a private copy; GPL-3.0"
REP-002: "tools/pack_abi_check.py hashes every file under third_party/PS2Recomp/ps2xRuntime/include plus src/android/pack_abi.h into a 16-hex interface id; since upstream c5feb1e RELEASED_ABI is ddefcad556494216 (not released yet; the 0.1.0-0.1.2 packs are c91e44be5dd8e24e) and the gate fails when the computed id differs; host-only helpers go in ps2xRuntime/host_include"
HST-001: "This bench: Ubuntu 26.04.1 LTS, kernel 7.0.0-48-generic, X11, glibc 2.43, Core i7-14700F (28 CPUs), 31 GB RAM, RTX 4070 SUPER 12 GB, NVIDIA 595.112.07, Vulkan 1.4.329, 1920x1080 60 Hz; distro clang 21.1.8, CMake 4.2.3, Ninja 1.13.2, Python 3.14.4, system FFmpeg 8.0.1; FUSE mounts and sudo are blocked, so AppImage runs use --appimage-extract-and-run"
UPR-001: "Upstream batinium/gta-sa-ps2-recompiled main is at c5feb1e (VERSION 0.1.3, no 0.1.3 release published; newest release is v0.1.3-preview1) with the issue #58 fade fix in 05a74e3; fork aquasock/gta-sa-ps2-recompiled main 7edd84e merges c5feb1e and its only branch is main (fix/foliage-alpha-fade-pop deleted); filed items: discussion #51 (Device Reports, replied), issue #52 (Setup, closed 2026-12-22T19:52:46Z, fix in 0.1.3), pull request #54 (closed as superseded), pull request #59 (merged as b9dbc1c), upstream issue #58 (closed 2026-12-22T19:57:02Z, fixed in 0.1.3), pull request #63 from aquasock:fix/foliage-alpha-fade-pop (closed 2026-12-22T20:00:14Z, not merged; upstream landed its own fix on the same fade draw)"
```

---

## 5. Records

Records are grouped in the order of the topic catalog, and numbered within each topic.

```yaml
- record_id: DISC-001
  kind: DISC
  topic_id: DISC
  title: "The only supported disc is Grand Theft Auto: San Andreas, PS2, USA v1.03 (SLUS_20946), verified by SYSTEM.CNF and the ELF SHA-1"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "The only supported disc image is Grand Theft Auto: San Andreas for the PlayStation 2, USA, version 1.03. Its SYSTEM.CNF names cdrom0:\\SLUS_20946;1 and its boot ELF has SHA-1 f5f1965481d93dc1ff9d25a09ccc3fab0bede3bf. Eight .NM code overlays on the disc are loaded at run time. The image must be one plain .iso of about 4.5 GB; a raw 2352-byte .bin, .cue, .chd, .cso and archives must be converted first. The image on this bench is 'Grand Theft Auto - San Andreas (USA) (v1.03).iso', 4,499,767,296 bytes, kept outside the repository; tools/sa_disc.py check prints 'ok: GTA: San Andreas - SLUS-20946 (USA) v1.03' for it."
  consequence: "The launcher and tools/sa_disc.py refuse any other disc before anything is built, and the game's start-up re-checks the ELF SHA-1. This project ships no disc image, no game code and no game assets; a different region or revision (for example the European SLES discs) is not supported. The recompiler reads the ELF and overlays from the image into generated code that must never be committed."
  sources:
    - "docs/DISC.md: the supported disc, the ELF SHA-1, the overlays and the image formats"
    - "docs/GETTING_STARTED.md: 'You need your own disc image ... USA version 1.03 (SLUS_20946)'"
    - "tools/sa_disc.py: the disc check"
    - "Measurement on this bench 2026-12-18 (core-log entry 1): tools/sa_disc.py check printed 'ok: GTA: San Andreas - SLUS-20946 (USA) v1.03'; the build and the launcher accepted the same image"
  verification: "Checked on this bench 2026-12-18 with tools/sa_disc.py check against the extracted image (the same check the launcher and the build run); the build then recompiled from it and the game ran from it."

- record_id: DISC-002
  kind: DISC
  topic_id: DISC
  title: "The game reads the ISO during play through an mmap on the game thread, so the image belongs on a local SSD"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "The game streams from the disc image while it plays: CDSTREAM.IRX and IOPAUDIO.IRX fetch sectors through PS2IopHostAdapter::readDiscSectors (ps2xRuntime/src/lib/ps2_iop_host.cpp), which calls IPS2DiscImage::readBytes; IsoImage (src/disc/iso_image.cpp) maps the file with mmap(MAP_SHARED, PROT_READ) and readBytes is a memcpy from that mapping. A page not in the page cache is therefore a synchronous disk read on the game thread. On this bench the ISO was on /dev/sdc, a rotational USB disk (WDC WD60EZRZ): 11.1% of its 1,098,576 pages were resident, an O_DIRECT random 1 MiB read took 650.9 ms cold and 9.2-19.5 ms after, and with the AppImage-built game (PS2X_PERF_LOG) a 10-minute run had 12 frames with game_ms 456-661 ms (render/worker/gs <= 5 ms, wait_ms 0), several beside IOPAudio bank loads. With the same image copied to an NVMe drive (page cache dropped first) a 7-minute run had 0 frames over 150 ms game_ms and a 16.666 ms median frame."
  consequence: "Keep the disc image on a local SSD; a sleeping USB hard disk or a network share can stall the game for up to a second at a time. This is where the image is stored, not a defect of the recompiler. docs/DISC.md has a 'Where to keep the image' paragraph in this fork. The morning source-build run had been flat 60.0 fps because the recompile had just read the whole image into the page cache."
  sources:
    - "src/disc/iso_image.cpp lines 112-125 (mmap) and 242-258 (readBytes); third_party/PS2Recomp/ps2xRuntime/src/lib/ps2_iop_host.cpp: readDiscSectors"
    - "docs/DISC.md: Where to keep the image"
    - "Measurement on this bench 2026-12-18 (core-log entries 1 and 3): gta-appimage-test/perf-resume.csv and perf-nvme.csv, mincore and O_DIRECT probes, gta-sa-appimage-stutter-note.md"
  verification: "Confirmed 2026-12-18 by the A/B: same AppImage-built game and same saves, ISO on the USB HDD gave 12 main-thread stalls >150 ms, ISO on the NVMe gave none and the operator reported no stutter; O_DIRECT and mincore probes showed the disk latency and the sparse page cache."

- record_id: BLD-001
  kind: BUILD
  topic_id: BLD
  title: "The Linux source build needs clang 19+ with lld, CMake, Ninja, glslang and the SDL3 dependencies, and build.py --check-deps names what is missing"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "The Linux source build needs LLVM/clang 19 or newer with lld (clang, clang++, ld.lld and llvm-profdata of one version), CMake, Ninja, git, Python 3, glslangValidator (glslang-tools), wayland-protocols 1.32 or newer and the SDL3 build dependencies of the distribution; the launcher additionally needs the Vulkan, FreeType and fontconfig headers. 'python3 tools/build.py --check-deps' lists the missing packages and prints the install command for the distribution (apt, dnf or pacman). On this Ubuntu 26.04 bench, with clang 21.1.8, the missing packages were glslang-tools, libavcodec-dev libavformat-dev libavutil-dev libswscale-dev libswresample-dev, libpipewire-0.3-dev libpulse-dev libasound2-dev, and libfreetype-dev libfontconfig-dev for the launcher; after installing them --check-deps printed 'all build dependencies found (LLVM: /usr/lib/llvm-21/bin)'."
  consequence: "A Vulkan 1.3 driver and the user's own disc image are also required (DISC-001). 'python3 tools/build.py --launcher' builds the launcher (GTASALauncher); 'python3 tools/build.py --recompile <iso>' recompiles from the disc and builds the game; 'python3 tools/build.py' rebuilds. Docs: docs/LINUX.md, docs/GETTING_STARTED.md."
  sources:
    - "docs/LINUX.md: Requirements; Build and run"
    - "docs/GETTING_STARTED.md: On a computer"
    - "tools/build.py --check-deps and --help output"
    - "Measurement on this bench 2026-12-18 (core-log entry 1)"
  verification: "Observed on this bench 2026-12-18: --check-deps named exactly those packages before they were installed and reported all found afterwards; the source build then completed."

- record_id: BLD-002
  kind: BUILD
  topic_id: BLD
  title: "build.py --recompile writes generated-sa/ and build/sa with iso= in build/sa.ini; run logs go to build/logs/"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "'python3 tools/build.py --launcher' builds GTASALauncher at the repository root from build/launcher. 'python3 tools/build.py --recompile <iso>' extracts SLUS_20946 from the disc, writes the translated code to generated-sa/ (never committed), builds build/sa with the default optimisation 'ThinLTO + shipped profile' (--quick or --opt none for no LTO; --opt pgo with --train for a trained profile), and writes iso=<path> into build/sa.ini next to build/sa. The game writes its run logs to build/logs/game-<YYYYMMDD-HHMMSS>.log (5 kept, 8 MB each) beside sa.ini, and its data folder is ~/.local/share/GTASARecomp/SA on Linux (saves under mc0/, mods/, cache/)."
  consequence: "On this bench the first --recompile build took 6m23s (ps2EntryRunner 5m15s, 1347 steps), producing build/sa of 315,403,688 bytes and 1.8 GB of output (build 1.2 GB, generated 395 MB, deps 151 MB); the launcher build was 150 steps. After a change in src/, 'python3 tools/build.py' alone is enough (docs/AI_CONTRIBUTING.md)."
  sources:
    - "tools/build.py --help; docs/LINUX.md; docs/AI_CONTRIBUTING.md"
    - "docs/REPORTING.md: where the run logs and crash reports live"
    - "Measurement on this bench 2026-12-18 (core-log entry 1): build/sa.ini, build/logs/game-*.log, du of build, generated and deps"
  verification: "Confirmed on this bench 2026-12-18 by the actual build output ('[build] ok: build/sa (optimised: ThinLTO + profile-guided)') and the files it wrote."

- record_id: PKG-001
  kind: PACKAGE
  topic_id: PKG
  title: "The 0.1.2 Linux x64 AppImage carries clang 20.1.8, CMake 4.4.5, Ninja 1.13.2, Python 3.12.16 and an Ubuntu 22.04 sysroot with libstdc++ 12; AppRun is its command interface"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "The Linux x86-64 release asset is GTA-SA-PS2-Recompiled-<version>-Linux-x64.AppImage; 0.1.2 is 176,204,280 bytes with sha256 c37692d0c087a0d7122fa0f0b9e771ed917855232bf88b538e166d4989b1c982 (it matches the release's SHA256SUMS.txt). Its AppRun runs the bundled launcher with no argument, or: prepare | play (tools/recomplauncher.py, for RecompLauncher), --check-deps, doctor, --tool NAME ARGS (python3 tools/NAME ARGS with the bundled Python), --version, --help. AppRun unsets LD_PRELOAD, LD_LIBRARY_PATH, PYTHONHOME, PYTHONPATH and related variables for the tools (keeping SA_ORIG_LD_PRELOAD for the game), sets SA_SYNC_INCREMENTAL=1 and SA_NO_SLOT=1, and keeps the link <data home>/appimage-tools pointing at the running image's tools. The data home is SA_HOME, else ~/.local/share/gta-sa-recompiled (a path with spaces is reached through a link without one); the source is copied to <data home>/source. The image carries clang 20.1.8 (apt.llvm.org's Ubuntu 22.04 build), CMake 4.4.5, Ninja 1.13.2, Python 3.12.16 and an Ubuntu 22.04 sysroot with glibc 2.35 and libstdc++ 12.3.0-1ubuntu1~22.04.3 (tools/appimage/lock.json); glslang and SPIRV-Cross are built from deps/ during prepare."
  consequence: "On this bench 'AppRun --check-deps' reported 'all build dependencies found (LLVM: ~/.local/share/gta-sa-recompiled/appimage-tools/llvm/bin)', the bundled launcher's --self-test passed with 'renderer: Vulkan 1.4 (NVIDIA GeForce RTX 4070 SUPER), FreeType', and 'AppRun --tool sa_disc.py check <iso>' validated the disc. Because FUSE mounting is blocked on this bench (HOST-001), every AppImage run here used an extracted copy and --appimage-extract-and-run."
  sources:
    - "Extracted AppImage: AppRun script; usr/lib/sa-tools (llvm/bin/clang --version, cmake/bin/cmake --version, ninja --version, python/bin/python3 --version); usr/lib/gta-sa-recompiled/GTASALauncher"
    - "docs/LINUX.md: AppImage; Use it"
    - "tools/package_appimage.py, tools/appimage/lock.json (libstdc++-12-dev 12.3.0-1ubuntu1~22.04.3, llvm 20)"
    - "Measurement on this bench 2026-12-18 (core-log entry 1)"
  verification: "Read from the extracted image's own binaries and script and confirmed by running --check-deps, doctor, the launcher --self-test and sa_disc.py check on this bench 2026-12-18; the sha256 matched the release's SHA256SUMS.txt."

- record_id: PKG-002
  kind: PACKAGE
  topic_id: PKG
  title: "The 0.1.2 x64 AppImage as released fails to compile ps2_vu1_fast.cpp with libstdc++ 12; upstream fixed it in eaac995 with a global Linux C++ -include cstddef"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "With the 0.1.2 x64 AppImage as released, 'AppRun prepare --game=<iso>' stops at 609/1353 compiling third_party/PS2Recomp/ps2xRuntime/src/lib/vu/ps2_vu1_fast.cpp with 'ps2_vu1.h:332:31: error: unknown type name size_t; did you mean std::size_t?'. ps2_vu1.h uses unqualified size_t and includes only <array>, <cstdint> and <vector>; the bundled sysroot's libstdc++ 12 does not put size_t in the global namespace from those headers, unlike the distro clang 21 / libstdc++ 15 build. The generated vu1_fast_part*.cpp files include runtime/ps2_vu1_fast.h, which reaches ps2_vu1.h first as well. CMakeLists.txt has an older Linux-only workaround adding -include cstddef to SA_VU1_SOURCES, but not to _sa_fast_sources or ps2_vu1_fast.cpp. Upstream fixed the defect in eaac995 (included in upstream 526a24b) by adding a global Linux-only add_compile_options('$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include cstddef>') at lines 16-21 of CMakeLists.txt, so every C++ target including ps2_vu1_fast.cpp and the generated vu1_fast_part*.cpp receives it; the older SA_VU1_SOURCES block remains at line 719. Extending that older block to _sa_fast_sources and ps2_vu1_fast.cpp (commit 3c89455 on branch fix/ps2_vu1_cstddef, based on upstream 7cb1caa; pull request #54, fixes issue #52) also built and linked the game, but is now redundant with eaac995. The header itself must not be edited: tools/pack_abi_check.py hashes every file under third_party/PS2Recomp/ps2xRuntime/include into the pack interface id (REP-002)."
  consequence: "The shipped 0.1.2 x64 AppImage still fails prepare until rebuilt with the fix; source builds from upstream main after eaac995 do not, and the v0.1.3-preview1 test image built and ran on this bench (PKG-005). Both the upstream fix and the closed PR #54 were Linux-only and leave the pack interface id at c91e44be5dd8e24e; pull request #54 is closed as superseded by upstream eaac995. The image checks missed the defect because tools/appimage/container_checks.sh step build compiles only '--target ps2_recomp', never ps2_runtime, and docs/LINUX.md's x64 'What was not done' records the game runtime compile as not run (2026-12-12)."
  sources:
    - "third_party/PS2Recomp/ps2xRuntime/include/runtime/ps2_vu1.h line 332; ps2xRuntime/src/lib/vu/ps2_vu1_fast.cpp; ps2xRuntime/host_include/runtime/ps2_vu1_fast.h"
    - "CMakeLists.txt: the global Linux add_compile_options -include cstddef for CXX (lines 16-21, upstream eaac995) and the older Linux set_property block for SA_VU1_SOURCES (lines 718-719)"
    - "tools/pack_abi_check.py; tools/appimage/container_checks.sh step build; docs/LINUX.md What was not done"
    - "Upstream issue #52, pull request #54, and commit eaac995 in 526a24b (batinium/gta-sa-ps2-recompiled)"
    - "Measurement on this bench 2026-12-18 (core-log entry 1)"
  verification: "Reproduced 2026-12-18 on the pristine extracted image (failed at 609/1353 with the bundled clang 20.1.8), and isolated with a file containing only <array>, <cstdint>, <vector> and 'size_t x;' (fails with the bundled sysroot, compiles with the system libstdc++ 15). Extending CMakeLists.txt let the build finish (remaining 68 steps, 1m55s); a full build of the same source with #include <cstddef> placed in the header took 742 steps in 4m43s. The built game then decoded both boot movies and played ~8 minutes at 60 fps with no crash. Pull request #54 passes all twelve pre-merge gates and the source build re-verified at 596 steps. Revised 2026-12-18 (core-log entry 4): upstream eaac995, merged into the fork's main with 526a24b in fc23a47, adds a global Linux C++ -include cstddef option; sh tools/hooks/pre-merge-gates.sh passed on the merged tree with pack interface id c91e44be5dd8e24e, and gh pr view 54 showed pull request #54 still OPEN with mergedAt null, making its targeted CMakeLists change redundant. Revised 2026-12-18 (core-log entry 5): gh pr comment and gh pr close closed pull request #54 as superseded, and gh pr view 54 returned state CLOSED with the explanatory comment. Revised 2026-12-19 (core-log entry 9): the v0.1.3-preview1 test AppImage built the game through AppRun prepare with no size_t failure (PKG-005)."

- record_id: PKG-003
  kind: PACKAGE
  topic_id: PKG
  title: "The AppImage builds FFmpeg 7.1.2 static from deps/ffmpeg-7.1.2.tar.xz (SA_FFMPEG=bundled); the boot movies decode through it"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "On Linux with the bundled toolchain (the AppImage, SA_BUNDLED_TOOLS set), tools/toolchain.py passes -DSA_FFMPEG=bundled, and ps2xRuntime/CMakeLists.txt builds FFmpeg 7.1.2 from deps/ffmpeg-7.1.2.tar.xz with ExternalProject into <build>/ThirdParty/ffmpeg-prefix/install: the MPEG-2 decoder, its parser and swscale, static, LGPL; its headers show libavcodec major 61. The AppImage-built sa needs no shared libav* libraries: ldd reports only libm, libstdc++, libgcc_s and libc. A source build on Linux takes the system's libav* through pkg-config instead (on this bench libavcodec 62.11.100, FFmpeg 8.0.1)."
  consequence: "The AppImage needs no FFmpeg installed on the computer. The boot movies (Rockstar logos, then the intro; CDSTREAM and mpeg.nm) are skipped by default through display.skip_intro / SA_SKIP_MOVIES; with SA_SKIP_MOVIES=0 they decode through this FFmpeg path, which is the one way to exercise it."
  sources:
    - "tools/toolchain.py: SA_FFMPEG=bundled when bundled_tools()"
    - "docs/PS2RECOMP_PATCHES.md: row for Linux SA_FFMPEG=bundled"
    - "docs/LINUX.md: the ffmpeg line in 'What was proven'"
    - "Measurement on this bench 2026-12-18 (core-log entry 1): release/ThirdParty/ffmpeg-prefix/install, libavcodec version_major.h 61, ldd of the AppImage-built sa"
  verification: "The bundled FFmpeg 7.1.2 built during configure of the AppImage source session on this bench 2026-12-18; the AppImage-built game's ldd listed only libm, libstdc++, libgcc_s and libc; run with SA_SKIP_MOVIES=0, the log shows '[MPEG] movie start: 640x480, sound on' twice and 'movie end: 461 pictures' and 'movie end: 2661 pictures', and the operator reported both movies' picture and audio as correct."

- record_id: PKG-004
  kind: PACKAGE
  topic_id: PKG
  title: "AppRun refuses glibc older than 2.35 with a clear message before writing the data home; 0.1.2 as released did not"
  status: VERIFIED
  verified_date: 2026-12-19
  statement: "The 0.1.2 AppImage as released carries no GNU libc version check in tools/appimage/AppRun. On an Ubuntu 20.04.5 base rootfs (glibc 2.31, bwrap) with the extracted x64 image, --version exited 0 after creating the data home and copying the source, --check-deps printed '[deps] all build dependencies found (LLVM: .../appimage-tools/llvm/bin)' and doctor '[ok] compiler clang and every package the build needs' although bundled clang and ld.lld need GLIBC_2.34 and cannot start, and prepare wrote 271 MB then failed configuring the shader compilers with '-- The C compiler identification is unknown' and \"LINKER_TYPE 'LLD' is unknown or not supported by this toolchain.\" while the GLIBC_2.34 error remained only in CMakeConfigureLog.yaml. On the fix branch fix/appimage-glibc-check (commit d1c7d0d, pull request #59, merged upstream 2026-12-19 as merge commit b9dbc1c), AppRun reads 'getconf GNU_LIBC_VERSION' (falling back to 'ldd --version') before any data-home write and exits 1 if glibc is below 2.35 or unknown, printing the found version and the minimum; docs/LINUX.md notes the early refusal. The released 0.1.2 image keeps the old behavior until rebuilt, while the v0.1.3-preview1 x64 image carries the same check in its AppRun."
  consequence: "A computer with glibc older than 2.35 is now told to use a newer distribution or build from source before ~265-271 MB is copied or any tool runs. The check is in the AppRun script copied verbatim into every image (tools/package_appimage.py), so a rebuilt x64 or ARM64 image carries it, and pull request #59 is merged upstream; tests/tools/test_appimage_glibc.py covers the version comparison, the ldd fallback and refusal."
  sources:
    - "tools/appimage/AppRun (glibc check before the data-home code); tools/package_appimage.py APPRUN; tests/tools/test_appimage_glibc.py; docs/LINUX.md 'Why these, and the glibc floor'"
    - "Ubuntu 20.04.5 base rootfs (glibc 2.31) test under bwrap on this bench; extracted 0.1.2 x64 AppImage; extracted v0.1.3-preview1 AppRun"
    - "Upstream pull request #59 (batinium/gta-sa-ps2-recompiled), merged 2026-12-19T12:03:40Z as b9dbc1c"
    - "Measurement on this bench 2026-12-18 (core-log entry 6) and 2026-12-19 (core-log entry 9)"
  verification: "Reproduced 2026-12-18 on the 0.1.2 x64 image in an Ubuntu 20.04.5 base rootfs (glibc 2.31, bwrap): readelf showed bundled clang and ld.lld require GLIBC_2.34 and GTASALauncher GLIBC_2.35, and the five commands left a 271 MB data folder on the failed prepare. With the patched AppRun bound into the same rootfs, --version, --check-deps, doctor, prepare --game=<iso> and no arguments all exited 1 with the new message and created no data folder; on this bench's Ubuntu 26.04 host (glibc 2.43) --version, --check-deps and doctor still succeed. The new unit test passed 5/5, sh tools/hooks/pre-merge-gates.sh passed all 12 gates, and pull request #59 was opened. Revised 2026-12-19 (core-log entry 9): gh pr view 59 returned state MERGED with merge commit b9dbc1c on 2026-12-19T12:03:40Z, and the extracted v0.1.3-preview1 image's AppRun contains the same glibc 2.35 check."

- record_id: PKG-005
  kind: PACKAGE
  topic_id: PKG
  title: "The v0.1.3-preview1 Linux x64 test AppImage builds and runs the game on this bench, fixing the 0.1.2 size_t build failure and the liburing issue"
  status: VERIFIED
  verified_date: 2026-12-19
  statement: "Upstream published the test release v0.1.3-preview1 on 2026-12-19 (tag commit 4de4253, 'Version 0.1.3 for the test builds; source of 0.1.3 preview 1'); its only asset is GTA-SA-PS2-Recompiled-0.1.3-preview1-Linux-x64.AppImage, 176,396,792 bytes, sha256 05f58a43ff25dc94616753b7ecb4a187ed113ecbba9f90b08844b36f6015851e, with a matching .sha256 file. The release notes list the liburing build fix (#60), the size_t compile error fix (#52) with a failed build now showing the real error, big map mods such as Project Props no longer hanging on loading (#49), interiors with PS2 population, a simpler Mods page and a launcher that offers the final 0.1.3. batinium commented on upstream issue #52 on 2026-12-19T15:17:07Z that the test build has the fix and the pull request and asked for a run on this PC. On this bench the image was downloaded to /run/media/vash/GIT/gta-appimage-test/preview1, verified against .sha256, extracted with --appimage-extract because FUSE is unavailable, and run with a fresh SA_HOME at /run/media/vash/GIT/gta-appimage-test/preview1/rl/h: AppRun --version printed 0.1.3-preview1, --check-deps reported all build dependencies found, doctor returned ok, and the bundled GTASALauncher --self-test passed. AppRun prepare --game=/run/media/vash/GIT/gta-appimage-test/sa-nvme.iso --data=/run/media/vash/GIT/gta-appimage-test/preview1/rl completed in 4m43s (1356 steps) and produced sa 316,009,448 bytes with recomplauncher-ready.txt and no ps2_vu1.h:332 size_t failure; the operator played a 399 s session that saved to memory card 1 Big Smoke.b and exited cleanly, then a 1219 s session started through AppRun play that autosaved and exited cleanly, and reported 'played perfect. pass'. Run logs are game-20261219-082811.log and game-20261219-083615.log under that data home's logs folder."
  consequence: "v0.1.3-preview1 is the test build that resolves issue #52 on this bench; the released 0.1.2 AppImage still carries the old failure (PKG-002). This bench's test used the extracted x64 image, not a FUSE mount, and did not try the ARM64 AppImage, a Steam Deck or a real old-glibc desktop."
  sources:
    - "GitHub release v0.1.3-preview1 and its Linux x64 asset and .sha256; batinium comment on upstream issue #52, 2026-12-19T15:17:07Z"
    - "Extracted image /run/media/vash/GIT/gta-appimage-test/preview1/squashfs-root/AppRun; build log preview1/prepare.log; run logs preview1/rl/h/logs/game-20261219-082811.log and game-20261219-083615.log"
    - "Measurement on this bench 2026-12-19 (core-log entry 9)"
  verification: "Downloaded and sha256-verified 2026-12-19, extracted with --appimage-extract and run on this bench: the build completed with '[build] ok' and '[prepare] ready', the two play sessions ended with '[exit] settings menu (quit)' and window close, and the operator reported the play as passing."

- record_id: RUN-001
  kind: RUNTIME
  topic_id: RUN
  title: "A run log is game-<time>.log under logs/ beside sa.ini; [sa-heap] trace f<N> every 30 s carries the frame counter"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "Each run writes game-<YYYYMMDD-HHMMSS>.log beside sa.ini (build/logs/ for the source build; <data home>/h/logs/ for an AppImage data home), keeping five logs of at most 8 MB each. The header carries the build line (version 0.1.2, commit ...), platform, sa.ini path, 'last run: ended normally', the settings that differ from their defaults, the SA_/PS2X_ environment and the GPU. Log lines are '<seconds since start> [tag] ...'. Every 30 s a '[sa-heap] trace f<N>:' line gives the frame counter N with heap and streaming figures; '[sa-physguard] frame N' appears when a physics guard fires; '[MPEG] movie start: 640x480, sound on' and 'movie end: <n> pictures', '[present] window <W>x<H> picture ...', '[platform] full screen' or 'windowed', '[settings] Alt+Enter: ...', '[gs-hw]', '[rhi]', '[timing]' and the '[exit]' / '[run] window close requested' lines record their events."
  consequence: "Frame rate over an interval is the frame-counter difference divided by the time difference of two sa-heap lines; on this bench the source run gave 12603 frames in 210.1 s (59.99 fps, vsync-limited on the 60 Hz display). The clean exit to the launcher appears as '[trainer] Exit to launcher: done', '[exit] settings menu (to the launcher)' and '[run] window close requested'."
  sources:
    - "src/main.cpp and the runtime's diag/heap logging (the sa-heap trace string)"
    - "docs/REPORTING.md; docs/CONTROLS.md (Alt+Enter; Exit to launcher)"
    - "Measurement on this bench 2026-12-18 (core-log entry 1): build/logs/game-20261218-084300.log through game-20261218-085424.log; AppImage log game-20261218-125719.log"
  verification: "Confirmed by reading the logs written on this bench 2026-12-18; the settings/environment lines matched the command line used and the frame-counter rates matched the 60 Hz display's vsync."

- record_id: RUN-002
  kind: RUNTIME
  topic_id: RUN
  title: "The Look setting is two fixed value sets in src/settings/look.cpp; a new computer install starts at PC-like distances (125%)"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "src/settings/look.cpp defines the looks as ordinary settings. PS2 sets graphics.motion_blur 1, heat_haze 1, glow 1, film_grain 1, display.aniso 0, display.msaa 1 (off), graphics.lod_distance 100, view_distance 100, foliage_distance 100, light_distance 100, distant_lights 0. PC-like sets motion_blur 0, heat_haze 0, glow 0, film_grain 0, display.aniso 8 on a computer (2 on a phone), graphics.lod_distance 125, view_distance 125, light_distance 300, and display.msaa 4 only when m.card && !m.phone. docs/SETTINGS.md's Look table gives the first-install values on a computer as: detail distance 125%, view distance 125%, anisotropic 2x, MSAA Off, light distance 300%."
  consequence: "The source and AppImage runs on this bench log PS2X_HW_SCALE=2, PS2X_HW_MSAA=1, PS2X_HW_ANISO=2, frame cap unlimited, V-sync on, 1920x1080 full screen and 'LOD distance 125%, view distance 125%' (the PC-like look). Because View distance multiplies the far clip while the fog still begins where it did and thins over the longer range, distant objects and trees pop in more visibly than on the PS2 at 125%; Graphics > Look > PS2 (100% distances) restores the console's look."
  sources:
    - "src/settings/look.cpp: lookTable() and rules()"
    - "docs/SETTINGS.md: Look (Graphics > Look); Draw distance"
    - "Measurement on this bench 2026-12-18 (core-log entry 1): the [sa-drawdist] on: LOD distance 125%, view distance 125% and [gs-hw] options now lines"
  verification: "Read from src/settings/look.cpp and confirmed in the run logs of this bench 2026-12-18, whose [sa-drawdist] line reported LOD distance 125% and view distance 125%."

- record_id: RUN-003
  kind: RUNTIME
  topic_id: RUN
  title: "The 46 draw pipelines are warmed in the first frames and logged with their time; the logged milliseconds show the driver cache state"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "gs_hw.cpp warmPipelines() creates the 46 draw pipelines San Andreas uses during the first frames (kKeys, a zero-area triangle each, at most 4 ms per frame), unless PS2X_HW_WARM_PIPELINES=0; when the list is done it logs '[gs-hw] 46 draw pipelines made ahead in <ms>'. PS2X_HW_LOG_PIPELINES=1 logs each pipeline creation with its time. The Vulkan renderer keeps a pipeline cache on disk only on Android (or with an explicit SA_VK_PIPELINE_CACHE); on desktop the driver keeps its own cache."
  consequence: "The logged time shows how many pipelines the driver had to compile for that binary. On this bench the first morning source-build run logged 280.2 ms, later source runs 10.4-11.8 ms; the AppImage build, whose bundled glslang produced different SPIR-V from the system glslang 16.2 build, logged 301.8 ms at 108.8 s just after the intro. Its frame counter lost about 300 frames in six minutes (largest cluster 132.7-138.3 s, 264 frames in 5.55 s = 47.6 fps) next to first-time VU1 programs and clothes.nm/cutscene.nm loads; a causal link to the two >1 s stutters the operator saw is not established and was not reported upstream."
  sources:
    - "ps2xRuntime/src/lib/gs/gs_hw.cpp: warmPipelines(), PS2X_HW_WARM_PIPELINES, PS2X_HW_LOG_PIPELINES"
    - "src/rhi/vulkan/rhi_vulkan.cpp: pipelineCachePath()"
    - "Measurement on this bench 2026-12-18 (core-log entry 1): [gs-hw] lines in build/logs/game-20261218-083410.log, -083539.log, -084300.log, -085424.log and the AppImage log game-20261218-125719.log"
  verification: "Read from the code and confirmed from the run logs of this bench 2026-12-18. Revised 2026-12-18 (core-log entry 3): a later warm-cache run with PS2X_HW_LOG_PIPELINES=1 showed no mid-game pipeline creation while the stutter still occurred; the cause was found to be ISO page faults on a USB HDD (DISC-002), not shader compilation."

- record_id: RUN-004
  kind: RUNTIME
  topic_id: RUN
  title: "Distant palms and trees flicker: the game's own IsOnScreen flips at side planes, the model is dropped and reloaded mid-view (alpha fade-in restarts), and the flicker does not happen in the free camera"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "Upstream issue #58 reports trees flickering as they approach. The uploaded 30 fps video sa_20261219-052000_2.mp4 shows a distant palm pair: the right palm is at full alpha through frame 128, gone in one frame at 129, then a faint ghost ramps from frame 130 to 134 and it is full again at 135; the left palm repeats the same at frames 139->140 (gone), 141-145 (ghost ramp) and 146 (full); the reference PS2 clip (BenedictPlays, 33:21-33:25) shows a palm fading in smoothly over about 12-15 frames (0.4-0.5 s) with no instant cut. On this bench the operator reproduced the flicker with detail and view distance 100% and foliage distance 75% or 100%, also on large deciduous trees. In a windowed 1280x720 run of build 08f3a21 with Hor+ on and SA_VISDBG=/tmp/visdbg-user2.log (75 s, 63 vegetation entities, 49,384 IsOnScreen calls) there were 312 flips (173 visible-to-invisible, 139 back) and 70 isolated short pulses of 30 frames or less: visible-to-invisible failed side plane 1 (97), side plane 0 (61), side plane 3 (3) or the near plane (1), never the far plane; every pulse was at the left or right screen edge (the sphere centre 1.4-1.8x the half-width outside the frame at the flip). With SA_HORPLUS=0 (same window and settings, /tmp/visdbg-horoff.log, 147 s, 114 entities, 107,062 calls) there were 289 flips (179 visible-to-invisible, 110 back) at side planes 1 (89), 0 (74), 3 (15) and near (1); the flicker persists unchanged, so the Hor+ widened planes are not the cause. With foliage distance 100% (the foliage wrapper inactive, M = 1.0; /tmp/visdbg-foliage100.log, 328 entities, 230,774 calls) there were 764 flips (501 visible-to-invisible, 263 back; side 0 245, side 1 253, near 3) and 30 short pulses, so the wrapper is not the cause either. With SA_EE_VERIFY=1 a hidden drive reported on screen: 43,328 runs, 76 whole memory, 0 differed, so the native GetIsOnScreen is bit-exact to the game's own code. Occlusion (IsOccluded 0x3B4640) returned 0 throughout, and deferring checkpoints around the foliage wrapper (SA_FOLIAGE_DEFER) did not stop the flicker. In the trainer free camera (trainer freecam 1, which replaces the active camera's source/front/up vectors after CCam::Process) the operator could not reproduce the flicker while flying fast around the city, and the trees faded progressively as on the PS2; at the captured pose source 2996.053,-1983.423,25.593, front -0.938,0.347,0.010, up 0.010,-0.004,1.000, active camera FOV 70.0, CDraw FOV 70.0, LODDistMultiplier 1.0, GenerationDistMultiplier 1.25, far clip 450.1, CRenderer::ms_vecCameraPosition 0x703B80 equal to the free camera source, the view frustum side planes were edge0 (0.7310,-0.6824), edge1 (-0.7310,-0.6824), edge2 (-0.4777,-0.5117), edge3 (-0.4777,0.5117). In a hidden normal-drive run the active camera FOV varied with speed (50.28 to 70.14) while LODDistMultiplier stayed 1.0. With the PS2 streaming budget (SA_MODEL_MEM=0, 13.23 MB) a hidden drive showed lru=142 models removed, thrash=12 and up to 73 models fading at once, while the operator's +24 MB runs log lru removed 0 (stream 21.2/37.2 MB) and still flicker."
  consequence: "The flicker is the game's own cull at the sides of its view (IsOnScreen 0x231500 against the side planes 0x6FF030..0x6FF068 built by CalculateDerivedValues 0x21EDB0), after which the model is unloaded and streamed back in with the fade-in-from-alpha-0 path (CBaseModelInfo +0x0C), so each reload restarts the fade. Hor+, the foliage wrapper, occlusion, the far clip, checkpoints and native parity are ruled out; the fade pop was fixed in the fork's 1812d05 and upstream 05a74e3, and the open part is why normal gameplay drops and reloads the model mid-view while the free camera does not. SA_VISDBG logs IV/IVG/OC/OCF/OCG lines for model ids 615-906, with detailed IV margins in the current build, and is off unless set; the free camera pose is saved in /tmp/freecam-pose.json."
  sources:
    - "src/game/sa_ee_scene.cpp: entityInView (0x231500), entityHidden (0x3B4640), visDbg / visDbgIV / SA_VISDBG"
    - "src/game/sa_foliage.cpp: setupHook CheckpointDefer (SA_FOLIAGE_DEFER)"
    - "Uploaded issue #58 video sa_20261219-052000_2.mp4 (frames extracted with ffmpeg); reference PS2 clip https://www.youtube.com/watch?v=D2JixwiZGDA 33:21-33:25; /tmp/visdbg-user.log, /tmp/flicker-cam-user.csv, /tmp/visdbg9.log, /tmp/flicker-cam9.csv, /tmp/visdbg-user2.log, /tmp/visdbg-horoff.log, /tmp/visdbg-foliage100.log, /tmp/visdbg-verify.log, /tmp/freecam-pose.json; upstream issue #58"
    - "src/game/sa_display.cpp (Hor+), src/game/sa_trainer.cpp (camHook, freecam), generated/ee/fn_0021EDB0_0x21edb0.cpp (CalculateDerivedValues), generated/ee/fn_00231500_0x231500.cpp (GetIsOnScreen), generated/ee/fn_00271260_0x271260.cpp (SetupEntityVisibility)"
    - "Measurement on this bench 2026-12-18 and 2026-12-19 (core-log entries 7, 8, 12 and 14); src/game/sa_fadetrace.cpp (SA_FADETRACE); tools/foliage_flicker_repro.py; /tmp/fadetrace-user5.log, /tmp/visdbg-user5.log, /tmp/fadetrace-self.log, /tmp/visdbg-self.log, /tmp/fadetrace-watch.log, /tmp/visdbg-watch.log; operator OBS clip 2026-12-19 15-46-22.mp4"
  verification: "Frames 128-135 of the video were extracted with ffmpeg and compared; the diagnostic logs and camtraces were analysed after the operator's run and a hidden route run; the fix attempt was rebuilt with tools/build.py and reported by the operator as still flickering. Revised 2026-12-18 (core-log entry 8) with the detailed margin analysis. Revised 2026-12-19 (core-log entry 12): the 16:9 Hor+ run and the SA_HORPLUS=0 run both flickered at side planes; foliage 100% (wrapper inactive) also flickered; SA_EE_VERIFY=1 reported 0 differed; the issue video shows a one-frame cut followed by a 12-15 frame alpha fade-in on reload, unlike the PS2 reference clip; the free camera did not flicker and its pose and cull state were captured; the normal-drive active camera FOV varied 50.28-70.14 with speed while LODDistMultiplier stayed 1.0; SA_MODEL_MEM=0 showed lru=142 and fading up to 73 while +24 MB runs log lru removed 0. Revised 2026-12-19 (core-log entry 14): the reproducible spot is the Blade (536) at 2344.24,-1743.34,13.27 facing north at 22:28 sunny with ambient traffic disabled; tools/foliage_flicker_repro.py reproduces the flicker with a 6 s W drive and the operator reported multiple trees flickering; SA_FADETRACE shows model 714 requested by ScanSectorList_Sub (0x272944) at frame 2558, loaded at 2560 and fading 0->255 over frames 2591-2606 while the car moved north around 2344.3,-1571.7. Revised 2026-12-19 (core-log entry 15): the script heading was corrected from forward 0.020186,0.999710 to exact north 0,1 after the yaw drifted the car into the curb; an attached visible 10 s W run (/tmp/fadetrace-self.log, /tmp/visdbg-self.log) finished straight at 2344.30,-1563.50,23.60 at speed 98, model 714 requested at frame 1864, loaded at frames 1865-1866 and fading 0->255 over frames 1900-1915 (35238-35489 ms), with zero IsOnScreen pulses during the drive. Revised 2026-12-19 (core-log entry 16): a per-frame byte watch of vegetation entities within 160 units, their model info and RwObjects and the alpha entity list showed that for the two palms left of the signal pole (entities 00f6ed18 model 620 and 00f6fd80 model 621) in the operator OBS clip 2026-12-19 15-46-22.mp4 (0:36-0:49, video time = game process time - 3.9 s) nothing in model alpha (stayed 0xFF), streaming state (no RequestModel/RemoveModel), IsOnScreen (stayed 1, zero short pulses) or the entity/RwObject bytes changed during the fade: the palms show as translucent silhouettes from about 0:39.0-39.4 and go solid by about 0:40.5-41.5 while both are listed in the alpha entity list 0x7B76E0 (nodes hold entity, 0x2922B0, distance and links, no alpha scalar), and the palm model draw distance is 150.0 versus timecycle fog start 0x706808 = 55.25, far clip 450, with camera FOV rising 70 to 81 and the foliage scale M = LODDistMult x 0.75 falling about 0.75 to 0.65 during acceleration; so this instance is a draw-path translucency on the transparent/alpha-entity path, not the model alpha/reload/cull path. Revised 2026-12-23 (core-log entry 21): upstream fixed issue #58 in 05a74e3 (upstream main c5feb1e, VERSION 0.1.3) by rewriting the same fade draw in src/game/sa_foliage.cpp (renderEntityHook on kFnRenderFadedEntity 0x2922B0 re-scales $f12 so RenderEntity computes the opacity the scaled distance would have), and batinium closed issue #58 on 2026-12-22T19:57:02Z saying trees now fade in smoothly at every draw distance. Revised 2026-12-23 (core-log entry 23): the merged build with upstream's renderEntityHook fade fix was booted on this bench and the operator played a 399 s session (build/run/testrun.log, build/logs/game-20261223-202702.log, 22,698 frames, clean exit) reporting "works good. the trees fade in properly."."

- record_id: REP-001
  kind: REPO
  topic_id: REP
  title: "Contribution rules: no game data, one small task per PR, twelve pre-merge gates, AI use disclosed, GPL-3.0"
  status: VERIFIED
  verified_date: 2026-12-23
  statement: "CONTRIBUTING.md, docs/AI_CONTRIBUTING.md and docs/TASKS.md govern contributions: the repository never holds game data (no disc image, ELF, generated*/ code, extracted assets or game screenshots); one small task per pull request; sh tools/hooks/pre-merge-gates.sh must pass; the pull request says what was run and what was skipped, which platforms could not be tried, and that an AI agent was used if so; a person must have read and tried the change; accepted changes are re-tested by the maintainer in a private copy and released under GPL-3.0. A task from docs/TASKS.md needs no prior approval; anything else is asked under Discussions > Ideas first. The 'commit' gate set run by tools/hooks/pre-merge-gates.sh has 15 checks since upstream c5feb1e: duplicates, shared_code, parked, platform_rules, docs, offline_setup, features, i18n, old_python, env_switches, shaders, privacy_hosts, pack_abi, tool_key_texts and package_paths (tools/package_paths_check.py, listed in tools/run_gates.py; shared_code and parked are new in c5feb1e, and duplicates gained the hook-twice/hook-unknown rules from tools/guesthooks.py)."
  consequence: "Pull request #54 (one CMakeLists.txt change) was checked with all 12 gates passing, before package_paths was added. 'python3 tools/install_hooks.py .' installs the pre-commit and pre-merge-commit hooks so the gates run on every commit."
  sources:
    - "CONTRIBUTING.md; docs/AI_CONTRIBUTING.md; docs/TASKS.md"
    - "tools/hooks/pre-merge-gates.sh and its output on this bench"
    - "Upstream pull request #54"
  verification: "Read from the cited files and observed on this bench 2026-12-18: sh tools/hooks/pre-merge-gates.sh reported 'gates (commit): all passed' for the branch fix/ps2_vu1_cstddef (commit 3c89455). Revised 2026-12-19 (core-log entry 11): the merged tree after upstream 4de4253 ran 13 gates, the new package_paths gate reporting '24 CMake files, 0 problem(s)'. Revised 2026-12-23 (core-log entry 22): after merging upstream c5feb1e, sh tools/hooks/pre-merge-gates.sh ran 15 commit gates (shared_code, parked added; duplicates now applies the tools/guesthooks.py CHAINS rules) and all passed."

- record_id: REP-002
  kind: REPO
  topic_id: REP
  title: "tools/pack_abi_check.py hashes the runtime include headers into the game-pack interface id ddefcad556494216 (c91e44be5dd8e24e for the 0.1.0-0.1.2 packs); header edits fail the gate"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "tools/pack_abi_check.py computes the game-pack interface id as the first 16 hex digits of SHA-1 over one line '<relative path> <sha1 of the file, CRLF normalised>' for every file under third_party/PS2Recomp/ps2xRuntime/include plus src/android/pack_abi.h, sorted by path. The 0.1.0-0.1.2 packs' id is c91e44be5dd8e24e; upstream c5feb1e, after putting pmfhl.lw right in a runtime header, made ddefcad556494216 the RELEASED_ABI with the note that it is not released yet; the check fails if the computed id differs. Headers the recompiled code does not need belong in third_party/PS2Recomp/ps2xRuntime/host_include; the released ABI id is changed only when packs really cannot work any more."
  consequence: "Any edit to a header under ps2xRuntime/include (for example adding #include <cstddef> to ps2_vu1.h) changes the interface id and fails the pack_abi gate; the Android app would then refuse every existing game pack. That is why the upstream Linux size_t fix in eaac995 (global -include cstddef) and the closed PR #54's targeted extension both change only CMakeLists.txt (compile option -include cstddef) and not the header."
  sources:
    - "tools/pack_abi_check.py (RELEASED_ABI, HEADERS, OWN, interface_id())"
    - "tools/hooks/pre-merge-gates.sh gate pack_abi"
    - "CMakeLists.txt lines 16-21 (upstream eaac995); pull request #54"
    - "Measurement on this bench 2026-12-18 (core-log entry 1)"
  verification: "Observed on this bench 2026-12-18: with the unmodified tree the gate reported 'pack interface id c91e44be5dd8e24e: the packs players have still open', and after adding #include <cstddef> to ps2_vu1.h it failed with 'pack interface id ef1b861a5b42244f, the released packs have c91e44be5dd8e24e'. Revised 2026-12-18 (core-log entry 4): upstream eaac995 fixes the same size_t defect by changing only CMakeLists.txt, and the pack_abi gate passed at c91e44be5dd8e24e on the merged tree. Revised 2026-12-18 (core-log entry 5): pull request #54 was closed as superseded by upstream eaac995. Revised 2026-12-23 (core-log entry 22): after merging upstream c5feb1e the gate passed with pack interface id ddefcad556494216 (c5feb1e changed RELEASED_ABI and the pmfhl.lw header)."

- record_id: HST-001
  kind: HOST
  topic_id: HOST
  title: "This bench is Ubuntu 26.04.1 on a Core i7-14700F with an RTX 4070 SUPER on X11; FUSE mounts and sudo are blocked"
  status: VERIFIED
  verified_date: 2026-12-18
  statement: "This bench is Ubuntu 26.04.1 LTS (Resolute Raccoon), kernel 7.0.0-48-generic x86_64, glibc 2.43, X11 session (XDG_SESSION_TYPE=x11), Intel Core i7-14700F (28 logical CPUs), 31.1 GB RAM, NVIDIA GeForce RTX 4070 SUPER (12282 MB device-local heap, 23851 MB host heap), driver 595.112.07, Vulkan 1.4.329 (loader 1.4.341, llvmpipe Mesa 26.2.4 as software fallback), 1920x1080 60 Hz display. The distro toolchain is clang 21.1.8 (/usr/lib/llvm-21/bin), CMake 4.2.3, Ninja 1.13.2, Python 3.14.4, glslangValidator 16.2.0-2 (glslang-tools) and the system FFmpeg libraries libavcodec 62.11.100 (FFmpeg 8.0.1). The session blocks FUSE mounts ('fusermount3: mount failed: Operation not permitted') and sudo ('The \"no new privileges\" flag is set, which prevents sudo from running as root'), so AppImage images here are run with --appimage-extract-and-run or --appimage-extract."
  consequence: "Timings and test results in core-log entries taken here are for this hardware and environment only. The AppImage's FUSE double-click path cannot be tested here; build dependencies had to be installed system-wide by the user (BLD-001) rather than by the tool's pkexec path."
  sources:
    - "Measurement on this bench 2026-12-18 (core-log entry 1): run-log device report lines, nvidia-smi, vulkaninfo --summary, lscpu, /etc/os-release, the fusermount3 and sudo error output"
    - "docs/LINUX.md: Requirements; AppImage"
  verification: "Read from the machine directly on 2026-12-18; the FUSE and sudo restrictions were reproduced by running fusermount3 and sudo -n."

- record_id: UPR-001
  kind: UPSTREAM
  topic_id: UPR
  title: "Upstream is batinium/gta-sa-ps2-recompiled (main c5feb1e, VERSION 0.1.3); PR #63 and issues #52 and #58 are closed; the fork's main 7edd84e merges c5feb1e and its only branch is main"
  status: VERIFIED
  verified_date: 2026-12-23
  statement: "The upstream project is batinium/gta-sa-ps2-recompiled (default branch main, GPL-3.0) and this fork is aquasock/gta-sa-ps2-recompiled (origin). On 2026-12-23 upstream main is at c5feb1e ('Wardrobe, quiet traffic, small-Mac defaults, launcher and build fixes, docs split by game'), three commits past 4de4253: 05a74e3 ('Snow that falls, the DYOM editor, faster frames on computers, ground grass, and fixes', which adds the issue #58 fade fix in src/game/sa_foliage.cpp), 4460d8d ('The game frame rate matches the display by default on computers') and c5feb1e; VERSION is 0.1.3, and no 0.1.3 GitHub release is published yet (gh release list shows the v0.1.3-preview1 pre-release of 2026-12-19T15:15:45Z and v0.1.2 as Latest). The fork's main 7edd84e merges upstream/main c5feb1e over 2939723 (the 2026-12-23 project-memory update), and the branch fix/foliage-alpha-fade-pop (5b5250d) was deleted locally and from origin on 2026-12-23, leaving main as the fork's only branch. The filed items: discussion #51 (Device Reports, replied), issue #52 (the 0.1.2 AppImage size_t build failure, CLOSED on 2026-12-22T19:52:46Z with batinium's last comment that the fix is in 0.1.3), pull request #54 (closed as superseded by eaac995), pull request #59 (merged as b9dbc1c on 2026-12-19T12:03:40Z), upstream issue #58 (CLOSED on 2026-12-22T19:57:02Z; batinium wrote that 0.1.3 fades trees in at every draw distance and that he will reopen it if the flicker is still seen), and pull request #63 (fix/foliage-alpha-fade-pop, commit 5b5250d: CLOSED on 2026-12-22T20:00:14Z without merge; batinium wrote that he landed his own fix on the same fade draw in main, added the explanation of the cause to the code and credited aquasock as co-author, and closed the PR rather than make it resolve conflicts; no Co-authored-by trailer or aquasock mention was found in the three fetched upstream commits or the upstream tree, so the credit is unverified)."
  consequence: "Only the aquasock account is pushed to from this fork (core.md); upstream main and its branches are touched only through pull requests. Upstream 05a74e3 fixes the same 0x2922B0 fade draw as the fork's alphaDrawHook (PR #63), so the fork's branch fix/foliage-alpha-fade-pop was redundant and was deleted on 2026-12-23. The merge of c5feb1e into the fork's main resolved the conflicts in docs/DISC.md (kept upstream's .chd section and the fork's SSD paragraph), src/game/sa_foliage.cpp (took upstream's renderEntityHook fade fix and dropped alphaDrawHook, kept the fork's checkpoint deferral adapted to core::hook) and src/main.cpp (kept both fadetrace::install and pardraw::install); the fork's diagnostics moved to core/guest/hook.h and tools/guesthooks.py CHAINS records their deliberate hook chains."
  sources:
    - "gh api / gh issue list / gh pr list / gh pr view 54 / gh pr comment / gh pr close / gh pr view 59 / gh release view v0.1.3-preview1 / gh api graphql output on 2026-12-18 and 2026-12-19; gh pr view 63, gh issue view 52, gh issue view 58, gh release list and git merge-tree on 2026-12-23; git merge and branch deletion on 2026-12-23"
    - "git remotes origin and upstream; git log --oneline; git describe --tags; git log --merges; git fetch upstream; git rev-list --left-right --count HEAD...origin/main"
    - "Measurement on this bench 2026-12-18 and 2026-12-19 (core-log entries 1, 2, 4, 5, 6 and 9); PKG-005"
  verification: "Read from the GitHub API and the local repository on 2026-12-18 and refreshed on 2026-12-19: gh pr view 59 returned state MERGED, mergedAt 2026-12-19T12:03:40Z and mergeCommit b9dbc1c53a20c962d8fcab9bf3fd5032e640db9c; gh issue view 52 returned state OPEN with batinium's 'Could you run it once on your PC?' comment; gh issue view 58 returned state OPEN; git fetch upstream showed upstream/main at 4de4253, 18 commits ahead of the fork's main ae1b2d4; the branch and tag counts came from git describe. Revised 2026-12-18 (core-log entry 2): the fork's main was synced with upstream main 7cb1caa by a merge commit, and the branch fix/ps2_vu1_cstddef is still present as the head of open PR #54. Revised 2026-12-18 (core-log entry 4): git fetch upstream showed upstream main at 526a24b, with eaac995 adding the global Linux C++ -include cstddef fix and duplicating PR #54; the fork's main merged 526a24b in fc23a47, sh tools/hooks/pre-merge-gates.sh passed with pack interface id c91e44be5dd8e24e, and gh pr view 54 reported state OPEN with mergedAt null. Revised 2026-12-18 (core-log entry 5): gh pr comment 54 posted the superseded note and gh pr close 54 closed it; gh pr view 54 returned state CLOSED, closedAt 2026-12-19T03:20:04Z, with the aquasock comment present, and issue #52 remained OPEN. Revised 2026-12-18 (core-log entry 6): gh pr create returned https://github.com/batinium/gta-sa-ps2-recompiled/pull/59 and gh pr view 59 returned state OPEN, head fix/appimage-glibc-check (fork aquasock), base main and 3 changed files; the same change was applied onto the fork's main. Revised 2026-12-19 (core-log entry 9): PR #59 is MERGED as b9dbc1c, upstream main and the v0.1.3-preview1 tag are at 4de4253, batinium commented on issue #52 asking for a run of v0.1.3-preview1, and the fork's main remains 85db966. Revised 2026-12-19 (core-log entry 10): gh issue comment 52 posted the v0.1.3-preview1 test result as issuecomment-7871419476, and gh issue view 52 still returned state OPEN with both comments. Revised 2026-12-19 (core-log entry 11): git merge --no-edit upstream/main merged 4de4253 into the fork's main as 08f3a21 (one add/add conflict in tests/tools/test_appimage_glibc.py resolved with upstream's version), git push origin main succeeded, git branch -d/-D and git push origin --delete removed fix/appimage-glibc-check and fix/ps2_vu1_cstddef, and git ls-remote --heads origin listed only refs/heads/main. Revised 2026-12-19 (core-log entry 13): git fetch upstream showed no new commits and no new issue #58 comments before our post; gh issue comment 58 posted the bisect comment as issuecomment-7874399868 (the user uploads the two clips in a separate comment). Revised 2026-12-23 (core-log entry 21): git fetch upstream brought main to c5feb1e (three commits past 4de4253, VERSION 0.1.3); gh pr view 63 returned state CLOSED (closedAt 2026-12-22T20:00:14Z, mergedAt null) with batinium's comment that his own fix landed in main, gh issue view 52 returned state CLOSED (closedAt 2026-12-22T19:52:46Z), gh issue view 58 returned state CLOSED (closedAt 2026-12-22T19:57:02Z), gh release list showed no 0.1.3 release (v0.1.3-preview1 newest pre-release, v0.1.2 Latest), and a search of the three fetched commits and the tree found no Co-authored-by trailer or aquasock mention. Revised 2026-12-23 (core-log entry 22): git merge upstream/main merged c5feb1e into the fork's main as 7edd84e (three content conflicts resolved), git branch -D and git push origin --delete removed fix/foliage-alpha-fade-pop, git ls-remote --heads origin lists only refs/heads/main, sh tools/hooks/pre-merge-gates.sh passed all 15 gates on the merged tree, and python3 tools/build.py --recompile <NVMe iso> rebuilt build/sa."
```

---

## 6. Record template

```yaml
- record_id: <TOPIC>-<NNN>
  kind: DISC | BUILD | PACKAGE | RUNTIME | REPO | HOST | UPSTREAM
  topic_id: <TOPIC>
  title: "Short noun phrase"
  status: VERIFIED | SOURCED | INFERRED
  verified_date: YYYY-MM-DD
  statement: "What the source says, with exact values and units"
  consequence: "What it means for this project, or where it is implemented"
  sources:
    - "Document or repository path and symbol, tool version, upstream item, or measurement on this bench with its core-log entry"
  verification: "How and when it was confirmed, or why it is not yet confirmed; then any 'Revised <date> (core-log entry N): ...' notes"
```

---

## 7. Maintenance boundary

- Keep external facts, their sources, and their verification status here.
- Keep build results, failures, rationale, and chronology in `core-log.md`; cite a log entry number in `verification` instead of repeating it. A built binary's size or hash is log material, not reference material.
- Do not add speculative records for topics that have not been looked up. An unanswered question stays out of this file until a source answers it.
- Keep this file current rather than historical: when a record's source is replaced by a newer document or tool version, or its fact changes, revise the record in place and let git and `core-log.md` carry the history (section 1).
- A record whose status is SOURCED is a to-do with a citation: the first observation that confirms it should move it to VERIFIED and date it.
- A `core-syntax.md` audit is required whenever this file changes, per `.ai/core.md`.

```yaml
last_reviewed: 2026-12-23
```

---

## 8. Retired record ids

These ids are no longer records. Each one's facts that are still true were carried into the record named, so code, documents and log entries that cite a retired id should be read as citing that record. The full text is in git history.

| Retired id | Now in | What it said |
|---|---|---|
| (none) | | |

Records DISC-001, BLD-001 to BLD-002, PKG-001 to PKG-003, RUN-001 to RUN-004, REP-001 to REP-002, HST-001 and UPR-001 are the first records of this project's reference; this file was created on 2026-12-18 from the first bench session (core-log entry 1). DISC-002 was added in core-log entry 3, PKG-004 in core-log entry 6, and PKG-005 in core-log entry 9.

---
