#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <exception>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptLifecycle.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(FindChainRoot_82A596F0);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(GrowAndZeroBuffer_82BC55B8);
DECLARE_REX_FUNC(InitializeCriticalSection_82B38560);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(sub_82BFB978);
DECLARE_REX_FUNC(sub_82BFB990);
DECLARE_REX_FUNC(sub_82BFBBC8);
DECLARE_REX_FUNC(sub_82BFBC40);
DECLARE_REX_FUNC(sub_82BFAEC8);

namespace {

constexpr int64_t kState = -2093809664;
constexpr int64_t kDescriptors = -2094202880;
constexpr int64_t kScriptNames = -2113863680;
constexpr int64_t kScriptCallbacks = -2101346304;

enum class ScriptWork : uint8_t {
  Dispatch, Reload, Install, Capture, InstallLoaded, RemoveLoaded, RegisterThread, Construct,
  Attach, ReplaceAttachment,
};

enum class ScriptStep : uint8_t {
  CheckDepth, CheckDispatching, BeginDispatch, CheckCursor, InvokeRegistered, AdvanceCursor,
  EndDispatch, UpdateDepth, EnterScript, LeaveScript, StackTop, CurrentThread, StartInstall,
  InstallBindings, PopValue, LookupInitializer, EvaluateInitializer, FinishInstall,
  AppendInitial, OpenContextTable, ReadValueType, PushIterator, ContinueIteration, AppendThread,
  CaptureThreads, BeginLoadedRange, CheckLoadedCursor, InstallLoadedThread, AdvanceLoadedCursor,
  ReleaseLoadedRange, AddCallback, RemoveCallback, SetThreadKey, MoveThreadValue, BindThread,
  ObserveThreadKey, InitializeThread, InitializeLock, ClearScratch, ClearAttachment, InstallOwnerTable,
  LoadOwnerBootstrap, RunOwnerBootstrap, RestoreStack, PrepareAttachedThread, MoveParentValue,
  RegisterAttachedThread, CheckAttachment, DestroyAttachment,
};
using ScriptCallback = bool (*)(void*, ScriptStep, uint64_t, uint64_t, uint64_t, uint64_t*);

extern "C" {
void fable2_ui_initialize_script_owner(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
void fable2_ui_run_script_work(uint8_t*, ScriptWork, uint32_t, uint32_t, uint64_t, void*, ScriptCallback);
}

struct ScriptCall : fable2::ui::GuestFrame {
  void Compare(uint32_t value, uint32_t other = 0) const {
    ctx.cr6.compare<uint32_t>(value, other, ctx.xer);
  }

  void Invoke(PPCFunc* function, uint32_t resume, uint64_t state) const {
    ctx.r3.u64 = state;
    Call(function, resume);
  }

  void InvokeAt(PPCFunc* function, uint32_t resume, uint64_t state, uint64_t index) const {
    ctx.r4.u64 = index;
    Invoke(function, resume, state);
  }

  void InvokeNoArgs(PPCFunc* function, uint32_t resume, uint64_t state) const {
    ctx.r6.u64 = ctx.r5.u64 = 0;
    InvokeAt(function, resume, state, 0);
  }

  void InvokeIndirect(uint32_t address, uint32_t resume) const {
    ctx.ctr.u64 = address;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void CheckCursor(uint32_t owner, uint32_t node, uint32_t head) const {
    ctx.r11.u64 = owner;
    ctx.r10.u64 = node;
    Compare(owner);
    if (!ctx.cr6.eq) Compare(owner, ctx.r31.u32);
    if (!owner || !ctx.cr6.eq) ppc_trap(ctx, base, 22);
    Compare(node, head);
  }

  uint64_t Apply(ScriptWork work, ScriptStep step, uint64_t a, uint64_t b, uint64_t c) const {
    using enum ScriptStep;
    const bool capture = work == ScriptWork::Capture;
    const bool reload = work == ScriptWork::Reload;
    const bool attach = work == ScriptWork::Attach;
    switch (step) {
      case CheckDepth:
        ctx.r11.u64 = a;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
        break;
      case CheckDispatching:
        ctx.r29.s64 = kState;
        ctx.r11.u64 = a;
        Compare(ctx.r11.u32);
        break;
      case BeginDispatch:
        ctx.r31.s64 = kState + 18900;
        ctx.r30.u64 = a;
        break;
      case CheckCursor:
        this->CheckCursor(a, b, c);
        break;
      case InvokeRegistered:
        Compare(ctx.r11.u32);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        ctx.r11.u64 = a;
        Compare(c, a);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        ctx.r11.u64 = b;
        Compare(b);
        if (b) {
          ctx.r4.u64 = ctx.r27.u64;
          ctx.r3.u64 = ctx.r28.u64;
          InvokeIndirect(b, 0x82BFBA54);
        }
        break;
      case AdvanceCursor:
        Invoke(FindChainRoot_82A596F0, 0x82BFBA5C, ctx.r1.u64 + 80);
        break;
      case EndDispatch:
        ctx.r11.u64 = 0;
        break;
      case UpdateDepth:
        ctx.r11.u64 = a;
        break;
      case EnterScript:
        Call(sub_82BFB978, attach ? 0x82BFA3D0 : work == ScriptWork::Construct ? 0x82BFA2FC : 0x82BFA124);
        break;
      case LeaveScript:
        if (attach) ctx.r11.u64 = 1;
        if (work == ScriptWork::InstallLoaded) ctx.r10.u64 = 1;
        Call(sub_82BFB990, attach ? 0x82BFA408 : work == ScriptWork::Construct ? 0x82BFA3A0 : 0x82BFA1B0);
        break;
      case StackTop:
        if (capture) {
          Invoke(sub_82227E88, 0x82BF9EE8, a);
          ctx.r30.u64 = ctx.r3.u64;
        } else if (reload) {
          Call(sub_82227E88, 0x82BFBAA4);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
        } else {
          Invoke(sub_82227E88, 0x82BFA304, ctx.r29.u64);
          ctx.r28.u64 = ctx.r3.u64;
        }
        break;
      case CurrentThread:
        if (reload) {
          InvokeAt(sub_82231D00, 0x82BFBAB8, ctx.r30.u64, 1);
          Compare(ctx.r3.u32);
        } else if (capture) {
          InvokeAt(sub_82231D00, 0x82BF9F14, a, uint64_t(-1));
        } else {
          InvokeAt(sub_82231D00, 0x82BFA220, ctx.r30.u64, uint64_t(-1));
          ctx.r31.u64 = ctx.r3.u64;
        }
        break;
      case StartInstall:
        InvokeNoArgs(sub_82A2B388, 0x82BFBB38, ctx.r31.u64);
        break;
      case InstallBindings:
        ctx.r11.s64 = ctx.r10.s64 = kScriptNames;
        ctx.r5.s64 = kScriptNames - 24444;
        InvokeAt(sub_82A1F738, 0x82BFBB50, ctx.r31.u64, kScriptNames - 24464);
        break;
      case PopValue:
        if (capture) {
          InvokeAt(GrowAndZeroBuffer_82BC55B8, b ? 0x82BF9F30 : 0x82BF9F50, a, uint64_t(-2));
        } else if (work == ScriptWork::Construct) {
          InvokeAt(GrowAndZeroBuffer_82BC55B8, 0x82BFA354, ctx.r29.u64, uint64_t(-2));
        } else if (work == ScriptWork::RegisterThread) {
          InvokeAt(GrowAndZeroBuffer_82BC55B8, 0x82BFA26C, ctx.r30.u64, uint64_t(-2));
        } else {
          InvokeAt(GrowAndZeroBuffer_82BC55B8, attach ? 0x82BFA3FC : 0x82BFBB5C,
                   attach ? a : ctx.r31.u64, uint64_t(-2));
        }
        break;
      case LookupInitializer:
        ctx.r9.s64 = kScriptNames;
        InvokeAt(sub_82A1FFC8, 0x82BFBB6C, ctx.r31.u64, kScriptNames - 25272);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        break;
      case EvaluateInitializer:
        InvokeNoArgs(sub_8219A9B0, 0x82BFBB88, ctx.r31.u64);
        break;
      case FinishInstall:
        ctx.r11.s64 = kScriptCallbacks;
        ctx.r6.u64 = 0;
        ctx.r5.u64 = 7;
        InvokeAt(sub_82A2B388, reload ? 0x82BFBAD8 : 0x82BFBBA0,
                 reload ? ctx.r30.u64 : ctx.r31.u64, kScriptCallbacks - 18008);
        break;
      case AppendInitial:
        ctx.r11.u64 = a;
        InvokeAt(sub_82BFAEC8, 0x82BF9EB8, ctx.r29.u64, ctx.r1.u64 + 80);
        break;
      case OpenContextTable:
        (capture ? ctx.r10 : ctx.r11).s64 = kScriptNames;
        ctx.r5.s64 = kScriptNames - 27212;
        InvokeAt(ProcessAndHashAndDispatch_82228488, capture ? 0x82BF9ECC : 0x82BFA238,
                 capture ? a : ctx.r30.u64, uint64_t(-10002));
        break;
      case ReadValueType:
        InvokeAt(sub_82228300, 0x82BF9ED8, a, uint64_t(-1));
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 5, ctx.xer);
        break;
      case PushIterator:
        Invoke(sub_82235CC8, 0x82BF9EF4, a);
        break;
      case ContinueIteration:
        InvokeAt(sub_82229060, c ? 0x82BF9F3C : 0x82BF9F00, a, b);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        break;
      case AppendThread:
        InvokeAt(sub_82BFAEC8, 0x82BF9F24, ctx.r29.u64, ctx.r1.u64 + 80);
        break;
      case CaptureThreads:
        ctx.r11.u64 = 0;
        InvokeAt(sub_82BF9E90, 0x82BFA148, ctx.r29.u64, ctx.r1.u64 + 80);
        break;
      case BeginLoadedRange:
        ctx.r31.u64 = a;
        ctx.r11.u64 = b;
        Compare(a, b);
        if (ctx.cr6.gt) {
          ppc_trap(ctx, base, 22);
          ppc_trap(ctx, base, 22);
        }
        ctx.r30.u64 = b;
        break;
      case CheckLoadedCursor:
        Compare(a, b);
        if (!ctx.cr6.eq) {
          Compare(a, c);
          if (!ctx.cr6.lt) ppc_trap(ctx, base, 22);
        }
        break;
      case InstallLoadedThread:
        Invoke(sub_82BFBB00, 0x82BFA180, a);
        break;
      case AdvanceLoadedCursor:
        ctx.r11.u64 = b;
        Compare(a, b);
        if (!ctx.cr6.lt) ppc_trap(ctx, base, 22);
        ctx.r31.u64 = a + 104;
        break;
      case ReleaseLoadedRange:
        ctx.r3.u64 = a;
        Compare(a);
        if (a) Call(Free_Thunk_824FE010, 0x82BFA1C0);
        break;
      case AddCallback:
        (work == ScriptWork::Construct ? ctx.r6 : ctx.r11).s64 = kScriptCallbacks;
        Invoke(sub_82BFBBC8, work == ScriptWork::Construct ? 0x82BFA39C :
                            work == ScriptWork::RegisterThread ? 0x82BFA2A0 : 0x82BFA1A4, a);
        break;
      case RemoveCallback:
        ctx.r11.s64 = kScriptCallbacks;
        Invoke(sub_82BFBC40, 0x82BFA1E8, a);
        ctx.r10.u64 = 0;
        break;
      case SetThreadKey:
        ctx.r29.s64 = kDescriptors;
        InvokeAt(sub_82A1E9E0, 0x82BFA248, ctx.r30.u64, a);
        break;
      case MoveThreadValue:
        InvokeAt(sub_82229318, 0x82BFA254, ctx.r30.u64, uint64_t(-3));
        break;
      case BindThread:
        InvokeAt(sub_822BDB70, 0x82BFA260, ctx.r30.u64, uint64_t(-3));
        break;
      case ObserveThreadKey:
        ctx.r9.s64 = kState;
        ctx.r10.u64 = a;
        ctx.r11.u64 = b;
        ctx.r8.u64 = c;
        Compare(c, 1);
        break;
      case InitializeThread:
        Invoke(sub_82BFBB00, work == ScriptWork::RegisterThread ? 0x82BFA294 : 0x82BFA12C,
               work == ScriptWork::RegisterThread ? ctx.r31.u64 : a);
        break;
      case InitializeLock:
        Invoke(InitializeCriticalSection_82B38560, 0x82BFA2F4, ctx.r31.u64 + 40);
        break;
      case ClearScratch:
        ctx.r11.s64 = kState;
        ctx.r5.u64 = 100;
        InvokeAt(MemSet_SdkRuntime_82CA3190, 0x82BFA324, ctx.r31.u64 + 324, 0);
        break;
      case ClearAttachment:
        InvokeAt(sub_82BF8FE8, 0x82BFA330, ctx.r31.u64, 0);
        break;
      case InstallOwnerTable:
        ctx.r10.s64 = ctx.r9.s64 = kScriptNames;
        ctx.r5.s64 = kScriptNames - 25516;
        InvokeAt(sub_82A1F738, 0x82BFA348, ctx.r29.u64, kScriptNames - 25524);
        break;
      case LoadOwnerBootstrap:
        ctx.r8.s64 = ctx.r7.s64 = kScriptNames;
        ctx.r6.s64 = kScriptNames - 27480;
        ctx.r5.u64 = 1674;
        InvokeAt(sub_82A1FF90, 0x82BFA370, ctx.r29.u64, kScriptNames - 27200);
        break;
      case RunOwnerBootstrap:
        InvokeNoArgs(sub_8219A9B0, 0x82BFA384, ctx.r29.u64);
        break;
      case RestoreStack:
        InvokeAt(GrowAndZeroBuffer_82BC55B8, 0x82BFA390, ctx.r29.u64, a);
        break;
      case PrepareAttachedThread:
        Invoke(sub_82A1EB00, 0x82BFA3D8, ctx.r30.u64);
        break;
      case MoveParentValue:
        ctx.r5.u64 = 1;
        InvokeAt(sub_82265850, 0x82BFA3E8, ctx.r30.u64, a);
        break;
      case RegisterAttachedThread:
        Invoke(sub_82BFA208, 0x82BFA3F0, a);
        break;
      case CheckAttachment:
        ctx.r3.u64 = a;
        Compare(ctx.r3.u32);
        break;
      case DestroyAttachment: {
        const auto method = fable2::ui::fable2_ui_text_widget_method(base, a, 0);
        ctx.r11.u64 = method.table;
        ctx.r10.u64 = method.method;
        ctx.r4.u64 = 1;
        InvokeIndirect(method.method, 0x82BF9024);
        break;
      }
    }
    return ctx.r3.u64;
  }

  void Run(ScriptWork work, uint64_t object, uint64_t argument = 0) const {
    struct Invocation {
      const ScriptCall& script;
      ScriptWork work;
      std::exception_ptr error;
    } invocation{*this, work, {}};
    fable2_ui_run_script_work(base, work, object, ctx.r1.u32, argument, &invocation,
        [](void* opaque, ScriptStep step, uint64_t a, uint64_t b, uint64_t c, uint64_t* output) {
          auto& invocation = *static_cast<Invocation*>(opaque);
          try {
            *output = invocation.script.Apply(invocation.work, step, a, b, c);
            return true;
          } catch (...) {
            invocation.error = std::current_exception();
            return false;
          }
        });
    if (invocation.error) std::rethrow_exception(invocation.error);
  }

  void Dispatch() const {
    Enter(__savegprlr_27, 0x82BFB9B0, 144);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    Run(ScriptWork::Dispatch, ctx.r28.u64);
    Leave(__restgprlr_27, 144);
  }

  void Reload() const {
    EnterInline(112, true);
    ctx.r31.s64 = kState;
    ctx.r30.u64 = ctx.r3.u64;
    Run(ScriptWork::Reload, ctx.r30.u64);
    ctx.r3.u64 = 0;
    LeaveInline(112, true);
  }

  void Install() const {
    EnterInline(112, true);
    ctx.r30.s64 = kState;
    ctx.r31.u64 = ctx.r3.u64;
    Run(ScriptWork::Install, ctx.r31.u64);
    LeaveInline(112, true);
  }

  void Capture() const {
    Enter(__savegprlr_29, 0x82BF9E98, 224);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    Run(ScriptWork::Capture, ctx.r31.u64);
    Leave(__restgprlr_29, 224);
  }

  void InstallLoaded() const {
    Enter(__savegprlr_29, 0x82BFA118, 128);
    ctx.r29.u64 = ctx.r3.u64;
    Run(ScriptWork::InstallLoaded, ctx.r29.u64);
    Leave(__restgprlr_29, 128);
  }

  void RemoveLoaded() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    Run(ScriptWork::RemoveLoaded, ctx.r31.u64);
    LeaveInline(96, false);
  }

  void RegisterThread() const {
    Enter(__savegprlr_29, 0x82BFA210, 112);
    ctx.r30.u64 = ctx.r3.u64;
    Run(ScriptWork::RegisterThread, ctx.r30.u64);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_29, 112);
  }

  void Construct() const {
    Enter(__savegprlr_28, 0x82BFA2B8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    ctx.r29.u64 = ctx.r4.u64;
    fable2_ui_initialize_script_owner(base, ctx.r31.u32, ctx.r29.u32, ctx.r5.u32, ctx.r6.u32);
    Run(ScriptWork::Construct, ctx.r31.u64);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_28, 128);
  }

  void Attach() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Run(ScriptWork::Attach, ctx.r31.u64);
    LeaveInline(112, true);
  }

  void ReplaceAttachment() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Run(ScriptWork::ReplaceAttachment, ctx.r31.u64, ctx.r30.u64);
    LeaveInline(112, true);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)        \
  extern "C" REX_FUNC(symbol) {                     \
    if (fable2::functrace::enabled()) {               \
      __imp__##symbol(ctx, base);                     \
      return;                                        \
    }                                                \
    ScriptCall{{ctx, base}}.operation();             \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiScriptLifecycle.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
