#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <array>
#include <atomic>
#include <cstring>
#include <exception>

#define UI_ENTRY(address, symbol, work, frame, resume, size) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, service) DECLARE_REX_FUNC(symbol);
#define UI_IMPORT(symbol, service) REX_EXTERN(__imp__##symbol);
#include "RustUiDisplayDevice.inc"
#undef UI_IMPORT
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__savegprlr_14);
DECLARE_REX_FUNC(__savegprlr_15);
DECLARE_REX_FUNC(__restgprlr_15);
DECLARE_REX_FUNC(__restgprlr_14);
DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__savegprlr_18);
DECLARE_REX_FUNC(__restgprlr_18);
DECLARE_REX_FUNC(__savegprlr_21);
DECLARE_REX_FUNC(__restgprlr_21);
DECLARE_REX_FUNC(__savegprlr_22);
DECLARE_REX_FUNC(__restgprlr_22);
DECLARE_REX_FUNC(__savefpr_26);
DECLARE_REX_FUNC(__restfpr_26);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(__savefpr_19);
DECLARE_REX_FUNC(__restfpr_19);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(StringCompare_82CA3920);
DECLARE_REX_FUNC(StringCopyN_822CD828);
DECLARE_REX_FUNC(GetGlobalField_8221EE38);
DECLARE_REX_FUNC(sub_82BA7230);
DECLARE_REX_FUNC(sub_82BA0748);
DECLARE_REX_FUNC(DelayZero_82CBC6B0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess763_82FFFB40);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1537_822955C0);

namespace {

enum class DisplayWork : uint8_t {
#define UI_ENTRY(address, symbol, work, frame, resume, size) work,
#define UI_CALLEE(symbol, service)
#define UI_IMPORT(symbol, service)
#include "RustUiDisplayDevice.inc"
#undef UI_IMPORT
#undef UI_CALLEE
#undef UI_ENTRY
};

enum class DisplayService : uint8_t {
#define UI_ENTRY(address, symbol, work, frame, resume, size)
#define UI_CALLEE(symbol, service) service,
#define UI_IMPORT(symbol, service) service,
#include "RustUiDisplayDevice.inc"
#undef UI_IMPORT
#undef UI_CALLEE
#undef UI_ENTRY
  ReleaseResourceChain, NotifyDisplayStart, NotifyDisplayStop, ReleaseDeviceBindings,
  CopyMemory, FillMemory, ResolveVideoRectangle, BuildScalerFilters, BuildScalerCommands,
  GenerateFilterCoefficients, PackFilterCoefficients, EvaluateFilterExponential, EvaluateFilterShape,
  BuildFilterKernel, EvaluateWindowedFilter, EvaluateFilterBessel, EvaluateFilterSine,
  CopyDisplayMessage,
  ReportDisplayDiagnostic, RetrainDisplayMemory,
  ReadDisplayTimingLimits, ReadFrameOwner,
  WaitDisplayRegister, ReadIndexedRegister, WriteIndexedRegister, DumpDisplayRegisterTables,
  RunDeviceDiagnostics, ReportDiagnosticRegisters, ReadDisplayCommandMessage, CompareDisplayCommandPrefix,
  InitializeDisplayPacketBuffers, PublishDisplayPacketStatus,
  RefreshDisplayPacketStatus, AdvanceDisplayFramePacket, ComputeDisplayFixedFraction,
  ReadDisplayMeasurement, ScaleDisplayTiming, ConvertDisplayTicks,
  WaitForDisplay, AdvanceDisplayRing, ReleaseDisplayPacketBuffers, QueryDisplayDebugStatus,
  SetDisplayFrameMode, RoundFrameModeCoverage, FinishFrameModePacket,
  AppendAlignedVideoData, AppendVideoDescriptor, AppendDefaultVideoCommands, SubmitDisplayScalerSurface,
  ReadDisplayDebugFallback, InitializeDisplayTransfer,
  Indirect, StoreRegister, Trap, DisableFloatFlush, EnableVectorFlush, DisableVectorFlush,
  StoreRegisterArgument, ForwardDisplayFlush, QueryDisplayTimebase, ExchangeDisplayTransferCursor,
};

enum class SaveFrame {
  None, Inline, InlineLink, InlinePair, InlineFilter, InlineSavedFloat, InlineTiming, InlineMeasurement, SavedKernel,
  Saved14, Saved14FloatPair, Saved14FloatTriple, Saved15, Saved18Float, Saved21FrameMode, Saved22, Saved23, Saved24, Saved25, Saved26,
  Saved27, Saved28, Saved29
};

struct DisplayAbi {
  uint64_t r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13;
  uint64_t r14, r15, r16, r17, r18, r19, r20, r21, r22, r23, r24, r25, r26, r27, r28, r29, r30, r31;
  uint64_t ctr, f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13;
  uint64_t f19, f20, f21, f22, f23, f24, f25, f26, f27, f28, f29, f30, f31;
  uint32_t vectors[14][4], vectors_high[10][4];
  uint32_t window_vector[4];
  uint8_t cr0, cr6;
  bool carry, summary_overflow;
};

using DisplayCallback = bool (*)(void*, DisplayAbi*, DisplayService, uint32_t, uint32_t);
extern "C" void fable2_ui_display_device(
    uint8_t*, DisplayWork, uint64_t, DisplayAbi*, void*, DisplayCallback);

struct DisplayCall : fable2::ui::GuestFrame {
  static uint8_t Bits(const auto& condition) {
    return condition.lt | (condition.gt << 1) | (condition.eq << 2) | (condition.so << 3);
  }

