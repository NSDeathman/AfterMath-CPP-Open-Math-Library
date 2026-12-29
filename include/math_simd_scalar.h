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

#include <cmath>
#include <cstring>

#include "AfterMathInternal.h"

AFTERMATH_BEGIN

// Layout matches __m128 (4 × float, 16-byte aligned) so the same `float4`
// union trick works in both backends.
struct alignas(16) vector_register {
    union {
        struct { float x; float y; float z; float w; };
        float components[4];
    };
};

struct alignas(16) vector_register_integer {
    union {
        struct { int32_t x, y, z, w; };
        int32_t  components[4];
        uint32_t unsigned_components[4];
    };
};

constexpr int vector_register_width = 4;
constexpr int vector_register_alignment = 16;

// ─── Construct / Load / Store ──────────────────────────────────────────
inline vector_register vector_zero() noexcept {
    vector_register result{};
    return result;
}

inline vector_register vector_set_all(float scalar) noexcept {
    vector_register result;
    result.components[0] = scalar;
    result.components[1] = scalar;
    result.components[2] = scalar;
    result.components[3] = scalar;
    return result;
}

inline vector_register vector_set_components(float x, float y, float z, float w) noexcept {
    vector_register result;
    result.x = x;
    result.y = y;
    result.z = z;
    result.w = w;
    return result;
}

inline vector_register vector_load_unaligned(const float* source) noexcept {
    vector_register result;
    result.components[0] = source[0];
    result.components[1] = source[1];
    result.components[2] = source[2];
    result.components[3] = source[3];
    return result;
}
inline vector_register vector_load_aligned(const float* source) noexcept {
    return vector_load_unaligned(source);
}

inline void vector_store_unaligned(float* destination, vector_register value) noexcept {
    destination[0] = value.components[0];
    destination[1] = value.components[1];
    destination[2] = value.components[2];
    destination[3] = value.components[3];
}
inline void vector_store_aligned(float* destination, vector_register value) noexcept {
    vector_store_unaligned(destination, value);
}

// ─── Integer cast ──────────────────────────────────────────────────────

inline vector_register_integer vector_reinterpret_as_integer(vector_register value) noexcept {
    vector_register_integer result;
    std::memcpy(&result, &value, sizeof(result));
    return result;
}

inline vector_register vector_reinterpret_as_float(vector_register_integer value) noexcept {
    vector_register result;
    std::memcpy(&result, &value, sizeof(result));
    return result;
}

// ─── Arithmetic ────────────────────────────────────────────────────────
inline vector_register vector_add(vector_register left, vector_register right) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = left.components[index] + right.components[index];
    }
    return result;
}
inline vector_register vector_subtract(vector_register left, vector_register right) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = left.components[index] - right.components[index];
    }
    return result;
}
inline vector_register vector_multiply(vector_register left, vector_register right) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = left.components[index] * right.components[index];
    }
    return result;
}
inline vector_register vector_divide(vector_register left, vector_register right) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = left.components[index] / right.components[index];
    }
    return result;
}

inline vector_register vector_add_scalar(vector_register value, float scalar) noexcept {
    return vector_add(value, vector_set_all(scalar));
}
inline vector_register vector_subtract_scalar(vector_register value, float scalar) noexcept {
    return vector_subtract(value, vector_set_all(scalar));
}
inline vector_register vector_multiply_scalar(vector_register value, float scalar) noexcept {
    return vector_multiply(value, vector_set_all(scalar));
}
inline vector_register vector_divide_scalar(vector_register value, float scalar) noexcept {
    return vector_divide(value, vector_set_all(scalar));
}

inline vector_register vector_multiply_add(
    vector_register left, vector_register right, vector_register addend) noexcept
{
    return vector_add(vector_multiply(left, right), addend);
}

inline vector_register vector_negate(vector_register value) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = -value.components[index];
    }
    return result;
}
inline vector_register vector_absolute(vector_register value) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = std::abs(value.components[index]);
    }
    return result;
}

// ─── Math ──────────────────────────────────────────────────────────────
inline vector_register vector_square_root(vector_register value) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = std::sqrt(value.components[index]);
    }
    return result;
}
inline vector_register vector_reciprocal_square_root(vector_register value) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = 1.0f / std::sqrt(value.components[index]);
    }
    return result;
}

inline vector_register vector_minimum(vector_register left, vector_register right) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = (left.components[index] < right.components[index])
            ? left.components[index] : right.components[index];
    }
    return result;
}
inline vector_register vector_maximum(vector_register left, vector_register right) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = (left.components[index] > right.components[index])
            ? left.components[index] : right.components[index];
    }
    return result;
}

