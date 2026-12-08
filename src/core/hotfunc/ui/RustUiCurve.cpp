#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include <bit>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiCurve.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(__savefpr_25);
DECLARE_REX_FUNC(__restfpr_25);
DECLARE_REX_FUNC(ComputeSpecialFunction_82239E88);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1977_82260900);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess504_821FE378);

namespace {

constexpr int64_t kCurveConstants = -2112880640;
constexpr int64_t kCurveEpsilon = -2113339392;
constexpr int64_t kCurvePolynomial = -2113273856;

struct CubicCoefficients {
  double discriminant, normalized, cross, first_cube, second_linear, quadratic_cross,
         first_square, first_linear, reciprocal, constant, linear, normalized_constant,
         tolerance, second_cube, quadratic, third, half, depressed_linear;
};
struct CurvePolynomial {
  double quadratic, zero, second_product, first_product, third_product, second_delta,
         quadratic_delta, cubic_delta, constant, cubic, linear;
};
struct CurveRoot { double original, shifted; };

extern "C" {
CubicCoefficients fable2_ui_reduce_cubic(uint8_t*, uint32_t);
CurvePolynomial fable2_ui_prepare_curve_polynomial(uint8_t*, uint32_t, double, double, double,
                                                   double, double);
CurveRoot fable2_ui_shift_curve_root(uint8_t*, uint32_t, double);
void fable2_ui_store_curve_root(uint8_t*, uint32_t, uint32_t, double);
}

struct Curve : fable2::ui::GuestFrame {
  static double Single(double value) { return static_cast<float>(value); }

  double Float(uint32_t field) const {
    return std::bit_cast<float>(REX_LOAD_U32(field));
  }

  double Constant(int64_t address, int32_t offset) const {
    return Float(static_cast<uint32_t>(address + offset));
  }

  void StoreRoot(uint32_t offset, double value) const {
    fable2_ui_store_curve_root(base, ctx.r30.u32, offset, value);
  }

  bool WithinTolerance(double value, double lower) const {
    ctx.cr6.compare(value, lower);
    if (!ctx.cr6.gt) return false;
    ctx.r11.s64 = kCurveEpsilon;
    ctx.f11.f64 = Constant(kCurveEpsilon, 2384);
    ctx.cr6.compare(value, ctx.f11.f64);
    return ctx.cr6.lt;
  }

  uint32_t SolveRepeatedCubicRoots() const {
    ctx.cr6.compare(ctx.f30.f64, ctx.f12.f64);
    if (ctx.cr6.gt) {
      ctx.cr6.compare(ctx.f30.f64, ctx.f11.f64);
      if (ctx.cr6.lt) {
        ctx.f0.f64 = Constant(ctx.r31.s64, -18768);
        StoreRoot(0, ctx.f0.f64);
        return 1;
      }
    }
    ctx.f1.f64 = -ctx.f30.f64;
    ctx.f0.f64 = Constant(ctx.r31.s64, -18768);
    ctx.cr6.compare(ctx.f1.f64, ctx.f0.f64);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kCurveConstants;
      ctx.f2.u64 = REX_LOAD_U64(ctx.r11.u32 + 824);
      Call(ProcessAndProcessAndProcess504_821FE378, 0x82BB0B18);
      ctx.f0.f64 = Single(ctx.f1.f64);
    } else {
      ctx.cr6.compare(ctx.f1.f64, ctx.f0.f64);
      if (ctx.cr6.lt) {
        ctx.r11.s64 = kCurveConstants;
        ctx.f1.f64 = -ctx.f1.f64;
        ctx.f2.u64 = REX_LOAD_U64(ctx.r11.u32 + 824);
        Call(ProcessAndProcessAndProcess504_821FE378, 0x82BB0B38);
        ctx.f0.f64 = -Single(ctx.f1.f64);
      }
    }
    ctx.f13.f64 = Constant(ctx.r31.s64, -10532);
    ctx.f12.f64 = -ctx.f0.f64;
    ctx.f11.f64 = Single(ctx.f0.f64 * ctx.f13.f64);
    StoreRoot(0, ctx.f11.f64);
    StoreRoot(4, ctx.f12.f64);
    return 2;
  }

