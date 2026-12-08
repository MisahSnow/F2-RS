#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiScriptFrame.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiStringFormat.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(ProcessAndDispatchByType3_82BC5A88);
DECLARE_REX_FUNC(ProcessAndGetPointerAndProcess_821885C0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(GetIndexedPointer_82BC5448);
DECLARE_REX_FUNC(GetGlobalValue_82CB7D90);
DECLARE_REX_FUNC(sub_82BC6490);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(sub_82BC7568);
DECLARE_REX_FUNC(sub_82BC75D8);
DECLARE_REX_FUNC(sub_82BC7670);
DECLARE_REX_FUNC(sub_82BC7748);

namespace {

using namespace fable2::ui;
constexpr int64_t kStringErrors = -2112946176;
constexpr int64_t kTypeNames = kScriptConstants + 1744;
constexpr int64_t kStringFunctions = -2101542912;
constexpr int64_t kQuoteJumps = kStringFunctions + 17772;
constexpr int64_t kFormatJumps = kStringFunctions + 19096;
constexpr int64_t kDumpWriter = kStringFunctions + 10528;
constexpr uint32_t kOutputBuffer = 160;
constexpr uint32_t kSpecifier = 128;
constexpr uint32_t kFieldBuffer = 688;

struct FormatRun { uint64_t cursor; uint32_t previous; uint64_t next; uint32_t last; bool written, full; };
struct FormatToken { uint64_t index; uint32_t jump; uint8_t kind; };
struct FormatDigit { uint64_t next; uint32_t byte, flags; bool digit; };
struct IntegerModifier { uint32_t length; uint16_t bytes; uint32_t specifier; };
struct ScriptValue { uint32_t payload, kind; };
struct DumpStack { uint32_t first, original_top; uint64_t next; bool padded; };

extern "C" {
FormatRun fable2_ui_format_literal_run(uint8_t*, uint32_t, uint64_t, uint32_t);
FormatToken fable2_ui_format_quote_token(uint8_t*, uint32_t);
FormatToken fable2_ui_format_specifier(uint8_t*, uint32_t);
FormatDigit fable2_ui_format_digit(uint8_t*, uint64_t, uint32_t);
uint32_t fable2_ui_format_cstring_length(uint8_t*, uint32_t);
IntegerModifier fable2_ui_format_integer_modifier(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_format_integer_argument(uint8_t*, uint32_t, double, bool);
DumpStack fable2_ui_dump_prepare_stack(uint8_t*, uint32_t);
void fable2_ui_dump_header(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_string_buffer_init(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_string_buffer_put(uint8_t*, uint32_t, uint32_t);
ScriptValue fable2_ui_copy_script_value(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
}

struct FormatCall : ScriptFrame {
  void Flush(uint64_t buffer, uint32_t finish, uint32_t merge) const {
    ctx.r3.u64 = buffer;
    Call(sub_82BC7568, finish);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = buffer;
      Call(sub_82BC75D8, merge);
    }
  }

  void QuoteSpace(uint32_t finish, uint32_t merge) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
    if (!ctx.cr6.lt) Flush(ctx.r31.u64, finish, merge);
  }

  void Quote() const {
    Enter(__savegprlr_24, 0x82BD44A0, 160);
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r30.u64 = ctx.r3.u64;
    Call(ProcessAndDispatchByType3_82BC5A88, 0x82BD44BC);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r10.s64 = kTypeNames;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
      Call(sub_82BC68F0, 0x82BD44E0);
    }
    ctx.r30.u64 = ctx.r31.u64 + 524;
    QuoteSpace(0x82BD44F8, 0x82BD4508);
    ctx.r24.u64 = '"';
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    ctx.r10.u64 = fable2_ui_string_buffer_put(base, ctx.r31.u32, ctx.r24.u32);
    ctx.r11.u64 = static_cast<uint32_t>(ctx.r10.u64 - 1);
    if (!ctx.cr6.eq) {
      ctx.r10.s64 = kStringErrors;
      ctx.r11.s64 = kStringErrors;
      ctx.r27.u64 = '\\';
      ctx.r26.s64 = kStringErrors + 9948;
      ctx.r25.s64 = kStringErrors + 9944;
      do {
        const auto token = fable2_ui_format_quote_token(base, REX_LOAD_U8(ctx.r28.u32));
        --ctx.r29.u64;
        ctx.r11.u64 = token.index;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 92, ctx.xer);
        if (!ctx.cr6.gt) {
          ctx.r12.s64 = kQuoteJumps;
          ctx.r0.u64 = token.jump;
          ctx.ctr.u64 = ctx.r0.u64;
        }
        if (token.kind >= 2) {
          ctx.r3.u64 = ctx.r31.u64;
          ctx.r4.u64 = token.kind == 2 ? ctx.r25.u64 : ctx.r26.u64;
          ctx.r5.u64 = token.kind == 2 ? 2 : 4;
          Call(sub_82BC7670, token.kind == 2 ? 0x82BD472C : 0x82BD4740);
        } else {
          if (token.kind == 1) {
            QuoteSpace(0x82BD46F4, 0x82BD4704);
            ctx.r11.u64 = fable2_ui_string_buffer_put(base, ctx.r31.u32, ctx.r27.u32);
            ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
            if (!ctx.cr6.lt) Flush(ctx.r31.u64, 0x82BD4758, 0x82BD4768);
          } else {
            QuoteSpace(0x82BD4758, 0x82BD4768);
          }
          ctx.r10.u64 = REX_LOAD_U8(ctx.r28.u32);
          ctx.r9.u64 = fable2_ui_string_buffer_put(base, ctx.r31.u32, ctx.r10.u32);
          ctx.r11.u64 = static_cast<uint32_t>(ctx.r9.u64 - 1);
        }
        ++ctx.r28.u64;
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    QuoteSpace(0x82BD47A0, 0x82BD47B0);
    ctx.r10.u64 = fable2_ui_string_buffer_put(base, ctx.r31.u32, ctx.r24.u32);
    ctx.r11.u64 = static_cast<uint32_t>(ctx.r10.u64 - 1);
    Leave(__restgprlr_24, 160);
  }

  void FormatError(uint64_t state, int64_t offset, uint32_t resume) const {
    ctx.r11.s64 = kStringErrors;
    ctx.r3.u64 = state;
    ctx.r4.s64 = kStringErrors + offset;
    Call(ProcessAndProcessAndProcess154_82BC6A18, resume);
  }

  void Digit(uint32_t resume, bool consume) const {
    Call(GetGlobalValue_82CB7D90, resume);
    const auto digit = fable2_ui_format_digit(base, ctx.r31.u64, ctx.r3.u32);
    ctx.r11.u64 = digit.byte;
    ctx.r10.u64 = digit.byte << 1;
    ctx.r9.u64 = digit.flags;
    ctx.r8.u64 = digit.flags & 4;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (consume) ctx.r31.u64 = digit.next;
  }

  void ScanFormat() const {
    Enter(__savegprlr_27, 0x82BD47D8, 160);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r28.u64;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r28.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kStringErrors;
      ctx.r30.s64 = kStringErrors + 9956;
      do {
        ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32);
        ctx.r3.u64 = ctx.r30.u64;
        ctx.r4.s64 = ctx.r11.s8;
        Call(FindChar_82CA3980, 0x82BD4810);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (ctx.cr6.eq) break;
        ++ctx.r31.u64;
        ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    ctx.r11.u64 = ctx.r31.u64 - ctx.r28.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 6, ctx.xer);
    if (!ctx.cr6.lt) FormatError(ctx.r29.u64, 9964, 0x82BD4844);
    Digit(0x82BD4848, true);
    Digit(0x82BD4868, true);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, '.', ctx.xer);
    if (ctx.cr6.eq) {
      ++ctx.r31.u64;
      Digit(0x82BD4898, true);
      Digit(0x82BD48B8, true);
    }
    Digit(0x82BD48D8, false);
    if (!ctx.cr6.eq) FormatError(ctx.r29.u64, 9996, 0x82BD4900);
    ctx.r11.u64 = '%';
    ctx.r29.u64 = ctx.r31.u64 - ctx.r28.u64;
    REX_STORE_U8(ctx.r27.u32, ctx.r11.u8);
    ctx.r30.u64 = ctx.r27.u64 + 1;
    ctx.r5.u64 = ctx.r29.u64 + 1;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(StringCopyN_822CD828, 0x82BD4920);
    ctx.r10.u64 = ctx.r29.u64 + ctx.r30.u64;
    ctx.r9.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    REX_STORE_U8(ctx.r10.u32 + 1, 0);
    Leave(__restgprlr_27, 160);
  }

  void AddPlainByte(uint64_t from, uint64_t next, uint32_t finish, uint32_t merge) const {
    ctx.r11.u64 = ctx.r1.u64 + kOutputBuffer + 524;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) Flush(ctx.r1.u64 + kOutputBuffer, finish, merge);
    ctx.r11.u64 = REX_LOAD_U8(static_cast<uint32_t>(from));
    ctx.r28.u64 = next;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + kOutputBuffer);
    ctx.r8.u64 = fable2_ui_string_buffer_put(base, ctx.r1.u32 + kOutputBuffer, ctx.r11.u32);
    ctx.r9.u64 = static_cast<uint32_t>(ctx.r8.u64 - 1);
  }

  void AddLengthModifier() const {
    const uint64_t specifier = ctx.r1.u64 + kSpecifier;
    const auto modifier = fable2_ui_format_integer_modifier(base, static_cast<uint32_t>(specifier),
                                                          ctx.r26.u32 + 10044);
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r8.u64 = modifier.bytes;
    ctx.r7.u64 = specifier;
    ctx.r6.u64 = specifier + 1;
    ctx.r10.u64 = modifier.length;
    ctx.r11.u64 = specifier + modifier.length;
    ctx.r9.u64 = ctx.r11.u64 - 1;
    ctx.r5.u64 = modifier.specifier;
  }

  void ReadInteger(uint32_t resume, bool wide) const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndGetPointerAndProcess_821885C0, resume);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = fable2_ui_format_integer_argument(base, ctx.r1.u32 + 152, ctx.f1.f64, wide);
    ctx.r5.u64 = ctx.f0.u32;
  }

  void RenderField(uint32_t resume) const {
    ctx.r4.u64 = ctx.r1.u64 + kSpecifier;
    ctx.r3.u64 = ctx.r1.u64 + kFieldBuffer;
    Call(ProcessAndProcessAndProcess1765_8223F888, resume);
    ctx.r10.u64 = ctx.r1.u64 + kFieldBuffer;
    ctx.r9.u64 = 0;
    ctx.r11.u64 = fable2_ui_format_cstring_length(base, ctx.r10.u32);
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r4.u64 = ctx.r1.u64 + kFieldBuffer;
    ctx.r3.u64 = ctx.r1.u64 + kOutputBuffer;
    ctx.r5.u64 = ctx.r11.u32;
    Call(sub_82BC7670, 0x82BD4D54);
  }

  void ReadFormatString() const {
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchByType3_82BC5A88, 0x82BD4C9C);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r24.u32 + 16);
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC68F0, 0x82BD4CB8);
    }
    ctx.r4.u64 = '.';
    ctx.r3.u64 = ctx.r1.u64 + kSpecifier;
    Call(FindChar_82CA3980, 0x82BD4CC4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 100, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(GetIndexedPointer_82BC5448, 0x82BD4CE4);
        ctx.r11.u64 = ctx.r3.u64;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r3.u64 = ctx.r1.u64 + kOutputBuffer;
        const auto value = fable2_ui_copy_script_value(base, ctx.r10.u32, ctx.r11.u32);
        ctx.r9.u64 = value.payload;
        ctx.r8.u64 = value.kind;
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        Call(sub_82BC7748, 0x82BD4D10);
        return;
      }
    }
    ctx.r5.u64 = ctx.r29.u64;
    RenderField(0x82BD4D24);
  }

  bool FormatField() const {
    ctx.r5.u64 = ctx.r1.u64 + kSpecifier;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ++ctx.r30.u64;
    Call(sub_82BD47D0, 0x82BD4A68);
    const uint32_t byte = REX_LOAD_U8(ctx.r3.u32);
    const auto token = fable2_ui_format_specifier(base, byte);
    ctx.r28.u64 = ctx.r3.u64 + 1;
    ctx.r11.u64 = token.index;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 51, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = kFormatJumps;
      ctx.r0.u64 = token.jump;
      ctx.ctr.u64 = ctx.r0.u64;
    }
    switch (token.kind) {
      case 1:
        ReadInteger(0x82BD4B74, false);
        RenderField(0x82BD4D24);
        return true;
      case 2:
      case 3:
        AddLengthModifier();
        ReadInteger(token.kind == 2 ? 0x82BD4BDC : 0x82BD4C44, token.kind == 3);
        RenderField(0x82BD4D24);
        return true;
      case 4:
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndGetPointerAndProcess_821885C0, 0x82BD4C60);
        ctx.fpscr.disableFlushMode();
        REX_STORE_U64(ctx.r1.u32 + 32, ctx.f1.u64);
        ctx.r5.u64 = ctx.f1.u64;
        RenderField(0x82BD4C74);
        return true;
      case 5:
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r4.u64 = ctx.r1.u64 + kOutputBuffer;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BD4498, 0x82BD4C88);
        return true;
      case 6:
        ReadFormatString();
        return true;
      default:
        ctx.r11.u64 = byte;
        ctx.r10.s64 = kStringErrors;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r4.s64 = kStringErrors + 10048;
        ctx.r5.s64 = ctx.r11.s8;
        Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD4D94);
        return false;
    }
  }

  void Format() const {
    Enter(__savegprlr_24, 0x82BD4940, 1280);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 1;
    ctx.r5.u64 = ctx.r1.u64 + 112;
    Argument(ctx.r31.u64, 1, ProcessAndDispatchByType3_82BC5A88, 0x82BD4958);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    ctx.r24.s64 = kTypeNames;
    if (ctx.cr6.eq) {
      ctx.r4.u64 = 1;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r24.u32 + 16);
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC68F0, 0x82BD497C);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r27.u64 = 0;
    const uint32_t buffer = ctx.r1.u32 + kOutputBuffer;
    fable2_ui_string_buffer_init(base, buffer, ctx.r31.u32);
    ctx.r10.u64 = ctx.r1.u64 + kOutputBuffer + 12;
    ctx.r25.u64 = ctx.r29.u64 + ctx.r11.u64;
    ctx.r28.u64 = ctx.r29.u64;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r25.u32, ctx.xer);
    if (ctx.cr6.lt) ctx.r26.s64 = kStringErrors;
    while (ctx.cr6.lt) {
      const auto run = fable2_ui_format_literal_run(base, buffer, ctx.r28.u64, ctx.r25.u32);
      ctx.r28.u64 = run.cursor;
      if (run.written) {
        ctx.r11.u64 = run.last;
        ctx.r10.u64 = run.previous;
        ctx.r9.u64 = run.previous;
        ctx.r8.u64 = run.next;
        ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r25.u32, ctx.xer);
        if (!ctx.cr6.lt) break;
        ctx.r10.u64 = REX_LOAD_U32(buffer);
      }
      if (run.full) {
        AddPlainByte(ctx.r28.u64, ctx.r28.u64 + 1, 0x82BD49D0, 0x82BD49E0);
      } else {
        ctx.r29.u64 = ctx.r28.u64 + 1;
        ctx.r11.u64 = REX_LOAD_U8(ctx.r29.u32);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, '%', ctx.xer);
        if (ctx.cr6.eq) AddPlainByte(ctx.r29.u64, ctx.r29.u64 + 1, 0x82BD4A24, 0x82BD4A34);
        else if (!FormatField()) {
          Leave(__restgprlr_24, 1280);
          return;
        }
      }
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r25.u32, ctx.xer);
      if (ctx.cr6.lt) ctx.r10.u64 = REX_LOAD_U32(buffer);
    }
    ctx.r3.u64 = ctx.r1.u64 + kOutputBuffer;
    Call(sub_82BC7568, 0x82BD4D64);
    ctx.r4.u64 = REX_LOAD_U32(buffer + 4);
    ctx.r3.u64 = REX_LOAD_U32(buffer + 8);
    Call(sub_82BC6490, 0x82BD4D70);
    ctx.r3.u64 = 1;
    Leave(__restgprlr_24, 1280);
  }

  void DumpWriter() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    ctx.r3.u64 = ctx.r6.u64;
    Call(sub_82BC7670, 0x82BD2934);
    ctx.r3.u64 = 0;
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void DumpFunction() const {
    EnterInline(144, false);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
    ctx.r6.u64 = ctx.r5.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = 1;
      LeaveInline(144, false);
      return;
    }
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 - 8);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r9.u32 + 6);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = 1;
      LeaveInline(144, false);
      return;
    }
    ctx.r8.s64 = kStringErrors;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
    ctx.r7.s64 = kStringFunctions;
    ctx.r10.u64 = 4;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 11952);
    fable2_ui_dump_header(base, ctx.r1.u32, ctx.r3.u32, ctx.r6.u32, static_cast<uint32_t>(kDumpWriter), ctx.r9.u32);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r5.u64 = 12;
    Call(sub_82BD2920, 0x82BC6274);
    REX_STORE_U32(ctx.r1.u32 + 112, ctx.r3.u32);
    ctx.r5.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82A2F228, 0x82BC6288);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    LeaveInline(144, false);
  }

  void Dump() const {
    EnterInline(640, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    bool function = false;
    if (ctx.cr6.lt) {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.s64 = kMissing;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
        function = ctx.cr6.eq;
      }
    }
    if (!function) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r4.u64 = 1;
      ctx.r10.s64 = kTypeNames;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 24);
      Call(sub_82BC68F0, 0x82BD29A0);
    }
    const auto stack = fable2_ui_dump_prepare_stack(base, ctx.r31.u32);
    ctx.r10.u64 = 0;
    ctx.r9.u64 = stack.original_top;
    ctx.r8.u64 = stack.next;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
    if (stack.padded) {
      ctx.r9.u64 = stack.next;
      ctx.r8.u64 = static_cast<uint32_t>(stack.next);
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, static_cast<uint32_t>(stack.next), ctx.xer);
    }
    ctx.r11.u64 = stack.first;
    ctx.r9.u64 = ctx.r1.u64 + 108;
    ctx.r8.s64 = kStringFunctions;
    ctx.r7.u64 = stack.next;
    fable2_ui_string_buffer_init(base, ctx.r1.u32 + 96, ctx.r31.u32);
    ctx.r5.u64 = ctx.r1.u64 + 96;
    ctx.r4.s64 = kDumpWriter;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC61E0, 0x82BD2A10);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) FormatError(ctx.r31.u64, 9572, 0x82BD2A28);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(sub_82BC7568, 0x82BD2A30);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r1.u32 + 100);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 104);
    Call(sub_82BC6490, 0x82BD2A3C);
    ctx.r3.u64 = 1;
    LeaveInline(640, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)    \
  extern "C" REX_FUNC(symbol) {                      \
    if (fable2::functrace::enabled()) {               \
      __imp__##symbol(ctx, base);                     \
      return;                                        \
    }                                                \
    FormatCall{{{ctx, base}}}.operation();            \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiStringFormat.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
