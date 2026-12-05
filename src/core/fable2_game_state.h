#pragma once

#include "fable_2_pch.h"

namespace fable2::gamestate {

// The active state is the last node of the guest list (0x821D4430).
inline uint32_t Top(uint8_t* base, uint32_t game) {
  auto valid = [](uint32_t p) { return p && (p & 3) == 0; };
  if (!valid(game)) return 0;
  const uint32_t holder = REX_LOAD_U32(game + 128);
  if (!valid(holder)) return 0;
  const uint32_t stack = REX_LOAD_U32(holder + 4);
  if (!valid(stack)) return 0;
  const uint32_t head = REX_LOAD_U32(stack + 4);
  if (!valid(head)) return 0;
  const uint32_t node = REX_LOAD_U32(head + 4);
  if (!valid(node) || node == head) return 0;
  const uint32_t state = REX_LOAD_U32(node + 8);
  return valid(state) ? state : 0;
}

}  // namespace fable2::gamestate
