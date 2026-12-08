#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <exception>

#define UI_ENTRY(address, symbol, method) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiResourceQueue.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(ProcessAndAllocateAndProcess_82C00150);
DECLARE_REX_FUNC(ProcessAndConstructTreeAndObject_82BFCEF8);
DECLARE_REX_FUNC(ProcessAndCreateEventAndProcess_82BFF460);
DECLARE_REX_FUNC(ProcessAndDestructAndFree_82C002A0);
DECLARE_REX_FUNC(ProcessAndValidateAndProcess3_8273F9D8);
DECLARE_REX_FUNC(StoreField76_Thunk_82BFFFA0);
DECLARE_REX_FUNC(sub_82BFD118);
DECLARE_REX_FUNC(sub_82BFD180);
DECLARE_REX_FUNC(sub_82BFDB10);
DECLARE_REX_FUNC(sub_82BFE1B8);
DECLARE_REX_FUNC(sub_82BFE700);
DECLARE_REX_FUNC(sub_82BFE7C0);

namespace {

constexpr int64_t kUiState = -2093809664;
constexpr int64_t kResourceNames = kUiState + 18928;

enum class QueueStep : uint8_t {
  Begin, CheckOwner, CheckEnd, CheckIterationOwner, CheckNode, FormatName,
  ResolvePath, CheckCapacity, FreeName, CheckStream, CreateContainer, BindContainer,
  LoadContainer, CheckPublishNode, PublishContainer, DestroyContainer,
  CheckStreamForRelease, ReleaseStream, Advance, RefreshEnd, Finish, CheckPending,
  CheckPendingCount, SendPendingReference, SendPendingText, FindRange, CountRange,
  EraseRange, NotifyErase
};

using QueueCallback = bool (*)(void*, QueueStep, uint64_t, uint64_t, uint64_t, uint64_t*);

extern "C" {
void fable2_ui_reload_resource_queue(uint8_t*, uint32_t, void*, QueueCallback);
uint64_t fable2_ui_remove_resource_requests(uint8_t*, uint32_t, uint32_t, void*, QueueCallback);
}

struct ResourceQueueCall : fable2::ui::GuestFrame {
  uint64_t Local(uint32_t offset) const { return ctx.r1.u64 + offset; }

  void Compare(uint32_t value, uint32_t other = 0) const {
    ctx.cr6.compare<uint32_t>(value, other, ctx.xer);
  }

  void LocalCall(PPCFunc* callee, uint32_t offset, uint32_t resume) const {
    ctx.r3.u64 = Local(offset);
    Call(callee, resume);
  }

