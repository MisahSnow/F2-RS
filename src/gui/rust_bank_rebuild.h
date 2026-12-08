// C ABI and compression callbacks for the Rust UI bank writer.
#pragma once

#include "gui_texture_bank.h"

namespace fable2::gui {
namespace bank_codec {
using Output = std::vector<uint8_t>;
using Transform = size_t (*)(const uint8_t*, size_t, uint8_t*, size_t);
struct Input {
  const uint8_t* bytes;
  size_t length;
  void* output;
  bool (*emit)(void*, const uint8_t*, size_t);
  Transform inflate;
};
struct Replacement {
  const char* name;
  size_t name_length;
  const uint8_t* bytes;
  size_t length;
};
struct HeaderUpdate {
  const char* name;
  size_t name_length;
  uint32_t byte_count;
  bool bc3;
};
extern "C" bool fable2_ui_rebuild_texture_bank(Input, const Replacement*, size_t, uint64_t*, Transform);
extern "C" bool fable2_ui_rebuild_header_bank(Input, const HeaderUpdate*, size_t);

inline size_t Deflate(const uint8_t* bytes, size_t length, uint8_t* output, size_t capacity) {
  zng_stream z{};
  if (zng_deflateInit2(&z, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -15, 8, Z_DEFAULT_STRATEGY) != Z_OK)
    return 0;
  z.next_in = bytes;
  z.avail_in = static_cast<uInt>(length);
  z.next_out = output;
  z.avail_out = static_cast<uInt>(capacity);
  const int result = zng_deflate(&z, Z_FINISH);
  zng_deflateEnd(&z);
  return result == Z_STREAM_END ? size_t(z.total_out) : 0;
}

inline Input Bind(const Output& input, Output& output) {
  const auto emit = [](void* state, const uint8_t* bytes, size_t length) noexcept {
    try {
      static_cast<Output*>(state)->assign(bytes, bytes + length);
      return true;
    } catch (...) {
      return false;
    }
  };
  return {input.data(), input.size(), &output, emit, GuiTextureBank::InflateRawBytes};
}
}  // namespace bank_codec

inline bool RebuildBank(const std::vector<uint8_t>& bank,
                        const std::unordered_map<std::string, std::vector<uint8_t>>& replacements,
                        std::vector<uint8_t>& out, std::unordered_map<std::string, uint64_t>& offsets) {
  std::vector<bank_codec::Replacement> input;
  input.reserve(replacements.size());
  for (const auto& [name, bytes] : replacements)
    input.push_back({name.c_str(), name.size(), bytes.data(), bytes.size()});
  std::vector<uint64_t> updated(input.size());
  if (!bank_codec::fable2_ui_rebuild_texture_bank(bank_codec::Bind(bank, out), input.data(),
                                                input.size(), updated.data(), bank_codec::Deflate))
    return false;
  for (size_t i = 0; i < input.size(); ++i) {
    if (updated[i]) offsets[std::string(input[i].name, input[i].name_length)] = updated[i];
  }
  return true;
}

inline bool RebuildHeaderBank(const std::vector<uint8_t>& bank,
                              const std::unordered_map<std::string, uint32_t>& names,
                              std::vector<uint8_t>& out,
                              const std::unordered_set<std::string>& raw_bc3 = {}) {
  std::vector<bank_codec::HeaderUpdate> input;
  input.reserve(names.size());
  for (const auto& [name, size] : names)
    input.push_back({name.c_str(), name.size(), size, raw_bc3.contains(name)});
  return bank_codec::fable2_ui_rebuild_header_bank(bank_codec::Bind(bank, out), input.data(), input.size());
}
}  // namespace fable2::gui
