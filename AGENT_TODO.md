# F2-RS Agent To-Do

Record the reproduction steps, build, and verification evidence with each fix. Use a copied save for in-game checks.

## Online co-op: first working LAN join

**Status: planned, not playable.** Keep the original Fable II guest multiplayer and synchronization code as the reference. Make the smallest host-side ReXGlue compatibility changes needed to join first. Do not start with a new replication protocol or a Rust rewrite of networking.

- [ ] **Reproduce upstream's stopping point.** Use a separate checkout of [Himdo's online co-op draft #278](https://github.com/himdo/Fable-2-Recomp/pull/278) and record the exact app and SDK revisions. The author's trace at `07d57df` reports a two-peer handshake and heartbeat, then local-only membership; `Session_JoinRemote_82CF9288` is never called. The [merged SDK datagram fix #54](https://github.com/himdo/rexglue-sdk/pull/54) fixes transport, not session membership. Use two PCs on a trusted LAN, matching GOTY edition and content, isolated writable installs and copied saves. Neither Xbox Live nor real hardware is required for this baseline.
- [ ] **Trace guest session creation through remote admission.** Compare host and guest at `Create` (`82334654`), `Start` (`82334CAC`) and `JoinLocal` (`82334820`), then find the first branch that prevents remote admission. Record session handle/identity, member slots, output fields and async completion/event order. Upstream saw `ERROR_IO_PENDING` for Create/Start and a placeholder handle; forcing synchronous success did **not** make remote joining happen. Treat missing completion or membership data as hypotheses, not a diagnosis. A successful original-console join is an optional reference if available, not a prerequisite.
- [ ] **Patch one verified mismatch at a time.** Keep game-side replication intact. Preserve the fork's SDK patch and both build paths, and compare the actual SDK pin before taking any dependency change. Keep direct-IP/LAN connectivity private for this milestone; defer matchmaking, NAT traversal, relays and public internet exposure. Reproduce the original failure before each fix and add a focused runtime regression test for the corrected behavior.
- [ ] **Prove playability, then check what sync survives.** First pass: the guest enters the host's loaded world and both players see both characters move independently on both screens. Record host and guest logs and run the join again with roles reversed. Next, verify combat, a region transition, one shared quest interaction, and clean disconnect/rejoin on copied saves; track each separately as pass, fail, or not run. Lobby visibility, a heartbeat, or local couch co-op is not an online pass.
- [ ] **Verify what the guest keeps.** After live movement sync passes, use separate throwaway copies of the host and guest saves, plus untouched backups. Record each player's starting quest stage, gold and XP. Complete one short quest together, note what each player sees and receives in the live session, then disconnect the guest cleanly and reload both saves independently before rejoining. Compare quest credit, gold, XP and any unique reward before and after reload. A reward visible in-session but absent after reload is a persistence finding; a reward missing in-session is a separate live behavior finding. Record observed behavior before changing it; don't assume the guest should mirror the host. Check that rejoining does not duplicate rewards or roll back either save.
- [ ] **Only then move proven host-side pieces to Rust.** Keep the callable C++ reference; compare outputs and side effects against the Rust candidate, and repeat the same LAN checks with the Rust build and the separate `F2_RS_RUST=OFF` control. Treat guest ABI/session compatibility separately from native engine progress; update the tracker with evidence rather than counting this plan as a port.

Keep retail files, saves, credentials, and raw logs with identifying information out of Git. Record the exact revisions, platform and first failing step in any handoff.

## Renderer rewrite: keep every build playable

**Status: planned.** Keep the existing ReXGlue C++ Vulkan backend and its local patches working. The [rewrite inventory](config/rust_progress.json) already lists a Rust **GUI** texture codec; that is not the same as porting the GPU texture cache, command processor or presentation backend.