  static void Restore(auto& condition, uint8_t bits) {
    condition.lt = (bits & 1) != 0;
    condition.gt = (bits & 2) != 0;
    condition.eq = (bits & 4) != 0;
    condition.so = (bits & 8) != 0;
  }

  auto LowVectors() const {
    return std::array{ctx.v0.u32, ctx.v1.u32, ctx.v2.u32, ctx.v3.u32, ctx.v4.u32, ctx.v5.u32,
                      ctx.v6.u32, ctx.v7.u32, ctx.v8.u32, ctx.v9.u32, ctx.v10.u32,
                      ctx.v11.u32, ctx.v12.u32, ctx.v13.u32};
  }

  auto HighVectors() const {
    return std::array{ctx.v22.u32, ctx.v23.u32, ctx.v24.u32, ctx.v25.u32, ctx.v26.u32,
                      ctx.v27.u32, ctx.v28.u32, ctx.v29.u32, ctx.v30.u32, ctx.v31.u32};
  }

  DisplayAbi Read() const {
    DisplayAbi state{ctx.r0.u64, ctx.r3.u64, ctx.r4.u64, ctx.r5.u64, ctx.r6.u64, ctx.r7.u64,
            ctx.r8.u64, ctx.r9.u64, ctx.r10.u64, ctx.r11.u64, ctx.r12.u64, ctx.r13.u64,
            ctx.r14.u64, ctx.r15.u64, ctx.r16.u64, ctx.r17.u64, ctx.r18.u64, ctx.r19.u64,
            ctx.r20.u64, ctx.r21.u64, ctx.r22.u64, ctx.r23.u64, ctx.r24.u64, ctx.r25.u64, ctx.r26.u64,
            ctx.r27.u64, ctx.r28.u64, ctx.r29.u64, ctx.r30.u64, ctx.r31.u64,
            ctx.ctr.u64, ctx.f0.u64, ctx.f1.u64, ctx.f2.u64, ctx.f3.u64, ctx.f4.u64, ctx.f5.u64,
            ctx.f6.u64, ctx.f7.u64,
            ctx.f8.u64, ctx.f9.u64, ctx.f10.u64,
            ctx.f11.u64, ctx.f12.u64, ctx.f13.u64, ctx.f19.u64, ctx.f20.u64, ctx.f21.u64,
            ctx.f22.u64, ctx.f23.u64, ctx.f24.u64, ctx.f25.u64, ctx.f26.u64, ctx.f27.u64,
            ctx.f28.u64, ctx.f29.u64, ctx.f30.u64, ctx.f31.u64, {}, {}, {},
            Bits(ctx.cr0), Bits(ctx.cr6),
            ctx.xer.ca != 0, ctx.xer.so != 0};
    const auto registers = LowVectors();
    for (size_t i = 0; i < std::size(registers); ++i) {
      std::memcpy(state.vectors[i], registers[i], sizeof(state.vectors[i]));
    }
    const auto high = HighVectors();
    for (size_t i = 0; i < std::size(high); ++i) {
      std::memcpy(state.vectors_high[i], high[i], sizeof(state.vectors_high[i]));
    }
    std::memcpy(state.window_vector, ctx.v127.u32, sizeof(state.window_vector));
    return state;
  }

