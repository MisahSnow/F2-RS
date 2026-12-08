#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiResourceRequests.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(ConstructString_8217AB58);
DECLARE_REX_FUNC(CopyAssign_RefCounted2_82265160);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(ProcessAndAllocateAndProcess_82C00150);
DECLARE_REX_FUNC(ProcessAndConstructTreeAndObject_82BFCEF8);
DECLARE_REX_FUNC(ProcessAndCreateEventAndProcess_82BFF460);
DECLARE_REX_FUNC(ProcessAndDestructAndFree_82C002A0);
DECLARE_REX_FUNC(ReleaseGlobalRef_821C6868);
DECLARE_REX_FUNC(StoreField76_Thunk_82BFFFA0);

namespace {

constexpr int64_t kUiState = -2093809664;
constexpr int64_t kNames = -2113863680;
constexpr int64_t kActiveConfigurationBase = -2094202880;

enum class RequestStep : uint8_t {
  CheckStreamReady, CheckPathReady, ReportStreamUnavailable, ReportPathUnavailable,
  ClearStreamDiagnostic, ClearPathDiagnostic, CheckStream, ReportMissingStream,
  CreateContainer, BindContainer, LoadContainer, DestroyFailedContainer, InternName,
  CreateNameReference, LookupNameSlot, AssignNameSlot, ReleaseNameReference,
  ReleaseInternedName, PublishContainer, DestroyPublishedContainer, BuildPath, ResolvePath,
  OpenFile, CheckFile, RetainFile, CheckTemporary, ReleaseFileWrapper, ReleasePathWrapper,
  CheckWideStorage, FreePath, BuildDisplayName, LoadNamedStream, CheckDisplayNameStorage,
  FreeDisplayName, CheckRetainedFile, ReleaseRetainedFile, BuildReferenceName,
  ResolveReferenceName, CheckReferenceNameStorage, FreeReferenceName
};

using RequestCallback = bool (*)(void*, RequestStep, uint64_t, uint64_t, uint64_t*);

extern "C" {
uint32_t fable2_ui_startup_diagnostic();
uint64_t fable2_ui_request_resource_stream(uint8_t*, uint32_t, uint32_t, uint64_t,
                                           void*, RequestCallback);
uint64_t fable2_ui_request_resource_path(uint8_t*, uint32_t, void*, RequestCallback);
uint64_t fable2_ui_request_resource_reference(uint8_t*, uint32_t, uint32_t, void*, RequestCallback);
}

struct ResourceRequest : fable2::ui::GuestFrame {
  uint64_t Local(uint32_t offset) const { return ctx.r1.u64 + offset; }

  void Compare(uint32_t value) const {
    ctx.cr6.compare<uint32_t>(value, 0, ctx.xer);
  }

  void Invoke(uint32_t object, uint32_t slot, uint32_t resume,
              PPCRegister& table, PPCRegister& method) const {
    const auto target = fable2::ui::fable2_ui_text_widget_method(base, object, slot);
    table.u64 = target.table;
    method.u64 = target.method;
    ctx.ctr.u64 = target.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void FileCall(uint64_t file, uint32_t slot, uint32_t resume) const {
    ctx.r3.u64 = file;
    Invoke(ctx.r3.u32, slot, resume, ctx.r11, ctx.r10);
  }

  void LocalCall(PPCFunc* callee, uint32_t offset, uint32_t resume) const {
    ctx.r3.u64 = Local(offset);
    Call(callee, resume);
  }

  void WideCapacity(uint64_t capacity) const {
    ctx.r11.u64 = capacity;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 8, ctx.xer);
  }

  void Diagnostic(uint32_t resume, int64_t message) const {
    ctx.r4.s64 = message;
    Call(Construct16Byte_82275368, resume);
  }

