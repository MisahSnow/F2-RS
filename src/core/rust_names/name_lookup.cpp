// Guest ABI for the GOTY name routines. The original __imp__ entry points stay
// available for differential tests.
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "fable2_rust_guest_memory.h"

DECLARE_REX_FUNC(FNV1Hash_821F3C28);
DECLARE_REX_FUNC(FNV1Hash_CaseInsensitive_82448030);
DECLARE_REX_FUNC(GetOrCreateByNameHash_8236E1B0);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(ToLower_SdkRuntime_82CA4288);
DECLARE_REX_FUNC(InitNameHash_8236D358);
DECLARE_REX_FUNC(Array_InsertOne_8236FDD8);

namespace {
struct HashResult {
  uint64_t value, product, last_byte;
  uint32_t end;
};
struct Search {
  uint32_t slot, last_probe, last_key;
};
struct GuestCall {
  PPCContext& ctx;
  uint8_t* base;
};

extern "C" HashResult fable2_name_hash(const uint8_t*, uint32_t, uint64_t);
extern "C" HashResult fable2_name_hash_folded(
    const uint8_t*, uint32_t, uint64_t, void*, void (*)(void*, uint32_t),
    uint64_t (*)(void*, uint64_t, uint8_t));
extern "C" uint64_t fable2_name_lookup(void*, uint32_t, int32_t, uint32_t,
                                       uint32_t (*)(void*, uint32_t),
                                       bool (*)(void*, Search, uint32_t*));

void sensitive(PPCContext& ctx, uint8_t* base) {
  const uint64_t start = ctx.r3.u64;
  const uint32_t address = ctx.r3.u32;
  const auto hash = fable2_name_hash(REX_RAW_ADDR(0), address, ctx.r4.u64);
  const uint64_t end = start + uint32_t(hash.end - address);
  ctx.r11.u64 = start;
  ctx.r10.u64 = end;
  ctx.r3.u64 = hash.value;
  ctx.r9.u64 = 0;
  ctx.cr6.compare<uint32_t>(address, uint32_t(end), ctx.xer);
  if (!ctx.cr6.lt) return;
  ctx.r7.u64 = hash.product;
  ctx.r8.u64 = hash.last_byte;
  ctx.r9.u64 = 0x01000193;
  ctx.r11.u64 = end;
  ctx.cr6.compare<uint32_t>(uint32_t(end), uint32_t(end), ctx.xer);
}

void prepare_fold(void* opaque, uint32_t end) {
  auto& ctx = static_cast<GuestCall*>(opaque)->ctx;
  const uint32_t length = end - ctx.r31.u32;
  ctx.r10.u64 = 0;
  ctx.r11.u64 = length;
  ctx.r30.u64 = ctx.r31.u64 + length;
  ctx.cr6.compare<uint32_t>(ctx.r31.u32, end, ctx.xer);
  if (ctx.cr6.lt) {
    ctx.r11.u64 = 0x01000000;
    ctx.r29.u64 = 0x01000193;
  }
}

uint64_t lower_byte(void* opaque, uint64_t partial, uint8_t byte) {
  auto& [ctx, base] = *static_cast<GuestCall*>(opaque);
  ctx.r28.u64 = partial;
  ctx.r3.u64 = byte;
  ++ctx.r31.u64;
  ctx.lr = 0x82448084;
  ToLower_SdkRuntime_82CA4288(ctx, base);
  return ctx.r3.u64;
}

void folded(PPCContext& ctx, uint8_t* base) {
  ctx.r12.u64 = ctx.lr;
  ctx.lr = 0x82448038;
  __savegprlr_28(ctx, base);
  const uint32_t stack = ctx.r1.u32 - 128;
  REX_STORE_U32(stack, ctx.r1.u32);
  ctx.r1.u32 = stack;
  ctx.r28.u64 = ctx.r4.u64;
  ctx.r31.u64 = ctx.r3.u64;
  const uint32_t start = ctx.r31.u32;
  GuestCall call{ctx, base};
  const auto hash = fable2_name_hash_folded(REX_RAW_ADDR(0), start, ctx.r28.u64,
                                            &call, prepare_fold, lower_byte);
  if (start < hash.end) {
    ctx.r11.u64 = hash.product;
    ctx.r28.u64 = hash.value;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
  }
  ctx.r3.u64 = ctx.r28.u64;
  ctx.r1.u64 += 128;
  __restgprlr_28(ctx, base);
}

#ifdef FABLE2_RUST_NAMES_VERIFY
enum Counter { Sensitive, Folded, Found, Inserted };
void count(Counter which) {
  static std::atomic<uint64_t> counts[4]{};
  static constexpr const char* names[] = {"hash", "folded", "found",
                                          "inserted"};
  const uint64_t n = counts[which].fetch_add(1, std::memory_order_relaxed) + 1;
  if ((n & (n - 1)) == 0)
    std::fprintf(stderr, "[rust-names] %s verified=%llu\n", names[which],
                 static_cast<unsigned long long>(n));
}
void require_match(bool same, const char* name) {
  if (same) return;
  std::fprintf(stderr, "[rust-names] mismatch in %s\n", name);
  std::abort();
}
#endif

uint32_t read_key(void* opaque, uint32_t slot) {
  auto* base = static_cast<GuestCall*>(opaque)->base;
  return REX_LOAD_U32(slot);
}

bool candidate(void* opaque, Search search, uint32_t* key) {
  auto& [ctx, base] = *static_cast<GuestCall*>(opaque);
#ifdef FABLE2_RUST_NAMES_VERIFY
  // Independently predict the iterator before the insertion helper can mutate
  // it.
  uint32_t expected = ctx.r8.u32;
  for (int32_t n = ctx.r10.s32; n > 0 && REX_LOAD_U32(expected) < ctx.r7.u32;
       --n)
    expected += 12;
  require_match(expected == search.slot, "lower bound");
#endif
  if (ctx.cr0.gt) {
    ctx.r6.u64 = search.last_key;
    ctx.r9.u64 = search.last_probe;
    ctx.xer.ca = 0;
  }
  ctx.r8.u64 = search.slot;
  ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
  ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
  REX_STORE_U32(ctx.r1.u32 + 84, search.slot);
  ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
  if (ctx.cr6.gt) ppc_trap(ctx, base, 22);
  ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
  ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
  if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
  if (!ctx.r11.u32 || !ctx.cr6.eq) ppc_trap(ctx, base, 22);
  ctx.cr6.compare<uint32_t>(search.slot, ctx.r10.u32, ctx.xer);
  if (ctx.cr6.eq) return false;
  ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
  if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
  ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
  ctx.cr6.compare<uint32_t>(search.slot, ctx.r11.u32, ctx.xer);
  if (!ctx.cr6.lt) ppc_trap(ctx, base, 22);
  *key = REX_LOAD_U32(search.slot);
  ctx.r10.u64 = *key;
  ctx.cr6.compare<uint32_t>(*key, ctx.r7.u32, ctx.xer);
  if (ctx.cr6.eq) {
    ctx.cr6.compare<uint32_t>(search.slot, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ppc_trap(ctx, base, 22);
#ifdef FABLE2_RUST_NAMES_VERIFY
    count(Found);
#endif
  }
  return true;
}

uint64_t insert_record(PPCContext& ctx, uint8_t* base) {
  ctx.r3.u64 = ctx.r1.u64 + 88;
  ctx.lr = 0x8236E2E0;
  InitNameHash_8236D358(ctx, base);
  ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32);
  ctx.r11.u64 = ctx.r3.u64;
  ctx.r5.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
  ctx.r6.u64 = ctx.r1.u64 + 104;
  ctx.r4.u64 = ctx.r31.u64;
  ctx.r3.u64 = ctx.r1.u64 + 96;
  REX_STORE_U32(ctx.r1.u32 + 104, ctx.r10.u32);
  ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32);
  REX_STORE_U64(ctx.r1.u32 + 108, ctx.r9.u64);
#ifdef FABLE2_RUST_NAMES_VERIFY
  const uint32_t inserted_key = ctx.r10.u32;
#endif
  ctx.lr = 0x8236E308;
  Array_InsertOne_8236FDD8(ctx, base);
  ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
  ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
  if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
  ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
  ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
  ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
  if (!ctx.cr6.lt) ppc_trap(ctx, base, 22);
#ifdef FABLE2_RUST_NAMES_VERIFY
  require_match(REX_LOAD_U32(ctx.r10.u32) == inserted_key, "inserted key");
  count(Inserted);
#endif
  return ctx.r10.u64 + 4;
}
}  // namespace

