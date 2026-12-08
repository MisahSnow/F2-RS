#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <exception>

#define UI_ENTRY(address, symbol, work, frame, resume, size) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptVector.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_22);
DECLARE_REX_FUNC(__restgprlr_22);
DECLARE_REX_FUNC(__savegprlr_19);
DECLARE_REX_FUNC(__restgprlr_19);
DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(CheckedCopy_82CA3808);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(sub_822F1F00);
DECLARE_REX_FUNC(sub_822F1EC0);
DECLARE_REX_FUNC(sub_826C3FA8);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(ValidateAndCopy_82BFA510);
DECLARE_REX_FUNC(CriticalSection_EnterOrTry_82200688);
DECLARE_REX_FUNC(ProcessAndLeaveCritical_821C3628);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(sub_82A1FF90);
DECLARE_REX_FUNC(sub_8219A9B0);
DECLARE_REX_FUNC(sub_82BF8FE8);
DECLARE_REX_FUNC(sub_82BFB7A0);
DECLARE_REX_FUNC(sub_82BFB8B8);
DECLARE_REX_FUNC(sub_82227E88);
DECLARE_REX_FUNC(sub_82228300);
DECLARE_REX_FUNC(InitializeCriticalSection_82B38560);
DECLARE_REX_FUNC(SetString_822F2020);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess435_82C87538);
DECLARE_REX_FUNC(GrowAndZeroBuffer_82BC55B8);
DECLARE_REX_FUNC(sub_82BFA2B0);
DECLARE_REX_FUNC(sub_822BDB70);
DECLARE_REX_FUNC(sub_82231D00);