  void StreamStep(RequestStep step, uint64_t first, uint64_t second) const {
    switch (step) {
      case RequestStep::CheckStreamReady:
        ctx.r11.u64 = first;
        Compare(first);
        break;
      case RequestStep::ReportStreamUnavailable:
        ctx.r11.s64 = kNames;
        ctx.r10.s64 = kUiState;
        ctx.r3.s64 = static_cast<int32_t>(fable2_ui_startup_diagnostic());
        Diagnostic(0x82BFD4E4, kNames - 24420);
        break;
      case RequestStep::ClearStreamDiagnostic:
        ctx.r11.s64 = kUiState;
        ctx.r10.s64 = -2113929216;
        ctx.r29.s64 = static_cast<int32_t>(fable2_ui_startup_diagnostic());
        ctx.r3.u64 = ctx.r29.u64;
        Diagnostic(0x82BFD508, ctx.r10.s64 + 3224);
        break;
      case RequestStep::CheckStream:
        Compare(first);
        break;
      case RequestStep::ReportMissingStream:
        ctx.r11.s64 = kNames;
        ctx.r3.u64 = ctx.r29.u64;
        Diagnostic(0x82BFD520, kNames - 24348);
        break;
      case RequestStep::CreateContainer:
        LocalCall(ProcessAndAllocateAndProcess_82C00150, 88, 0x82BFD534);
        break;
      case RequestStep::BindContainer:
        ctx.r4.u64 = first;
        LocalCall(StoreField76_Thunk_82BFFFA0, 88, 0x82BFD540);
        break;
      case RequestStep::LoadContainer:
        ctx.r5.u64 = 0;
        ctx.r4.u64 = ctx.r31.u64;
        LocalCall(ProcessAndConstructTreeAndObject_82BFCEF8, 88, 0x82BFD550);
        ctx.r11.u64 = ctx.r3.u8;
        Compare(ctx.r11.u32);
        break;
      case RequestStep::DestroyFailedContainer:
        LocalCall(ProcessAndDestructAndFree_82C002A0, 88, 0x82BFD564);
        break;
      case RequestStep::InternName:
        WideCapacity(first);
        ctx.r4.u64 = second;
        LocalCall(ProcessAndIncrementCounter_822D6B40, 84, 0x82BFD590);
        break;
      case RequestStep::CreateNameReference:
        ctx.r4.u64 = first;
        LocalCall(ProcessAndClearAndProcess_82B398A8, 80, 0x82BFD59C);
        break;
      case RequestStep::LookupNameSlot:
        ctx.r11.s64 = kUiState;
        ctx.r31.s64 = kActiveConfigurationBase;
        ctx.r10.s64 = static_cast<int32_t>(first);
        ctx.r30.u64 = ctx.r3.u64;
        ctx.r4.s64 = static_cast<int32_t>(second);
        ctx.r3.u64 = ctx.r10.u64;
        Call(ProcessAndSearchAndProcess_82343900, 0x82BFD5B8);
        break;
      case RequestStep::AssignNameSlot:
        ctx.r3.u64 = first;
        ctx.r4.u64 = second;
        Call(CopyAssign_RefCounted2_82265160, 0x82BFD5C0);
        break;
      case RequestStep::ReleaseNameReference:
        LocalCall(DestructRefCounted_82214F08, 80, 0x82BFD5C8);
        break;
      case RequestStep::ReleaseInternedName:
        LocalCall(ReleaseGlobalRef_821C6868, 84, 0x82BFD5D0);
        break;
      case RequestStep::PublishContainer:
        ctx.r4.u64 = Local(88);
        ctx.r3.u64 = first;
        Call(ProcessAndCreateEventAndProcess_82BFF460, 0x82BFD5DC);
        break;
      case RequestStep::DestroyPublishedContainer:
        ctx.r30.u64 = first;
        ctx.r11.u64 = second;
        LocalCall(ProcessAndDestructAndFree_82C002A0, 88, 0x82BFD5F4);
        break;
      default:
        PathStep(step, first, second);
        break;
    }
  }

