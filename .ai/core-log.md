## 1 COMMIT Unreleased 2026-12-18T13:40:01-07:00

#### Coming From:

Unreleased 45bb573

#### Purpose:

Record this session's Linux build and game-play verification, the 0.1.2 AppImage defect and its fix, and the upstream contributions in the fork's project memory and Linux documentation.

#### Outcome:

The fork cloned at `gta-sa-ps2-recompiled` (origin `aquasock/gta-sa-ps2-recompiled`, upstream `batinium/gta-sa-ps2-recompiled`, `main` at `45bb573`) built the game from the user's own disc, `Grand Theft Auto - San Andreas (USA) (v1.03).iso` (SLUS-20946, verified by `tools/sa_disc.py check`), with the distro clang 21.1.8 toolchain after installing the packages that `tools/build.py --check-deps` named (glslang-tools, FFmpeg and PipeWire development files, FreeType and fontconfig headers for the launcher): the first `--recompile` build took 6m23s (1347 steps, ThinLTO with the shipped profile), produced `build/sa` at 315,403,688 bytes with `build/sa.ini` naming the disc image, and the game ran from the launcher at 1920x1080 full screen and 60 fps with Alt+Enter toggling windowed and back and a clean F2 > Exit to launcher; the session logs are `build/logs/game-20261218-084300.log` through `game-20261218-085424.log`. The 0.1.2 Linux x64 AppImage (176,204,280 bytes, sha256 checked against the release's `SHA256SUMS.txt`) could not use a FUSE mount on this bench (`fusermount3: mount failed: Operation not permitted`) so it was extracted and run with `--appimage-extract-and-run`; `--check-deps`, `doctor`, the bundled launcher's `--self-test` and `sa_disc.py check` all passed, but `AppRun prepare` with the image as released failed at 609/1353 on `third_party/PS2Recomp/ps2xRuntime/include/runtime/ps2_vu1.h:332: error: unknown type name 'size_t'` because the fast VU1 parts and `ps2_vu1_fast.cpp` include that header first and the bundled Ubuntu 22.04 sysroot has libstdc++ 12, while the existing Linux `-include cstddef` workaround in `CMakeLists.txt` covered only `SA_VU1_SOURCES`. Extending that workaround to `_sa_fast_sources` and the runtime `ps2_vu1_fast.cpp` (commit `3c89455` on branch `fix/ps2_vu1_cstddef`, based on upstream `7cb1caa`; the header itself must stay untouched because `tools/pack_abi_check.py` hashes it into the pack interface id `c91e44be5dd8e24e`) made the AppImage build finish, and from that build the two boot movies decoded through the bundled static FFmpeg 7.1.2 with correct picture and audio (461 and 2661 pictures) and the game played for about eight minutes at 60 fps with no crash and a clean F2 > Quit. The session produced three items on `batinium/gta-sa-ps2-recompiled`: discussion #51 (a Linux x86-64 Device Reports post for Ubuntu 26.04.1, Core i7-14700F, RTX 4070 SUPER, driver 595.112.07), issue #52 (the AppImage build failure) and pull request #54 (the `CMakeLists.txt` fix; all twelve pre-merge gates passed and the source build re-verified at 596 steps). Two stutters of over a second after the intro on the AppImage build's first play, with `[gs-hw] 46 draw pipelines made ahead in 301.8 ms` in its log against 10.4 ms on the warm source build, were written up only in workspace notes outside the repository and deliberately not reported pending investigation; their cause is not established. `docs/LINUX.md` gained a "What was proven on a real Linux PC (2026-12-18)" subsection and `.ai/core-reference.md` was created from this session's verified facts; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry one of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible source paths only under Files Modified, and allowed Status values.

#### Next Steps:

Await the maintainer's response on issue #52, pull request #54 and discussion #51, and leave `docs/COMPATIBILITY.md` to the maintainer's report summary unless a Linux row for this machine is wanted; investigate the two post-intro stutters on the AppImage build on a warm driver cache before reporting anything, with `PS2X_PERF_LOG` and `PS2X_HW_LOG_PIPELINES=1` as recorded in the workspace note; still untested are the FUSE double-click path (blocked on this bench), the AppImage launcher window on a display, RecompLauncher, Wayland, a no-compiler machine, other GPUs and distributions and Steam Deck; the fork's `main` is eight commits past `v0.1.2` while upstream `main` is at `7cb1caa` (ten commits past `v0.1.2`) and has not been merged into the fork's `main`.

