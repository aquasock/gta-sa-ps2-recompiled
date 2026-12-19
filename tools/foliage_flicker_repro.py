#!/usr/bin/env python3
"""Reproduce the issue #58 foliage flicker from the recorded Idlewood spot.

    python3 tools/foliage_flicker_repro.py --exe build/sa --iso <iso> --data <dir> [--port 47990] [--hold 6]
    python3 tools/foliage_flicker_repro.py --attach --port 47615 [--trace FILE] [--vislog FILE] [--hold 6]

The operator's reproducible spot: a Blade (vehicle model 536) at 2344.24,-1743.34,13.27 facing north
(forward 0,1 straight north), area 0, 22:28 sunny. The script turns ambient traffic off (CCarCtrl::MaxNumberOfCarsInUse
0x665138 = 0), clears the vehicles around the spot (trainer clear 500), waits for the safe teleport to settle and holds W
for --hold seconds. A launched run is hidden (gamectl.HiddenGame) and writes SA_FADETRACE and SA_VISDBG logs into
--out-dir (default build/run); --attach drives a game already listening on --port without starting one. Prints the
vegetation fade / streaming events and the short IsOnScreen pulses seen after the drive began.
"""
import argparse
import math
import os
import re
import struct
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gamectl  # noqa: E402

# the recorded spot (see the issue #58 report): Blade 536 at 2344.24,-1743.34,13.27 heading north
SPOT_X, SPOT_Y, SPOT_Z = 2344.24, -1743.34, 13.27
SPOT_FX, SPOT_FY = 0.0, 1.0  # exactly north along the road (a 0.02 rad yaw drifts into the curb)
VEHICLE_MODEL = 536
MAX_CARS = 0x665138   # CCarCtrl::MaxNumberOfCarsInUse
PLAYER_PED = 0x7095D0  # CWorld::Players[0].m_pPed

IV_RE = re.compile(r"^(\d+) IV ([0-9a-f]+) (\d+) (\d+) .*? m=([-0-9.,]+)")
A_RE = re.compile(r"^A (\d+) t=(\d+) id=(\d+) pres=(\d+)->(\d+) a=(\d+)->(\d+) st=(\d+)->(\d+)")
M_RE = re.compile(r"^M (\d+) t=(\d+) id=(\d+) ra=([0-9a-f]+) st=(\d+) a=(\d+)")
Q_RE = re.compile(r"^Q (\d+) t=(\d+) id=(\d+) flags=(\d+) ra=([0-9a-f]+) st=(\d+)->(\d+)")


def _peek_hex(send, addr, n):
    r = send("peek 0x%x %d" % (addr, n))
    if not r.startswith("ok "):
        raise RuntimeError("peek 0x%x -> %s" % (addr, r))
    return bytes.fromhex(r.split()[1])


def _u32(send, addr):
    return struct.unpack("<I", _peek_hex(send, addr, 4))[0] & 0x1FFFFFFF


def _status(send):
    r = send("trainer status")
    if not r.startswith("ok "):
        raise RuntimeError("trainer status -> " + r)
    def find(pat):
        m = re.search(pat, r)
        return m.group(1) if m else None
    ped, veh = find(r"ped=([0-9a-f]+)"), find(r"veh=([0-9a-f]+)")
    vmodel, spd = find(r"vmodel=(-?\d+)"), find(r"spd=([-0-9.]+)")
    pos = re.search(r"pos=([-0-9.]+),([-0-9.]+),([-0-9.]+)", r)
    return {"ped": int(ped, 16) if ped else 0, "veh": int(veh, 16) if veh else 0,
            "vmodel": int(vmodel) if vmodel else -1, "spd": float(spd) if spd else 0.0,
            "pos": tuple(float(x) for x in pos.groups()) if pos else (0.0, 0.0, 0.0)}


def _wait_at_spot(send, x, y, timeout=12.0):
    deadline = time.time() + timeout
    stable = 0
    while time.time() < deadline:
        st = _status(send)
        if math.hypot(st["pos"][0] - x, st["pos"][1] - y) < 1.5 and st["spd"] < 0.5:
            tp = send("trainer tpstat")
            if "holding=0" in tp:
                stable += 1
                if stable >= 2:
                    return st
            else:
                stable = 0
        else:
            stable = 0
        time.sleep(0.25)
    raise RuntimeError("player did not settle at %.2f,%.2f" % (x, y))