  void PathStep(RequestStep step, uint64_t first, uint64_t second) const {
    switch (step) {
      case RequestStep::CheckPathReady:
        ctx.r10.u64 = first;
        Compare(first);
        ctx.r10.s64 = kUiState;
        ctx.r3.s64 = static_cast<int32_t>(fable2_ui_startup_diagnostic());
        break;
      case RequestStep::ReportPathUnavailable:
        ctx.r11.s64 = kNames;
        Diagnostic(0x82BFD638, kNames - 24420);
        break;
      case RequestStep::ClearPathDiagnostic:
        ctx.r11.s64 = -2113929216;
        Diagnostic(0x82BFD650, ctx.r11.s64 + 3224);
        break;
      case RequestStep::BuildPath:
        ctx.r4.u64 = ctx.r28.u64;
        LocalCall(ConstructString_8217AB58, 96, 0x82BFD65C);
        break;
      case RequestStep::ResolvePath:
        ctx.r9.s64 = kActiveConfigurationBase;
        ctx.r6.u64 = 1;
        ctx.r5.u64 = Local(96);
        ctx.r3.u64 = Local(84);
        ctx.r4.u64 = first;
        Invoke(ctx.r4.u32, 16, 0x82BFD680, ctx.r8, ctx.r7);
        break;
      case RequestStep::OpenFile:
        ctx.r6.u64 = first;
        ctx.r5.u64 = 1;
        ctx.r4.u64 = second;
        LocalCall(ConstructAndAllocate_82B43B08, 80, 0x82BFD694);
        break;
      case RequestStep::CheckFile:
        ctx.r30.u64 = first;
        Compare(first);
        break;
      case RequestStep::RetainFile:
        FileCall(first, 4, 0x82BFD6B4);
        break;
      case RequestStep::CheckTemporary:
        ctx.r3.u64 = first;
        Compare(first);
        break;
      case RequestStep::ReleaseFileWrapper:
        FileCall(first, 8, 0x82BFD6D0);
        break;
      case RequestStep::ReleasePathWrapper:
        FileCall(first, 8, 0x82BFD6EC);
        break;
      case RequestStep::CheckWideStorage:
        WideCapacity(first);
        break;
      case RequestStep::FreePath:
        ctx.r3.u64 = first;
        Call(Free_Thunk_824FE010, 0x82BFD700);
        break;
      case RequestStep::BuildDisplayName:
        ctx.r31.u64 = 0;
        ctx.r29.u64 = 7;
        ctx.r4.u64 = ctx.r28.u64;
        LocalCall(ConstructString_8217AB58, 144, 0x82BFD720);
        break;
      case RequestStep::LoadNamedStream:
        ctx.r5.u64 = Local(144);
        ctx.r4.u64 = first;
        ctx.r3.u64 = ctx.r27.u64;
        Call(ProcessAndConstructWithFlag_82BFD4A8, 0x82BFD730);
        break;
      case RequestStep::CheckDisplayNameStorage:
        WideCapacity(first);
        ctx.r28.u64 = second;
        break;
      case RequestStep::FreeDisplayName:
        ctx.r3.u64 = first;
        Call(Free_Thunk_824FE010, 0x82BFD748);
        break;
      case RequestStep::CheckRetainedFile:
        Compare(first);
        break;
      case RequestStep::ReleaseRetainedFile:
        FileCall(first, 8, 0x82BFD770);
        break;
      case RequestStep::BuildReferenceName:
        ctx.r11.u64 = first;
        Compare(first);
        if (ctx.cr6.eq) ctx.r11.s64 = -2113339392;
        ctx.r4.u64 = second;
        LocalCall(ConstructString_8217AB58, 80, 0x82BFD7B4);
        break;
      case RequestStep::ResolveReferenceName:
        LocalCall(Trampoline2_822C88A8, 80, 0x82BFD7BC);
        break;
      case RequestStep::CheckReferenceNameStorage:
        WideCapacity(first);
        ctx.r31.u64 = second;
        break;
      case RequestStep::FreeReferenceName:
        ctx.r3.u64 = first;
        Call(Free_Thunk_824FE010, 0x82BFD7D4);
        break;
      default:
        std::terminate();
    }
  }

  struct Invocation {
    const ResourceRequest& request;
    std::exception_ptr error;
  };

  static bool Dispatch(void* opaque, RequestStep step, uint64_t first, uint64_t second,
                       uint64_t* value) {
    auto& invocation = *static_cast<Invocation*>(opaque);
    try {
      invocation.request.StreamStep(step, first, second);
      *value = invocation.request.ctx.r3.u64;
      return true;
    } catch (...) {
      invocation.error = std::current_exception();
      return false;
    }
  }

  void RequestStream() const {
    Enter(__savegprlr_28, 0x82BFD4B0, 144);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.s64 = kUiState + 18916;
    ctx.r28.u64 = ctx.r5.u64;
    Invocation invocation{*this, {}};
    const auto result = fable2_ui_request_resource_stream(
        base, ctx.r1.u32, ctx.r31.u32, ctx.r28.u64, &invocation, Dispatch);
    if (invocation.error) std::rethrow_exception(invocation.error);
    ctx.r3.u64 = result;
    Leave(__restgprlr_28, 144);
  }

  void RequestPath() const {
    Enter(__savegprlr_27, 0x82BFD608, 240);
    ctx.r11.s64 = kUiState;
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    Invocation invocation{*this, {}};
    const auto result = fable2_ui_request_resource_path(base, ctx.r1.u32, &invocation, Dispatch);
    if (invocation.error) std::rethrow_exception(invocation.error);
    ctx.r3.u64 = result;
    Leave(__restgprlr_27, 240);
  }

  void RequestReference() const {
    EnterInline(144, false);
    Invocation invocation{*this, {}};
    const auto result = fable2_ui_request_resource_reference(
        base, ctx.r1.u32, ctx.r3.u32, &invocation, Dispatch);
    if (invocation.error) std::rethrow_exception(invocation.error);
    ctx.r3.u64 = result;
    LeaveInline(144, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...) \
  extern "C" REX_FUNC(symbol) {                    \
    if (fable2::functrace::enabled()) {             \
      __imp__##symbol(ctx, base);                  \
      return;                                      \
    }                                              \
    ResourceRequest{{ctx, base}}.operation();      \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiResourceRequests.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
