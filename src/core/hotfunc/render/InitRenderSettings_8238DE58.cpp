// Disable MSAA: strong-symbol override of InitRenderSettings_8238DE58, the
// render settings setup (renamed from sub_8238DE58 in fable_2_manifest.toml).
//
// The original stores the main render setup into the object in r3 (kept in r31):
//   0x8238DF3C  li r9,2      -> stw r9,156(r31)   MSAA mode (2 = 2x)
//   0x8238DF4C  li r10,720   -> stw r10,152(r31)  render height
//   0x8238DF58  li r11,1120  -> stw r11,148(r31)  render width (960 in 4:3)
// The Xenia "Disable MSAA" patch for this executable changes the first to
// li r9,1 (be8 0x8238DF3F = 0x01). Code is recompiled, so the same result is
// made here: run the original, then store mode 1 into the same field.
// The cvar disable_msaa (off by default), seeded from [patches] disable_msaa in
// fable2_config.toml and listed in the F4 settings menu, decides it.
#include "fable_2_pch.h"

#include "core/fable2_scene_resolution.h"
#include "core/fable2_graphics_settings.h"
#include "core/fable2_patches.h"
#include "core/fable2_rust_host.h"

#include <algorithm>
#include <bit>
#include <charconv>
#include <cmath>
#include <optional>
#include <string_view>

#include <rex/cvar.h>
#include <rex/logging/macros.h>

#ifdef FABLE2_RUST_HOST
#include <rex/filesystem.h>
#include <toml++/toml.hpp>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <mutex>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#endif

REXCVAR_DECLARE(bool, disable_msaa);

REXCVAR_DEFINE_STRING(scene_resolution, "", "Display",
                      "Internal scene and compositing resolution in pixels, for example 3440x1440. "
                      "Leave empty to use the original scene size and GPU draw scales. Restart to apply.")
    .lifecycle(rex::cvar::Lifecycle::kRequiresRestart);

