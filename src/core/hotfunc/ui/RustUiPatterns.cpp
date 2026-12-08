#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiPatterns.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(sub_82BC5510);
DECLARE_REX_FUNC(sub_82BD2FF8);

namespace {

constexpr int64_t kErrors = -2112946176;
constexpr int64_t kClassJumpTable = -2101542912 + 11112;
struct AtomStart { uint32_t byte; uint64_t cursor; };
struct SetEnd { uint64_t cursor; bool closed; };
struct ClassType { uint64_t index; uint32_t jump; uint16_t mask; uint32_t resume; bool zero_class; };
struct SetMatch {
  uint64_t cursor;
  uint32_t peek;
  int32_t compared_left, compared_right;
  bool peeked;
  uint8_t action;
};
struct Span { uint64_t next; int64_t difference; uint32_t last; };
struct Capture { uint32_t level, position, length; };
struct CaptureMatch {
  uint64_t position, source, end;
  int64_t difference;
  uint32_t source_byte, length, limit;
  bool fits;
};
struct CapturePosition { uint32_t origin, lua, top; int64_t index; uint64_t next; double number; };

extern "C" {
AtomStart fable2_ui_pattern_atom(uint8_t*, uint64_t);
SetEnd fable2_ui_pattern_set_end(uint8_t*, uint64_t, bool);
ClassType fable2_ui_pattern_class_type(uint8_t*, uint64_t);
uint32_t fable2_ui_pattern_class_flags(uint8_t*, uint32_t, uint32_t);
SetMatch fable2_ui_pattern_set_match(uint8_t*, uint64_t, uint32_t, int32_t);
Span fable2_ui_pattern_limited_span(uint8_t*, uint64_t, uint32_t, uint8_t);
Capture fable2_ui_pattern_capture(uint8_t*, uint32_t, uint32_t);
void fable2_ui_pattern_begin_capture(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_pattern_pop_capture(uint8_t*, uint32_t);
CaptureMatch fable2_ui_pattern_match_capture(uint8_t*, uint32_t, uint64_t, uint32_t);
CapturePosition fable2_ui_pattern_push_position(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_pattern_result_count(uint8_t*, uint32_t, uint32_t);
}

struct PatternCall : fable2::ui::GuestFrame {
  void Error(uint32_t match, int64_t offset, uint32_t resume) const {
    ctx.r11.s64 = kErrors;
    ctx.r3.u64 = REX_LOAD_U32(match + 8);
    ctx.r4.s64 = kErrors + offset;
    Call(ProcessAndProcessAndProcess154_82BC6A18, resume);
  }

  void ClassEnd() const {
    Enter(__savegprlr_29, 0x82BD2A60, 128);
    ctx.r29.u64 = ctx.r3.u64;
    const auto atom = fable2_ui_pattern_atom(base, ctx.r4.u64);
    ctx.r31.u64 = atom.cursor;
    ctx.r11.s64 = static_cast<int8_t>(atom.byte);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, '%', ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) Error(ctx.r29.u32, 9652, 0x82BD2B14);
      ctx.r31.u64 += 1;
    } else {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, '[', ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r31.u64 += REX_LOAD_U8(ctx.r31.u32) == '^';
        ctx.r30.s64 = kErrors + 9688;
        auto result = fable2_ui_pattern_set_end(base, ctx.r31.u64, false);
        while (!result.closed) {
          ctx.r31.u64 = result.cursor;
          ctx.r11.u64 = 0;
          ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
          ctx.r4.u64 = ctx.r30.u64;
          ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
          Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD2AC0);
          result = fable2_ui_pattern_set_end(base, ctx.r31.u64, true);
        }
        ctx.r11.u64 = ']';
        ctx.cr6.compare<uint32_t>(']', ']', ctx.xer);
        ctx.r31.u64 = result.cursor + 1;
      }
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 128);
  }

  void MatchClass() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    const auto type = fable2_ui_pattern_class_type(base, ctx.r30.u64);
    ctx.lr = 0x82BD2B44;
    ctx.r3.u64 = type.index + 'a';
    ctx.r11.u64 = type.index;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 25, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = kClassJumpTable;
      ctx.r0.u64 = type.jump;
      ctx.ctr.u64 = ctx.r0.u64;
    }
    if (type.mask || type.zero_class) {
      if (type.zero_class) {
        ctx.r11.u64 = std::countl_zero(ctx.r31.u32);
        ctx.r31.u64 = ctx.r31.u32 == 0;
      } else {
        Call(GetGlobalValue_82CB7D90, type.resume);
        ctx.r11.u64 = ctx.r31.u32 << 1;
        ctx.r10.u64 = fable2_ui_pattern_class_flags(base, ctx.r3.u32, ctx.r31.u32);
        ctx.r31.u64 = ctx.r10.u32 & type.mask;
        if (type.mask & 0x100) ctx.r31.u64 |= (ctx.r10.u64 & 0x1ff) << 32;
      }
      Call(GetGlobalValue_82CB7D90, 0x82BD2C98);
      ctx.r11.u64 = ctx.r30.u32 << 1;
      ctx.r10.u64 = fable2_ui_pattern_class_flags(base, ctx.r3.u32, ctx.r30.u32);
      ctx.r9.u64 = ctx.r10.u32 & 2;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r31.u64;
      } else {
        ctx.r11.u64 = std::countl_zero(ctx.r31.u32);
        ctx.r3.u64 = ctx.r31.u32 == 0;
      }
    } else {
      ctx.r11.u64 = ctx.r31.u64 - ctx.r30.u64;
      ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
      ctx.r3.u64 = ctx.r11.u32 == 0;
    }
    LeaveInline(112, true);
  }

  void MatchSet() const {
    Enter(__savegprlr_27, 0x82BD2CF0, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + 1);
    const bool inclusive = ctx.r11.u32 != '^';
    ctx.r27.u64 = inclusive;
    if (!inclusive) ++ctx.r4.u64;
    ctx.r31.u64 = ctx.r4.u64 + 1;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r28.u32, ctx.xer);
    while (ctx.cr6.lt) {
      const auto step = fable2_ui_pattern_set_match(base, ctx.r31.u64, ctx.r28.u32, ctx.r29.s32);
      ctx.r31.u64 = step.cursor;
      ctx.r30.u64 = step.cursor + 2;
      if (step.peeked) ctx.r10.u64 = step.peek;
      if (step.action == 1) {
        ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32);
        ctx.cr6.compare<int32_t>(step.compared_left, step.compared_right, ctx.xer);
        ctx.r3.u64 = ctx.r27.u64;
        Leave(__restgprlr_27, 128);
        return;
      }
      if (step.action == 0) {
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r28.u32, ctx.xer);
        break;
      }
      ctx.r11.u64 = '%';
      ctx.cr6.compare<uint32_t>('%', '%', ctx.xer);
      ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32);
      ctx.r3.u64 = ctx.r29.u64;
      Call(sub_82BD2B20, 0x82BD2D44);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r27.u64;
        Leave(__restgprlr_27, 128);
        return;
      }
      ++ctx.r31.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r28.u32, ctx.xer);
    }
    ctx.r11.u64 = std::countl_zero(ctx.r27.u32);
    ctx.r3.u64 = !inclusive;
    Leave(__restgprlr_27, 128);
  }

  void Greedy() const {
    Enter(__savegprlr_26, 0x82BD2DC8, 144);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    ctx.r29.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.lt) {
      const uint8_t atom = REX_LOAD_U8(ctx.r31.u32);
      ctx.r30.u64 = ctx.r26.u64;
      if (atom == '%' || atom == '[') {
        do {
          ctx.r10.u64 = atom;
          ctx.r11.u64 = atom;
          ctx.r3.u64 = REX_LOAD_U8(ctx.r30.u32);
          ctx.cr6.compare<int32_t>(atom, atom, ctx.xer);
          if (atom == '%') {
            ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
            Call(sub_82BD2B20, 0x82BD2E40);
          } else {
            ctx.r4.u64 = ctx.r31.u64;
            ctx.r5.u64 = ctx.r27.u64 - 1;
            Call(sub_82BD2CE8, 0x82BD2E34);
          }
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
          if (ctx.cr6.eq) break;
          ++ctx.r30.u64;
          ++ctx.r29.u64;
          ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
          ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
        } while (ctx.cr6.lt);
      } else {
        const auto span = fable2_ui_pattern_limited_span(base, ctx.r26.u64, ctx.r11.u32, atom);
        ctx.r30.u64 = span.next;
        ctx.r29.u64 = span.next - ctx.r26.u64;
        ctx.r3.u64 = span.last;
        ctx.r10.u64 = atom;
        ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
        if (atom != '.') {
          ctx.r10.s64 = span.difference;
          ctx.r9.u64 = std::countl_zero(ctx.r10.u32);
          ctx.r3.u64 = span.difference == 0;
          if (static_cast<uint32_t>(span.next) < ctx.r11.u32) ctx.r11.u64 = atom;
        }
      }
      ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
      if (ctx.cr6.lt) {
        ctx.r3.u64 = 0;
        Leave(__restgprlr_26, 144);
        return;
      }
    }

    ctx.r31.u64 = ctx.r27.u64 + 1;
    do {
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r26.u64 + ctx.r29.u64;
      ctx.r3.u64 = ctx.r28.u64;
      Call(sub_82BD2FF8, 0x82BD2E78);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        Leave(__restgprlr_26, 144);
        return;
      }
      ctx.xer.ca = ctx.r29.u32 > 0;
      --ctx.r29.u64;
      ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    } while (!ctx.cr0.lt);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_26, 144);
  }

  void BeginCapture() const {
    Enter(__savegprlr_27, 0x82BD2EA0, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    ctx.r30.u64 = fable2_ui_pattern_result_count(base, ctx.r31.u32, 0);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 32, ctx.xer);
    if (!ctx.cr6.lt) Error(ctx.r31.u32, 9740, 0x82BD2ED0);
    ctx.r11.u64 = ctx.r30.u32 << 3;
    ctx.r10.u64 = ctx.r30.u64 + 2;
    ctx.r9.u64 = ctx.r11.u64 + ctx.r31.u64;
    ctx.r8.u64 = ctx.r10.u32 << 3;
    ctx.r7.u64 = ctx.r30.u64 + 1;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_pattern_begin_capture(base, ctx.r31.u32, ctx.r30.u32, ctx.r29.u32, ctx.r27.u32);
    Call(sub_82BD2FF8, 0x82BD2F00);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r11.u64 = fable2_ui_pattern_pop_capture(base, ctx.r31.u32);
    Leave(__restgprlr_27, 160);
  }

  void MatchCapture() const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.xer.ca = ctx.r5.u32 > 48;
    ctx.r3.u64 = ctx.r5.u64 - 49;
    ctx.cr0.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    bool valid = !ctx.cr0.lt;
    if (valid) {
      ctx.r11.u64 = fable2_ui_pattern_result_count(base, ctx.r31.u32, 0);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, ctx.r11.s32, ctx.xer);
      valid = ctx.cr6.lt;
      if (valid) {
        const auto entry = fable2_ui_pattern_capture(base, ctx.r31.u32, ctx.r3.u32);
        ctx.r11.u64 = ctx.r31.u64 + (ctx.r3.u32 << 3);
        ctx.r10.u64 = entry.length;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, -1, ctx.xer);
        valid = !ctx.cr6.eq;
      }
    }
    if (!valid) Error(ctx.r31.u32, 9604, 0x82BD2F74);

    const auto result = fable2_ui_pattern_match_capture(base, ctx.r31.u32, ctx.r30.u64, ctx.r3.u32);
    ctx.r11.u64 = ctx.r3.u32 << 3;
    ctx.r10.u64 = result.limit;
    ctx.r9.u64 = ctx.r31.u64 + ctx.r11.u64;
    ctx.r7.u64 = ctx.r10.u64 - ctx.r30.u64;
    ctx.r8.u64 = result.length;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r8.u32, ctx.xer);
    if (result.fits) {
      ctx.r7.u64 = (ctx.r3.u32 + 2) << 3;
      ctx.r9.s64 = result.difference;
      ctx.r11.u64 = result.position;
      ctx.r10.u64 = result.source;
      if (result.length) {
        ctx.r7.u64 = result.end;
        ctx.r6.u64 = result.source_byte;
        ctx.cr0.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
      }
      ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    }
    ctx.r3.u64 = result.fits && result.difference == 0 ? ctx.r30.u64 + result.length : 0;
    LeaveInline(128, true);
  }

  void PushCapture() const {
    Enter(__savegprlr_29, 0x82BD3598, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r11.u64 = fable2_ui_pattern_result_count(base, ctx.r31.u32, 0);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r5.u64 = ctx.r6.u64 - ctx.r4.u64;
        Call(InsertHashEntry_8219CDA8, 0x82BD35C8);
      } else {
        Error(ctx.r31.u32, 9604, 0x82BD35DC);
      }
      Leave(__restgprlr_29, 160);
      return;
    }
    const auto capture = fable2_ui_pattern_capture(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r11.u64 = ctx.r31.u64 + (ctx.r30.u32 << 3);
    ctx.r29.u64 = capture.length;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, -1, ctx.xer);
    bool position = false;
    if (ctx.cr6.eq) {
      Error(ctx.r31.u32, 9796, 0x82BD3608);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r29.s32, -2, ctx.xer);
      position = ctx.cr6.eq;
    }
    if (position) {
      ctx.fpscr.disableFlushMode();
      const auto value = fable2_ui_pattern_push_position(base, ctx.r31.u32, capture.position, ctx.r1.u32 + 112);
      ctx.r10.u64 = value.origin;
      ctx.r9.u64 = value.lua;
      ctx.r8.u64 = 3;
      ctx.r7.u64 = (ctx.r30.u32 + 2) << 3;
      ctx.r6.u64 = value.top;
      ctx.r5.u64 = capture.position;
      ctx.r4.u64 = ctx.r5.u64 - ctx.r10.u64 + 1;
      ctx.r3.s64 = value.index;
      ctx.f0.s64 = value.index;
      ctx.f13.f64 = value.number;
      ctx.f12.f64 = static_cast<float>(value.number);
      ctx.r11.u64 = value.next;
    } else {
      ctx.r11.u64 = ctx.r30.u64 + 2;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r10.u64 = ctx.r11.u32 << 3;
      ctx.r4.u64 = capture.position;
      Call(InsertHashEntry_8219CDA8, 0x82BD3620);
    }
    Leave(__restgprlr_29, 160);
  }

  void PushCaptures() const {
    Enter(__savegprlr_27, 0x82BD3690, 160);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    const uint32_t count = fable2_ui_pattern_result_count(base, ctx.r29.u32, 0);
    ctx.cr6.compare<int32_t>(count, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    ctx.r30.u64 = fable2_ui_pattern_result_count(base, ctx.r29.u32, ctx.r28.u32);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC5510, 0x82BD36C8);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kErrors;
      ctx.r10.s64 = kErrors;
      ctx.r5.s64 = kErrors + 9740;
      ctx.r4.s64 = kErrors + 8100;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD36E8);
    }
    ctx.r31.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      do {
        ctx.r6.u64 = ctx.r27.u64;
        ctx.r5.u64 = ctx.r28.u64;
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r29.u64;
        Call(sub_82BD3590, 0x82BD3708);
        ++ctx.r31.u64;
        ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r30.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r3.u64 = ctx.r30.u64;
    Leave(__restgprlr_27, 160);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)     \
  extern "C" REX_FUNC(symbol) {                        \
    if (fable2::functrace::enabled()) {                \
      __imp__##symbol(ctx, base);                      \
      return;                                         \
    }                                                 \
    PatternCall{{ctx, base}}.operation(__VA_ARGS__);   \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiPatterns.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
