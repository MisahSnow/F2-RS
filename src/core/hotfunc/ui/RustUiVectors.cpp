#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiScriptFrame.h"

#include <array>
#include <bit>
#include <cmath>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiVectors.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(sub_8219EC50);
DECLARE_REX_FUNC(sub_82BB5BD0);
DECLARE_REX_FUNC(sub_82BBC658);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess12_82BB5C30);
DECLARE_REX_FUNC(sub_82BBB108);
DECLARE_REX_FUNC(sub_82BBB168);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess_82BC6558);
DECLARE_REX_FUNC(ProcessAndHashString2_821E1408);
DECLARE_REX_FUNC(__savefpr_16);
DECLARE_REX_FUNC(__restfpr_16);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(ProcessAndDispatchByType_82BC5FF0);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(DispatchValue_821CF230);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ProcessAndGetPointerAndProcess_821885C0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess342_82BC5C08);
DECLARE_REX_FUNC(__savefpr_14);
DECLARE_REX_FUNC(__restfpr_14);
DECLARE_REX_FUNC(ProcessAndHashAndAppend_82BC6C30);
DECLARE_REX_FUNC(ProcessApply_8227B7E0);
DECLARE_REX_FUNC(ComputeStringHash_82BC5EB0);
DECLARE_REX_FUNC(GrowAndZeroBuffer_82BC55B8);
DECLARE_REX_FUNC(ProcessDispatchLoop_8229A518);
DECLARE_REX_FUNC(ProcessAndCountAndProcess_82BC7060);