namespace fable2::scene_resolution {
namespace {
using host::Extent;

std::optional<Extent> guest_extent;
uint32_t native_tile_count = 0;
#ifdef FABLE2_RUST_HOST
std::array<uint32_t, 2> applied_resolution{};
#endif

uint32_t NativeBandHeight(Extent pixels) {
  return ((pixels.height + 1u) / 2u + 31u) & ~31u;
}

uint32_t NativeTileBanks(Extent pixels) {
  // Tall, narrow scenes can expose the sun mask through solid geometry at
  // native scale. Preserve the original guest post-processing grid for them.
  if (pixels.height > 1440 && uint64_t(pixels.width) * 3 < uint64_t(pixels.height) * 5) return 0;
  if (pixels.width > 4096 || pixels.height > 2160 ||
      (pixels.width <= 1280 && pixels.height <= 720)) return 0;
#if defined(_WIN32)
  const auto* plugin = rex::cvar::GetFlagInfo("gpu_plugin");
  if (!plugin || plugin->getter() != "xenos-vulkan") return 0;
#endif
  const auto* banks = rex::cvar::GetFlagInfo("native_edram_banks");
  const auto* path = rex::cvar::GetFlagInfo("render_target_path_vulkan");
  if (!banks || banks->type != rex::cvar::FlagType::Int32 || !path ||
      path->getter() == "fsi") return 0;

  // Both 2x MSAA surfaces must fit at once. Each tile contains 80x16 samples
  // and the guest aligns both its surface pitch and band height to 32 pixels.
  const uint32_t pitch = (pixels.width + 31) & ~31u;
  const uint32_t band = NativeBandHeight(pixels);
  const uint32_t surface_tiles = ((pitch + 79) / 80) * (band / 8);
  if (surface_tiles >= 8192) return 0;
  // At exactly 4096 tiles the second surface already needs descriptor bit 12.
  if (surface_tiles >= 4096) return 8u;
  return surface_tiles <= 2048 ? 2u : 4u;
}
constexpr std::array<std::string_view, 3> scale_flags = {
    "resolution_scale", "draw_resolution_scale_x", "draw_resolution_scale_y"};

#ifndef FABLE2_RUST_HOST
bool ParseAxis(std::string_view text, uint32_t& pixels) {
  if (text.empty()) return false;
  const auto end = text.data() + text.size();
  auto [ptr, error] = std::from_chars(text.data(), end, pixels);
  return error == std::errc{} && ptr == end;
}

#endif

// Keep the logical dimensions within the original tile tables. Both the scene
// and presentation use this grid, so their Vulkan viewports have the requested size.
uint32_t AxisScale(uint32_t pixels, uint32_t backbuffer_size) {
#ifdef FABLE2_RUST_HOST
  return host::fable2_host_axis_scale(pixels, backbuffer_size);
#else
  for (uint32_t scale = 1; scale <= 7; ++scale) {
    if (pixels % scale == 0 && pixels / scale <= backbuffer_size) return scale;
  }
  return 0;
#endif
}
}  // namespace

StartupDrawScale::StartupDrawScale() {
  guest_extent.reset();
  native_tile_count = 0;
#ifdef FABLE2_RUST_HOST
  applied_resolution = {};
#endif
  const std::string_view setting = REXCVAR_GET(scene_resolution);
  if (setting.empty()) return;
#ifdef FABLE2_RUST_HOST
  const auto pixels = host::fable2_host_parse_resolution(setting.data(), setting.size());
  const bool valid = pixels.width != 0;
#else
  Extent pixels{};
  const auto sep = setting.find_first_of("xX");
  const bool valid = sep != setting.npos && ParseAxis(setting.substr(0, sep), pixels.width) &&
                     ParseAxis(setting.substr(sep + 1), pixels.height) &&
                     pixels.width >= 320 && pixels.height >= 240;
#endif
  if (!valid) {
    REXSYS_WARN("[scene-resolution] Invalid '{}'. Use WIDTHxHEIGHT, at least 320x240. "
                "Using the original scene size.", setting);
    return;
  }
  const uint32_t native_banks = NativeTileBanks(pixels);
  const uint32_t x = native_banks ? 1u : AxisScale(pixels.width, 1280);
  const uint32_t y = native_banks ? 1u : AxisScale(pixels.height, 720);
  if (!x || !y) {
    REXSYS_WARN("[scene-resolution] Cannot represent {}x{} exactly on the guest render grid. "
                "Using the original scene size.", pixels.width, pixels.height);
    return;
  }
  const std::array<std::string, 4> values = {
      "1", std::to_string(x), std::to_string(y), std::to_string(native_banks)};
  const size_t count = scale_flags.size() + (native_banks ? 1 : 0);
  for (size_t i = 0; i < count; ++i) {
    const auto name = i < scale_flags.size() ? scale_flags[i] : "native_edram_banks";
    const auto* flag = rex::cvar::GetFlagInfo(name);
    if (!flag || flag->type != rex::cvar::FlagType::Int32) {
      Restore();
      REXSYS_WARN("[scene-resolution] The GPU backend does not expose {}.", name);
      return;
    }
    const auto previous = flag->getter();
    if (previous == values[i]) continue;
    saved_[i] = {flag->setter, previous};
    if (!saved_[i].set(values[i])) {
      Restore();
      REXSYS_WARN("[scene-resolution] GPU startup value for {} was rejected.", name);
      return;
    }
  }
  native_tile_count = native_banks * 2048;
  guest_extent = Extent{pixels.width / x, pixels.height / y};
#ifdef FABLE2_RUST_HOST
  applied_resolution = {pixels.width, pixels.height};
#endif
  REXSYS_INFO("[scene-resolution] {}x{} scene, {}x{} guest grid, {}x{} GPU draw scale",
              pixels.width, pixels.height, guest_extent->width, guest_extent->height, x, y);
}

void StartupDrawScale::Restore() {
  for (auto& flag : saved_) {
    if (flag.set) {
      flag.set(flag.value);
      flag.set = {};
    }
  }
}

StartupDrawScale::~StartupDrawScale() { Restore(); }

#ifdef FABLE2_RUST_HOST
std::array<uint32_t, 2> AppliedResolution() { return applied_resolution; }

std::array<uint32_t, 2> RequestedResolution() {
  const auto setting = rex::cvar::GetFlagByName("scene_resolution");
  const auto size = host::fable2_host_parse_resolution(setting.data(), setting.size());
  return {size.width, size.height};
}

namespace {
// TOML source positions count UTF-8 code points. Translate just the value's
// span to bytes so comments and unrelated cvars survive the edit verbatim.
size_t SourceOffset(std::string_view text, toml::source_position position) {
  size_t offset = text.starts_with("\xef\xbb\xbf") ? 3 : 0;
  for (uint32_t line = 1; line < position.line; ++line) {
    offset = text.find('\n', offset);
    if (offset == text.npos) return offset;
    ++offset;
  }
  for (uint32_t column = 1; column < position.column; ++column) {
    if (offset == text.size()) return text.npos;
    ++offset;
    while (offset < text.size() && (uint8_t(text[offset]) & 0xc0) == 0x80) ++offset;
  }
  return offset;
}

bool WriteSettings(const std::filesystem::path& path,
                   std::span<const graphics_settings::ConfigValue> values, bool patches) {
  std::error_code error;
  std::string contents;
  const bool exists = std::filesystem::exists(path, error);
  if (error) return false;
  if (exists) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return false;
    contents.assign(std::istreambuf_iterator<char>(input), {});
    if (input.bad()) return false;
  }

