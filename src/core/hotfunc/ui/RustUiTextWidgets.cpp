#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextWidgets.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(ProcessAndDispatchVirtual3_82C01ED0);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(sub_82BFEEB8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess365_82BFEBC0);
DECLARE_REX_FUNC(sub_82BFE898);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess367_82C00760);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(sub_82BFF768);
DECLARE_REX_FUNC(sub_82BFF7D8);
DECLARE_REX_FUNC(sub_82BFF848);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1964_82BFF7A0);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);

namespace {

constexpr int64_t kTextTypes = -2113863680;
struct WidgetType { int64_t pool, descriptor, interface; uint32_t payload_size; };
struct OptionQuery { uint32_t value, report; fable2::ui::WidgetMethod error; };
struct TextReport { uint32_t source, text, sink, sink_before, initial_length, length; };
struct TextLocation { uint64_t line, column; int32_t last; };
struct OptionPrefix { uint32_t copied, last, rest; };
struct QueryStatus { uint32_t input_zeros, count_zeros, succeeded; };
struct ResizeCopy { uint32_t source, last; };

extern "C" {
WidgetType fable2_ui_text_widget_construct(uint8_t*, uint32_t, uint8_t);
void fable2_ui_text_widget_attach_payload(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_initialize_interface(uint8_t*, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
OptionQuery fable2_ui_text_widget_option(uint8_t*, uint32_t);
TextReport fable2_ui_text_widget_report(uint8_t*, uint32_t);
TextLocation fable2_ui_text_widget_text_location(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_text_widget_option_flag(uint8_t*, uint32_t);
OptionPrefix fable2_ui_text_widget_copy_prefix(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_text_widget_option_span(uint32_t, uint32_t);
fable2::ui::WidgetMethod fable2_ui_text_widget_query_payload(uint8_t*, uint32_t, uint32_t, uint32_t);
QueryStatus fable2_ui_text_widget_query_status(uint32_t);
ResizeCopy fable2_ui_text_widget_copy_buffer(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct TextWidgetCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void Branch(uint32_t target, uint32_t resume) const {
    ctx.ctr.u64 = target;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Invoke(uint32_t object, uint32_t slot, uint32_t resume) const {
    const auto call = fable2::ui::fable2_ui_text_widget_method(base, object, slot);
    ctx.r11.u64 = call.table;
    ctx.r10.u64 = call.method;
    Branch(call.method, resume);
  }

  void EnterVector(uint32_t size, int32_t spill, bool save_r30) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    if (save_r30) REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    ctx.r12.s64 = spill;
    const uint32_t address = (ctx.r1.u32 + ctx.r12.u32) & ~15u;
    const auto reverse = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(VectorMaskL));
    const auto vector = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(ctx.v127.u8));
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(REX_RAW_ADDR(address)), simde_mm_shuffle_epi8(vector, reverse));
    Frame(size);
    ctx.v127 = ctx.v1;
  }

  void LeaveVector(uint32_t size, int32_t spill, bool save_r30) const {
    LeaveInline(size, save_r30);
    ctx.r0.s64 = spill;
    const uint32_t address = (ctx.r1.u32 + ctx.r0.u32) & ~15u;
    const auto reverse = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(VectorMaskL));
    const auto vector = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(REX_RAW_ADDR(address)));
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(ctx.v127.u8), simde_mm_shuffle_epi8(vector, reverse));
  }