namespace {

enum class VectorWork : uint8_t {
  AllocateWords, AllocateContexts, CopyForward, CopyBackward, FillContexts, MoveWords,
  InsertContexts, InsertContextAtCursor, AppendContext,
  InsertWords, InsertWordAtCursor, AppendWord, DestroyStringPair,
  DestroyRegistry, ResetRegistry, FindRegistryEntry, RemoveRegistryEntry,
  TestRegistryEntry, SetRegistryEntry,
  SendAttachedResource, SendAttachedResourceHandle, RunScriptBuffer, ReturnTrue,
  UpdateAttachmentContext, SetResourceLabel, ReplaceOwnedText, ReturnFalse,
  InstallDefaultAttachment, DispatchAttachmentEvent, SelectAttachment, CaptureEventLocation,
  ReadScriptAttachment, DispatchScriptEvent, DispatchCurrentScriptEvent, EmptyEvent,
  ForwardInterfaceSlot3, ForwardInterfaceSlot1, OpenScriptService, CloseScriptService,
  GetScriptServiceKey, IsInterfaceReady, DropInterface, DestroyInterfaceHolder, ReplaceInterface,
  SendInterfaceValue, SendInterfaceText, ReadInterfaceProperty, CreateInterfaceHolder,
  CopyInterfaceText, QueryScriptInterface,
  WaitForScriptCommands, DrainScriptCommands, SendScriptLocation, RequestLuaLocation,
  ExecuteLuaValue, ExecuteLuaText, WaitForCurrentScriptCommands, SendCurrentScriptLocation,
  CreateCommandState, RequestScriptFrame, PrepareAndWaitForCommands, FormatScriptDiagnostic,
  ReportScriptCapacity, ParseScriptCommand,
};

enum class Service : uint8_t {
  AllocateStorage, ReportOverflow, CopyMemory, MoveMemory, RejectCapacity, AllocateContexts,
  CopyForward, CopyBackward, FillContexts, FreeStorage, InsertContexts, InsertContextAtCursor, AllocateWords, InsertWords,
  InsertWordAtCursor, EnterLock, LeaveLock, DestroyLock, MoveWordRange,
  FindRegistryEntry, DestroyStringPair, WriteString, PrepareStringRange, CompareString,
  AppendWord, LoadScriptBuffer, RunLoadedBuffer, ReplaceOwnedText, SetResourceLabel,
  PrepareEventDispatch, AttachResource,
  CreateTraceAttachment, CreateScopeAttachment, ScriptStackTop, ScriptValueType, ScriptIsString,
  ScriptTopString, FetchScriptService, ResolveScriptKey, IsInterfaceReady, DropInterface,
  ConstructText, AssignText, GetText, DestroyText, InitializeInterfaceLock, InitOutputString,
  CopyOutputString, DestroyOutputString,
  PrepareCommandSource, EnterCommandWait, DelayCommandWait, ReadInterfaceProperty,
  CopyInterfaceText, ConstructCommandBuffer, DecodeCommandBuffer, ParseScriptCommand,
  DestroyCommandBuffer, ResetScriptRegistry, SelectScriptAttachment, InitLocationMessage,
  SetLocationMessageType, WriteLocationField, WriteLocationHandle, SubmitLocation,
  WaitForScriptCommands, DropLocationMessage, ReadLuaFrame, ReadLuaStackField, DrainScriptCommands,
  ResolveLuaField, ParseLuaValue, SetLuaTop, SetupCurrentCommandWait, RegisterLuaKey,
  RunLuaText, InitializeScriptOwner, CreateInterfaceHolder, OpenScriptService,
  PushLuaBinding, PublishLuaBinding, CloseLuaBinding, CommitLuaBinding, ReadLuaThread, ReadLuaNumber,
  SendScriptLocation, FormatDiagnosticText, CreateCapacityReport, PublishCapacityReport, CloseCapacityReport,
  HashCommand, CreateCommandKey, ValidateCommandLocation, DispatchCommandLocation, EnableCommandLocation,
  DisableCommandLocation, ReadCommandSource, CreateScriptSource, ResolveCommandKey, WriteScriptSource,
  CreateScriptName, CreateSourceRequest, DropScriptName, GetSourceBuffer, GetSourceLength, DeliverSourceRequest,
  CompleteSourceRequest, DropSourceRequest, CompareCommandPrefix, SetCommandRegistryEntry, RemoveCommandRegistryEntry,
  Trap, Indirect, TailIndirect, TailDispatchScriptEvent, TailSendScriptLocation, DisableFloatFlush,
};

enum class SaveFrame { None, Inline, InlinePair, InlineLink, Saved19, Saved22, Saved23, Saved24, Saved25, Saved26, Saved27, Saved28, Saved29 };

struct VectorAbi {
  uint64_t r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
  uint64_t r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31, ctr;
  uint64_t f0, f1;
  uint8_t cr0, cr6;
  bool carry, summary_overflow;
};

using VectorCallback = bool (*)(void*, VectorAbi*, Service, uint32_t);
extern "C" void fable2_ui_script_vector(uint8_t*, VectorWork, uint64_t, VectorAbi*, void*, VectorCallback);

struct VectorCall : fable2::ui::GuestFrame {
  static uint8_t Bits(const auto& condition) {
    return condition.lt | (condition.gt << 1) | (condition.eq << 2) | (condition.so << 3);
  }

  static void RestoreBits(auto& condition, uint8_t bits) {
    condition.lt = (bits & 1) != 0;
    condition.gt = (bits & 2) != 0;
    condition.eq = (bits & 4) != 0;
    condition.so = (bits & 8) != 0;
  }

  VectorAbi Read() const {
    return {ctx.r0.u64, ctx.r3.u64, ctx.r4.u64, ctx.r5.u64, ctx.r6.u64, ctx.r7.u64, ctx.r8.u64,
            ctx.r9.u64, ctx.r10.u64, ctx.r11.u64, ctx.r12.u64, ctx.r19.u64, ctx.r20.u64, ctx.r21.u64,
            ctx.r22.u64, ctx.r23.u64, ctx.r24.u64,
            ctx.r25.u64, ctx.r26.u64, ctx.r27.u64, ctx.r28.u64,
            ctx.r29.u64, ctx.r30.u64, ctx.r31.u64, ctx.ctr.u64, ctx.f0.u64, ctx.f1.u64,
            Bits(ctx.cr0), Bits(ctx.cr6),
            ctx.xer.ca != 0, ctx.xer.so != 0};
  }

