#pragma once

#include <cstddef>
#include <cstdint>

namespace fable2::host {

struct Extent {
  uint32_t width, height;
};

struct Presentation {
  float aspect, reference;
  uint16_t width, height;
};

struct Binding {
  uint16_t vk = 0;
  uint16_t button = 0;
  char trigger = 0;
  int8_t axis = 0;
  int8_t axis_sign = 0;
  bool valid() const { return button != 0 || trigger != 0 || axis != 0; }
};

#ifdef FABLE2_RUST_HOST
struct StickDelta {
  int32_t x, y;
  bool clipped;
};

struct Delta {
  double x, y;
};

inline constexpr size_t kVelocityCapacity = 256;
struct VelocityWindow {
  struct Movement {
    int64_t start, end;
    int32_t dx, dy;
  };
  Movement events[kVelocityCapacity]{};
  size_t head = 0, count = 0;
};

struct FrameStats {
  int32_t percentile, longest;
  size_t hitches;
};

enum EditKind : uint32_t { kReplace, kInsert, kAppendSection };
struct SettingEdit {
  size_t start, end;
  EditKind kind;
  bool crlf;
};

extern "C" {
Presentation fable2_host_presentation(uint32_t width, uint32_t height,
                                      float forced, bool book, bool video);
Extent fable2_host_parse_resolution(const char* text, size_t length);
uint32_t fable2_host_axis_scale(uint32_t pixels, uint32_t limit);
size_t fable2_host_parse_bindings(
    const char* text, size_t length, Binding* output, size_t capacity,
    void* context, uint16_t (*resolve_key)(void*, const char*, size_t));
int32_t fable2_host_pad_combo(const char* text, size_t length);
size_t fable2_host_pad_combo_name(uint16_t mask, char* output, size_t capacity);
SettingEdit fable2_host_setting_edit(const char* text, size_t text_length,
                                     const char* section, size_t section_length,
                                     const char* key, size_t key_length);
StickDelta fable2_host_mouse_to_stick(int32_t dx, int32_t dy, int32_t scale);
void fable2_host_velocity_add(VelocityWindow*, int64_t start, int64_t end,
                              int32_t dx, int32_t dy);
Delta fable2_host_velocity_sum(VelocityWindow*, int64_t now, int64_t window);
Delta fable2_host_velocity_to_stick(double x, double y, double seconds,
                                    int32_t scale);
bool fable2_host_save_png(const char* path, size_t path_length, uint32_t width,
                          uint32_t height, const uint8_t* rgb);
bool fable2_host_sha256(const char* path, size_t length, char* output);
FrameStats fable2_host_frame_stats(int32_t* intervals, size_t length);
}
#endif

}  // namespace fable2::host