  uint32_t SolveThreeCubicRoots() const {
    ctx.f13.f64 = -ctx.f13.f64;
    ctx.f0.f64 = Constant(ctx.r31.s64, 0);
    ctx.f12.f64 = Single(std::sqrt(ctx.f13.f64));
    ctx.f11.f64 = Single(ctx.f0.f64 / ctx.f12.f64);
    ctx.f1.f64 = Single(ctx.f11.f64 * ctx.f30.f64);
    Call(ProcessAndProcessAndProcess1977_82260900, 0x82BB0B80);
    ctx.f10.f64 = Single(ctx.f1.f64);
    ctx.f0.f64 = Constant(ctx.r31.s64, -10532);
    ctx.f9.f64 = -ctx.f31.f64;
    ctx.f30.f64 = Single(ctx.f10.f64 * ctx.f26.f64);
    ctx.f8.f64 = Single(std::sqrt(ctx.f9.f64));
    ctx.f29.f64 = Single(ctx.f8.f64 * ctx.f0.f64);
    ctx.f1.f64 = ctx.f30.f64;
    Call(ComputeSpecialFunction_82239E88, 0x82BB0BA0);
    ctx.f7.f64 = Single(ctx.f1.f64);
    ctx.r11.s64 = kCurveConstants;
    ctx.f31.f64 = Constant(kCurveConstants, 820);
    ctx.f1.f64 = Single(ctx.f30.f64 + ctx.f31.f64);
    ctx.f6.f64 = Single(ctx.f7.f64 * ctx.f29.f64);
    StoreRoot(0, ctx.f6.f64);
    Call(ComputeSpecialFunction_82239E88, 0x82BB0BBC);
    ctx.f5.f64 = Single(ctx.f1.f64);
    ctx.f1.f64 = Single(ctx.f30.f64 - ctx.f31.f64);
    ctx.f4.f64 = Single(ctx.f5.f64 * ctx.f29.f64);
    ctx.f3.f64 = -ctx.f4.f64;
    StoreRoot(4, ctx.f3.f64);
    Call(ComputeSpecialFunction_82239E88, 0x82BB0BD4);
    ctx.f2.f64 = Single(ctx.f1.f64);
    ctx.f1.f64 = Single(ctx.f2.f64 * ctx.f29.f64);
    ctx.f0.f64 = -ctx.f1.f64;
    StoreRoot(8, ctx.f0.f64);
    return 3;
  }

  void EvaluateSignedCubeRoot(PPCRegister& result, uint32_t positive, uint32_t negative) const {
    ctx.cr6.compare(ctx.f1.f64, ctx.f29.f64);
    if (ctx.cr6.gt) {
      ctx.f2.u64 = ctx.f31.u64;
      Call(ProcessAndProcessAndProcess504_821FE378, positive);
      result.f64 = Single(ctx.f1.f64);
      return;
    }
    ctx.cr6.compare(ctx.f1.f64, ctx.f29.f64);
    if (ctx.cr6.lt) {
      ctx.f2.u64 = ctx.f31.u64;
      ctx.f1.f64 = -ctx.f1.f64;
      Call(ProcessAndProcessAndProcess504_821FE378, negative);
      ctx.f0.f64 = Single(ctx.f1.f64);
      result.f64 = -ctx.f0.f64;
    } else {
      result.u64 = ctx.f29.u64;
    }
  }

  uint32_t SolveSingleCubicRoot() const {
    ctx.f28.f64 = Single(std::sqrt(ctx.f0.f64));
    ctx.r11.s64 = kCurveConstants;
    ctx.f31.u64 = REX_LOAD_U64(ctx.r11.u32 + 824);
    ctx.f1.f64 = Single(ctx.f28.f64 - ctx.f30.f64);
    EvaluateSignedCubeRoot(ctx.f27, 0x82BB0C0C, 0x82BB0C28);
    ctx.f1.f64 = Single(ctx.f28.f64 + ctx.f30.f64);
    EvaluateSignedCubeRoot(ctx.f29, 0x82BB0C4C, 0x82BB0C68);
    ctx.f0.f64 = -ctx.f29.f64;
    ctx.f13.f64 = Single(ctx.f0.f64 + ctx.f27.f64);
    StoreRoot(0, ctx.f13.f64);
    return 1;
  }

