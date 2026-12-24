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

## 4 COMMIT Unreleased 2026-12-18T20:07:11-07:00

#### Coming From:

Unreleased ce7f705

#### Purpose:

Bring the fork's `main` up to date with upstream `main` 526a24b, whose `eaac995` commit already fixes the 0.1.2 AppImage `size_t` build defect, and record the resulting upstream status.

#### Outcome:

`git fetch upstream` showed upstream `main` at `526a24b` (`v0.1.2-16-g526a24b`), six commits past `7cb1caa` (`eaac995`, `e2e86f4`, `25ae34c`, `efe6405`, `cd52d69`, `526a24b`), and `git merge --no-edit upstream/main` merged it into fork `main` at merge commit `fc23a47` over `ce7f705` with no conflicts and 122 files changed; commit `eaac995` adds a global Linux-only `add_compile_options('$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include cstddef>')` at CMakeLists.txt lines 16-21 covering every C++ target including `ps2_vu1_fast.cpp` and the generated `vu1_fast_part*.cpp`, so it fixes issue #52 and supersedes the targeted extension in pull request #54 (`3c89455`, still open with its branch kept). `sh tools/hooks/pre-merge-gates.sh` passed all twelve commit gates on the merged tree (`docs`: 1466 links and mentions, 0 broken; `pack_abi` unchanged at `c91e44be5dd8e24e`). `.ai/core-reference.md` revised PKG-002, REP-002 and UPR-001 in place for the upstream fix and the new upstream state; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry four of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible source paths only under Files Modified, and allowed Status values.

#### Next Steps:

Pull request #54 is now redundant with upstream commit `eaac995`: flag the duplication to the maintainer or close the pull request if the user chooses, and delete the `fix/ps2_vu1_cstddef` branch from the fork only after #54 is merged or closed. The upstream items discussion #51 and issue #52 remain open awaiting the maintainer; no other work remains for this merge.

#### Files Modified:

- CMakeLists.txt
- THIRD_PARTY_NOTICES.md
- docs/AGENT_MODDING.md
- docs/CLEO.md
- docs/CONTROLS.md
- docs/FEATURES.md
- docs/ICON_PACKS.md
- docs/MODS.md
- docs/MOD_CATALOGUE.md
- docs/MOD_INDEX.md
- docs/MOD_PACKS.md
- docs/PERFORMANCE.md
- docs/PS2RECOMP_PATCHES.md
- docs/README.md
- docs/features.json
- docs/icon-pack-template.zip
- launcher/data/mods/gta-dark-knight-begins.json
- launcher/lang/de.lang
- launcher/lang/en.lang
- launcher/lang/es.lang
- launcher/lang/fr.lang
- launcher/lang/id.lang
- launcher/lang/it.lang
- launcher/lang/pl.lang
- launcher/lang/pt-BR.lang
- launcher/lang/ru.lang
- launcher/lang/tr.lang
- launcher/model/mod_packs.cpp
- launcher/model/mod_packs.h
- launcher/model/mod_packs_data.h
- launcher/model/mods_native.cpp
- launcher/model/tasks.h
- launcher/model/tasks_core.cpp
- launcher/screens/mod_packs.cpp
- launcher/screens/mod_packs.h
- launcher/screens/mods.cpp
- site/features.html
- src/game/sa_addr.h
- src/game/sa_cleo.cpp
- src/game/sa_controls.cpp
- src/game/sa_controls.h
- src/game/sa_ee_anim.h
- src/game/sa_ee_check.h
- src/game/sa_ee_native.cpp
- src/game/sa_ee_native.h
- src/game/sa_ee_scene.cpp
- src/game/sa_mod_datafiles.cpp
- src/game/sa_mod_install.cpp
- src/game/sa_mod_install.h
- src/game/sa_modmgr.cpp
- src/game/sa_mods.cpp
- src/game/sa_timing.cpp
- src/game/sa_touch.cpp
- src/platform/CMakeLists.txt
- src/platform/touch/embed_icons.cmake
- src/platform/touch/icons/CREDITS.md
- src/platform/touch/icons/action.svg
- src/platform/touch/icons/aim.svg
- src/platform/touch/icons/behind.svg
- src/platform/touch/icons/brake.svg
- src/platform/touch/icons/camera.svg
- src/platform/touch/icons/crouch.svg
- src/platform/touch/icons/enter.svg
- src/platform/touch/icons/exit.svg
- src/platform/touch/icons/fire.svg
- src/platform/touch/icons/fire_gun.svg
- src/platform/touch/icons/fire_heavy.svg
- src/platform/touch/icons/fire_melee.svg
- src/platform/touch/icons/fire_rifle.svg
- src/platform/touch/icons/fire_shotgun.svg
- src/platform/touch/icons/fire_smg.svg
- src/platform/touch/icons/fire_sniper.svg
- src/platform/touch/icons/fire_spray.svg
- src/platform/touch/icons/fire_thrown.svg
- src/platform/touch/icons/gas.svg
- src/platform/touch/icons/h_brake.svg
- src/platform/touch/icons/horn.svg
- src/platform/touch/icons/jump.svg
- src/platform/touch/icons/look_l.svg
- src/platform/touch/icons/look_r.svg
- src/platform/touch/icons/mission.svg
- src/platform/touch/icons/pause.svg
- src/platform/touch/icons/radio.svg
- src/platform/touch/icons/sprint.svg
- src/platform/touch/icons/thrust.svg
- src/platform/touch/icons/weapon.svg
- src/platform/touch/layouts/default.json
- src/platform/touch/touch.cpp
- src/platform/touch/touch.h
- src/platform/touch/touch_controller.cpp
- src/platform/touch/touch_controller.h
- src/platform/touch/touch_icon_pack.cpp
- src/platform/touch/touch_icon_pack.h
- src/platform/touch/touch_icons.cpp
- src/platform/touch/touch_icons.h
- src/platform/touch/touch_internal.h
- src/platform/touch/touch_layout.cpp
- src/platform/touch/touch_layout.h
- src/platform/touch/touch_overlay.cpp
- src/settings/settings_layout.cpp
- src/ui/lang/de.lang
- src/ui/lang/en.lang
- src/ui/lang/es.lang
- src/ui/lang/fr.lang
- src/ui/lang/pt-BR.lang
- src/ui/lang/tr.lang
- tests/anim_native/anim_native_test.cpp
- third_party/PS2Recomp/ps2xRuntime/host_include/runtime/ps2_chain_async.h
- third_party/PS2Recomp/ps2xRuntime/src/lib/Kernel/EeScheduler.cpp
- third_party/PS2Recomp/ps2xRuntime/src/lib/ps2_memory.cpp
- third_party/PS2Recomp/ps2xRuntime/src/lib/ps2_runtime.cpp
- third_party/PS2Recomp/ps2xTest/src/ps2_chain_async_tests.cpp
- tools/anim_native_check.py
- tools/chain_async_check.py
- tools/datafiles_check.py
- tools/ee_verify_check.py
- tools/i18n.py
- tools/launcher_mods_mobile_check.py
- tools/mod_packs.py
- tools/mods.py
- tools/mods_parity_check.py
- tools/pair_natives.py

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 5 COMMIT Unreleased 2026-12-18T20:20:17-07:00

#### Coming From:

Unreleased 4cb75c8

#### Purpose:

Close pull request #54 as superseded by upstream commit `eaac995` and leave a note explaining why.

#### Outcome:

`gh pr comment 54 --repo batinium/gta-sa-ps2-recompiled` posted the note "Superseded by upstream commit eaac995 (merged in 526a24b), which fixes the same 0.1.2 AppImage size_t build failure more generally with a Linux-only global C++ -include cstddef compile option in CMakeLists.txt. Closing this pull request; no further action needed." and `gh pr close 54 --repo batinium/gta-sa-ps2-recompiled` closed the pull request; `gh pr view 54 --json state,closedAt,comments` returned state CLOSED, closedAt 2026-12-19T03:20:04Z and the aquasock comment present, while `gh issue view 52` returned state OPEN. The branch `fix/ps2_vu1_cstddef` remains in the fork pending a decision on deletion; `.ai/core-reference.md` revised PKG-002, REP-002 and UPR-001 in place for the closure, and the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry five of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values.

