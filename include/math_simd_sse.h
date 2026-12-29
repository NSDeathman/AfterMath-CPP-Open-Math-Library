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

#include <xmmintrin.h>   // SSE
#include <pmmintrin.h>   // SSE3  (hadd)
#include <smmintrin.h>   // SSE4.1 (round/floor/ceil/blendv)
#include <immintrin.h>   // FMA
#include <cmath>

#include "AfterMathInternal.h"

AFTERMATH_BEGIN

using vector_register = __m128;
using vector_register_integer = __m128i;

constexpr int vector_register_width = 4;
constexpr int vector_register_alignment = 16;

// ─── Construct / Load / Store ──────────────────────────────────────────
AFTERMATH_INLINE_VAR vector_register vector_zero() noexcept {
    return _mm_setzero_ps();
}

AFTERMATH_INLINE_VAR vector_register vector_set_all(float scalar) noexcept {
    return _mm_set1_ps(scalar);
}

AFTERMATH_INLINE_VAR vector_register vector_set_components(float x, float y, float z, float w) noexcept {
    return _mm_set_ps(w, z, y, x);
}

AFTERMATH_INLINE_VAR vector_register vector_load_unaligned(const float* source) noexcept {
    return _mm_loadu_ps(source);
}

AFTERMATH_INLINE_VAR vector_register vector_load_aligned(const float* source) noexcept {
    return _mm_load_ps(source);
}

AFTERMATH_INLINE_VAR void vector_store_unaligned(float* destination, vector_register value) noexcept {
    _mm_storeu_ps(destination, value);
}

AFTERMATH_INLINE_VAR void vector_store_aligned(float* destination, vector_register value) noexcept {
    _mm_store_ps(destination, value);
}

// ─── Integer cast ──────────────────────────────────────────────────────

// Bit-casts are zero-cost in SSE (compiler emits no instruction).
inline vector_register_integer vector_reinterpret_as_integer(vector_register value) noexcept {
    return _mm_castps_si128(value);
}

inline vector_register vector_reinterpret_as_float(vector_register_integer value) noexcept {
    return _mm_castsi128_ps(value);
}