  void Write(const DisplayAbi& abi) const {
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
    ctx.r13.u64 = abi.r13;
    ctx.r14.u64 = abi.r14;
    ctx.r15.u64 = abi.r15;
    ctx.r16.u64 = abi.r16;
    ctx.r17.u64 = abi.r17;
    ctx.r18.u64 = abi.r18;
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
    ctx.f2.u64 = abi.f2;
    ctx.f3.u64 = abi.f3;
    ctx.f4.u64 = abi.f4;
    ctx.f5.u64 = abi.f5;
    ctx.f6.u64 = abi.f6;
    ctx.f7.u64 = abi.f7;
    ctx.f8.u64 = abi.f8;
    ctx.f9.u64 = abi.f9;
    ctx.f10.u64 = abi.f10;
    ctx.f11.u64 = abi.f11;
    ctx.f12.u64 = abi.f12;
    ctx.f13.u64 = abi.f13;
    ctx.f19.u64 = abi.f19;
    ctx.f20.u64 = abi.f20;
    ctx.f21.u64 = abi.f21;
    ctx.f22.u64 = abi.f22;
    ctx.f23.u64 = abi.f23;
    ctx.f24.u64 = abi.f24;
    ctx.f25.u64 = abi.f25;
    ctx.f26.u64 = abi.f26;
    ctx.f27.u64 = abi.f27;
    ctx.f28.u64 = abi.f28;
    ctx.f29.u64 = abi.f29;
    ctx.f30.u64 = abi.f30;
    ctx.f31.u64 = abi.f31;
    const auto registers = LowVectors();
    for (size_t i = 0; i < std::size(registers); ++i) {
      std::memcpy(registers[i], abi.vectors[i], sizeof(abi.vectors[i]));
    }
    const auto high = HighVectors();
    for (size_t i = 0; i < std::size(high); ++i) {
      std::memcpy(high[i], abi.vectors_high[i], sizeof(abi.vectors_high[i]));
    }
    std::memcpy(ctx.v127.u32, abi.window_vector, sizeof(abi.window_vector));
    Restore(ctx.cr0, abi.cr0);
    Restore(ctx.cr6, abi.cr6);
    ctx.xer.ca = abi.carry;
    ctx.xer.so = abi.summary_overflow;
  }

