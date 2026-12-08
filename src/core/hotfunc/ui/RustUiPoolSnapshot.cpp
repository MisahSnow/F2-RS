#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

DECLARE_REX_FUNC(sub_82BAA9C0);
DECLARE_REX_FUNC(sub_82BAACE8);
DECLARE_REX_FUNC(__savegprlr_14);
DECLARE_REX_FUNC(__restgprlr_14);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(Serialize_82CA3EB8);

namespace {

constexpr int64_t kTextPage = -2112880640;

struct SnapshotMode { uint32_t rows, column, combined, first_total, second_total; };
struct SnapshotClass { uint32_t blocks, available, selected; };
struct ClassSnapshotInput {
  uint32_t output, row, entry, size_class, counters, selection_offset;
  uint32_t measured_offset, available, selected;
};
struct ClassSnapshotState { uint64_t values[9]; };
struct SnapshotRowTotals {
  uint32_t previous_blocks, previous_bytes;
  uint64_t blocks, bytes;
  uint32_t ratio;
};
struct SnapshotTotals { uint32_t bytes, ratio; };

extern "C" {
SnapshotMode fable2_ui_snapshot_mode(uint8_t*, uint32_t, uint32_t, uint8_t, uint8_t);
int64_t fable2_ui_snapshot_start_rows(uint8_t*, uint32_t, uint32_t);
SnapshotClass fable2_ui_snapshot_size_class(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ClassSnapshotState fable2_ui_capture_size_class(uint8_t*, const ClassSnapshotInput*);
SnapshotRowTotals fable2_ui_finish_snapshot_row(uint8_t*, uint32_t, uint32_t, uint64_t, uint64_t);
SnapshotTotals fable2_ui_finish_snapshot(uint8_t*, uint32_t, uint32_t);
}

struct PoolSnapshot : fable2::ui::GuestFrame {
  void Prepare() const {
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r5.u64 = 3884;
    ctx.r4.u64 = 0;
    ctx.r29.u64 = ctx.r3.u64;
    Call(MemSet_SdkRuntime_82CA3190, 0x82BAA9E4);

    const auto mode = fable2_ui_snapshot_mode(base, ctx.r29.u32, ctx.r1.u32, ctx.r31.u8, ctx.r30.u8);
    ctx.r20.u64 = mode.rows;
    ctx.r21.u64 = mode.column;
    ctx.r14.u64 = mode.combined;
    ctx.r9.u64 = mode.combined * 4;
    ctx.r8.s64 = -2092171264 - 7176 + 32;
    ctx.r7.s64 = kTextPage;
    ctx.r10.u64 = 0;
    ctx.r4.u64 = 32;
    ctx.r5.s64 = kTextPage - 14712;
    ctx.r3.u64 = ctx.r29.u64 + 52;
    ctx.r6.u64 = mode.first_total;
    ctx.r11.u64 = mode.second_total;
    Call(Serialize_82CA3EB8, 0x82BAAA4C);
    ctx.r15.s64 = fable2_ui_snapshot_start_rows(base, ctx.r29.u32, ctx.r1.u32);
    ctx.r11.s64 = kTextPage - 14688;
    ctx.r10.s64 = kTextPage - 14696;
    ctx.r16.u64 = ctx.r29.u64 + 796;
    ctx.r30.u64 = ctx.r29.u64 + 104;
  }

  void DescribeClass() const {
    ctx.r6.u64 = ctx.r26.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 96);
    ctx.r4.u64 = 32;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32 - 4);
    ctx.r3.u64 = ctx.r31.u64 - 32;
    Call(Serialize_82CA3EB8, 0x82BAAAFC);

    const ClassSnapshotInput input{
        ctx.r29.u32, ctx.r30.u32, ctx.r31.u32, ctx.r28.u32, ctx.r25.u32, ctx.r19.u32,
        ((ctx.r20.u32 + 4) * 4 + ctx.r21.u32) * 4, ctx.r24.u32, ctx.r27.u32,
    };
    const auto state = fable2_ui_capture_size_class(base, &input);
    ctx.r3.u64 = state.values[0];
    ctx.r4.u64 = state.values[1];
    ctx.r5.u64 = state.values[2];
    ctx.r6.u64 = state.values[3];
    ctx.r7.u64 = state.values[4];
    ctx.r8.u64 = state.values[5];
    ctx.r9.u64 = state.values[6];
    ctx.r10.u64 = state.values[7];
    ctx.r11.u64 = state.values[8];
    ++ctx.r26.u64;
    ctx.cr6.compare<int32_t>(ctx.r26.s32, 12, ctx.xer);
    ctx.r25.u64 += 128;
    ctx.r31.u64 += 52;
    ctx.r28.u64 += 120;
    ctx.r22.u64 += ctx.r11.u64;
    ctx.r23.u64 += ctx.r10.u64;
  }

