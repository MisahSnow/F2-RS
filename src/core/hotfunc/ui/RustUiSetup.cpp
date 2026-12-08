#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiSetup.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(CopyAssign_RefCounted2_82265160);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(VirtualCall4_8260C130);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);
DECLARE_REX_FUNC(UIText_FrameRenderIter);
DECLARE_REX_FUNC(sub_82BFFB08);
DECLARE_REX_FUNC(sub_82C001B8);
DECLARE_REX_FUNC(sub_82C00210);
DECLARE_REX_FUNC(sub_82C00B10);
DECLARE_REX_FUNC(sub_82C00C28);
DECLARE_REX_FUNC(sub_82C00C90);
DECLARE_REX_FUNC(sub_82C00CB8);
DECLARE_REX_FUNC(sub_82C03DB0);
DECLARE_REX_FUNC(sub_82C03ED0);
DECLARE_REX_FUNC(sub_82C03F30);
DECLARE_REX_FUNC(sub_82C080C0);
DECLARE_REX_FUNC(sub_82C08530);
DECLARE_REX_FUNC(sub_82C08938);
DECLARE_REX_FUNC(sub_82C0AD70);

namespace {

constexpr int64_t kUiState = -2093809664;

enum class NamedValueStep : uint8_t {
  InitializeReference, InitializeValue, CreateName, SetName, ReleaseName
};

enum class StartupStep : uint8_t {
  CheckReady, ValidateConfiguration, CopyConfiguration, StartRenderer,
  AllocateRegistry, ConstructRegistry, RegisterModules, RegisterTextHandlers,
  RefreshText, ReleaseTextHandlers, StartWorkers, StartCommandQueue, StartFonts,
  StartTextManager, StartTextPools, AllocateRenderRequest, ConstructRenderRequest,
  ReserveDescriptors, RegisterRenderRequest, ObserveRenderMode, DrainRenderQueue,
  LoadActiveConfiguration, RenderQueueFrame
};

struct SetupValidation {
  uint32_t first_field, detail;
  uint8_t comparison;
  bool valid;
};

struct CopiedSetup {
  uint32_t tail[8];
  uint8_t final_byte;
};

using NamedValueCallback = bool (*)(void*, NamedValueStep);
using StartupCallback = bool (*)(void*, StartupStep, uint64_t, uint64_t, uint64_t*);

extern "C" {
uint32_t fable2_ui_prepare_index_value(uint8_t*, uint32_t);
void fable2_ui_finish_index_value(uint8_t*, uint32_t, uint32_t);
void fable2_ui_initialize_named_value(void*, NamedValueCallback);
uint32_t fable2_ui_startup_diagnostic();
SetupValidation fable2_ui_validate_setup(uint8_t*, uint32_t);
CopiedSetup fable2_ui_copy_setup(uint8_t*, uint32_t, uint32_t);
bool fable2_ui_start_runtime(uint8_t*, uint64_t, void*, StartupCallback);
bool fable2_ui_start_renderer(uint8_t*, uint32_t, void*, StartupCallback);
void fable2_ui_render_request(uint8_t*, void*, StartupCallback);
}

struct SetupCall : fable2::ui::GuestFrame {
  void ConstructIndex() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r10.u64 = 1;
    ctx.r9.s64 = -2113929216;
    ctx.r4.s64 = ctx.r9.s64 + 3224;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    ctx.r11.u64 = fable2_ui_prepare_index_value(base, ctx.r31.u32);
    Call(Construct16Byte_82275368, 0x82BFC7CC);
    fable2_ui_finish_index_value(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r11.u64 = 0;
    LeaveInline(112, true);
  }

