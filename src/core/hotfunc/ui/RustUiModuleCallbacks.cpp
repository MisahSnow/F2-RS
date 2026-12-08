#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <atomic>
#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiModuleCallbacks.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(CopyAssign_RefCounted_821F0108);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess369_82C009F0);
DECLARE_REX_FUNC(sub_82BFDCE0);
DECLARE_REX_FUNC(sub_82BFE260);
DECLARE_REX_FUNC(sub_82BFE380);
DECLARE_REX_FUNC(sub_82BFE418);
DECLARE_REX_FUNC(sub_82BFE480);
DECLARE_REX_FUNC(sub_82BFE4E8);
DECLARE_REX_FUNC(sub_82BFE540);
DECLARE_REX_FUNC(sub_82BFE5B8);
DECLARE_REX_FUNC(sub_82BFE620);
DECLARE_REX_FUNC(sub_82BFE698);
DECLARE_REX_FUNC(sub_82BFE700);
DECLARE_REX_FUNC(sub_82BFE7C0);
DECLARE_REX_FUNC(sub_82BFE830);
DECLARE_REX_FUNC(sub_82BFEB38);
DECLARE_REX_FUNC(sub_82C00A90);

namespace {

constexpr int64_t kModuleState = -2093809664;
constexpr int64_t kModuleDescriptors = -2094202880;
constexpr int64_t kModuleTypes = -2113863680;

enum class CallbackArgs { Unchanged, First, Second, FirstAndSecond, FirstAndThird };
enum class PendingStage : uint8_t {
  StoreReference, QueueReference, ReadText, QueueText, CheckRememberText, RememberText
};
using PendingCallback = bool (*)(void*, PendingStage, uint32_t, bool*);

struct ModuleCounter { uint64_t previous, next; };
struct ModuleTree { uint32_t first, last, parent; };
struct ModuleDestruction { int64_t table; uint32_t free; };
struct QueuePending { uint32_t expected, previous; uint64_t remaining; bool stored; };

extern "C" {
uint32_t fable2_ui_module_counter(uint8_t*, uint32_t);
ModuleCounter fable2_ui_advance_module_counter(uint8_t*, uint32_t);
void fable2_ui_update_module_pending(bool, void*, PendingCallback);
ModuleTree fable2_ui_initialize_module_tree(uint8_t*, uint32_t, uint32_t);
int64_t fable2_ui_begin_module_destruction(uint8_t*, uint32_t);
ModuleDestruction fable2_ui_finish_module_destruction(uint8_t*, uint32_t, uint32_t);
QueuePending fable2_ui_render_queue_release(uint8_t*, uint32_t, uint64_t);
}

struct ModuleCall : fable2::ui::GuestFrame {
  void ReleaseReference() const {
    EnterInline(96, false);
    ctx.r11.u64 = ctx.r3.u64 + 4;
    do {
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.r9.u64 = REX_CHECK_GLOBAL_LOCK();
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.msr = (ctx.r13.u32 & 0x8020) | (ctx.msr & ~0x8020);
      REX_ENTER_GLOBAL_LOCK();
      const auto changed = fable2_ui_render_queue_release(base, ctx.r11.u32, uint64_t(-1));
      ctx.reserved.u32 = changed.expected;
      ctx.r10.u64 = changed.remaining;
      ctx.cr0.lt = false;
      ctx.cr0.gt = false;
      ctx.cr0.eq = changed.stored;
      ctx.cr0.so = ctx.xer.so;
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.msr = (ctx.r9.u32 & 0x8020) | (ctx.msr & ~0x8020);
      REX_LEAVE_GLOBAL_LOCK();
    } while (!ctx.cr0.eq);
    ctx.r31.u64 = ctx.r10.u64;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 20);
        ctx.r11.u64 = method.table;
        ctx.r4.u64 = 1;
        ctx.r10.u64 = method.method;
        ctx.ctr.u64 = ctx.r10.u64;
        ctx.lr = 0x82BFB608;
        REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      }
    }
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void Destroy() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kModuleTypes;
    ctx.r3.u64 = ctx.r31.u64 + 16;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r10.s64 = fable2_ui_begin_module_destruction(base, ctx.r31.u32);
    Call(NoOp_Stub_829CE870, 0x82BFB760);
    ctx.r9.s64 = kModuleTypes;
    const auto finish = fable2_ui_finish_module_destruction(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r8.u64 = finish.free;
    ctx.r7.s64 = finish.table;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (!ctx.cr6.eq) {
      Call(Free_Thunk_824FE010, 0x82BFB780);
      ctx.r3.u64 = ctx.r31.u64;
    }
    LeaveInline(112, true);
  }

  void InitializeTree() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = 20;
    Call(Allocate_Thunk_8217DD10, 0x82BFBD94);
    ctx.r11.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.xer.ca = ctx.r3.u32 > UINT32_MAX - 8;
    ctx.cr0.compare<int32_t>(static_cast<int32_t>(ctx.r3.u32 + 8), 0, ctx.xer);
    const auto tree = fable2_ui_initialize_module_tree(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = tree.last;
    ctx.r9.u64 = tree.first;
    ctx.r8.u64 = tree.parent;
    LeaveInline(96, false);
  }

  void AdvanceCounter(uint32_t offset, PPCFunc* enqueue, uint32_t resume) const {
    EnterInline(96, false);
    ctx.r31.s64 = kModuleDescriptors;
    ctx.r3.u64 = fable2_ui_module_counter(base, offset);
    Call(enqueue, resume);
    const auto counter = fable2_ui_advance_module_counter(base, offset);
    ctx.r3.u64 = counter.previous;
    ctx.r11.u64 = counter.next;
    LeaveInline(96, false);
  }

  void Forward(PPCFunc* callback, CallbackArgs args) const {
    switch (args) {
      case CallbackArgs::Unchanged: break;
      case CallbackArgs::First:
        ctx.r3.u64 = ctx.r4.u64;
        break;
      case CallbackArgs::Second:
        ctx.r4.u64 = ctx.r5.u64;
        break;
      case CallbackArgs::FirstAndSecond:
        ctx.r3.u64 = ctx.r4.u64;
        ctx.r4.u64 = ctx.r5.u64;
        break;
      case CallbackArgs::FirstAndThird:
        ctx.r5.u64 = ctx.r6.u64;
        ctx.r3.u64 = ctx.r4.u64;
        break;
    }
    callback(ctx, base);
  }

  void RunPendingStep(PendingStage step, uint32_t address, bool& remember) const {
    switch (step) {
      case PendingStage::StoreReference:
        ctx.r3.s64 = static_cast<int32_t>(address);
        Call(Construct16Byte_82275368, 0x82BFCAE0);
        break;
      case PendingStage::QueueReference:
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BFE700, 0x82BFCAE8);
        break;
      case PendingStage::ReadText:
        ctx.r29.s64 = static_cast<int32_t>(address);
        ctx.r4.u64 = ctx.r29.u64;
        Call(CopyAssign_RefCounted_821F0108, 0x82BFCB28);
        break;
      case PendingStage::QueueText:
        ctx.r3.u64 = ctx.r30.u64;
        Call(sub_82BFE7C0, 0x82BFCB30);
        break;
      case PendingStage::CheckRememberText:
        ctx.r11.u64 = ctx.r28.u8;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        remember = !ctx.cr6.eq;
        break;
      case PendingStage::RememberText:
        ctx.r3.u64 = ctx.r29.u64;
        ctx.r4.u64 = ctx.r30.u64;
        Call(Construct16Byte_82275368, 0x82BFCB48);
        break;
    }
  }

  void UpdatePending(bool text) const {
    struct Invocation { const ModuleCall& call; std::exception_ptr failure; } invocation{*this, {}};
    fable2_ui_update_module_pending(text, &invocation, [](void* opaque, PendingStage step,
                                                         uint32_t address, bool* remember) {
      auto& invocation = *static_cast<Invocation*>(opaque);
      try {
        invocation.call.RunPendingStep(step, address, *remember);
        return true;
      } catch (...) {
        invocation.failure = std::current_exception();
        return false;
      }
    });
    if (invocation.failure) std::rethrow_exception(invocation.failure);
  }

  void PendingReference() const {
    EnterInline(96, false);
    ctx.r11.s64 = kModuleState;
    ctx.r31.u64 = ctx.r4.u64;
    UpdatePending(false);
    LeaveInline(96, false);
  }

  void PendingText() const {
    Enter(__savegprlr_28, 0x82BFCB08, 128);
    ctx.r11.s64 = kModuleState;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r6.u64;
    UpdatePending(true);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_28, 128);
  }

  void ConstructWidget(PPCFunc* constructor, uint32_t resume) const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    Call(constructor, resume);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)       \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                  \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    ModuleCall{{ctx, base}}.operation(__VA_ARGS__);       \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiModuleCallbacks.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