  void Invoke(uint32_t object, uint32_t slot, uint32_t resume) const {
    const auto target = fable2::ui::fable2_ui_text_widget_method(base, object, slot);
    ctx.r11.u64 = target.table;
    ctx.r10.u64 = target.method;
    ctx.ctr.u64 = target.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void FormatName(uint64_t reference, uint64_t input) const {
    ctx.r11.u64 = reference;
    ctx.r6.u64 = input;
    Compare(ctx.r11.u32);
    ctx.r7.u64 = ctx.r26.u64;
    ctx.r5.u64 = 2049;
    ctx.r4.u64 = Local(160);
    ctx.r3.u64 = 0;
    Call(Trampoline_8217A978, 0x82BFD2F0);
    LocalCall(StrLenUTF16_8217AB30, 160, 0x82BFD2F8);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = Local(160);
    LocalCall(ProcessElementAccess2_8217A6C0, 112, 0x82BFD308);
    LocalCall(ProcessElementAccess3_8217AA20, 112, 0x82BFD310);
  }

  void RunStep(QueueStep step, uint64_t first, uint64_t second, uint64_t third) const {
    switch (step) {
      case QueueStep::Begin:
        ctx.r10.u64 = first;
        ctx.r9.u64 = second;
        ctx.r11.s64 = -2113339392;
        ctx.r24.s64 = ctx.r11.s64 + 63;
        break;
      case QueueStep::CheckOwner:
        ctx.r29.u64 = first;
        Compare(ctx.r29.u32);
        if (!ctx.cr6.eq) {
          Compare(ctx.r29.u32, ctx.r25.u32);
          if (ctx.cr6.eq) break;
        }
        ppc_trap(ctx, base, 22);
        break;
      case QueueStep::CheckEnd:
        ctx.r30.u64 = first;
        Compare(ctx.r30.u32, second);
        break;
      case QueueStep::CheckIterationOwner:
        Compare(first);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        break;
      case QueueStep::CheckNode:
        ctx.r11.u64 = second;
        Compare(first, ctx.r11.u32);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        break;
      case QueueStep::FormatName:
        FormatName(first, second);
        break;
      case QueueStep::ResolvePath:
        ctx.r4.u64 = first;
        ctx.r6.u64 = 1;
        ctx.r5.u64 = Local(112);
        ctx.r3.u64 = Local(80);
        Invoke(ctx.r4.u32, 16, 0x82BFD330);
        break;
      case QueueStep::CheckCapacity:
        ctx.r9.u64 = first;
        Compare(ctx.r9.u32, 8);
        break;
      case QueueStep::FreeName:
        ctx.r3.u64 = first;
        Call(Free_Thunk_824FE010, 0x82BFD344);
        break;
      case QueueStep::CheckStream:
        ctx.r11.u64 = first;
        Compare(ctx.r11.u32);
        break;
      case QueueStep::CreateContainer:
        LocalCall(ProcessAndAllocateAndProcess_82C00150, 96, 0x82BFD364);
        break;
      case QueueStep::BindContainer:
        ctx.r4.u64 = first;
        LocalCall(StoreField76_Thunk_82BFFFA0, 96, 0x82BFD370);
        break;
      case QueueStep::LoadContainer:
        ctx.r5.u64 = 0;
        ctx.r4.u64 = first;
        LocalCall(ProcessAndConstructTreeAndObject_82BFCEF8, 96, 0x82BFD380);
        ctx.r11.u64 = ctx.r3.u8;
        Compare(ctx.r11.u32);
        break;
      case QueueStep::CheckPublishNode:
        ctx.r11.u64 = second;
        Compare(first, ctx.r11.u32);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        break;
      case QueueStep::PublishContainer:
        ctx.r4.u64 = Local(96);
        ctx.r3.u64 = first;
        Call(ProcessAndCreateEventAndProcess_82BFF460, 0x82BFD3A8);
        break;
      case QueueStep::DestroyContainer:
        LocalCall(ProcessAndDestructAndFree_82C002A0, 96, 0x82BFD3B0);
        break;
      case QueueStep::CheckStreamForRelease:
        ctx.r3.u64 = first;
        Compare(ctx.r3.u32);
        break;
      case QueueStep::ReleaseStream:
        ctx.r3.u64 = first;
        Invoke(ctx.r3.u32, 8, 0x82BFD3CC);
        break;
      case QueueStep::Advance:
        LocalCall(ProcessAndValidateAndProcess3_8273F9D8, 88, 0x82BFD3D4);
        break;
      case QueueStep::RefreshEnd:
        ctx.r10.u64 = first;
        break;
      case QueueStep::Finish:
        Call(sub_82BFDB10, 0x82BFD3E0);
        break;
      case QueueStep::CheckPending:
        ctx.r11.u64 = first;
        Compare(ctx.r11.u32);
        break;
      case QueueStep::CheckPendingCount:
        ctx.r10.u64 = first;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
        break;
      case QueueStep::SendPendingReference:
        ctx.r3.u64 = first;
        Call(sub_82BFE700, 0x82BFD404);
        break;
      case QueueStep::SendPendingText:
        ctx.r3.u64 = first;
        Call(sub_82BFE7C0, 0x82BFD428);
        break;
      case QueueStep::FindRange:
        ctx.r5.u64 = Local(188);
        ctx.r4.u64 = ctx.r28.u64;
        LocalCall(sub_82BFD180, 96, 0x82BFD45C);
        break;
      case QueueStep::CountRange:
        ctx.r10.u64 = 0;
        ctx.r5.u64 = Local(88);
        ctx.r6.u64 = third;
        ctx.r30.u64 = second;
        ctx.r29.u64 = first;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r29.u64;
        Call(sub_82BFD118, 0x82BFD480);
        break;
      case QueueStep::EraseRange:
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r6.u64 = second;
        ctx.r5.u64 = first;
        LocalCall(sub_82309298, 88, 0x82BFD494);
        break;
      case QueueStep::NotifyErase:
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BFE1B8, 0x82BFD49C);
        break;
    }
  }

  struct Invocation {
    const ResourceQueueCall& queue;
    std::exception_ptr error;
  };

  static bool Dispatch(void* opaque, QueueStep step, uint64_t first, uint64_t second,
                       uint64_t third, uint64_t* result) {
    auto& invocation = *static_cast<Invocation*>(opaque);
    try {
      invocation.queue.RunStep(step, first, second, third);
      *result = invocation.queue.ctx.r3.u64;
      return true;
    } catch (...) {
      invocation.error = std::current_exception();
      return false;
    }
  }

  void Reload() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_23, 0x82BFD230);
    ctx.r12.u64 = REX_LOAD_U64(ctx.r1.u32 - 4096);
    Frame(4352);
    ctx.r23.s64 = kUiState;
    ctx.r25.s64 = kResourceNames;
    ctx.r28.u64 = 7;
    ctx.r31.u64 = 0;
    ctx.r26.s64 = -1;
    ctx.r27.s64 = -2094202880;
    Invocation invocation{*this, {}};
    fable2_ui_reload_resource_queue(base, ctx.r1.u32, &invocation, Dispatch);
    if (invocation.error) std::rethrow_exception(invocation.error);
    Leave(__restgprlr_23, 4352);
  }

  void Remove() const {
    Enter(__savegprlr_28, 0x82BFD438, 160);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r11.s64 = kUiState;
    ctx.r28.s64 = kResourceNames;
    Invocation invocation{*this, {}};
    const auto result = fable2_ui_remove_resource_requests(base, ctx.r1.u32, ctx.r31.u32,
                                                          &invocation, Dispatch);
    if (invocation.error) std::rethrow_exception(invocation.error);
    ctx.r3.u64 = result;
    Leave(__restgprlr_28, 160);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, method)  \
  extern "C" REX_FUNC(symbol) {            \
    if (fable2::functrace::enabled()) {     \
      __imp__##symbol(ctx, base);           \
      return;                             \
    }                                      \
    ResourceQueueCall{{ctx, base}}.method(); \
  }
#define UI_CALLEE(symbol, operation)
#include "RustUiResourceQueue.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