  void NamedStep(NamedValueStep step) const {
    switch (step) {
      case NamedValueStep::InitializeReference:
        ctx.r3.u64 = ctx.r31.u64 + 4;
        Call(AtomicIncrement3_821F7798, 0x82BFC974);
        break;
      case NamedValueStep::InitializeValue:
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess1858_822752B0, 0x82BFC97C);
        break;
      case NamedValueStep::CreateName:
        ctx.r5.s64 = -1;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(ConstructRefCounted_8222CF18, 0x82BFC98C);
        break;
      case NamedValueStep::SetName:
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r4.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndProcessAndProcess2464_822651E0, 0x82BFC998);
        break;
      case NamedValueStep::ReleaseName:
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(DestructRefCounted_82214F08, 0x82BFC9A0);
        break;
    }
  }

  void ConstructName() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    struct Invocation {
      const SetupCall& call;
      std::exception_ptr failure;
    } invocation{*this, {}};
    fable2_ui_initialize_named_value(&invocation, [](void* opaque, NamedValueStep step) {
      auto& call = *static_cast<Invocation*>(opaque);
      try {
        call.call.NamedStep(step);
      } catch (...) {
        call.failure = std::current_exception();
        return false;
      }
      return true;
    });
    if (invocation.failure) std::rethrow_exception(invocation.failure);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void CopyDiagnostic() const {
    ctx.r11.s64 = -2093809664;
    ctx.r3.u64 = ctx.r4.u64;
    ctx.r4.s64 = static_cast<int32_t>(fable2_ui_startup_diagnostic());
    CopyAssign_RefCounted2_82265160(ctx, base);
  }

  void NormalizeConfiguration() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    const auto result = fable2_ui_validate_setup(base, ctx.r3.u32);
    if (result.valid) {
      ctx.r11.u64 = result.detail;
      ctx.cr6.compare<uint32_t>(result.comparison, 0, ctx.xer);
    } else {
      ctx.cr6.compare<int32_t>(result.first_field, 0, ctx.xer);
      ctx.r11.s64 = -2113863680;
      ctx.r10.s64 = -2093809664;
      ctx.r4.s64 = static_cast<int32_t>(result.detail);
      ctx.r3.s64 = static_cast<int32_t>(fable2_ui_startup_diagnostic());
      Call(Construct16Byte_82275368, 0x82BFCC24);
    }
    ctx.r3.u64 = result.valid;
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void CopyConfiguration() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Call(VirtualCall4_8260C130, 0x82BFCCA8);
    const auto copied = fable2_ui_copy_setup(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r11.u64 = copied.tail[4];
    ctx.r10.u64 = copied.tail[5];
    ctx.r9.u64 = copied.tail[6];
    ctx.r8.u64 = copied.tail[7];
    ctx.r7.u64 = copied.final_byte;
    ctx.r6.u64 = copied.tail[0];
    ctx.r5.u64 = copied.tail[1];
    ctx.r4.u64 = copied.tail[2];
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void CompareResult(PPCRegister& scratch) const {
    scratch.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(scratch.u32, 0, ctx.xer);
  }

  void CheckAllocation() const {
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
  }

  void RunStartupStep(StartupStep step, uint64_t first, uint64_t second) const {
    switch (step) {
      case StartupStep::CheckReady:
        ctx.r11.u64 = first;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        break;
      case StartupStep::ValidateConfiguration:
        ctx.r3.u64 = first;
        Call(sub_82BFCBF8, 0x82BFCE6C);
        CompareResult(ctx.r11);
        break;
      case StartupStep::CopyConfiguration:
        ctx.r11.s64 = -2094202880;
        ctx.r4.u64 = first;
        ctx.r3.s64 = static_cast<int32_t>(second);
        Call(sub_82BFCC88, 0x82BFCE88);
        break;
      case StartupStep::StartRenderer:
        ctx.r3.u64 = first;
        Call(sub_82BFDBC8, 0x82BFCE90);
        CompareResult(ctx.r10);
        break;
      case StartupStep::AllocateRegistry:
        ctx.r3.u64 = first;
        Call(Allocate_OrDbgBreak_8221F388, 0x82BFCEA4);
        CheckAllocation();
        break;
      case StartupStep::ConstructRegistry:
        Call(sub_82C001B8, 0x82BFCEB0);
        break;
      case StartupStep::RegisterModules:
        ctx.r3.u64 = first;
        Call(sub_82C00B10, 0x82BFCEC0);
        break;
      case StartupStep::RegisterTextHandlers:
        ctx.r3.u64 = first;
        Call(sub_82C00C28, 0x82BFCEC8);
        break;
      case StartupStep::RefreshText:
        Call(sub_82C00C90, 0x82BFCECC);
        break;
      case StartupStep::ReleaseTextHandlers:
        Call(sub_82C00CB8, 0x82BFCED0);
        break;
      case StartupStep::StartWorkers:
        ctx.r4.u64 = second;
        ctx.r3.u64 = first;
        Call(sub_82C080C0, 0x82BFDC0C);
        CompareResult(ctx.r11);
        break;
      case StartupStep::StartCommandQueue:
        Call(sub_82C03F30, 0x82BFDC1C);
        CompareResult(ctx.r11);
        break;
      case StartupStep::StartFonts:
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(NoOp_Stub_829CE870, 0x82BFDC30);
        Call(sub_82BFFB08, 0x82BFDC34);
        CompareResult(ctx.r11);
        break;
      case StartupStep::StartTextManager:
        Call(sub_82C0AD70, 0x82BFDC44);
        break;
      case StartupStep::StartTextPools:
        Call(sub_82C08938, 0x82BFDC48);
        CompareResult(ctx.r11);
        break;
      case StartupStep::AllocateRenderRequest:
        ctx.r3.u64 = first;
        Call(Allocate_OrDbgBreak_8221F388, 0x82BFDC5C);
        CheckAllocation();
        break;
      case StartupStep::ConstructRenderRequest:
        Call(sub_82C00210, 0x82BFDC68);
        break;
      case StartupStep::ReserveDescriptors:
        if (!first) ctx.r10.s64 = kUiState;
        ctx.r11.s64 = kUiState;
        ctx.r3.s64 = kUiState + 18968;
        ctx.r4.u64 = 76;
        ctx.r5.u64 = second;
        Call(sub_82C03DB0, 0x82BFDC94);
        CompareResult(ctx.r10);
        break;
      case StartupStep::RegisterRenderRequest:
        ctx.r10.s64 = -2094202880;
        ctx.r9.s64 = static_cast<int32_t>(first);
        ctx.r11.s64 = static_cast<int32_t>(second);
        ctx.r3.u64 = ctx.r9.u64;
        ctx.r4.u64 = 0;
        Call(sub_82C08530, 0x82BFDCC0);
        break;
      case StartupStep::ObserveRenderMode:
        ctx.r10.u64 = first;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
        break;
      case StartupStep::DrainRenderQueue:
        ctx.r11.s64 = kUiState;
        ctx.r3.s64 = static_cast<int32_t>(first);
        Call(sub_82C03ED0, 0x82BFD818);
        break;
      case StartupStep::LoadActiveConfiguration:
        Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82BFD82C);
        break;
      case StartupStep::RenderQueueFrame:
        ctx.r11.u64 = first;
        ctx.r10.s64 = kUiState;
        ctx.r3.s64 = kUiState + 18968;
        ctx.r4.u64 = second;
        Call(UIText_FrameRenderIter, 0x82BFD840);
        break;
    }
  }

  struct Invocation {
    const SetupCall& setup;
    std::exception_ptr failure;
  };

  static bool ApplyStartupStep(void* opaque, StartupStep step, uint64_t first, uint64_t second,
                               uint64_t* result) {
    auto& invocation = *static_cast<Invocation*>(opaque);
    try {
      invocation.setup.RunStartupStep(step, first, second);
      *result = invocation.setup.ctx.r3.u64;
      return true;
    } catch (...) {
      invocation.failure = std::current_exception();
      return false;
    }
  }

  void StartRuntime() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.s64 = kUiState + 18916;
    Invocation call{*this, {}};
    const bool ready = fable2_ui_start_runtime(base, ctx.r30.u64, &call, ApplyStartupStep);
    if (call.failure) std::rethrow_exception(call.failure);
    if (ready) ctx.r11.u64 = 1;
    ctx.r3.u64 = ready;
    LeaveInline(112, true);
  }

  void StartRenderer() const {
    EnterInline(112, false);
    ctx.r31.s64 = kUiState;
    Invocation call{*this, {}};
    const bool ready = fable2_ui_start_renderer(base, ctx.r3.u32, &call, ApplyStartupStep);
    if (call.failure) std::rethrow_exception(call.failure);
    if (ready) ctx.r11.u64 = 1;
    ctx.r3.u64 = ready;
    LeaveInline(112, false);
  }

  void RenderRequest() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    ctx.r11.s64 = kUiState;
    Invocation call{*this, {}};
    fable2_ui_render_request(base, &call, ApplyStartupStep);
    if (call.failure) std::rethrow_exception(call.failure);
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...) \
  extern "C" REX_FUNC(symbol) {                    \
    if (fable2::functrace::enabled()) {             \
      __imp__##symbol(ctx, base);                  \
      return;                                      \
    }                                              \
    SetupCall{{ctx, base}}.operation();            \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiSetup.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