  void DescribeRow() const {
    ctx.r6.u64 = ctx.r18.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 92);
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r30.u64;
    Call(Serialize_82CA3EB8, 0x82BAAAA8);
    ctx.r11.u64 = (ctx.r20.u32 + 2) * 4;
    ctx.r10.u64 = ctx.r14.u64 + 5;
    ctx.r26.u64 = 0;
    ctx.r9.u64 = ctx.r11.u64 + ctx.r21.u64;
    ctx.r25.u64 = ctx.r18.u64 + 1600;
    ctx.r17.u64 = ctx.r9.u32 * 4;
    ctx.r28.u64 = ctx.r18.u64 + 36;
    ctx.r31.u64 = ctx.r16.u64;
    ctx.r19.u64 = ctx.r10.u32 * 4;
    do {
      const auto component =
          fable2_ui_snapshot_size_class(base, ctx.r28.u32, ctx.r25.u32, ctx.r17.u32, ctx.r19.u32);
      ctx.r8.u64 = component.blocks;
      ctx.r24.u64 = component.available;
      ctx.r27.u64 = component.selected;
      ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
      if (ctx.cr6.eq) break;
      DescribeClass();
    } while (ctx.cr6.lt);

    const auto totals =
        fable2_ui_finish_snapshot_row(base, ctx.r1.u32, ctx.r30.u32, ctx.r23.u64, ctx.r22.u64);
    ctx.r9.u64 = totals.previous_bytes;
    ctx.r8.u64 = totals.blocks;
    ctx.r7.u64 = totals.bytes;
    ctx.cr6.compare<int32_t>(ctx.r22.s32, 0, ctx.xer);
    ctx.r10.u64 = ctx.cr6.gt ? totals.ratio : totals.previous_blocks;
    ctx.r11.u64 = ctx.cr6.gt ? 10000 : 100;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    ctx.r4.u64 = ctx.r21.u64;
    ctx.r3.u64 = ctx.r18.u64 + 3136;
    ctx.r5.u64 = ctx.r31.u64;
    Call(sub_82BAACE8, 0x82BAAC7C);

    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 100);
    ctx.r15.u64 += 4;
    ctx.r10.u64 = ctx.r11.u64 + 20;
    ctx.r9.u64 = ctx.r31.u64 + 80;
    ctx.r30.u64 += 52;
    ctx.r16.u64 += 624;
    REX_STORE_U32(ctx.r1.u32 + 88, ctx.r9.u32);
    ctx.cr6.compare<int32_t>(ctx.r15.s32, ctx.r10.s32, ctx.xer);
  }

  void Capture() const {
    Enter(__savegprlr_14, 0x82BAA9C8, 256);
    Prepare();
    do {
      ctx.r18.u64 = REX_LOAD_U32(ctx.r15.u32);
      ctx.r23.u64 = 0;
      ctx.r22.u64 = 0;
      ctx.cr6.compare<uint32_t>(ctx.r18.u32, 0, ctx.xer);
      if (ctx.cr6.eq) break;
      DescribeRow();
    } while (ctx.cr6.lt);

    const auto totals = fable2_ui_finish_snapshot(base, ctx.r1.u32, ctx.r29.u32);
    ctx.r11.u64 = totals.bytes;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    ctx.r10.u64 = ctx.cr6.gt ? 10000 : 100;
    if (ctx.cr6.gt) ctx.r9.u64 = totals.ratio;
    Leave(__restgprlr_14, 256);
  }
};

}  // namespace

extern "C" REX_FUNC(sub_82BAA9C0) {
  if (fable2::functrace::enabled()) {
    __imp__sub_82BAA9C0(ctx, base);
    return;
  }
  PoolSnapshot{{ctx, base}}.Capture();
}

#endif