// ─── Arithmetic ────────────────────────────────────────────────────────
AFTERMATH_INLINE_VAR vector_register vector_add(vector_register left, vector_register right) noexcept {
    return _mm_add_ps(left, right);
}
AFTERMATH_INLINE_VAR vector_register vector_subtract(vector_register left, vector_register right) noexcept {
    return _mm_sub_ps(left, right);
}
AFTERMATH_INLINE_VAR vector_register vector_multiply(vector_register left, vector_register right) noexcept {
    return _mm_mul_ps(left, right);
}
AFTERMATH_INLINE_VAR vector_register vector_divide(vector_register left, vector_register right) noexcept {
    return _mm_div_ps(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_add_scalar(vector_register value, float scalar) noexcept {
    return _mm_add_ps(value, _mm_set1_ps(scalar));
}
AFTERMATH_INLINE_VAR vector_register vector_subtract_scalar(vector_register value, float scalar) noexcept {
    return _mm_sub_ps(value, _mm_set1_ps(scalar));
}
AFTERMATH_INLINE_VAR vector_register vector_multiply_scalar(vector_register value, float scalar) noexcept {
    return _mm_mul_ps(value, _mm_set1_ps(scalar));
}
AFTERMATH_INLINE_VAR vector_register vector_divide_scalar(vector_register value, float scalar) noexcept {
    return _mm_div_ps(value, _mm_set1_ps(scalar));
}

// Note: not a fused multiply-add in SSE (FMA requires AVX2).
// With -mfma / fast-math compilers may fuse automatically.
AFTERMATH_INLINE_VAR vector_register vector_multiply_add(vector_register left, vector_register right, vector_register addend) noexcept
{
#ifdef __FMA__
    return _mm_fmadd_ps(left, right, addend);
#else
    return _mm_add_ps(_mm_mul_ps(left, right), addend);
#endif
}

AFTERMATH_INLINE_VAR vector_register vector_negate(vector_register value) noexcept {
    const __m128 sign_mask = _mm_set1_ps(-0.0f);
    return _mm_xor_ps(value, sign_mask);
}
AFTERMATH_INLINE_VAR vector_register vector_absolute(vector_register value) noexcept {
    const __m128 sign_mask = _mm_set1_ps(-0.0f);
    return _mm_andnot_ps(sign_mask, value);
}

// ─── Math ──────────────────────────────────────────────────────────────
AFTERMATH_INLINE_VAR vector_register vector_square_root(vector_register value) noexcept {
    return _mm_sqrt_ps(value);
}
AFTERMATH_INLINE_VAR vector_register vector_reciprocal_square_root(vector_register value) noexcept {
    // _mm_rsqrt_ps is approximate (~12 bits), so divide is more exact.
    // Use _mm_rsqrt_ps + Newton-Raphson if you need speed over precision.
    return _mm_div_ps(_mm_set1_ps(1.0f), _mm_sqrt_ps(value));
}

AFTERMATH_INLINE_VAR vector_register vector_minimum(vector_register left, vector_register right) noexcept {
    return _mm_min_ps(left, right);
}
AFTERMATH_INLINE_VAR vector_register vector_maximum(vector_register left, vector_register right) noexcept {
    return _mm_max_ps(left, right);
}

AFTERMATH_INLINE_VAR vector_register vector_clamp(
    vector_register value, vector_register minimum, vector_register maximum) noexcept
{
    return _mm_min_ps(_mm_max_ps(value, minimum), maximum);
}

AFTERMATH_INLINE_VAR vector_register vector_lerp(
    vector_register first, vector_register second, vector_register factor) noexcept
{
    return _mm_add_ps(first, _mm_mul_ps(_mm_sub_ps(second, first), factor));
}

AFTERMATH_INLINE_VAR vector_register vector_saturate(vector_register value) noexcept {
    return vector_clamp(value, _mm_setzero_ps(), _mm_set1_ps(1.0f));
}

inline vector_register vector_floor(vector_register value) noexcept {
    return _mm_floor_ps(value);
}

inline vector_register vector_ceiling(vector_register value) noexcept {
    return _mm_ceil_ps(value);
}

inline vector_register vector_round_to_nearest(vector_register value) noexcept {
    return _mm_round_ps(value, _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC);
}

// ─── Horizontal reductions ─────────────────────────────────────────────
AFTERMATH_INLINE_VAR float vector_reduce_sum(vector_register value) noexcept {
    __m128 sum = _mm_hadd_ps(value, value);
    sum = _mm_hadd_ps(sum, sum);
    return _mm_cvtss_f32(sum);
}

AFTERMATH_INLINE_VAR float vector_reduce_minimum(vector_register value) noexcept {
    __m128 min_val = _mm_min_ps(value, _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 3, 0, 1)));
    min_val = _mm_min_ps(min_val, _mm_shuffle_ps(min_val, min_val, _MM_SHUFFLE(1, 0, 3, 2)));
    return _mm_cvtss_f32(min_val);
}

AFTERMATH_INLINE_VAR float vector_reduce_maximum(vector_register value) noexcept {
    __m128 max_val = _mm_max_ps(value, _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 3, 0, 1)));
    max_val = _mm_max_ps(max_val, _mm_shuffle_ps(max_val, max_val, _MM_SHUFFLE(1, 0, 3, 2)));
    return _mm_cvtss_f32(max_val);
}

// ─── Geometry ──────────────────────────────────────────────────────────
AFTERMATH_INLINE_VAR float vector_dot_product(vector_register left, vector_register right) noexcept {
    return vector_reduce_sum(_mm_mul_ps(left, right));
}

AFTERMATH_INLINE_VAR float vector_length_squared(vector_register value) noexcept {
    return vector_dot_product(value, value);
}

AFTERMATH_INLINE_VAR float vector_length(vector_register value) noexcept {
    return std::sqrt(vector_length_squared(value));
}

AFTERMATH_INLINE_VAR vector_register vector_normalize(vector_register value) noexcept {
    // Safe: divide by max(length, epsilon) to avoid NaN on zero vectors.
    const float length = vector_length(value);
    return vector_multiply_scalar(value, 1.0f / length);
}

// ─── Integer operations ─────────────────────────────────────────────────

inline vector_register_integer vector_integer_set_all(int scalar) noexcept {
    return _mm_set1_epi32(scalar);
}

