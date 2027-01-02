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

#include <string>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <cassert>
#include <cstdint>

#include "AfterMathInternal.h"
#include "math_simd.h"
#include "math_constants.h"
#include "math_fast_functions.h"   // NEW: FastMath::vector_fast_*
#include "math_float2.h"
#include "math_float3.h"

AFTERMATH_BEGIN

// Forward declarations
class float4;

// ============================================================================
// 4D Vector Class
// ============================================================================

/**
    * @class float4
    * @brief 4-dimensional vector with HLSL-like syntax
    *
    * Represents a 4D vector (x, y, z, w) with SIMD-accelerated storage for
    * 4D graphics, homogeneous coordinates, colors with alpha, and 4D mathematics.
    *
    * @note Platform-agnostic: uses vector_register (SSE, scalar, NEON in future).
    * @note Includes comprehensive HLSL-like function set and color operations.
    */
class alignas(16) float4
{
public:
    // Union: components and SIMD register share the same 16-byte storage.
    union {
        struct {
            float x; ///< X component of the vector
            float y; ///< Y component of the vector
            float z; ///< Z component of the vector
            float w; ///< W component of the vector
        };
        vector_register simd_; ///< SIMD register for optimized operations
    };

    // ============================================================================
    // Constructors
    // ============================================================================

    float4() noexcept : simd_(vector_zero()) {}

    float4(float x, float y, float z, float w) noexcept :
        simd_(vector_set_components(x, y, z, w)) {}

    explicit float4(float scalar) noexcept :
        simd_(vector_set_all(scalar)) {}

    float4(const float2& xy, float z = 0.0f, float w = 0.0f) noexcept
        : simd_(vector_set_components(xy.x, xy.y, z, w)) {}

    float4(const float3& xyz, float w = 0.0f) noexcept
        : simd_(vector_set_components(xyz.x, xyz.y, xyz.z, w)) {}

    float4(const float4&) noexcept = default;

    explicit float4(const float* data) noexcept :
        simd_(vector_load_unaligned(data)) {}

    /**
     * @brief Construct from packed SIMD register.
     * @note Platform-agnostic — accepts __m128 on SSE, or scalar vector_register.
     */
    explicit float4(vector_register simd_val) noexcept : simd_(simd_val) {}

    // ============================================================================
    // Assignment Operators
    // ============================================================================

    float4& operator=(const float4&) noexcept = default;

    float4& operator=(float scalar) noexcept {
        simd_ = vector_set_all(scalar);
        return *this;
    }

    float4& operator=(const float3& xyz) noexcept {
        simd_ = vector_set_components(xyz.x, xyz.y, xyz.z, 0.0f);
        return *this;
    }

    float4& operator=(const float2& xy) noexcept {
        simd_ = vector_set_components(xy.x, xy.y, 0.0f, 0.0f);
        return *this;
    }

    // ============================================================================
    // Compound Assignment Operators
    // ============================================================================

    float4& operator+=(const float4& rhs) noexcept {
        simd_ = vector_add(simd_, rhs.simd_);
        return *this;
    }

    float4& operator-=(const float4& rhs) noexcept {
        simd_ = vector_subtract(simd_, rhs.simd_);
        return *this;
    }

    float4& operator*=(const float4& rhs) noexcept {
        simd_ = vector_multiply(simd_, rhs.simd_);
        return *this;
    }

    float4& operator/=(const float4& rhs) noexcept {
        simd_ = vector_divide(simd_, rhs.simd_);
        return *this;
    }

    float4& operator*=(float scalar) noexcept {
        simd_ = vector_multiply_scalar(simd_, scalar);
        return *this;
    }

    float4& operator/=(float scalar) noexcept {
        simd_ = vector_multiply_scalar(simd_, 1.0f / scalar);
        return *this;
    }

    // ============================================================================
    // Binary Operators
    // ============================================================================

