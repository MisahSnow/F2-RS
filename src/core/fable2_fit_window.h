// fable_2 - ReXGlue Recompiled Project
//
// Fit the game to the window: render at the window's aspect ratio, so a wide
// window shows a wider view instead of a stretched or letterboxed 16:9 image.
//
// How Fable II picks its aspect ratio: the camera code (e.g.
// ProcessAndProcessAndProcess1605_821A5D80, sub_822933D8, sub_8235A7E0,
// ProcessAndProcessAndProcess1632_8322B050) checks the cached video mode's
// is_widescreen flag (0x83360158 + 12) and then loads two .rdata floats:
//   0x8209FE7C = 16/9  the projection aspect ratio (widescreen path)
//   0x8209FDF4 =  4/3  the 4:3 reference the FOV is widened from (Hor+)
// By default the scene uses a 1120x720 buffer (InitRenderSettings_8238DE58) and the
// presenter scales it to the display, so the buffer is already anamorphic.
// Pepper's Xenia "21:9 Widescreen" patch sets these two floats to 21/9 and
// 16/9; this keeps the same 4:3 ratio between them for any window shape:
//   0x8209FE7C = A, 0x8209FDF4 = A * 3/4, where A = window width / height.
// Both are data reads at runtime (lfs from .rdata), so writing guest memory
// is enough; no code patch is needed.
//
// Present gameplay at the physical window aspect within the camera limits.
// Fixed-aspect books and full-screen movies use a fitted 16:9 viewport.
//
// The aspect is written at startup and again whenever the window is resized.
// Turn it off with `fit_game_to_window = false` in fable_2.toml. The developer
// console's `f2 widescreen` commands switch it, force an aspect and re-apply
// while the game runs (SetEnabled, SetForcedAspect, Reapply below).
//
// The HUD is moved out to the window edges by fable2_fit_window_ui.h.

#pragma once

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/system/xmemory.h>
#include <rex/ui/flags.h>
#include <rex/ui/presenter.h>
#include <rex/ui/ui_event.h>
#include <rex/ui/window.h>
#include <rex/ui/window_listener.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string_view>

#include "fable2_fit_window_ui.h"
#include "fable2_rust_host.h"

REXCVAR_DEFINE_BOOL(fit_game_to_window, true, "Display",
                    "Render the game at the window's aspect ratio (a wide window "
                    "shows a wider view) and stretch the frame to fill the window. "
                    "false = original 16:9 with letterboxing");

