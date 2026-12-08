#pragma once

#ifdef FABLE2_RUST_HOST

#include <rex/ppc/context.h>
#include <rex/system/function_dispatcher.h>
#include <rex/system/xmemory.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <vector>

#include "fable2_graphics_options.h"
#include "fable2_graphics_settings.h"
#include "fable2_scene_resolution.h"

extern "C" uint32_t fable2_menu_navigation(const float*, uint32_t, float*);

namespace fable2::menu_navigation {

inline uint32_t guest_callback = 0;

// The renderer publishes a sequence number. Each GameFace owner thread
// keeps track of its active menus and consumes the signal at its safe point.
inline std::atomic<uint64_t> render_sequence{0};
inline thread_local uint64_t sampled_sequence = 0;
inline thread_local bool between_ticks = false;
inline thread_local std::vector<uint32_t> animated_states;

inline void RemoveAnimatedState(uint32_t state) {
  std::erase(animated_states, state);
}

inline uint32_t GraphicsOptions(uint32_t state, const float* args, uint32_t count, float* results) {
  if (args[0] == 13.0f && (count == 1 || count == 2)) {
    const auto size = count == 1 ? scene_resolution::AppliedResolution()
                                 : scene_resolution::RequestedResolution();
    results[0] = float(size[0]);
    results[1] = float(size[1]);
    return 2;
  }
  if (args[0] == 14.0f && count == 3 && args[1] >= 0 && args[1] <= 16384 &&
      args[2] >= 0 && args[2] <= 16384) {
    const auto width = uint32_t(args[1]);
    const auto height = uint32_t(args[2]);
    results[0] = float(scene_resolution::SaveResolution(width, height));
    return 1;
  }
  if (args[0] == 15.0f && count == 2) {
    uint16_t mask = 0;
    if (args[1] == 1.0f || args[1] == 2.0f) mask = graphics_options::kConfirm;
    if (args[1] == 2.0f) mask |= graphics_options::kBack;
    const uint16_t presses = graphics_options::Poll(state, mask);
    results[0] = float(bool(presses & graphics_options::kConfirm));
    results[1] = float(bool(presses & graphics_options::kBack));
    return 2;
  }
  if (count >= 2 && args[1] >= 1 && args[1] < int(graphics_settings::Option::Count)) {
    const auto option = graphics_settings::Option(int(args[1]));
    if (args[0] == 16.0f && count == 2) {
      const auto selection = graphics_settings::Read(option);
      results[0] = float(selection.requested);
      results[1] = float(selection.active);
      results[2] = float(selection.restart);
      return 3;
    }
    if (args[0] == 17.0f && count == 3 && args[2] >= -1 && args[2] <= 240) {
      results[0] = float(graphics_settings::Save(option, int(args[2])));
      return 1;
    }
  }
  return 0;
}

inline void RenderFrame() {
  render_sequence.fetch_add(1, std::memory_order_relaxed);
}

inline void Evaluate(PPCContext& ctx, uint8_t* base) {
  const uint32_t state = ctx.r3.u32;
  const uint32_t top = REX_LOAD_U32(state + 8);
  const uint32_t first = REX_LOAD_U32(state + 12);
  const uint32_t limit = REX_LOAD_U32(state + 28);
  constexpr uint32_t kNumber = 3;
  constexpr uint32_t kSlotSize = 8;
  std::array<float, 11> args;
  std::array<float, 3> results;
  ctx.r3.u64 = 0;
  if (top <= first || top - first > args.size() * kSlotSize ||
      (top - first) % kSlotSize || top > limit ||
      limit - top < results.size() * kSlotSize) {
    return;
  }
  const uint32_t count = (top - first) / kSlotSize;
  if (REX_LOAD_U32(first + 4) == kNumber) {
    const float op = std::bit_cast<float>(REX_LOAD_U32(first));
    if ((op == 8.0f || op == 11.0f) && count == 1) {
      if (op == 8.0f) {
        if (!render_sequence.load(std::memory_order_relaxed)) return;
        if (std::find(animated_states.begin(), animated_states.end(), state) ==
            animated_states.end()) {
          animated_states.push_back(state);
        }
      }
      const float result = op == 8.0f || between_ticks ? 1.0f : 0.0f;
      REX_STORE_U32(top, std::bit_cast<uint32_t>(result));
      REX_STORE_U32(top + 4, kNumber);
      REX_STORE_U32(state + 8, top + kSlotSize);
      ctx.r3.u64 = 1;
      return;
    }
    if (op == 9.0f && count == 1) {
      RemoveAnimatedState(state);
      return;
    }
  }
  for (uint32_t i = 0; i < count; ++i) {
    const uint32_t slot = first + i * kSlotSize;
    if (REX_LOAD_U32(slot + 4) != kNumber) return;
    args[i] = std::bit_cast<float>(REX_LOAD_U32(slot));
  }
  const uint32_t written = args[0] >= 13.0f
      ? GraphicsOptions(state, args.data(), count, results.data())
      : fable2_menu_navigation(args.data(), count, results.data());
  for (uint32_t i = 0; i < written; ++i) {
    const uint32_t slot = top + i * kSlotSize;
    REX_STORE_U32(slot, std::bit_cast<uint32_t>(results[i]));
    REX_STORE_U32(slot + 4, kNumber);
  }
  REX_STORE_U32(state + 8, top + written * kSlotSize);
  ctx.r3.u64 = written;
}

inline void Install(rex::runtime::FunctionDispatcher* dispatcher) {
  guest_callback = dispatcher->AllocateThunk(&Evaluate, 0x82BB2528);
}

inline void Register(PPCContext& ctx, uint8_t* base, uint32_t state) {
  constexpr uint32_t kPushClosure = 0x8227B7E0;
  constexpr uint32_t kSetField = 0x82BC5EB0;
  constexpr int32_t kGlobalsIndex = -10002;
  constexpr char kName[] = "__f2_menu_navigation";
  if (!guest_callback || !rex::runtime::ResolveIndirectFunction(kPushClosure) ||
      !rex::runtime::ResolveIndirectFunction(kSetField)) {
    return;
  }

  const PPCContext saved = ctx;
  ctx.r1.u64 -= 128;
  REX_STORE_U32(ctx.r1.u32, saved.r1.u32);
  const uint32_t name = ctx.r1.u32 + 64;
  std::memcpy(REX_RAW_ADDR(name), kName, sizeof(kName));

  ctx.r3.u64 = state;
  ctx.r4.u64 = guest_callback;
  ctx.r5.u64 = 0;
  REX_CALL_INDIRECT_FUNC(kPushClosure);
  ctx.r3.u64 = state;
  ctx.r4.s64 = kGlobalsIndex;
  ctx.r5.u64 = name;
  REX_CALL_INDIRECT_FUNC(kSetField);
  ctx = saved;
}

}  // namespace fable2::menu_navigation

#endif
