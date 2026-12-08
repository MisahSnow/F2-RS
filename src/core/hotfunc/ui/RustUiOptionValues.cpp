#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiOptionValues.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(GetField833_822F8628);
DECLARE_REX_FUNC(StrCmpIgnoreCase_82CA6320);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2101_82CA7408);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(sub_82BFF7D8);
DECLARE_REX_FUNC(sub_82BFF848);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1964_82BFF7A0);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(sub_82C00FA8);
DECLARE_REX_FUNC(sub_82C00FF8);
DECLARE_REX_FUNC(VirtualCallPair_82C01D60);

namespace {

constexpr int64_t kTypes = -2113863680;

enum class InputState : uint32_t { NoSource, NoValue, Empty, Ready };
enum class Reader { Number, Byte, Scalar, Boolean };
enum class TransferMode : uint32_t { Unsupported, ReadWords, WriteWords, ReadString, WriteString };
struct OptionInput { uint32_t source, value, handle; int32_t length; InputState state; };
struct Diagnostic { uint32_t source, value, sink, table, method; };
struct NumericText { int64_t empty, format, invalid; };
struct ByteValue { uint32_t raw, byte; };
struct BooleanKey { uint64_t input; int64_t empty_base, empty, pool, key; uint32_t handle, result; };
struct OptionWords { uint32_t first, second, third, fourth; };
struct ReadCall { uint32_t receiver, table, method, bytes; };

extern "C" {
OptionInput fable2_ui_option_input(uint8_t*, uint32_t);
Diagnostic fable2_ui_option_diagnostic(uint8_t*, uint32_t, bool);
NumericText fable2_ui_option_numeric_text(uint32_t);
void fable2_ui_option_clear_short(uint8_t*, uint32_t);
ByteValue fable2_ui_option_store_small_number(uint8_t*, uint32_t, uint32_t);
void fable2_ui_option_store_scalar(uint8_t*, uint32_t, float);
BooleanKey fable2_ui_option_boolean_key(uint8_t*, uint32_t, uint32_t);
void fable2_ui_option_store_byte(uint8_t*, uint32_t, uint8_t);
TransferMode fable2_ui_option_transfer(uint32_t, uint32_t);
OptionWords fable2_ui_option_transfer_words(uint8_t*, uint32_t, uint32_t);
ReadCall fable2_ui_option_read_bytes(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_option_terminate(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
}

struct OptionCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void Jump(uint32_t target, uint32_t resume) const {
    ctx.ctr.u64 = target;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Invoke(uint32_t widget, uint32_t slot, uint32_t resume) const {
    const auto call = fable2::ui::fable2_ui_text_widget_method(base, widget, slot);
    ctx.r11.u64 = call.table;
    ctx.r10.u64 = call.method;
    Jump(call.method, resume);
  }

  void ProjectInput(const OptionInput& input, Reader reader) const {
    ctx.r11.u64 = input.source;
    ctx.cr6.compare<uint32_t>(input.source, 0, ctx.xer);
    if (input.source == 0) return;
    PPCRegister& value = reader == Reader::Byte ? ctx.r10 : ctx.r11;
    value.u64 = input.value;
    ctx.cr6.compare<uint32_t>(input.value, 0, ctx.xer);
    if (input.value == 0) return;

    PPCRegister& handle = reader == Reader::Byte || reader == Reader::Scalar ? ctx.r10 : ctx.r11;
    const uint64_t text = uint64_t(input.value) + 4;
    if (reader == Reader::Number) ctx.r3.u64 = text;
    if (reader == Reader::Scalar) ctx.r11.u64 = text;
    if (reader == Reader::Boolean) ctx.r31.u64 = text;
    handle.u64 = input.handle;
    ctx.cr6.compare<uint32_t>(input.handle, 0, ctx.xer);
    if (input.handle != 0) {
      handle.u64 = static_cast<uint32_t>(input.length);
      ctx.cr6.compare<int32_t>(input.length, 0, ctx.xer);
    }
  }

  void RejectInput(uint64_t widget, const OptionInput& input, int64_t empty, uint32_t missing,
                   uint32_t no_text) const {
    if (input.state == InputState::NoSource) return;
    const auto error = fable2_ui_option_diagnostic(base, static_cast<uint32_t>(widget), false);
    ctx.r11.u64 = error.sink;
    ctx.cr6.compare<uint32_t>(error.sink, 0, ctx.xer);
    if (!error.sink) return;
    const bool absent = input.state == InputState::NoValue;
    ctx.r11.u64 = error.table;
    ctx.r10.s64 = kTypes;
    ctx.r3.u64 = widget;
    ctx.r31.s64 = absent ? kTypes - 23532 : empty;
    ctx.r9.u64 = error.method;
    const uint32_t resume = absent ? missing : no_text;
    Jump(error.method, resume);
    ctx.r4.u64 = ctx.r31.u64;
    Call(sub_82BFF7D8, resume + 8);
  }

  void PrintInvalidNumber(int64_t suffix, uint32_t error_call) const {
    const auto error = fable2_ui_option_diagnostic(base, ctx.r31.u32, true);
    ctx.r11.u64 = error.sink;
    ctx.cr6.compare<uint32_t>(error.sink, 0, ctx.xer);
    if (!error.sink) return;
    ctx.r10.s64 = kTypes;
    ctx.r9.u64 = error.table;
    ctx.r8.s64 = kTypes;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r30.s64 = suffix;
    ctx.r29.s64 = kTypes - 23404;
    ctx.r11.u64 = error.value;
    ctx.r7.u64 = error.method;
    ctx.r31.u64 = uint64_t(error.value) + 4;
    Jump(error.method, error_call);
    ctx.r4.u64 = ctx.r29.u64;
    Call(sub_82BFF7D8, error_call + 8);
    ctx.r4.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1964_82BFF7A0, error_call + 16);
    ctx.r4.u64 = ctx.r30.u64;
    Call(sub_82BFF7D8, error_call + 24);
  }

  void ReadNumber(uint32_t kind, uint32_t entry, uint32_t missing, uint32_t no_text,
                  uint32_t bytes, uint32_t parse, uint32_t error_call) const {
    const bool small = kind == 3;
    const bool scalar = kind == 4;
    const uint32_t frame = small ? 144 : 128;
    if (scalar) {
      EnterInline(96, false);
      ctx.r31.u64 = ctx.r4.u64;
    } else {
      Enter(small ? __savegprlr_27 : __savegprlr_28, entry, frame);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.r30.u64 = ctx.r4.u64;
    }

    const auto input = fable2_ui_option_input(base, ctx.r3.u32);
    const auto strings = fable2_ui_option_numeric_text(kind);
    const Reader reader = small ? Reader::Byte : scalar ? Reader::Scalar : Reader::Number;
    ProjectInput(input, reader);
    if (input.state != InputState::Ready) {
      RejectInput(scalar ? ctx.r3.u64 : ctx.r31.u64, input, strings.empty, missing, no_text);
      ctx.r3.u64 = 0;
    } else if (scalar) {
      ctx.r3.u64 = ctx.r11.u64;
      Call(GetField833_822F8628, bytes);
      Call(ProcessAndProcessAndProcess2493_82CA5860, parse);
      ctx.fpscr.disableFlushMode();
      const float result = static_cast<float>(ctx.f1.f64);
      ctx.f0.f64 = static_cast<double>(result);
      fable2_ui_option_store_scalar(base, ctx.r31.u32, result);
      ctx.r3.u64 = 1;
    } else {
      if (small) {
        ctx.r10.u64 = 0;
        ctx.r9.s64 = kTypes;
        fable2_ui_option_clear_short(base, ctx.r1.u32 + 80);
        ctx.r29.u64 = ctx.r1.u64 + 82;
        ctx.r11.u64 = Field(ctx.r11.u32, 8);
        ctx.r3.u64 = ctx.r11.u64 + 4;
        ctx.r28.s64 = strings.format;
        ctx.r27.u64 = ctx.r1.u64 + 80;
      } else {
        ctx.r11.s64 = kTypes;
        ctx.r28.u64 = ctx.r1.u64 + 80;
        ctx.r29.s64 = strings.format;
      }
      Call(GetField833_822F8628, bytes);
      ctx.r4.u64 = small ? ctx.r28.u64 : ctx.r29.u64;
      ctx.r5.u64 = small ? ctx.r27.u64 : ctx.r30.u64;
      ctx.r6.u64 = small ? ctx.r29.u64 : ctx.r28.u64;
      Call(ProcessAndProcessAndProcess2101_82CA7408, parse);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
      if (!ctx.cr6.eq) {
        PrintInvalidNumber(strings.invalid, error_call);
        ctx.r3.u64 = 0;
      } else {
        if (small) {
          const auto number = fable2_ui_option_store_small_number(base, ctx.r1.u32 + 80, ctx.r30.u32);
          ctx.cr6.compare<uint32_t>(number.raw, 255, ctx.xer);
          ctx.r11.u64 = number.byte;
        }
        ctx.r3.u64 = 1;
      }
    }
    if (scalar) LeaveInline(96, false);
    else Leave(small ? __restgprlr_27 : __restgprlr_28, frame);
  }

  void ReadBoolean() const {
    Enter(__savegprlr_28, 0x82C01A38, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    const auto input = fable2_ui_option_input(base, ctx.r3.u32);
    ProjectInput(input, Reader::Boolean);
    if (input.state != InputState::Ready) {
      RejectInput(ctx.r29.u64, input, kTypes - 22972, 0x82C01A80, 0x82C01AD8);
      ctx.r3.u64 = 0;
      Leave(__restgprlr_28, 128);
      return;
    }
    for (uint32_t index = 0; index < 4; ++index) {
      const auto key = fable2_ui_option_boolean_key(base, ctx.r31.u32, index);
      if (index == 0) {
        ctx.r10.s64 = key.empty_base;
        ctx.r30.s64 = key.empty;
      }
      ctx.r11.u64 = key.handle;
      ctx.cr6.compare<uint32_t>(key.handle, 0, ctx.xer);
      ctx.r3.u64 = key.input;
      ctx.r11.s64 = key.pool;
      ctx.r4.s64 = key.key;
      Call(StrCmpIgnoreCase_82CA6320, 0x82C01B14 + index * 40);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = key.result;
        fable2_ui_option_store_byte(base, ctx.r28.u32, ctx.r11.u8);
        ctx.r3.u64 = 1;
        Leave(__restgprlr_28, 128);
        return;
      }
    }
    const auto error = fable2_ui_option_diagnostic(base, ctx.r29.u32, false);
    ctx.r11.u64 = error.sink;
    ctx.cr6.compare<uint32_t>(error.sink, 0, ctx.xer);
    if (error.sink) {
      ctx.r11.u64 = error.table;
      ctx.r10.s64 = kTypes;
      ctx.r9.s64 = kTypes;
      ctx.r30.s64 = kTypes - 23044;
      ctx.r28.s64 = kTypes - 23064;
      ctx.r3.u64 = ctx.r29.u64;
      ctx.r8.u64 = error.method;
      Jump(error.method, 0x82C01BC4);
      ctx.r4.u64 = ctx.r28.u64;
      Call(sub_82BFF7D8, 0x82C01BCC);
      ctx.r4.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C01BD4);
      ctx.r4.u64 = ctx.r30.u64;
      Call(sub_82BFF7D8, 0x82C01BDC);
    }
    ctx.r3.u64 = 0;
    Leave(__restgprlr_28, 128);
  }

  void SetWords(const OptionWords& words) const {
    ctx.r11.u64 = words.first;
    ctx.r10.u64 = words.second;
    ctx.r9.u64 = words.third;
    ctx.r8.u64 = words.fourth;
  }

  void TransferWords(bool write) const {
    const uint32_t offset = write ? 96 : 112;
    ctx.r29.u64 = 0;
    ctx.r30.u64 = ctx.r1.u64 + offset;
    if (write) {
      SetWords(fable2_ui_option_transfer_words(base, ctx.r28.u32, ctx.r30.u32));
    }
    do {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(ctx.r31.u32, 32, write ? 0x82C02078 : 0x82C020C0);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) { ctx.r3.u64 = 0; return; }
      ctx.r29.u64++;
      ctx.r30.u64 += 4;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 4, ctx.xer);
    } while (ctx.cr6.lt);
    if (!write) {
      SetWords(fable2_ui_option_transfer_words(base, ctx.r1.u32 + offset, ctx.r28.u32));
    }
    ctx.r3.u64 = 1;
  }

  void TransferString(bool write) const {
    const uint64_t temp = ctx.r1.u64 + 80;
    ctx.r3.u64 = temp;
    Call(AtomicIncrement3_821F7798, write ? 0x82C01F28 : 0x82C01F74);
    if (write) {
      ctx.r4.u64 = temp;
      ctx.r3.u64 = ctx.r28.u64;
      Call(sub_82C00FA8, 0x82C01F34);
    }
    ctx.r4.u64 = temp;
    ctx.r3.u64 = ctx.r31.u64;
    Invoke(ctx.r31.u32, 60, write ? 0x82C01F4C : 0x82C01F8C);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    bool success = !ctx.cr6.eq;
    uint32_t finish = write ? 0x82C01F60 : 0x82C01FF8;
    if (success && !write) {
      ctx.r4.u64 = temp;
      ctx.r3.u64 = ctx.r28.u64;
      Call(sub_82C00FF8, 0x82C01FA4);
      ctx.r11.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      success = !ctx.cr6.eq;
      if (!success) {
        const auto error = fable2::ui::fable2_ui_text_widget_method(base, ctx.r31.u32, 64);
        ctx.r11.u64 = error.table;
        ctx.r10.s64 = kTypes;
        ctx.r9.s64 = kTypes;
        ctx.r30.s64 = kTypes - 22912;
        ctx.r29.s64 = kTypes - 23404;
        ctx.r28.u64 = temp;
        ctx.r8.u64 = error.method;
        ctx.r3.u64 = ctx.r31.u64;
        Jump(error.method, 0x82C01FD8);
        ctx.r4.u64 = ctx.r29.u64;
        Call(sub_82BFF7D8, 0x82C01FE0);
        ctx.r4.u64 = ctx.r28.u64;
        Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C01FE8);
        ctx.r4.u64 = ctx.r30.u64;
        Call(sub_82BFF7D8, 0x82C01FF0);
      }
    }
    if (success) finish = 0x82C0200C;
    ctx.r3.u64 = temp;
    Call(DestructRefCounted_82214F08, finish);
    ctx.r3.u64 = success;
  }

  void Transfer() const {
    Enter(__savegprlr_28, 0x82C01ED8, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    Invoke(ctx.r31.u32, 0, 0x82C01EF4);
    const uint32_t source = ctx.r3.u32;
    ctx.cr6.compare<uint32_t>(source, 1, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(ctx.r31.u32, 20, source == 0 ? 0x82C0202C : 0x82C01F14);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 1, ctx.xer);
      switch (fable2_ui_option_transfer(source, ctx.r3.u32)) {
        case TransferMode::ReadWords: TransferWords(false); break;
        case TransferMode::WriteWords: TransferWords(true); break;
        case TransferMode::ReadString: TransferString(false); break;
        case TransferMode::WriteString: TransferString(true); break;
        case TransferMode::Unsupported: ctx.r3.u64 = 0; break;
      }
    } else {
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_28, 176);
  }

  void ReportTextLimit() const {
    ctx.r3.u64 = ctx.r30.u64;
    Call(VirtualCallPair_82C01D60, 0x82C022A0);
    const auto error = fable2::ui::fable2_ui_text_widget_method(base, ctx.r30.u32, 64);
    ctx.r11.u64 = error.table;
    ctx.r10.s64 = kTypes;
    ctx.r31.u64 = Field(ctx.r1.u32, 80);
    ctx.r9.s64 = kTypes;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.s64 = kTypes - 22804;
    ctx.r8.u64 = error.method;
    ctx.r27.s64 = kTypes - 22820;
    ctx.r3.u64 = ctx.r30.u64;
    Jump(error.method, 0x82C022CC);
    ctx.r4.u64 = ctx.r27.u64;
    Call(sub_82BFF7D8, 0x82C022D4);
    ctx.r4.u64 = ctx.r31.u64;
    Call(sub_82BFF848, 0x82C022DC);
    ctx.r4.u64 = ctx.r28.u64;
    Call(sub_82BFF7D8, 0x82C022E4);
    ctx.r4.u64 = ctx.r29.u64;
    Call(sub_82BFF848, 0x82C022EC);
  }

  void ReadText() const {
    Enter(__savegprlr_27, 0x82C02258, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    Invoke(ctx.r30.u32, 32, 0x82C02278);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    bool success = false;
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(VirtualCallPair_82C01D60, 0x82C0228C);
      ctx.r11.u64 = Field(ctx.r1.u32, 80);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r3.u32, ctx.xer);
      if (ctx.cr6.gt) {
        ReportTextLimit();
      } else {
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.s64 = -2113929216;
          ctx.r3.u64 = ctx.r28.u64;
          ctx.r4.s64 = ctx.r11.s64 + 3224;
          Call(Construct16Byte_82275368, 0x82C0239C);
          success = true;
        } else {
          ctx.r3.u64 = ctx.r11.u64 + 1;
          Call(Allocate_OrDbgBreak_8221F388, 0x82C02308);
          ctx.r31.u64 = ctx.r3.u64;
          ctx.r29.u64 = 0;
          const auto read = fable2_ui_option_read_bytes(base, ctx.r30.u32, ctx.r1.u32 + 80,
                                                        ctx.r31.u32, ctx.r1.u32 + 88);
          ctx.r11.u64 = read.receiver;
          ctx.r5.u64 = read.bytes;
          ctx.r4.u64 = ctx.r1.u64 + 88;
          ctx.r3.u64 = read.receiver;
          ctx.r10.u64 = read.table;
          ctx.r9.u64 = read.method;
          Jump(read.method, 0x82C02338);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
          success = !ctx.cr6.lt;
          if (success) {
            ctx.r11.u64 = fable2_ui_option_terminate(base, ctx.r31.u32, ctx.r1.u32 + 80);
            ctx.r4.u64 = ctx.r31.u64;
            ctx.r3.u64 = ctx.r28.u64;
            Call(Construct16Byte_82275368, 0x82C02370);
          }
          ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r3.u64 = ctx.r31.u64;
            Call(Free_Thunk_824FE010, success ? 0x82C02380 : 0x82C02350);
          }
        }
      }
    }
    ctx.r3.u64 = success;
    Leave(__restgprlr_27, 144);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)      \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                  \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    OptionCall{{ctx, base}}.operation(__VA_ARGS__);      \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiOptionValues.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
