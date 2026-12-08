#include "fable2_shader_bank.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#ifndef FABLE2_RUST_HOST
#include <unistd.h>
#endif

#include <rex/hash.h>
#include <rex/logging.h>
#include <zlib-ng.h>

namespace fable2 {
#ifdef FABLE2_RUST_HOST
namespace {

enum Status : uint32_t { kMissing, kCached, kInvalid, kEmpty, kWriteFailed, kIndexed };
struct CacheResult {
  Status status;
  uint32_t programs, groups;
};

extern "C" CacheResult fable2_host_prepare_shader_cache(
    const char* game, size_t game_len, const char* cache, size_t cache_len,
    uint64_t (*hash)(const uint8_t*, size_t),
    size_t (*inflate)(const uint8_t*, size_t, uint8_t*, size_t));

uint64_t HashBytes(const uint8_t* bytes, size_t length) {
  return XXH3_64bits(bytes, length);
}

size_t InflateGroup(const uint8_t* source, size_t length, uint8_t* target, size_t capacity) {
  zng_stream stream{};
  if (zng_inflateInit(&stream) != Z_OK) return 0;
  stream.next_in = source;
  stream.avail_in = static_cast<uint32_t>(length);
  stream.next_out = target;
  stream.avail_out = static_cast<uint32_t>(capacity);
  const int result = zng_inflate(&stream, Z_SYNC_FLUSH);
  zng_inflateEnd(&stream);
  return result == Z_OK && stream.avail_in == 0 && stream.avail_out != 0
             ? stream.total_out : 0;
}

}  // namespace

void PrepareShaderBank(const std::filesystem::path& game_root,
                       const std::filesystem::path& cache_root) {
#ifdef _WIN32
  const auto game = game_root.u8string();
  const auto cache = cache_root.u8string();
#else
  const auto& game = game_root.native();
  const auto& cache = cache_root.native();
#endif
  const auto result = fable2_host_prepare_shader_cache(
      reinterpret_cast<const char*>(game.data()), game.size(),
      reinterpret_cast<const char*>(cache.data()), cache.size(), HashBytes, InflateGroup);
  switch (result.status) {
    case kMissing:
      REXSYS_WARN("[shader-warmup] No Fable II shader banks found");
      break;
    case kCached:
      REXSYS_INFO("[shader-warmup] Using the saved Fable II shader bank index");
      break;
    case kInvalid:
      REXSYS_WARN("[shader-warmup] Could not decode a Fable II shader bank");
      break;
    case kEmpty:
      break;
    case kWriteFailed:
      REXSYS_WARN("[shader-warmup] Could not save the shader bank index");
      break;
    case kIndexed:
      REXSYS_INFO("[shader-warmup] Indexed {} unique programs from {} shader groups",
                  result.programs, result.groups);
      break;
  }
}
#else
namespace {

using Bytes = std::vector<uint8_t>;
using ShaderPrograms = std::unordered_map<uint64_t, std::pair<bool, Bytes>>;
constexpr std::array<uint8_t, 8> kSeedHeader{'F', 'S', 'B', 'K', 2, 0, 0, 0};
constexpr size_t kMaxBankSize = 8 * 1024 * 1024;
constexpr size_t kMaxGroupSize = 256 * 1024;

Bytes ReadBank(const std::filesystem::path& path) {
  std::ifstream file(path, std::ios::binary | std::ios::ate);
  const auto size = file.tellg();
  if (size <= 0 || size > std::streamoff(kMaxBankSize)) {
    return {};
  }
  Bytes bytes(static_cast<size_t>(size));
  file.seekg(0);
  if (!file.read(reinterpret_cast<char*>(bytes.data()), size)) {
    return {};
  }
  return bytes;
}

uint32_t ReadBE32(std::span<const uint8_t> data, size_t offset) {
  return (uint32_t(data[offset]) << 24) | (uint32_t(data[offset + 1]) << 16) |
         (uint32_t(data[offset + 2]) << 8) | data[offset + 3];
}

std::vector<size_t> FindGroups(std::span<const uint8_t> bank) {
  constexpr std::string_view kMagic = "ShaderBankFile";
  if (bank.size() < 24 || !std::equal(kMagic.begin(), kMagic.end(), bank.begin()) ||
      ReadBE32(bank, kMagic.size()) != 3) {
    return {};
  }
  // The metadata has variable-length strings. Its final table holds offsets
  // relative to the payload and ends with the total payload length.
  for (size_t start = 24; start + 6 < bank.size(); ++start) {
    if (bank[start + 4] != 0x78 || ReadBE32(bank, start - 4) != bank.size() - start) {
      continue;
    }
    std::vector<size_t> groups{bank.size()};
    for (size_t record = start - 8; record >= 20; record -= 4) {
      const size_t group = start + ReadBE32(bank, record);
      if (group >= groups.back() || groups.back() - group < 10 ||
          ReadBE32(bank, group) != groups.back() - group - 4 || bank[group + 4] != 0x78) {
        break;
      }
      groups.push_back(group);
      if (group == start) {
        std::reverse(groups.begin(), groups.end());
        return groups;
      }
    }
  }
  return {};
}

bool AddPrograms(std::span<const uint8_t> data, ShaderPrograms& programs) {
  if (data.size() < 20 || ReadBE32(data, 0) != 20) {
    return false;
  }
  bool found = false;
  for (size_t offset = 20; offset + 36 <= data.size(); offset += 4) {
    const uint32_t magic = ReadBE32(data, offset);
    if ((magic & ~1u) != 0x102A1100) {
      continue;
    }
    const auto blob = data.subspan(offset);
    const size_t virtual_size = ReadBE32(blob, 4);
    const size_t physical_size = ReadBE32(blob, 8);
    const size_t description = ReadBE32(blob, 24);
    if (virtual_size < 36 || virtual_size > blob.size() ||
        physical_size > blob.size() - virtual_size || description < 36 ||
        description > virtual_size - 8 ||
        ReadBE32(data, offset - 4) != virtual_size + physical_size) {
      return false;
    }
    const size_t code_offset = ReadBE32(blob, description);
    const size_t code_size = ReadBE32(blob, description + 4);
    if (code_offset > physical_size || !code_size || code_size % 12 != 0 ||
        code_size > physical_size - code_offset) {
      return false;
    }
    const auto code = blob.subspan(virtual_size + code_offset, code_size);
    const uint64_t hash = XXH3_64bits(code.data(), code.size());
    const bool pixel_shader = (magic & 1) == 0;
    auto [it, inserted] = programs.try_emplace(hash, pixel_shader, Bytes(code.begin(), code.end()));
    if (!inserted && (it->second.first != pixel_shader ||
                      !std::equal(code.begin(), code.end(), it->second.second.begin(),
                                  it->second.second.end()))) {
      return false;
    }
    found = true;
    offset += virtual_size + physical_size - 4;
  }
  return found;
}

bool ExtractBank(const Bytes& bank, ShaderPrograms& programs, size_t& group_count) {
  const auto groups = FindGroups(bank);
  if (groups.empty()) {
    return false;
  }
  Bytes decoded(kMaxGroupSize);
  for (size_t index = 1; index < groups.size(); ++index) {
    const size_t start = groups[index - 1] + 4;
    const size_t end = groups[index];
    if (ReadBE32(bank, end - 4) != 0x0000FFFF) {
      return false;
    }
    zng_stream stream{};
    if (zng_inflateInit(&stream) != Z_OK) {
      return false;
    }
    stream.next_in = bank.data() + start;
    stream.avail_in = static_cast<uint32_t>(end - start);
    stream.next_out = decoded.data();
    stream.avail_out = static_cast<uint32_t>(decoded.size());
    // These streams end at Z_SYNC_FLUSH rather than carrying a zlib footer.
    const int result = zng_inflate(&stream, Z_SYNC_FLUSH);
    zng_inflateEnd(&stream);
    if (result != Z_OK || stream.avail_in || !stream.avail_out ||
        !AddPrograms(std::span(decoded).first(stream.total_out), programs)) {
      return false;
    }
    ++group_count;
  }
  return true;
}

template <typename T>
void Append(Bytes& bytes, const T& value) {
  const auto* begin = reinterpret_cast<const uint8_t*>(&value);
  bytes.insert(bytes.end(), begin, begin + sizeof(value));
}

}  // namespace

void PrepareShaderBank(const std::filesystem::path& game_root,
                       const std::filesystem::path& cache_root) {
  const auto directory = game_root / "data" / "Shaders";
  const std::array banks{ReadBank(directory / "ShadersRelease.sbk"),
                         ReadBank(directory / "Shaders.sbk")};
  if (banks[0].empty() && banks[1].empty()) {
    REXSYS_WARN("[shader-warmup] No Fable II shader banks found");
    return;
  }
  const std::array signatures{XXH3_64bits(banks[0].data(), banks[0].size()),
                              XXH3_64bits(banks[1].data(), banks[1].size())};
  const auto seed = cache_root / "shaders" / "shareable" / "4D5307F1.bank.xsh";
  {
    const auto existing = ReadBank(seed);
    constexpr size_t kChecksumOffset = kSeedHeader.size() + sizeof(signatures);
    constexpr size_t kPayloadOffset = kChecksumOffset + sizeof(uint64_t);
    if (existing.size() > kPayloadOffset &&
        std::equal(kSeedHeader.begin(), kSeedHeader.end(), existing.begin()) &&
        !std::memcmp(existing.data() + kSeedHeader.size(), signatures.data(), sizeof(signatures))) {
      uint64_t checksum;
      std::memcpy(&checksum, existing.data() + kChecksumOffset, sizeof(checksum));
      const auto payload = std::span(existing).subspan(kPayloadOffset);
      if (checksum == XXH3_64bits(payload.data(), payload.size())) {
        REXSYS_INFO("[shader-warmup] Using the saved Fable II shader bank index");
        return;
      }
    }
  }
  ShaderPrograms programs;
  size_t groups = 0;
  for (const Bytes& bank : banks) {
    if (!bank.empty() && !ExtractBank(bank, programs, groups)) {
      REXSYS_WARN("[shader-warmup] Could not decode a Fable II shader bank");
      return;
    }
  }
  if (programs.empty()) {
    return;
  }
  Bytes payload;
  for (const auto& [hash, program] : programs) {
    const auto& [pixel, bytes] = program;
    const uint32_t type_and_count = (uint32_t(pixel) << 31) | uint32_t(bytes.size() / 4);
    Append(payload, hash);
    Append(payload, type_and_count);
    payload.insert(payload.end(), bytes.begin(), bytes.end());
  }
  Bytes header;
  Append(header, kSeedHeader);
  Append(header, signatures);
  Append(header, XXH3_64bits(payload.data(), payload.size()));
  std::error_code error;
  std::filesystem::create_directories(seed.parent_path(), error);
  auto temporary = seed;
  temporary += "." + std::to_string(getpid()) + ".tmp";
  std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
  file.write(reinterpret_cast<const char*>(header.data()), header.size());
  file.write(reinterpret_cast<const char*>(payload.data()), payload.size());
  file.close();
  if (file) {
    std::filesystem::rename(temporary, seed, error);
  }
  if (!file || error) {
    std::filesystem::remove(temporary, error);
    REXSYS_WARN("[shader-warmup] Could not save the shader bank index");
    return;
  }
  REXSYS_INFO("[shader-warmup] Indexed {} unique programs from {} shader groups",
              programs.size(), groups);
}
#endif

}  // namespace fable2
