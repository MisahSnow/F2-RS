#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiScriptFrame.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiSubstitution.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_22);
DECLARE_REX_FUNC(__restgprlr_22);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(FindSubstring_821E6388);
DECLARE_REX_FUNC(GetGlobalValue_82CB7D90);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(ComputeHash_8227BA30);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(ProcessAndDispatchByType3_82BC5A88);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1776_82BCBDC8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(ProcessAndReadOrResolveValue_82BC6F00);
DECLARE_REX_FUNC(ProcessAndShiftAndCopy_82BC5690);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(sub_82BC5870);
DECLARE_REX_FUNC(sub_82BC5A30);
DECLARE_REX_FUNC(sub_82BC6490);
DECLARE_REX_FUNC(sub_82BC67F0);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(sub_82BC7568);
DECLARE_REX_FUNC(sub_82BC75D8);
DECLARE_REX_FUNC(sub_82BC7670);
DECLARE_REX_FUNC(sub_82BD2FF8);
DECLARE_REX_FUNC(sub_82BD3590);
DECLARE_REX_FUNC(sub_82BD3688);

namespace {

using namespace fable2::ui;
constexpr int64_t kTypeNames = kScriptConstants + 1744;
constexpr int64_t kStringErrors = -2112946176;
constexpr int64_t kReplacementJumps = -2101542912 + 16448;
constexpr uint32_t kLocalBuffer = 96;
constexpr uint32_t kMatchFrame = 624;

struct LiteralReplacementSlice { uint64_t prefix, remainder; };
struct OptionalArgument { uint64_t address; uint32_t top, tag; bool present; };
struct BufferPlacement { uint32_t cursor; uint64_t available; bool fits; };
struct TemplateRun { uint64_t index, next; uint32_t previous, last; bool written; uint8_t stop; };
struct ReplacementEscape { uint32_t flags; uint8_t kind; int64_t capture; };
struct ReplacementKind { uint32_t top; uint64_t argument, tag_index; uint32_t jump; uint8_t kind; };
struct CallbackValue { uint32_t payload, tag, top; uint64_t next; };
struct PatternSearch { uint64_t limit, start, pattern; uint32_t marker; bool anchored; };
struct SubstitutionStep { uint64_t subject; uint8_t action; };
struct SubstitutionResult { uint32_t slot; uint64_t next; int64_t count; };
struct PushedString { uint32_t previous_top; uint64_t next_top; uint32_t previous_runs; uint64_t next_runs; };

extern "C" {
LiteralReplacementSlice fable2_ui_literal_replacement_slice(uint64_t, uint64_t, uint32_t);
uint32_t fable2_ui_finish_literal_replacement(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_literal_replacement_text(uint8_t*, uint32_t);
uint32_t fable2_ui_measure_pool_string(uint8_t*, uint32_t);
OptionalArgument fable2_ui_optional_argument(uint8_t*, uint32_t, uint32_t, uint32_t);
BufferPlacement fable2_ui_substitution_space(uint8_t*, uint64_t, uint32_t);
uint32_t fable2_ui_substitution_accept_top(uint8_t*, uint32_t, uint32_t, uint64_t);
uint64_t fable2_ui_substitution_count_run(uint8_t*, uint32_t);
TemplateRun fable2_ui_substitution_literals(uint8_t*, uint64_t, uint32_t, uint64_t, uint32_t);
ReplacementEscape fable2_ui_substitution_escape(uint8_t*, uint32_t, uint32_t);
ReplacementKind fable2_ui_substitution_kind(uint8_t*, uint32_t, uint32_t);
CallbackValue fable2_ui_substitution_push_callback(uint8_t*, uint32_t, uint32_t);
SubstitutionStep fable2_ui_substitution_step(uint64_t, uint32_t, uint64_t);
SubstitutionResult fable2_ui_substitution_result(uint8_t*, uint32_t, int32_t, uint32_t);
uint32_t fable2_ui_string_buffer_init(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_string_buffer_put(uint8_t*, uint32_t, uint32_t);
PushedString fable2_ui_string_push_run(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
PatternSearch fable2_ui_string_search_init(uint8_t*, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t,
                                          uint64_t, bool);
void fable2_ui_string_search_reset(uint8_t*, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
}

struct SubstitutionCall : ScriptFrame {
  void AppendTop() const {
    Enter(__savegprlr_29, 0x82BC7750, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.s64 = -1;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndDispatchByType3_82BC5A88, 0x82BC776C);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r4.u64 = ctx.r3.u64;
    const auto placement = fable2_ui_substitution_space(base, ctx.r31.u64, ctx.r29.u32);
    ctx.r11.u64 = placement.cursor;
    ctx.r10.u64 = placement.available;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r10.u32, ctx.xer);
    if (placement.fits) {
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r11.u64;
      Call(MemCpy_SdkRuntime_82CA2C60, 0x82BC7794);
      ctx.r11.u64 = fable2_ui_substitution_accept_top(base, ctx.r31.u32, ctx.r30.u32, ctx.r29.u64);
      ctx.r10.u64 = ctx.r11.u64 - 8;
    } else {
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC7568, 0x82BC77BC);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.s64 = -2;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndShiftAndCopy_82BC5690, 0x82BC77D0);
      }
      ctx.r11.u64 = fable2_ui_substitution_count_run(base, ctx.r31.u32);
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC75D8, 0x82BC77E4);
    }
    Leave(__restgprlr_29, 128);
  }

