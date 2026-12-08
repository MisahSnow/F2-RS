// Vector ownership and the C ABI for the native GUI texture codec.
#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace fable2::gui {
namespace texcodec {
extern "C" bool fable2_ui_decode_texture(const uint8_t*, size_t, uint32_t, uint32_t,
                                        uint8_t*, size_t, bool);
extern "C" void fable2_ui_expand_bc1(const uint8_t*, uint8_t*);
extern "C" void fable2_ui_expand_bc4(const uint8_t*, uint8_t*);
extern "C" void fable2_ui_encode_bc3(const uint8_t*, uint8_t*);
extern "C" void fable2_ui_wrap_bc3(const uint8_t*, size_t, uint8_t*);
extern "C" void fable2_ui_tile_bc3(const uint8_t*, size_t, size_t, uint8_t*);

inline void ExpandBc1(const uint8_t* block, uint8_t* pixels) {
  fable2_ui_expand_bc1(block, pixels);
}
inline void ExpandBc4(const uint8_t* block, uint8_t* pixels) {
  fable2_ui_expand_bc4(block, pixels);
}

inline bool Decode(const uint8_t* bytes, size_t size, int width, int height,
                   bool tiled, std::vector<uint8_t>& output) {
  if (size < 48 || width <= 0 || height <= 0 || width > 8192 || height > 8192 ||
      (!tiled && (width % 4 || height % 4))) return false;
  const size_t pixels = size_t(width) * height;
  std::vector<uint8_t> converted(tiled ? 4 + pixels * 4 : pixels);
  if (!fable2_ui_decode_texture(bytes, size, width, height, converted.data(),
                               converted.size(), tiled)) return false;
  output = std::move(converted);
  return true;
}
}  // namespace texcodec

inline bool DecodeCompressedIconToTile(const uint8_t* bytes, size_t size, int width, int height,
                                       std::vector<uint8_t>& output) {
  return texcodec::Decode(bytes, size, width, height, true, output);
}

inline bool DecodeCompressedToBc3(const uint8_t* bytes, size_t size, int width, int height,
                                 std::vector<uint8_t>& output) {
  return texcodec::Decode(bytes, size, width, height, false, output);
}

inline void EncodeBc3Block(const uint8_t* argb, uint8_t* output) {
  texcodec::fable2_ui_encode_bc3(argb, output);
}

inline std::vector<uint8_t> BuildRawBc3Body(const std::vector<uint8_t>& blocks) {
  std::vector<uint8_t> body(48 + blocks.size());
  texcodec::fable2_ui_wrap_bc3(blocks.data(), blocks.size(), body.data());
  return body;
}

inline bool IsRawBc3Body(const std::vector<uint8_t>& body) {
  return body.size() > 48 && body[0] == 0 && body[1] == 0 && body[2] == 0 && body[3] == 7 &&
         body[4] == 0 && body[5] == 0 && body[6] == 0 && body[7] == 48;
}

inline std::vector<uint8_t> RawBc3LiveSurface(const std::vector<uint8_t>& body, int width) {
  if (body.size() < 48 || width < 0) return {};
  const size_t size = ((body.size() - 48) / 16) * 16;
  std::vector<uint8_t> surface(size);
  texcodec::fable2_ui_tile_bc3(body.data() + 48, size, width / 4, surface.data());
  return surface;
}
}  // namespace fable2::gui