  void FindCubicRoots() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.r12.u64 = ctx.r1.u64 - 24;
    Call(__savefpr_25, 0x82BB0A50);
    Frame(160);
    ctx.fpscr.disableFlushMode();
    ctx.r11.s64 = kCurvePolynomial;
    ctx.r10.s64 = ctx.r9.s64 = kCurveConstants;
    ctx.r31.s64 = kCurvePolynomial - 8700;
    ctx.r30.u64 = ctx.r4.u64;
    const auto cubic = fable2_ui_reduce_cubic(base, ctx.r3.u32);
    ctx.f0.f64 = cubic.discriminant;
    ctx.f1.f64 = cubic.normalized;
    ctx.f2.f64 = cubic.cross;
    ctx.f3.f64 = cubic.first_cube;
    ctx.f4.f64 = cubic.second_linear;
    ctx.f5.f64 = cubic.quadratic_cross;
    ctx.f6.f64 = cubic.first_square;
    ctx.f7.f64 = cubic.first_linear;
    ctx.f8.f64 = cubic.reciprocal;
    ctx.f9.f64 = cubic.constant;
    ctx.f10.f64 = cubic.linear;
    ctx.f11.f64 = cubic.normalized_constant;
    ctx.f12.f64 = cubic.tolerance;
    ctx.f13.f64 = cubic.second_cube;
    ctx.f25.f64 = cubic.quadratic;
    ctx.f26.f64 = cubic.third;
    ctx.f30.f64 = cubic.half;
    ctx.f31.f64 = cubic.depressed_linear;
    uint32_t root_count;
    if (WithinTolerance(ctx.f0.f64, ctx.f12.f64)) {
      root_count = SolveRepeatedCubicRoots();
    } else {
      ctx.f29.f64 = Constant(ctx.r31.s64, -18768);
      ctx.cr6.compare(ctx.f0.f64, ctx.f29.f64);
      root_count = ctx.cr6.lt ? SolveThreeCubicRoots() : SolveSingleCubicRoot();
    }

    ctx.r3.u64 = root_count;
    ctx.f0.f64 = Single(ctx.f25.f64 * ctx.f26.f64);
    ctx.r9.u64 = 0;
    ctx.cr6.compare<int32_t>(0, ctx.r3.s32, ctx.xer);
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r11.u64 = ctx.r30.u64;
    do {
      const auto root = fable2_ui_shift_curve_root(base, ctx.r11.u32, ctx.f0.f64);
      ctx.f13.f64 = root.original;
      ctx.xer.ca = ctx.r10.u32 != 0;
      --ctx.r10.u64;
      ctx.cr0.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      ctx.f12.f64 = root.shifted;
      ctx.r11.u64 += 4;
    } while (!ctx.cr0.eq);
    ctx.r1.u64 += 160;
    ctx.r12.u64 = ctx.r1.u64 - 24;
    Call(__restfpr_25, 0x82BB0D18);
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void SelectQuadraticRoot() const {
    ctx.f12.f64 = Constant(ctx.r11.s64, 0);
    ctx.f11.f64 = Single(ctx.f11.f64 / ctx.f0.f64);
    ctx.f10.f64 = Single(ctx.f0.f64 * ctx.f12.f64);
    ctx.r9.s64 = kCurveConstants;
    ctx.r11.u64 = ctx.r10.u64;
    ctx.f12.f64 = Constant(kCurveConstants, 832);
    ctx.f13.f64 = Single(ctx.f13.f64 / ctx.f10.f64);
    ctx.f0.f64 = Single(std::fma(ctx.f13.f64, ctx.f13.f64, -ctx.f11.f64));
    ctx.cr6.compare(ctx.f0.f64, ctx.f12.f64);
    if (ctx.cr6.gt) {
      ctx.r9.s64 = kCurveEpsilon;
      ctx.f12.f64 = Constant(kCurveEpsilon, 2384);
      ctx.cr6.compare(ctx.f0.f64, ctx.f12.f64);
      if (ctx.cr6.lt) {
        ctx.r11.u64 = 1;
        ctx.f0.f64 = -ctx.f13.f64;
        fable2_ui_store_curve_root(base, ctx.r1.u32, 80, ctx.f0.f64);
      }
    }
    if (ctx.r11.u32 != 1) {
      ctx.cr6.compare(ctx.f0.f64, ctx.f1.f64);
      if (ctx.cr6.lt) {
        ctx.r11.u64 = ctx.r10.u64;
      } else if (ctx.cr6.gt) {
        ctx.f0.f64 = Single(std::sqrt(ctx.f0.f64));
        ctx.r11.u64 = 2;
        ctx.f12.f64 = -ctx.f0.f64;
        ctx.f11.f64 = Single(ctx.f0.f64 - ctx.f13.f64);
        ctx.f10.f64 = Single(ctx.f12.f64 - ctx.f13.f64);
        fable2_ui_store_curve_root(base, ctx.r1.u32, 80, ctx.f11.f64);
        fable2_ui_store_curve_root(base, ctx.r1.u32, 84, ctx.f10.f64);
      }
    }
    const bool carry = ctx.r11.s32 < 0 && (ctx.r11.u32 & 1) != 0;
    ctx.r11.s64 = ctx.r11.s32 >> 1;
    ctx.r9.u64 = ctx.r11.u64 + carry;
    ctx.xer.ca = ctx.r9.u32 < ctx.r11.u32;
  }