  for (const auto& [key, value] : values) {
    const auto config = toml::parse(contents);
    const auto* section = patches ? config["patches"].as_table() : &config;
    if (const auto* entry = section ? section->get(key) : nullptr) {
      const size_t start = SourceOffset(contents, entry->source().begin);
      const size_t end = SourceOffset(contents, entry->source().end);
      if (start == contents.npos || end == contents.npos || end <= start) return false;
      contents.replace(start, end - start, value);
      continue;
    }
    const std::string line = std::string(key) + " = " + std::string(value) + "\n";
    if (!patches) {
      contents.insert(contents.starts_with("\xef\xbb\xbf") ? 3 : 0, line);
    } else if (section) {
      const size_t header = SourceOffset(contents, section->source().begin);
      if (header == contents.npos || contents[header] != '[') return false;
      const size_t newline = contents.find('\n', header);
      if (newline == contents.npos) contents += "\n" + line;
      else contents.insert(newline + 1, line);
    } else {
      if (config.contains("patches")) return false;
      contents += "\n[patches]\n" + line;
    }
  }
  (void)toml::parse(contents);

#ifdef _WIN32
  if (contents.size() > MAXDWORD) return false;
  static uint64_t sequence = 0;  // Serialized by WriteConfig.
  auto temporary = path;
  temporary += L".graphics-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
               std::to_wstring(GetTickCount64()) + L"-" + std::to_wstring(++sequence);
  HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr,
                            CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) return false;
  DWORD bytes_written = 0;
  const bool written = WriteFile(file, contents.data(), DWORD(contents.size()),
                                 &bytes_written, nullptr) &&
                       bytes_written == contents.size() && FlushFileBuffers(file);
  if (CloseHandle(file) && written &&
      MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
    return true;
  }
  std::filesystem::remove(temporary, error);
  return false;
#else
  std::string temporary = path.string() + ".graphics-XXXXXX";
  const int fd = mkstemp(temporary.data());
  if (fd < 0) return false;
  bool written = false;
  if (auto* file = fdopen(fd, "wb")) {
    written = std::fwrite(contents.data(), 1, contents.size(), file) == contents.size();
    written = std::fclose(file) == 0 && written;
  } else {
    close(fd);
  }
  if (written && exists) {
    const auto permissions = std::filesystem::status(path, error).permissions();
    if (!error) std::filesystem::permissions(temporary, permissions, error);
    written = !error;
  }
  if (written) {
    std::filesystem::rename(temporary, path, error);
    if (!error) return true;
  }
  std::filesystem::remove(temporary, error);
  return false;
#endif
}
}  // namespace

bool SaveResolution(uint32_t width, uint32_t height) {
  const bool original = !width && !height;
  if (!original && (width < 320 || height < 240 ||
      (!NativeTileBanks({width, height}) && (!AxisScale(width, 1280) || !AxisScale(height, 720))))) {
    return false;
  }
  const std::string value = original ? "" : std::to_string(width) + "x" + std::to_string(height);
  const std::string quoted = "'" + value + "'";
  const std::array settings{graphics_settings::ConfigValue{"scene_resolution", quoted}};
  if (!graphics_settings::WriteConfig(settings)) return false;
  rex::cvar::SetFlagByName("scene_resolution", value);
  REXSYS_INFO("[graphics options] Saved scene resolution '{}'", original ? "Original" : value);
  return true;
}
#endif
}  // namespace fable2::scene_resolution

#ifdef FABLE2_RUST_HOST
bool fable2::graphics_settings::WriteConfig(std::span<const ConfigValue> values, bool patches) {
  static std::mutex write_mutex;
  std::lock_guard lock(write_mutex);
  const char* filename = patches ? "fable2_config.toml" : "fable_2.toml";
  try {
    if (scene_resolution::WriteSettings(rex::filesystem::GetExecutableFolder() / filename,
                                        values, patches)) return true;
  } catch (const std::exception& error) {
    REXSYS_WARN("[graphics options] {}", error.what());
  }
  REXSYS_WARN("[graphics options] Could not save {}", filename);
  return false;
}
#endif