namespace {

using fable2::ui::kScriptConstants;
using fable2::ui::kMissing;
constexpr int64_t kMathConstants = -2113273856;
constexpr uint32_t kVectorEpsilon = static_cast<uint32_t>(kScriptConstants + 2360);
constexpr uint32_t kUnit = static_cast<uint32_t>(kMathConstants - 27456);
constexpr uint32_t kCompareEpsilon = static_cast<uint32_t>(kMathConstants - 25888);

using Vector = std::array<double, 3>;
struct Components { Vector value; };
struct Comparison { double left, right, delta, limit; uint32_t visited; bool equal; };
struct Metric {
  Vector left, right, delta;
  double y_product, second_product, squared, length;
};
struct Normalized {
  Vector original, value;
  double squared, xy_squared, tolerance, unit, difference, length, factor;
  uint8_t stage;
};
struct Transform {
  Vector original;
  std::array<Vector, 3> row;
  Vector seed, partial, linear, translation, value;
};
struct VectorChange { Vector left, right, intermediate, value; };
struct RotationInputs { double x, y, z, z_squared, horizontal_squared, horizontal; };
struct RotationAngles { double yaw, roll; };
enum class Change : uint8_t { Add, Subtract, Scale, Interpolate, Minimum, Maximum };
enum class MetricKind : uint8_t { Length, Dot, Distance };

struct ScriptVectorType {
  PPCFunc* check;
  PPCFunc* allocate;
  int32_t format_offset;
};

constexpr ScriptVectorType kVector{sub_82BB5BD0, ProcessAndDispatchAndProcess12_82BB5C30, -9812};
constexpr ScriptVectorType kRotation{sub_82BBB108, sub_82BBB168, -8144};

enum class MatrixEdit { SetDiagonal, SetOffset, Translate, Scale, Rotate };
enum class MatrixEditArguments : uint8_t { Vector, Scalars, Invalid };
struct BasisScale { std::array<Vector, 3> factors, original, result; };
struct MatrixRotation { Vector angles; double factor; std::array<uint64_t, 2> packed; uint32_t dispatch; };
struct MatrixComposition { std::array<double, 14> volatile_floats; };
struct MatrixComponents { Vector left, right, result; };
struct Transposed { std::array<double, 6> lower, upper; };
struct Determinant {
  std::array<Vector, 3> rows;
  std::array<double, 6> products;
  double value, zero, positive, negative, last_term, epsilon, spread, ratio;
  bool tested_epsilon, skip_inversion;
};
struct MatrixInverse { std::array<Vector, 3> basis; Vector offset, y_terms, xy_terms; };
struct ScriptValue { uint32_t payload, kind; };
struct MatrixFormatResult { double last; uint64_t next; };
struct MatrixConstructor { int64_t key_page, key, constructor; uint32_t key_length; };
struct MatrixRegistration { std::array<MatrixConstructor, 4> constructors; };
struct MatrixRegistryEntry { uint32_t name, callback; };
struct MatrixRegistrationArguments { uint32_t bottom, top; uint64_t object, key, value; };

extern "C" {
BasisScale fable2_ui_matrix_scale_basis(uint8_t*, uint32_t, uint32_t);
MatrixEditArguments fable2_ui_matrix_edit_arguments(int32_t);
MatrixRotation fable2_ui_matrix_prepare_rotation(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
MatrixComposition fable2_ui_matrix_compose(uint8_t*, uint32_t, uint32_t, uint32_t);
MatrixComponents fable2_ui_matrix_components(uint8_t*, uint32_t, uint32_t, const double*, bool, bool);
Transposed fable2_ui_matrix_transpose(uint8_t*, uint32_t);
uint64_t fable2_ui_matrix_return_number(uint8_t*, uint32_t, double);
Determinant fable2_ui_matrix_determinant(uint8_t*, uint32_t, uint32_t, uint32_t);
MatrixInverse fable2_ui_matrix_write_inverse(uint8_t*, uint32_t, uint32_t, uint32_t, const Determinant*);
MatrixFormatResult fable2_ui_matrix_format_elements(uint8_t*, uint32_t, uint32_t);
const MatrixRegistration* fable2_ui_matrix_constructors();
MatrixRegistryEntry fable2_ui_matrix_registry_entry(uint8_t*, uint32_t);
MatrixRegistrationArguments fable2_ui_matrix_registration_arguments(uint8_t*, uint32_t, uint64_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
ScriptValue fable2_ui_copy_script_value(uint8_t*, uint32_t, uint32_t);
Comparison fable2_ui_math_compare(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
Metric fable2_ui_vector_metric(uint8_t*, uint32_t, uint32_t, MetricKind, bool);
Normalized fable2_ui_vector_normalize(uint8_t*, uint32_t, uint32_t, uint32_t);
Transform fable2_ui_vector_transform(uint8_t*, uint32_t, uint32_t);
Components fable2_ui_vector_copy(uint8_t*, uint32_t, uint32_t);
void fable2_ui_vector_component(uint8_t*, uint32_t, uint32_t, double);
VectorChange fable2_ui_vector_change(uint8_t*, uint32_t, uint32_t, double, Change, uint32_t, bool, bool);
VectorChange fable2_ui_vector_cross(uint8_t*, uint32_t, uint32_t);
Components fable2_ui_vector_format_args(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_vector_push_scalar(uint8_t*, uint32_t, uint32_t, uint32_t);
double fable2_ui_read_float(const uint8_t*);
RotationInputs fable2_ui_rotation_direction_inputs(uint8_t*, uint32_t);
RotationAngles fable2_ui_rotation_from_angles(uint8_t*, uint32_t, double, double, uint32_t);
}

struct VectorCall : fable2::ui::ScriptFrame {
  void FirstVector(uint32_t resume, PPCFunc* getter = sub_82BB5BD0) const {
    ctx.r31.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 1, getter, resume);
  }

  void TwoArguments(uint32_t first, uint32_t second, PPCFunc* second_getter = sub_82BB5BD0,
                    PPCFunc* first_getter = sub_82BB5BD0) const {
    FirstVector(first, first_getter);
    ctx.r30.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 2, second_getter, second);
  }

  void ReturnNumber(uint32_t vector, double value) const {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r9.u64 = 3;
    ctx.r11.u64 = vector;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = fable2_ui_vector_push_scalar(
        base, ctx.r31.u32, std::bit_cast<uint32_t>(static_cast<float>(value)), ctx.r9.u32);
    ctx.r8.u64 = ctx.r11.u64 + 8;
  }

  void Allocate(PPCFunc* allocator, uint32_t resume) const {
    ctx.r3.u64 = ctx.r31.u64;
    Call(allocator, resume);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.u64 = ctx.r1.u64 + 80;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    ctx.r3.u64 = 1;
  }

  void CompareVector() const {
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_math_compare(base, ctx.r3.u32, ctx.r4.u32, kCompareEpsilon, false);
    ctx.f0.f64 = result.limit;
    ctx.cr6.compare(std::abs(result.delta), result.limit);
    if (result.visited == 1) {
      ctx.f13.f64 = result.right;
      ctx.f12.f64 = result.delta;
      ctx.f11.f64 = std::abs(result.delta);
    } else {
      ctx.f13.f64 = result.left;
      ctx.f12.f64 = result.right;
      ctx.f11.f64 = result.delta;
      ctx.f10.f64 = std::abs(result.delta);
    }
    ctx.r11.u64 = result.equal;
    ctx.r3.u64 = result.equal;
  }

  void CompareMatrix() const {
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_math_compare(base, ctx.r3.u32, ctx.r4.u32, kCompareEpsilon, true);
    const uint32_t last = result.visited - 1;
    ctx.r8.u64 = ctx.r3.u64 - ctx.r4.u64;
    ctx.r4.u64 += (last / 4) * 16;
    ctx.r11.u64 = ctx.r4.u64 + (last % 4 + result.equal) * 4;
    ctx.r9.u64 = last / 4 + result.equal;
    ctx.r10.u64 = last % 4 + result.equal;
    ctx.f0.f64 = result.limit;
    ctx.f13.f64 = result.left;
    ctx.f12.f64 = result.right;
    ctx.f11.f64 = result.delta;
    ctx.f10.f64 = std::abs(result.delta);
    if (result.equal) {
      ctx.r4.u64 += 16;
      ctx.cr6.compare<int32_t>(4, 4, ctx.xer);
    } else {
      ctx.cr6.compare(ctx.f10.f64, ctx.f0.f64);
    }
    ctx.r3.u64 = result.equal;
  }

  void NormalizeVector() const {
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_normalize(base, ctx.r3.u32, kVectorEpsilon, kUnit);
    ctx.r11.s64 = result.stage ? kMathConstants : kScriptConstants;
    ctx.f13.f64 = result.original[0];
    ctx.f12.f64 = result.original[1];
    ctx.f11.f64 = result.original[2];
    ctx.f0.f64 = result.squared;
    ctx.f10.f64 = result.tolerance;
    ctx.f9.f64 = result.xy_squared;
    ctx.cr6.compare(result.squared, result.tolerance);
    if (!result.stage) return;
    ctx.f9.f64 = result.unit;
    ctx.f8.f64 = result.difference;
    ctx.f7.f64 = std::abs(result.difference);
    ctx.cr6.compare(ctx.f7.f64, result.tolerance);
    if (result.stage != 2) return;
    ctx.f0.f64 = result.length;
    ctx.f10.f64 = result.factor;
    ctx.f9.f64 = result.value[0];
    ctx.f8.f64 = result.value[1];
    ctx.f7.f64 = result.value[2];
  }

  void TransformVector() const {
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_transform(base, ctx.r3.u32, ctx.r4.u32);
    ctx.f0.f64 = result.value[0];
    ctx.f1.f64 = result.translation[0];
    ctx.f2.f64 = result.linear[2];
    ctx.f3.f64 = result.linear[2];
    ctx.f4.f64 = result.linear[1];
    ctx.f5.f64 = result.partial[2];
    ctx.f6.f64 = result.seed[2];
    ctx.f7.f64 = result.row[2][1];
    ctx.f8.f64 = result.original[0];
    ctx.f9.f64 = result.row[2][0];
    ctx.f10.f64 = result.value[2];
    ctx.f11.f64 = result.translation[2];
    ctx.f12.f64 = result.value[1];
    ctx.f13.f64 = result.translation[1];
  }

  void CopyBinding(uint32_t first, uint32_t second, const ScriptVectorType& type = kVector) const {
    EnterInline(112, true);
    TwoArguments(first, second, type.check, type.check);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r30.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.fpscr.disableFlushMode();
      const auto copied = fable2_ui_vector_copy(base, ctx.r30.u32, ctx.r3.u32).value;
      ctx.f0.f64 = copied[0];
      ctx.f13.f64 = copied[1];
      ctx.f12.f64 = copied[2];
    }
    ReturnSelf(ctx.r31.u32);
    LeaveInline(112, true);
  }

  void SetBinding(uint32_t first, uint32_t number, const ScriptVectorType& type = kVector) const {
    EnterInline(112, true);
    FirstVector(first, type.check);
    ctx.r30.u64 = ctx.r3.u64;
    for (uint32_t axis = 0; axis != 3; ++axis) {
      Argument(ctx.r31.u64, axis + 2, ProcessAndGetPointerAndProcess_821885C0, number + 16 * axis);
      ctx.fpscr.disableFlushMode();
      fable2_ui_vector_component(base, ctx.r30.u32, axis, ctx.f1.f64);
    }
    ReturnSelf(ctx.r31.u32);
    LeaveInline(112, true);
  }

  void BinaryBinding(uint32_t first, uint32_t second, Change operation,
                  const ScriptVectorType& type = kVector) const {
    EnterInline(112, true);
    TwoArguments(first, second, type.check, type.check);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_change(
        base, ctx.r30.u32, ctx.r3.u32, 0, operation, ctx.r30.u32, true, true);
    ctx.f0.f64 = result.left[0];
    ctx.f13.f64 = result.left[1];
    ctx.f12.f64 = result.left[2];
    ctx.f11.f64 = result.right[0];
    ctx.f9.f64 = result.right[1];
    ctx.f7.f64 = result.right[2];
    ctx.f10.f64 = result.value[0];
    ctx.f8.f64 = result.value[1];
    ctx.f6.f64 = result.value[2];
    ReturnSelf(ctx.r31.u32);
    LeaveInline(112, true);
  }

  void NewBinaryBinding(uint32_t prologue, uint32_t first, uint32_t second,
                        uint32_t allocate, Change operation,
                  const ScriptVectorType& type = kVector) const {
    Enter(__savegprlr_29, prologue, 128);
    TwoArguments(first, second, type.check, type.check);
    ctx.r29.u64 = ctx.r3.u64;
    Allocate(type.allocate, allocate);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_change(
        base, ctx.r30.u32, ctx.r29.u32, 0, operation, ctx.r11.u32, !ctx.cr6.eq, false);
    const bool adding = operation == Change::Add;
    ctx.f0.f64 = result.value[0];
    ctx.f13.f64 = result.value[1];
    ctx.f12.f64 = result.value[2];
    ctx.f11.f64 = adding ? result.left[1] : result.right[1];
    ctx.f10.f64 = adding ? result.right[2] : result.left[2];
    ctx.f9.f64 = adding ? result.left[2] : result.right[2];
    Leave(__restgprlr_29, 128);
  }

  void ScaleBinding(uint32_t first, uint32_t number, const ScriptVectorType& type = kVector) const {
    EnterInline(112, true);
    TwoArguments(first, number, ProcessAndGetPointerAndProcess_821885C0, type.check);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_change(
        base, ctx.r30.u32, 0, ctx.f1.f64, Change::Scale, ctx.r30.u32, true, false);
    ctx.f0.f64 = result.left[0];
    ctx.f13.f64 = result.left[1];
    ctx.f12.f64 = result.left[2];
    ctx.f11.f64 = result.value[0];
    ctx.f10.f64 = result.value[1];
    ctx.f9.f64 = result.value[2];
    ReturnSelf(ctx.r31.u32);
    LeaveInline(112, true);
  }

  void NewScaleBinding(uint32_t first, uint32_t number, uint32_t allocate,
                  const ScriptVectorType& type = kVector) const {
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 32, ctx.f31.u64);
    EnterInline(128, true);
    TwoArguments(first, number, ProcessAndGetPointerAndProcess_821885C0, type.check);
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = ctx.f1.f64;
    Allocate(type.allocate, allocate);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_change(
        base, ctx.r30.u32, 0, ctx.f31.f64, Change::Scale, ctx.r11.u32, !ctx.cr6.eq, false);
    ctx.f0.f64 = result.value[0];
    ctx.f13.f64 = result.value[1];
    ctx.f12.f64 = result.value[2];
    LeaveInline(128, true);
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 32);
  }