  void Write(const VectorAbi& abi) const {
    ctx.r0.u64 = abi.r0;
    ctx.r3.u64 = abi.r3;
    ctx.r4.u64 = abi.r4;
    ctx.r5.u64 = abi.r5;
    ctx.r6.u64 = abi.r6;
    ctx.r7.u64 = abi.r7;
    ctx.r8.u64 = abi.r8;
    ctx.r9.u64 = abi.r9;
    ctx.r10.u64 = abi.r10;
    ctx.r11.u64 = abi.r11;
    ctx.r12.u64 = abi.r12;
    ctx.r19.u64 = abi.r19;
    ctx.r20.u64 = abi.r20;
    ctx.r21.u64 = abi.r21;
    ctx.r22.u64 = abi.r22;
    ctx.r23.u64 = abi.r23;
    ctx.r24.u64 = abi.r24;
    ctx.r25.u64 = abi.r25;
    ctx.r26.u64 = abi.r26;
    ctx.r27.u64 = abi.r27;
    ctx.r28.u64 = abi.r28;
    ctx.r29.u64 = abi.r29;
    ctx.r30.u64 = abi.r30;
    ctx.r31.u64 = abi.r31;
    ctx.ctr.u64 = abi.ctr;
    ctx.f0.u64 = abi.f0;
    ctx.f1.u64 = abi.f1;
    RestoreBits(ctx.cr0, abi.cr0);
    RestoreBits(ctx.cr6, abi.cr6);
    ctx.xer.ca = abi.carry;
    ctx.xer.so = abi.summary_overflow;
  }

  void Invoke(Service service, uint32_t resume) const {
    switch (service) {
      case Service::Trap:
        ppc_trap(ctx, base, resume);
        return;
      case Service::Indirect:
        ctx.lr = resume;
        [[fallthrough]];
      case Service::TailIndirect:
        REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
        return;
      case Service::TailSendScriptLocation:
        sub_82BF86C8(ctx, base);
        return;
      case Service::DisableFloatFlush:
        ctx.fpscr.disableFlushMode();
        return;
      case Service::TailDispatchScriptEvent:
        sub_82BF9D30(ctx, base);
        return;
      default:
        break;
    }
    static constexpr PPCFunc* services[]{
        Allocate_OrDbgBreak_8221F388, sub_822F1F00, MemCpy_SdkRuntime_82CA2C60,
        CheckedCopy_82CA3808, sub_82BF8E78, sub_82BF8DB0, sub_82BFA4B8, sub_82BFA590,
        sub_82BFA5F0, Free_Thunk_824FE010, sub_82BFA9C0, sub_82BFAD40,
        sub_82BFA420, sub_82BFA6D0, sub_82BFAC60,
        CriticalSection_EnterOrTry_82200688, ProcessAndLeaveCritical_821C3628,
        NoOp_Stub_829CE870, ValidateAndCopy_82BFA510, sub_82BF9770, sub_82BFA650,
        WriteRange_AtPos_821A8F68, sub_82371F48, ProcessAndClampGrow_8217CBE8, sub_82BFAE20,
        sub_82A1FF90, sub_8219A9B0, sub_82BF90A0, sub_82BF9040, sub_82A2B908, sub_82BF8FE8,
        sub_82BFB7A0, sub_82BFB8B8, sub_82227E88, sub_82228300, sub_82A1E8F0, sub_8222C428,
        sub_82C700E0, sub_82B4DA88, sub_82BFB0B8, sub_82BFB158, sub_82C87708, sub_82C86F80,
        sub_82C87678, sub_82C878E8, InitializeCriticalSection_82B38560, SetString_822F2020,
        RangeUpdate_8218EA38, ProcessAndFreeAndProcess9_82171810,
        sub_82BF64D0, sub_82BF6240, DelayZero_82CBC6B0, sub_82BFB408, sub_82BFB500,
        ProcessAndProcessAndProcess431_82C86338, sub_82C85F68, UIFont_Initialize,
        ProcessAndProcessAndProcess432_82C86388, sub_82BF96E8, sub_82BF9290, sub_82BF5FA0,
        ProcessAndAllocateAndProcess2_82C86988, sub_82BF8CA0, sub_82BF8D28, sub_82BFB350,
        sub_82BF8468, ProcessAndProcessAndProcess435_82C87538,
        ProcessAndIterateAndProcess_82A2B3C0, sub_8222C428, sub_82BF8580,
        ProcessAndResolveTypedField_8219AB28, sub_82A1FED0, GrowAndZeroBuffer_82BC55B8,
        sub_82BF65D8, ProcessAndHashString_82A1EC08, sub_82BF8970, sub_82BFA2B0, sub_82BFB4B0,
        sub_82BFAF88, sub_8222A5C0, ProcessAndCheckAndProcess6_821E1768,
        ProcessAndProcessAndProcess125_82227BA0, sub_822BDB70, sub_82231D00, sub_82227B18, sub_82BF86C8,
        Thunk_82CA4578, sub_822F1EC0, sub_82CD1408, sub_826C3FA8,
        FNV1Hash_821F3C28, ProcessGlobalStruct_82C823D8, sub_82BF7948, sub_82BF7740, sub_82BF66B0,
        sub_82BF7A38, sub_82C86280, sub_82B4D6D0, LockedTableLookup_82C81E58, sub_82B4D9D0,
        ConstructRefCounted_8222CF18, sub_82B4A1B8, DestructRefCounted_82214F08, GetField4_82A46DE8,
        GetField8_830418A8, sub_82B4A4F8, sub_82B4A7C8, sub_823A5340, StringCompare_82CA3920,
        sub_82BF9F58, sub_82BF9A40,
    };
    Call(services[static_cast<uint8_t>(service)], resume);
  }