extern "C" void __imp__InitRenderSettings_8238DE58(PPCContext& ctx, uint8_t* base);

extern "C" void InitRenderSettings_8238DE58(PPCContext& __restrict ctx, uint8_t* base) {
  const uint32_t settings = ctx.r3.u32;
  __imp__InitRenderSettings_8238DE58(ctx, base);
  if (const auto& extent = fable2::scene_resolution::guest_extent) {
    REX_STORE_U32(settings + 148, extent->width);
    REX_STORE_U32(settings + 152, extent->height);
  }
  const uint32_t mode = REX_LOAD_U32(settings + 156);
  const uint32_t width = REX_LOAD_U32(settings + 148);
  const uint32_t height = REX_LOAD_U32(settings + 152);
  if (REXCVAR_GET(disable_msaa)) {
    REX_STORE_U32(settings + 156, 1u);
  }
  static int logged = 0;
  if (logged++ < 3)
    REXSYS_INFO("[msaa] render setup at 0x{:08X}: {}x{}, MSAA mode {} -> {}", settings, width,
              height, mode, REX_LOAD_U32(settings + 156));
}

// Fable chooses a 1280x720 D3D backbuffer independently of its scene settings.
// Set both dimensions before D3D builds the surfaces used for post-processing.
void fable2_set_present_extent(PPCRegister& parameters) {
  const auto& size = fable2::scene_resolution::guest_extent;
  uint8_t* base = fable2::patches::GuestBase();
  if (!base || !size) return;
  REX_STORE_U32(parameters.u32, size->width);
  REX_STORE_U32(parameters.u32 + 4, size->height);
}

// The presentation texture can already match while the active MSAA tile
// descriptor still describes a different world size. Run the game's existing
// device-resize path so geometry, depth, and their resolve textures agree.
bool fable2_scene_needs_resize(PPCRegister& descriptor, PPCRegister& requested) {
  uint8_t* base = fable2::patches::GuestBase();
  if (!base || !fable2::scene_resolution::guest_extent) return false;
  return REX_LOAD_U32(descriptor.u32 + 4) != REX_LOAD_U32(requested.u32) ||
         REX_LOAD_U32(descriptor.u32 + 8) != REX_LOAD_U32(requested.u32 + 4);
}

// The world colour and depth surfaces share tile memory. Two horizontal bands
// cover the native scene while preserving the game's terrain pass.
void fable2_native_tile_extent(PPCRegister& stack, PPCRegister& requested) {
  using namespace fable2::scene_resolution;
  uint8_t* base = fable2::patches::GuestBase();
  if (!base || !guest_extent || !native_tile_count) return;
  if (REX_LOAD_U32(requested.u32) != guest_extent->width ||
      REX_LOAD_U32(requested.u32 + 4) != guest_extent->height) return;
  const uint32_t minimum_height = NativeBandHeight(*guest_extent);
  const uint32_t planned_height = REX_LOAD_U32(stack.u32 + 84);
  if (planned_height < minimum_height) REX_STORE_U32(stack.u32 + 84, minimum_height);
}

bool fable2_native_surface_fits(PPCRegister& size, PPCRegister& stack, PPCRegister& format,
                               PPCRegister& width) {
  using namespace fable2::scene_resolution;
  uint8_t* base = fable2::patches::GuestBase();
  if (!base || !guest_extent || !native_tile_count || !format.u32) return false;
  const uint32_t start_tile = REX_LOAD_U32(stack.u32 + 80);
  return width.u32 >= guest_extent->width && width.u32 < guest_extent->width + 32 &&
         start_tile < 8192 && start_tile < native_tile_count && size.u32 > 2048 &&
         size.u32 <= native_tile_count - start_tile;
}

// The guest reserves this arena in KiB for the textures used by the
// post-processing chain. Match the reservation to the guest pixel count.
void fable2_native_texture_budget(PPCRegister& kib) {
  using namespace fable2::scene_resolution;
  if (!guest_extent || !native_tile_count) return;
  constexpr uint64_t original_pixels = 1120u * 720u;
  const uint64_t pixels = uint64_t(guest_extent->width) * guest_extent->height;
  if (pixels > original_pixels) {
    // This scratch pool shares the 512 MiB physical heap with the persistent
    // scene textures. At 4K the original area ratio requests a contiguous
    // 190 MiB allocation and leaves the guest with a null arena. A quarter
    // of guest physical memory leaves room for both pools and the world.
    constexpr uint64_t kMaxTextureScratchKiB = 128 * 1024;
    const uint64_t scaled = (uint64_t(kib.u32) * pixels + original_pixels - 1) / original_pixels;
    kib.u64 = std::min(scaled, kMaxTextureScratchKiB);
  }
}

