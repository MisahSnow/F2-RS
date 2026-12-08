// Run the actual generated entry points and the Rust-backed entry points on
// separate, identically initialized copies of guest registers and memory.
#include <sys/mman.h>
#include <unistd.h>

#include <array>
#include <cstdio>
#include <cstring>
#include <random>

#include "fable_2_pch.h"

DECLARE_REX_FUNC(FNV1Hash_821F3C28);
DECLARE_REX_FUNC(FNV1Hash_CaseInsensitive_82448030);
DECLARE_REX_FUNC(GetOrCreateByNameHash_8236E1B0);

namespace {
constexpr uint32_t kStack = 0x9000, kName = 0x10000, kSelf = 0x900,
                   kKey = 0x980;
constexpr uint32_t kTable = 0x18000, kMoved = 0x19000, kType = 0x1200;
constexpr uint32_t kTypePtr = (uint32_t(-31953) << 16) - 3448 + 200;
constexpr size_t kMemory = 0x20000, kVirtual = 0x100000000ULL + 8192;
uint32_t init_calls, insert_calls;
void require(bool ok, const char* what, unsigned n) {
  if (!ok) {
    std::fprintf(stderr, "failure: %s case %u\n", what, n);
    std::abort();
  }
}
uint8_t* create_memory() {
  auto* mapping = mmap(nullptr, kVirtual, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
  require(mapping != MAP_FAILED, "guest mapping", 0);
  return static_cast<uint8_t*>(mapping);
}
void compare(PPCFunc* original, PPCFunc* rust, PPCContext& initial, uint8_t* a,
             uint8_t* b, unsigned index, bool table = false) {
  PPCContext left, right;
  std::memcpy(&left, &initial, sizeof(left));
  std::memcpy(&right, &initial, sizeof(right));
  std::memcpy(b, a, kMemory);
  init_calls = insert_calls = 0;
  original(left, a);
  const auto initializations = init_calls, insertions = insert_calls;
  init_calls = insert_calls = 0;
  rust(right, b);
  require(initializations == init_calls && insertions == insert_calls,
          "call sequence", index);
  require(std::memcmp(&left, &right, sizeof(left)) == 0, "all registers",
          index);
  if (table) {
    require(std::memcmp(a, b, kMemory) == 0, "table and guest stack", index);
    require(init_calls == 1 + insert_calls && insert_calls <= 1,
            "one insertion at most", index);
  } else {
    require(std::memcmp(a + kStack - 256, b + kStack - 256, 256) == 0,
            "guest stack", index);
  }
}
}  // namespace

// Deterministic guest collaborators for isolating the get-or-create routine.
// Relocate on every insert to catch reuse of an iterator invalidated by growth.
extern "C" REX_FUNC(InitNameHash_8236D358) {
  ++init_calls;
  REX_STORE_U32(ctx.r3.u32, 0x234ABCDEu);
  REX_STORE_U32(ctx.r3.u32 + 4, REX_LOAD_U32(ctx.r3.u32 + 4) & 0x1fffffff);
}
extern "C" REX_FUNC(Array_InsertOne_8236FDD8) {
  ++insert_calls;
  const uint32_t result = ctx.r3.u32, owner = ctx.r4.u32;
  const uint32_t first = REX_LOAD_U32(owner + 4), end = REX_LOAD_U32(owner + 8);
  const uint32_t slot = ctx.r5.u32;
  require(ctx.r5.u64 >> 32 == owner && slot >= first && slot <= end, "iterator",
          insert_calls);
  std::memcpy(base + kMoved, base + first, slot - first);
  std::memcpy(base + kMoved + slot - first, base + ctx.r6.u32, 12);
  std::memcpy(base + kMoved + slot - first + 12, base + slot, end - slot);
  REX_STORE_U32(owner + 4, kMoved);
  REX_STORE_U32(owner + 8, kMoved + (end - first) + 12);
  REX_STORE_U32(result, owner);
  REX_STORE_U32(result + 4, kMoved + slot - first);
}

int main() {
  auto* base = create_memory();
  auto* other = create_memory();
  REX_STORE_U32(kTypePtr, kType);
  std::memcpy(other + kTypePtr, base + kTypePtr, 4);
  std::mt19937 random(0x821f3c28);
  PPCContext ctx{};
  ctx.r1.u64 = kStack;
  ctx.lr = 0x1234abcd;
  unsigned hash_cases = 0, table_cases = 0, hits = 0, misses = 0;
  const std::array<uint64_t, 5> seeds{0, 1, 0x811c9dc5, 0xffffffff,
                                      0x13579bdf80000001};
  for (unsigned i = 0; i < 1152; ++i) {
    // Exercise the guest's table, including characters that an ASCII-only
    // conversion would incorrectly lowercase when the CRT flag is clear.
    for (unsigned c = 0; c < 256; ++c) {
      REX_STORE_U16(kType + 2 * c,
                    (i % 2 ? (c >= 'A' && c <= 'Z') : (c % 3 == 0)) ? 1 : 0);
    }
    unsigned length = i < 256 ? 1 : (i == 256 ? 4097 : random() % 192);
    unsigned at = kName - (i % 8);
    for (unsigned j = 0; j < length; ++j)
      base[at + j] = i < 256 ? i : random() % 256;
    base[at + length] = 0;
    ctx.r3.u64 = uint64_t(at) | ((i & 1) ? 0xffffffff00000000ULL : 0);
    ctx.r7.u64 = 0x1234567800000000ULL | random();
    ctx.r8.u64 = random();
    ctx.xer.so = i & 1;
    ctx.xer.ca = (i >> 1) & 1;
    for (auto seed : seeds) {
      ctx.r4.u64 = seed;
      compare(__imp__FNV1Hash_821F3C28, FNV1Hash_821F3C28, ctx, base, other,
              ++hash_cases);
      compare(__imp__FNV1Hash_CaseInsensitive_82448030,
              FNV1Hash_CaseInsensitive_82448030, ctx, base, other,
              ++hash_cases);
    }
  }
  // The original compares the low 32-bit start and end addresses after its
  // length pass. A guest string that wraps at 4 GiB takes the early return.
  for (unsigned length = 0; length <= 4; ++length) {
    constexpr uint32_t start = 0xfffffffe;
    for (unsigned j = 0; j <= length; ++j) {
      base[uint32_t(start + j)] = other[uint32_t(start + j)] =
          j == length ? 0 : 'X';
    }
    ctx.r3.u64 = start;
    ctx.r4.u64 = UINT64_MAX;
    compare(__imp__FNV1Hash_821F3C28, FNV1Hash_821F3C28, ctx, base, other,
            ++hash_cases);
    compare(__imp__FNV1Hash_CaseInsensitive_82448030,
            FNV1Hash_CaseInsensitive_82448030, ctx, base, other, ++hash_cases);
  }
  // The next page is inaccessible. A terminator in the last readable byte
  // must end both scans, including on alignment or unrolling boundaries.
  const long page_size = sysconf(_SC_PAGESIZE);
  require(page_size >= 4096, "page size", 0);
  const uint32_t guarded = static_cast<uint32_t>((kMemory / page_size + 2) * page_size);
  require(mprotect(base + guarded, page_size, PROT_NONE) == 0 &&
              mprotect(other + guarded, page_size, PROT_NONE) == 0,
          "guard page", 0);
  for (unsigned length : {0u, 1u, 15u, 16u, 31u, 32u, 63u, 64u, 4095u}) {
    const uint32_t start = guarded - 1 - length;
    for (uint8_t* mapping : {base, other}) {
      std::memset(mapping + start, 'X', length);
      mapping[guarded - 1] = 0;
    }
    ctx.r3.u64 = start;
    ctx.r4.u64 = 0x811c9dc5;
    compare(__imp__FNV1Hash_821F3C28, FNV1Hash_821F3C28, ctx, base, other,
            ++hash_cases);
    compare(__imp__FNV1Hash_CaseInsensitive_82448030,
            FNV1Hash_CaseInsensitive_82448030, ctx, base, other, ++hash_cases);
  }
  for (unsigned size = 0; size <= 32; ++size) {
    for (unsigned q = 0; q <= size + 4; ++q) {
      for (bool exact : {false, true}) {
        const uint32_t key =
            q == size + 4 ? UINT32_MAX : 0x7ffffff0u + q * 2 + !exact;
        REX_STORE_U32(kKey, key);
        REX_STORE_U32(kSelf + 8, kTable);
        REX_STORE_U32(kSelf + 12, kTable + 12 * size);
        for (unsigned i = 0; i < size; ++i) {
          REX_STORE_U32(kTable + 12 * i,
                        0x7ffffff0u + 2 * (i / 2));  // duplicate keys
          REX_STORE_U64(kTable + 12 * i + 4, random());
        }
        ctx.r3.u64 = kSelf;
        ctx.r4.u64 = kKey;
        compare(__imp__GetOrCreateByNameHash_8236E1B0,
                GetOrCreateByNameHash_8236E1B0, ctx, base, other, ++table_cases,
                true);
        if (insert_calls)
          ++misses;
        else
          ++hits;
      }
    }
  }
  std::printf(
      "%u hash calls and %u table calls matched (%u hits, %u relocating "
      "inserts)\n",
      hash_cases, table_cases, hits, misses);
  munmap(base, kVirtual);
  munmap(other, kVirtual);
}
