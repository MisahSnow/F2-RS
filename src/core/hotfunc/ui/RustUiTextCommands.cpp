#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiTextPosition.h"

#include <array>
#include <cstring>
#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#include "RustUiTextCommands.inc"
#undef UI_HOOK
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(sub_82C000C0);
DECLARE_REX_FUNC(sub_82C000C8);
DECLARE_REX_FUNC(sub_82C00050);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2428_82C00048);
DECLARE_REX_FUNC(UIText_FrameRender);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2119_8228A4C0);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(UIText_RenderWithFont);
DECLARE_REX_FUNC(sub_82C000B8);
DECLARE_REX_FUNC(sub_82C00100);
DECLARE_REX_FUNC(TailCall_82C00108);
DECLARE_REX_FUNC(TailCall_82C00110);
DECLARE_REX_FUNC(TailCall_82C00118);
DECLARE_REX_FUNC(TailCall_82C00120);
DECLARE_REX_FUNC(TailCall_82C00128);
DECLARE_REX_FUNC(sub_82C000F0);
DECLARE_REX_FUNC(sub_82C00038);
DECLARE_REX_FUNC(sub_82C00040);
DECLARE_REX_FUNC(sub_82C00338);
DECLARE_REX_FUNC(sub_82C00300);

DECLARE_REX_FUNC(sub_82C075A0);
DECLARE_REX_FUNC(sub_82C07698);
DECLARE_REX_FUNC(sub_82C07AB0);
DECLARE_REX_FUNC(sub_82C07F58);
DECLARE_REX_FUNC(sub_82C07CC8);
DECLARE_REX_FUNC(sub_82C07D80);

DECLARE_REX_FUNC(ProcessAndVcallAndProcess10_82C0B768);