  void Invoke(DisplayService service, uint32_t resume, uint32_t address) const {
    switch (service) {
      case DisplayService::ExchangeDisplayTransferCursor: {
        auto* cursor = reinterpret_cast<uint32_t*>(REX_RAW_ADDR(ctx.r7.u32));
        do {
          std::atomic_thread_fence(std::memory_order_seq_cst);
          ctx.r8.u64 = REX_CHECK_GLOBAL_LOCK();
          std::atomic_thread_fence(std::memory_order_seq_cst);
          ctx.msr = (ctx.r13.u32 & 0x8020) | (ctx.msr & ~0x8020);
          REX_ENTER_GLOBAL_LOCK();
          ctx.reserved.u32 = *cursor;
          ctx.r9.u64 = __builtin_bswap32(ctx.reserved.u32);
          ctx.cr0.lt = false;
          ctx.cr0.gt = false;
          ctx.cr0.eq = __sync_bool_compare_and_swap(cursor, ctx.reserved.u32,
                                                  __builtin_bswap32(address));
          ctx.cr0.so = ctx.xer.so;
          std::atomic_thread_fence(std::memory_order_seq_cst);
          ctx.msr = (ctx.r8.u32 & 0x8020) | (ctx.msr & ~0x8020);
          REX_LEAVE_GLOBAL_LOCK();
        } while (!ctx.cr0.eq);
        return;
      }
      case DisplayService::QueryDisplayTimebase:
        ctx.r11.u64 = REX_QUERY_TIMEBASE();
        return;
      case DisplayService::Indirect:
        ctx.lr = resume;
        REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
        return;
      case DisplayService::StoreRegister:
        REX_MM_STORE_U32(address, ctx.r10.u32);
        return;
      case DisplayService::StoreRegisterArgument:
        REX_MM_STORE_U32(address, ctx.r4.u32);
        return;
      case DisplayService::ForwardDisplayFlush:
        sub_82B9B970(ctx, base);
        return;
      case DisplayService::Trap:
        ppc_trap(ctx, base, resume);
        return;
      case DisplayService::DisableFloatFlush:
        ctx.fpscr.disableFlushMode();
        return;
      case DisplayService::EnableVectorFlush:
        ctx.fpscr.enableFlushModeUnconditional();
        return;
      case DisplayService::DisableVectorFlush:
        ctx.fpscr.disableFlushModeUnconditional();
        return;
      default:
        break;
    }

    static constexpr PPCFunc* services[]{
#define UI_ENTRY(address, symbol, work, frame, resume, size)
#define UI_CALLEE(symbol, service) symbol,
#define UI_IMPORT(symbol, service) __imp__##symbol,
#include "RustUiDisplayDevice.inc"
#undef UI_IMPORT
#undef UI_CALLEE
#undef UI_ENTRY
      sub_82BA0108, sub_82BA7FC8, sub_82BA80B8, sub_82BA0058,
      MemCpy_SdkRuntime_82CA2C60, MemSet_SdkRuntime_82CA3190,
      sub_82BA4C00, sub_82BA46E0, sub_82BA4D28,
      sub_82BA4438, sub_82BA37B8, sub_82BA34B0, sub_82BA3598,
      sub_82BA3E90, sub_82BA3DA8, sub_82BA3C08, sub_82BA33B8,
      StringCopyN_822CD828,
      sub_82BA0770, ProcessAndProcessAndProcess1256_82BA8630,
      sub_82BA6658, GetGlobalField_8221EE38,
      DelayZero_82CBC6B0, sub_82BA0748, sub_82BA0758, sub_82BA07F0, sub_82BA0B30, sub_82BA0A58,
      sub_82BA10C0, StringCompare_82CA3920,
      sub_82BA8248, ProcessAndProcessAndProcess1262_82BA7BE0,
      sub_82BA7298, sub_82BA7048, sub_82BA7230,
      sub_82BA76E8, sub_82BA71C0, ProcessAndProcessAndProcess763_82FFFB40,
      D3DDevice_WaitGpuAndReadDisplayInfo_82BA2568, sub_82BA2140, sub_82BA1380, sub_82BA21F8,
      sub_82BA6820, ProcessAndProcessAndProcess1537_822955C0, sub_82BA5CE8,
      sub_82BA5018, sub_82BA50F0, sub_82BA52F0, sub_82BA5448, sub_82BA29B8, sub_82BA1490,
    };
    static_assert(std::size(services) == static_cast<size_t>(DisplayService::Indirect));
    Call(services[static_cast<uint8_t>(service)], resume);
  }