#### Next Steps:

Delete the branch `fix/ps2_vu1_cstddef` from the fork (local and `origin`) if the user wants it gone now that pull request #54 is closed; issue #52 and discussion #51 remain open awaiting the maintainer.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 6 COMMIT Unreleased 2026-12-18T20:30:27-07:00

#### Coming From:

Unreleased 15e9ce2

#### Purpose:

Test item 8 of `docs/LINUX.md` on an old glibc, add an early glibc 2.35 check to the AppImage's `AppRun`, and open upstream pull request #59.

#### Outcome:

Item 8 of `docs/LINUX.md`'s "What to try on a real Steam Deck (and a Linux PC)" was tested with the extracted 0.1.2 x64 AppImage in an Ubuntu 20.04.5 base rootfs (glibc 2.31) under `bwrap`: the released image's `AppRun` let `--version` create the data home and copy the source and exit 0, `--check-deps` and `doctor` reported the bundled compiler usable although `readelf -V` showed `clang` and `ld.lld` require `GLIBC_2.34` and `GTASALauncher` requires `GLIBC_2.35`, and `prepare --game=<iso>` left a 271 MB data folder and failed configuring the shader compilers with `LINKER_TYPE 'LLD' is unknown or not supported by this toolchain.` while the `GLIBC_2.34` error stayed in `CMakeConfigureLog.yaml`. `tools/appimage/AppRun` now checks `getconf GNU_LIBC_VERSION` (falling back to `ldd --version`) before writing the data home and exits 1 with a message naming the found and required glibc version when below 2.35 or unknown; `tests/tools/test_appimage_glibc.py` (5 tests) covers refusals, pass boundaries and the fallback, and `docs/LINUX.md` notes the early refusal. With the patched `AppRun` in the same rootfs all five commands exited 1 with the message and created no data folder, and on this host (glibc 2.43) `--version`, `--check-deps` and `doctor` still succeeded; the new unit test passed 5/5, `sh tools/hooks/pre-merge-gates.sh` passed all twelve gates on the PR branch (`docs`: 1460 links and mentions, 0 broken) and on `main` (`docs`: 1471 links and mentions, 0 broken), with `pack_abi` at `c91e44be5dd8e24e` in both, while the full `python3 -m unittest discover -s tests/tools -q` had 193 passing tests and one unrelated failure (`test_utf8_paths.test_sa_paths_prints_any_path`) because this machine has no `en_US.ISO8859-1` locale. Commit `d1c7d0d` on branch `fix/appimage-glibc-check` was pushed to `origin` and upstream pull request #59 was opened with the three files; the same changes were applied onto `main` with this entry. The core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry six of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible source paths only under Files Modified, and allowed Status values.

#### Next Steps:

Await the maintainer on pull request #59, issue #52 and discussion #51; keep the branch `fix/appimage-glibc-check` while #59 is open, and the branch `fix/ps2_vu1_cstddef` still exists in the fork. The old-glibc refusal was tried in an Ubuntu 20.04 rootfs, not on a real old-glibc desktop or the ARM64 AppImage; the rest of the `docs/LINUX.md` checklist remains open. The full Python test run's unrelated `test_utf8_paths.test_sa_paths_prints_any_path` failure from the missing `en_US.ISO8859-1` locale on this machine was not addressed.

#### Files Modified:

- docs/LINUX.md
- tests/tools/test_appimage_glibc.py
- tools/appimage/AppRun

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 7 COMMIT Unreleased 2026-12-18T21:59:22-07:00

#### Coming From:

Unreleased f7b09e6

#### Purpose:

Investigate the palm and tree flicker reported as upstream issue #58 and record the current unconfirmed status of the fix attempt.

#### Outcome:

The flicker was reproduced on this bench at 100% detail and view distance and 75% foliage distance: analysis of the uploaded 30 fps video `/home/vash/Desktop/sa_20261219-052000_2.mp4` showed a distant palm pair vanishing for frames 129-134 (about 0.2 s) and returning at frame 135, and the operator confirmed the same behaviour on palms and large deciduous trees. The first hypothesis, that an EE checkpoint inside `SetupEntityVisibility` ended the foliage wrapper's scaled call early while the camera and `LODDistMultiplier` were restored under it, led to `SA_FOLIAGE_DEFER` checkpoint deferral around `g_origSetup` in `src/game/sa_foliage.cpp`; the rebuilt game still flickered for the operator, so that hypothesis is not confirmed. A diagnostic switch `SA_VISDBG=<file>` was added to `src/game/sa_ee_scene.cpp` logging native and fallback `IsOnScreen` (`IV`/`IVG`) and `IsOccluded` (`OC`/`OCF`/`OCG`) answers for model ids 615-906. In the operator's windowed 1280x720 run (`/tmp/visdbg-user.log`, 79,352 lines over 4,487 frames), native `IsOnScreen` (0x231500) flipped visible/invisible 103 times for vegetation, `IsOccluded` returned 0 throughout, only entities `00ef9f38` (id 714) and `00f6de70` logged the occlusion fallback (85 `OCF`/`OCG` pairs, game answer 0), and 20 short `IsOnScreen` pulses appeared (for example frames 3699-3763 for several palms and `00f73dd0`; `/tmp/flicker-cam-user.csv` showed the walk camera mode 4 turning there and vehicle `LODDistMultiplier` varying between 0.808 and 1.000 in the last stretch). The flicker therefore tracks the game's own frustum test `CEntity::GetIsOnScreen` (0x231500) rather than occlusion or the foliage checkpoint; `sh tools/hooks/pre-merge-gates.sh` passed all 12 gates after replacing a literal in the diagnostic with `PS2_RAM_SIZE`, and `python3 tools/build.py` rebuilt `build/sa`. The core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry seven of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible source paths only under Files Modified, and allowed Status values.

#### Next Steps:

Determine why `IsOnScreen` alternates near the edge of the square 70-degree view frustum for distant vegetation (and possibly other objects) while the operator is turning or driving, using `SA_VISDBG` and `/tmp/flicker-cam-user.csv`; the checkpoint-deferral change in `src/game/sa_foliage.cpp` did not fix it and should be kept or reverted once a real cause is found. The temporary `SA_VISDBG` logging stays env-gated; upstream issue #58 remains unaddressed publicly and PR #59, issue #52 and discussion #51 are unchanged.

#### Files Modified:

- src/game/sa_ee_scene.cpp
- src/game/sa_foliage.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: FAIL

---

## 8 COMMIT Unreleased 2026-12-18T22:12:52-07:00

#### Coming From:

Unreleased bf4b44a

#### Purpose:

Investigate why `CEntity::GetIsOnScreen` alternates for distant vegetation during the issue #58 flicker.

#### Outcome:

`src/game/sa_ee_scene.cpp` now has a temporary `visDbgIV` detail line under `SA_VISDBG` that records, for each vegetation `IsOnScreen` call, the camera-space centre, collision-sphere radius, near and far clip values and the four side-plane margins; `python3 tools/build.py` rebuilt `build/sa` and `sh tools/hooks/pre-merge-gates.sh` passed all 12 gates. A 30 s hidden drive at 100% detail, view and foliage distances on `/tmp/flicker_route.txt` produced `/tmp/visdbg9.log` (47,293 lines, 120 vegetation entities): 135 visible/invisible transitions (100 visible to invisible, 35 invisible to visible), and the 100 visible-to-invisible transitions failed the side planes (46 side 1, 41 side 0, 10 side 3) or the near plane (2 near, 1 near with side 0), never the far plane; 14 short pulses had side margins crossing zero by small amounts (for example 0.8, 0.6, -0.26). The earlier operator log `/tmp/visdbg-user.log` similarly had 105 transitions and pulses around frames 3699-3763 while `/tmp/flicker-cam-user.csv` showed camera turning and `LODDistMultiplier` between 0.808 and 1.000. Thus the alternation is genuine frustum-side boundary crossing in the game's own `GetIsOnScreen` test rather than occlusion, the far clip or the foliage checkpoint deferral; why the same vegetation repeatedly crosses the boundary while the camera moves remains open, and an `SA_EE_VERIFY=1` A/B run was canceled before reporting. The core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry eight of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible source paths only under Files Modified, and allowed Status values.