    float4 operator+(const float4& rhs) const noexcept {
        return float4(vector_add(simd_, rhs.simd_));
    }

    float4 operator-(const float4& rhs) const noexcept {
        return float4(vector_subtract(simd_, rhs.simd_));
    }

    // ============================================================================
    // Unary Operators
    // ============================================================================

    float4 operator+() const noexcept { return *this; }

    float4 operator-() const noexcept {
        return float4(vector_negate(simd_));
    }

    // ============================================================================
    // Access Operators
    // ============================================================================

    float& operator[](int index) noexcept {
        assert(index >= 0 && index < 4);
        return (&x)[index];
    }

    const float& operator[](int index) const noexcept {
        assert(index >= 0 && index < 4);
        return (&x)[index];
    }

    // ============================================================================
    // Conversion Operators
    // ============================================================================

    operator const float* () const noexcept { return &x; }
    operator float* () noexcept { return &x; }

    /**
     * @deprecated Prefer explicit get_simd() — implicit conversion to a
     *             register type can cause subtle overload-resolution surprises.
     */
    [[deprecated("Use get_simd() instead")]]
    operator vector_register() const noexcept { return simd_; }

    // ============================================================================
    // Static Constructors
    // ============================================================================

    static float4 zero() noexcept { return float4(0.0f, 0.0f, 0.0f, 0.0f); }
    static float4 one() noexcept { return float4(1.0f, 1.0f, 1.0f, 1.0f); }
    static float4 unit_x() noexcept { return float4(1.0f, 0.0f, 0.0f, 0.0f); }
    static float4 unit_y() noexcept { return float4(0.0f, 1.0f, 0.0f, 0.0f); }
    static float4 unit_z() noexcept { return float4(0.0f, 0.0f, 1.0f, 0.0f); }
    static float4 unit_w() noexcept { return float4(0.0f, 0.0f, 0.0f, 1.0f); }