  void Construct(uint8_t type, uint32_t allocate, uint32_t attach) const {
    if (type == 0) Enter(__savegprlr_29, 0x82C007D8, 112);
    else if (type == 1) EnterInline(112, true);
    else EnterVector(128, -48, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto widget = fable2_ui_text_widget_construct(base, ctx.r31.u32, type);
    ctx.r11.s64 = widget.pool;
    ctx.r10.s64 = widget.pool;
    ctx.r9.s64 = widget.descriptor;
    ctx.r30.u64 = 0;
    ctx.r8.s64 = widget.interface;
    if (type == 0) ctx.r29.u64 = ctx.r4.u64;
    ctx.r3.u64 = widget.payload_size;
    Call(Allocate_OrDbgBreak_8221F388, allocate);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    const uint64_t payload = ctx.cr6.eq ? ctx.r30.u64 : ctx.r3.u64;
    fable2_ui_text_widget_attach_payload(base, ctx.r31.u32, static_cast<uint32_t>(payload), widget.payload_size);
    if (type == 0) {
      ctx.r4.u64 = payload;
      ctx.r3.u64 = ctx.r29.u64;
      Call(sub_82BFEEB8, attach);
    } else if (type == 1) {
      ctx.r3.u64 = payload;
      Call(ProcessAndProcessAndProcess365_82BFEBC0, attach);
    } else {
      ctx.r3.u64 = payload;
      ctx.v1 = ctx.v127;
      Call(sub_82BFE898, attach);
    }
    ctx.r3.u64 = ctx.r31.u64;
    if (type == 0) Leave(__restgprlr_29, 112);
    else if (type == 1) LeaveInline(112, true);
    else LeaveVector(128, -48, true);
  }

  void NewWidget(uint8_t type, PPCFunc* construct, uint32_t allocate, uint32_t initialize, uint32_t bind) const {
    const uint32_t frame = type == 1 ? 96 : 112;
    if (type == 2) EnterVector(frame, -32, false);
    else EnterInline(frame, type == 0);
    ctx.r31.u64 = ctx.r3.u64;
    if (type == 0) ctx.r30.u64 = ctx.r4.u64;
    ctx.r3.u64 = 20;
    Call(Allocate_OrDbgBreak_8221F388, allocate);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      if (type == 0) ctx.r4.u64 = ctx.r30.u64;
      if (type == 2) ctx.v1 = ctx.v127;
      Call(construct, initialize);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    }
    if (!ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r4.u64 + 4;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess367_82C00760, bind);
    } else {
      ctx.r11.u64 = 0;
      fable2_ui_font_initialize_interface(base, ctx.r31.u32);
    }
    ctx.r3.u64 = ctx.r31.u64;
    if (type == 2) LeaveVector(frame, -32, false);
    else LeaveInline(frame, type == 0);
  }

  void CopyWidget() const {
    EnterInline(96, false);
    ctx.r4.u64 = Field(ctx.r4.u32, 16);
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82C00978, 0x82C00A74);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void ReadOption() const {
    EnterInline(96, false);
    const auto option = fable2_ui_text_widget_option(base, ctx.r3.u32);
    ctx.r10.u64 = ctx.r4.u64;
    if (option.value) {
      ctx.r11.u64 = option.value;
      ctx.cr6.compare<uint32_t>(option.value, 0, ctx.xer);
      ctx.r4.u64 = ctx.r11.u64 + 4;
      ctx.r3.u64 = ctx.r10.u64;
      Call(CopyAssign_RefCounted2_82265160, 0x82C00D84);
    } else {
      ctx.r11.u64 = option.report;
      ctx.cr6.compare<uint32_t>(option.report, 0, ctx.xer);
      if (option.report) {
        ctx.r11.u64 = option.error.table;
        ctx.r10.s64 = kTextTypes;
        ctx.r31.s64 = kTextTypes - 23532;
        ctx.r9.u64 = option.error.method;
        Branch(option.error.method, 0x82C00D58);
        ctx.r4.u64 = ctx.r31.u64;
        Call(sub_82BFF7D8, 0x82C00D60);
      }
    }
    ctx.r3.u64 = option.value != 0;
    LeaveInline(96, false);
  }

  void FormatReport() const {
    Enter(__savegprlr_25, 0x82C00DA8, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = Field(ctx.r31.u32, 20);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r31.u32, 36);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64 + 24;
      Leave(__restgprlr_25, 144);
      return;
    }
    ctx.r11.s64 = -2113929216;
    ctx.r4.s64 = ctx.r11.s64 + 3224;
    Call(sub_82BFF768, 0x82C00DD4);
    const auto report = fable2_ui_text_widget_report(base, ctx.r31.u32);
    ctx.r10.u64 = report.source;
    ctx.r11.u64 = report.text;
    ctx.cr6.compare<uint32_t>(report.text, 0, ctx.xer);
    if (!report.text) {
      ctx.r11.u64 = report.sink_before;
      ctx.r10.u64 = 0;
    } else {
      ctx.r10.u64 = report.sink_before;
      ctx.r3.u64 = ctx.r31.u64 + 32;
      ctx.r9.u64 = report.initial_length;
      ctx.r28.u64 = 1;
      ctx.r29.u64 = 1;
      ctx.r8.u64 = report.sink;
      ctx.r30.u64 = report.length;
      Call(GetField833_822F8628, 0x82C00E20);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto text = fable2_ui_text_widget_text_location(base, ctx.r3.u32, ctx.r30.u32);
        ctx.r28.u64 = text.line;
        ctx.r29.u64 = text.column;
        ctx.cr6.compare<int32_t>(text.last, text.last == 13 ? 13 : 10, ctx.xer);
        ctx.xer.ca = true;
        ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
      }
      ctx.r11.u64 = Field(ctx.r31.u32, 36);
      ctx.r10.s64 = kTextTypes;
      ctx.r9.s64 = kTextTypes;
      ctx.r3.u64 = Field(ctx.r31.u32, 20);
      ctx.r8.s64 = kTextTypes;
      ctx.r7.s64 = kTextTypes;
      ctx.r4.s64 = kTextTypes - 23440;
      ctx.r30.u64 = Field(ctx.r11.u32, 8);
      ctx.r27.s64 = kTextTypes - 23448;
      ctx.r26.s64 = kTextTypes - 23460;
      ctx.r25.s64 = kTextTypes - 23472;
      Call(sub_82BFF7D8, 0x82C00E8C);
      ctx.r4.u64 = ctx.r28.u64;
      Call(sub_82BFF848, 0x82C00E94);
      ctx.r4.u64 = ctx.r25.u64;
      Call(sub_82BFF7D8, 0x82C00E9C);
      ctx.r4.u64 = ctx.r29.u64;
      Call(sub_82BFF848, 0x82C00EA4);
      ctx.r4.u64 = ctx.r26.u64;
      Call(sub_82BFF7D8, 0x82C00EAC);
      ctx.r4.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C00EB4);
      ctx.r4.u64 = ctx.r27.u64;
      Call(sub_82BFF7D8, 0x82C00EBC);
    }
    ctx.r3.u64 = Field(ctx.r31.u32, 20);
    Leave(__restgprlr_25, 144);
  }

  void CopyOption() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(Construct16Byte_82275368, 0x82C00FD0);
    ctx.r11.u64 = fable2_ui_text_widget_option_flag(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r11.u8;
    Call(ProcessAndProcessAndProcess730_82197488, 0x82C00FE0);
    LeaveInline(112, true);
  }

  void ParseOption() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r4.u64;
    Call(GetField833_822F8628, 0x82C01014);
    const auto prefix = fable2_ui_text_widget_copy_prefix(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r3.u64 += prefix.copied;
    ctx.r10.u64 = prefix.last;
    ctx.r11.u64 = prefix.copied == 12 ? prefix.rest : prefix.copied;
    ctx.cr6.compare<uint32_t>(prefix.rest, 0, ctx.xer);
    if (!prefix.rest) {
      ctx.r3.u64 = 0;
    } else {
      ctx.r11.s64 = kTextTypes;
      ctx.r6.u64 = ctx.r1.u64 + 80;
      ctx.r4.s64 = kTextTypes - 23432;
      ctx.r5.u64 = ctx.r31.u64 + 12;
      Call(ProcessAndProcessAndProcess2101_82CA7408, 0x82C01058);
      ctx.r10.u64 = ctx.r3.u64 - 1;
      ctx.r9.u64 = std::countl_zero(ctx.r10.u32);
      ctx.r3.u64 = ctx.r10.u32 == 0;
    }
    LeaveInline(112, false);
  }

  void SetMatchingOption() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r11.u64 = Field(ctx.r31.u32, 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(ConstructRefCounted_8222CF18, 0x82C01364);
      ctx.r11.u64 = Field(ctx.r1.u32, 80);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      ctx.r3.u64 = ctx.cr6.eq ? uint64_t(-2113339392 + 63) : Field(ctx.r11.u32, 0);
      ctx.r11.s64 = -2113929216;
      ctx.r4.s64 = ctx.r11.s64 + 3764;
      Call(StrCmpIgnoreCase_82CA6320, 0x82C0138C);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = Field(ctx.r31.u32, 8);
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r11.u64 + 8;
        Call(Construct16Byte_82275368, 0x82C013A4);
      }
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(DestructRefCounted_82214F08, 0x82C013AC);
    }
    LeaveInline(112, true);
  }

  void Validate(bool delegated, uint32_t first, uint32_t second, uint32_t third) const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    Invoke(ctx.r31.u32, 24, first);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      if (delegated) {
        Call(ProcessAndDispatchVirtual3_82C01ED0, second);
        ctx.r11.u64 = ctx.r3.u8;
      } else {
        Invoke(ctx.r31.u32, 32, second);
        ctx.r9.u64 = ctx.r3.u8;
      }
      ctx.cr6.compare<uint32_t>(ctx.r3.u8, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r31.u64;
        Invoke(ctx.r31.u32, 28, third);
        ctx.r9.u64 = ctx.r3.u8;
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      }
    }
    ctx.r11.u64 = !ctx.cr6.eq;
    ctx.r3.u64 = ctx.r11.u64;
    LeaveInline(112, true);
  }

  void OptionSpan() const {
    EnterInline(112, true);
    ctx.r31.u64 = Field(ctx.r3.u32, 16);
    ctx.r3.u64 = ctx.r31.u64;
    Invoke(ctx.r31.u32, 24, 0x82C01D8C);
    const auto end = fable2::ui::fable2_ui_text_widget_method(base, ctx.r31.u32, 28);
    ctx.r9.u64 = end.table;
    ctx.r30.u64 = ctx.r3.u32;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = end.method;
    Branch(end.method, 0x82C01DA4);
    ctx.r7.u64 = ctx.r3.u32;
    ctx.r3.u64 = fable2_ui_text_widget_option_span(ctx.r30.u32, ctx.r7.u32);
    LeaveInline(112, true);
  }

  void QueryPayload(uint32_t mode, uint32_t resume) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    const auto method = fable2_ui_text_widget_query_payload(base, ctx.r3.u32, ctx.r1.u32 + 80, ctx.r4.u32);
    ctx.r3.u64 = method.object;
    ctx.r11.u64 = 0;
    ctx.r5.u64 = mode;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r10.u64 = method.table;
    ctx.r9.u64 = method.method;
    Branch(method.method, resume);
    const auto status = fable2_ui_text_widget_query_status(ctx.r3.u32);
    ctx.r8.u64 = status.input_zeros;
    ctx.r7.u64 = status.count_zeros;
    ctx.r6.u64 = status.succeeded ^ 1;
    ctx.r3.u64 = status.succeeded;
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void Resize() const {
    Enter(__savegprlr_29, 0x82C02110, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r11.u64 = Field(ctx.r31.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_29, 112);
      return;
    }
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = Field(ctx.r31.u32, 0);
        Call(Free_Thunk_824FE010, 0x82C02140);
        fable2_ui_font_set_child(base, ctx.r31.u32, 0, 0);
      }
    } else {
      ctx.r3.u64 = ctx.r30.u64;
      Call(Allocate_OrDbgBreak_8221F388, 0x82C02158);
      ctx.r11.u64 = Field(ctx.r31.u32, 4);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.r10.u64 = ctx.r30.u64;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (ctx.cr6.lt) ctx.r10.u64 = ctx.r11.u64;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto copied = fable2_ui_text_widget_copy_buffer(base, ctx.r31.u32, ctx.r29.u32, ctx.r10.u32);
        ctx.r11.u64 = ctx.r10.u32;
        ctx.r9.u64 = copied.source;
        ctx.r8.u64 = copied.last;
      }
      ctx.r3.u64 = Field(ctx.r31.u32, 0);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) Call(Free_Thunk_824FE010, 0x82C021A4);
      fable2_ui_font_set_child(base, ctx.r31.u32, 0, ctx.r29.u32);
    }
    fable2_ui_font_set_child(base, ctx.r31.u32, 4, ctx.r30.u32);
    Leave(__restgprlr_29, 112);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)          \
  extern "C" REX_FUNC(symbol) {                            \
    if (fable2::functrace::enabled()) {                     \
      __imp__##symbol(ctx, base);                           \
      return;                                              \
    }                                                      \
    TextWidgetCall{{ctx, base}}.operation(__VA_ARGS__);     \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextWidgets.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
