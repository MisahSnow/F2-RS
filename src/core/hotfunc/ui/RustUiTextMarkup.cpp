#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextMarkup.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_19);
DECLARE_REX_FUNC(__restgprlr_19);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(ConstructAndIncrementCounter_82BFF710);
DECLARE_REX_FUNC(DestructAndSetDescriptor_82BFF750);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess730_82197488);
DECLARE_REX_FUNC(ProcessGrowBitArray_821EC668);
DECLARE_REX_FUNC(sub_82BFFAA8);

namespace {

constexpr int64_t kConstants = -2113929216;
constexpr int64_t kNewline = kConstants + 3200;

enum class Fragment : uint32_t {
  Header, FirstNumber, SecondNumber, ThirdNumber, DefaultOpacity, ChildOpacity,
  OpenWidget, CloseWidget, OpenMembers, OpenMember, MemberName, MemberNumber,
  OpenMemberWidget, CloseMemberWidget, CloseMember, CloseMembers,
};

struct IntegerTemplate { int64_t base, format; };
struct ReportLine {
  Fragment kind;
  uint32_t stack;
  int32_t prefix, suffix;
  uint32_t open, append_prefix, append_value, append_suffix, append_newline, borrow_buffer, emit, close;
};
struct ReportCallbacks {
  bool (*line)(void*, const ReportLine*);
  bool (*opacity)(void*, uint32_t*);
  bool (*render_child)(void*, uint32_t, bool);
  bool (*begin_members)(void*, uint32_t);
  bool (*advance_member)(void*, uint32_t, uint32_t, uint32_t);
};

extern "C" {
IntegerTemplate fable2_ui_text_markup_integer_template(uint32_t);
uint64_t fable2_ui_text_markup_string_member(uint64_t);
double fable2_ui_text_markup_default_value(uint8_t*);
int64_t fable2_ui_text_markup_descriptor(int32_t);
void fable2_ui_text_markup_report(uint8_t*, uint32_t, void*, const ReportCallbacks*);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
}

struct MarkupCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t address, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, address, offset);
  }

  void AppendValue(PPCFunc* function, uint32_t resume) const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = fable2_ui_text_markup_string_member(ctx.r31.u64);
    Call(function, resume);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void AppendInteger(uint32_t format, uint32_t begin) const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r30.u64 = ctx.r4.u64;
    Call(AtomicIncrement3_821F7798, begin);
    const auto pattern = fable2_ui_text_markup_integer_template(format);
    ctx.r11.s64 = pattern.base;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = pattern.format;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndProcessAndProcess1272_821E3A10, begin + 0x14);
    ctx.r3.u64 = fable2_ui_text_markup_string_member(ctx.r31.u64);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    Call(ProcessGrowBitArray_821EC668, begin + 0x20);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, begin + 0x28);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void AppendFloat() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.u64 = 6;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(sub_821EE858, 0x82BFF9A0);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = fable2_ui_text_markup_string_member(ctx.r31.u64);
    Call(ProcessGrowBitArray_821EC668, 0x82BFF9AC);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, 0x82BFF9B4);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, false);
  }

  void Forward() const { sub_82C14018(ctx, base); }

  void Deliver(const ReportLine& line, PPCRegister& table, PPCRegister& method) const {
    ctx.r3.u64 = ctx.r1.u64 + line.stack;
    table.u64 = Field(ctx.r31.u32, 0);
    Call(sub_82BFFAA8, line.borrow_buffer);
    ctx.r4.u64 = ctx.r3.u64;
    method.u64 = Field(table.u32, 8);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.ctr.u64 = method.u64;
    ctx.lr = line.emit;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.r3.u64 = ctx.r1.u64 + line.stack;
    Call(DestructAndSetDescriptor_82BFF750, line.close);
  }

  void InvokeGetter(uint32_t slot, uint32_t resume) const {
    ctx.r10.u64 = Field(ctx.r3.u32, 0);
    ctx.r9.u64 = Field(ctx.r10.u32, slot);
    ctx.ctr.u64 = ctx.r9.u64;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void PreparePrefix(const ReportLine& line) const {
    const int64_t types = fable2_ui_text_markup_descriptor(0);
    const int64_t suffix = fable2_ui_text_markup_descriptor(line.suffix);
    switch (line.kind) {
      case Fragment::Header:
        ctx.r11.s64 = ctx.r10.s64 = types;
        ctx.r30.s64 = suffix;
        ctx.r28.u64 = ctx.r29.u64 + 68;
        break;
      case Fragment::FirstNumber:
        ctx.r8.s64 = ctx.r7.s64 = types;
        ctx.r28.s64 = suffix;
        ctx.r27.u64 = Field(ctx.r29.u32, 8);
        break;
      case Fragment::SecondNumber:
        ctx.r5.s64 = ctx.r11.s64 = types;
        ctx.r28.s64 = suffix;
        ctx.r27.u64 = Field(ctx.r29.u32, 12);
        break;
      case Fragment::ThirdNumber:
        ctx.r9.s64 = ctx.r8.s64 = types;
        ctx.r28.s64 = suffix;
        ctx.r27.u64 = Field(ctx.r29.u32, 16);
        break;
      case Fragment::DefaultOpacity:
        ctx.r11.s64 = ctx.r10.s64 = types;
        ctx.r28.s64 = suffix;
        break;
      case Fragment::ChildOpacity:
        ctx.r3.u64 = Field(ctx.r29.u32, 20);
        ctx.r11.s64 = types;
        ctx.r28.s64 = suffix;
        InvokeGetter(20, 0x82C0C134);
        ctx.r8.s64 = types;
        ctx.fpscr.disableFlushMode();
        ctx.f31.f64 = ctx.f1.f64;
        break;
      case Fragment::OpenWidget:
        ctx.r11.s64 = types;
        ctx.r19.s64 = fable2_ui_text_markup_descriptor(line.prefix);
        break;
      case Fragment::CloseWidget:
        ctx.r11.s64 = types;
        ctx.r20.s64 = fable2_ui_text_markup_descriptor(line.prefix);
        break;
      case Fragment::OpenMembers:
        ctx.r10.s64 = types;
        break;
      case Fragment::MemberName:
        ctx.r3.u64 = Field(ctx.r29.u32, 16);
        InvokeGetter(4, 0x82C0C340);
        ctx.r28.u64 = ctx.r3.u64;
        break;
      case Fragment::MemberNumber:
        ctx.r28.u64 = Field(ctx.r29.u32, 20);
        break;
      case Fragment::CloseMembers:
        ctx.r11.s64 = types;
        break;
      default:
        break;
    }
  }

  void AppendReportValue(const ReportLine& line) const {
    PPCFunc* append = sub_82BFF848;
    switch (line.kind) {
      case Fragment::Header:
      case Fragment::MemberName:
        ctx.r4.u64 = ctx.r28.u64;
        append = ProcessAndProcessAndProcess1964_82BFF7A0;
        break;
      case Fragment::FirstNumber:
      case Fragment::SecondNumber:
      case Fragment::ThirdNumber:
        ctx.r4.u64 = ctx.r27.u64;
        break;
      case Fragment::DefaultOpacity:
        ctx.r9.s64 = kConstants;
        ctx.fpscr.disableFlushMode();
        ctx.f1.f64 = fable2_ui_text_markup_default_value(base);
        append = sub_82BFF980;
        break;
      case Fragment::ChildOpacity:
        ctx.fpscr.disableFlushMode();
        ctx.f1.f64 = ctx.f31.f64;
        append = sub_82BFF980;
        break;
      case Fragment::MemberNumber:
        ctx.r4.u64 = ctx.r28.u64;
        break;
      default:
        return;
    }
    Call(append, line.append_value);
    ctx.r4.s64 = fable2_ui_text_markup_descriptor(line.suffix);
    Call(sub_82BFF7D8, line.append_suffix);
  }

  void WriteLine(const ReportLine& line) const {
    ctx.r3.u64 = ctx.r1.u64 + line.stack;
    Call(ConstructAndIncrementCounter_82BFF710, line.open);
    PreparePrefix(line);
    ctx.r4.s64 = fable2_ui_text_markup_descriptor(line.prefix);
    ctx.r3.u64 = ctx.r1.u64 + line.stack;
    Call(sub_82BFF7D8, line.append_prefix);
    AppendReportValue(line);
    if (line.kind == Fragment::Header) {
      ctx.r11.s64 = kConstants;
      ctx.r30.s64 = kNewline;
    }
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r1.u64 + line.stack;
    Call(sub_82BFF7D8, line.append_newline);
    switch (line.kind) {
      case Fragment::Header: case Fragment::OpenMembers: case Fragment::CloseMember:
        Deliver(line, ctx.r28, ctx.r9);
        break;
      case Fragment::FirstNumber: case Fragment::OpenMemberWidget:
        Deliver(line, ctx.r28, ctx.r6);
        break;
      case Fragment::SecondNumber: case Fragment::CloseMemberWidget:
        Deliver(line, ctx.r28, ctx.r10);
        break;
      case Fragment::ThirdNumber: case Fragment::ChildOpacity: case Fragment::MemberNumber:
        Deliver(line, ctx.r28, ctx.r7);
        break;
      case Fragment::DefaultOpacity: case Fragment::MemberName:
        Deliver(line, ctx.r28, ctx.r8);
        break;
      case Fragment::CloseMembers:
        Deliver(line, ctx.r30, ctx.r10);
        break;
      default:
        Deliver(line, ctx.r28, ctx.r11);
        break;
    }
  }

  uint32_t ReadOpacity() const {
    ctx.r6.u64 = Field(ctx.r29.u32, 20);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    return ctx.r6.u32;
  }

  void RenderChild(uint32_t child, bool member) const {
    if (member) {
      ctx.r3.u64 = child;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r5.u64 = Field(ctx.r3.u32, 0);
      ctx.r11.u64 = Field(ctx.r5.u32, 12);
      ctx.ctr.u64 = ctx.r11.u64;
      ctx.lr = 0x82C0C450;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    } else {
      ctx.r10.u64 = child;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return;
      ctx.r3.u64 = child;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r11.u64 = Field(ctx.r3.u32, 0);
      ctx.r10.u64 = Field(ctx.r11.u32, 36);
      ctx.ctr.u64 = ctx.r10.u64;
      ctx.lr = 0x82C0C200;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    }
  }

  void BeginMembers(uint32_t head) const {
    ctx.r27.u64 = ctx.r29.u64 + 36;
    ctx.r29.u64 = head;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r11.s64 = ctx.r10.s64 = ctx.r9.s64 = ctx.r8.s64 = ctx.r7.s64 = ctx.r6.s64 =
        fable2_ui_text_markup_descriptor(0);
    ctx.r26.s64 = fable2_ui_text_markup_descriptor(-21704);
    ctx.r25.s64 = fable2_ui_text_markup_descriptor(-21716);
    ctx.r24.s64 = fable2_ui_text_markup_descriptor(-21728);
    ctx.r23.s64 = fable2_ui_text_markup_descriptor(-21736);
    ctx.r22.s64 = fable2_ui_text_markup_descriptor(-21744);
    ctx.r21.s64 = fable2_ui_text_markup_descriptor(-21756);
  }

  void AdvanceMember(uint32_t owner, uint32_t next, uint32_t next_owner) const {
    ctx.r8.u64 = owner;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r27.u32, ctx.xer);
    if (!ctx.cr6.eq) return;
    ctx.r29.u64 = next;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r11.u64 = next_owner;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
    if (ctx.cr6.eq) ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
  }

  struct ReportState {
    MarkupCall& call;
    std::exception_ptr error;
  };

  template <typename Callback>
  static bool RunCallback(void* opaque, Callback callback) {
    auto& state = *static_cast<ReportState*>(opaque);
    try {
      callback(state.call);
      return true;
    } catch (...) {
      state.error = std::current_exception();
      return false;
    }
  }

  void WriteReport() {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_19, 0x82C0BEF0);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 120, ctx.f31.u64);
    Frame(256);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    // Report callbacks retain guest exceptions on the C++ side of the ABI.
    constexpr ReportCallbacks callbacks{
        [](void* state, const ReportLine* line) {
          return RunCallback(state, [line](auto& call) { call.WriteLine(*line); });
        },
        [](void* state, uint32_t* value) {
          return RunCallback(state, [value](auto& call) { *value = call.ReadOpacity(); });
        },
        [](void* state, uint32_t child, bool member) {
          return RunCallback(state, [=](auto& call) { call.RenderChild(child, member); });
        },
        [](void* state, uint32_t head) {
          return RunCallback(state, [head](auto& call) { call.BeginMembers(head); });
        },
        [](void* state, uint32_t owner, uint32_t next, uint32_t next_owner) {
          return RunCallback(state, [=](auto& call) { call.AdvanceMember(owner, next, next_owner); });
        },
    };
    ReportState state{*this, {}};
    fable2_ui_text_markup_report(base, ctx.r29.u32, &state, &callbacks);
    if (state.error) std::rethrow_exception(state.error);
    ctx.r1.u64 += 256;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 120);
    __restgprlr_19(ctx, base);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)           \
  extern "C" REX_FUNC(symbol) {                             \
    if (fable2::functrace::enabled()) {                      \
      __imp__##symbol(ctx, base);                           \
      return;                                              \
    }                                                      \
    MarkupCall{{ctx, base}}.operation(__VA_ARGS__);          \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextMarkup.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