#### Files Modified:

- docs/LINUX.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 2 COMMIT Unreleased 2026-12-18T13:52:44-07:00

#### Coming From:

Unreleased 02226a1

#### Purpose:

Bring the fork's `main` up to date with upstream `main` and record the branch status in project memory.

#### Outcome:

`git merge --no-edit upstream/main` merged upstream's two commits (`97ff59a README: use of AI in this project` and `7cb1caa website: Google Search Console tag`) into fork `main` at `02226a1` in this merge commit, changing `README.md` (+8 lines, the AI-use note) and `site/index.html` (+1 line); there were no conflicts. `sh tools/hooks/pre-merge-gates.sh` passed all twelve gates on the merged tree (`docs`: 1436 links and mentions, 0 broken; `pack_abi` unchanged at `c91e44be5dd8e24e`). The branch `fix/ps2_vu1_cstddef` (commit `3c89455`, pushed to origin) was left in place because pull request #54 is still open with it as its head: deleting the branch now would close the pull request, so removal is deferred until #54 merges or is closed. `.ai/core-reference.md` UPR-001 was revised in place for the merged state; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry two of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible source paths only under Files Modified, and allowed Status values.

#### Next Steps:

Delete the branch `fix/ps2_vu1_cstddef` from the fork (local and `origin`) once pull request #54 is merged or closed; await the maintainer's response on issue #52, pull request #54 and discussion #51; otherwise the open items are unchanged from entry one.

#### Files Modified:

- README.md
- site/index.html

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 3 COMMIT Unreleased 2026-12-18T14:20:34-07:00

#### Coming From:

Unreleased ae25144

#### Purpose:

Record the investigation that traced the AppImage build's recurring stutters to the disc image on a USB hard disk and the resulting guidance in `docs/DISC.md`.

#### Outcome:

The stutter the operator saw after the intro on the 0.1.2 AppImage build was re-tested twice with the same AppImage-built binary and the user's saves copied into `rl/h/data/mc0`, with `PS2X_PERF_LOG` and `PS2X_HW_LOG_PIPELINES=1` recording: the first run (ISO on `/run/media/vash/BACKUPS/PS2/...iso`, a rotational USB disk `/dev/sdc`, WDC WD60EZRZ) showed `46 draw pipelines made ahead in 11.3 ms` and no mid-game pipeline creation, so the cold-shader hypothesis was dropped, while `perf-resume.csv` (10 minutes, 36,220 frames) had 12 frames with `game_ms` 456-661 ms and render, worker and gs times under 5 ms with `wait_ms` zero, several beside IOPAudio bank loads; `src/disc/iso_image.cpp` maps the ISO with `mmap(MAP_SHARED)` and `readBytes` is a `memcpy` from the mapping reached by `ps2_iop_host.cpp: readDiscSectors`, so an uncached page is a synchronous read on the game thread; `mincore` reported 11.1% of the ISO's 1,098,576 pages resident and an `O_DIRECT` random 1 MiB read from the USB disk took 650.9 ms cold and 9.2-19.5 ms after. The second run used an NVMe copy of the same ISO (`gta-appimage-test/sa-nvme.iso`, `cmp` identical, dropped from the page cache with `fadvise(DONTNEED)` before launch, `rl/h/sa.ini` `iso=` pointed at it): `perf-nvme.csv` (7 minutes, 25,028 frames) had 0 frames over 150 ms `game_ms`, a 16.666 ms median frame and no mid-game pipeline creation, and the operator reported no stutter and a perfect 60 fps through the next mission; the morning source-build run had been flat because the recompile had just read the whole image into the page cache. The stutter is our storage placement, not a defect of the project, and by the user's decision it was not reported to the maintainer. `docs/DISC.md` gained a "Where to keep the image" paragraph, `gta-sa-appimage-stutter-note.md` outside the repository was rewritten as resolved, and `.ai/core-reference.md` gained DISC-002 and a revised verification note on RUN-003; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry three of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible source paths only under Files Modified, and allowed Status values.

#### Next Steps:

No work remains for the stutter; the NVMe copy of the ISO (`gta-appimage-test/sa-nvme.iso`) and the USB original both exist and either can be used. The open upstream items are unchanged from entry two (issue #52, pull request #54 and discussion #51 awaiting the maintainer, branch `fix/ps2_vu1_cstddef` kept while #54 is open).

#### Files Modified:

- docs/DISC.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---
