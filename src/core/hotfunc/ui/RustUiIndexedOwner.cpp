#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <exception>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol) DECLARE_REX_FUNC(symbol);
#include "RustUiIndexedOwner.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(ProcessAndSerializeAndProcess_82BABEE8);
DECLARE_REX_FUNC(sub_82BAC1C8);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);

namespace {

enum class OwnerStep : uint8_t {
  ReleaseRegion,
  AddEntry,
  RemoveEntry,
  ObserveRemoval,
  NotifyAdded,
  NotifyRemoved,
};
using OwnerCallback = bool (*)(void*, OwnerStep, uint64_t, uint64_t, uint64_t);

extern "C" {
void fable2_ui_release_indexed_regions(uint64_t, void*, OwnerCallback);
void fable2_ui_add_indexed_entry(uint8_t*, uint64_t, void*, OwnerCallback);
void fable2_ui_remove_indexed_entry(uint8_t*, uint64_t, uint64_t, void*, OwnerCallback);
}

struct IndexedOwnerCall : fable2::ui::GuestFrame {
  struct Invocation {
    const IndexedOwnerCall& owner;
    std::exception_ptr error;

    static bool Apply(void* opaque, OwnerStep step, uint64_t a, uint64_t b, uint64_t c) {
      auto& invocation = *static_cast<Invocation*>(opaque);
      try {
        invocation.owner.Apply(step, a, b, c);
        return true;
      } catch (...) {
        invocation.error = std::current_exception();
        return false;
      }
    }

    void Rethrow() const {
      if (error) std::rethrow_exception(error);
    }
  };

  void Apply(OwnerStep step, uint64_t a, uint64_t b, uint64_t c) const {
    switch (step) {
      case OwnerStep::ReleaseRegion:
        ctx.r3.u64 = a;
        ctx.r4.u64 = 1;
        Call(ProcessAndIndexedRegion2_823F9A78, 0x82BA96B8 + 12 * static_cast<uint32_t>(b));
        break;
      case OwnerStep::AddEntry:
        ctx.r3.u64 = a;
        Call(ProcessAndSerializeAndProcess_82BABEE8, 0x82BA9894);
        break;
      case OwnerStep::RemoveEntry:
        ctx.r3.u64 = a;
        ctx.r8.u64 = b;
        Call(sub_82BAC1C8, 0x82BA98F8);
        break;
      case OwnerStep::ObserveRemoval:
        ctx.r9.u64 = a;
        ctx.r29.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
        break;
      case OwnerStep::NotifyAdded:
      case OwnerStep::NotifyRemoved: {
        const bool adding = step == OwnerStep::NotifyAdded;
        ctx.r11.u64 = b;
        ctx.r3.u64 = a;
        ctx.r6.u64 = adding;
        ctx.r5.u64 = 128;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r10.u64 = c;
        ctx.ctr.u64 = c;
        ctx.lr = adding ? 0x82BA98B4 : 0x82BA9928;
        REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
        break;
      }
    }
  }

  void ReleaseRegions() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    Invocation invocation{*this, {}};
    fable2_ui_release_indexed_regions(ctx.r31.u64, &invocation, Invocation::Apply);
    invocation.Rethrow();
    LeaveInline(96, false);
  }

  void AddEntry() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Invocation invocation{*this, {}};
    fable2_ui_add_indexed_entry(base, ctx.r31.u64, &invocation, Invocation::Apply);
    invocation.Rethrow();
    LeaveInline(112, true);
  }

  void RemoveEntry() const {
    Enter(__savegprlr_29, 0x82BA98D8, 128);
    ctx.r11.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Invocation invocation{*this, {}};
    fable2_ui_remove_indexed_entry(base, ctx.r31.u64, ctx.r1.u64 + 80, &invocation,
                                   Invocation::Apply);
    invocation.Rethrow();
    ctx.r3.u64 = ctx.r29.u64;
    Leave(__restgprlr_29, 128);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)     \
  extern "C" REX_FUNC(symbol) {                   \
    if (fable2::functrace::enabled()) {            \
      __imp__##symbol(ctx, base);                 \
      return;                                    \
    }                                            \
    IndexedOwnerCall{{ctx, base}}.operation();   \
  }
#define UI_CALLEE(symbol)
#include "RustUiIndexedOwner.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