namespace {

constexpr int64_t kTextState = -2093809664;
constexpr int64_t kDefaultPositionBase = -2113929216;
constexpr int64_t kEmptyTextBase = -2113339392;

enum class Arguments { Word, Pair, Float, Text };
enum class GlobalArguments { GuardedWord, GuardedPair, GuardedFont, FloatAndWord, WordFloatWord,
                             PairAndFloat, Address, Word };
enum class ResourceInput { Position, Current, Borrow, BorrowIfLoaded };
enum class QueueKind { Update, Clear, Register, Reference };
enum class QueuedTextStage : uint32_t {
  SelectRenderer, Update, Clear, Register, Notify, SelectCompletion,
  ConstructReference, ResolveReference, ReleaseReference, CheckEnabled, DispatchReference, Unavailable
};

using VectorBytes = std::array<uint8_t, 16>;
struct LayoutAxis { VectorBytes value, first, second, third; };
struct TextLayoutCommand {
  LayoutAxis axes[3];
  VectorBytes defaults[3];
  double default_component, scale;
};
using QueuedTextCallback = bool (*)(void*, QueuedTextStage, uint64_t, uint64_t, uint64_t, uint64_t*);

struct TextDispatch { uint32_t handle, object, table, method, first_word, second_word; uint64_t text; };
struct RendererRecord { uint32_t renderer, first, second, third; };
struct TextBox { uint32_t address, table, destroy; };
struct ResourceLink { uint32_t handle, object; };

extern "C" {
TextDispatch fable2_ui_text_dispatch(uint8_t*, uint32_t, uint32_t, uint8_t);
RendererRecord fable2_ui_text_renderer_command(uint8_t*, uint32_t, uint8_t, bool);
uint8_t fable2_ui_text_rendering_enabled(uint8_t*);
uint32_t fable2_ui_text_renderer_phase(uint8_t*);
void fable2_ui_text_set_renderer_phase(uint8_t*, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
TextBox fable2_ui_text_box_release(uint8_t*, uint32_t);
ResourceLink fable2_ui_text_resource_link(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, bool);
double fable2_ui_expand_float(uint32_t);
void fable2_ui_dispatch_queued_text(uint8_t*, uint64_t, bool, void*, QueuedTextCallback);
void fable2_ui_register_queued_text(uint8_t*, uint64_t, void*, QueuedTextCallback);
void fable2_ui_dispatch_text_reference(uint8_t*, uint64_t, uint64_t, void*, QueuedTextCallback);
void fable2_ui_submit_text_frame(void*, void (*)(void*));
void fable2_ui_empty_text_command();
uint64_t fable2_ui_text_command_size();
TextLayoutCommand fable2_ui_unpack_text_layout(uint8_t*, uint32_t, uint32_t);
}

struct TextCall : fable2::ui::GuestFrame {
  struct QueuedInvocation {
    const TextCall& text;
    QueueKind kind;
    std::exception_ptr error;
  };

  uint64_t TextStage(QueueKind kind, QueuedTextStage stage, uint64_t first,
                     uint64_t second, uint64_t third) const {
    switch (stage) {
      case QueuedTextStage::SelectRenderer:
        ctx.r11.s64 = kTextState;
        [[fallthrough]];
      case QueuedTextStage::SelectCompletion:
        ctx.r3.u64 = first;
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        break;
      case QueuedTextStage::Update:
        ctx.r5.u64 = second;
        ctx.r4.u64 = first;
        Call(ProcessAndProcessAndProcess2428_82C00048, 0x82BFD888);
        break;
      case QueuedTextStage::Clear:
        ctx.r4.u64 = first;
        Call(sub_82C00050, 0x82BFD8D4);
        break;
      case QueuedTextStage::Register:
        ctx.r6.u64 = 1;
        ctx.r4.u64 = second;
        ctx.r5.u64 = third;
        ctx.r3.u64 = first;
        Call(sub_82C07AB0, 0x82BFD918);
        break;
      case QueuedTextStage::Notify: {
        ctx.r3.u64 = first;
        const uint32_t resume = kind == QueueKind::Update ? 0x82BFD890 :
                                kind == QueueKind::Clear ? 0x82BFD8DC : 0x82BFD928;
        Call(ProcessEvent_Thunk_8223E950, resume);
        break;
      }
      case QueuedTextStage::ConstructReference:
        ctx.r4.u64 = second;
        ctx.r5.s64 = -1;
        ctx.r3.u64 = first;
        Call(ConstructRefCounted_8222CF18, 0x82BFDD00);
        break;
      case QueuedTextStage::ResolveReference:
        ctx.r3.u64 = first;
        Call(ProcessAndProcessAndProcess2119_8228A4C0, 0x82BFDD08);
        return ctx.r3.u64;
      case QueuedTextStage::ReleaseReference:
        ctx.r31.u64 = second;
        ctx.r3.u64 = first;
        Call(DestructRefCounted_82214F08, 0x82BFDD14);
        break;
      case QueuedTextStage::CheckEnabled:
        ctx.r11.s64 = kTextState;
        ctx.r10.u64 = first;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        break;
      case QueuedTextStage::DispatchReference:
        ctx.r4.u64 = first;
        Call(sub_82C000C0, 0x82BFDD3C);
        break;
      case QueuedTextStage::Unavailable:
        ctx.r3.u64 = 0;
        break;
    }
    return ctx.r31.u64;
  }

  static bool InvokeQueuedStage(void* opaque, QueuedTextStage stage, uint64_t first,
                                uint64_t second, uint64_t third, uint64_t* result) {
    auto& invocation = *static_cast<QueuedInvocation*>(opaque);
    try {
      *result = invocation.text.TextStage(invocation.kind, stage, first, second, third);
      return true;
    } catch (...) {
      invocation.error = std::current_exception();
      return false;
    }
  }

  void Queued(QueueKind kind) const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    QueuedInvocation invocation{*this, kind, {}};
    if (kind == QueueKind::Register)
      fable2_ui_register_queued_text(base, ctx.r31.u64, &invocation, InvokeQueuedStage);
    else
      fable2_ui_dispatch_queued_text(base, ctx.r31.u64, kind == QueueKind::Clear, &invocation, InvokeQueuedStage);
    if (invocation.error) std::rethrow_exception(invocation.error);
    LeaveInline(96, false);
  }

  void DispatchReference() const {
    EnterInline(112, false);
    QueuedInvocation invocation{*this, QueueKind::Reference, {}};
    fable2_ui_dispatch_text_reference(base, ctx.r3.u64, ctx.r1.u64 + 80, &invocation, InvokeQueuedStage);
    if (invocation.error) std::rethrow_exception(invocation.error);
    LeaveInline(112, false);
  }

  void EmptyCommand() const { fable2_ui_empty_text_command(); }

  void CommandSize() const { ctx.r3.u64 = fable2_ui_text_command_size(); }

  void Layout() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(112);
    ctx.r10.s64 = kTextState;
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = fable2_ui_text_renderer_command(base, 0, 0, false).renderer;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.fpscr.disableFlushMode();
      ctx.r6.u64 = ctx.r1.u64 + 96;
      ctx.r4.u64 = ctx.r6.u64;
      ctx.r5.u64 = ctx.r1.u64 + 100;
      const auto layout = fable2_ui_unpack_text_layout(base, ctx.r11.u32, ctx.r6.u32);
      ctx.r10.u64 = ctx.r11.u64 + 28;
      ctx.r9.u64 = ctx.r11.u64 + 16;
      ctx.r11.u64 += 4;
      ctx.r7.u64 = 4;
      ctx.r8.u64 = 8;
      ctx.f0.f64 = layout.default_component;
      ctx.f1.f64 = layout.scale;
      const auto set_axis = [](const LayoutAxis& axis, auto& value, auto& first,
                               auto& second, auto& third) {
        std::memcpy(value.u8, axis.value.data(), 16);
        std::memcpy(first.u8, axis.first.data(), 16);
        std::memcpy(second.u8, axis.second.data(), 16);
        std::memcpy(third.u8, axis.third.data(), 16);
      };
      set_axis(layout.axes[0], ctx.v1, ctx.v59, ctx.v56, ctx.v53);
      set_axis(layout.axes[1], ctx.v2, ctx.v60, ctx.v57, ctx.v54);
      set_axis(layout.axes[2], ctx.v3, ctx.v61, ctx.v58, ctx.v55);
      std::memcpy(ctx.v63.u8, layout.defaults[0].data(), 16);
      std::memcpy(ctx.v52.u8, layout.defaults[1].data(), 16);
      std::memcpy(ctx.v62.u8, layout.defaults[2].data(), 16);
      Call(sub_82C000C8, 0x82BFDE24);
    }
    ctx.r1.u64 += 112;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void EnterBare() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
  }

  void LeaveBare() const {
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void FloatArgument(uint32_t bits) const {
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_expand_float(bits);
  }

  void Dispatch(Arguments kind, uint32_t slot) const {
    const bool text = kind == Arguments::Text;
    const uint8_t arity = text ? 3 : kind == Arguments::Word ? 1 : 2;
    const auto command = fable2_ui_text_dispatch(base, ctx.r3.u32, slot, arity);
    ctx.r11.u64 = text ? command.object : command.handle;
    ctx.r10.u64 = text ? command.handle : command.object;
    ctx.cr6.compare<uint32_t>(command.object, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r3.u64 = command.object;
    if (text) {
      ctx.cr6.compare<uint32_t>(command.first_word, 0, ctx.xer);
      ctx.r4.u64 = command.text;
      ctx.r11.u64 = command.table;
      ctx.r10.u64 = command.method;
    } else {
      ctx.r11.u64 = command.object;
      ctx.r10.u64 = command.table;
      ctx.r9.u64 = command.method;
      if (kind == Arguments::Float) FloatArgument(command.first_word);
      else ctx.r4.u64 = command.first_word;
      if (arity == 2) ctx.r5.u64 = command.second_word;
    }
    ctx.ctr.u64 = command.method;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void PositionRegisters(uint64_t record) const {
    ctx.r11.u64 = record + 8;
    ctx.r10.u64 = 4;
    ctx.r9.s64 = kDefaultPositionBase;
    ctx.r8.u64 = 8;
    ctx.r7.u64 = ctx.r1.u64 + 80;
    ctx.fpscr.disableFlushMode();
    const auto position = fable2::ui::fable2_ui_text_position(base, ctx.r11.u32, ctx.r7.u32);
    std::memcpy(ctx.v1.u8, position.value.data(), 16);
    std::memcpy(ctx.v63.u8, position.first.data(), 16);
    std::memcpy(ctx.v62.u8, position.second.data(), 16);
    std::memcpy(ctx.v61.u8, position.third.data(), 16);
    std::memcpy(ctx.v60.u8, position.fourth.data(), 16);
    ctx.f0.f64 = position.default_component;
  }

  void Position(uint32_t slot, uint32_t resume) const {
    EnterBare();
    const auto command = fable2_ui_text_dispatch(base, ctx.r3.u32, slot, 0);
    ctx.r10.u64 = command.handle;
    ctx.r11.u64 = command.object;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      PositionRegisters(ctx.r3.u64);
      ctx.r3.u64 = command.object;
      ctx.r6.u64 = command.table;
      ctx.r5.u64 = command.method;
      ctx.ctr.u64 = command.method;
      ctx.lr = resume;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    }
    LeaveBare();
  }

  void ConfigureAndNotify() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = fable2_ui_text_record_argument(base, ctx.r31.u32, 4);
    Call(sub_82C075A0, 0x82BFD960);
    ctx.r3.u64 = fable2_ui_text_record_argument(base, ctx.r31.u32, 8);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Call(ProcessEvent_Thunk_8223E950, 0x82BFD970);
    LeaveInline(96, false);
  }

  void ConfigureTransform() const {
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r11.u64 + 8;
    ctx.r3.u64 = fable2_ui_text_record_argument(base, ctx.r11.u32, 4);
    sub_82C07D80(ctx, base);
  }

  void EnableTransform() const {
    ctx.r3.u64 = fable2_ui_text_record_argument(base, ctx.r3.u32, 4);
    ctx.r4.u64 = 1;
    sub_82C07698(ctx, base);
  }

  void DispatchEnabled() const {
    ctx.r11.s64 = kTextState;
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r10.u64 = fable2_ui_text_rendering_enabled(base);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_text_renderer_command(base, 0, 0, false).renderer;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r11.u64;
        sub_82C000C0(ctx, base);
        return;
      }
    }
    ctx.r3.u64 = 0;
  }

  void RendererCommand(PPCFunc* target, GlobalArguments kind) const {
    const bool guarded = kind == GlobalArguments::GuardedWord || kind == GlobalArguments::GuardedPair ||
                         kind == GlobalArguments::GuardedFont;
    const uint64_t record = ctx.r3.u64;
    uint8_t words = 3;
    if (kind == GlobalArguments::Address) words = 0;
    else if (kind == GlobalArguments::GuardedWord || kind == GlobalArguments::Word) words = 1;
    else if (kind == GlobalArguments::GuardedPair || kind == GlobalArguments::FloatAndWord) words = 2;
    const auto data = fable2_ui_text_renderer_command(base, ctx.r3.u32, words, guarded);
    ctx.r3.u64 = data.renderer;
    if (guarded) {
      ctx.r10.s64 = kTextState;
      ctx.r11.u64 = record;
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return;
    } else {
      ctx.r11.s64 = kTextState;
    }
    switch (kind) {
      case GlobalArguments::GuardedWord:
      case GlobalArguments::Word:
        ctx.r4.u64 = data.first;
        break;
      case GlobalArguments::GuardedPair:
        ctx.r5.u64 = data.second;
        ctx.r4.u64 = data.first;
        break;
      case GlobalArguments::GuardedFont:
      case GlobalArguments::WordFloatWord:
        ctx.r6.u64 = data.third;
        FloatArgument(data.second);
        ctx.r4.u64 = data.first;
        break;
      case GlobalArguments::FloatAndWord:
        ctx.r5.u64 = data.second;
        FloatArgument(data.first);
        break;
      case GlobalArguments::PairAndFloat:
        FloatArgument(data.third);
        ctx.r5.u64 = data.second;
        ctx.r4.u64 = data.first;
        break;
      case GlobalArguments::Address:
        ctx.r4.u64 = record + 4;
        break;
    }
    target(ctx, base);
  }

  void Begin() const {
    EnterBare();
    ctx.r11.s64 = kTextState;
    ctx.r3.u64 = fable2_ui_text_renderer_command(base, 0, 0, false).renderer;
    Call(sub_82C00038, 0x82BFDAF0);
    ctx.r10.s64 = kTextState;
    ctx.r9.u64 = 2;
    fable2_ui_text_set_renderer_phase(base, ctx.r9.u32);
    LeaveBare();
  }

  void Finish() const {
    EnterInline(96, false);
    ctx.r31.s64 = kTextState;
    ctx.r11.u64 = fable2_ui_text_renderer_phase(base);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
    if (ctx.cr6.eq) {
      Call(sub_82C07CC8, 0x82BFDB34);
      Call(sub_82C07F58, 0x82BFDB38);
      ctx.r11.s64 = kTextState;
      ctx.r3.u64 = fable2_ui_text_renderer_command(base, 0, 0, false).renderer;
      Call(sub_82C00040, 0x82BFDB44);
      ctx.r10.u64 = 0;
      fable2_ui_text_set_renderer_phase(base, 0);
    }
    LeaveInline(96, false);
  }

  bool Borrow(ResourceInput kind, uint32_t resume) const {
    const auto command = fable2_ui_text_dispatch(base, ctx.r31.u32, 0, 0);
    if (kind == ResourceInput::BorrowIfLoaded) {
      ctx.r11.u64 = command.handle;
      ctx.r10.u64 = command.object;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return false;
      ctx.r5.u64 = ctx.r31.u64 + 12;
      ctx.r11.u64 = command.table;
      ctx.r10.u64 = command.method;
    } else {
      ctx.r11.u64 = command.handle;
      ctx.r10.u64 = command.table;
      ctx.r9.u64 = command.method;
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = command.object;
    ctx.ctr.u64 = command.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    return true;
  }

  void ReleaseBox(uint32_t resume) const {
    const auto old = fable2_ui_text_box_release(base, ctx.r1.u32 + 80);
    ctx.r3.u64 = old.address;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = old.table;
      ctx.r10.u64 = old.destroy;
      ctx.ctr.u64 = old.destroy;
      ctx.lr = resume;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    }
  }

  void Resource(ResourceInput kind, uint32_t make, uint32_t install, uint32_t release,
                uint32_t handle_field, uint32_t link_slot) const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    const bool marking = kind == ResourceInput::BorrowIfLoaded;
    if (kind == ResourceInput::Position || kind == ResourceInput::Current) {
      if (kind == ResourceInput::Position) {
        PositionRegisters(ctx.r31.u64);
        ctx.r6.s64 = kTextState;
      } else {
        ctx.r11.s64 = kTextState;
      }
      ctx.r3.u64 = ctx.r1.u64 + 80;
      ctx.r4.u64 = fable2_ui_text_renderer_command(base, 0, 0, false).renderer;
      Call(kind == ResourceInput::Position ? sub_82C00338 : sub_82C00300, make);
    } else if (!Borrow(kind, make)) {
      LeaveInline(112, false);
      return;
    }
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = fable2_ui_text_record_argument(base, ctx.r31.u32, handle_field);
    Call(ProcessAndVcallAndProcess10_82C0B768, install);
    ReleaseBox(release);
    const auto link = fable2_ui_text_resource_link(base, ctx.r31.u32, handle_field, ctx.r1.u32 + 80,
                                                  link_slot, marking);
    ctx.r10.u64 = link.handle;
    ctx.r11.u64 = 0;
    ctx.r9.u64 = link.object;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (marking) {
      if (ctx.cr6.eq) ctx.r11.u64 = 1;
      else ctx.r8.u64 = fable2_ui_text_record_argument(base, ctx.r31.u32, handle_field);
    } else if (!ctx.cr6.eq) {
      ctx.r11.u64 = link.handle;
      ctx.r10.u64 = link.object;
    }
    LeaveInline(112, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)       \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                  \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    TextCall{{ctx, base}}.operation(__VA_ARGS__);         \
  }
