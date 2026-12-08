#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptDebug.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_19);
DECLARE_REX_FUNC(__restgprlr_19);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess5_82BCCD58);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess155_82BC88B8);
DECLARE_REX_FUNC(ProcessAdjustPosition_82BCA340);
DECLARE_REX_FUNC(ProcessAndConvertFloat_82BCA588);
DECLARE_REX_FUNC(FindChar_82CA3980);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ComputeHash_8227BA30);
DECLARE_REX_FUNC(ProcessAndHashAndStore2_82BC83E8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1765_8223F888);
DECLARE_REX_FUNC(ProcessAndDispatchElements2_822CE098);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess158_82BCCB88);
DECLARE_REX_FUNC(IncrementAndCheckThreshold_8219EE00);
DECLARE_REX_FUNC(sub_82BC8870);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess148_82A2ED70);
DECLARE_REX_FUNC(__savegprlr_22);
DECLARE_REX_FUNC(__restgprlr_22);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess147_82A2B328);
DECLARE_REX_FUNC(sub_82BCCA50);

namespace {
constexpr int64_t kScriptDebugLabels = -2112946176;
constexpr int64_t kScriptNameJumpTable = -2101542912 - 27712;

struct PrototypeValidation {
  uint64_t r0, r3, r6, r7, r8, r9, r10, r11, ctr;
  int8_t cr0, cr6;
  uint8_t carry;
};
struct ScriptNameInstruction { uint32_t opcode, destination, source, key, constant_offset, wide_constant_offset; };

enum class ScriptDebugOption : uint8_t { LeaveStack, Source, CurrentLine, Upvalues, CallingName, Invalid };
struct ScriptSourceInfo { uint64_t source; uint32_t prototype, first_line, last_line; };
struct DebugStackClosure { uint64_t top; uint32_t closure; };
struct DebugFrameClosure { uint64_t address; uint32_t doubled, displacement, function_slot, closure; };

enum class ScriptFormatAction : uint8_t { String, Character, Integer, Number, Pointer, Percent, Literal };
struct ParsedScriptNumber { double rounded; uint32_t stored_bits; };
struct ScriptFormatResult { uint32_t top, consumed; uint64_t cursor; uint32_t payload; };
struct ScriptErrorStack { uint32_t top, previous, previous_tag, handler, handler_tag; };

struct ScriptTypedSlot {
  uint32_t frame, tag_offset, type_name, end;
  uint64_t cursor;
  int8_t comparison;
  bool matched;
};
struct ScriptTypePair { uint32_t left_tag, left_offset, left, right; uint8_t left_class, right_class; };
struct DebugWriterMetadata { uint32_t value, stripped; };
struct DebugWriterElement { uint32_t array; uint64_t location; uint32_t value; };

extern "C" {
ScriptTypedSlot fable2_ui_find_script_typed_slot(uint8_t*, uint32_t, uint32_t);
ScriptTypePair fable2_ui_script_type_pair(uint8_t*, uint32_t, uint32_t);
DebugWriterMetadata fable2_ui_read_prototype_debug_metadata(uint8_t*, uint32_t, uint32_t, uint32_t);
DebugWriterElement fable2_ui_read_prototype_debug_element(uint8_t*, uint32_t, uint32_t, uint64_t, uint32_t);
ScriptFormatAction fable2_ui_script_format_action(uint8_t);
uint32_t fable2_ui_write_script_format_character(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_read_script_format_argument(uint8_t*, uint64_t, bool);
ParsedScriptNumber fable2_ui_round_parsed_script_number(double);
ScriptFormatResult fable2_ui_finish_script_format(uint8_t*, uint32_t, uint32_t);
ScriptErrorStack fable2_ui_prepare_script_error_handler(uint8_t*, uint32_t, uint32_t);
void fable2_ui_script_store_format_args(uint8_t*, uint32_t, const uint64_t*);
ScriptDebugOption fable2_ui_script_debug_option(uint8_t);
void fable2_ui_initialize_script_debug_info(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ScriptSourceInfo fable2_ui_read_script_source_info(uint8_t*, uint32_t, uint32_t);
DebugStackClosure fable2_ui_pop_script_debug_closure(uint8_t*, uint32_t);
DebugFrameClosure fable2_ui_read_script_debug_closure(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
void fable2_ui_write_script_value(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_validate_script_prototype(uint8_t*, uint64_t, uint64_t, PrototypeValidation*);
ScriptNameInstruction fable2_ui_decode_script_name_instruction(uint32_t);
void fable2_ui_write_script_name_hint(uint8_t*, uint32_t, uint32_t);
}

struct ScriptDebug : fable2::ui::GuestFrame {
  void GrowDebugStackIfNeeded(const PPCRegister& state, uint32_t grow_resume) const {
    if (!ctx.cr6.gt) {
      ctx.r11.u64 = REX_LOAD_U32(state.u32 + 44);
      ctx.r3.u64 = state.u64;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
      ctx.r4.u64 = ctx.cr6.lt ? ctx.r11.u64 + 1 : uint32_t(ctx.r11.u32 * 2);
      Call(ProcessAndDispatchAndProcess5_82BCCD58, grow_resume);
    }
  }

  void AddDebugStackEntry(const PPCRegister& state, uint32_t grow_resume) const {
    ctx.r11.u64 = REX_LOAD_U32(state.u32 + 28);
    ctx.r10.u64 = REX_LOAD_U32(state.u32 + 8);
    ctx.r9.u64 = ctx.r11.u64 - ctx.r10.u64;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 8, ctx.xer);
    GrowDebugStackIfNeeded(state, grow_resume);
    ctx.r11.u64 = fable2_ui_script_step_top(base, state.u32, 8);
  }

  void PushActiveScriptLines() const {
    Enter(__savegprlr_26, 0x82BC8930, 144);
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    if (!ctx.cr6.eq || ctx.r27.u32 == 0) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
      ctx.r10.u64 = 0;
    } else {
      ctx.r5.u64 = ctx.r4.u64 = 0;
      Call(ProcessAdjustPosition_82BCA340, 0x82BC895C);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 16);
      ctx.r26.u64 = ctx.r3.u64;
      ctx.r31.u64 = 0;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
      ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r28.u64 = 1;
        do {
          ctx.r4.u64 = ctx.r26.u64;
          ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32);
          ctx.r3.u64 = ctx.r29.u64;
          Call(ProcessAndConvertFloat_82BCA588, 0x82BC898C);
          fable2_ui_write_script_value(base, ctx.r3.u32, ctx.r28.u32, ctx.r28.u32);
          ++ctx.r31.u64;
          ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 16);
          ctx.r30.u64 += 4;
          ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
          ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r10.s32, ctx.xer);
        } while (ctx.cr6.lt);
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
      ctx.r10.u64 = 5;
      fable2_ui_write_script_name_hint(base, ctx.r11.u32, ctx.r26.u32);
    }
    fable2_ui_write_script_name_hint(base, ctx.r11.u32 + 4, ctx.r10.u32);
    AddDebugStackEntry(ctx.r29, 0x82BC89F8);
    Leave(__restgprlr_26, 144);
  }

  void FillDebugSource() const {
    ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 6);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      SetDebugField(12, ctx.r28);
      ctx.r5.u64 = 60;
      SetDebugField(28, ctx.r29);
      ctx.r4.u64 = ctx.r27.u32;
      SetDebugField(32, ctx.r29);
      ctx.r3.u64 = ctx.r31.u64 + 36;
      SetDebugField(16, ctx.r27);
      Call(ProcessAndProcessAndProcess148_82A2ED70, 0x82BC8BD0);
      return;
    }
    const auto source = fable2_ui_read_script_source_info(base, ctx.r30.u32, ctx.r31.u32);
    ctx.r10.u64 = source.source;
    ctx.r11.u64 = ctx.r23.u64;
    ctx.r9.u64 = source.prototype;
    ctx.r8.u64 = source.first_line;
    ctx.r6.u64 = ctx.r8.u32;
    ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
    ctx.r7.u64 = source.prototype;
    ctx.r5.u64 = source.last_line;
    if (!ctx.cr6.eq) ctx.r11.u64 = ctx.r24.u64;
    SetDebugField(12, ctx.r11);
    ctx.r5.u64 = 60;
    ctx.r3.u64 = ctx.r31.u64 + 36;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    Call(ProcessAndProcessAndProcess148_82A2ED70, 0x82BC8C24);
  }

  void SetDebugField(uint32_t offset, const PPCRegister& value) const {
    fable2_ui_write_script_name_hint(base, ctx.r31.u32 + offset, value.u32);
  }

  void FillDebugInfo() const {
    Enter(__savegprlr_19, 0x82BC8A18, 192);
    ctx.r30.u64 = ctx.r6.u64;
    ctx.r22.u64 = ctx.r3.u64;
    ctx.r20.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r26.u64 = ctx.r7.u64;
    ctx.r19.u64 = 1;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2113929216;
      ctx.r10.s64 = ctx.r9.s64 = kScriptDebugLabels;
      ctx.r29.s64 = -1;
      ctx.r8.s64 = ctx.r11.s64 + 3224;
      ctx.r7.s64 = ctx.r9.s64 + 11532;
      ctx.r6.s64 = ctx.r10.s64 + 11524;
      ctx.r4.u64 = ctx.r7.u64;
      ctx.r5.u64 = 60;
      ctx.r3.u64 = ctx.r31.u64 + 36;
      fable2_ui_initialize_script_debug_info(base, ctx.r31.u32, ctx.r8.u32, ctx.r6.u32, ctx.r7.u32);
      Call(ProcessAndProcessAndProcess148_82A2ED70, 0x82BC8A84);
      ctx.r5.u64 = 0;
      ctx.r3.u64 = 1;
      SetDebugField(24, ctx.r5);
      Leave(__restgprlr_19, 192);
      return;
    }

    ctx.r11.u64 = REX_LOAD_U8(ctx.r20.u32);
    ctx.r6.s64 = ctx.r11.s8;
    ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r9.s64 = ctx.r8.s64 = ctx.r10.s64 = kScriptDebugLabels;
      ctx.r7.s64 = -2113077248;
      ctx.r11.s64 = -2113929216;
      ctx.r29.s64 = -1;
      ctx.r21.u64 = 0;
      ctx.r24.s64 = ctx.r9.s64 - 6812;
      ctx.r23.s64 = ctx.r8.s64 + 11516;
      ctx.r28.s64 = ctx.r7.s64 - 12432;
      ctx.r27.s64 = ctx.r10.s64 + 11508;
      ctx.r25.s64 = ctx.r11.s64 + 3224;
      do {
        ctx.r11.u64 = ctx.r6.u64 - 76;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 41, ctx.xer);
        if (!ctx.cr6.gt) {
          ctx.r12.s64 = -2101542912 - 29956;
          ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r11.u32 * 4);
          ctx.ctr.u64 = ctx.r0.u64;
        }
        switch (fable2_ui_script_debug_option(ctx.r6.u8)) {
          case ScriptDebugOption::LeaveStack: break;
          case ScriptDebugOption::Source: FillDebugSource(); break;
          case ScriptDebugOption::CurrentLine:
            ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
            ctx.r3.u64 = ctx.r29.u64;
            if (!ctx.cr6.eq) {
              ctx.r4.u64 = ctx.r26.u64;
              ctx.r3.u64 = ctx.r22.u64;
              Call(ProcessAndProcessAndProcess155_82BC88B8, 0x82BC8C3C);
            }
            SetDebugField(20, ctx.r3);
            break;
          case ScriptDebugOption::Upvalues:
            ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 7);
            SetDebugField(24, ctx.r11);
            break;
          case ScriptDebugOption::CallingName:
            ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
            if (ctx.cr6.eq) ctx.r3.u64 = ctx.r21.u64;
            else {
              ctx.r5.u64 = ctx.r31.u64 + 4;
              ctx.r4.u64 = ctx.r26.u64;
              ctx.r3.u64 = ctx.r22.u64;
              Call(sub_82BC9560, 0x82BC8C74);
            }
            ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
            SetDebugField(8, ctx.r3);
            if (ctx.cr6.eq) {
              SetDebugField(8, ctx.r25);
              SetDebugField(4, ctx.r21);
            }
            break;
          case ScriptDebugOption::Invalid:
            ctx.r19.u64 = ctx.r21.u64;
            break;
        }
        ++ctx.r20.u64;
        ctx.r11.u64 = REX_LOAD_U8(ctx.r20.u32);
        ctx.r6.s64 = ctx.r11.s8;
        ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    ctx.r3.u64 = ctx.r19.u64;
    Leave(__restgprlr_19, 192);
  }

  void QueryDebugInfo() const {
    Enter(__savegprlr_28, 0x82BC8CC0, 128);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r7.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r29.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, '>', ctx.xer);
    if (ctx.cr6.eq) {
      ++ctx.r29.u64;
      const auto value = fable2_ui_pop_script_debug_closure(base, ctx.r31.u32);
      ctx.r11.u64 = value.top;
      ctx.r30.u64 = value.closure;
    } else {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 96);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto value = fable2_ui_read_script_debug_closure(base, ctx.r31.u32, ctx.r11.u32);
        ctx.r9.u64 = value.doubled;
        ctx.r11.u64 = value.displacement;
        ctx.r7.u64 = value.address;
        ctx.r10.u64 = value.function_slot;
        ctx.r30.u64 = value.closure;
      }
    }
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndConstructAndProcess24_82BC8A10, 0x82BC8D30);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r4.u64 = 'f';
    ctx.r3.u64 = ctx.r29.u64;
    Call(FindChar_82CA3980, 0x82BC8D40);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      ctx.r10.u64 = 0;
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = 6;
        fable2_ui_write_script_name_hint(base, ctx.r11.u32, ctx.r30.u32);
      }
      fable2_ui_write_script_name_hint(base, ctx.r11.u32 + 4, ctx.r10.u32);
      AddDebugStackEntry(ctx.r31, 0x82BC8D98);
    }
    ctx.r4.u64 = 'L';
    ctx.r3.u64 = ctx.r29.u64;
    Call(FindChar_82CA3980, 0x82BC8DB0);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC8928, 0x82BC8DC4);
    }
    ctx.r3.u64 = ctx.r28.u64;
    Leave(__restgprlr_28, 128);
  }

  uint32_t AlignFormatArgument() const {
    const uint32_t aligned = uint32_t(ctx.r29.u64 + 7) & ~7u;
    ctx.r29.u64 = uint64_t(aligned) + 8;
    return aligned;
  }

  void FormatNumericArgument(bool floating) const {
    ctx.r10.u64 = AlignFormatArgument();
    uint32_t resume = 0x82BC8754;
    const auto destination = ctx.r11.u32;
    ctx.fpscr.disableFlushMode();
    if (floating) {
      ctx.f0.u64 = fable2_ui_read_script_format_argument(base, ctx.r10.u64, true);
      fable2_ui_write_script_name_hint(base, destination + 4, ctx.r27.u32);
      const auto number = fable2_ui_round_parsed_script_number(ctx.f0.f64);
      ctx.f13.f64 = number.rounded;
      fable2_ui_write_script_name_hint(base, destination, number.stored_bits);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
      ctx.r7.u64 = ctx.r8.u64 - ctx.r9.u64;
      ctx.cr6.compare<int32_t>(ctx.r7.s32, 8, ctx.xer);
      resume = 0x82BC87B0;
    } else {
      ctx.r9.u64 = fable2_ui_read_script_format_argument(base, ctx.r10.u64, false);
      fable2_ui_write_script_name_hint(base, destination + 4, ctx.r27.u32);
      ctx.r8.s64 = ctx.r9.s32;
      REX_STORE_U64(ctx.r1.u32 + 88, ctx.r8.u64);
      ctx.f0.u64 = ctx.r8.u64;
      ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
      const auto number = fable2_ui_round_parsed_script_number(ctx.f13.f64);
      ctx.f12.f64 = number.rounded;
      fable2_ui_write_script_name_hint(base, destination, number.stored_bits);
      ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
      ctx.r5.u64 = ctx.r6.u64 - ctx.r7.u64;
      ctx.cr6.compare<int32_t>(ctx.r5.s32, 8, ctx.xer);
    }
    GrowDebugStackIfNeeded(ctx.r31, resume);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void FormatTextArgument(ScriptFormatAction action) const {
    switch (action) {
      case ScriptFormatAction::String:
        ctx.r11.u64 = AlignFormatArgument();
        ctx.r4.u64 = fable2_ui_read_script_format_argument(base, ctx.r11.u64, false);
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
        if (ctx.cr6.eq) ctx.r4.u64 = ctx.r22.u64;
        break;
      case ScriptFormatAction::Character:
        ctx.r11.u64 = AlignFormatArgument();
        ctx.r4.u64 = ctx.r1.u64 + 80;
        ctx.r10.u64 = fable2_ui_write_script_format_character(base, ctx.r4.u32, ctx.r11.u32);
        break;
      case ScriptFormatAction::Pointer:
        ctx.r4.u64 = ctx.r25.u64;
        ctx.r11.u64 = AlignFormatArgument();
        ctx.r3.u64 = ctx.r1.u64 + 96;
        ctx.r5.u64 = fable2_ui_read_script_format_argument(base, ctx.r11.u64, false);
        Call(ProcessAndProcessAndProcess1765_8223F888, 0x82BC87DC);
        ctx.r4.u64 = ctx.r1.u64 + 96;
        break;
      case ScriptFormatAction::Percent:
        ctx.r4.u64 = ctx.r23.u64;
        break;
      case ScriptFormatAction::Literal:
        REX_STORE_U8(ctx.r1.u32 + 83, ctx.r10.u8);
        ctx.r4.u64 = ctx.r1.u64 + 82;
        REX_STORE_U8(ctx.r1.u32 + 82, ctx.r21.u8);
        REX_STORE_U8(ctx.r1.u32 + 84, ctx.r26.u8);
        break;
      case ScriptFormatAction::Number:
      case ScriptFormatAction::Integer:
        break;
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashAndStore2_82BC83E8, 0x82BC8804);
  }

  void FormatScriptArguments() const {
    Enter(__savegprlr_19, 0x82BC8498, 240);
    ctx.r11.s64 = -2113929216;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r4.s64 = ctx.r11.s64 + 3224;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r24.u64 = 1;
    Call(ProcessAndHashAndStore2_82BC83E8, 0x82BC84B8);
    ctx.r4.u64 = '%';
    ctx.r3.u64 = ctx.r30.u64;
    Call(FindChar_82CA3980, 0x82BC84C4);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = ctx.r9.s64 = kScriptDebugLabels;
      ctx.r10.s64 = -2113077248;
      ctx.r20.u64 = 4;
      ctx.r26.u64 = 0;
      ctx.r27.u64 = 3;
      ctx.r21.u64 = '%';
      ctx.r23.s64 = ctx.r11.s64 + 12224;
      ctx.r25.s64 = ctx.r10.s64 - 12736;
      ctx.r22.s64 = ctx.r9.s64 + 12216;
      do {
        ctx.r5.u64 = ctx.r28.u64 - ctx.r30.u64;
        ctx.r19.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ComputeHash_8227BA30, 0x82BC850C);
        fable2_ui_write_script_value(base, ctx.r19.u32, ctx.r3.u32, ctx.r20.u32);
        AddDebugStackEntry(ctx.r31, 0x82BC8544);
        ctx.r10.u64 = REX_LOAD_U8(ctx.r28.u32 + 1);
        ctx.r9.s64 = static_cast<int8_t>(ctx.r10.u8) - '%';
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 78, ctx.xer);
        if (!ctx.cr6.gt) {
          ctx.r12.s64 = -2101542912 - 31364;
          ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r9.u32 * 4);
          ctx.ctr.u64 = ctx.r0.u64;
        }
        const auto action = fable2_ui_script_format_action(ctx.r10.u8);
        if (action == ScriptFormatAction::Integer || action == ScriptFormatAction::Number) {
          FormatNumericArgument(action == ScriptFormatAction::Number);
        } else {
          FormatTextArgument(action);
        }
        ctx.r30.u64 = ctx.r28.u64 + 2;
        ctx.r4.u64 = '%';
        ctx.r3.u64 = ctx.r30.u64;
        ctx.r24.u64 += 2;
        Call(FindChar_82CA3980, 0x82BC8818);
        ctx.r28.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashAndStore2_82BC83E8, 0x82BC8830);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r4.u64 = ctx.r24.u64 + 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = ctx.r11.u64 - ctx.r10.u64;
    ctx.xer.ca = ctx.r9.s32 < 0 && (ctx.r9.u32 & 7) != 0;
    ctx.r11.s64 = ctx.r9.s32 >> 3;
    ctx.r5.u64 = ctx.r11.u64 - 1;
    Call(ProcessAndDispatchElements2_822CE098, 0x82BC8850);
    const auto result = fable2_ui_finish_script_format(base, ctx.r31.u32, ctx.r24.u32);
    ctx.r7.u64 = result.top;
    ctx.r8.u64 = result.consumed;
    ctx.r6.u64 = result.cursor;
    ctx.r11.u64 = result.payload;
    ctx.r3.u64 = ctx.r11.u64 + 16;
    Leave(__restgprlr_19, 240);
  }

  void DispatchScriptError() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
      ctx.r30.u64 = ctx.r10.u64 + ctx.r11.u64;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = 5;
        Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BC97C8);
      }
      const auto values = fable2_ui_prepare_script_error_handler(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r11.u64 = values.top;
      ctx.r10.u64 = values.previous;
      ctx.r9.u64 = values.previous_tag;
      ctx.r8.u64 = values.handler;
      ctx.r7.u64 = values.handler_tag;
      ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
      ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r4.u64 = ctx.r6.u64 - ctx.r5.u64;
      ctx.cr6.compare<int32_t>(ctx.r4.s32, 8, ctx.xer);
      GrowDebugStackIfNeeded(ctx.r31, 0x82BC9820);
      ctx.r5.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
      ctx.r4.u64 = ctx.r11.u64 - 16;
      Call(IncrementAndCheckThreshold_8219EE00, 0x82BC983C);
    }
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BC9848);
    LeaveInline(112, true);
  }

  void RaiseFormattedScriptError() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, 0x82BC9868);
    const uint64_t args[] = {ctx.r5.u64, ctx.r6.u64, ctx.r7.u64, ctx.r8.u64, ctx.r9.u64, ctx.r10.u64};
    fable2_ui_script_store_format_args(base, ctx.r1.u32, args);
    Frame(240);
    ctx.r11.u64 = ctx.r1.u64 + 128;
    ctx.r10.u64 = ctx.r1.u64 + 272;
    ctx.r31.u64 = ctx.r3.u64;
    REX_STORE_U32(ctx.r11.u32, ctx.r10.u32);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 128);
    Call(ProcessAndProcessAndProcess96_82BC8490, 0x82BC989C);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 6, ctx.xer);
    if (ctx.cr6.eq && IsScriptClosure()) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess155_82BC88B8, 0x82BC98CC);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
      ctx.r11.u64 = ctx.cr6.eq && IsScriptClosure() ? REX_LOAD_U32(ctx.r11.u32 + 16) : 0;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
      ctx.r5.u64 = 60;
      ctx.r3.u64 = ctx.r1.u64 + 144;
      ctx.r4.u64 = ctx.r11.u64 + 16;
      Call(ProcessAndProcessAndProcess148_82A2ED70, 0x82BC9910);
      ctx.r11.s64 = kScriptDebugLabels;
      ctx.r7.u64 = ctx.r29.u64;
      ctx.r4.s64 = ctx.r11.s64 + 11748;
      ctx.r6.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r1.u64 + 144;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC8870, 0x82BC992C);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess156_82BC9788, 0x82BC9934);
    Leave(__restgprlr_29, 240);
  }

  void RaiseScriptTypeError() const {
    Enter(__savegprlr_29, 0x82BC9648, 128);
    ctx.r10.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r9.s64 = -2113339392;
    ctx.r8.u64 = 0;
    ctx.r7.s64 = ctx.r9.s64 + 1744;
    ctx.r30.u64 = ctx.r5.u64;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r8.u32);
    const auto slot = fable2_ui_find_script_typed_slot(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r4.u64 = slot.frame;
    ctx.r6.u64 = slot.tag_offset;
    ctx.r11.u64 = slot.cursor;
    ctx.r9.u64 = slot.end;
    ctx.cr6.compare<int32_t>(slot.comparison, 0, ctx.xer);
    ctx.r29.u64 = slot.type_name;
    if (slot.matched) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.r6.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r10.u64 -= ctx.r11.u64;
      ctx.xer.ca = ctx.r10.s32 < 0 && (ctx.r10.u32 & 7) != 0;
      ctx.r5.s64 = ctx.r10.s32 >> 3;
      Call(sub_82BC9320, 0x82BC96D4);
      ctx.r6.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kScriptDebugLabels;
        ctx.r7.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
        ctx.r8.u64 = ctx.r29.u64;
        ctx.r4.s64 = ctx.r11.s64 + 11580;
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BC9860, 0x82BC96FC);
        Leave(__restgprlr_29, 128);
        return;
      }
    }
    ctx.r11.s64 = kScriptDebugLabels;
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r4.s64 = ctx.r11.s64 + 11616;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC9860, 0x82BC96B4);
    Leave(__restgprlr_29, 128);
  }

  void RejectIncomparableScriptTypes() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    const auto pair = fable2_ui_script_type_pair(base, ctx.r4.u32, ctx.r5.u32);
    ctx.r10.s64 = -2113339392;
    ctx.r9.u64 = pair.left_tag;
    ctx.r8.s64 = ctx.r10.s64 + 1744;
    ctx.r7.u64 = pair.left_offset;
    ctx.r6.u64 = pair.right;
    ctx.r5.u64 = pair.left;
    ctx.r11.u64 = pair.right_class;
    ctx.r4.u64 = pair.left_class;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
    ctx.r11.s64 = kScriptDebugLabels;
    if (ctx.cr6.eq) {
      ctx.r4.s64 = ctx.r11.s64 + 11680;
      Call(sub_82BC9860, 0x82BC9750);
    } else {
      ctx.r4.s64 = ctx.r11.s64 + 11716;
      Call(sub_82BC9860, 0x82BC9770);
    }
    ctx.r3.u64 = 0;
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void WriteDebugWord(uint32_t offset, uint32_t resume) const {
    if (!ctx.cr6.eq) return;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r5.u64 = 4;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r4.u64 = ctx.r1.u64 + offset;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    fable2_ui_write_script_name_hint(base, ctx.r31.u32 + 16, ctx.r3.u32);
  }

  void SerializePrototypeDebugInfo() const {
    Enter(__savegprlr_28, 0x82BC99A0, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r3.u64;
    const auto lines = fable2_ui_read_prototype_debug_metadata(base, ctx.r28.u32, ctx.r31.u32, 48);
    ctx.r4.u64 = lines.value;
    ctx.r11.u64 = lines.stripped;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 20);
    ctx.r5.u64 = 4;
    Call(sub_82A2EF78, 0x82BC99D0);
    const auto locals = fable2_ui_read_prototype_debug_metadata(base, ctx.r28.u32, ctx.r31.u32, 56);
    ctx.r11.u64 = locals.stripped;
    ctx.r29.u64 = locals.value;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r29.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    WriteDebugWord(80, 0x82BC9A10);
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r30.u64 = 0;
      do {
        const auto local = fable2_ui_read_prototype_debug_element(
            base, ctx.r28.u32, 24, ctx.r30.u64, 0);
        ctx.r11.u64 = local.array;
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = local.value;
        Call(sub_82A2EFF8, 0x82BC9A30);
        const auto first = fable2_ui_read_prototype_debug_element(
            base, ctx.r28.u32, 24, ctx.r30.u64, 4);
        ctx.r11.u64 = first.array;
        ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
        ctx.r10.u64 = first.location;
        ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
        ctx.r9.u64 = first.value;
        REX_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
        WriteDebugWord(80, 0x82BC9A68);
        const auto last = fable2_ui_read_prototype_debug_element(
            base, ctx.r28.u32, 24, ctx.r30.u64, 8);
        ctx.r11.u64 = last.array;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
        ctx.r9.u64 = last.location;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
        ctx.r8.u64 = last.value;
        REX_STORE_U32(ctx.r1.u32 + 84, ctx.r8.u32);
        WriteDebugWord(84, 0x82BC9AA4);
        ctx.xer.ca = ctx.r29.u32 != 0;
        --ctx.r29.u64;
        ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
        ctx.r30.u64 += 12;
      } while (!ctx.cr0.eq);
    }

    const auto upvalues = fable2_ui_read_prototype_debug_metadata(base, ctx.r28.u32, ctx.r31.u32, 36);
    ctx.r11.u64 = upvalues.stripped;
    ctx.r30.u64 = upvalues.value;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r30.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    WriteDebugWord(84, 0x82BC9AF4);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r29.u64 = 0;
      do {
        const auto name = fable2_ui_read_prototype_debug_element(
            base, ctx.r28.u32, 28, ctx.r29.u64, 0);
        ctx.r11.u64 = name.array;
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = name.value;
        Call(sub_82A2EFF8, 0x82BC9B14);
        ctx.xer.ca = ctx.r30.u32 != 0;
        --ctx.r30.u64;
        ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
        ctx.r29.u64 += 4;
      } while (!ctx.cr0.eq);
    }
    Leave(__restgprlr_28, 128);
  }

  void ValidatePrototype() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_22, 0x82BC8DD8);
    PrototypeValidation result{ctx.r0.u64, ctx.r3.u64, ctx.r6.u64, ctx.r7.u64, ctx.r8.u64,
                               ctx.r9.u64, ctx.r10.u64, ctx.r11.u64, ctx.ctr.u64, 0, 0, 0};
    fable2_ui_validate_script_prototype(base, ctx.r4.u64, ctx.r5.u64, &result);
    ctx.r0.u64 = result.r0;
    ctx.r3.u64 = result.r3;
    ctx.r6.u64 = result.r6;
    ctx.r7.u64 = result.r7;
    ctx.r8.u64 = result.r8;
    ctx.r9.u64 = result.r9;
    ctx.r10.u64 = result.r10;
    ctx.r11.u64 = result.r11;
    ctx.ctr.u64 = result.ctr;
    if (result.carry <= 1) ctx.xer.ca = result.carry;
    if (result.cr0 != 2) ctx.cr0.compare<int32_t>(result.cr0, 0, ctx.xer);
    ctx.cr6.compare<int32_t>(result.cr6, 0, ctx.xer);
    __restgprlr_22(ctx, base);
  }

  bool IsScriptClosure() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32);
    ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 6);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    return ctx.cr6.eq;
  }

  void ResolveConstantName(const ScriptNameInstruction& instruction) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.u64 = instruction.wide_constant_offset;
    ctx.r9.s64 = kScriptDebugLabels;
    ctx.r3.s64 = ctx.r9.s64 + 11556;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
    ctx.r8.u64 = ctx.r11.u64 + 16;
    fable2_ui_write_script_name_hint(base, ctx.r27.u32, ctx.r8.u32);
  }

  void ResolveMemberName(const ScriptNameInstruction& instruction, uint32_t label) const {
    ctx.r11.u64 = instruction.key & 0x100;
    ctx.r10.u64 = instruction.key;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r10.u64 = instruction.constant_offset;
      ctx.r11.u64 += ctx.r10.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32);
        ctx.r10.s64 = kScriptDebugLabels;
        ctx.r11.u64 += 16;
        ctx.r3.s64 = ctx.r10.s64 + label;
        fable2_ui_write_script_name_hint(base, ctx.r27.u32, ctx.r11.u32);
        return;
      }
    }
    ctx.r11.s64 = kScriptDebugLabels + 7948;
    ctx.r10.s64 = kScriptDebugLabels;
    ctx.r3.s64 = ctx.r10.s64 + label;
    fable2_ui_write_script_name_hint(base, ctx.r27.u32, ctx.r11.u32);
  }

  void ResolveUpvalueName() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = (ctx.r3.u32 >> 21) & 0x7fc;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
      ctx.r10.s64 = kScriptDebugLabels;
      ctx.r11.u64 += 16;
    } else {
      ctx.r11.s64 = kScriptDebugLabels + 7948;
      ctx.r10.s64 = kScriptDebugLabels;
    }
    ctx.r3.s64 = ctx.r10.s64 + 11572;
    fable2_ui_write_script_name_hint(base, ctx.r27.u32, ctx.r11.u32);
  }

  void ResolveScriptName() const {
    Enter(__savegprlr_27, 0x82BC9328, 128);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
    while (ctx.cr6.eq && IsScriptClosure()) {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
      ctx.r3.u64 = ctx.r28.u64;
      Call(ProcessAndProcessAndProcess147_82A2B328, 0x82BC936C);
      ctx.r6.u64 = ctx.r3.u64;
      ctx.r4.u64 = ctx.r30.u64 + 1;
      ctx.r5.u64 = ctx.r6.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BCCA50, 0x82BC9380);
      fable2_ui_write_script_name_hint(base, ctx.r27.u32, ctx.r3.u32);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kScriptDebugLabels;
        ctx.r3.s64 = ctx.r11.s64 + 11548;
        Leave(__restgprlr_27, 128);
        return;
      }
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r6.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessValidate_82BC8DD0, 0x82BC939C);
      const auto instruction = fable2_ui_decode_script_name_instruction(ctx.r3.u32);
      ctx.r11.u64 = instruction.opcode;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 11, ctx.xer);
      if (ctx.cr6.gt) break;
      ctx.r12.s64 = kScriptNameJumpTable;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + instruction.opcode * 4);
      ctx.ctr.u64 = ctx.r0.u64;
      if (instruction.opcode == 0) {
        ctx.r30.u64 = instruction.source;
        ctx.r11.u64 = instruction.destination;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
        if (!ctx.cr6.lt) break;
        ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
        continue;
      }
      switch (instruction.opcode) {
        case 4: ResolveUpvalueName(); break;
        case 5: ResolveConstantName(instruction); break;
        case 6: ResolveMemberName(instruction, 11564); break;
        case 11: ResolveMemberName(instruction, 7980); break;
        default: ctx.r3.u64 = 0; break;
      }
      Leave(__restgprlr_27, 128);
      return;
    }
    ctx.r3.u64 = 0;
    Leave(__restgprlr_27, 128);
  }

  void ResolveCallingName() const {
    EnterInline(96, false);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r5.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
    bool previous = true;
    if (ctx.cr6.eq && IsScriptClosure()) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 20);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      previous = !ctx.cr6.gt;
    }
    if (previous) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 - 20);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
      if (ctx.cr6.eq && IsScriptClosure()) {
        ctx.r4.u64 -= 24;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess147_82A2B328, 0x82BC95D0);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
        ctx.r10.u64 = uint32_t(ctx.r3.u32 * 4);
        ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32);
        ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
        ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r10.u32);
        const auto instruction = fable2_ui_decode_script_name_instruction(ctx.r11.u32);
        ctx.r10.u64 = instruction.opcode;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 28, ctx.xer);
        if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r10.s32, 29, ctx.xer);
        if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r10.s32, 33, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r5.u64 = instruction.destination;
          ctx.r3.u64 = ctx.r31.u64;
          Call(sub_82BC9320, 0x82BC9610);
          LeaveInline(96, false);
          return;
        }
      }
    }
    ctx.r3.u64 = 0;
    LeaveInline(96, false);
  }
};
}  // namespace

#define UI_CALLEE(...)
#define UI_ENTRY(address, symbol, operation) \
  extern "C" REX_FUNC(symbol) {              \
    if (fable2::functrace::enabled()) {       \
      __imp__##symbol(ctx, base);            \
      return;                               \
    }                                       \
    ScriptDebug{{ctx, base}}.operation();    \
  }
#include "RustUiScriptDebug.inc"
#undef UI_ENTRY
#undef UI_CALLEE

#endif