#### Next Steps:

Determine why the camera/frustum crosses the same distant vegetation repeatedly around the side-plane boundary (compare with `SA_VISIBLE_NATIVE=0` or complete the `SA_EE_VERIFY=1` check, and inspect the camera/view matrix and `CDraw::CalculateAspectRatio` Hor+ path); the flicker is unfixed and the checkpoint-deferral change in `src/game/sa_foliage.cpp` should be kept or reverted once the real cause is known. The `SA_VISDBG` detail logging stays env-gated, upstream issue #58 is still open, and PR #59, issue #52 and discussion #51 are unchanged.

#### Files Modified:

- src/game/sa_ee_scene.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: FAIL

---

## 9 COMMIT Unreleased 2026-12-19T08:57:52-07:00

#### Coming From:

Unreleased 85db966

#### Purpose:

Test the v0.1.3-preview1 Linux x64 AppImage that upstream published in response to issue #52 on this bench.

#### Outcome:

Upstream published the test release v0.1.3-preview1 (tag commit 4de4253, 'Version 0.1.3 for the test builds; source of 0.1.3 preview 1') on 2026-12-19, and batinium commented on upstream issue #52 at 15:17:07Z that the build has the requested fix and pull request #59 (merged upstream at 12:03:40Z as b9dbc1c) and asked for a run on this PC; the release's only asset is GTA-SA-PS2-Recompiled-0.1.3-preview1-Linux-x64.AppImage, 176,396,792 bytes, sha256 05f58a43ff25dc94616753b7ecb4a187ed113ecbba9f90b08844b36f6015851e. On this bench the image was downloaded to /run/media/vash/GIT/gta-appimage-test/preview1, verified against its .sha256, extracted with --appimage-extract because FUSE is unavailable, and run with a fresh SA_HOME at /run/media/vash/GIT/gta-appimage-test/preview1/rl/h: AppRun --version printed '0.1.3-preview1', --check-deps reported all build dependencies found, doctor returned ok, and the bundled GTASALauncher --self-test passed; AppRun prepare --game=/run/media/vash/GIT/gta-appimage-test/sa-nvme.iso --data=/run/media/vash/GIT/gta-appimage-test/preview1/rl completed in 4m43s (1356 steps) with '[build] ok' and '[prepare] ready', produced sa of 316,009,448 bytes with recomplauncher-ready.txt, and did not hit the 0.1.2 ps2_vu1.h:332 size_t failure. The operator played a 399 s session that reached the save '1  Big Smoke.b' in the data home's data/mc0/BASLUS-20946GTA50000 and exited cleanly through the trainer quit, then a 1219 s session started with the preview AppImage's AppRun play step that autosaved three times and exited cleanly with '[run] window close requested', and reported the play as 'played perfect. pass'; the run logs are game-20261219-082811.log and game-20261219-083615.log under /run/media/vash/GIT/gta-appimage-test/preview1/rl/h/logs, with no crash or fatal error lines. `sh tools/hooks/pre-merge-gates.sh` passed all 12 gates before commit, and `.ai/core-reference.md` gained PKG-005, revised PKG-002, PKG-004 and UPR-001 in place for the preview image, the merged PR #59, upstream main 4de4253 and the issue #52 comment; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry nine of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values.

#### Next Steps:

Post a reply to upstream issue #52 with the v0.1.3-preview1 result once the user approves; merge upstream main 4de4253 into the fork's main and re-run the gates, and delete the now-unneeded fork branches fix/ps2_vu1_cstddef and fix/appimage-glibc-check once approved; the issue #58 palm and tree flicker investigation from entry 8 remains open, with upstream issue #58 still open.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

---

## 10 COMMIT Unreleased 2026-12-19T10:23:50-07:00

#### Coming From:

Unreleased ae1b2d4

#### Purpose:

Reply to upstream issue #52 with the v0.1.3-preview1 test result that the maintainer asked for.

#### Outcome:

`gh issue comment 52 --repo batinium/gta-sa-ps2-recompiled` posted the v0.1.3-preview1 test result (https://github.com/batinium/gta-sa-ps2-recompiled/issues/52#issuecomment-7871419476): on the same Ubuntu 26.04.1 / i7-14700F / RTX 4070 SUPER PC with glibc 2.43, the sha256-verified x64 preview AppImage extracted and run because FUSE is not permitted, `--version` printed `0.1.3-preview1`, `--check-deps`, `doctor` and the bundled launcher `--self-test` passed, `AppRun prepare --game=<iso>` completed 1356 steps in 4m43s with `[build] ok` and `Ready to play` and no 609/1353 `size_t` failure, and two play sessions (about 7 and 20 minutes) ran at 1920x1080 on Vulkan with the first mission played through, a memory-card save, autosaves and clean exits; the comment names the untested ARM64 AppImage, Steam Deck, real old-glibc desktop and FUSE launch. `gh issue view 52` returned state OPEN with both comments (batinium's request and the aquasock reply). `.ai/core-reference.md` UPR-001 was revised in place for the posted comment; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry ten of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values, and `sh tools/hooks/pre-merge-gates.sh` passed all 12 gates.

#### Next Steps:

Await the maintainer's response on issue #52; merge upstream main 4de4253 into the fork's main and re-run the gates, and delete the now-unneeded fork branches fix/ps2_vu1_cstddef and fix/appimage-glibc-check once approved; the issue #58 palm and tree flicker investigation from entry 8 remains open.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 11 COMMIT Unreleased 2026-12-19T10:48:58-07:00

#### Coming From:

Unreleased 5a84550

#### Purpose:

Merge upstream main 4de4253 into the fork's main and delete the two contribution branches that are no longer needed.

#### Outcome:

`git merge --no-edit upstream/main` merged upstream's 18 commits (526a24b..4de4253, including PR #59's merge b9dbc1c, `9b465d8`'s liburing AppImage fix, the 0.1.3 VERSION/NEWS bump and the Project Props and Mods page work) into fork `main` at merge commit `08f3a21` over `5a84550`, 155 files changed; the only conflict was an add/add in `tests/tools/test_appimage_glibc.py` where the fork's two separate tests met upstream `fbe5fdc`'s single loop, resolved by taking upstream's version, and `python3 -m unittest tests/tools/test_appimage_glibc.py -v` passed 4 tests. `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates on the merged tree (upstream added `package_paths`, 24 CMake files, 0 problems; `docs`: 1488 links and mentions, 0 broken; `pack_abi`: `c91e44be5dd8e24e`), `git push origin main` pushed `08f3a21`, and `git branch -d fix/appimage-glibc-check`, `git branch -D fix/ps2_vu1_cstddef` and `git push origin --delete fix/ps2_vu1_cstddef fix/appimage-glibc-check` deleted both branches so that `git ls-remote --heads origin` lists only `refs/heads/main`. `python3 tools/build.py` rebuilt `build/sa` from the merged source in 148 steps and 49 s (`[build] ok: build/sa (optimised: ThinLTO + profile-guided)`, 316,067,960 bytes, version 0.1.3, commit `08f3a21`), and the operator played it through the next mission, saved to the memory card (`2  Ryder.b` in `~/.local/share/GTASARecomp/SA/mc0/BASLUS-20946GTA50000`, plus quicksaves `mission-20261219-104719.sav` and `auto-20261219-104723.sav`), and exited cleanly at 430 s (`[trainer] Quit the game: done`, `[run] window close requested`), reporting it played perfect; the run log is `build/logs/game-20261219-104048.log`. `.ai/core-reference.md` revised REP-001 for the 13-gate set and UPR-001 for the merge and deleted branches; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry eleven of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible source paths only under Files Modified, and allowed Status values.

#### Next Steps:

Await the maintainer's response on issue #52 and the final 0.1.3 release; the issue #58 palm and tree flicker investigation from entry 8 remains open.

#### Files Modified:

- CMakeLists.txt
- CONTRIBUTING.md
- NEWS
- VERSION
- docs/ACHIEVEMENTS.md
- docs/AGENT_MODDING.md
- docs/CONTROLS.md
- docs/HELPERS.md
- docs/ICON_PACKS.md
- docs/IOS.md
- docs/LANGUAGES.md
- docs/LAUNCHER.md
- docs/MODS.md
- docs/MODS_MAPS.md
- docs/MOD_CATALOGUE.md
- docs/MOD_INDEX.md
- docs/MOD_PACKS.md
- docs/MULTIPLAYER.md
- docs/PERFORMANCE.md
- docs/PRIVACY.md
- docs/PS2RECOMP_PATCHES.md
- docs/RELEASING.md
- docs/SETTINGS.md
- launcher/CMakeLists.txt
- launcher/data/mods/gta-dark-knight-begins.json
- launcher/data/mods/project-props.json
- launcher/lang/de.lang
- launcher/lang/en.lang
- launcher/lang/es.lang
- launcher/lang/fr.lang
- launcher/lang/id.lang
- launcher/lang/it.lang
- launcher/lang/pl.lang
- launcher/lang/pt-BR.lang
- launcher/lang/ru.lang
- launcher/lang/tr.lang
- launcher/model/mod_packs.cpp
- launcher/model/mod_packs.h
- launcher/model/mod_packs_data.h
- launcher/model/tasks.h
- launcher/model/tasks_core.cpp
- launcher/model/tasks_update.cpp
- launcher/screens/mod_keys.cpp
- launcher/screens/mod_keys.h
- launcher/screens/mod_packs.cpp
- launcher/screens/mod_packs.h
- launcher/screens/mod_profiles.cpp
- launcher/screens/mod_profiles.h
- launcher/screens/mods.cpp
- site/catalogue.json
- src/game/sa_achievements_tables.h
- src/game/sa_addr.h
- src/game/sa_controls.cpp
- src/game/sa_fontfill.h
- src/game/sa_imgtxd.h
- src/game/sa_keymap.cpp
- src/game/sa_limits.cpp
- src/game/sa_limits.h
- src/game/sa_mapcol.cpp
- src/game/sa_mapmenu.cpp
- src/game/sa_mapmenu.h
- src/game/sa_mapmods.cpp
- src/game/sa_menu_tabs.cpp
- src/game/sa_menu_tabs.h
- src/game/sa_mod_datafiles.cpp
- src/game/sa_mod_install.cpp
- src/game/sa_modconv.cpp
- src/game/sa_modconv.h
- src/game/sa_moddraw.cpp
- src/game/sa_modkeys.cpp
- src/game/sa_modkeys_files.h
- src/game/sa_modmgr_ui.cpp
- src/game/sa_mods.cpp
- src/game/sa_mods.h
- src/game/sa_mods_merge.cpp
- src/game/sa_net.cpp
- src/game/sa_newids.cpp
- src/game/sa_popscale.h
- src/game/sa_population.cpp
- src/game/sa_spawnguard.cpp
- src/game/sa_texmod.cpp
- src/game/sa_texmod.h
- src/game/sa_timing_scriptcam.cpp
- src/game/sa_toolkeys.cpp
- src/game/sa_touch.cpp
- src/game/sa_trainer.cpp
- src/game/sa_trainer.h
- src/game/sa_trainer_menu.inc
- src/game/sa_vk.h
- src/game/sa_wideids.h
- src/main.cpp
- src/platform/touch/touch.cpp
- src/platform/touch/touch.h
- src/platform/touch/touch_controller.cpp
- src/platform/touch/touch_controller.h
- src/platform/touch/touch_editor.cpp
- src/platform/touch/touch_editor.h
- src/platform/touch/touch_internal.h
- src/platform/touch/touch_overlay.cpp
- src/platform/touch/touch_slots.cpp
- src/platform/touch/touch_slots.h
- src/render/CMakeLists.txt
- src/rhi/d3d11/rhi_d3d11.cpp
- src/settings/settings_layout.cpp
- src/ui/lang/de.lang
- src/ui/lang/en.lang
- src/ui/lang/es.lang
- src/ui/lang/fr.lang
- src/ui/lang/pt-BR.lang
- src/ui/lang/tr.lang
- src/ui/prompts_menus.cpp
- src/ui/settings_menu.cpp
- src/util/update_apply.cpp
- tests/fontfill/fontfill_check.cpp
- tests/tools/test_appimage_glibc.py
- tests/tools/test_guardrails.py
- tests/tools/test_guest_names.py
- tests/tools/test_package_paths.py
- tests/tools/test_profile_tree.py
- tests/tools/test_setup_report.py
- tests/touch/touch_check.cpp
- tests/update/update_apply.cpp
- tools/aimstart_check.py
- tools/appimage/AppRun
- tools/appimage/container_checks.sh
- tools/appimage_update_check.py
- tools/build.py
- tools/datafiles_check.py
- tools/f2_layout_check.py
- tools/fontfill_check.py
- tools/gamectl.py
- tools/guestdb.py
- tools/guestfn.py
- tools/launcher_mod_profiles_check.py
- tools/launcher_mods_mobile_check.py
- tools/launcher_mods_touch_check.py
- tools/limits_log_check.py
- tools/mod_packs.py
- tools/mod_packs_check.py
- tools/mods.py
- tools/net_hard_check.py
- tools/package_paths_check.py
- tools/popscale_check.py
- tools/privacy_hosts_check.py
- tools/profile_tree.py
- tools/relocate_tables.py
- tools/run_gates.py
- tools/sa_paths.py
- tools/source_times.py
- tools/tests/limits_log_test.cpp
- tools/tests/mapmods_test.cpp
- tools/tests/modconv_test.cpp
- tools/tests/popscale_test.cpp
- tools/toolchain.py
- tools/update_handoff.py

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

---

## 12 COMMIT Unreleased 2026-12-19T13:09:12-07:00

#### Coming From:

Unreleased 9643667

#### Purpose:

Continue the issue #58 investigation to find out why distant vegetation flickers in normal play while the same trees render and fade correctly in the free camera.

#### Outcome:

Analysis of the operator's windowed 1280x720 run with Hor+ on (`/tmp/visdbg-user2.log`, 75 s, build `08f3a21`, 63 vegetation entities, 49,384 `IsOnScreen` calls) found 312 answer flips (173 visible-to-invisible, 139 back), 70 isolated short pulses of 30 frames or less, and visible-to-invisible failures at side plane 1 (97), side plane 0 (61), side plane 3 (3) or near (1), never far; fitting the plane coefficients from the log gave half-angle tangent 0.9336 for the horizontal and vertical sides (tan 35 degrees x 4/3, the Hor+ widening) and every short pulse was at the left or right screen edge. With `SA_HORPLUS=0` the same flicker persisted (`/tmp/visdbg-horoff.log`, 147 s, 114 entities, 107,062 calls, 289 flips: side 1 89, side 0 74, side 3 15, near 1), so Hor+ is ruled out; with `graphics.foliage_distance=100` so that the foliage wrapper is inactive (`/tmp/visdbg-foliage100.log`, 328 entities, 230,774 calls, 764 flips: side 0 245, side 1 253, near 3) it also persisted, so the wrapper is ruled out; `SA_EE_VERIFY=1` on a hidden route drive reported `on screen: 43328 runs, 76 whole, 0 differed`, ruling out the native reimplementation. The issue video frames show the anomaly is a mid-view unload and reload: the right palm is full at frame 128, gone in one frame at 129, ghosts from alpha through frames 130-134 and is full at 135 (the left palm repeats at 139->140 gone, 141-145 ghost, 146 full), whereas the PS2 reference clip (BenedictPlays, 33:21-33:25, downloaded with yt-dlp) fades a palm in smoothly over about 12-15 frames with no cut. In the trainer free camera (`trainer freecam 1`, `camHook` after `CCam::Process`) the operator could not reproduce the flicker at all while flying fast around the city and the row of palms faded progressively; the captured pose is source 2996.053,-1983.423,25.593, front -0.938,0.347,0.010, up 0.010,-0.004,1.000, yaw 13.78 (unwrapped), active camera FOV 70.0, CDraw FOV 70.0, LODDistMultiplier 1.0, GenerationDistMultiplier 1.25, far clip 450.1, `CRenderer::ms_vecCameraPosition` 0x703B80 equal to the free camera source, side planes edge0 (0.7310,-0.6824), edge1 (-0.7310,-0.6824), edge2 (-0.4777,-0.5117), edge3 (-0.4777,0.5117), saved in `/tmp/freecam-pose.json`. In a hidden normal-drive run the active camera FOV (cam+0xB4) varied with speed between 50.28 and 70.14 degrees while `LODDistMultiplier` stayed 1.0; with `SA_MODEL_MEM=0` (PS2 13.23 MB budget) a hidden drive showed lru=142 removals, thrash=12 and up to 73 models fading at once, while the operator's +24 MB runs log `lru removed 0` (stream 21.2/37.2 MB) and still flicker. `.ai/core-reference.md` RUN-004 was revised in place; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry twelve of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

Find why normal gameplay drops and reloads a vegetation model mid-view (restarting the alpha fade) while the free camera does not; capture the model alpha byte (CBaseModelInfo +0x0C) and streaming load state next to SA_VISDBG during a normal drive, compare the active camera FOV / LODDistMultiplier / CCam state in normal play (FOV varied 50.28-70.14 with speed, LODDistMultiplier 1.0) against the free camera (FOV fixed 70, LODDistMultiplier 1.0), and use the saved free camera pose in `/tmp/freecam-pose.json`; upstream issue #58 remains open.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 13 COMMIT Unreleased 2026-12-19T13:44:21-07:00

#### Coming From:

Unreleased 64c5d58

#### Purpose:

Post the issue #58 investigation bisect to upstream, using the operator's own normal-camera and free-camera clips instead of the reporter's video.

#### Outcome:

The operator's two clips were analysed and the draft in `/home/vash/issue58-draft.md` rewritten to use them: `Standard_FOLIAGE-FLICKER.mp4` (1280x720, 60 fps, 7.000 s, 420 frames, the 0-45-0-52 OBS cut renamed) shows a palm on the left of the freeway ramp fully drawn at frame 326 (5.42 s), gone in one frame at 327, back as a translucent ghost at 328 and ramping to full opacity over about 33 frames (0.55 s; crown-box p10 luma 66 -> 146 -> 161 -> 60 at frame 361), with other palms fading in normally without a cut; `Free-Cam_CORRECT.mp4` (1280x720, 60 fps, 23.45 s, 1407 frames, pause map at 0-5 s and 20.5-23.5 s, freecam over East Beach/stadium in between) was scanned frame by frame and had no single-frame vegetation drops (dark-mass jumps only at the map/3D transitions at frames 266 and 1239). The draft's "are attached" wording was changed to "show it" because the operator uploads the clips separately; `gh issue comment 58 --repo batinium/gta-sa-ps2-recompiled --body-file /home/vash/issue58-draft.md` posted it as https://github.com/batinium/gta-sa-ps2-recompiled/issues/58#issuecomment-7874399868 (aquasock, 2026-12-19T20:44:14Z) and `gh issue view 58` returned state OPEN with that one comment. Before posting, `git fetch upstream` showed no new upstream commits and `gh issue view 58` no comments on the issue; upstream main is still 4de4253. `.ai/core-reference.md` UPR-001 was revised in place; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry thirteen of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

Await the maintainer's response on issue #58; the operator uploads the two clips as a separate comment on the issue; the model alpha byte (CBaseModelInfo +0x0C) and streaming state capture during a normal drive remains open from entry 12.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 14 COMMIT Unreleased 2026-12-19T15:29:09-07:00

#### Coming From:

Unreleased 58d159b

#### Purpose:

Add the issue #58 foliage fade and streaming trace and commit the deterministic reproduction script for the recorded Idlewood spot.

#### Outcome:

Added `src/game/sa_fadetrace.{h,cpp}` and its install in `src/main.cpp`: `SA_FADETRACE=<file>` hooks `CCamera::Process` (per-frame camera, FOV, LOD, memory, visibility and player state), records every CBaseModelInfo +0x0C alpha change and streaming state change of vegetation model ids 615-906 with the entity position, and logs `RequestModel`, `RemoveModel`, `LoadScene`, `RemoveBuildingsNotInArea`, `MakeSpaceFor`, `RemoveLeastUsedModel` and `DeleteRwObjectsBehindCamera` calls with their caller return addresses; the `fadetrace` command flushes the file and reports the frame count, and nothing is hooked unless the variable is set. Added `tools/foliage_flicker_repro.py`: it turns ambient traffic off (poking CCarCtrl::MaxNumberOfCarsInUse 0x665138 to 0), sets 22:28 sunny, places the Blade (model 536) at the operator-recorded spot 2344.24,-1743.34,13.27 facing north (forward 0.020186,0.999710), clears the vehicles around it with `trainer clear 500`, waits for the safe teleport to settle and holds W for 6 s; it starts a hidden run with SA_FADETRACE and SA_VISDBG logs or attaches to a listening game with `--attach` and prints the fade, streaming and short IsOnScreen events after the drive starts. `python3 tools/build.py` rebuilt build/sa as optimised ThinLTO plus profile-guided (exit 0). The operator ran the scripted 6 s W drive in a windowed run with both traces and reported "beautiful. it worked perfect :)" and that multiple trees flickered during the W run; `/tmp/fadetrace-user5.log` records model 714 requested by ScanSectorList_Sub (0x272944) at frame 2558, loaded at frame 2560, and fading from 0 to 255 over frames 2591-2606 (46813-47032 ms) while the car moved north around 2344.3,-1571.7. `.ai/core-reference.md` RUN-004 was revised in place; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry fourteen of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified, and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

Use `tools/foliage_flicker_repro.py` (attach to the running game or launch a fresh hidden run) to capture further flicker events with SA_FADETRACE and SA_VISDBG; the root cause of the foliage flicker remains open and the trace now records the model alpha state, streaming calls and caller addresses around each event.

#### Files Modified:

- src/game/sa_fadetrace.cpp
- src/game/sa_fadetrace.h
- src/main.cpp
- tools/foliage_flicker_repro.py

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 15 COMMIT Unreleased 2026-12-19T15:40:30-07:00

#### Coming From:

Unreleased 6c6ae4b

#### Purpose:

Correct the recorded-spot heading in tools/foliage_flicker_repro.py to straight north so the scripted drive stays in its lane and rerun the self-driven foliage flicker reproduction.

#### Outcome:

The recorded-spot heading in `tools/foliage_flicker_repro.py` was corrected from the paused snapshot yaw forward 0.020186,0.999710 to exact north forward 0,1 after a self-run showed the 0.02 rad yaw drifting the Blade from x 2344.24 to 2346.3 and into the curb at y around -1610 (the operator's earlier successful `user5` run had forward 0.0000,0.9958 and held x 2344.24 the whole way); with the fix the attached visible run (`tools/run.py 0 selftest2 --control`, SA_FADETRACE `/tmp/fadetrace-self.log`, SA_VISDBG `/tmp/visdbg-self.log`) held W for 10 s from the spot 2344.20,-1743.30,13.30 and finished at 2344.30,-1563.50,23.60 at speed 98 in a straight line, `SA_FADETRACE` recorded model 714 requested by ScanSectorList_Sub (0x272944) at frame 1864, loaded at frames 1865-1866 and fading from alpha 0 to 255 over frames 1900-1915 (35238-35489 ms) with no alpha drops, and `SA_VISDBG` recorded zero short IsOnScreen pulses during the drive (two startup pulses at frame 1 only). The operator confirmed the run was correct ("perfect."). `.ai/core-reference.md` RUN-004 was revised in place; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry fifteen of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified, and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

Capture flicker events with the corrected script (attach to the running game or launch a fresh hidden run) using SA_FADETRACE and SA_VISDBG; the root cause of the foliage flicker remains open and this run showed a clean 16-step fade-in with no IsOnScreen pulses.

#### Files Modified:

- tools/foliage_flicker_repro.py

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---

## 16 COMMIT Unreleased 2026-12-19T17:18:30-07:00

#### Coming From:

Unreleased 756da1d

#### Purpose:

Extend the issue #58 fade trace with a per-frame byte watch of nearby vegetation entities, their model info and RwObjects and the alpha entity list, to find where the translucent palm fade seen in the operator's OBS clip is stored.

#### Outcome:

Added a watch pass to `src/game/sa_fadetrace.cpp` that every frame walks the world sectors within 160 units of the camera, snapshots each vegetation entity's struct (0x60 bytes), its CBaseModelInfo (0x40 bytes) and its RwObject (0x40 bytes) and logs changed bytes (`WN`/`W` lines, skipping the per-frame scan code), and snapshots the game's alpha entity list at 0x7B76E0 (`WL` lines); `python3 tools/build.py` rebuilt build/sa as optimised ThinLTO plus profile-guided (exit 0). A visible attached run (`tools/run.py 0 watchrun --control`, `/tmp/fadetrace-watch.log` 14.5 MB 11,209 frames, `/tmp/visdbg-watch.log` 23.6 MB) with `tools/foliage_flicker_repro.py --attach --port 47615 --hold 10` finished straight at 2344.70,-1431.70,23.60 at speed 123, and the new watch showed that for the two palms left of the signal pole (`00f6ed18` model 620 at 2292,-1631 and `00f6fd80` model 621 at 2322,-1672) nothing in the alpha-fade sense changed during the 0:39-0:41 window of the operator's clip `2026-12-19 15-46-22.mp4` (video time = game process time - 3.9 s, aligned by the Teleported toast): `CBaseModelInfo +0x0C` stayed 0xFF, no RequestModel/RemoveModel or streaming state change for 620/621, GetIsOnScreen stayed 1 with large margins and SA_VISDBG logged zero short pulses; the only diffs were the per-frame world matrix rewrite (RwObject +0x2c..0x38), the refcount at model-info +0x08, the scan code and offscreen byte (entity +0x2c, +0x1e) and flag byte +0x1d toggles, while both palms were listed in the alpha entity list all along (nodes hold entity, 0x2922B0, distance and links, no alpha scalar). Frame analysis of the clip shows the two palms appearing as pale translucent silhouettes from about 0:39.0-39.4 and darkening to solid by about 0:40.5-41.5 while the car closes from about 79 to 45 units; the palm model draw distance is 150.0, the timecycle fog start (0x706808) is 55.25 and the far clip 450, and during acceleration the camera FOV rises 70 to 81 so LODDistMultiplier (70/FOV) falls and the foliage wrapper's scale M = LODDistMult x 0.75 falls from about 0.75 to 0.65, shrinking the effective draw distance from about 112 to 97. The model alpha, streaming-reload, cull-pulse and entity-struct hypotheses are therefore ruled out for this instance and the translucency must be applied on the engine's transparent/alpha-entity draw path (GS material colour / blend state) rather than in guest entity data; `.ai/core-reference.md` RUN-004 was revised in place; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry sixteen of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified, and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

Instrument the alpha-entity draw path (the GS colour/alpha and blend state sent for alpha-list vegetation, or the RenderOrder pass that draws kAlphaEntityList) to find where the translucent ramp comes from, and run a stationary-distance test at about 45, 55, 65 and 75 units from the palms (no FOV change) to separate fog/draw-distance blending from speed/FOV/scale effects; the watch instrumentation in `src/game/sa_fadetrace.cpp` is committed with this entry.

#### Files Modified:

- src/game/sa_fadetrace.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 17 COMMIT Unreleased 2026-12-19T18:26:30-07:00

#### Coming From:

Unreleased 54007cc

#### Purpose:

Instrument the transparent-list fade path of the vegetation draw (alpha-list insert 0x292170, AddEntityToRenderList 0x271130, fade draw callback 0x2922B0) to find where the solid pop-in of palms seen during the scripted drive comes from.

#### Outcome:

Added `kFnAlphaInsert` (0x292170) and `kFnAlphaDraw` (0x2922B0) to `src/game/sa_addr.h` and three vegetation-scoped trace hooks to `src/game/sa_fadetrace.cpp` logging the insert (`AI`), the scan's opaque add (`AN`) and every fade draw call (`AZ`) with the distance in f12, call-site return address, entity bytes +0x1D/+0x1E and visible/LOD list deltas; `python3 tools/build.py` rebuilt build/sa (optimised ThinLTO + profile-guided, exit 0). A visible attached scripted drive (`tools/run.py 0 faderun2 --control`, `tools/foliage_flicker_repro.py --attach --port 47615 --hold 10`, `/tmp/fadetrace-fade2.log` 3,629 F frames) ended straight at 2344.40,-1431.80,23.60 at speed 122 and showed the fade formula of 0x2922B0 (`alpha = clamp((20 + min(dd*lod, far) - d) / band, 0, 1)` from the draw distance `dd` in model info +0x18, the camera LOD multiplier `lod` and the node distance `d`): each palm is inserted with the scaled distance `D/(lod*0.75)` from inside SetupEntityVisibility (call site 0x271d44) until that reaches the fade limit 150, then re-inserted with the true distance `D` from ScanSectorList_Sub (call site 0x27295c): palm `00f6ed18` (model 620) switched 150.19 to 112.35 at drive frame 2339, `00f6ece0` 150.19 to 110.7 at 2380, and 621 palms switched at 150.3 to 96.5-96.9 (for example `00f6edc0` frames 2602-2603, whose computed alpha jumps 0.00 to 1.00 in one frame because lod fell to 0.862 while the scaled-distance node still crossed at 150, above the `dd*lod=129` fade threshold; the same 0.46 to 1.00 jump hit `00f6f140` and `00f6c190` at frames 2455-2456), which explains why the fade is smooth at FOV 70 / lod 1 (the 150 switch equals the `dd*lod` fade limit) and pops to solid during acceleration when FOV rises to 81 and lod falls. A stationary-distance test on the same day (`/tmp/fadetrace-stat.log`) captured the control screenshots `/tmp/stattest/d032.png`..`d104.png` and confirmed the palms render solid at 112 units and earlier; the video-to-trace alignment of the pop frames in the operator clip `2026-12-19 15-46-22.mp4` (around 0:42 and 0:45 for the mapped frames) was not yet confirmed visually; `.ai/core-reference.md` RUN-004 was revised in place; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry seventeen of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified, and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

Confirm the pop frames in the operator clip visually (the trace predicts the model 621 pop around 0:45 and the model 620 pops around 0:42), then design the fix so the node distance stored by the foliage wrapper's scaled SetupEntityVisibility call and the `dd*lod` fade threshold agree when lod < 1 (for example rescale the fade input or keep the node on the true distance); the three fade-path trace hooks in `src/game/sa_fadetrace.cpp` are committed with this entry.

#### Files Modified:

- src/game/sa_addr.h
- src/game/sa_fadetrace.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 18 COMMIT Unreleased 2026-12-19T18:44:32-07:00

#### Coming From:

Unreleased 8550b7d

#### Purpose:

Fix the issue #58 foliage fade pop by making the alpha-list fade draw use the same LOD multiplier as the foliage visibility wrapper, and verify it in the game.

#### Outcome:

`src/game/sa_foliage.cpp` now hooks the transparent-list fade draw `0x2922B0` (`kFnAlphaDraw`, `alphaDrawHook`): for vegetation models the foliage wrapper owns (`g_on`, id 615-906, `foliageModel`), it pins `kLodDistMult` (0x6FE620) to 1.0 for the call and restores it afterwards, the value `setupHook` already used when it measured the scaled camera distance. The fade formula `alpha = clamp((20 + min(dd*lod, far) - d)/band, 0, 1)` now matches the scaled node distance at every FOV instead of dropping its threshold below it while driving fast (lod 70/FOV falls to about 0.8 as FOV rises to 81). Verified on the NVMe ISO (`build/sa.ini` `iso=/run/media/vash/GIT/gta-appimage-test/sa-nvme.iso`): `python3 tools/build.py` rebuilt build/sa (optimised ThinLTO + profile-guided, exit 0), and two visible traced runs with `tools/foliage_flicker_repro.py --attach --port 47615 --hold 10` (`/tmp/fadetrace-fix.log` 6208 frames including the drive and later manual driving; `/tmp/fadetrace-fix2.log` 2216 frames, ending at 2344.40,-1494.50 at speed 110) still show the 20-22 scaled-to-raw node-distance flips (for example `00f6edc0` 150.19 to 96.90 at frame 1827, lod 0.863) but zero alpha drops above 0.3 across all vegetation entities (every flip at alpha 0.93-1.00 before and 1.00 after; the earlier pre-fix trace popped 0.00 to 1.00 in one frame), and the operator then reverted the patch (`git checkout -- src/game/sa_foliage.cpp`), rebuilt, ran the same scripted drive as `prefixobs` and recorded the bug reappearing (12 one-frame 0.29-1.00 pops in `/tmp/fadetrace-prefix-obs.log`), then confirmed the resolution in OBS. The fix was re-applied from `/tmp/sa_foliage_alphadraw_fix.patch` and rebuilt before this commit; `.ai/core-reference.md` RUN-004 was revised in place; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry eighteen of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified, and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

The issue #58 cause and fix are established; post the result on upstream issue #58 (the fade draw and visibility wrapper now use the same multiplier for vegetation) and check the related case at foliage distance above 100 percent where the solid-path node distance is raw D while the fade draw still uses dd*lod.

#### Files Modified:

- src/game/sa_foliage.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 19 COMMIT Unreleased 2026-12-19T19:14:36-07:00

#### Coming From:

Unreleased 1812d05

#### Purpose:

Open the issue #58 fade fix as a clean pull request to upstream with only the two changed source files, after a normal play test.

#### Outcome:

Created branch `fix/foliage-alpha-fade-pop` off `upstream/main` 4de4253 with just `src/game/sa_foliage.cpp` (+30/-1: `alphaDrawHook` on `kFnAlphaDraw` pinning `kLodDistMult` to 1.0 for wrapped vegetation, the header note and the hook install) and `src/game/sa_addr.h` (+5: `kFnAlphaDraw = 0x002922B0u` with its comment) without the `.ai/` files or the SA_FADETRACE and SA_VISDBG investigation code; `python3 tools/build.py` built build/sa (optimised ThinLTO + profile-guided, exit 0), `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates, commit `5b5250d` was pushed to `origin` (`aquasock`), and pull request #63 "Fix foliage alpha fade pop while driving (issue #58)" was opened against `batinium:main` with the operator-reviewed body from `/home/vash/pr-foliage-fade-58.md` (what changed, the build and gates output, the 12 pre-fix pops vs zero post-fix alpha drops, Linux x64 RTX 4070 SUPER, AI disclosure and the checklist). Before that the operator played a normal session with the fixed build (`tools/run.py 0 normalplay --control`, no trace or scripted drive) and drove around (all foliage looked correct) after the two OBS clip cuts `BEFORE_22-36.mp4` and `FIXED_17-29.mp4` were reviewed; `.ai/core-reference.md` UPR-001 was revised in place for pull request #63; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry nineteen of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified, and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

Wait for the maintainer's review on pull request #63 and answer any questions; the local game process from the normal play test (`normalplay`) may still be running in its window and the local build was rebuilt from the clean PR branch.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 20 COMMIT Unreleased 2026-12-19T19:16:16-07:00

#### Coming From:

Unreleased 625ea61

#### Purpose:

Close out the session for an agent handoff: stop the game, record the final state, and push the log to the fork.

#### Outcome:

Closed the normal-play test session (PID 662014) with `python3 tools/gamectl.py quit`; the `normalplay` run exited cleanly (exit 0, 1431 log lines, about 27 minutes) and no `build/sa` process remains. State left on disk: fork `aquasock/gta-sa-ps2-recompiled` `main` at `625ea61` (synced with `origin`, working tree clean), upstream `batinium/gta-sa-ps2-recompiled` at `4de4253`; local branch `fix/foliage-alpha-fade-pop` at `5b5250d` pushed to `origin`, carrying the two-file issue #58 fade fix (`src/game/sa_foliage.cpp`, `src/game/sa_addr.h`) on top of `upstream/main`; pull request #63 "Fix foliage alpha fade pop while driving (issue #58)" is open against `batinium:main`, MERGEABLE, with no review or comments yet; `build/sa.ini` (gitignored) points at the NVMe ISO `/run/media/vash/GIT/gta-appimage-test/sa-nvme.iso`, and `build/sa` on disk was last built from the clean PR-branch branch code (branch checked out again would be needed to run it; `main` is checked out now with `1812d05`'s fix in its history); `/home/vash/pr-foliage-fade-58.md` holds the posted PR body, `/tmp/sa_foliage_alphadraw_fix.patch` the saved patch, and the OBS clip cuts `/home/vash/BEFORE_22-36.mp4` and `/home/vash/FIXED_17-29.mp4` exist for review. Open follow-ups: answer the maintainer on pull request #63, post the resolved summary on upstream issue #58 once the PR is looked at, and the related foliage-setting-above-100 percent raw-versus-scaled alpha threshold case noted in RUN-004. The core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry twenty of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

On the next session, check pull request #63 for review comments or a merge from `batinium`; if merged, update UPR-001; optionally post the confirmed fix result back on upstream issue #58; then revisit the related case at foliage distance settings above 100 percent where the solid-path node distance is raw D while the fade draw uses dd*lod.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 21 COMMIT Unreleased 2026-12-23T18:10:52-07:00

#### Coming From:

Unreleased d4f47f4

#### Purpose:

Record the upstream state and the closed issue #52, issue #58 and pull request #63 in project memory after resuming the project on 2026-12-23.

#### Outcome:

`git fetch upstream` moved upstream `main` from `4de4253` to `c5feb1e` (three commits: `05a74e3`, `4460d8d`, `c5feb1e`), and `git show upstream/main:VERSION` reads `0.1.3`, while `gh release list --repo batinium/gta-sa-ps2-recompiled` shows no 0.1.3 release yet (newest is the v0.1.3-preview1 pre-release published 2026-12-19T15:15:45Z and v0.1.2 is Latest). Upstream `05a74e3` adds `renderEntityHook` on `kFnRenderFadedEntity` (0x2922B0) in `src/game/sa_foliage.cpp` under "The game's own fade at the end of the draw distance (0.1.3)", fixing the same fade draw as the fork's `alphaDrawHook`. `gh pr view 63` returned state CLOSED with closedAt 2026-12-22T20:00:14Z, mergedAt null and mergeCommit null and one comment from batinium at 2026-12-22T20:00:14Z saying he landed his own fix on the same fade draw in main, added the explanation of the cause to the code and credited aquasock as co-author, and closed the pull request rather than make it resolve conflicts; no `Co-authored-by` trailer or `aquasock` mention was found in the three fetched commits or the upstream tree, so the credit is unverified. `gh issue view 52` returned state CLOSED with closedAt 2026-12-22T19:52:46Z and batinium's comment that the fix is in 0.1.3 (tracking #47 and #66); `gh issue view 58` returned state CLOSED with closedAt 2026-12-22T19:57:02Z and batinium's comment that 0.1.3 fades trees in smoothly at every draw distance and that he will reopen it if the flicker is still seen. Local state: fork `aquasock/gta-sa-ps2-recompiled` `main` at `d4f47f4` equal to `origin/main` with a clean tree, branch `fix/foliage-alpha-fade-pop` at `5b5250d` still present locally and on `origin`, `build/sa` dated 2026-12-19, and no game process running. A `git merge-tree --write-tree main upstream/main` dry run reported content conflicts in `docs/DISC.md`, `src/game/sa_foliage.cpp` and `src/main.cpp`; `.ai/core-reference.md` revised UPR-001 and RUN-004 in place and `last_reviewed` to 2026-12-23; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry twenty-one of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 13 gates.

#### Next Steps:

Merge upstream `c5feb1e` into the fork's `main` and resolve the conflicts in `docs/DISC.md`, `src/game/sa_foliage.cpp` and `src/main.cpp` (taking upstream's `renderEntityHook` fade fix, keeping the fork's diagnostics adapted to upstream's relocated hook header (`core/guest/hook.h`)), delete the now-redundant branch `fix/foliage-alpha-fade-pop` locally and on `origin`, and rebuild and test; the open foliage question remains why normal gameplay drops and reloads the model mid-view while the free camera does not.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 22 COMMIT Unreleased 2026-12-23T20:25:22-07:00

#### Coming From:

Unreleased 2939723

#### Purpose:

Merge upstream `main` `c5feb1e` into the fork, taking upstream's issue #58 fade fix in place of the fork's `alphaDrawHook`, keeping the fork's diagnostics and documentation, and delete the redundant `fix/foliage-alpha-fade-pop` branch.

#### Outcome:

`git merge --no-ff upstream/main` merged `c5feb1e` (three commits past `4de4253`: `05a74e3`, `4460d8d`, `c5feb1e`; 1154 files changed) into fork `main` as merge commit `7edd84e` over `2939723`, with content conflicts in `docs/DISC.md`, `src/game/sa_foliage.cpp` and `src/main.cpp`. `docs/DISC.md` keeps upstream's `.chd` section and the fork's "Where to keep the image" paragraph; `src/game/sa_foliage.cpp` takes upstream's `renderEntityHook` fade fix on `kFnRenderFadedEntity` (0x2922B0) and removes the fork's `alphaDrawHook` and `g_origAlphaDraw`, while keeping the fork's `CheckpointDefer`/`finishGuestCall` deferral in `setupHook` alongside upstream's `g_setupScale` and using upstream's `gtasa::RamPtr g_ram`; `src/main.cpp` keeps both `fadetrace::install` and upstream's `pardraw::install`. `src/game/sa_fadetrace.cpp` was adapted from the old `sa_hook.h` header and `sa_hook::` namespace to upstream's relocated `core/guest/hook.h` and `core::hook::`, and `tools/guesthooks.py` CHAINS gained the deliberate SA_FADETRACE chains (0x21C780, 0x271130, 0x2C1420 extended; 0x2922B0, 0x2C1840, 0x2C5260, 0x2C5670 and 0x2C5C20 added) so the `duplicates` gate's `hook-twice` rule passes. The first configure failed because the offline `deps/` tree lacked upstream's new `libchdr` pin (and, after `--reconfigure`, the `glslang`/`spirv_cross` sources `tools/shader_tools.py` needs with the cached `SA_RHI_VULKAN=ON`); `deps/libchdr` (72db197125ab29f1ef3bec4066884ec0e10851c8), `deps/glslang` and `deps/spirv_cross` (vulkan-sdk-1.4.350.1) were fetched into the gitignored `deps/` tree with `deps/fetch_library` and added to `deps/manifest.json` (`python3 tools/deps.py check` now reports complete). `python3 tools/build.py --reconfigure` built `build/sa` in 1002 steps and 5m03s (ThinLTO + profile-guided), then `python3 tools/build.py --recompile /run/media/vash/GIT/gta-appimage-test/sa-nvme.iso` recompiled the stale generated code (4 changed files under generated/) and rebuilt `build/sa` in 6 steps (324,011,184 bytes). `sh tools/hooks/pre-merge-gates.sh` passed all 15 gates on the merged tree (`pack_abi`: pack interface id ddefcad556494216; `docs`: 1636 links and mentions, 0 broken; `package_paths`: 30 CMake files, 0 problem(s)); the merge was committed before the project-memory update, then `fix/foliage-alpha-fade-pop` was deleted locally and from `origin` so `git ls-remote --heads origin` lists only `refs/heads/main`. `.ai/core-reference.md` revised REP-001 (15 gates), REP-002 (ddefcad556494216) and UPR-001 (merge `7edd84e`, branch deleted) in place; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry twenty-two of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values; the game was not run and no user test was performed.

#### Next Steps:

Play-test the merged 0.1.3 build (`build/sa`, merged with upstream's fade fix and the fork's diagnostics) on this bench and report the result; otherwise watch upstream for the 0.1.3 release and check whether batinium's co-author credit on the issue #58 fix appears in the release notes or commit.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 23 COMMIT Unreleased 2026-12-23T20:36:09-07:00

#### Coming From:

Unreleased 1bccb52

#### Purpose:

Boot the merged upstream 0.1.3 build for the user to check that the trees fade in properly, and record the user's test result.

#### Outcome:

`python3 tools/run.py 0 testrun --control` launched `build/sa` (324,011,184 bytes, ThinLTO + profile-guided, built 2026-12-23 from the merged `c5feb1e` tree; `build/build_info.json` and the run-log header name commit `2939723-dirty` because the tree was configured on the merged worktree before commit `7edd84e` was created) visibly on the desktop against `iso=/run/media/vash/GIT/gta-appimage-test/sa-nvme.iso`; the game booted on the RTX 4070 SUPER at 1920x1080 (window 1895x1056, picture aspect 1.795 at 0.870 s, `LOD distance 100%, view distance 100%`) and loaded the memory-card save `1  Ryder.b`. The user played a 399 s session and drove around, then exited through `[trainer] Quit the game` (`[exit] settings menu (quit)`, `[trainer] Quit the game: done`, `[run] exiting loop`), with 22,698 frames logged by `[sa-heap] trace f22698` at 393.805 s, `last run: ended normally` on the next log header, no crash report written and `thrash 0, lru removed 0` at the end; the run log is `build/run/testrun.log` (1005 lines) and the game log is `build/logs/game-20261223-202702.log`. The user reported "works good. the trees fade in properly.", accepting the upstream `renderEntityHook` fade fix in the merged build. `.ai/core-reference.md` RUN-004 verification was revised in place for the test; the core-syntax audit re-read `.ai/core.md` and `.ai/core-syntax.md`, inspected the complete `.ai/` diff, confirmed `.ai/core.md` is unchanged, and validated this entry as entry twenty-three of the active log with a four-field header, six sections in canonical order, single-paragraph prose, a one-sentence Purpose, eligible Files Modified (`None.`), and allowed Status values; `sh tools/hooks/pre-merge-gates.sh` passed all 15 gates.

#### Next Steps:

Await the 0.1.3 release on upstream and watch for maintainer feedback; no engineering work remains for the issue #58 foliage fade on the merged build.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---
