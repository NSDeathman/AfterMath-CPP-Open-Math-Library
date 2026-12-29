/*
 * AfterMath — high‑performance C++ math library (HLSL‑style, SSE‑accelerated)
 *
 * Authors:   NSDeathman (Architecture & Core)
 *            DeepSeek (Mathematics & HLSL Integration)
 *            Gemini 3 (Optimization & Fast Math)
 *			  Nikolay Partas (Half precision data type prototype)
 * License:   MIT License with Attribution — see LICENSE.md for details.
 *
 * https://github.com/NSDeathman/AfterMath-CPP-Open-Math-Library
 */
#pragma once

#include <arm_neon.h>
#include <cmath>

#include "AfterMathInternal.h"

AFTERMATH_BEGIN

using vector_register = float32x4_t;
using vector_register_integer = int32x4_t;

constexpr int vector_register_width = 4;
constexpr int vector_register_alignment = 16;

// ─── Construct / Load / Store ──────────────────────────────────────────

AFTERMATH_INLINE_VAR vector_register vector_zero() noexcept {
    return vdupq_n_f32(0.0f);
}

AFTERMATH_INLINE_VAR vector_register vector_set_all(float scalar) noexcept {
    return vdupq_n_f32(scalar);
}

AFTERMATH_INLINE_VAR vector_register vector_set_components(float x, float y, float z, float w) noexcept {
    // NEON has no direct 4-float constructor. The array form is the standard
    // idiom; the compiler typically folds it into a constant pool load or a
    // short insert sequence.
    const float data[4] = { x, y, z, w };
    return vld1q_f32(data);
}

AFTERMATH_INLINE_VAR vector_register vector_load_unaligned(const float* source) noexcept {
    // NEON vld1q_f32 handles unaligned addresses natively.
    return vld1q_f32(source);
}

AFTERMATH_INLINE_VAR vector_register vector_load_aligned(const float* source) noexcept {
    // Same instruction — no alignment distinction on NEON.
    return vld1q_f32(source);
}

AFTERMATH_INLINE_VAR void vector_store_unaligned(float* destination, vector_register value) noexcept {
    vst1q_f32(destination, value);
}

AFTERMATH_INLINE_VAR void vector_store_aligned(float* destination, vector_register value) noexcept {
    vst1q_f32(destination, value);
}

// ─── Integer cast ──────────────────────────────────────────────────────

// Bit-casts are zero-cost in NEON (compiler emits no instruction).
AFTERMATH_INLINE_VAR vector_register_integer vector_reinterpret_as_integer(vector_register value) noexcept {
    return vreinterpretq_s32_f32(value);
}

AFTERMATH_INLINE_VAR vector_register vector_reinterpret_as_float(vector_register_integer value) noexcept {
    return vreinterpretq_f32_s32(value);
}

// ─── Arithmetic ────────────────────────────────────────────────────────