  void EqualBinding(uint32_t first, uint32_t second, uint32_t compare,
                  const ScriptVectorType& type = kVector) const {
    EnterInline(112, true);
    TwoArguments(first, second, type.check, type.check);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    Call(sub_82BB2D38, compare);
    ctx.r9.u64 = ctx.r3.u32 & 0xff;
    ctx.r8.u64 = 1;
    ctx.r7.u64 = std::countl_zero(ctx.r9.u32);
    ctx.r6.u64 = ctx.r9.u32 == 0;
    ctx.r5.u64 = ctx.r9.u32 != 0;
    ctx.r11.u64 = fable2_ui_vector_push_scalar(base, ctx.r31.u32, ctx.r5.u32, ctx.r8.u32);
    ctx.r4.u64 = ctx.r11.u64 + 8;
    ctx.r3.u64 = 1;
    LeaveInline(112, true);
  }

  void DotBinding(uint32_t first, uint32_t second) const {
    EnterInline(112, true);
    TwoArguments(first, second);
    ctx.fpscr.disableFlushMode();
    const auto value = fable2_ui_vector_metric(base, ctx.r30.u32, ctx.r3.u32, MetricKind::Dot, false);
    ctx.f0.f64 = value.left[1];
    ctx.f13.f64 = value.left[2];
    ctx.f12.f64 = value.left[0];
    ctx.f11.f64 = value.right[1];
    ctx.f10.f64 = value.y_product;
    ctx.f9.f64 = value.right[2];
    ctx.f8.f64 = value.right[0];
    ctx.f7.f64 = value.second_product;
    ctx.f6.f64 = value.squared;
    ReturnNumber(ctx.r3.u32, value.squared);
    LeaveInline(112, true);
  }

  void CrossBinding(uint32_t first, uint32_t second) const {
    EnterInline(112, true);
    TwoArguments(first, second);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_cross(base, ctx.r30.u32, ctx.r3.u32);
    ctx.f0.f64 = result.left[2];
    ctx.f13.f64 = result.left[0];
    ctx.f12.f64 = result.left[1];
    ctx.f11.f64 = result.right[0];
    ctx.f10.f64 = result.right[2];
    ctx.f8.f64 = result.right[1];
    ctx.f9.f64 = result.intermediate[2];
    ctx.f7.f64 = result.intermediate[1];
    ctx.f6.f64 = result.intermediate[0];
    ctx.f3.f64 = result.value[0];
    ctx.f4.f64 = result.value[1];
    ctx.f5.f64 = result.value[2];
    ReturnSelf(ctx.r31.u32);
    LeaveInline(112, true);
  }