def _set_upright_heading(send, ent):
    """Point an entity's matrix north (the recorded heading) without moving or tilting it."""
    mat = _u32(send, ent + 0x14)
    if not mat:
        raise RuntimeError("entity %08x has no matrix" % ent)
    fx, fy = SPOT_FX, SPOT_FY
    rows = (fy, -fx, 0.0, 0.0,
            fx, fy, 0.0, 0.0,
            0.0, 0.0, 1.0, 0.0)
    r = send("pokef 0x%x %s" % (mat, " ".join("%.6f" % v for v in rows)))
    if not r.startswith("ok"):
        raise RuntimeError("pokef heading -> " + r)
    time.sleep(0.3)


def _ensure_vehicle(send):
    """Teleport to the recorded spot with the Blade (536), facing north."""
    st = _status(send)
    if st["veh"] and st["vmodel"] == VEHICLE_MODEL:
        send("trainer tp %.2f %.2f %.2f" % (SPOT_X, SPOT_Y, SPOT_Z))
        _wait_at_spot(send, SPOT_X, SPOT_Y)
        st = _status(send)
        _set_upright_heading(send, st["veh"])
        return st
    if not st["veh"]:
        send("trainer tp %.2f %.2f %.2f" % (SPOT_X, SPOT_Y, SPOT_Z))
        _wait_at_spot(send, SPOT_X, SPOT_Y)
        ped = _u32(send, PLAYER_PED) or st["ped"]
        _set_upright_heading(send, ped)
    # in another vehicle, or on foot: spawn the Blade seated and drive it
    send("trainer veh %d drive" % VEHICLE_MODEL)
    deadline = time.time() + 15.0
    while time.time() < deadline:
        st = _status(send)
        if st["veh"] and st["vmodel"] == VEHICLE_MODEL:
            break
        time.sleep(0.3)
    else:
        raise RuntimeError("Blade %d did not spawn" % VEHICLE_MODEL)
    send("trainer tp %.2f %.2f %.2f" % (SPOT_X, SPOT_Y, SPOT_Z))
    _wait_at_spot(send, SPOT_X, SPOT_Y)
    st = _status(send)
    _set_upright_heading(send, st["veh"])
    return st


def prepare_scene(send):
    send("poke 0x%x 00000000" % MAX_CARS)
    send("trainer god 1")
    send("trainer time 22 28 freeze")
    send("trainer weather 1")
    time.sleep(0.5)
    st = _ensure_vehicle(send)
    send("trainer clear 500")
    time.sleep(1.0)
    st = _status(send)
    print("spot: veh=%08x vmodel=%d pos=%.2f,%.2f,%.2f spd=%.2f" %
          (st["veh"], st["vmodel"], st["pos"][0], st["pos"][1], st["pos"][2], st["spd"]), flush=True)
    print("near: " + send("trainer near 300"), flush=True)
    return st


def _line_count(path):
    if not path or not os.path.isfile(path):
        return 0
    with open(path, errors="replace") as f:
        return sum(1 for _ in f)


def _read_from(path, n0):
    if not path or not os.path.isfile(path):
        return []
    with open(path, errors="replace") as f:
        lines = f.readlines()
    return lines[n0:]