  void AddTemplateByte(uint32_t flush, uint32_t merge) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r10.u64 = ctx.r31.u64 + 524;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC7568, flush);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BC75D8, merge);
      }
    }
    ctx.r10.u64 = REX_LOAD_U8(ctx.r28.u32 + ctx.r30.u32);
    ctx.r9.u64 = fable2_ui_string_buffer_put(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r11.u64 = static_cast<uint32_t>(ctx.r9.u64 - 1);
  }

  void EscapeTemplate() const {
    ctx.r11.u64 = '%';
    ctx.cr6.compare<uint32_t>('%', '%', ctx.xer);
    ++ctx.r30.u64;
    ctx.r29.u64 = REX_LOAD_U8(ctx.r28.u32 + ctx.r30.u32);
    Call(GetGlobalValue_82CB7D90, 0x82BD3F24);
    const auto escape = fable2_ui_substitution_escape(base, ctx.r3.u32, ctx.r29.u32);
    ctx.r11.u64 = ctx.r29.u32 << 1;
    ctx.r10.u64 = escape.flags;
    ctx.r9.u64 = ctx.r10.u32 & 4;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (escape.kind == 0) {
      AddTemplateByte(0x82BD3F50, 0x82BD3F60);
      return;
    }
    ctx.r11.s64 = ctx.r29.s8;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, '0', ctx.xer);
    ctx.r5.u64 = ctx.r27.u64;
    if (escape.kind == 1) {
      ctx.r5.u64 = ctx.r26.u64 - ctx.r27.u64;
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC7670, 0x82BD3F98);
      return;
    }
    ctx.r6.u64 = ctx.r26.u64;
    ctx.r4.s64 = escape.capture;
    ctx.r3.u64 = ctx.r25.u64;
    Call(sub_82BD3590, 0x82BD3FB0);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC7748, 0x82BD3FB8);
  }

  void Expand() const {
    Enter(__savegprlr_24, 0x82BD3E90, 160);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.r26.u64 = ctx.r6.u64;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    Argument(REX_LOAD_U32(ctx.r25.u32 + 8), 3, ProcessAndDispatchByType3_82BC5A88, 0x82BD3EB4);
    ctx.r24.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r24.u32, 0, ctx.xer);
    while (ctx.r30.u32 < ctx.r24.u32) {
      const auto run = fable2_ui_substitution_literals(base, ctx.r31.u64, ctx.r28.u32,
                                                       ctx.r30.u64, ctx.r24.u32);
      ctx.r30.u64 = run.index;
      if (run.written) {
        ctx.r11.u64 = run.previous;
        ctx.r10.u64 = run.last;
        ctx.r9.u64 = run.next;
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r24.u32, ctx.xer);
      }
      if (run.stop == 0) break;
      if (run.stop == 1) EscapeTemplate();
      else AddTemplateByte(0x82BD3EEC, 0x82BD3EFC);
      ++ctx.r30.u64;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r24.u32, ctx.xer);
    }
    Leave(__restgprlr_24, 160);
  }

  void CallReplacement() const {
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r28.u64;
    const auto function = fable2_ui_substitution_push_callback(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r9.u64 = function.payload;
    ctx.r8.u64 = function.tag;
    ctx.r11.u64 = function.top;
    ctx.r7.u64 = function.next;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r30.u64;
    Call(sub_82BD3688, 0x82BD409C);
    ctx.r4.u64 = ctx.r3.u64 + 1;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r5.u64 = 1;
    ctx.r11.u64 = ctx.r4.u32 << 3;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r6.u64 - ctx.r11.u64;
    Call(IncrementAndCheckThreshold_8219EE00, 0x82BD40B8);
  }

  void LookupReplacement() const {
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = 0;
    Call(sub_82BD3590, 0x82BD40CC);
    ctx.r11.u64 = uint64_t{REX_LOAD_U32(ctx.r31.u32 + 12)} + 16;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r28.u64;
    ctx.r6.u64 = ctx.r10.u64 - 8;
    ctx.r4.u64 = ctx.r11.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r6.u64;
    Call(DispatchValueProcess_821CF320, 0x82BD40F8);
  }

  void InvalidValue() const {
    ctx.r11.u64 = uint64_t{REX_LOAD_U32(ctx.r31.u32 + 8)} - 8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r28.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    }
    if (ctx.cr6.eq) {
      ctx.r5.s64 = kStringErrors + 7936;
    } else {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.u64 = ctx.r11.u32 << 2;
      ctx.r8.s64 = kTypeNames;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
    }
    ctx.r11.s64 = kStringErrors;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = kStringErrors + 9876;
    Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD4190);
  }

  void AppendReturnedReplacement() const {
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC5A30, 0x82BD4104);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r29.u64 - ctx.r30.u64;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
      Call(InsertHashEntry_8219CDA8, 0x82BD4128);
      ctx.r3.u64 = ctx.r27.u64;
      Call(sub_82BC7748, 0x82BD4130);
      return;
    }
    ctx.r4.s64 = -1;
    Call(sub_82BC5870, 0x82BD4140);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) InvalidValue();
    ctx.r3.u64 = ctx.r27.u64;
    Call(sub_82BC7748, 0x82BD4198);
  }

  void Replace() const {
    Enter(__savegprlr_27, 0x82BD3FD8, 160);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r28.s64 = kMissing;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r6.u64;
    const auto replacement = fable2_ui_substitution_kind(base, ctx.r31.u32, ctx.r28.u32);
    ctx.r10.u64 = replacement.argument;
    ctx.r11.u64 = replacement.top;
    ctx.r9.u64 = replacement.tag_index;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 3, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kStringErrors;
      ctx.r4.u64 = 3;
      ctx.r5.s64 = kStringErrors + 9912;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD41B4);
    } else {
      ctx.r12.s64 = kReplacementJumps;
      ctx.r0.u64 = replacement.jump;
      ctx.ctr.u64 = ctx.r0.u64;
      switch (replacement.kind) {
        case 0:
          ctx.r6.u64 = ctx.r29.u64;
          ctx.r5.u64 = ctx.r30.u64;
          ctx.r4.u64 = ctx.r27.u64;
          Call(sub_82BD3E88, 0x82BD4060);
          break;
        case 1:
          LookupReplacement();
          AppendReturnedReplacement();
          break;
        case 2:
          CallReplacement();
          AppendReturnedReplacement();
          break;
      }
    }
    Leave(__restgprlr_27, 160);
  }

  void TypeError(uint32_t argument, uint32_t resume) const {
    ctx.r4.u64 = argument;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r3.u64 = ctx.r29.u64;
    Call(sub_82BC68F0, resume);
  }

  void Collect(uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) Call(ProcessLoopDispatch_8227B8B8, resume);
  }

  void ReadPattern() const {
    ctx.r11.s64 = kScriptConstants;
    ctx.r28.s64 = kMissing;
    const auto option = fable2_ui_optional_argument(base, ctx.r29.u32, 2, ctx.r28.u32);
    ctx.r11.u64 = option.address;
    ctx.r10.u64 = option.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r28.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    ctx.r22.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    bool string = ctx.cr6.eq;
    if (!string) {
      ctx.r4.u64 = ctx.r11.u64;
      ctx.r3.u64 = ctx.r29.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD423C);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      string = !ctx.cr6.eq;
      if (string) {
        ctx.r3.u64 = ctx.r29.u64;
        Collect(0x82BD4268);
        ctx.r11.u64 = uint64_t{REX_LOAD_U32(ctx.r29.u32 + 12)} + 8;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r28.u64;
      }
    }
    if (string) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.xer.ca = ctx.r11.u32 > UINT32_MAX - 16;
      ctx.r31.u64 = ctx.r11.u64 + 16;
      ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      string = !ctx.cr0.eq;
    } else {
      ctx.r31.u64 = 0;
    }
    if (!string) TypeError(2, 0x82BD429C);
  }

  void ReplacementLimit() const {
    const auto option = fable2_ui_optional_argument(base, ctx.r29.u32, 4, ctx.r28.u32);
    ctx.r24.u64 = ctx.r31.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r9.u64 = option.top;
    ctx.r11.u64 = option.address;
    ctx.r10.u64 = ctx.r30.u64 + 1;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r28.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = option.tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      }
    }
    if (option.present) {
      Argument(ctx.r29.u64, 4, ProcessAndReadOrResolveValue_82BC6F00, 0x82BD42E4);
      ctx.r25.u64 = ctx.r3.u64;
    } else {
      ctx.r25.u64 = ctx.r10.u64;
    }
  }

  void FlushLocal() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + kLocalBuffer);
    ctx.r10.u64 = ctx.r1.u64 + kLocalBuffer + 524;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.lt) return;
    ctx.r10.u64 = ctx.r1.u64 + kLocalBuffer + 12;
    ctx.r30.u64 = ctx.r11.u64 - ctx.r10.u64;
    ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr0.eq) return;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + kLocalBuffer + 8);
    ctx.r31.u64 = ctx.r3.u64;
    Collect(0x82BD43C4);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r1.u64 + kLocalBuffer + 12;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeHash_8227BA30, 0x82BD43D8);
    const auto pushed = fable2_ui_string_push_run(base, ctx.r31.u32, ctx.r30.u32, ctx.r3.u32,
                                                 ctx.r1.u32 + kLocalBuffer);
    ctx.r10.u64 = ctx.r1.u64 + kLocalBuffer + 12;
    ctx.r11.u64 = pushed.previous_top;
    ctx.r9.u64 = pushed.next_top;
    ctx.r3.u64 = ctx.r1.u64 + kLocalBuffer;
    ctx.r8.u64 = pushed.previous_runs;
    ctx.r7.u64 = pushed.next_runs;
    Call(sub_82BC75D8, 0x82BD4408);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + kLocalBuffer);
  }

  void ScanSubject() const {
    const uint32_t buffer = ctx.r1.u32 + kLocalBuffer;
    const uint32_t match = ctx.r1.u32 + kMatchFrame;
    const auto search = fable2_ui_string_search_init(base, match, ctx.r29.u32, ctx.r27.u64,
                                                    ctx.r30.u64, 0, ctx.r31.u64, true);
    ctx.cr6.compare<uint32_t>(search.marker, '^', ctx.xer);
    ctx.r24.u64 = search.pattern;
    ctx.r23.u64 = search.anchored;
    fable2_ui_string_buffer_init(base, buffer, ctx.r29.u32);
    ctx.r11.u64 = ctx.r1.u64 + kLocalBuffer + 12;
    ctx.r10.u64 = search.limit;
    ctx.r28.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r25.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r26.u64 = 4;
    for (;;) {
      fable2_ui_string_search_reset(base, match);
      ctx.r5.u64 = ctx.r24.u64;
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r3.u64 = ctx.r1.u64 + kMatchFrame;
      Call(sub_82BD2FF8, 0x82BD4348);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r6.u64 = ctx.r31.u64;
        ctx.r5.u64 = ctx.r27.u64;
        ctx.r4.u64 = ctx.r1.u64 + kLocalBuffer;
        ctx.r3.u64 = ctx.r1.u64 + kMatchFrame;
        ++ctx.r28.u64;
        Call(sub_82BD3FD0, 0x82BD436C);
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r27.u32, ctx.xer);
      }
      const uint32_t limit = REX_LOAD_U32(match + 4);
      const auto step = fable2_ui_substitution_step(ctx.r27.u64, limit, ctx.r31.u64);
      if (step.action != 0) {
        ctx.r11.u64 = limit;
        ctx.cr6.compare<uint32_t>(ctx.r27.u32, ctx.r11.u32, ctx.xer);
        if (step.action == 2) return;
        FlushLocal();
        ctx.r10.u64 = REX_LOAD_U8(ctx.r27.u32);
        ctx.r8.u64 = fable2_ui_string_buffer_put(base, buffer, ctx.r10.u32);
        ctx.r9.u64 = static_cast<uint32_t>(ctx.r8.u64 - 1);
      }
      ctx.r27.u64 = step.subject;
      ctx.cr6.compare<int32_t>(ctx.r23.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) return;
      ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r25.s32, ctx.xer);
      if (!ctx.cr6.lt) return;
    }
  }

  void MeasureLiteralString(uint64_t source) const {
    ctx.r11.u64 = fable2_ui_measure_pool_string(base, static_cast<uint32_t>(source));
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
  }

  void FindLiteralReplacement(uint32_t resume) const {
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(FindSubstring_821E6388, resume);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
  }

  void SubstituteLiteral() const {
    Enter(__savegprlr_26, 0x82BC71C8, 672);
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r6.u64;
    MeasureLiteralString(ctx.r28.u64);
    const uint32_t buffer = ctx.r1.u32 + 80;
    ctx.r10.u64 = fable2_ui_string_buffer_init(base, buffer, ctx.r26.u32);
    ctx.r9.u64 = 0;
    ctx.r8.u64 = ctx.r11.u64;
    ctx.r27.u64 = ctx.r8.u32;
    FindLiteralReplacement(0x82BC721C);
    while (!ctx.cr6.eq) {
      const auto slice = fable2_ui_literal_replacement_slice(ctx.r31.u64, ctx.r30.u64, ctx.r27.u32);
      ctx.r5.u64 = slice.prefix;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(sub_82BC7670, 0x82BC7238);
      MeasureLiteralString(ctx.r29.u64);
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      ctx.r5.u64 = ctx.r11.u32;
      Call(sub_82BC7670, 0x82BC7264);
      ctx.r31.u64 = slice.remainder;
      FindLiteralReplacement(0x82BC7274);
    }
    MeasureLiteralString(ctx.r31.u64);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r5.u64 = ctx.r11.u32;
    Call(sub_82BC7670, 0x82BC72AC);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(sub_82BC7568, 0x82BC72B4);
    ctx.r4.u64 = REX_LOAD_U32(buffer + 4);
    ctx.r3.u64 = REX_LOAD_U32(buffer + 8);
    Call(sub_82BC6490, 0x82BC72C0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 8);
    ctx.r10.u64 = 1;
    ctx.r4.u64 = ctx.r11.u64 - 8;
    ctx.r9.u64 = fable2_ui_finish_literal_replacement(base, buffer, ctx.r4.u32);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r26.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BC72E4);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        Leave(__restgprlr_26, 672);
        return;
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 16);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r3.u64 = ctx.r26.u64;
        Call(ProcessLoopDispatch_8227B8B8, 0x82BC7310);
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 8);
      ctx.r4.u64 = ctx.r11.u64 - 8;
    }
    ctx.r3.u64 = fable2_ui_literal_replacement_text(base, ctx.r4.u32);
    ctx.r11.u64 = ctx.r3.u64 - 16;
    Leave(__restgprlr_26, 672);
  }

  void Substitute() const {
    Enter(__savegprlr_22, 0x82BD41C8, 992);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    Argument(ctx.r29.u64, 1, ProcessAndDispatchByType3_82BC5A88, 0x82BD41DC);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
    ctx.r30.s64 = kTypeNames;
    if (ctx.cr6.eq) TypeError(1, 0x82BD4200);
    ReadPattern();
    ReplacementLimit();
    ScanSubject();
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + kMatchFrame + 4);
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r3.u64 = ctx.r1.u64 + kLocalBuffer;
    ctx.r5.u64 = ctx.r11.u64 - ctx.r27.u64;
    Call(sub_82BC7670, 0x82BD4448);
    ctx.r3.u64 = ctx.r1.u64 + kLocalBuffer;
    Call(sub_82BC7568, 0x82BD4450);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r1.u32 + kLocalBuffer + 4);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + kLocalBuffer + 8);
    Call(sub_82BC6490, 0x82BD445C);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_substitution_result(base, ctx.r29.u32, ctx.r28.s32, ctx.r1.u32 + 80);
    ctx.r10.s64 = result.count;
    ctx.r8.u64 = result.slot;
    ctx.r9.u64 = 3;
    ctx.f0.s64 = result.count;
    ctx.f13.f64 = static_cast<double>(result.count);
    ctx.r3.u64 = 2;
    ctx.f12.f64 = static_cast<float>(ctx.f13.f64);
    ctx.r11.u64 = static_cast<uint32_t>(result.next - 8);
    ctx.r7.u64 = result.next;
    Leave(__restgprlr_22, 992);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)       \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                  \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    SubstitutionCall{{{ctx, base}}}.operation();          \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiSubstitution.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