inline vector_register vector_clamp(vector_register value, vector_register minimum, vector_register maximum) noexcept
{
    return vector_minimum(vector_maximum(value, minimum), maximum);
}

inline vector_register vector_lerp(vector_register first, vector_register second, vector_register factor) noexcept
{
    return vector_add(first, vector_multiply(vector_subtract(second, first), factor));
}

inline vector_register vector_saturate(vector_register value) noexcept {
    return vector_clamp(value, vector_zero(), vector_set_all(1.0f));
}

inline vector_register vector_floor(vector_register value) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index)
        result.components[index] = std::floor(value.components[index]);
    return result;
}

inline vector_register vector_ceiling(vector_register value) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index)
        result.components[index] = std::ceil(value.components[index]);
    return result;
}

inline vector_register vector_round_to_nearest(vector_register value) noexcept {
    vector_register result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = std::nearbyint(value.components[index]);
    }
    return result;
}

// ─── Horizontal reductions ─────────────────────────────────────────────
inline float vector_reduce_sum(vector_register value) noexcept {
    return value.components[0] + value.components[1]
         + value.components[2] + value.components[3];
}
inline float vector_reduce_minimum(vector_register value) noexcept {
    float result = value.components[0];
    for (int index = 1; index < 4; ++index) {
        if (value.components[index] < result) result = value.components[index];
    }
    return result;
}
inline float vector_reduce_maximum(vector_register value) noexcept {
    float result = value.components[0];
    for (int index = 1; index < 4; ++index) {
        if (value.components[index] > result) result = value.components[index];
    }
    return result;
}

// ─── Geometry ──────────────────────────────────────────────────────────
inline float vector_dot_product(vector_register left, vector_register right) noexcept {
    return vector_reduce_sum(vector_multiply(left, right));
}

inline float vector_length_squared(vector_register value) noexcept {
    return vector_dot_product(value, value);
}

inline float vector_length(vector_register value) noexcept {
    return std::sqrt(vector_length_squared(value));
}

inline vector_register vector_normalize(vector_register value) noexcept {
    const float length = vector_length(value);
    return vector_multiply_scalar(value, 1.0f / length);
}

// ─── Integer operations ─────────────────────────────────────────────────

inline vector_register_integer vector_integer_set_all(int scalar) noexcept {
    vector_register_integer result;
    for (int index = 0; index < 4; ++index) {
        result.components[index] = scalar;
    }
    return result;
}

inline vector_register_integer vector_integer_subtract(vector_register_integer left, vector_register_integer right) noexcept
{
    vector_register_integer result;
    for (int index = 0; index < 4; ++index) {
        // Unsigned arithmetic avoids signed-overflow UB.
        result.unsigned_components[index] = left.unsigned_components[index] - right.unsigned_components[index];
    }
    return result;
}

inline vector_register_integer vector_integer_shift_right_logical(vector_register_integer value, int count) noexcept
{
    vector_register_integer result;
    for (int index = 0; index < 4; ++index) {
        result.unsigned_components[index] = value.unsigned_components[index] >> count;
    }
    return result;
}

// ─── Lane insertion ────────────────────────────────────────────────────

inline vector_register vector_set_lane(vector_register value, float scalar, int lane) noexcept
{
    value.components[lane] = scalar;
    return value;
}

// ─── Lane extraction ────────────────────────────────────────────────────
inline float vector_extract_component(vector_register value, int lane) noexcept
{
    return value.components[lane];
}

// ─── Two-source shuffle primitives ──────────────────────────────────────

inline vector_register vector_shuffle_low(vector_register left, vector_register right) noexcept
{
    vector_register result;
    result.components[0] = left.components[0];
    result.components[1] = left.components[1];
    result.components[2] = right.components[0];
    result.components[3] = right.components[1];
    return result;
}

inline vector_register vector_shuffle_high(vector_register left, vector_register right) noexcept
{
    vector_register result;
    result.components[0] = left.components[2];
    result.components[1] = left.components[3];
    result.components[2] = right.components[2];
    result.components[3] = right.components[3];
    return result;
}

inline vector_register vector_shuffle_even(vector_register left, vector_register right) noexcept
{
    vector_register result;
    result.components[0] = left.components[0];
    result.components[1] = left.components[2];
    result.components[2] = right.components[0];
    result.components[3] = right.components[2];
    return result;
}

inline vector_register vector_shuffle_odd(vector_register left, vector_register right) noexcept
{
    vector_register result;
    result.components[0] = left.components[1];
    result.components[1] = left.components[3];
    result.components[2] = right.components[1];
    result.components[3] = right.components[3];
    return result;
}

AFTERMATH_END