def report_events(trace, trace_lines0, vislog, vislog_lines0):
    """Print the vegetation fade/streaming events and IsOnScreen pulses captured after the drive started."""
    print("--- trace (%s) ---" % (trace or "none"), flush=True)
    for raw in _read_from(trace, trace_lines0):
        line = raw.rstrip("\n")
        m = A_RE.match(line)
        if m:
            fr, t, mid, p0, p1, a0, a1, s0, s1 = (int(x) for x in m.groups())
            if a1 < a0 or (a0 == 0 and a1 > 0):
                kind = "fade-start" if a0 == 0 and a1 > 0 else "ALPHA-DROP"
                print("  %s frame=%d t=%dms id=%d pres=%d->%d alpha=%d->%d st=%d->%d" %
                      (kind, fr, t, mid, p0, p1, a0, a1, s0, s1), flush=True)
            elif p0 != p1 or s0 != s1:
                print("  stream frame=%d t=%dms id=%d pres=%d->%d alpha=%d->%d st=%d->%d" %
                      (fr, t, mid, p0, p1, a0, a1, s0, s1), flush=True)
            continue
        m = M_RE.match(line)
        if m:
            fr, t, mid, ra, s0, a0 = int(m.group(1)), int(m.group(2)), int(m.group(3)), m.group(4), int(m.group(5)), int(m.group(6))
            print("  remove frame=%d t=%dms id=%d ra=%s st=%d a=%d" % (fr, t, mid, ra, s0, a0), flush=True)
            continue
        m = Q_RE.match(line)
        if m:
            fr, t, mid, flags, ra, s0, s1 = int(m.group(1)), int(m.group(2)), int(m.group(3)), m.group(4), m.group(5), int(m.group(6)), int(m.group(7))
            print("  request frame=%d t=%dms id=%d flags=%s ra=%s st=%d->%d" % (fr, t, mid, flags, ra, s0, s1), flush=True)

    print("--- visibility (%s) ---" % (vislog or "none"), flush=True)
    if not vislog or not os.path.isfile(vislog):
        return
    state, zero = {}, {}
    pulses = []
    with open(vislog, errors="replace") as f:
        for idx, raw in enumerate(f):
            m = IV_RE.match(raw)
            if not m:
                continue
            fr, ent, model, res = int(m.group(1)), m.group(2), int(m.group(3)), int(m.group(4))
            prev = state.get(ent)
            if prev == 1 and res == 0:
                zero[ent] = (fr, idx, model, m.group(5))
            elif prev == 0 and res == 1:
                z = zero.pop(ent, None)
                if z and z[1] >= vislog_lines0 and fr - z[0] <= 30:
                    pulses.append((z[0], fr - z[0], ent, model, z[3]))
            state[ent] = res
    print("pulses (<=30 frames): %d" % len(pulses), flush=True)
    for fr, dur, ent, model, margins in pulses[:40]:
        print("  pulse frame=%d dur=%d ent=%s model=%d m=%s" % (fr, dur, ent, model, margins), flush=True)


def run(send, hold, trace=None, vislog=None):
    prepare_scene(send)
    if trace:
        try:
            send("fadetrace")
        except Exception:
            pass
    trace0 = _line_count(trace)
    vis0 = _line_count(vislog)
    t0 = time.time()
    send("key W down")
    time.sleep(hold)
    send("key W up")
    time.sleep(1.0)
    if trace:
        try:
            send("fadetrace")
        except Exception:
            pass
    st = _status(send)
    print("after %.1fs W: pos=%.2f,%.2f,%.2f spd=%.2f" %
          (time.time() - t0, st["pos"][0], st["pos"][1], st["pos"][2], st["spd"]), flush=True)
    report_events(trace, trace0, vislog, vis0)
    return st


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--attach", action="store_true", help="drive the game already listening on --port instead of starting one")
    ap.add_argument("--port", type=int, default=47990)
    ap.add_argument("--exe", help="the game executable (a launched run)")
    ap.add_argument("--iso", help="the disc image (a launched run)")
    ap.add_argument("--data", help="a data dir (a launched run; copied)")
    ap.add_argument("--save", default=None, help="a test save for gamectl.HiddenGame (default: none)")
    ap.add_argument("--hold", type=float, default=6.0, help="seconds W is held (default 6)")
    ap.add_argument("--out-dir", default=os.path.join("build", "run"), help="folder for the trace logs of a launched run")
    ap.add_argument("--trace", help="SA_FADETRACE file (attach mode)")
    ap.add_argument("--vislog", help="SA_VISDBG file (attach mode)")
    ap.add_argument("--keep", action="store_true", help="keep the scratch folder of a launched run")
    a = ap.parse_args()

    if a.attach:
        send = lambda c: gamectl.send(c, a.port, timeout=30.0)
        run(send, a.hold, a.trace, a.vislog)
        return
    if not (a.exe and a.iso and a.data):
        ap.error("a launched run needs --exe, --iso and --data (or use --attach --port PORT)")
    out = os.path.abspath(a.out_dir)
    os.makedirs(out, exist_ok=True)
    trace = os.path.join(out, "fadetrace.log")
    vislog = os.path.join(out, "visdbg.log")
    for p in (trace, vislog):
        try:
            os.remove(p)
        except OSError:
            pass
    env = {"PS2X_CAPTURE_SIZE": "1280x720", "SA_FADETRACE": trace, "SA_VISDBG": vislog}
    ini = ["iso=" + a.iso, "defaults.version=5", "graphics.lod_distance=100", "graphics.view_distance=100",
           "graphics.foliage_distance=75", "display.aspect=169", "display.frame_cap=60"]
    g = gamectl.HiddenGame(a.exe, a.iso, a.data, a.port, env=env, prefix="flicker_", save=a.save, keep=a.keep,
                           ini_lines=ini, ini_env=True, timeout=60.0)
    try:
        g.boot(300.0)
        run(g.send, a.hold, trace, vislog)
    finally:
        g.close()


if __name__ == "__main__":
    main()