    static float4 from_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) noexcept {
        return float4(
            static_cast<float>(r) / 255.0f,
            static_cast<float>(g) / 255.0f,
            static_cast<float>(b) / 255.0f,
            static_cast<float>(a) / 255.0f
        );
    }

    static float4 from_color(float r, float g, float b, float a = 1.0f) noexcept {
        return float4(r, g, b, a);
    }

    // ============================================================================
    // Basic Properties
    // ============================================================================

    float length_sq() const noexcept {
        return vector_length_squared(simd_);
    }

    float distance_sq(const float4& other) const noexcept {
        float4 diff = *this - other;
        return diff.length_sq();
    }

    // ============================================================================
    // Swizzle Operations (HLSL style)
    // ============================================================================

    float4 xyzw() const noexcept { return float4(x, y, z, w); }
    float4 yxzw() const noexcept { return float4(y, x, z, w); }
    float4 zxyw() const noexcept { return float4(z, x, y, w); }
    float4 zyxw() const noexcept { return float4(z, y, x, w); }
    float4 wzyx() const noexcept { return float4(w, z, y, x); }
    float4 xyxw() const noexcept { return float4(x, y, x, w); }
    float4 xzxw() const noexcept { return float4(x, z, x, w); }
    float4 yxyw() const noexcept { return float4(y, x, y, w); }
    float4 yzyw() const noexcept { return float4(y, z, y, w); }
    float4 zxzw() const noexcept { return float4(z, x, z, w); }
    float4 zyzw() const noexcept { return float4(z, y, z, w); }

    float3 xyz() const noexcept { return float3(x, y, z); }
    float3 yxz() const noexcept { return float3(y, x, z); }
    float3 zxy() const noexcept { return float3(z, x, y); }
    float3 zyx() const noexcept { return float3(z, y, x); }
    float3 xyx() const noexcept { return float3(x, y, x); }
    float3 xzx() const noexcept { return float3(x, z, x); }
    float3 yxy() const noexcept { return float3(y, x, y); }
    float3 yzy() const noexcept { return float3(y, z, y); }
    float3 zxz() const noexcept { return float3(z, x, z); }
    float3 zyz() const noexcept { return float3(z, y, z); }

    // Color swizzles (as float4)
    float r() const noexcept { return x; }
    float g() const noexcept { return y; }
    float b() const noexcept { return z; }
    float a() const noexcept { return w; }

    float4 grba() const noexcept { return float4(y, x, z, w); }
    float4 brga() const noexcept { return float4(z, x, y, w); }
    float4 bgra() const noexcept { return float4(z, y, x, w); }
    float4 abgr() const noexcept { return float4(w, z, y, x); }
    float4 argb() const noexcept { return float4(w, x, y, z); }
    float4 rbga() const noexcept { return float4(x, z, y, w); }
    float4 gbra() const noexcept { return float4(y, z, x, w); }

    // ============================================================================
    // Utility Methods
    // ============================================================================

    std::string to_string() const {
        char buffer[80];
        std::snprintf(buffer, sizeof(buffer), "(%.3f, %.3f, %.3f, %.3f)", x, y, z, w);
        return std::string(buffer);
    }

    const float* data() const noexcept { return &x; }
    float* data() noexcept { return &x; }

    // SIMD access
    vector_register get_simd() const noexcept { return simd_; }
    void set_simd(vector_register new_simd) noexcept { simd_ = new_simd; }

    static float4 load_unaligned(const float* data) noexcept {
        return float4(vector_load_unaligned(data));
    }

    static float4 load_aligned(const float* data) noexcept {
        return float4(vector_load_aligned(data));
    }

    void store_unaligned(float* data) const noexcept {
        vector_store_unaligned(data, simd_);
    }

    void store_aligned(float* data) const noexcept {
        vector_store_aligned(data, simd_);
    }

    // ============================================================================
    // Color Operations
    // ============================================================================

    float luminance() const noexcept {
        // Rec. 709 weights: 0.2126*R + 0.7152*G + 0.0722*B
        return x * 0.2126f + y * 0.7152f + z * 0.0722f;
    }

    float brightness() const noexcept {
        return (x + y + z) / 3.0f;
    }

    float4 premultiply_alpha() const noexcept {
        return float4(x * w, y * w, z * w, w);
    }

    float4 unpremultiply_alpha() const noexcept {
        if (std::abs(w) < EPSILON) return *this;
        return float4(x / w, y / w, z / w, w);
    }

    float4 grayscale() const noexcept {
        float lum = luminance();
        return float4(lum, lum, lum, w);
    }

    // ============================================================================
    // Geometric Operations
    // ============================================================================

    float4 to_homogeneous() const noexcept {
        return float4(x, y, z, 1.0f);
    }
};

// ============================================================================
// Global Mathematical Functions (HLSL Style)
// ============================================================================

// Vector operations
inline float4 operator*(const float4& lhs, const float4& rhs) noexcept {
    return float4(vector_multiply(lhs.get_simd(), rhs.get_simd()));
}

inline float4 operator/(const float4& lhs, const float4& rhs) noexcept {
    return float4(vector_divide(lhs.get_simd(), rhs.get_simd()));
}

inline float4 operator*(const float4& vec, float scalar) noexcept {
    return float4(vector_multiply_scalar(vec.get_simd(), scalar));
}

inline float4 operator*(float scalar, const float4& vec) noexcept {
    return vec * scalar;
}

inline float4 operator/(const float4& vec, float scalar) noexcept {
    return float4(vector_multiply_scalar(vec.get_simd(), 1.0f / scalar));
}

inline float4 operator/(float scalar, const float4& vec) noexcept {
    return float4(scalar / vec.x, scalar / vec.y, scalar / vec.z, scalar / vec.w);
}

// Length and distance
inline float length(const float4& v) noexcept {
    return vector_length(v.get_simd());
}

inline float length_sq(const float4& v) noexcept {
    return vector_length_squared(v.get_simd());
}