  void Run(VectorWork work) const {
    struct Invocation {
      const VectorCall& vector;
      std::exception_ptr error;
    } invocation{*this, {}};
    auto abi = Read();
    fable2_ui_script_vector(base, work, ctx.r1.u64, &abi, &invocation,
        [](void* opaque, VectorAbi* abi, Service service, uint32_t resume) {
          auto& invocation = *static_cast<Invocation*>(opaque);
          invocation.vector.Write(*abi);
          try {
            invocation.vector.Invoke(service, resume);
          } catch (...) {
            invocation.error = std::current_exception();
            return false;
          }
          *abi = invocation.vector.Read();
          return true;
        });
    if (invocation.error) std::rethrow_exception(invocation.error);
    Write(abi);
  }

  void InvokeFrame(VectorWork work, SaveFrame frame, uint32_t resume, uint32_t size) const {
    if (frame == SaveFrame::None) {
      Run(work);
      return;
    }
    if (frame == SaveFrame::InlineLink) {
      ctx.r12.u64 = ctx.lr;
      REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
      Frame(size);
      Run(work);
      ctx.r1.u64 += size;
      ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
      ctx.lr = ctx.r12.u64;
      return;
    }
    const bool inline_pair = frame == SaveFrame::InlinePair;
    if (frame == SaveFrame::Inline || inline_pair) {
      EnterInline(size, inline_pair);
      Run(work);
      LeaveInline(size, inline_pair);
      return;
    }
    static constexpr PPCFunc* save[]{
        __savegprlr_19, __savegprlr_22, __savegprlr_23, __savegprlr_24, __savegprlr_25,
        __savegprlr_26, __savegprlr_27, __savegprlr_28, __savegprlr_29};
    static constexpr PPCFunc* restore[]{
        __restgprlr_19, __restgprlr_22, __restgprlr_23, __restgprlr_24, __restgprlr_25,
        __restgprlr_26, __restgprlr_27, __restgprlr_28, __restgprlr_29};
    const size_t slot = static_cast<size_t>(frame) - static_cast<size_t>(SaveFrame::Saved19);
    Enter(save[slot], resume, size);
    Run(work);
    Leave(restore[slot], size);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, work, frame, resume, size)                     \
  extern "C" REX_FUNC(symbol) {                                                 \
    if (fable2::functrace::enabled()) {                                          \
      __imp__##symbol(ctx, base);                                                \
      return;                                                                   \
    }                                                                           \
    VectorCall{{ctx, base}}.InvokeFrame(VectorWork::work, SaveFrame::frame, resume, size); \
  }
#define UI_CALLEE(symbol, operation)
#include "RustUiScriptVector.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
