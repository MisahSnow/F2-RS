# F2-RS Agent To-Do

Record the reproduction steps, build, and verification evidence with each fix. Use a copied save for in-game checks.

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
