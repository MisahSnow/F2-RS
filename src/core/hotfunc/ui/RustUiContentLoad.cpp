#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiContentLoad.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(Construct104ByteObject_82B48E30);
DECLARE_REX_FUNC(ConstructAndProcessNode_82C02E88);
DECLARE_REX_FUNC(DestructAndWalkTree_82C02F68);
DECLARE_REX_FUNC(ProcessAndProcess_82BFFFB0);
DECLARE_REX_FUNC(ProcessAndQueryAndConstruct_82C033D8);
DECLARE_REX_FUNC(ProcessAndQueryConstructTree_82C02FC8);
DECLARE_REX_FUNC(sub_82BFF768);
DECLARE_REX_FUNC(sub_82C02878);
DECLARE_REX_FUNC(sub_82C02B20);

namespace {

enum class TreeStep : uint8_t { Open, Read, Finish };
enum class LoadStep : uint8_t {
  CheckOutput, ResetOutput, ProbeFormat, OpenSource, CheckSource, CheckFormat,
  OpenTextReader, OpenBinaryReader, ReadTextTree, ReadBinaryTree, CloseTextReader,
  CloseBinaryReader, CreateBuffer, KeepBuffer, CheckTemporary, ReleaseTemporary,
  CheckBuffer, DecodeBuffer, ReleaseFailedBuffer, LoadDecoded, ReleaseDecoded,
  CheckSourceForRelease, ReleaseSourceAfterRead, ReleaseSourceAfterFailure,
  ReleaseSourceAfterDecode, ReleaseUnsupportedSource
};

using TreeCallback = uint8_t (*)(void*, TreeStep);
using LoadCallback = bool (*)(void*, LoadStep, uint64_t, uint64_t*);

extern "C" {
bool fable2_ui_read_tree(void*, TreeCallback);
uint64_t fable2_ui_load_content(uint8_t*, uint32_t, uint32_t, void*, LoadCallback);
}

struct ContentLoader : fable2::ui::GuestFrame {
  struct Invocation {
    const ContentLoader& loader;
    std::exception_ptr error;
  };

  void Compare(uint32_t value) const {
    ctx.cr6.compare<uint32_t>(value, 0, ctx.xer);
  }

  void Invoke(uint32_t object, uint32_t slot, uint32_t resume) const {
    const auto target = fable2::ui::fable2_ui_text_widget_method(base, object, slot);
    ctx.r11.u64 = target.table;
    ctx.r10.u64 = target.method;
    ctx.ctr.u64 = target.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Release(uint64_t object, uint32_t resume) const {
    ctx.r3.u64 = object;
    Invoke(ctx.r3.u32, 8, resume);
  }

  bool RunTreeStep(TreeStep step) const {
    switch (step) {
      case TreeStep::Open:
        Invoke(ctx.r31.u32, 24, 0x82BFCD64);
        ctx.r9.u64 = ctx.r3.u8;
        Compare(ctx.r9.u32);
        break;
      case TreeStep::Read:
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndProcess_82BFFFB0, 0x82BFCD7C);
        ctx.r11.u64 = ctx.r3.u8;
        Compare(ctx.r11.u32);
        break;
      case TreeStep::Finish:
        ctx.r3.u64 = ctx.r31.u64;
        Invoke(ctx.r31.u32, 28, 0x82BFCD9C);
        ctx.r9.u64 = ctx.r3.u8;
        ctx.r11.u64 = 1;
        Compare(ctx.r9.u32);
        break;
    }
    return !ctx.cr6.eq;
  }

  void ReadTree() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    Invocation invocation{*this, {}};
    const bool success = fable2_ui_read_tree(&invocation, [](void* opaque, TreeStep step) -> uint8_t {
      auto& call = *static_cast<Invocation*>(opaque);
      try {
        return call.loader.RunTreeStep(step);
      } catch (...) {
        call.error = std::current_exception();
        return 255;
      }
    });
    if (invocation.error) std::rethrow_exception(invocation.error);
    ctx.r11.u64 = success;
    ctx.r3.u64 = success;
    LeaveInline(112, true);
  }

