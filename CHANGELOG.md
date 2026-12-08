# F2-RS changelog

## v0.1.0 Preview

Albion now has a proper Graphics menu. You can hold Down in the pause book without asking the highlight to catch up. This is the first packaged F2-RS release, with native Linux x64 and Windows x64 builds from the same development line. Both include the Rust host and name-lookup components.

### Menus that keep up

- Menu motion follows elapsed time and can update between game ticks. A second input picks up from the current animated position, and the final update lands the highlight and the list together.
- The main menu and pause book use the active monitor's refresh rate. When the book closes, the gameplay cap resumes.
- **Pause → Options → Graphics** uses the original GameFace rows, focus, and navigation. It has pages for **Resolution**, **Display**, and **Image Quality** on both builds.
- **Display** includes a gameplay limit of 30, 60, 80, 120 FPS, or Unlimited, plus fullscreen or windowed mode, monitor selection, VSync, and original or display-fitted framing.
- **Image Quality** includes original 2× MSAA or Off, an FXAA toggle, 4×/8×/16× anisotropic filtering or Game Default, motion blur, and three near-shadow softness choices. The menu marks renderer changes that apply on restart.

### Rendering and frame pacing

- The frame-limit selector now controls the guest's legacy vblank pacing as well as the gameplay limiter. Selecting 80 FPS can finally do what it says while display VSync stays enabled.
- Vulkan handles invalid texture fetches with a zero-color fallback and corrects cube-texture sampling cases that could show up as bright green glass and reflective materials.
- The original loading artwork and animated gear are back during startup. Rust indexes shader programs from the local game data, and the renderer prepares them before the title.
- In a short matched Bowerstone Old Town test at 3440 × 1440 under Proton with Vulkan and an 80 FPS setting, average gameplay FPS went from **30.0 to 61.3** after removing the guest lock. The slowest 1% and 0.1% of frame intervals averaged **40.4 ms** and **102.0 ms** in the corrected run. Expect frame rates to vary with scene and hardware.

### The Rust work under the hood

- The Windows build now includes the same Rust host and name-lookup crates as Linux, with platform-aware guest address translation and file paths.
- Rust handles more of GameFace's input and navigation, widget bindings, text and fonts, script values, layout records, and resource queues. Texture-bank parsing and keyboard prompt work also use Rust.
- The progress viewer now groups the engine inventory by subsystem, checks installed entry points, and can show matching verification and benchmark results. Original Xbox code and ReXGlue continue to handle the parts still being migrated.

### Installation and verification

- Download the matching archive, extract it to a writable folder, and add `default.xex` and `data/` from a supported Fable II GOTY extraction. Run `./run.sh` on Linux or **Launch Fable II.cmd** on Windows. Both launchers select Vulkan.
- Each install keeps its own saves, settings, and cache beside the executable. Game content and saves are supplied separately.
- The native Linux archive was tested through the title screen, a copied save, and the pause menu. It needs glibc 2.44 or newer and libstdc++ with `GLIBCXX_3.4.36`.
- The Windows binary was exercised under GE-Proton with Vulkan, including loading a copied save, opening Graphics, and restarting with a changed resolution and MSAA setting. The release has no native-Windows or Direct3D 12 gameplay verification.