  void NormalizeBinding(uint32_t first, uint32_t normalize) const {
    EnterInline(96, false);
    FirstVector(first);
    Call(sub_82BB2D98, normalize);
    ReturnSelf(ctx.r31.u32);
    LeaveInline(96, false);
  }

  void LengthBinding(uint32_t first, bool root) const {
    EnterInline(96, false);
    FirstVector(first);
    ctx.fpscr.disableFlushMode();
    const auto value = fable2_ui_vector_metric(base, ctx.r3.u32, 0, MetricKind::Length, root);
    ctx.f0.f64 = value.left[1];
    ctx.f12.f64 = value.left[0];
    ctx.f11.f64 = value.left[2];
    ctx.f13.f64 = value.y_product;
    ctx.f10.f64 = value.second_product;
    ctx.f9.f64 = value.squared;
    if (root) ctx.f8.f64 = value.length;
    ReturnNumber(ctx.r3.u32, value.length);
    LeaveInline(96, false);
  }

  void DistanceBinding(uint32_t first, uint32_t second, bool root) const {
    EnterInline(112, true);
    TwoArguments(first, second);
    ctx.fpscr.disableFlushMode();
    const auto value = fable2_ui_vector_metric(base, ctx.r30.u32, ctx.r3.u32, MetricKind::Distance, root);
    ctx.f0.f64 = value.left[1];
    ctx.f13.f64 = value.left[0];
    ctx.f12.f64 = value.left[2];
    ctx.f11.f64 = value.right[1];
    ctx.f9.f64 = value.right[0];
    ctx.f7.f64 = value.right[2];
    ctx.f10.f64 = value.delta[1];
    ctx.f8.f64 = value.delta[0];
    ctx.f6.f64 = value.delta[2];
    ctx.f5.f64 = value.y_product;
    ctx.f4.f64 = value.second_product;
    ctx.f3.f64 = value.squared;
    if (root) ctx.f2.f64 = value.length;
    ReturnNumber(ctx.r3.u32, value.length);
    LeaveInline(112, true);
  }