  void EvaluateCurve() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(128);
    ctx.r11.s64 = kCurvePolynomial - 19232;
    ctx.r9.u64 = ctx.r1.u64 + 84;
    ctx.r10.u64 = 0;
    ctx.fpscr.disableFlushMode();
    const auto curve = fable2_ui_prepare_curve_polynomial(
        base, ctx.r1.u32, ctx.f1.f64, ctx.f2.f64, ctx.f3.f64, ctx.f4.f64, ctx.f5.f64);
    ctx.f0.f64 = curve.quadratic;
    ctx.f1.f64 = curve.zero;
    ctx.f5.f64 = curve.cubic_delta;
    ctx.f6.f64 = curve.quadratic_delta;
    ctx.f7.f64 = curve.second_delta;
    ctx.f8.f64 = curve.first_product;
    ctx.f9.f64 = curve.third_product;
    ctx.f10.f64 = curve.second_product;
    ctx.f11.f64 = curve.constant;
    ctx.f12.f64 = curve.cubic;
    ctx.f13.f64 = curve.linear;
    ctx.cr6.compare(ctx.f12.f64, ctx.f1.f64);
    bool use_root = true;
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r1.u64 + 96;
      Call(sub_82BB0A38, 0x82BB08EC);
      ctx.r11.u64 = 3;
      ctx.r9.u64 = uint32_t(ctx.r3.s32 / 3);
    } else {
      ctx.cr6.compare(ctx.f0.f64, ctx.f1.f64);
      if (!ctx.cr6.eq) {
        SelectQuadraticRoot();
      } else {
        ctx.cr6.compare(ctx.f13.f64, ctx.f1.f64);
        if (!ctx.cr6.eq) {
          ctx.f0.f64 = Single(ctx.f11.f64 / ctx.f13.f64);
          ctx.f1.f64 = -ctx.f0.f64;
        }
        use_root = false;
      }
    }
    if (use_root) {
      ctx.r10.u64 = ctx.r1.u64 + 80;
      ctx.r8.u64 = uint32_t(ctx.r9.u32 * 4);
      ctx.f1.f64 = Float(ctx.r8.u32 + ctx.r10.u32);
    }
    ctx.r1.u64 += 128;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation) \
  extern "C" REX_FUNC(symbol) {              \
    if (fable2::functrace::enabled()) {        \
      __imp__##symbol(ctx, base);             \
      return;                                \
    }                                        \
    Curve{{ctx, base}}.operation();          \
  }
#include "RustUiCurve.inc"
#undef UI_ENTRY

#endif