  void ReadParser(uint32_t resume) const {
    ctx.r11.s64 = -2113863680;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.s64 = ctx.r11.s64 - 24360;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndCallMethods_82BFCD38, resume);
  }

  void CloseParser(uint64_t result, PPCFunc* close, uint32_t resume) const {
    ctx.r31.u64 = result;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(close, resume);
  }

  void RunLoadStep(LoadStep step, uint64_t input) const {
    switch (step) {
      case LoadStep::CheckOutput:
        Compare(input);
        break;
      case LoadStep::ResetOutput:
        ctx.r11.u64 = 0;
        ctx.r10.s64 = -2113929216;
        ctx.r3.u64 = ctx.r29.u64;
        ctx.r4.s64 = ctx.r10.s64 + 3224;
        Call(sub_82BFF768, 0x82BFCF30);
        break;
      case LoadStep::ProbeFormat:
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndQueryConstructTree_82C02FC8, 0x82BFCF38);
        break;
      case LoadStep::OpenSource:
        ctx.r31.u64 = ctx.r3.u64;
        ctx.r6.u64 = 65536;
        ctx.r5.u64 = 0;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(Construct104ByteObject_82B48E30, 0x82BFCF50);
        break;
      case LoadStep::CheckSource:
        ctx.r4.u64 = input;
        Compare(ctx.r4.u32);
        break;
      case LoadStep::CheckFormat:
        ctx.cr6.compare<uint32_t>(input, 1, ctx.xer);
        if (ctx.cr6.gt) ctx.cr6.compare<uint32_t>(input, 3, ctx.xer);
        break;
      case LoadStep::OpenTextReader:
        ctx.r5.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r1.u64 + 96;
        Call(sub_82C02878, 0x82BFD0CC);
        break;
      case LoadStep::OpenBinaryReader:
        ctx.r5.u64 = 1;
        ctx.r3.u64 = ctx.r1.u64 + 96;
        Call(ConstructAndProcessNode_82C02E88, 0x82BFD09C);
        break;
      case LoadStep::ReadTextTree:
        ReadParser(0x82BFD0E0);
        break;
      case LoadStep::ReadBinaryTree:
        ReadParser(0x82BFD0B0);
        break;
      case LoadStep::CloseTextReader:
        CloseParser(input, sub_82C02B20, 0x82BFD0EC);
        break;
      case LoadStep::CloseBinaryReader:
        CloseParser(input, DestructAndWalkTree_82C02F68, 0x82BFD0BC);
        break;
      case LoadStep::CreateBuffer:
        ctx.r3.u64 = ctx.r30.u64;
        Invoke(ctx.r30.u32, 36, 0x82BFCFA4);
        ctx.r5.u64 = ctx.r3.u64;
        ctx.r4.u64 = 0;
        ctx.r3.u64 = ctx.r1.u64 + 84;
        Call(ProcessAndAllocateAndConstruct_82B43C18, 0x82BFCFB4);
        break;
      case LoadStep::KeepBuffer:
        ctx.r9.u64 = ctx.r3.u64;
        ctx.r3.u64 = ctx.r1.u64 + 88;
        ctx.r4.u64 = input;
        Call(SetAndDispatch_82366210, 0x82BFCFC4);
        break;
      case LoadStep::CheckTemporary:
      case LoadStep::CheckSourceForRelease:
        ctx.r3.u64 = input;
        Compare(ctx.r3.u32);
        break;
      case LoadStep::ReleaseTemporary:
        Release(input, 0x82BFCFE0);
        break;
      case LoadStep::CheckBuffer:
        ctx.r31.u64 = input;
        Compare(ctx.r31.u32);
        break;
      case LoadStep::DecodeBuffer:
        ctx.r4.u64 = input;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndQueryAndConstruct_82C033D8, 0x82BFCFF8);
        ctx.r11.u64 = ctx.r3.u8;
        Compare(ctx.r11.u32);
        break;
      case LoadStep::ReleaseFailedBuffer:
        Release(input, 0x82BFD018);
        break;
      case LoadStep::LoadDecoded:
        ctx.r5.u64 = ctx.r29.u64;
        ctx.r4.u64 = input;
        ctx.r3.u64 = ctx.r28.u64;
        Call(ProcessAndConstructTreeAndObject_82BFCEF8, 0x82BFD050);
        break;
      case LoadStep::ReleaseDecoded:
        ctx.r30.u64 = input;
        Release(ctx.r31.u64, 0x82BFD068);
        break;
      case LoadStep::ReleaseSourceAfterRead:
        Release(input, 0x82BFD108);
        break;
      case LoadStep::ReleaseSourceAfterFailure:
        Release(input, 0x82BFD034);
        break;
      case LoadStep::ReleaseSourceAfterDecode:
        Release(input, 0x82BFD084);
        break;
      case LoadStep::ReleaseUnsupportedSource:
        Release(input, 0x82BFCF84);
        break;
    }
  }

  void LoadContent() const {
    Enter(__savegprlr_28, 0x82BFCF00, 176);
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Invocation invocation{*this, {}};
    const auto result = fable2_ui_load_content(
        base, ctx.r1.u32, ctx.r29.u32, &invocation,
        [](void* opaque, LoadStep step, uint64_t input, uint64_t* value) -> bool {
          auto& call = *static_cast<Invocation*>(opaque);
          try {
            call.loader.RunLoadStep(step, input);
            *value = call.loader.ctx.r3.u64;
            return true;
          } catch (...) {
            call.error = std::current_exception();
            return false;
          }
        });
    if (invocation.error) std::rethrow_exception(invocation.error);
    ctx.r3.u64 = result;
    Leave(__restgprlr_28, 176);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...) \
  extern "C" REX_FUNC(symbol) {                    \
    if (fable2::functrace::enabled()) {             \
      __imp__##symbol(ctx, base);                  \
      return;                                      \
    }                                              \
    ContentLoader{{ctx, base}}.operation();        \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiContentLoad.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