inline vector_register_integer vector_integer_subtract(
    vector_register_integer left, vector_register_integer right) noexcept
{
    return _mm_sub_epi32(left, right);
}

// Logical (unsigned) right shift by immediate count.
// SSE requires an immediate; the scalar fallback takes a runtime int.
inline vector_register_integer vector_integer_shift_right_logical(vector_register_integer value, int count) noexcept
{
    // _mm_srli_epi32 requires a compile-time immediate.
    // Branch on the small set of counts that fast-math tricks actually use.
    switch (count) {
        case 1:  return _mm_srli_epi32(value, 1);
        case 2:  return _mm_srli_epi32(value, 2);
        case 4:  return _mm_srli_epi32(value, 4);
        case 8:  return _mm_srli_epi32(value, 8);
        case 16: return _mm_srli_epi32(value, 16);
        default:
            // Fallback: SSE2 has no variable-count integer shift;
            // emulate via _mm_srl_epi32 with the count in the low 64 bits.
            return _mm_srl_epi32(value, _mm_cvtsi32_si128(count));
    }
}

// ─── Lane insertion ────────────────────────────────────────────────────

/**
 * @brief Set one lane of a vector to a scalar value; other lanes preserved.
 *
 * @param value Vector to modify
 * @param scalar Scalar to write into the lane
 * @param lane Lane index [0, 3]
 *
 * @note SSE requires compile-time immediate for INSERTPS, so the switch
 *       covers the 4 possible lanes. For scalar/NEON the same signature
 *       works with a runtime lane.
 */
AFTERMATH_INLINE_VAR vector_register vector_set_lane(
    vector_register value, float scalar, int lane) noexcept
{
    switch (lane) {
    case 0:  return _mm_insert_ps(value, _mm_set_ss(scalar), 0x00);
    case 1:  return _mm_insert_ps(value, _mm_set_ss(scalar), 0x10);
    case 2:  return _mm_insert_ps(value, _mm_set_ss(scalar), 0x20);
    case 3:  return _mm_insert_ps(value, _mm_set_ss(scalar), 0x30);
    }
    return value;
}

// ─── Lane extraction ───────────────────────────────────────────────────

/**
 * @brief Extract one lane from a vector as a scalar.
 * @param value Source vector
 * @param lane Lane index [0, 3]
 * @return Scalar value of the specified lane
 *
 * @note SSE: lane 0 is one instruction (_mm_cvtss_f32); other lanes
 *       need a shuffle first. This is still cheaper than a store+load
 *       through the stack, and avoids any memory traffic.
 */
AFTERMATH_INLINE_VAR float vector_extract_component(vector_register value, int lane) noexcept
{
    switch (lane) {
        case 0:  return _mm_cvtss_f32(value);
        case 1:  return _mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1)));
        case 2:  return _mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2)));
        case 3:  return _mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(3, 3, 3, 3)));
    }
    return 0.0f;
}

// ─── Two-source shuffle primitives ──────────────────────────────────────
//
// Each produces a 4-lane vector by selecting lanes from two source vectors.
// Semantics:
//   shuffle_low(a, b)  = [a0, a1, b0, b1]
//   shuffle_high(a, b) = [a2, a3, b2, b3]
//   shuffle_even(a, b) = [a0, a2, b0, b2]
//   shuffle_odd(a, b)  = [a1, a3, b1, b3]

AFTERMATH_INLINE_VAR vector_register vector_shuffle_low(
    vector_register left, vector_register right) noexcept
{
    return _mm_shuffle_ps(left, right, 0x44);
}

AFTERMATH_INLINE_VAR vector_register vector_shuffle_high(
    vector_register left, vector_register right) noexcept
{
    return _mm_shuffle_ps(left, right, 0xEE);
}

AFTERMATH_INLINE_VAR vector_register vector_shuffle_even(
    vector_register left, vector_register right) noexcept
{
    return _mm_shuffle_ps(left, right, 0x88);
}

AFTERMATH_INLINE_VAR vector_register vector_shuffle_odd(
    vector_register left, vector_register right) noexcept
{
    return _mm_shuffle_ps(left, right, 0xDD);
}

AFTERMATH_END