extern "C" REX_FUNC(FNV1Hash_821F3C28) {
#ifdef FABLE2_RUST_NAMES_VERIFY
  PPCContext expected;
  std::memcpy(&expected, &ctx, sizeof(ctx));
  __imp__FNV1Hash_821F3C28(expected, base);
#endif
  sensitive(ctx, base);
#ifdef FABLE2_RUST_NAMES_VERIFY
  require_match(std::memcmp(&ctx, &expected, sizeof(ctx)) == 0,
                "hash registers");
  count(Sensitive);
#endif
}

extern "C" REX_FUNC(FNV1Hash_CaseInsensitive_82448030) {
#ifdef FABLE2_RUST_NAMES_VERIFY
  // The guest CRT writes both its caller frame and a nested 96-byte frame.
  // Replay from identical scratch bytes on this thread's own guest stack.
  constexpr size_t size = 128 + 96;
  auto* stack = base + uint32_t(ctx.r1.u32 - size) +
                REX_PHYS_HOST_OFFSET(uint32_t(ctx.r1.u32 - size));
  uint8_t before[size], after[size];
  PPCContext expected;
  std::memcpy(&expected, &ctx, sizeof(ctx));
  std::memcpy(before, stack, size);
  __imp__FNV1Hash_CaseInsensitive_82448030(expected, base);
  std::memcpy(after, stack, size);
  std::memcpy(stack, before, size);
#endif
  folded(ctx, base);
#ifdef FABLE2_RUST_NAMES_VERIFY
  require_match(std::memcmp(&ctx, &expected, sizeof(ctx)) == 0 &&
                    std::memcmp(stack, after, size) == 0,
                "folded hash registers or stack");
  count(Folded);
#endif
}