// Preserve the extra descriptor address bit only in the extended host layout.
void fable2_native_descriptor_base(PPCRegister& packed, PPCRegister& tile) {
  if (fable2::scene_resolution::native_tile_count > 8192)
    packed.u64 |= tile.u32 & 0x1000u;
}

// GameFace lays out text in a fixed 720-line canvas. Its widget code sets both
// layout scales from the current backbuffer height. A taller backbuffer then
// moves centred labels upwards and offsets later spans before projection.
void fable2_gui_text_layout_scale(PPCRegister& scale) {
  using namespace fable2::scene_resolution;
  if (guest_extent) scale.f64 = 1.0;
}

// The bitmap-font draw consumes actual pixels. Apply the game's original
// height factor once, after it has laid out the spans in canvas coordinates.
void fable2_gui_text_pixel_scale(PPCRegister& scale) {
  using namespace fable2::scene_resolution;
  if (!guest_extent) return;
  // Same float operation as 0x822273AC, using the active GUI viewport height.
  uint8_t* base = fable2::patches::GuestBase();
  if (!base) return;
  constexpr uint32_t kUiBackbufferHeight = 0x834A5CDCu;
  const float ratio = static_cast<float>(REX_LOAD_U32(kUiBackbufferHeight)) * (1.0f / 720.0f);
  scale.f64 = static_cast<float>(scale.f64) * ratio;
}

// Loading art is laid out in a fixed 1280 by 720 canvas. Its projection,
// decoration anchors and text layout must use the same logical dimensions.
extern bool fable2_fit_stock_loading_canvas();
bool fable2_fixed_loading_canvas() {
  return fable2::scene_resolution::guest_extent.has_value() || fable2_fit_stock_loading_canvas();
}

void fable2_loading_canvas(PPCRegister& width, PPCRegister& height) {
  if (fable2_fixed_loading_canvas()) {
    width.u64 = 1280;
    height.u64 = 720;
  }
}

void fable2_loading_text_reference(PPCRegister& aspect, PPCRegister& widescreen) {
  if (fable2_fixed_loading_canvas())
    aspect.f64 = widescreen.u32 ? 16.f / 9.f : 4.f / 3.f;
}

void fable2_loading_glyph_width(PPCRegister& width, PPCRegister& scale) {
  if (fable2_fixed_loading_canvas()) width.f64 = float(width.f64 * scale.f64);
}

// This draw command stores a pixel origin and vertical glyph scale. Horizontal
// advances are expanded by the native font renderer at 0x82A5E858.
void fable2_loading_text_pixels(uint8_t* base, uint32_t descriptor, float aspect, bool fit) {
  const auto& size = fable2::scene_resolution::guest_extent;
  if (!size && !fable2_fit_stock_loading_canvas()) return;
  constexpr float authored = 16.f / 9.f;
  if (aspect <= 0) aspect = authored;
  // The native loader reads this pair when it constructs the text command.
  constexpr uint32_t kGuiBackbufferSize = 0x834A5CD8;
  const float height = float(size ? size->height : REX_LOAD_U32(kGuiBackbufferSize + 4));
  const float width = float(size ? size->width : REX_LOAD_U32(kGuiBackbufferSize));
  if (width <= 0 || height <= 0) return;
  const float scale_y = height / 720.f * (fit ? std::min(1.f, aspect / authored) : 1.f);
  const float scale_x = fit ? scale_y * (width / height) / aspect : width / 1280.f;
  const int32_t x = static_cast<int32_t>(REX_LOAD_U32(descriptor + 12));
  const int32_t y = static_cast<int32_t>(REX_LOAD_U32(descriptor + 16));
  REX_STORE_U32(descriptor + 12, int32_t(std::lround((x - 640.f) * scale_x + width * 0.5f)));
  REX_STORE_U32(descriptor + 16, int32_t(std::lround((y - 360.f) * scale_y + height * 0.5f)));
  const float glyph_scale = std::bit_cast<float>(REX_LOAD_U32(descriptor + 28));
  REX_STORE_U32(descriptor + 28, std::bit_cast<uint32_t>(glyph_scale * scale_y));
}