#define UI_CALLEE(symbol, role)
#define UI_HOOK(address, symbol, replacement)
#include "RustUiTextCommands.inc"
#undef UI_HOOK
#undef UI_CALLEE
#undef UI_ENTRY

extern "C" REX_FUNC(fable2_rust_submit_text_frame) {
  if (fable2::functrace::enabled()) {
    __imp__ThunkTo_UIText_FrameRender_82BFD850(ctx, base);
    return;
  }
  fable2::ui::GuestFrame frame{ctx, base};
  fable2_ui_submit_text_frame(&frame, [](void* opaque) {
    const auto& call = *static_cast<fable2::ui::GuestFrame*>(opaque);
    UIText_FrameRender(call.ctx, call.base);
  });
}

extern "C" REX_FUNC(fable2_rust_text_item_render) {
  if (fable2::functrace::enabled()) {
    __imp__UITextItem_Render(ctx, base);
    return;
  }
  TextCall{{ctx, base}}.RendererCommand(UIText_RenderWithFont, GlobalArguments::GuardedFont);
}

extern "C" REX_FUNC(fable2_rust_font_render_glyph) {
  if (fable2::functrace::enabled()) {
    __imp__UIFont_RenderGlyph(ctx, base);
    return;
  }
  TextCall{{ctx, base}}.Resource(ResourceInput::Position, 0x82BFE9A8, 0x82BFE9B4, 0x82BFE9D0, 4, 32);
}

#endif