extern "C" REX_FUNC(GetOrCreateByNameHash_8236E1B0) {
  ctx.r12.u64 = ctx.lr;
  REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
  REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
  REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
  const uint32_t stack = ctx.r1.u32 - 144;
  REX_STORE_U32(stack, ctx.r1.u32);
  ctx.r1.u32 = stack;
  ctx.r31.u64 = ctx.r3.u64;
  ctx.r30.u64 = ctx.r4.u64;
  ctx.r3.u64 = ctx.r1.u64 + 88;
  ctx.lr = 0x8236E1D4;
  InitNameHash_8236D358(ctx, base);
  ctx.r31.u64 += 4;
  ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32);
  ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
  ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
  ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
  if (ctx.cr6.gt) ppc_trap(ctx, base, 22);
  ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
  ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
  ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r10.u32, ctx.xer);
  if (ctx.cr6.gt) ppc_trap(ctx, base, 22);
  REX_STORE_U32(ctx.r1.u32 + 84, ctx.r8.u32);
  ctx.r11.u64 -= ctx.r8.u64;
  REX_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
  ctx.r10.u64 = uint32_t(ctx.r11.s32 / 12);
  ctx.cr0.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
  ctx.r9.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
  REX_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
  GuestCall call{ctx, base};
  const uint64_t payload = fable2_name_lookup(&call, ctx.r8.u32, ctx.r10.s32,
                                              ctx.r7.u32, read_key, candidate);
  // The guest allocator owns the miss and returns the iterator after any
  // growth.
  ctx.r3.u64 = payload != 0 ? payload : insert_record(ctx, base);
  ctx.r1.u64 += 144;
  ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
  ctx.lr = ctx.r12.u64;
  ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
  ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
}