namespace fable2::fitwindow {

inline constexpr uint32_t kAspectAddress = 0x8209FE7C;    // 16/9 originally
inline constexpr uint32_t kReferenceAddress = 0x8209FDF4;  // 4/3 originally
inline constexpr float kOriginalAspect = 16.0f / 9.0f;
inline constexpr float kOriginalReference = 4.0f / 3.0f;
// The widescreen camera path is the one being retuned, so keep the aspect in
// its range: no narrower than 5:4, no wider than 4:1 (beyond 32:9).
inline constexpr float kMinAspect = 5.0f / 4.0f;
inline constexpr float kMaxAspect = 4.0f;

namespace detail {

inline std::atomic<bool> g_book_canvas{false};
inline std::atomic<void (*)(bool)> g_menu_post_effect_bypass{nullptr};
inline std::atomic<void (*)(int32_t)> g_frame_limit_override{nullptr};
inline std::mutex g_menu_pacing_mutex;
inline int32_t g_display_refresh_millihz = 0;
inline int32_t g_menu_limit_millihz = 0;
inline std::atomic<bool> g_video_canvas{false};
inline std::atomic<uint64_t> g_window_size{0};
inline std::mutex g_size_mutex;
inline std::atomic<uint32_t*> g_aspect{nullptr};
inline std::atomic<uint32_t*> g_reference{nullptr};
inline std::atomic<float> g_last_aspect{0.0f};
inline std::atomic<float> g_forced_aspect{0.0f};  // console override; 0 = follow the window
inline std::atomic<rex::memory::Memory*> g_memory{nullptr};
inline std::atomic<rex::ui::Window*> g_window{nullptr};
inline std::atomic<bool> g_listening{false};
// Told the new UI aspect (16/9 when the fit is off) whenever it changes; the
// console points it at the GUI bridge so live screens follow (__fitwin_A).
inline std::atomic<void (*)(float)> g_aspect_listener{nullptr};
inline void NotifyAspect(float aspect) {
  if (auto* f = g_aspect_listener.load()) f(aspect);
}

// The SDL display event and the guest's book event arrive on different threads.
inline void UpdateMenuPacingLocked() {
  const int32_t rate = g_book_canvas.load() ? g_display_refresh_millihz : 0;
  if (auto set_limit = g_frame_limit_override.load(); set_limit && rate != g_menu_limit_millihz) {
    set_limit(rate);
    g_menu_limit_millihz = rate;
    if (rate > 0) {
      REXSYS_INFO("[menu pacing] {:.3f} FPS (display refresh)", rate / 1000.0);
    } else {
      REXSYS_INFO("[menu pacing] gameplay cap");
    }
  }
}

inline uint32_t ToGuestFloat(float value) {
  uint32_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  return __builtin_bswap32(bits);
}

inline float FromGuestFloat(uint32_t guest) {
  const uint32_t bits = __builtin_bswap32(guest);
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

inline void Store(uint32_t* host, float value) {
  std::atomic_ref<uint32_t>(*host).store(ToGuestFloat(value),
                                         std::memory_order_relaxed);
}

inline void SetPresenterCvar(std::string_view name, std::string_view value) {
  if (rex::cvar::GetFlagByName(name) == value) return;
  if (rex::cvar::SetFlagByName(name, value)) {
    REXSYS_INFO("[fit-window] set {} = {}", name, value);
  } else {
    REXSYS_WARN("[fit-window] could not set {} = {}; the frame may be "
                "letterboxed",
                name, value);
  }
}

// Puts a presenter cvar back to its default (fit turned off from the console).
inline void RestorePresenterCvar(std::string_view name) {
  for (const auto& e : rex::cvar::GetRegistry()) {
    if (e.name == name) {
      rex::cvar::SetFlagByName(name, e.default_value);
      return;
    }
  }
}

}  // namespace detail

// The aspect currently written, or 0 before the first window size is known.
inline float CurrentAspect() { return detail::g_last_aspect.load(); }

inline bool TrackBookPresentation() {
  return REXCVAR_GET(fit_window_native_16x9) ||
         detail::g_menu_post_effect_bypass.load(std::memory_order_relaxed) ||
         detail::g_frame_limit_override.load(std::memory_order_relaxed);
}

inline void SetMenuFrameLimitOverride(void (*set_limit)(int32_t)) {
  std::lock_guard lock(detail::g_menu_pacing_mutex);
  detail::g_frame_limit_override.store(set_limit);
  detail::UpdateMenuPacingLocked();
}

inline void SetMenuDisplayRefresh(int32_t millihz) {
  std::lock_guard lock(detail::g_menu_pacing_mutex);
  detail::g_display_refresh_millihz = millihz;
  detail::UpdateMenuPacingLocked();
}

inline void SetMenuPostEffectBypass(void (*bypass)(bool)) {
  detail::g_menu_post_effect_bypass.store(bypass, std::memory_order_relaxed);
}

// Writes a value into the game's aspect float without changing what
// CurrentAspect reports (the 2D text hook uses it for the length of a call).
inline bool WriteGuestAspect(float aspect) {
  uint32_t* aspect_ptr = detail::g_aspect.load();
  if (!aspect_ptr) return false;
  detail::Store(aspect_ptr, aspect);
  return true;
}

// Writes the aspect for a surface of width x height pixels. Safe to call from
// any thread once Install() has succeeded; does nothing before that.
inline void ApplyPresentation() {
  std::lock_guard lock(detail::g_size_mutex);
  const uint64_t size = detail::g_window_size.load();
  const uint32_t width = uint32_t(size >> 32), height = uint32_t(size);
  uint32_t* aspect_ptr = detail::g_aspect.load();
  uint32_t* reference_ptr = detail::g_reference.load();
  if (!aspect_ptr || !reference_ptr || width == 0 || height == 0) return;
  if (!REXCVAR_GET(fit_game_to_window)) return;

  const float forced = detail::g_forced_aspect.load();
  const float requested = forced > 0.0f ? forced : float(width) / float(height);
  const bool book = REXCVAR_GET(fit_window_native_16x9) &&
                    detail::g_book_canvas.load(std::memory_order_relaxed) &&
                    requested <= kOriginalAspect + 0.005f;
  const bool video = detail::g_video_canvas.load(std::memory_order_relaxed);
#ifdef FABLE2_RUST_HOST
  const auto [aspect, reference, displayWidth, displayHeight] =
      host::fable2_host_presentation(width, height, forced, book, video);
#else
  const float bounded = std::clamp(requested, kMinAspect, kMaxAspect);
  float aspect = book ? kOriginalAspect : bounded;
  uint16_t displayWidth = 0, displayHeight = 0;
  if (book || video) {
    displayWidth = 16;
    displayHeight = 9;
  } else if (requested < kMinAspect) {
    displayWidth = 5;
    displayHeight = 4;
  } else if (requested > kMaxAspect) {
    displayWidth = 4;
    displayHeight = 1;
  }
  float reference = aspect * 0.75f;
  // A 16:9 window gets the game's own constants back bit for bit.
  if (std::fabs(aspect - kOriginalAspect) < 0.005f) {
    aspect = kOriginalAspect;
    reference = kOriginalReference;
  }
#endif
  rex::ui::Presenter::SetDisplayAspectOverride(displayWidth, displayHeight);
  detail::SetPresenterCvar("present_letterbox", displayWidth ? "true" : "false");
  if (detail::g_last_aspect.exchange(aspect) == aspect) return;

  detail::Store(aspect_ptr, aspect);
  detail::Store(reference_ptr, reference);
  detail::NotifyAspect(aspect);
  REXSYS_INFO("[fit-window] window {}x{}: aspect {:.4f} (0x{:08X}), 4:3 "
              "reference {:.4f} (0x{:08X})",
              width, height, aspect, kAspectAddress, reference,
              kReferenceAddress);
}

inline void ApplySize(uint32_t width, uint32_t height) {
  detail::g_window_size.store((uint64_t(width) << 32) | height);
  ApplyPresentation();
}

// Follows window resizes. Static storage, so it outlives the window.
class ResizeListener final : public rex::ui::WindowListener {
 public:
  void OnResize(rex::ui::UISetupEvent& e) override {
    if (rex::ui::Window* window = e.target()) {
      ApplySize(window->GetActualPhysicalWidth(),
                window->GetActualPhysicalHeight());
    }
  }
};

inline ResizeListener& Listener() {
  static ResizeListener listener;
  return listener;
}

// Call once, after default.xex is in guest memory and the window exists
// (Fable2App::OnPostSetup). Makes the page holding the two floats
// writable for the rest of the run (it is .rdata, read-only after load),
// checks they still hold the stock values, points the presenter at the whole
// window, applies the current window size and starts following resizes.
inline void Install(rex::memory::Memory* memory, rex::ui::Window* window) {
  // Kept so the console can turn the fit on later in the run.
  if (memory) detail::g_memory.store(memory);
  if (window) detail::g_window.store(window);
  if (!detail::g_aspect.load()) ui::Install(memory);
  if (!REXCVAR_GET(fit_game_to_window)) {
    rex::ui::Presenter::SetDisplayAspectOverride(16, 9);
    detail::SetPresenterCvar("present_letterbox", "true");
    REXSYS_INFO("[fit-window] off (fit_game_to_window = false): original 16:9");
    return;
  }
  if (!memory) {
    REXSYS_ERROR("[fit-window] no guest memory; not installed");
    return;
  }
  auto* heap = memory->LookupHeap(kReferenceAddress);
  if (!heap) {
    REXSYS_ERROR("[fit-window] no guest heap at 0x{:08X}; not installed",
                 kReferenceAddress);
    return;
  }
  const uint32_t page_size = heap->page_size();
  const uint32_t first = kReferenceAddress & ~(page_size - 1);
  const uint32_t last = kAspectAddress & ~(page_size - 1);
  const uint32_t range = last + page_size - first;
  if (heap->QueryRangeAccess(first, first + range - 1) !=
          rex::memory::PageAccess::kReadWrite &&
      !heap->Protect(first, range,
                     rex::memory::kMemoryProtectRead |
                         rex::memory::kMemoryProtectWrite)) {
    REXSYS_ERROR("[fit-window] could not make 0x{:08X} writable; not installed",
                 first);
    return;
  }

  auto* aspect_ptr = memory->TranslateVirtual<uint32_t*>(kAspectAddress);
  auto* reference_ptr = memory->TranslateVirtual<uint32_t*>(kReferenceAddress);
  const float stock_aspect = detail::FromGuestFloat(*aspect_ptr);
  const float stock_reference = detail::FromGuestFloat(*reference_ptr);
  if (stock_aspect != kOriginalAspect || stock_reference != kOriginalReference) {
    REXSYS_ERROR("[fit-window] unexpected values at 0x{:08X} ({}) and 0x{:08X} "
                 "({}); this default.xex differs, not installed",
                 kAspectAddress, stock_aspect, kReferenceAddress,
                 stock_reference);
    return;
  }
  detail::g_aspect.store(aspect_ptr);
  detail::g_reference.store(reference_ptr);

  detail::SetPresenterCvar("present_letterbox", "false");
  detail::SetPresenterCvar("present_safe_area_x", "100");
  detail::SetPresenterCvar("present_safe_area_y", "100");
  if (window) {
    if (!detail::g_listening.exchange(true)) window->AddListener(&Listener());
    ApplySize(window->GetActualPhysicalWidth(),
              window->GetActualPhysicalHeight());
    if (detail::g_last_aspect.load() == 0.0f) {
      REXSYS_INFO("[fit-window] window size not known yet; waiting for the "
                  "first resize");
    }
  } else {
    REXSYS_WARN("[fit-window] no window; the aspect stays 16:9");
  }
}

// --- Console control (f2 widescreen in fable2_console.h) ---------------------

// True once the two floats are writable and checked (Install succeeded).
inline bool Installed() { return detail::g_aspect.load() != nullptr; }

// Called with the UI aspect each time it changes (16/9 when the fit is off).
inline void SetAspectListener(void (*f)(float)) { detail::g_aspect_listener.store(f); }

// The aspect the UI layout should use now: the written one, or 16/9 when off.
inline float UiAspect() {
  const float a = CurrentAspect();
  return a > 0.0f ? a : kOriginalAspect;
}

// The aspect forced from the console, or 0 when following the window.
inline float ForcedAspect() { return detail::g_forced_aspect.load(); }

inline bool WindowSize(uint32_t& width, uint32_t& height) {
  rex::ui::Window* window = detail::g_window.load();
  if (!window) return false;
  width = window->GetActualPhysicalWidth();
  height = window->GetActualPhysicalHeight();
  return width && height;
}

// Writes the aspect again from the window size (or the forced aspect).
inline void Reapply() {
  uint32_t width = 0, height = 0;
  if (!WindowSize(width, height)) return;
  detail::g_last_aspect.store(0.0f);
  ApplySize(width, height);
}

inline void SetBookCanvas(bool active) {
  if (detail::g_book_canvas.exchange(active) == active) return;
  {
    std::lock_guard lock(detail::g_menu_pacing_mutex);
    detail::UpdateMenuPacingLocked();
  }
  if (auto bypass = detail::g_menu_post_effect_bypass.load(std::memory_order_relaxed)) {
    bypass(active);
  }
  ApplyPresentation();
}

inline void SetVideoCanvas(bool active) {
  if (detail::g_video_canvas.exchange(active) != active) ApplyPresentation();
}

// 0 goes back to following the window. Clamped like the window aspect.
inline void SetForcedAspect(float aspect) {
  detail::g_forced_aspect.store(aspect > 0.0f ? aspect : 0.0f);
  Reapply();
}

// Turns the fit on or off while the game runs. Off writes the stock 16:9 and
// 4:3 back and returns the presenter cvars to their defaults. The HUD script
// only runs when a UI screen loads, so HUD changes show on the next screen.
inline bool SetEnabled(bool on) {
  rex::cvar::SetFlagByName("fit_game_to_window", on ? "true" : "false");
  if (on) {
    if (!Installed()) {
      Install(detail::g_memory.load(), detail::g_window.load());
      return Installed();
    }
    detail::SetPresenterCvar("present_letterbox", "false");
    detail::SetPresenterCvar("present_safe_area_x", "100");
    detail::SetPresenterCvar("present_safe_area_y", "100");
    Reapply();
    return true;
  }
  if (Installed()) {
    detail::Store(detail::g_aspect.load(), kOriginalAspect);
    detail::Store(detail::g_reference.load(), kOriginalReference);
  }
  detail::g_last_aspect.store(0.0f);
  rex::ui::Presenter::SetDisplayAspectOverride(0, 0);
  detail::RestorePresenterCvar("present_letterbox");
  detail::RestorePresenterCvar("present_safe_area_x");
  detail::RestorePresenterCvar("present_safe_area_y");
  detail::NotifyAspect(kOriginalAspect);
  REXSYS_INFO("[fit-window] off from the console: original 16:9");
  return true;
}

// The two floats as the camera reads them now (0 before Install).
inline float GuestAspect() {
  uint32_t* p = detail::g_aspect.load();
  return p ? detail::FromGuestFloat(*p) : 0.0f;
}
inline float GuestReference() {
  uint32_t* p = detail::g_reference.load();
  return p ? detail::FromGuestFloat(*p) : 0.0f;
}

}  // namespace fable2::fitwindow


// The game's cached video mode selects the projection constants and the
// corresponding GameFace layout. Fit-to-window supplies its own projection
// even on narrow displays. Select that layout while keeping the reported
// resolution, refresh rate, and all other console video-mode fields.
DECLARE_REX_FUNC(__imp__VdQueryVideoMode);
extern "C" void __imp__XGetVideoMode(PPCContext& ctx, uint8_t* base) {
  const uint32_t mode = ctx.r3.u32;
  __imp__VdQueryVideoMode(ctx, base);
  if (mode && REXCVAR_GET(fit_game_to_window)) REX_STORE_U32(mode + 12, 1);
}