inline float distance(const float4& a, const float4& b) noexcept {
    return length(a - b);
}

inline float distance_sq(const float4& a, const float4& b) noexcept {
    return length_sq(a - b);
}

// Normalization
inline float4 normalize(const float4& v) noexcept {
    float len = length(v);
    if (len < EPSILON) {
        return float4::zero();
    }
    return float4(vector_multiply_scalar(v.get_simd(), 1.0f / len));
}

// Dot products
inline float dot(const float4& a, const float4& b) noexcept {
    return vector_dot_product(a.get_simd(), b.get_simd());
}

inline float dot3(const float4& a, const float4& b) noexcept {
    // Sum of x*x + y*y + z*z (ignore w component)
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Cross product (3D, ignores w component)
inline float4 cross(const float4& a, const float4& b) noexcept {
    return float4(a.y * b.z - a.z * b.y,
                  a.z * b.x - a.x * b.z,
                  a.x * b.y - a.y * b.x,
                  0.0f);
}

// Comparison
inline bool approximately(const float4& a, const float4& b, float epsilon = EPSILON) noexcept {
    return std::abs(a.x - b.x) <= epsilon &&
           std::abs(a.y - b.y) <= epsilon &&
           std::abs(a.z - b.z) <= epsilon &&
           std::abs(a.w - b.w) <= epsilon;
}

inline bool isValid(const float4& v) noexcept {
    return std::isfinite(v.x) &&
           std::isfinite(v.y) &&
           std::isfinite(v.z) &&
           std::isfinite(v.w);
}

inline bool is_normalized(const float4& v, float epsilon = EPSILON) noexcept {
    return std::abs(length_sq(v) - 1.0f) <= epsilon;
}

// Interpolation (clamped to [0, 1] for t — preserves original semantics)
inline float4 lerp(const float4& a, const float4& b, float t) noexcept {
    t = std::max(0.0f, std::min(1.0f, t));
    return float4(vector_lerp(a.get_simd(), b.get_simd(), vector_set_all(t)));
}

// ============================================================================
// HLSL-like Global Functions
// ============================================================================

inline float4 abs(const float4& v) noexcept {
    return float4(vector_absolute(v.get_simd()));
}

inline float4 sign(const float4& v) noexcept {
    // No efficient SSE/NEON instruction — scalar by design.
    return float4((v.x > 0.0f) ? 1.0f : ((v.x < 0.0f) ? -1.0f : 0.0f),
                  (v.y > 0.0f) ? 1.0f : ((v.y < 0.0f) ? -1.0f : 0.0f),
                  (v.z > 0.0f) ? 1.0f : ((v.z < 0.0f) ? -1.0f : 0.0f),
                  (v.w > 0.0f) ? 1.0f : ((v.w < 0.0f) ? -1.0f : 0.0f));
}

inline float4 floor(const float4& v) noexcept {
    return float4(vector_floor(v.get_simd()));
}

inline float4 ceil(const float4& v) noexcept {
    return float4(vector_ceiling(v.get_simd()));
}

inline float4 round(const float4& v) noexcept {
    return float4(vector_round_to_nearest(v.get_simd()));
}

inline float4 frac(const float4& v) noexcept {
    return float4(vector_subtract(v.get_simd(), vector_floor(v.get_simd())));
}

inline float4 pow(const float4& base, const float4& exp) noexcept {
    // No efficient SIMD instruction — scalar.
    return float4(std::pow(base.x, exp.x),
                  std::pow(base.y, exp.y),
                  std::pow(base.z, exp.z),
                  std::pow(base.w, exp.w));
}

inline float4 pow(const float4& base, float exp) noexcept {
    return float4(std::pow(base.x, exp),
                  std::pow(base.y, exp),
                  std::pow(base.z, exp),
                  std::pow(base.w, exp));
}

inline float4 pow(float base, const float4& exp) noexcept {
    return float4(std::pow(base, exp.x),
                  std::pow(base, exp.y),
                  std::pow(base, exp.z),
                  std::pow(base, exp.w));
}

inline float4 saturate(const float4& v) noexcept {
    return float4(vector_saturate(v.get_simd()));
}

inline float4 step(float edge, const float4& v) noexcept {
    // Needs vector_compare_* + vector_select — not yet in wrapper.
    return float4((v.x >= edge) ? 1.0f : 0.0f,
                  (v.y >= edge) ? 1.0f : 0.0f,
                  (v.z >= edge) ? 1.0f : 0.0f,
                  (v.w >= edge) ? 1.0f : 0.0f);
}

inline float4 smoothstep(float edge0, float edge1, const float4& v) noexcept {
    // Same reason as step() — stays scalar until mask primitives exist.
    auto smooth = [edge0, edge1](float t) {
        t = std::max(0.0f, std::min(1.0f, (t - edge0) / (edge1 - edge0)));
        return t * t * (3.0f - 2.0f * t);
    };
    return float4(smooth(v.x), smooth(v.y), smooth(v.z), smooth(v.w));
}

inline float4 min(const float4& a, const float4& b) noexcept {
    return float4(vector_minimum(a.get_simd(), b.get_simd()));
}

inline float4 max(const float4& a, const float4& b) noexcept {
    return float4(vector_maximum(a.get_simd(), b.get_simd()));
}

inline float4 clamp(const float4& v, const float4& min_val, const float4& max_val) noexcept {
    return float4(vector_clamp(v.get_simd(), min_val.get_simd(), max_val.get_simd()));
}

inline float4 clamp(const float4& v, float min_val, float max_val) noexcept {
    return float4(vector_clamp(v.get_simd(),
                               vector_set_all(min_val),
                               vector_set_all(max_val)));
}

// Fast approximate math — see math_fast_functions.h for the algorithm details.
inline float4 sqrt(const float4& value) noexcept {
    return float4(FastMath::vector_fast_square_root(value.get_simd()));
}

inline float4 rsqrt(const float4& value) noexcept {
    return float4(FastMath::vector_fast_inverse_square_root(value.get_simd()));
}

// ============================================================================
// Global Color Operations
// ============================================================================

inline float luminance(const float4& color) noexcept {
    return color.luminance();
}

inline float brightness(const float4& color) noexcept {
    return color.brightness();
}

inline float4 premultiply_alpha(const float4& color) noexcept {
    return color.premultiply_alpha();
}

inline float4 unpremultiply_alpha(const float4& color) noexcept {
    return color.unpremultiply_alpha();
}

inline float4 grayscale(const float4& color) noexcept {
    return color.grayscale();
}

// ============================================================================
// Geometric Operations
// ============================================================================

inline float4 to_homogeneous(const float4& vec) noexcept {
    return vec.to_homogeneous();
}

// ============================================================================
// Angle Operations
// ============================================================================

inline float4 radians(const float4& degrees_value) noexcept {
    return degrees_value * Constants::DEG_TO_RAD;
}

inline float4 degrees(const float4& radians_value) noexcept {
    return radians_value * Constants::RAD_TO_DEG;
}

// ============================================================================
// Axis-aligned rotations (radians) — rotate .xyz, preserve .w
// ============================================================================
//
// Same convention as float3::rotate_x/y/z. The w component is untouched:
// this is a rotation of the xyz sub-vector, not a projective transform.
// For a homogeneous point with w=1 the result is the rotated point with w=1.

inline float4 rotate_x(const float4& v, float radians_angle) noexcept {
    const float c = std::cos(radians_angle);
    const float s = std::sin(radians_angle);
    return float4(v.x, v.y * c - v.z * s, v.y * s + v.z * c, v.w);
}

inline float4 rotate_y(const float4& v, float radians_angle) noexcept {
    const float c = std::cos(radians_angle);
    const float s = std::sin(radians_angle);
    return float4(v.x * c + v.z * s, v.y, -v.x * s + v.z * c, v.w);
}

inline float4 rotate_z(const float4& v, float radians_angle) noexcept {
    const float c = std::cos(radians_angle);
    const float s = std::sin(radians_angle);
    return float4(v.x * c - v.y * s, v.x * s + v.y * c, v.z, v.w);
}

// ============================================================================
// Axis-aligned rotations (degrees) — convenience wrappers
// ============================================================================

inline float4 rotate_x_degrees(const float4& v, float degrees_angle) noexcept {
    return rotate_x(v, radians(degrees_angle));
}

inline float4 rotate_y_degrees(const float4& v, float degrees_angle) noexcept {
    return rotate_y(v, radians(degrees_angle));
}

inline float4 rotate_z_degrees(const float4& v, float degrees_angle) noexcept {
    return rotate_z(v, radians(degrees_angle));
}

// ============================================================================
// Rotation around an arbitrary axis (Rodrigues' formula, radians)
// ============================================================================

inline float4 rotate(const float4& v, const float3& axis, float radians_angle) noexcept {
    const float3 rotated_xyz = rotate(v.xyz(), axis, radians_angle);
    return float4(rotated_xyz.x, rotated_xyz.y, rotated_xyz.z, v.w);
}

// ============================================================================
// Euler rotation (radians / degrees) — rotate .xyz, preserve .w
// ============================================================================

inline float4 rotate_euler(const float4& v, const float3& euler_radians) noexcept {
    const float3 rotated_xyz = rotate_euler(v.xyz(), euler_radians);
    return float4(rotated_xyz.x, rotated_xyz.y, rotated_xyz.z, v.w);
}

inline float4 rotate_euler_degrees(const float4& v, const float3& euler_degrees) noexcept {
    return rotate_euler(v, radians(euler_degrees));
}

// ============================================================================
// Comparison Operators
// ============================================================================

inline bool operator==(const float4& a, const float4& b) noexcept {
    return approximately(a, b);
}

inline bool operator!=(const float4& a, const float4& b) noexcept {
    return !approximately(a, b);
}

// ============================================================================
// Useful Constants
// ============================================================================

AFTERMATH_INLINE_VAR const float4 float4_Zero(0.0f, 0.0f, 0.0f, 0.0f);
AFTERMATH_INLINE_VAR const float4 float4_One(1.0f, 1.0f, 1.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_UnitX(1.0f, 0.0f, 0.0f, 0.0f);
AFTERMATH_INLINE_VAR const float4 float4_UnitY(0.0f, 1.0f, 0.0f, 0.0f);
AFTERMATH_INLINE_VAR const float4 float4_UnitZ(0.0f, 0.0f, 1.0f, 0.0f);
AFTERMATH_INLINE_VAR const float4 float4_UnitW(0.0f, 0.0f, 0.0f, 1.0f);

// Color constants
AFTERMATH_INLINE_VAR const float4 float4_Red(1.0f, 0.0f, 0.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Green(0.0f, 1.0f, 0.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Blue(0.0f, 0.0f, 1.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_White(1.0f, 1.0f, 1.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Black(0.0f, 0.0f, 0.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Transparent(0.0f, 0.0f, 0.0f, 0.0f);
AFTERMATH_INLINE_VAR const float4 float4_Yellow(1.0f, 1.0f, 0.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Cyan(0.0f, 1.0f, 1.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Magenta(1.0f, 0.0f, 1.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Gray(0.5f, 0.5f, 0.5f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Silver(0.75f, 0.75f, 0.75f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Purple(0.5f, 0.0f, 0.5f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Orange(1.0f, 0.5f, 0.0f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Brown(0.6f, 0.4f, 0.2f, 1.0f);
AFTERMATH_INLINE_VAR const float4 float4_Pink(1.0f, 0.75f, 0.8f, 1.0f);

AFTERMATH_END
