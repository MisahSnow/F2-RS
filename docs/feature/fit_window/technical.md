# Fit game to window

The game uses the physical window to choose its camera and UI proportions. The internal scene resolution controls how many pixels it renders. The two sizes can differ.

| Screen | Default behaviour |
|---|---|
| Gameplay and HUD | The camera follows the window between 5:4 and 4:1. Beyond those limits the presenter centers the nearest supported shape. Edge HUD elements follow the gameplay viewport. |
| Item pickups and world overlays | The frozen scene keeps its gameplay framing, with the item card and prompts drawn over it. |
| Title, main menu and full-screen books | The presenter fits the authored 16:9 composition inside the window. Page contents, masks, headings and buttons stay together. |
| Loading art, hints and native banners | The guest lays out its art and labels on a 1280×720 canvas. The draw hooks map that canvas into a centered rectangle using the actual guest buffer and displayed aspect. |
| Full-screen Bink video | The presenter fits the 16:9 video. A video embedded in a menu uses its own screen layout. |

GameFace can preload a book before displaying it. The book's enter and exit events select the fixed display aspect, including when returning to a cached parent. Entering gameplay restores the world aspect. The presenter takes the aspect override with each submitted guest frame. The in-game HUD joins coincident boundaries of the translucent quest tracker's nine pieces before uploading their vertices.

Set `fit_game_to_window = false` in `fable_2.toml` to use the stock framing. The developer console accepts `f2 ws aspect` and `f2 ws on|off` while the game runs.

## Internal scene resolution

Set `scene_resolution = "3440x1440"` in `fable_2.toml`, or enter the size
under **Display → scene_resolution** in the F4 settings and save. Restart the
game to apply it. An empty string uses the original scene dimensions and the
configured GPU draw multipliers. Window size and camera aspect use their own
settings.

The Linux Vulkan host renderer uses a 1× draw scale for supported sizes up to
4096 × 2160. Both the world and the final compositing pass use the requested
pixel dimensions. The guest reserves enough tile memory for the colour and
depth surfaces and enough texture memory for post-processing. Some individual
effects, such as shadow maps, have their own dimensions.

At heights above 1440, aspect ratios narrower than 5:3 use the compatibility grid to preserve lighting. Other backends and larger sizes use an exact integer grid when one is available.
The startup log reports the actual scene, guest grid and draw scale. A size
that cannot be represented produces a warning and uses the original scene.

## Optional expanded menu layout

With `fit_window_native_16x9 = false`, the older expanded book layout uses the following console controls. The quad and text powers tune the native 2D path when fitting is enabled.

| Setting | Default | Meaning |
|---|---|---|
| `f2 ws tune cover <f>` | 1 | Menu covers move by f x the extra width per side. |
| `f2 ws tune page <f>` | 1.2 | Book pages (text, buttons, clip masks, minimap markers) move by f x the extra width. |
| `f2 ws tune card <f>` | 1.8 | Waiting main menu cards move by f x the extra width. |
| `f2 ws tune bookcover <f>` | 1.2 | Book screens (pause, shops, Items): the right cover moves by f x the extra width. |
| `f2 ws tune paper <f>` | 1.5 | Book screens: the page's paper backing moves by f x the extra width. |
| `fit_window_quad_power` | 1 | The game's 2D quads are squeezed by ((16/9)/aspect)^this. |
| `fit_window_text_power` | 1 | The game's 2D text x moves to the centre by ((16/9)/aspect)^this. |