  void Run(DisplayWork work) const {
    struct Invocation {
      const DisplayCall& display;
      std::exception_ptr error;
    } invocation{*this, {}};
    auto abi = Read();
    fable2_ui_display_device(base, work, ctx.r1.u64, &abi, &invocation,
        [](void* opaque, DisplayAbi* state, DisplayService service,
           uint32_t resume, uint32_t address) {
          auto& invocation = *static_cast<Invocation*>(opaque);
          invocation.display.Write(*state);
          try {
            invocation.display.Invoke(service, resume, address);
          } catch (...) {
            invocation.error = std::current_exception();
            return false;
          }
          *state = invocation.display.Read();
          return true;
        });
    if (invocation.error) std::rethrow_exception(invocation.error);
    Write(abi);
  }

  void RunFrame(DisplayWork work, SaveFrame frame, uint32_t resume, uint32_t size) const {
    switch (frame) {
      case SaveFrame::None:
        Run(work);
        return;
      case SaveFrame::InlineLink:
        ctx.r12.u64 = ctx.lr;
        REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
        ctx.lr = ctx.r12.u64;
        return;
      case SaveFrame::Inline:
      case SaveFrame::InlinePair: {
        const bool pair = frame == SaveFrame::InlinePair;
        EnterInline(size, pair);
        Run(work);
        LeaveInline(size, pair);
        return;
      }
      case SaveFrame::Saved14FloatPair:
      case SaveFrame::Saved14FloatTriple:
        ctx.r12.u64 = ctx.lr;
        Call(__savegprlr_14, resume);
        ctx.fpscr.disableFlushMode();
        if (frame == SaveFrame::Saved14FloatTriple) REX_STORE_U64(ctx.r1.u32 - 176, ctx.f29.u64);
        REX_STORE_U64(ctx.r1.u32 - 168, ctx.f30.u64);
        REX_STORE_U64(ctx.r1.u32 - 160, ctx.f31.u64);
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.fpscr.disableFlushMode();
        if (frame == SaveFrame::Saved14FloatTriple) ctx.f29.u64 = REX_LOAD_U64(ctx.r1.u32 - 176);
        ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 - 168);
        ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 160);
        __restgprlr_14(ctx, base);
        return;
      case SaveFrame::InlineFilter:
        ctx.r12.u64 = ctx.lr;
        REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
        REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
        ctx.fpscr.disableFlushMode();
        REX_STORE_U64(ctx.r1.u32 - 40, ctx.f29.u64);
        REX_STORE_U64(ctx.r1.u32 - 32, ctx.f30.u64);
        REX_STORE_U64(ctx.r1.u32 - 24, ctx.f31.u64);
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
        ctx.lr = ctx.r12.u64;
        ctx.fpscr.disableFlushMode();
        ctx.f29.u64 = REX_LOAD_U64(ctx.r1.u32 - 40);
        ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 - 32);
        ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
        ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
        return;
      case SaveFrame::InlineSavedFloat:
        ctx.r12.u64 = ctx.lr;
        REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
        ctx.fpscr.disableFlushMode();
        REX_STORE_U64(ctx.r1.u32 - 16, ctx.f31.u64);
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
        ctx.lr = ctx.r12.u64;
        ctx.fpscr.disableFlushMode();
        ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
        return;
      case SaveFrame::InlineTiming:
        ctx.r12.u64 = ctx.lr;
        REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
        REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
        ctx.fpscr.disableFlushMode();
        REX_STORE_U64(ctx.r1.u32 - 24, ctx.f31.u64);
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
        ctx.lr = ctx.r12.u64;
        ctx.fpscr.disableFlushMode();
        ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
        ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
        return;
      case SaveFrame::InlineMeasurement:
        ctx.r12.u64 = ctx.lr;
        REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
        REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
        REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
        ctx.fpscr.disableFlushMode();
        REX_STORE_U64(ctx.r1.u32 - 40, ctx.f30.u64);
        REX_STORE_U64(ctx.r1.u32 - 32, ctx.f31.u64);
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
        ctx.lr = ctx.r12.u64;
        ctx.fpscr.disableFlushMode();
        ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 - 40);
        ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 32);
        ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
        ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
        return;
      case SaveFrame::Saved18Float:
        ctx.r12.u64 = ctx.lr;
        Call(__savegprlr_18, resume);
        ctx.fpscr.disableFlushMode();
        REX_STORE_U64(ctx.r1.u32 - 128, ctx.f31.u64);
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.fpscr.disableFlushMode();
        ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 128);
        __restgprlr_18(ctx, base);
        return;
      case SaveFrame::Saved21FrameMode:
        ctx.r12.u64 = ctx.lr;
        Call(__savegprlr_21, resume);
        ctx.r12.u64 = ctx.r1.u64 - 96;
        Call(__savefpr_26, 0x82BA5CF8);
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.r12.u64 = ctx.r1.u64 - 96;
        Call(__restfpr_26, 0x82BA6248);
        __restgprlr_21(ctx, base);
        return;
      case SaveFrame::Saved14:
        Enter(__savegprlr_14, resume, size);
        Run(work);
        Leave(__restgprlr_14, size);
        return;
      case SaveFrame::Saved22:
        Enter(__savegprlr_22, resume, size);
        Run(work);
        Leave(__restgprlr_22, size);
        return;
      case SaveFrame::Saved15:
        Enter(__savegprlr_15, resume, size);
        Run(work);
        Leave(__restgprlr_15, size);
        return;
      case SaveFrame::SavedKernel: {
        ctx.r12.u64 = ctx.lr;
        Call(__savegprlr_27, resume);
        ctx.r12.u64 = ctx.r1.u64 - 48;
        Call(__savefpr_19, 0x82BA3EA0);
        ctx.r12.s64 = -176;
        const uint32_t vector = (ctx.r1.u32 - 176) & ~15u;
        for (uint32_t word = 0; word < 4; ++word) {
          REX_STORE_U32(vector + 4 * word, ctx.v127.u32[3 - word]);
        }
        Frame(size);
        Run(work);
        ctx.r1.u64 += size;
        ctx.r0.s64 = -176;
        for (uint32_t word = 0; word < 4; ++word) {
          ctx.v127.u32[3 - word] = REX_LOAD_U32(vector + 4 * word);
        }
        ctx.r12.u64 = ctx.r1.u64 - 48;
        Call(__restfpr_19, 0x82BA4430);
        __restgprlr_27(ctx, base);
        return;
      }
      default:
        break;
    }
    static constexpr PPCFunc* save[]{__savegprlr_23, __savegprlr_24, __savegprlr_25, __savegprlr_26,
                                    __savegprlr_27, __savegprlr_28, __savegprlr_29};
    static constexpr PPCFunc* restore[]{__restgprlr_23, __restgprlr_24, __restgprlr_25, __restgprlr_26,
                                       __restgprlr_27, __restgprlr_28, __restgprlr_29};
    const size_t slot = static_cast<size_t>(frame) - static_cast<size_t>(SaveFrame::Saved23);
    Enter(save[slot], resume, size);
    Run(work);
    Leave(restore[slot], size);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, work, frame, resume, size) \
  extern "C" REX_FUNC(symbol) {                              \
    if (fable2::functrace::enabled()) {                       \
      __imp__##symbol(ctx, base);                             \
      return;                                                \
    }                                                        \
    DisplayCall{{ctx, base}}.RunFrame(DisplayWork::work, SaveFrame::frame, resume, size); \
  }
#define UI_CALLEE(symbol, service)
#define UI_IMPORT(symbol, service)
#include "RustUiDisplayDevice.inc"
#undef UI_IMPORT
#undef UI_CALLEE
#undef UI_ENTRY

#endif