AFTERMATH_INLINE_VAR vector_register vector_add(vector_register left, vector_register right) noexcept {
    return vaddq_f32(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_subtract(vector_register left, vector_register right) noexcept {
    return vsubq_f32(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_multiply(vector_register left, vector_register right) noexcept {
    return vmulq_f32(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_divide(vector_register left, vector_register right) noexcept {
    return vdivq_f32(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_add_scalar(vector_register value, float scalar) noexcept {
    return vaddq_f32(value, vdupq_n_f32(scalar));
}

AFTERMATH_INLINE_VAR vector_register vector_subtract_scalar(vector_register value, float scalar) noexcept {
    return vsubq_f32(value, vdupq_n_f32(scalar));
}

AFTERMATH_INLINE_VAR vector_register vector_multiply_scalar(vector_register value, float scalar) noexcept {
    return vmulq_f32(value, vdupq_n_f32(scalar));
}

AFTERMATH_INLINE_VAR vector_register vector_divide_scalar(vector_register value, float scalar) noexcept {
    return vdivq_f32(value, vdupq_n_f32(scalar));
}

AFTERMATH_INLINE_VAR vector_register vector_multiply_add(
    vector_register left, vector_register right, vector_register addend) noexcept
{
    // vfmaq_f32(acc, a, b) computes acc + a*b.
    // Our signature is left*right + addend, so swap the first two arguments.
#if defined(__aarch64__)
    return vfmaq_f32(addend, left, right);
#else
    // ARMv7 has no guaranteed fused FMA. Match SSE's non-FMA path exactly.
    return vaddq_f32(vmulq_f32(left, right), addend);
#endif
}

AFTERMATH_INLINE_VAR vector_register vector_negate(vector_register value) noexcept {
    return vnegq_f32(value);
}

AFTERMATH_INLINE_VAR vector_register vector_absolute(vector_register value) noexcept {
    return vabsq_f32(value);
}

// ─── Math ──────────────────────────────────────────────────────────────

AFTERMATH_INLINE_VAR vector_register vector_square_root(vector_register value) noexcept {
    return vsqrtq_f32(value);
}

AFTERMATH_INLINE_VAR vector_register vector_reciprocal_square_root(vector_register value) noexcept {
    // Match SSE semantics: exact 1.0f / sqrt(value).
    // (NEON's vrsqrteq_f32 is ~8-bit approximate; leave that for fast-math paths.)
    return vdivq_f32(vdupq_n_f32(1.0f), vsqrtq_f32(value));
}

AFTERMATH_INLINE_VAR vector_register vector_minimum(vector_register left, vector_register right) noexcept {
    return vminq_f32(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_maximum(vector_register left, vector_register right) noexcept {
    return vmaxq_f32(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_clamp(
    vector_register value, vector_register minimum, vector_register maximum) noexcept
{
    return vminq_f32(vmaxq_f32(value, minimum), maximum);
}

AFTERMATH_INLINE_VAR vector_register vector_lerp(
    vector_register first, vector_register second, vector_register factor) noexcept
{
    return vaddq_f32(first, vmulq_f32(vsubq_f32(second, first), factor));
}

AFTERMATH_INLINE_VAR vector_register vector_saturate(vector_register value) noexcept {
    return vector_clamp(value, vdupq_n_f32(0.0f), vdupq_n_f32(1.0f));
}

// ─── Rounding (AArch64 direct; ARMv7 falls back to scalar) ─────────────

#if defined(__aarch64__)

AFTERMATH_INLINE_VAR vector_register vector_floor(vector_register value) noexcept {
    return vrndmq_f32(value);
}

AFTERMATH_INLINE_VAR vector_register vector_ceiling(vector_register value) noexcept {
    return vrndpq_f32(value);
}

AFTERMATH_INLINE_VAR vector_register vector_round_to_nearest(vector_register value) noexcept {
    // vrndnq = round to nearest, ties to even — matches SSE _MM_FROUND_TO_NEAREST_INT.
    return vrndnq_f32(value);
}

#else

// ARMv7 fallback: scalar loops. Correct but slower — needed because
// vrndmq_f32/vrndpq_f32/vrndnq_f32 are AArch64-only.

AFTERMATH_INLINE_VAR vector_register vector_floor(vector_register value) noexcept {
    alignas(16) float input[4], output[4];
    vst1q_f32(input, value);
    for (int i = 0; i < 4; ++i) output[i] = std::floor(input[i]);
    return vld1q_f32(output);
}

AFTERMATH_INLINE_VAR vector_register vector_ceiling(vector_register value) noexcept {
    alignas(16) float input[4], output[4];
    vst1q_f32(input, value);
    for (int i = 0; i < 4; ++i) output[i] = std::ceil(input[i]);
    return vld1q_f32(output);
}

AFTERMATH_INLINE_VAR vector_register vector_round_to_nearest(vector_register value) noexcept {
    // std::nearbyint — round-half-to-even, matches SSE semantics
    alignas(16) float input[4], output[4];
    vst1q_f32(input, value);
    for (int i = 0; i < 4; ++i) output[i] = std::nearbyint(input[i]);
    return vld1q_f32(output);
}

#endif

// ─── Horizontal reductions ─────────────────────────────────────────────

#if defined(__aarch64__)

AFTERMATH_INLINE_VAR float vector_reduce_sum(vector_register value) noexcept {
    return vaddvq_f32(value);
}

AFTERMATH_INLINE_VAR float vector_reduce_minimum(vector_register value) noexcept {
    return vminvq_f32(value);
}

AFTERMATH_INLINE_VAR float vector_reduce_maximum(vector_register value) noexcept {
    return vmaxvq_f32(value);
}

#else

// ARMv7: pairwise operations
AFTERMATH_INLINE_VAR float vector_reduce_sum(vector_register value) noexcept {
    float32x2_t lo = vget_low_f32(value);
    float32x2_t hi = vget_high_f32(value);
    float32x2_t sum = vadd_f32(lo, hi);
    sum = vpadd_f32(sum, sum);
    return vget_lane_f32(sum, 0);
}

AFTERMATH_INLINE_VAR float vector_reduce_minimum(vector_register value) noexcept {
    float32x2_t lo = vget_low_f32(value);
    float32x2_t hi = vget_high_f32(value);
    float32x2_t mn = vmin_f32(lo, hi);
    mn = vpmin_f32(mn, mn);
    return vget_lane_f32(mn, 0);
}

AFTERMATH_INLINE_VAR float vector_reduce_maximum(vector_register value) noexcept {
    float32x2_t lo = vget_low_f32(value);
    float32x2_t hi = vget_high_f32(value);
    float32x2_t mx = vmax_f32(lo, hi);
    mx = vpmax_f32(mx, mx);
    return vget_lane_f32(mx, 0);
}

#endif

// ─── Geometry ──────────────────────────────────────────────────────────

AFTERMATH_INLINE_VAR float vector_dot_product(vector_register left, vector_register right) noexcept {
    return vector_reduce_sum(vmulq_f32(left, right));
}

AFTERMATH_INLINE_VAR float vector_length_squared(vector_register value) noexcept {
    return vector_dot_product(value, value);
}

AFTERMATH_INLINE_VAR float vector_length(vector_register value) noexcept {
    return std::sqrt(vector_length_squared(value));
}

AFTERMATH_INLINE_VAR vector_register vector_normalize(vector_register value) noexcept {
    const float length = vector_length(value);
    return vector_multiply_scalar(value, 1.0f / length);
}

// ─── Integer operations ────────────────────────────────────────────────

AFTERMATH_INLINE_VAR vector_register_integer vector_integer_set_all(int scalar) noexcept {
    return vdupq_n_s32(scalar);
}

AFTERMATH_INLINE_VAR vector_register_integer vector_integer_subtract(
    vector_register_integer left, vector_register_integer right) noexcept
{
    return vsubq_s32(left, right);
}

// Logical (unsigned) right shift.
// The register type is int32x4_t (matching SSE __m128i semantics), so we
// reinterpret to unsigned to get a logical rather than arithmetic shift.
AFTERMATH_INLINE_VAR vector_register_integer vector_integer_shift_right_logical(
    vector_register_integer value, int count) noexcept
{
    const uint32x4_t unsigned_value = vreinterpretq_u32_s32(value);
    uint32x4_t shifted;
    switch (count) {
        case 1:  shifted = vshrq_n_u32(unsigned_value, 1); break;
        case 2:  shifted = vshrq_n_u32(unsigned_value, 2); break;
        case 4:  shifted = vshrq_n_u32(unsigned_value, 4); break;
        case 8:  shifted = vshrq_n_u32(unsigned_value, 8); break;
        case 16: shifted = vshrq_n_u32(unsigned_value, 16); break;
        default:
            // vshlq_u32 accepts a signed lane count: negative = right shift.
            shifted = vshlq_u32(unsigned_value, vdupq_n_s32(-count));
            break;
    }
    return vreinterpretq_s32_u32(shifted);
}

// ─── Lane insertion ────────────────────────────────────────────────────

AFTERMATH_INLINE_VAR vector_register vector_set_lane(
    vector_register value, float scalar, int lane) noexcept
{
    // vsetq_lane_f32 requires a compile-time immediate lane.
    switch (lane) {
        case 0: return vsetq_lane_f32(scalar, value, 0);
        case 1: return vsetq_lane_f32(scalar, value, 1);
        case 2: return vsetq_lane_f32(scalar, value, 2);
        case 3: return vsetq_lane_f32(scalar, value, 3);
    }
    return value;
}

// ─── Lane extraction ───────────────────────────────────────────────────

AFTERMATH_INLINE_VAR float vector_extract_component(vector_register value, int lane) noexcept {
    switch (lane) {
        case 0: return vgetq_lane_f32(value, 0);
        case 1: return vgetq_lane_f32(value, 1);
        case 2: return vgetq_lane_f32(value, 2);
        case 3: return vgetq_lane_f32(value, 3);
    }
    return 0.0f;
}

// ─── Two-source shuffle primitives ──────────────────────────────────────
//
// Semantics — MUST match math_simd_sse.h byte-for-byte:
//   shuffle_low(a, b)  = [a0, a1, b0, b1]
//   shuffle_high(a, b) = [a2, a3, b2, b3]
//   shuffle_even(a, b) = [a0, a2, b0, b2]
//   shuffle_odd(a, b)  = [a1, a3, b1, b3]
//
// NEON has no single-instruction equivalent to SSE SHUFPS with two-source
// semantics, but the four patterns are directly constructible:
//   - get_low/get_high + combine for the low/high splits
//   - vuzp1q / vuzp2q for the even/odd de-interleaves

AFTERMATH_INLINE_VAR vector_register vector_shuffle_low(
    vector_register left, vector_register right) noexcept
{
    return vcombine_f32(vget_low_f32(left), vget_low_f32(right));
}

AFTERMATH_INLINE_VAR vector_register vector_shuffle_high(
    vector_register left, vector_register right) noexcept
{
    return vcombine_f32(vget_high_f32(left), vget_high_f32(right));
}

AFTERMATH_INLINE_VAR vector_register vector_shuffle_even(
    vector_register left, vector_register right) noexcept
{
    return vuzp1q_f32(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_shuffle_odd(
    vector_register left, vector_register right) noexcept
{
    return vuzp2q_f32(left, right);
}

AFTERMATH_END
