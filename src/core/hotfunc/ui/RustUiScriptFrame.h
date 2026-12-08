#pragma once

#include "RustUiGuestFrame.h"

namespace fable2::ui {

inline constexpr int64_t kScriptConstants = -2113339392;
inline constexpr int64_t kMissing = kScriptConstants + 1876;
struct StackReturn { uint32_t source, payload, tag, previous_top, next; };
struct ArgumentStack { uint32_t bottom, top; uint64_t delta; int32_t count; bool carry; };
struct ConstructorArgs { uint32_t top, bottom; int64_t first_type; bool expects_copy; };

extern "C" StackReturn fable2_ui_vector_stack_self(uint8_t*, uint32_t, uint32_t);
extern "C" ArgumentStack fable2_ui_script_argument_stack(uint8_t*, uint32_t);
extern "C" ConstructorArgs fable2_ui_script_constructor_args(uint8_t*, uint32_t, uint32_t);

struct ScriptFrame : GuestFrame {
  void Argument(uint64_t state, uint32_t index, PPCFunc* getter, uint32_t resume) const {
    ctx.r3.u64 = state;
    ctx.r4.u64 = index;
    Call(getter, resume);
  }

  void ReturnSelf(uint32_t state) const {
    ctx.r10.u64 = REX_LOAD_U32(state + 12);
    ctx.r11.u64 = REX_LOAD_U32(state + 8);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    const auto result = fable2_ui_vector_stack_self(base, state, static_cast<uint32_t>(kMissing));
    ctx.r10.s64 = ctx.cr6.lt ? result.source : kMissing;
    ctx.r9.u64 = result.payload;
    ctx.r8.u64 = result.tag;
    ctx.r11.u64 = result.previous_top;
    ctx.r7.u64 = ctx.r11.u64 + 8;
    ctx.r3.u64 = 1;
  }
};

}  // namespace fable2::ui
