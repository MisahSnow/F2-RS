#pragma once

#ifdef FABLE2_RUST_HOST

#include <array>
#include <cstdint>
#include <mutex>

namespace fable2::graphics_options {

inline constexpr uint16_t kConfirm = 0x1000;
inline constexpr uint16_t kBack = 0x2000;
inline constexpr uint16_t kStart = 0x0010;
inline std::mutex input_mutex;
inline uint32_t input_owner = 0;
inline uint16_t capture_mask = 0;
inline uint16_t pending_presses = 0;

inline void ClearCapture() {
  std::lock_guard lock(input_mutex);
  input_owner = 0;
  capture_mask = 0;
  pending_presses = 0;
}

// Only the synthetic Options rows capture these buttons. Keep a captured
// press out of the guest until release, including the press that backs out.
inline uint16_t FilterPad(uint32_t player, uint16_t buttons) {
  struct Pad {
    uint16_t previous = 0;
    uint16_t consumed = 0;
  };
  static std::array<Pad, 4> pads;
  std::lock_guard lock(input_mutex);
  auto& pad = pads[player & 3];
  const uint16_t pressed = buttons & ~pad.previous;
  if ((pressed & kStart) || ((pressed & kBack) && !(capture_mask & kBack))) {
    input_owner = 0;
    capture_mask = 0;
    pending_presses = 0;
  }
  const uint16_t presses = pressed & capture_mask;
  pad.previous = buttons;
  pad.consumed = (pad.consumed & buttons) | presses;
  pending_presses |= presses;
  return buttons & ~pad.consumed;
}

inline uint16_t Poll(uint32_t state, uint16_t mask) {
  std::lock_guard lock(input_mutex);
  if (input_owner != state) {
    if (!mask) return 0;
    pending_presses = 0;
  }
  input_owner = mask ? state : 0;
  capture_mask = mask;
  const uint16_t presses = pending_presses;
  pending_presses = 0;
  return presses;
}

}  // namespace fable2::graphics_options

#endif
