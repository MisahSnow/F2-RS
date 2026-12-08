#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <exception>

DECLARE_REX_FUNC(sub_82BA9708);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(sub_82BABE18);
DECLARE_REX_FUNC(sub_82BA9698);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess47_82BAA458);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(sub_82BABAF0);
DECLARE_REX_FUNC(sub_82BAEC90);
DECLARE_REX_FUNC(sub_82BAE460);
DECLARE_REX_FUNC(sub_82BAD7C8);
DECLARE_REX_FUNC(sub_82BAD6D8);
DECLARE_REX_FUNC(sub_82BACF08);
DECLARE_REX_FUNC(sub_82BAA170);

namespace {

enum class CleanupStep : uint8_t {
  CheckChild, DestroyChild, ReleaseChild, ReleaseRecords, DestroyComponent,
  CheckString, ReleaseString, Finish,
};
using CleanupCallback = bool (*)(void*, CleanupStep, uint64_t, uint64_t, uint64_t);

extern "C" void fable2_ui_destroy_indexed_owner(uint8_t*, uint64_t, void*, CleanupCallback);

struct IndexedOwnerCleanup : fable2::ui::GuestFrame {
  struct Invocation {
    const IndexedOwnerCleanup& owner;
    std::exception_ptr error;

    static bool Apply(void* opaque, CleanupStep step, uint64_t a, uint64_t b, uint64_t c) {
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

  void VCall(uint64_t vtable, uint64_t method, uint32_t resume) const {
    ctx.r11.u64 = vtable;
    ctx.r10.u64 = method;
    ctx.ctr.u64 = method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void ReleaseFromPool(uint64_t address, uint64_t size, uint32_t get, uint32_t release) const {
    Call(GetSingleton_82BA8718, get);
    ctx.r4.u64 = address;
    ctx.r5.u64 = size;
    Call(ProcessIndexedRegion_82BA9068, release);
  }

  void Apply(CleanupStep step, uint64_t a, uint64_t b, uint64_t c) const {
    switch (step) {
      case CleanupStep::CheckChild:
        if (b == 0) {
          ctx.r11.s64 = -2113929216;
          ctx.r10.s64 = static_cast<int32_t>(c);
        }
        ctx.r3.u64 = a;
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        break;
      case CleanupStep::DestroyChild:
        ctx.r4.u64 = 0;
        VCall(a, b, c == 0 ? 0x82BA9744 : 0x82BA976C);
        break;
      case CleanupStep::ReleaseChild:
        ctx.r3.u64 = a;
        Call(ProcessAndProcessAndProcess47_82BAA458, b == 0 ? 0x82BA974C : 0x82BA9774);
        break;
      case CleanupStep::ReleaseRecords:
        ctx.r11.s64 = -2112880640;
        ctx.r10.u64 = b;
        ctx.r30.u64 = a;
        ctx.r9.s64 = -2112880640 - 13172;
        ctx.r29.u64 = c;
        ReleaseFromPool(a, c, 0x82BA9790, 0x82BA979C);
        break;
      case CleanupStep::DestroyComponent: {
        struct Component { PPCFunc* function; uint32_t resume; };
        constexpr Component destructors[]{
            {sub_82BABAF0, 0x82BA97B0}, {sub_82BAEC90, 0x82BA97B8},
            {sub_82BAE460, 0x82BA97C0}, {sub_82BAD7C8, 0x82BA97C8},
            {sub_82BAD6D8, 0x82BA97D0}, {sub_82BACF08, 0x82BA97D8},
            {sub_82BABE18, 0x82BA97E0}, {sub_82BAA170, 0x82BA97EC},
            {sub_82BA9698, 0x82BA97F4},
        };
        if (b == 0) {
          ctx.r8.s64 = -2112880640;
          ctx.r7.s64 = static_cast<int32_t>(c);
        }
        if (b == 7) ctx.r4.u64 = 1;
        ctx.r3.u64 = a;
        Call(destructors[b].function, destructors[b].resume);
        break;
      }
      case CleanupStep::CheckString:
        if (b == 0) ctx.r30.u64 = 0;
        ctx.r29.u64 = a;
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
        break;
      case CleanupStep::ReleaseString:
        ctx.r11.u64 = a;
        ctx.r28.u64 = a + 1;
        ReleaseFromPool(ctx.r29.u64, ctx.r28.u64, b == 0 ? 0x82BA9810 : 0x82BA9840,
                        b == 0 ? 0x82BA981C : 0x82BA984C);
        break;
      case CleanupStep::Finish:
        ctx.r11.s64 = -2112880640;
        ctx.r10.s64 = static_cast<int32_t>(a);
        break;
    }
  }

  void Destroy() const {
    Enter(__savegprlr_28, 0x82BA9710, 128);
    ctx.r31.u64 = ctx.r3.u64;
    Invocation invocation{*this, {}};
    fable2_ui_destroy_indexed_owner(base, ctx.r31.u64, &invocation,
                                    Invocation::Apply);
    invocation.Rethrow();
    Leave(__restgprlr_28, 128);
  }

};

}  // namespace

extern "C" REX_FUNC(sub_82BA9708) {
  if (fable2::functrace::enabled()) {
    __imp__sub_82BA9708(ctx, base);
    return;
  }
  IndexedOwnerCleanup{{ctx, base}}.Destroy();
}

#endif