- [ ] **Take one CPU-side slice.** Pick one texture decode or untile operation with a callable C++ reference and a known in-game asset to exercise it. If a new format is too coupled, start with a single mip/layout case. Record the format, dimensions, pitches, byte order and ownership at the boundary. Leave GPU uploads, barriers, cache lifetimes and presentation in C++.
- [ ] **Prove parity without booting the game.** Feed the same small synthetic fixture to both paths. Compare output dimensions, row stride and pixel bytes, including an odd-sized case, a mip or tiled row, and a truncated input. Document any intentional representation difference; don't mask it with a screenshot tolerance. Keep retail textures and captures local. See [test conventions](tests/README.md).
- [ ] **Wire only that slice into a playable build.** Use a narrow, opt-in switch or dispatch gate so unsupported formats and layouts remain on the C++ path. Log which implementation actually ran, and test that the switch off and unsupported cases still use the original path. Keep the original callable; `F2_RS_RUST=OFF ./build.sh` in a separate checkout is an additional control, not a substitute for testing the per-slice fallback.
- [ ] **Run a short visual and progression check before enabling it by default.** On native Linux/Vulkan, run Rust and C++ against the same copied save, camera, internal resolution, display settings and cache conditions. Capture the known asset plus one unrelated control view. Verify title → load → affected scene → region transition → save and reload. Record the build/SDK pin, settings, whether the Rust route ran, and any visible defect or frame-time regression. Keep the slice off by default if parity fails; the next build should still be usable.
- [ ] **Expand one boundary at a time.** Repeat for more CPU-side formats and helpers, then consider CPU-side texture or pipeline metadata. Treat cache ownership, render-target resolves, command submission, GPU synchronization and presentation as separate later projects. Update the tracker only for the verified scope and distinguish unit parity from live gameplay verification.

## Rendering and UI

- [x] **Fix glowing bottles.** Inspect the bottle display beside the quest NPC in early Bowerstone Old Town. The screenshot shows bright green and cyan glow with a dotted pattern on the bottles. Compare the display before and during interaction and check that the NPC’s intended highlight still works.

  ![Green and cyan glow on bottles at the Old Town stall](docs/agent-todo/glowing-bottles.png)

  Verified on copied saves at 3440×1440 and 1920×1080. Monty’s Old Town bottle rack renders without the colored bloom before and during The Love Letter. Monty’s target and quest marker appeared. His green outline did not appear during the recorded quest offer in either build.

- [ ] **Fix overlapping shop UI.** At the blacksmith shop, select Rusty Longsword and switch between the two detail pages. The screenshot shows the weapon title, preview, prices, and shopkeeper information drawn over each other on the right page. Check that each page displays its own content at ultrawide and 16:9 resolutions.

  ![Blacksmith shop detail pages overlapping with Rusty Longsword selected](docs/agent-todo/shop-ui-overlap.png)

- [x] **Fix green glow on swords.** Inspect the display racks near the blacksmith. The screenshot shows green halos and a dotted pattern on several sword blades. Compare the weapon display before and during interaction and check that the blacksmith’s intended highlight still works.

  ![Green glow and stippling on swords at the blacksmith](docs/agent-todo/glowing-swords.png)

  Verified at 3440×1440 on a copied save. The curved swords, straight swords, and wall-mounted guns render without green halos. The blacksmith’s green outline appeared when targeted, and the shop opened.

- [ ] **Fix the tower appearing tattered in LT view.** In the cutscene where Theresa tells you to look at the tower, hold LT to enter the prompted view. Capture the transition into LT view and the tower once the camera settles. Compare both with the same scene in the reference build.

- [ ] **Fix intermittent half-screen color grading.** Capture a frame where the grading affects only part of the screen. Record the scene, resolution, and aspect ratio, then verify that the effect covers the full frame when it is active.

## Animation

- [ ] **Rewrite animation entry points in Rust.** Inventory the known animation entry points and port related routines in batches using the workflow in [AGENTS.md](AGENTS.md). Compare each batch against the callable reference with identical inputs before enabling it.

- [ ] **Add animation interpolation.** Interpolate rendered poses between simulation updates. Verify smooth motion at higher frame rates and preserve animation event timing and root motion.