  void BoundsBinding(uint32_t first, uint32_t second, Change operation) const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    Argument(ctx.r30.u64, 1, sub_82BB5BD0, first);
    ctx.r31.u64 = ctx.r3.u64;
    Argument(ctx.r30.u64, 2, sub_82BB5BD0, second);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_change(
        base, ctx.r31.u32, ctx.r3.u32, 0, operation, ctx.r31.u32, true, true);
    ctx.f0.f64 = result.value[2];
    ctx.f13.f64 = result.right[2];
    ReturnSelf(ctx.r30.u32);
    LeaveInline(112, true);
  }

  void InterpolateBinding(uint32_t prologue, uint32_t first, uint32_t second, uint32_t number) const {
    Enter(__savegprlr_29, prologue, 112);
    TwoArguments(first, second);
    ctx.r29.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 3, ProcessAndGetPointerAndProcess_821885C0, number);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_vector_change(
        base, ctx.r30.u32, ctx.r29.u32, ctx.f1.f64, Change::Interpolate, ctx.r30.u32, true, true);
    ctx.f0.f64 = result.right[0];
    ctx.f13.f64 = result.left[0];
    ctx.f12.f64 = result.intermediate[0];
    ctx.f11.f64 = result.left[1];
    ctx.f10.f64 = result.left[2];
    ctx.f9.f64 = result.value[0];
    ctx.f8.f64 = result.right[1];
    ctx.f7.f64 = result.intermediate[1];
    ctx.f6.f64 = result.value[1];
    ctx.f5.f64 = result.right[2];
    ctx.f4.f64 = result.intermediate[2];
    ctx.f3.f64 = result.value[2];
    ReturnSelf(ctx.r31.u32);
    Leave(__restgprlr_29, 112);
  }

  void TransformBinding(uint32_t first, uint32_t second, uint32_t transform) const {
    EnterInline(112, true);
    TwoArguments(first, second, sub_82BBC658);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(sub_82BB2E00, transform);
    ReturnSelf(ctx.r31.u32);
    LeaveInline(112, true);
  }

  static constexpr int64_t kIdentityBase = -2092171264;
  static constexpr int64_t kIdentity = kIdentityBase - 6944;
  static constexpr int64_t kArgumentError = -2112880640;

  void ScaleBasis() const {
    ctx.fpscr.disableFlushMode();
    const auto value = fable2_ui_matrix_scale_basis(base, ctx.r3.u32, ctx.r4.u32);
    ctx.f11.f64 = value.result[1][2];
    ctx.f10.f64 = value.original[2][0];
    ctx.f9.f64 = value.factors[2][0];
    ctx.f8.f64 = value.result[2][0];
    ctx.f7.f64 = value.original[2][1];
    ctx.f6.f64 = value.factors[2][1];
    ctx.f5.f64 = value.result[2][1];
    ctx.f4.f64 = value.original[2][2];
    ctx.f3.f64 = value.factors[2][2];
    ctx.f2.f64 = value.result[2][2];
    ctx.f1.f64 = value.factors[1][1];
    ctx.f0.f64 = value.result[1][1];
    ctx.f13.f64 = value.original[1][2];
    ctx.f12.f64 = value.factors[1][2];
  }

  void InvertAffine() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.r12.u64 = ctx.r1.u64 - 24;
    Call(__savefpr_16, 0x82BB3758);
    Frame(304);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kMathConstants;
    ctx.r30.s64 = kMathConstants - 27456;
    ctx.fpscr.disableFlushMode();
    constexpr int64_t epsilon_base = -2113929216;
    const auto determinant = fable2_ui_matrix_determinant(
        base, ctx.r31.u32, ctx.r30.u32 - 12, static_cast<uint32_t>(epsilon_base + 3100));
    ctx.f0.f64 = determinant.zero;
    ctx.f11.f64 = determinant.positive;
    ctx.f12.f64 = determinant.negative;
    ctx.f13.f64 = determinant.last_term;
    ctx.cr6.compare(determinant.value, determinant.zero);
    if (determinant.tested_epsilon) {
      ctx.r11.s64 = epsilon_base;
      ctx.f13.f64 = determinant.spread;
      ctx.f0.f64 = determinant.epsilon;
      ctx.f12.f64 = determinant.ratio;
      ctx.f11.f64 = std::abs(determinant.ratio);
      ctx.cr6.compare(ctx.f11.f64, determinant.epsilon);
    }
    if (!determinant.skip_inversion) {
      ctx.r11.s64 = kIdentityBase;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      ctx.r4.s64 = kIdentity;
      ctx.r5.u64 = 64;
      Call(MemCpy_SdkRuntime_82CA2C60, 0x82BB3888);
      ctx.fpscr.disableFlushMode();
      const auto inverse = fable2_ui_matrix_write_inverse(
          base, ctx.r31.u32, ctx.r1.u32 + 80, ctx.r30.u32, &determinant);
      ctx.f0.f64 = inverse.basis[0][0];
      ctx.f2.f64 = inverse.offset[2];
      ctx.f3.f64 = inverse.offset[1];
      ctx.f4.f64 = inverse.offset[0];
      ctx.f5.f64 = inverse.xy_terms[2];
      ctx.f6.f64 = inverse.basis[2][1];
      ctx.f7.f64 = inverse.xy_terms[1];
      ctx.f8.f64 = inverse.xy_terms[0];
      ctx.f9.f64 = inverse.basis[2][2];
      ctx.f10.f64 = inverse.basis[0][2];
      ctx.f11.f64 = inverse.y_terms[2];
      ctx.f12.f64 = inverse.y_terms[1];
      ctx.f13.f64 = inverse.basis[2][0];
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r5.u64 = 64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(MemCpy_SdkRuntime_82CA2C60, 0x82BB3970);
    }
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = determinant.value;
    ctx.r1.u64 += 304;
    ctx.r12.u64 = ctx.r1.u64 - 24;
    Call(__restfpr_16, 0x82BB3980);
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void MatrixArgumentError(uint32_t resume) const {
    ctx.r11.s64 = kArgumentError;
    ctx.r4.s64 = kArgumentError - 10060;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess154_82BC6A18, resume);
  }

  void MatrixAssign() const {
    EnterInline(128, true);
    FirstVector(0x82BBBB20, sub_82BBC658);
    ctx.r30.u64 = ctx.r3.u64;
    const auto stack = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r9.u64 = stack.delta;
    ctx.r10.u64 = stack.top;
    ctx.r11.u64 = stack.bottom;
    ctx.r8.u64 = ctx.r9.u32 & ~7u;
    ctx.cr6.compare<int32_t>(ctx.r8.s32, 136, ctx.xer);
    if (!ctx.cr6.eq) MatrixArgumentError(0x82BBBB4C);
    for (uint32_t i = 0; i < 16; ++i) {
      Argument(ctx.r31.u64, i + 2, ProcessAndGetPointerAndProcess_821885C0, 0x82BBBB58 + i * 16);
      ctx.fpscr.disableFlushMode();
      fable2_ui_vector_component(base, ctx.r30.u32, i, ctx.f1.f64);
    }
    ReturnSelf(ctx.r31.u32);
    LeaveInline(128, true);
  }

  void RegisterMatrix() const {
    Enter(__savegprlr_29, 0x82BBB3B0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kArgumentError;
    ctx.r4.s64 = kArgumentError - 7976;
    const auto original = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = original.bottom;
    ctx.r9.u64 = original.top;
    ctx.r8.u64 = original.delta;
    ctx.xer.ca = original.carry;
    ctx.r29.s64 = original.count;
    Call(ProcessAndHashAndAppend_82BC6C30, 0x82BBB3D4);

    ctx.r7.s64 = kArgumentError;
    ctx.r30.s64 = kArgumentError - 7944;
    RegisterMatrixMethods();

    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BBB424);
    RegisterMatrixConstructors();

    ctx.r10.s64 = kArgumentError;
    ctx.r8.s64 = kArgumentError;
    ctx.r5.s64 = kArgumentError - 7964;
    ctx.r4.s64 = kArgumentError - 7984;
    ctx.r6.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndCountAndProcess_82BC7060, 0x82BBB5B4);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BBB5C0);
    Leave(__restgprlr_29, 112);
  }

  void RegisterMatrixMethods() const {
    auto method = fable2_ui_matrix_registry_entry(base, ctx.r30.u32);
    ctx.r11.u64 = method.name;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    while (method.name != 0) {
      ctx.r5.u64 = 0;
      ctx.r4.u64 = method.callback;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessApply_8227B7E0, 0x82BBB3F8);
      ctx.r4.s64 = -2;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = fable2_ui_matrix_registry_entry(base, ctx.r30.u32).name;
      Call(ComputeStringHash_82BC5EB0, 0x82BBB408);
      ctx.r30.u64 += 8;
      method = fable2_ui_matrix_registry_entry(base, ctx.r30.u32);
      ctx.r11.u64 = method.name;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
  }

  void RegisterMatrixConstructors() const {
    static constexpr int64_t kConstructorCode = -2101608448;
    struct Resume { uint32_t key, allocate, assign; };
    static constexpr std::array<Resume, 4> kResume{{
        {0x82BBB434, 0x82BBB448, 0x82BBB478},
        {0x82BBB498, 0x82BBB4AC, 0x82BBB4D4},
        {0x82BBB4F4, 0x82BBB508, 0x82BBB530},
        {0x82BBB550, 0x82BBB564, 0x82BBB58C},
    }};
    const auto& constructors = fable2_ui_matrix_constructors()->constructors;
    for (size_t i = 0; i < constructors.size(); ++i) {
      const auto& entry = constructors[i];
      const auto& resume = kResume[i];
      if (i == 0) {
        ctx.r11.s64 = entry.key_page;
      } else {
        ctx.r10.s64 = entry.key_page;
        ctx.r3.u64 = ctx.r31.u64;
      }
      ctx.r4.s64 = entry.key;
      ctx.r5.u64 = entry.key_length;
      Call(InsertHashEntry_8219CDA8, resume.key);
      if (i == 0) {
        ctx.r10.s64 = kConstructorCode;
      } else {
        ctx.r8.s64 = kConstructorCode;
      }
      ctx.r4.s64 = entry.constructor;
      ctx.r5.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessApply_8227B7E0, resume.allocate);

      if (i == 0) ctx.r30.s64 = kMissing;
      const auto args = fable2_ui_matrix_registration_arguments(base, ctx.r31.u32, ctx.r30.u64);
      ctx.r10.u64 = args.object;
      ctx.r11.u64 = args.top;
      ctx.cr6.compare<uint32_t>(args.bottom, args.top, ctx.xer);
      ctx.r6.u64 = args.value;
      ctx.r5.u64 = args.key;
      ctx.r4.u64 = args.object;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessDispatchLoop_8229A518, resume.assign);
      ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
      ctx.r11.u64 = ctx.r9.u64 + 16;
    }
  }

  void MakeMatrix() const {
    Enter(__savegprlr_29, 0x82BBB5D0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = 64;
    const auto stack = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.top;
    ctx.r10.u64 = stack.bottom;
    ctx.r9.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r30.s64 = stack.count;
    Call(ProcessAndDispatchAndProcess_82BC6558, 0x82BBB5F0);
    ctx.r8.s64 = kArgumentError;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r5.s64 = ctx.r8.s64 - 7976;
    ctx.r4.s64 = -10000;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, 0x82BBB608);
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchByType_82BC5FF0, 0x82BBB614);
    const auto input = fable2::ui::fable2_ui_script_constructor_args(base, ctx.r31.u32, static_cast<uint32_t>(kMissing));
    ctx.r7.u64 = input.top;
    ctx.cr6.compare<uint32_t>(input.bottom, input.top, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.s64 = kMissing;
    }
    ctx.r10.u64 = std::countl_zero(static_cast<uint32_t>(input.first_type - 5));
    ctx.r11.u64 = input.expects_copy;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kIdentityBase;
      ctx.r5.u64 = 64;
      ctx.r4.s64 = kIdentity;
      ctx.r3.u64 = ctx.r29.u64;
      Call(MemCpy_SdkRuntime_82CA2C60, 0x82BBB668);
    } else {
      ctx.r4.u64 = ctx.r11.u64 + 1;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r4.s32, ctx.xer);
      if (ctx.cr6.eq) {
        Call(sub_82BBC658, 0x82BBB688);
        ctx.r4.u64 = ctx.r3.u64;
        ctx.r5.u64 = 64;
        ctx.r3.u64 = ctx.r29.u64;
        Call(MemCpy_SdkRuntime_82CA2C60, 0x82BBB698);
      } else {
        MatrixArgumentError(0x82BBB6B0);
      }
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_29, 128);
  }

  void MatrixCopy(bool identity) const {
    const uint32_t frame = identity ? 96 : 112;
    EnterInline(frame, !identity);
    if (identity) {
      FirstVector(0x82BBC07C, sub_82BBC658);
      ctx.r11.s64 = kIdentityBase;
      ctx.r4.s64 = kIdentity;
    } else {
      TwoArguments(0x82BBBA90, 0x82BBBAA0, sub_82BBC658, sub_82BBC658);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r30.u64;
    }
    ctx.r5.u64 = 64;
    Call(MemCpy_SdkRuntime_82CA2C60, identity ? 0x82BBC08C : 0x82BBBAB0);
    ReturnSelf(ctx.r31.u32);
    LeaveInline(frame, !identity);
  }

  void MatrixCompose() const {
    EnterInline(112, true);
    TwoArguments(0x82BBC1C0, 0x82BBC1D0, sub_82BBC658, sub_82BBC658);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.lr = 0x82BBC1DC;
    ComposeMatrix();
    ReturnSelf(ctx.r31.u32);
    LeaveInline(112, true);
  }

  void ComposeMatrix() const {
    REX_STORE_U32(ctx.r1.u32 - 8, static_cast<uint32_t>(ctx.lr));
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.r12.u64 = ctx.r1.u64 - 16;
    Call(__savefpr_14, 0x8229DBEC);
    Frame(336);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.fpscr.disableFlushMode();
    const auto composition = fable2_ui_matrix_compose(base, ctx.r31.u32, ctx.r4.u32, ctx.r1.u32);
    ctx.f0.f64 = composition.volatile_floats[0];
    ctx.f1.f64 = composition.volatile_floats[1];
    ctx.f2.f64 = composition.volatile_floats[2];
    ctx.f3.f64 = composition.volatile_floats[3];
    ctx.f4.f64 = composition.volatile_floats[4];
    ctx.f5.f64 = composition.volatile_floats[5];
    ctx.f6.f64 = composition.volatile_floats[6];
    ctx.f7.f64 = composition.volatile_floats[7];
    ctx.f8.f64 = composition.volatile_floats[8];
    ctx.f9.f64 = composition.volatile_floats[9];
    ctx.f10.f64 = composition.volatile_floats[10];
    ctx.f11.f64 = composition.volatile_floats[11];
    ctx.f12.f64 = composition.volatile_floats[12];
    ctx.f13.f64 = composition.volatile_floats[13];
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r5.u64 = 64;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x8229DDF0);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r1.u64 += 336;
    ctx.r12.u64 = ctx.r1.u64 - 16;
    Call(__restfpr_14, 0x8229DE00);
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void MatrixTest(bool identity) const {
    const uint32_t frame = identity ? 96 : 112;
    EnterInline(frame, !identity);
    if (identity) {
      FirstVector(0x82BBC14C, sub_82BBC658);
      ctx.r11.s64 = kIdentityBase;
      ctx.r4.s64 = kIdentity;
    } else {
      TwoArguments(0x82BBBFF8, 0x82BBC008, sub_82BBC658, sub_82BBC658);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r30.u64;
    }
    ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    Call(sub_82BB3998, identity ? 0x82BBC15C : 0x82BBC018);
    ctx.r6.u64 = ctx.r3.u32 & 0xff;
    ctx.r5.u64 = 1;
    ctx.r4.u64 = std::countl_zero(ctx.r6.u32);
    ctx.r10.u64 = ctx.r6.u32 != 0;
    ctx.r11.u64 = fable2_ui_vector_push_scalar(base, ctx.r31.u32, ctx.r10.u32, ctx.r5.u32);
    ctx.r9.u64 = ctx.r11.u64 + 8;
    ctx.r3.u64 = 1;
    LeaveInline(frame, !identity);
  }

  void MatrixInvertBinding() const {
    EnterInline(96, false);
    FirstVector(0x82BBC0F4, sub_82BBC658);
    Call(sub_82BB3740, 0x82BBC0F8);
    ctx.r10.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.fpscr.disableFlushMode();
    ctx.r9.u64 = fable2_ui_matrix_return_number(base, ctx.r31.u32, ctx.f1.f64);
    ctx.r11.u64 = static_cast<uint32_t>(ctx.r9.u64 - 8);
    LeaveInline(96, false);
  }

  void MatrixTranspose() const {
    EnterInline(96, false);
    FirstVector(0x82BBC494, sub_82BBC658);
    ctx.fpscr.disableFlushMode();
    const auto value = fable2_ui_matrix_transpose(base, ctx.r3.u32);
    ctx.f0.f64 = value.lower[0];
    ctx.f13.f64 = value.upper[0];
    ctx.f12.f64 = value.lower[1];
    ctx.f11.f64 = value.upper[1];
    ctx.f10.f64 = value.lower[2];
    ctx.f9.f64 = value.upper[2];
    ctx.f8.f64 = value.lower[3];
    ctx.f7.f64 = value.upper[3];
    ctx.f6.f64 = value.lower[4];
    ctx.f5.f64 = value.upper[4];
    ctx.f4.f64 = value.lower[5];
    ctx.f3.f64 = value.upper[5];
    ReturnSelf(ctx.r31.u32);
    LeaveInline(96, false);
  }

  void MatrixSetComponents(MatrixEdit operation, uint32_t first, uint32_t vector,
                           uint32_t number, uint32_t bad_arguments) const {
    const bool scaling = operation == MatrixEdit::Scale;
    const bool rotating = operation == MatrixEdit::Rotate;
    const bool uses_component_vector = scaling || rotating;
    const bool diagonal = operation == MatrixEdit::SetDiagonal;
    const bool translate = operation == MatrixEdit::Translate;
    ctx.fpscr.disableFlushMode();
    if (!uses_component_vector) REX_STORE_U64(ctx.r1.u32 - 40, ctx.f30.u64);
    REX_STORE_U64(ctx.r1.u32 - 32, ctx.f31.u64);
    EnterInline(144, true);
    FirstVector(first, sub_82BBC658);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    const auto args = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r9.u64 = args.delta;
    ctx.r10.u64 = args.top;
    ctx.r11.s64 = args.count;
    ctx.xer.ca = args.carry;
    const auto route = fable2_ui_matrix_edit_arguments(args.count);
    ctx.cr6.compare<int32_t>(args.count, 2, ctx.xer);
    if (route == MatrixEditArguments::Vector) {
      Argument(ctx.r31.u64, 2, sub_82BB5BD0, vector);
      ctx.fpscr.disableFlushMode();
      if (uses_component_vector) {
        EditBasis(ctx.r3.u64, rotating, vector + (rotating ? 20 : 12));
      } else {
        const auto edit = fable2_ui_matrix_components(
            base, ctx.r30.u32, ctx.r3.u32, nullptr, diagonal, translate);
        if (translate) {
          ctx.f0.f64 = edit.left[0];
          ctx.f13.f64 = edit.left[1];
          ctx.f12.f64 = edit.left[2];
          ctx.f11.f64 = edit.right[0];
          ctx.f9.f64 = edit.right[1];
          ctx.f7.f64 = edit.right[2];
          ctx.f10.f64 = edit.result[0];
          ctx.f8.f64 = edit.result[1];
          ctx.f6.f64 = edit.result[2];
        } else {
          ctx.f0.f64 = edit.right[0];
          ctx.f13.f64 = edit.right[1];
          ctx.f12.f64 = edit.right[2];
        }
      }
    } else {
      ctx.cr6.compare<int32_t>(args.count, 4, ctx.xer);
      if (route == MatrixEditArguments::Scalars) {
        Argument(ctx.r31.u64, 2, ProcessAndGetPointerAndProcess_821885C0, number);
        ctx.fpscr.disableFlushMode();
        ctx.f31.f64 = ctx.f1.f64;
        Argument(ctx.r31.u64, 3, ProcessAndGetPointerAndProcess_821885C0, number + 16);
        ctx.fpscr.disableFlushMode();
        if (uses_component_vector) {
          fable2_ui_vector_component(base, ctx.r1.u32 + 96, 0, ctx.f31.f64);
          fable2_ui_vector_component(base, ctx.r1.u32 + 96, 1, ctx.f1.f64);
          Argument(ctx.r31.u64, 4, ProcessAndGetPointerAndProcess_821885C0, number + 36);
          ctx.fpscr.disableFlushMode();
          fable2_ui_vector_component(base, ctx.r1.u32 + 96, 2, ctx.f1.f64);
          EditBasis(ctx.r1.u64 + 96, rotating, number + (rotating ? 60 : 52));
        } else {
          ctx.f30.f64 = ctx.f1.f64;
          Argument(ctx.r31.u64, 4, ProcessAndGetPointerAndProcess_821885C0, number + 32);
          ctx.fpscr.disableFlushMode();
          const Vector values{ctx.f31.f64, ctx.f30.f64, ctx.f1.f64};
          const auto edit = fable2_ui_matrix_components(
              base, ctx.r30.u32, 0, values.data(), diagonal, translate);
          if (translate) {
            ctx.f0.f64 = edit.left[0];
            ctx.f13.f64 = edit.left[1];
            ctx.f11.f64 = edit.left[2];
            ctx.f12.f64 = edit.result[0];
            ctx.f10.f64 = edit.result[1];
            ctx.f9.f64 = edit.result[2];
          }
        }
      } else {
        MatrixArgumentError(bad_arguments);
      }
    }
    ReturnSelf(ctx.r31.u32);
    LeaveInline(144, true);
    ctx.fpscr.disableFlushMode();
    if (!uses_component_vector) ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 - 40);
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 32);
  }

  void EditBasis(uint64_t components, bool rotating, uint32_t resume) const {
    ctx.r4.u64 = components;
    ctx.r3.u64 = ctx.r30.u64;
    if (rotating) {
      ctx.r5.u64 = 0;
      ctx.r6.u64 = 0;
      ctx.lr = resume;
      ApplyMatrixAngles();
    } else {
      Call(sub_82BB36A8, resume);
    }
  }

  void ApplyMatrixAngles() const {
    constexpr int64_t kAngleConstants = kMathConstants - 8700;
    constexpr int64_t kAngleDispatchTable = -2110914560 - 28616;
    constexpr int64_t kApplicationBase = -2112946176;
    constexpr int64_t kApplication = kApplicationBase - 1124;
    EnterInline(1152, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(0, 11, ctx.xer);
    ctx.fpscr.disableFlushMode();
    const auto rotation = fable2_ui_matrix_prepare_rotation(
        base, ctx.r4.u32, ctx.r1.u32, static_cast<uint32_t>(kAngleConstants),
        static_cast<uint32_t>(kAngleDispatchTable), static_cast<uint32_t>(kApplication));
    ctx.r12.s64 = kAngleDispatchTable;
    ctx.r0.u64 = rotation.dispatch;
    ctx.ctr.u64 = ctx.r0.u64;
    ctx.r11.s64 = kAngleConstants;
    ctx.r10.s64 = kApplicationBase;
    ctx.r9.s64 = kApplication;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = rotation.packed[0];
    ctx.r5.u64 = rotation.packed[1];
    ctx.r6.u64 = ctx.r31.u64;
    ctx.f0.f64 = rotation.angles[0];
    ctx.f13.f64 = rotation.angles[1];
    ctx.f12.f64 = rotation.angles[2];
    ctx.f11.f64 = rotation.factor;
    Call(ProcessSpecial_821E4EB8, 0x822D918C);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(1152, false);
  }

  void MatrixFormat() const {
    EnterInline(112, true);
    FirstVector(0x82BBC560, sub_82BBC658);
    ctx.r11.s64 = -2113929216;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = ctx.r11.s64 + 3336;
    ctx.r5.u64 = 6;
    Call(InsertHashEntry_8219CDA8, 0x82BBC578);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
    ctx.r4.u64 = ctx.r11.u64 - 8;
    Call(DispatchValue_821CF230, 0x82BBC588);
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r9.s64 = -2112946176;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.s64 = ctx.r9.s64 + 9492;
    ctx.r4.s64 = -1;
    const auto text = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r10.u32);
    ctx.r8.u64 = text.payload;
    ctx.r7.u64 = text.kind;
    Call(ProcessAndHashString2_821E1408, 0x82BBC5B4);
    ctx.r6.s64 = -2112880640;
    ctx.r5.u64 = 103;
    ctx.r4.s64 = ctx.r6.s64 - 7832;
    ctx.r3.u64 = ctx.r31.u64;
    Call(InsertHashEntry_8219CDA8, 0x82BBC5C8);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_matrix_format_elements(base, ctx.r30.u32, ctx.r31.u32);
    ctx.f0.f64 = result.last;
    ctx.xer.ca = 1;
    ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    ctx.r11.u64 = result.next - 144;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r9.u64 = 1;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
    ctx.r8.s64 = -2101608448;
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r9.u32);
    ctx.r7.u64 = 0;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.s64 = ctx.r8.s64 + 24864;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.u64 = ctx.r11.u64 - ctx.r10.u64;
    Call(ProcessAndGuardedDispatch_822C05F8, 0x82BBC638);
    ctx.r3.u64 = 1;
    LeaveInline(112, true);
  }

  void DirectionBinding() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, 0x82BBAFE0);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 40, ctx.f31.u64);
    Frame(128);
    TwoArguments(0x82BBAFF4, 0x82BBB004, kVector.check, kRotation.check);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.fpscr.disableFlushMode();
    const auto inputs = fable2_ui_rotation_direction_inputs(base, ctx.r29.u32);
    ctx.f0.f64 = inputs.z;
    ctx.f13.f64 = inputs.z_squared;
    ctx.f12.f64 = inputs.x;
    ctx.f1.f64 = inputs.y;
    ctx.f11.f64 = inputs.horizontal_squared;
    ctx.f2.f64 = inputs.horizontal;
    Call(sub_8219EC50, 0x82BBB024);
    ctx.fpscr.disableFlushMode();
    ctx.f10.f64 = fable2_ui_read_float(REX_RAW_ADDR(ctx.r29.u32));
    ctx.f2.f64 = fable2_ui_read_float(REX_RAW_ADDR(ctx.r29.u32 + 8));
    ctx.f9.f64 = static_cast<float>(ctx.f1.f64);
    ctx.f1.f64 = ctx.f10.f64;
    ctx.f31.u64 = ctx.f9.u64 ^ (uint64_t{1} << 63);
    Call(sub_8219EC50, 0x82BBB03C);
    ctx.r11.s64 = kMathConstants;
    ctx.fpscr.disableFlushMode();
    const auto angles = fable2_ui_rotation_from_angles(
        base, ctx.r30.u32, ctx.f31.f64, ctx.f1.f64, static_cast<uint32_t>(kMathConstants - 27468));
    ctx.f8.f64 = angles.yaw;
    ctx.f0.f64 = angles.roll;
    ReturnSelf(ctx.r31.u32);
    ctx.r1.u64 += 128;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 40);
    __restgprlr_29(ctx, base);
  }

  void FormatBinding(uint32_t first, uint32_t format, const ScriptVectorType& type = kVector) const {
    EnterInline(144, false);
    FirstVector(first, type.check);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.s64 = -2112880640;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = ctx.r10.s64 + type.format_offset;
    ctx.fpscr.disableFlushMode();
    const auto value = fable2_ui_vector_format_args(base, ctx.r11.u32, ctx.r1.u32).value;
    ctx.f1.f64 = value[0];
    ctx.f2.f64 = value[1];
    ctx.f3.f64 = value[2];
    ctx.r5.u64 = ctx.f1.u64;
    ctx.r6.u64 = ctx.f2.u64;
    ctx.r7.u64 = ctx.f3.u64;
    Call(ProcessAndProcessAndProcess342_82BC5C08, format);
    ctx.r3.u64 = 1;
    LeaveInline(144, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)    \
  extern "C" REX_FUNC(symbol) {                       \
    if (fable2::functrace::enabled()) {               \
      __imp__##symbol(ctx, base);                     \
      return;                                        \
    }                                                \
    VectorCall{{{ctx, base}}}.operation(__VA_ARGS__);   \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiVectors.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
