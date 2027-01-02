// Author: DeepSeek
// Test suite for AfterMath::float4 class

#include "AutotestCore.h"

namespace AfterMathTests
{
    void RunFloat4Tests(TestSuite& suite)
    {
        using namespace AfterMath;

        // ============================================================================
        // 1. Constructors
        // ============================================================================
        suite.section("Constructors");

        // Default constructor test
        {
            float4 v;
            suite.assert_approximately_equal(v.x, 0.0f, "Default constructor x");
            suite.assert_approximately_equal(v.y, 0.0f, "Default constructor y");
            suite.assert_approximately_equal(v.z, 0.0f, "Default constructor z");
            suite.assert_approximately_equal(v.w, 0.0f, "Default constructor w");
        }

        // Component constructor test
        {
            float4 v(1.5f, 2.5f, 3.5f, 4.5f);
            suite.assert_approximately_equal(v.x, 1.5f, "Component constructor x");
            suite.assert_approximately_equal(v.y, 2.5f, "Component constructor y");
            suite.assert_approximately_equal(v.z, 3.5f, "Component constructor z");
            suite.assert_approximately_equal(v.w, 4.5f, "Component constructor w");
        }

        // Scalar constructor test
        {
            float4 v(3.0f);
            suite.assert_approximately_equal(v.x, 3.0f, "Scalar constructor x");
            suite.assert_approximately_equal(v.y, 3.0f, "Scalar constructor y");
            suite.assert_approximately_equal(v.z, 3.0f, "Scalar constructor z");
            suite.assert_approximately_equal(v.w, 3.0f, "Scalar constructor w");
        }

        // Array constructor test
        {
            float data[4] = { 4.0f, 5.0f, 6.0f, 7.0f };
            float4 v(data);
            suite.assert_approximately_equal(v.x, 4.0f, "Array constructor x");
            suite.assert_approximately_equal(v.y, 5.0f, "Array constructor y");
            suite.assert_approximately_equal(v.z, 6.0f, "Array constructor z");
            suite.assert_approximately_equal(v.w, 7.0f, "Array constructor w");
        }

        // Copy constructor test
        {
            float4 original(6.0f, 7.0f, 8.0f, 9.0f);
            float4 copy(original);
            suite.assert_approximately_equal(copy.x, 6.0f, "Copy constructor x");
            suite.assert_approximately_equal(copy.y, 7.0f, "Copy constructor y");
            suite.assert_approximately_equal(copy.z, 8.0f, "Copy constructor z");
            suite.assert_approximately_equal(copy.w, 9.0f, "Copy constructor w");
        }

        // Static constructors test
        {
            suite.assert_approximately_equal(float4::zero(), float4(0.0f, 0.0f, 0.0f, 0.0f), "zero()");
            suite.assert_approximately_equal(float4::one(), float4(1.0f, 1.0f, 1.0f, 1.0f), "one()");
            suite.assert_approximately_equal(float4::unit_x(), float4(1.0f, 0.0f, 0.0f, 0.0f), "unit_x()");
            suite.assert_approximately_equal(float4::unit_y(), float4(0.0f, 1.0f, 0.0f, 0.0f), "unit_y()");
            suite.assert_approximately_equal(float4::unit_z(), float4(0.0f, 0.0f, 1.0f, 0.0f), "unit_z()");
            suite.assert_approximately_equal(float4::unit_w(), float4(0.0f, 0.0f, 0.0f, 1.0f), "unit_w()");
        }

        // Static color constructors test
        {
            // Test from_rgba
            float4 rgba_color = float4::from_rgba(255, 128, 64, 200);
            suite.assert_approximately_equal(rgba_color.x, 1.0f, "from_rgba() red", 0.01f);
            suite.assert_approximately_equal(rgba_color.y, 128.0f / 255.0f, "from_rgba() green", 0.01f);
            suite.assert_approximately_equal(rgba_color.z, 64.0f / 255.0f, "from_rgba() blue", 0.01f);
            suite.assert_approximately_equal(rgba_color.w, 200.0f / 255.0f, "from_rgba() alpha", 0.01f);

            // Test from_color
            float4 float_color = float4::from_color(0.2f, 0.4f, 0.6f, 0.8f);
            suite.assert_approximately_equal(float_color, float4(0.2f, 0.4f, 0.6f, 0.8f), "from_color()");
        }

        // ============================================================================
        // 2. Assignment Operators
        // ============================================================================
        suite.section("Assignment Operators");

        // Scalar assignment test
        {
            float4 v;
            v = 2.5f;
            suite.assert_approximately_equal(v.x, 2.5f, "Scalar assignment x");
            suite.assert_approximately_equal(v.y, 2.5f, "Scalar assignment y");
            suite.assert_approximately_equal(v.z, 2.5f, "Scalar assignment z");
            suite.assert_approximately_equal(v.w, 2.5f, "Scalar assignment w");
        }

        // Compound assignment operators test
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);

            v += float4(3.0f, 4.0f, 5.0f, 6.0f);
            suite.assert_approximately_equal(v, float4(4.0f, 6.0f, 8.0f, 10.0f), "Operator +=");

            v -= float4(1.0f, 2.0f, 3.0f, 4.0f);
            suite.assert_approximately_equal(v, float4(3.0f, 4.0f, 5.0f, 6.0f), "Operator -=");

            v *= float4(2.0f, 3.0f, 4.0f, 5.0f);
            suite.assert_approximately_equal(v, float4(6.0f, 12.0f, 20.0f, 30.0f), "Operator *=");

            v /= float4(2.0f, 3.0f, 4.0f, 5.0f);
            suite.assert_approximately_equal(v, float4(3.0f, 4.0f, 5.0f, 6.0f), "Operator /=");

            v *= 2.0f;
            suite.assert_approximately_equal(v, float4(6.0f, 8.0f, 10.0f, 12.0f), "Operator *= scalar");

            v /= 2.0f;
            suite.assert_approximately_equal(v, float4(3.0f, 4.0f, 5.0f, 6.0f), "Operator /= scalar");
        }

        // ============================================================================
        // 3. Binary and Unary Operators
        // ============================================================================
        suite.section("Binary and Unary Operators");

        // Addition test
        {
            float4 a(1.0f, 2.0f, 3.0f, 4.0f);
            float4 b(4.0f, 5.0f, 6.0f, 7.0f);
            float4 result = a + b;
            suite.assert_approximately_equal(result, float4(5.0f, 7.0f, 9.0f, 11.0f), "Operator +");
        }

        // Subtraction test
        {
            float4 a(5.0f, 6.0f, 7.0f, 8.0f);
            float4 b(2.0f, 3.0f, 4.0f, 5.0f);
            float4 result = a - b;
            suite.assert_approximately_equal(result, float4(3.0f, 3.0f, 3.0f, 3.0f), "Operator -");
        }

        // Component-wise multiplication test
        {
            float4 a(2.0f, 3.0f, 4.0f, 5.0f);
            float4 b(1.0f, 2.0f, 3.0f, 4.0f);
            float4 result = a * b;
            suite.assert_approximately_equal(result, float4(2.0f, 6.0f, 12.0f, 20.0f), "Operator * (component-wise)");
        }

        // Component-wise division test
        {
            float4 a(6.0f, 8.0f, 10.0f, 12.0f);
            float4 b(2.0f, 4.0f, 5.0f, 6.0f);
            float4 result = a / b;
            suite.assert_approximately_equal(result, float4(3.0f, 2.0f, 2.0f, 2.0f), "Operator / (component-wise)");
        }

        // Unary operators test
        {
            float4 a(1.0f, -2.0f, 3.0f, -4.0f);
            suite.assert_approximately_equal(+a, float4(1.0f, -2.0f, 3.0f, -4.0f), "Unary +");
            suite.assert_approximately_equal(-a, float4(-1.0f, 2.0f, -3.0f, 4.0f), "Unary -");
        }

        // Scalar operations test
        {
            float4 v(2.0f, 3.0f, 4.0f, 5.0f);

            float4 result1 = v * 2.0f;
            suite.assert_approximately_equal(result1, float4(4.0f, 6.0f, 8.0f, 10.0f), "Vector * scalar");

            float4 result2 = 2.0f * v;
            suite.assert_approximately_equal(result2, float4(4.0f, 6.0f, 8.0f, 10.0f), "Scalar * vector");

            float4 result3 = v / 2.0f;
            suite.assert_approximately_equal(result3, float4(1.0f, 1.5f, 2.0f, 2.5f), "Vector / scalar");
        }

        // ============================================================================
        // 4. Access and Conversion Operators
        // ============================================================================
        suite.section("Access and Conversion Operators");

        // Index operator test
        {
            float4 v(7.0f, 8.0f, 9.0f, 10.0f);
            suite.assert_approximately_equal(v[0], 7.0f, "Operator [] index 0");
            suite.assert_approximately_equal(v[1], 8.0f, "Operator [] index 1");
            suite.assert_approximately_equal(v[2], 9.0f, "Operator [] index 2");
            suite.assert_approximately_equal(v[3], 10.0f, "Operator [] index 3");

            v[0] = 11.0f;
            v[1] = 12.0f;
            v[2] = 13.0f;
            v[3] = 14.0f;
            suite.assert_approximately_equal(v.x, 11.0f, "Operator [] mutable x");
            suite.assert_approximately_equal(v.y, 12.0f, "Operator [] mutable y");
            suite.assert_approximately_equal(v.z, 13.0f, "Operator [] mutable z");
            suite.assert_approximately_equal(v.w, 14.0f, "Operator [] mutable w");
        }

        // Conversion to pointer test
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            const float* ptr = v;
            suite.assert_approximately_equal(ptr[0], 1.0f, "Conversion to const float* index 0");
            suite.assert_approximately_equal(ptr[1], 2.0f, "Conversion to const float* index 1");
            suite.assert_approximately_equal(ptr[2], 3.0f, "Conversion to const float* index 2");
            suite.assert_approximately_equal(ptr[3], 4.0f, "Conversion to const float* index 3");

            float* mutable_ptr = v;
            mutable_ptr[0] = 5.0f;
            suite.assert_approximately_equal(v.x, 5.0f, "Conversion to float* mutable");
        }

        // Conversion to vector_register test (float4)
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            vector_register simd = v.get_simd();
            alignas(16) float temp[vector_register_width];
            vector_store_aligned(temp, simd);
            suite.assert_approximately_equal(temp[0], 1.0f, "Conversion to vector_register x", 1e-6f);
            suite.assert_approximately_equal(temp[1], 2.0f, "Conversion to vector_register y", 1e-6f);
            suite.assert_approximately_equal(temp[2], 3.0f, "Conversion to vector_register z", 1e-6f);
            suite.assert_approximately_equal(temp[3], 4.0f, "Conversion to vector_register w", 1e-6f);
        }

        // ============================================================================
        // 5. Mathematical Functions (Global Functions)
        // ============================================================================
        suite.section("Mathematical Functions (Global)");

        // Length test
        {
            float4 v(2.0f, 3.0f, 6.0f, 8.0f);
            // √(4 + 9 + 36 + 64) = √113 approx 10.6301
            float expected_length = std::sqrt(113.0f);
            suite.assert_approximately_equal(length(v), expected_length, "length()", 1e-6f);
            suite.assert_approximately_equal(length_sq(v), 113.0f, "length_sq()");

            float4 zero(0.0f, 0.0f, 0.0f, 0.0f);
            suite.assert_approximately_equal(length(zero), 0.0f, "length() of zero vector");
        }

        // Normalization test
        {
            float4 v(2.0f, 3.0f, 6.0f, 8.0f);
            float4 normalized = normalize(v);
            float expected_len = 1.0f;
            suite.assert_approximately_equal(length(normalized), expected_len, "normalize() length", 1e-6f);

            float len = length(v);
            suite.assert_approximately_equal(normalized.x, 2.0f / len, "normalize() x", 1e-6f);
            suite.assert_approximately_equal(normalized.y, 3.0f / len, "normalize() y", 1e-6f);
            suite.assert_approximately_equal(normalized.z, 6.0f / len, "normalize() z", 1e-6f);
            suite.assert_approximately_equal(normalized.w, 8.0f / len, "normalize() w", 1e-6f);

            // Test normalization of zero vector
            float4 zero(0.0f, 0.0f, 0.0f, 0.0f);
            float4 zero_norm = normalize(zero);
            suite.assert_approximately_equal(zero_norm, float4::zero(), "normalize() zero vector");
        }

        // Dot product test
        {
            float4 a(1.0f, 2.0f, 3.0f, 4.0f);
            float4 b(5.0f, 6.0f, 7.0f, 8.0f);
            float dot_result = dot(a, b);
            // 1*5 + 2*6 + 3*7 + 4*8 = 5 + 12 + 21 + 32 = 70
            suite.assert_approximately_equal(dot_result, 70.0f, "dot()");

            // Orthogonal vectors
            float4 orth1(1.0f, 0.0f, 0.0f, 0.0f);
            float4 orth2(0.0f, 1.0f, 0.0f, 0.0f);
            suite.assert_approximately_equal(dot(orth1, orth2), 0.0f, "dot() orthogonal vectors");
        }

        // 3D dot product test (ignores w)
        {
            float4 a(1.0f, 2.0f, 3.0f, 4.0f);
            float4 b(5.0f, 6.0f, 7.0f, 8.0f);
            float dot3_result = dot3(a, b);
            // 1*5 + 2*6 + 3*7 = 5 + 12 + 21 = 38 (ignores w components)
            suite.assert_approximately_equal(dot3_result, 38.0f, "dot3()");
        }

        // Cross product test (3D, ignores w)
        {
            float4 a(1.0f, 0.0f, 0.0f, 0.0f);
            float4 b(0.0f, 1.0f, 0.0f, 0.0f);
            float4 cross_result = cross(a, b);
            suite.assert_approximately_equal(cross_result, float4(0.0f, 0.0f, 1.0f, 0.0f), "cross() i * j = k");

            float4 c(2.0f, 3.0f, 4.0f, 5.0f);
            float4 d(5.0f, 6.0f, 7.0f, 8.0f);
            float4 cross2 = cross(c, d);
            // (3*7 - 4*6, 4*5 - 2*7, 2*6 - 3*5, 0) = (21-24, 20-14, 12-15, 0) = (-3, 6, -3, 0)
            suite.assert_approximately_equal(cross2, float4(-3.0f, 6.0f, -3.0f, 0.0f), "cross() arbitrary vectors");

            // Cross product of vector with itself is zero
            suite.assert_approximately_equal(cross(a, a), float4(0.0f, 0.0f, 0.0f, 0.0f), "cross() vector with itself");
        }

        // Distance test
        {
            float4 a(1.0f, 2.0f, 3.0f, 4.0f);
            float4 b(5.0f, 6.0f, 7.0f, 8.0f);
            float dist = distance(a, b);
            float dist_sq = distance_sq(a, b);

            // (5-1)² + (6-2)² + (7-3)² + (8-4)² = 16 + 16 + 16 + 16 = 64
            suite.assert_approximately_equal(dist, std::sqrt(64.0f), "distance()");
            suite.assert_approximately_equal(dist_sq, 64.0f, "distance_sq()");
        }

        // ============================================================================
        // 6. HLSL-like Functions (Global Functions)
        // ============================================================================
        suite.section("HLSL-like Functions (Global)");

        // Test abs
        {
            float4 v(-1.5f, 2.5f, -3.5f, 4.5f);
            float4 result = abs(v);
            suite.assert_approximately_equal(result, float4(1.5f, 2.5f, 3.5f, 4.5f), "abs()");
        }

        // Test sign
        {
            float4 v(-2.0f, 0.0f, 3.0f, -0.0f);
            float4 result = sign(v);
            suite.assert_approximately_equal(result, float4(-1.0f, 0.0f, 1.0f, 0.0f), "sign()");
        }

        // Test floor
        {
            float4 v(1.7f, -2.3f, 3.9f, -4.1f);
            float4 result = floor(v);
            suite.assert_approximately_equal(result, float4(1.0f, -3.0f, 3.0f, -5.0f), "floor()");
        }

        // Test ceil
        {
            float4 v(1.2f, -2.7f, 3.1f, -4.9f);
            float4 result = ceil(v);
            suite.assert_approximately_equal(result, float4(2.0f, -2.0f, 4.0f, -4.0f), "ceil()");
        }

        // Test round
        {
            float4 v(1.4f, 1.6f, -1.5f, -2.5f);
            float4 result = round(v);
            suite.assert_approximately_equal(result, float4(1.0f, 2.0f, -2.0f, -2.0f), "round()");
        }

        // Test frac
        {
            float4 v(1.7f, -2.3f, 3.0f, -4.9f);
            float4 result = frac(v);
            suite.assert_approximately_equal(result.x, 0.7f, "frac() x", 1e-6f);
            suite.assert_approximately_equal(result.y, 0.7f, "frac() y", 1e-6f); // -2.3 - (-3) = 0.7
            suite.assert_approximately_equal(result.z, 0.0f, "frac() z", 1e-6f);
            suite.assert_approximately_equal(result.w, 0.1f, "frac() w", 1e-6f); // -4.9 - (-5) = 0.1
        }

        // Test saturate
        {
            float4 v(-0.5f, 0.5f, 1.5f, 0.0f);
            float4 result = saturate(v);
            suite.assert_approximately_equal(result, float4(0.0f, 0.5f, 1.0f, 0.0f), "saturate()");
        }

        // Test step
        {
            float4 v(0.5f, 1.0f, 1.5f, 2.0f);
            float4 result = step(1.0f, v);
            suite.assert_approximately_equal(result, float4(0.0f, 1.0f, 1.0f, 1.0f), "step()");
        }

        // Test smoothstep
        {
            float4 v(0.0f, 0.5f, 1.0f, 2.0f);
            float4 result = smoothstep(0.0f, 1.0f, v);
            suite.assert_approximately_equal(result.x, 0.0f, "smoothstep() edge0", 1e-6f);
            suite.assert_approximately_equal(result.y, 0.5f, "smoothstep() middle", 0.01f);
            suite.assert_approximately_equal(result.z, 1.0f, "smoothstep() edge1", 1e-6f);
            suite.assert_approximately_equal(result.w, 1.0f, "smoothstep() beyond edge1", 1e-6f);
        }

        // Test min/max
        {
            float4 a(1.0f, 3.0f, 5.0f, 7.0f);
            float4 b(2.0f, 2.0f, 6.0f, 8.0f);

            float4 min_result = min(a, b);
            suite.assert_approximately_equal(min_result, float4(1.0f, 2.0f, 5.0f, 7.0f), "min()");

            float4 max_result = max(a, b);
            suite.assert_approximately_equal(max_result, float4(2.0f, 3.0f, 6.0f, 8.0f), "max()");
        }

        // Test clamp
        {
            float4 v(0.5f, 1.5f, -0.5f, 2.0f);
            float4 min_val(0.0f, 0.0f, 0.0f, 0.0f);
            float4 max_val(1.0f, 1.0f, 1.0f, 1.0f);
            float4 result = clamp(v, min_val, max_val);
            suite.assert_approximately_equal(result, float4(0.5f, 1.0f, 0.0f, 1.0f), "clamp() with vectors");

            float4 scalar_result = clamp(v, 0.0f, 1.0f);
            suite.assert_approximately_equal(scalar_result, float4(0.5f, 1.0f, 0.0f, 1.0f), "clamp() with scalars");
        }

        // ============================================================================
        // 7. Color Operations
        // ============================================================================
        suite.section("Color Operations");

        // Test luminance
        {
            // White color: (1, 1, 1, 1)
            // Luminance = 0.2126*1 + 0.7152*1 + 0.0722*1 = 1.0
            float4 white(1.0f, 1.0f, 1.0f, 1.0f);
            suite.assert_approximately_equal(luminance(white), 1.0f, "luminance() white", 1e-6f);

            // Red color: (1, 0, 0, 1)
            // Luminance = 0.2126*1 + 0.7152*0 + 0.0722*0 = 0.2126
            float4 red(1.0f, 0.0f, 0.0f, 1.0f);
            suite.assert_approximately_equal(luminance(red), 0.2126f, "luminance() red", 1e-6f);

            // Green color: (0, 1, 0, 1)
            // Luminance = 0.2126*0 + 0.7152*1 + 0.0722*0 = 0.7152
            float4 green(0.0f, 1.0f, 0.0f, 1.0f);
            suite.assert_approximately_equal(luminance(green), 0.7152f, "luminance() green", 1e-6f);

            // Blue color: (0, 0, 1, 1)
            // Luminance = 0.2126*0 + 0.7152*0 + 0.0722*1 = 0.0722
            float4 blue(0.0f, 0.0f, 1.0f, 1.0f);
            suite.assert_approximately_equal(luminance(blue), 0.0722f, "luminance() blue", 1e-6f);
        }

        // Test brightness
        {
            // White color: (1, 1, 1, 1)
            // Brightness = (1 + 1 + 1) / 3 = 1.0
            float4 white(1.0f, 1.0f, 1.0f, 1.0f);
            suite.assert_approximately_equal(brightness(white), 1.0f, "brightness() white");

            // Gray color: (0.5, 0.5, 0.5, 1.0)
            // Brightness = (0.5 + 0.5 + 0.5) / 3 = 0.5
            float4 gray(0.5f, 0.5f, 0.5f, 1.0f);
            suite.assert_approximately_equal(brightness(gray), 0.5f, "brightness() gray");
        }

        // Test premultiply_alpha
        {
            float4 color(0.5f, 0.6f, 0.7f, 0.8f);
            float4 premultiplied = premultiply_alpha(color);
            // RGB components multiplied by alpha, alpha remains the same
            suite.assert_approximately_equal(premultiplied.x, 0.5f * 0.8f, "premultiply_alpha() red", 1e-6f);
            suite.assert_approximately_equal(premultiplied.y, 0.6f * 0.8f, "premultiply_alpha() green", 1e-6f);
            suite.assert_approximately_equal(premultiplied.z, 0.7f * 0.8f, "premultiply_alpha() blue", 1e-6f);
            suite.assert_approximately_equal(premultiplied.w, 0.8f, "premultiply_alpha() alpha unchanged");

            // Test with alpha = 0
            float4 transparent(0.5f, 0.6f, 0.7f, 0.0f);
            float4 premult_transparent = premultiply_alpha(transparent);
            suite.assert_approximately_equal(premult_transparent, float4(0.0f, 0.0f, 0.0f, 0.0f), "premultiply_alpha() with alpha=0");
        }

        // Test unpremultiply_alpha
        {
            // Create premultiplied color
            float4 premultiplied(0.4f, 0.48f, 0.56f, 0.8f); // (0.5*0.8, 0.6*0.8, 0.7*0.8, 0.8)
            float4 unpremultiplied = unpremultiply_alpha(premultiplied);
            // Should get original color (0.5, 0.6, 0.7, 0.8)
            suite.assert_approximately_equal(unpremultiplied.x, 0.5f, "unpremultiply_alpha() red", 1e-6f);
            suite.assert_approximately_equal(unpremultiplied.y, 0.6f, "unpremultiply_alpha() green", 1e-6f);
            suite.assert_approximately_equal(unpremultiplied.z, 0.7f, "unpremultiply_alpha() blue", 1e-6f);
            suite.assert_approximately_equal(unpremultiplied.w, 0.8f, "unpremultiply_alpha() alpha unchanged");

            // Test with alpha = 0 (should return original vector)
            float4 transparent(0.5f, 0.6f, 0.7f, 0.0f);
            float4 unpremult_transparent = unpremultiply_alpha(transparent);
            suite.assert_approximately_equal(unpremult_transparent, transparent, "unpremultiply_alpha() with alpha=0");
        }

        // Test grayscale
        {
            float4 color(0.5f, 0.6f, 0.7f, 0.8f);
            float lum = luminance(color);
            float4 grayscale_result = grayscale(color);

            suite.assert_approximately_equal(grayscale_result.x, lum, "grayscale() red = luminance", 1e-6f);
            suite.assert_approximately_equal(grayscale_result.y, lum, "grayscale() green = luminance", 1e-6f);
            suite.assert_approximately_equal(grayscale_result.z, lum, "grayscale() blue = luminance", 1e-6f);
            suite.assert_approximately_equal(grayscale_result.w, 0.8f, "grayscale() alpha unchanged");
        }

        // ============================================================================
        // 8. Geometric Operations
        // ============================================================================
        suite.section("Geometric Operations");

        // Test to_homogeneous
        {
            float4 point(2.0f, 3.0f, 4.0f, 0.5f);
            float4 homogeneous = to_homogeneous(point);
            // Should set w=1, preserve other components
            suite.assert_approximately_equal(homogeneous, float4(2.0f, 3.0f, 4.0f, 1.0f), "to_homogeneous()");
        }

        // ============================================================================
        // 9. Swizzle Operations
        // ============================================================================
        suite.section("Swizzle Operations");

        {
            float4 v(2.0f, 3.0f, 4.0f, 5.0f);

            // 2-component swizzles (if implemented - commented out as they return float2)
            // suite.assert_approximately_equal(v.xy(), float2(2.0f, 3.0f), "xy()");
            // suite.assert_approximately_equal(v.xz(), float2(2.0f, 4.0f), "xz()");
            // suite.assert_approximately_equal(v.xw(), float2(2.0f, 5.0f), "xw()");
            // suite.assert_approximately_equal(v.yz(), float2(3.0f, 4.0f), "yz()");
            // suite.assert_approximately_equal(v.yw(), float2(3.0f, 5.0f), "yw()");
            // suite.assert_approximately_equal(v.zw(), float2(4.0f, 5.0f), "zw()");

            // 3-component swizzles (if implemented - commented out as they return float3)
            // suite.assert_approximately_equal(v.xyz(), float3(2.0f, 3.0f, 4.0f), "xyz()");
            // suite.assert_approximately_equal(v.xyw(), float3(2.0f, 3.0f, 5.0f), "xyw()");
            // suite.assert_approximately_equal(v.xzw(), float3(2.0f, 4.0f, 5.0f), "xzw()");
            // suite.assert_approximately_equal(v.yzw(), float3(3.0f, 4.0f, 5.0f), "yzw()");

            // 4-component swizzles
            suite.assert_approximately_equal(v.yxzw(), float4(3.0f, 2.0f, 4.0f, 5.0f), "yxzw()");
            suite.assert_approximately_equal(v.zxyw(), float4(4.0f, 2.0f, 3.0f, 5.0f), "zxyw()");
            suite.assert_approximately_equal(v.zyxw(), float4(4.0f, 3.0f, 2.0f, 5.0f), "zyxw()");
            suite.assert_approximately_equal(v.wzyx(), float4(5.0f, 4.0f, 3.0f, 2.0f), "wzyx()");
            suite.assert_approximately_equal(v.xyxw(), float4(2.0f, 3.0f, 2.0f, 5.0f), "xyxw()");
            suite.assert_approximately_equal(v.xzxw(), float4(2.0f, 4.0f, 2.0f, 5.0f), "xzxw()");
            suite.assert_approximately_equal(v.yxyw(), float4(3.0f, 2.0f, 3.0f, 5.0f), "yxyw()");
            suite.assert_approximately_equal(v.yzyw(), float4(3.0f, 4.0f, 3.0f, 5.0f), "yzyw()");
            suite.assert_approximately_equal(v.zxzw(), float4(4.0f, 2.0f, 4.0f, 5.0f), "zxzw()");
            suite.assert_approximately_equal(v.zyzw(), float4(4.0f, 3.0f, 4.0f, 5.0f), "zyzw()");

            // Color swizzles
            suite.assert_approximately_equal(v.r(), 2.0f, "r()");
            suite.assert_approximately_equal(v.g(), 3.0f, "g()");
            suite.assert_approximately_equal(v.b(), 4.0f, "b()");
            suite.assert_approximately_equal(v.a(), 5.0f, "a()");
            // 2-component color swizzles (if implemented)
            // suite.assert_approximately_equal(v.rg(), float2(2.0f, 3.0f), "rg()");
            // suite.assert_approximately_equal(v.rb(), float2(2.0f, 4.0f), "rb()");
            // suite.assert_approximately_equal(v.ra(), float2(2.0f, 5.0f), "ra()");
            // suite.assert_approximately_equal(v.gb(), float2(3.0f, 4.0f), "gb()");
            // suite.assert_approximately_equal(v.ga(), float2(3.0f, 5.0f), "ga()");
            // suite.assert_approximately_equal(v.ba(), float2(4.0f, 5.0f), "ba()");
            // 3-component color swizzles (if implemented)
            // suite.assert_approximately_equal(v.rgb(), float3(2.0f, 3.0f, 4.0f), "rgb()");
            // suite.assert_approximately_equal(v.rga(), float3(2.0f, 3.0f, 5.0f), "rga()");
            // suite.assert_approximately_equal(v.rba(), float3(2.0f, 4.0f, 5.0f), "rba()");
            // suite.assert_approximately_equal(v.gba(), float3(3.0f, 4.0f, 5.0f), "gba()");
            // 4-component color swizzles
            suite.assert_approximately_equal(v.grba(), float4(3.0f, 2.0f, 4.0f, 5.0f), "grba()");
            suite.assert_approximately_equal(v.brga(), float4(4.0f, 2.0f, 3.0f, 5.0f), "brga()");
            suite.assert_approximately_equal(v.bgra(), float4(4.0f, 3.0f, 2.0f, 5.0f), "bgra()");
            suite.assert_approximately_equal(v.abgr(), float4(5.0f, 4.0f, 3.0f, 2.0f), "abgr()");
            suite.assert_approximately_equal(v.argb(), float4(5.0f, 2.0f, 3.0f, 4.0f), "argb()");
            suite.assert_approximately_equal(v.rbga(), float4(2.0f, 4.0f, 3.0f, 5.0f), "rbga()");
            suite.assert_approximately_equal(v.gbra(), float4(3.0f, 4.0f, 2.0f, 5.0f), "gbra()");
        }

        // ============================================================================
        // 10. Utility Methods
        // ============================================================================
        suite.section("Utility Methods");

        // Test isValid
        {
            float4 valid(1.0f, 2.0f, 3.0f, 4.0f);
            suite.assert_true(isValid(valid), "isValid() for valid vector");
            suite.skip_test("isValid() with NaN/INF", "Requires special NaN/INF construction");
        }

        // Test approximately
        {
            float4 a(1.0f, 2.0f, 3.0f, 4.0f);
            float4 b(1.000001f, 2.000001f, 3.000001f, 4.000001f);
            float4 c(1.1f, 2.1f, 3.1f, 4.1f);

            suite.assert_true(approximately(a, b, 1e-5f), "approximately() within epsilon");
            suite.assert_false(approximately(a, c, 1e-5f), "approximately() outside epsilon");
        }

        // Test approximately_zero
        {
            float4 zero(0.0f, 0.0f, 0.0f, 0.0f);
            float4 near_zero(0.000001f, 0.000001f, 0.000001f, 0.000001f);
            float4 not_zero(0.1f, 0.1f, 0.1f, 0.1f);

            suite.assert_true(approximately_zero(zero, 1e-5f), "approximately_zero() for zero");
            suite.assert_true(approximately_zero(near_zero, 1e-4f), "approximately_zero() for near zero");
            suite.assert_false(approximately_zero(not_zero, 1e-5f), "approximately_zero() for non-zero");
        }

        // Test is_normalized
        {
            float4 normalized(0.182574f, 0.365148f, 0.547723f, 0.730297f); // (1,2,3,4) normalized
            float4 not_normalized(1.0f, 2.0f, 3.0f, 4.0f);

            suite.assert_true(is_normalized(normalized, 1e-5f), "is_normalized() for normalized vector");
            suite.assert_false(is_normalized(not_normalized, 1e-5f), "is_normalized() for non-normalized");
        }

        // Test to_string
        {
            float4 v(1.5f, 2.5f, 3.5f, 4.5f);
            std::string str = v.to_string();

            suite.assert_true(str.find("1.5") != std::string::npos || str.find("1.500") != std::string::npos,
                "to_string() contains x value");
            suite.assert_true(str.find("2.5") != std::string::npos || str.find("2.500") != std::string::npos,
                "to_string() contains y value");
            suite.assert_true(str.find("3.5") != std::string::npos || str.find("3.500") != std::string::npos,
                "to_string() contains z value");
            suite.assert_true(str.find("4.5") != std::string::npos || str.find("4.500") != std::string::npos,
                "to_string() contains w value");
        }

        // Test data()
        {
            float4 v(7.0f, 8.0f, 9.0f, 10.0f);
            const float* cdata = v.data();
            float* data = v.data();

            suite.assert_approximately_equal(cdata[0], 7.0f, "data() const access x");
            suite.assert_approximately_equal(cdata[1], 8.0f, "data() const access y");
            suite.assert_approximately_equal(cdata[2], 9.0f, "data() const access z");
            suite.assert_approximately_equal(cdata[3], 10.0f, "data() const access w");

            data[0] = 11.0f;
            suite.assert_approximately_equal(v.x, 11.0f, "data() mutable modification");
        }

        // Test SIMD load/store and get/set
        {
            float data[4] = { 1.0f, 2.0f, 3.0f, 4.0f };

            // Test load_unaligned
            float4 v1 = float4::load_unaligned(data);
            suite.assert_approximately_equal(v1, float4(1.0f, 2.0f, 3.0f, 4.0f), "load_unaligned()");

            // Test store_unaligned
            float data_out[4];
            v1.store_unaligned(data_out);
            suite.assert_approximately_equal(data_out[0], 1.0f, "store_unaligned() [0]");
            suite.assert_approximately_equal(data_out[1], 2.0f, "store_unaligned() [1]");
            suite.assert_approximately_equal(data_out[2], 3.0f, "store_unaligned() [2]");
            suite.assert_approximately_equal(data_out[3], 4.0f, "store_unaligned() [3]");

            // Test get_simd and set_simd
            vector_register simd = v1.get_simd();
            float4 v2;
            v2.set_simd(simd);
            suite.assert_approximately_equal(v2, v1, "get_simd()/set_simd()");
        }

        // ============================================================================
        // 11. Comparison Operators
        // ============================================================================
        suite.section("Comparison Operators");

        {
            float4 a(1.0f, 2.0f, 3.0f, 4.0f);
            float4 b(1.0f, 2.0f, 3.0f, 4.0f);
            float4 c(1.1f, 2.1f, 3.1f, 4.1f);

            suite.assert_true(a == b, "Operator == for equal vectors");
            suite.assert_false(a == c, "Operator == for different vectors");
            suite.assert_false(a != b, "Operator != for equal vectors");
            suite.assert_true(a != c, "Operator != for different vectors");
        }

        // ============================================================================
        // 12. Global Operators and Functions
        // ============================================================================
        suite.section("Global Operators and Functions");

        // Test global operators
        {
            float4 a(2.0f, 3.0f, 4.0f, 5.0f);
            float4 b(1.0f, 2.0f, 3.0f, 4.0f);

            float4 add_result = a + b;
            suite.assert_approximately_equal(add_result, float4(3.0f, 5.0f, 7.0f, 9.0f), "Global operator +");

            float4 sub_result = a - b;
            suite.assert_approximately_equal(sub_result, float4(1.0f, 1.0f, 1.0f, 1.0f), "Global operator -");

            float4 mul_result = a * b;
            suite.assert_approximately_equal(mul_result, float4(2.0f, 6.0f, 12.0f, 20.0f), "Global operator *");

            float4 div_result = a / b;
            suite.assert_approximately_equal(div_result, float4(2.0f, 1.5f, 4.0f / 3.0f, 1.25f), "Global operator /", 1e-6f);
        }

        // Test global mathematical functions
        {
            float4 a(1.0f, 2.0f, 3.0f, 4.0f);
            float4 b(5.0f, 6.0f, 7.0f, 8.0f);

            suite.assert_approximately_equal(distance(a, b), std::sqrt(64.0f), "Global distance()");
            suite.assert_approximately_equal(distance_sq(a, b), 64.0f, "Global distance_sq()");
            suite.assert_approximately_equal(dot(a, b), 70.0f, "Global dot()");
            suite.assert_approximately_equal(dot3(a, b), 38.0f, "Global dot3()");

            float4 cross_result = cross(a, b);
            // (2*7 - 3*6, 3*5 - 1*7, 1*6 - 2*5, 0) = (14-18, 15-7, 6-10, 0) = (-4, 8, -4, 0)
            suite.assert_approximately_equal(cross_result, float4(-4.0f, 8.0f, -4.0f, 0.0f), "Global cross()");

            float4 norm = normalize(a);
            suite.assert_approximately_equal(length(norm), 1.0f, "Global normalize() length", 1e-6f);

            float4 lerp_result = lerp(a, b, 0.5f);
            suite.assert_approximately_equal(lerp_result, float4(3.0f, 4.0f, 5.0f, 6.0f), "Global lerp()");
        }

        // Test global HLSL functions
        {
            float4 v(-1.5f, 2.5f, -3.5f, 4.5f);

            suite.assert_approximately_equal(abs(v), float4(1.5f, 2.5f, 3.5f, 4.5f), "Global abs()");
            suite.assert_approximately_equal(sign(v), float4(-1.0f, 1.0f, -1.0f, 1.0f), "Global sign()");
            suite.assert_approximately_equal(floor(v), float4(-2.0f, 2.0f, -4.0f, 4.0f), "Global floor()");
            suite.assert_approximately_equal(ceil(v), float4(-1.0f, 3.0f, -3.0f, 5.0f), "Global ceil()");
            suite.assert_approximately_equal(round(float4(1.4f, 1.6f, -1.5f, 2.5f)),
                float4(1.0f, 2.0f, -2.0f, 2.0f), "Global round()");
            suite.assert_approximately_equal(saturate(float4(-0.5f, 0.5f, 1.5f, 0.0f)),
                float4(0.0f, 0.5f, 1.0f, 0.0f), "Global saturate()");
            suite.assert_approximately_equal(frac(float4(1.7f, -2.3f, 3.0f, 4.8f)),
                float4(0.7f, 0.7f, 0.0f, 0.8f), "Global frac()", 1e-6f);
            suite.assert_approximately_equal(step(1.0f, float4(0.5f, 1.0f, 1.5f, 2.0f)),
                float4(0.0f, 1.0f, 1.0f, 1.0f), "Global step()");
            suite.assert_approximately_equal(smoothstep(0.0f, 1.0f, float4(0.0f, 0.5f, 1.0f, 2.0f)),
                float4(0.0f, 0.5f, 1.0f, 1.0f), "Global smoothstep()", 0.01f);
        }

        // Test global color operations
        {
            float4 color(0.5f, 0.6f, 0.7f, 0.8f);

            suite.assert_approximately_equal(luminance(color), color.luminance(), "Global luminance()");
            suite.assert_approximately_equal(brightness(color), color.brightness(), "Global brightness()");

            float4 premult = premultiply_alpha(color);
            suite.assert_approximately_equal(premult, color.premultiply_alpha(), "Global premultiply_alpha()");

            float4 unpremult = unpremultiply_alpha(premult);
            suite.assert_approximately_equal(unpremult, premult.unpremultiply_alpha(), "Global unpremultiply_alpha()");

            float4 gray = grayscale(color);
            suite.assert_approximately_equal(gray, color.grayscale(), "Global grayscale()");
        }

        // Test global geometric operations
        {
            float4 homogeneous(2.0f, 3.0f, 4.0f, 1.0f);

            float4 to_homo = to_homogeneous(homogeneous);
            suite.assert_approximately_equal(to_homo, homogeneous.to_homogeneous(), "Global to_homogeneous()");
        }

        // ============================================================================
        // 13. Edge Cases
        // ============================================================================
        suite.section("Edge Cases");

        // Test with very small values
        {
            float epsilon = 1e-30;
            float4 tiny(epsilon, epsilon, epsilon, epsilon);
            suite.assert_true(approximately_zero(tiny, 1e-20), "Tiny values approximately_zero");
        }

        // Test with very large values
        {
            float large = 1e10f;
            float4 huge(large, large, large, large);
            suite.assert_false(approximately_zero(huge), "Huge values not approximately_zero");

            float4 normalized_huge = normalize(huge);
            float expected_length = 1.0f;
            suite.assert_approximately_equal(length(normalized_huge), expected_length,
                "Normalize huge values", 1e-6f);
        }

        // Test division by zero (vector)
        {
            float4 a(1.0f, 2.0f, 3.0f, 4.0f);
            float4 zero_vec(0.0f, 0.0f, 0.0f, 0.0f);

            // Should cause division by zero
            float4 result = a / zero_vec;

            // Check that result contains infinities or NaN
            suite.assert_true(!std::isfinite(result.x) || !std::isfinite(result.y) ||
                !std::isfinite(result.z) || !std::isfinite(result.w),
                "Division by zero vector produces non-finite values");
        }

        // Test division by zero (scalar)
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            float4 result = v / 0.0f;

            suite.assert_true(!std::isfinite(result.x) && !std::isfinite(result.y) &&
                !std::isfinite(result.z) && !std::isfinite(result.w),
                "Division by zero scalar produces non-finite values");
        }

        // Test normalization of very small vector
        {
            float4 tiny(1e-20f, 1e-20f, 1e-20f, 1e-20f);
            float4 normalized = normalize(tiny);

            // Should return zero vector because length is less than epsilon
            suite.assert_approximately_equal(normalized, float4::zero(),
                "Normalize tiny vector returns zero");
        }

        // Test linear interpolation
        {
            float4 a(0.0f, 0.0f, 0.0f, 0.0f);
            float4 b(10.0f, 20.0f, 30.0f, 40.0f);

            // Test t outside [0,1]
            float4 before = lerp(a, b, -0.5f);
            suite.assert_approximately_equal(before, a, "lerp() with t < 0");

            float4 after = lerp(a, b, 1.5f);
            suite.assert_approximately_equal(after, b, "lerp() with t > 1");
        }

        // Test dot product with itself
        {
            float4 v(3.0f, 4.0f, 5.0f, 6.0f);
            float dot_self = dot(v, v);
            float expected = length_sq(v);
            suite.assert_approximately_equal(dot_self, expected, "Dot product with self equals length squared");
        }

        // Test 3D dot product with itself
        {
            float4 v(3.0f, 4.0f, 5.0f, 6.0f);
            float dot3_self = dot3(v, v);
            // Note: dot3 only uses xyz components
            float expected = v.x * v.x + v.y * v.y + v.z * v.z;
            suite.assert_approximately_equal(dot3_self, expected, "Dot3 product with self equals 3D length squared");
        }

        // Test cross product with itself
        {
            float4 v(2.0f, 3.0f, 4.0f, 5.0f);
            float4 cross_self = cross(v, v);
            suite.assert_approximately_equal(cross_self, float4(0.0f, 0.0f, 0.0f, 0.0f), "Cross product with self equals zero");
        }

        // Test is_normalized for zero vector
        {
            float4 zero(0.0f, 0.0f, 0.0f, 0.0f);
            suite.assert_false(is_normalized(zero), "Zero vector is not normalized");
        }

        // Test premultiply/unpremultiply inverse operations
        {
            float4 color(0.5f, 0.6f, 0.7f, 0.8f);
            float4 premult = premultiply_alpha(color);
            float4 unpremult = unpremultiply_alpha(premult);

            // After premultiply and unpremultiply should return to original color
            suite.assert_approximately_equal(unpremult, color, "premultiply/unpremultiply roundtrip", 1e-6f);
        }

        // Test to_homogeneous with different w values
        {
            float4 v1(2.0f, 3.0f, 4.0f, 0.5f);
            float4 homo1 = to_homogeneous(v1);
            suite.assert_approximately_equal(homo1, float4(2.0f, 3.0f, 4.0f, 1.0f), "to_homogeneous() with w=0.5");

            float4 v2(2.0f, 3.0f, 4.0f, 1.0f);
            float4 homo2 = to_homogeneous(v2);
            suite.assert_approximately_equal(homo2, float4(2.0f, 3.0f, 4.0f, 1.0f), "to_homogeneous() with w=1");

            float4 v3(2.0f, 3.0f, 4.0f, 100.0f);
            float4 homo3 = to_homogeneous(v3);
            suite.assert_approximately_equal(homo3, float4(2.0f, 3.0f, 4.0f, 1.0f), "to_homogeneous() with w=100");
        }

        // ============================================================================
        // Angle conversion (vector overloads)
        // ============================================================================
        suite.section("Angle conversion (vector overloads)");

        // radians(float4)
        {
            float4 deg(0.0f, 90.0f, 180.0f, 270.0f);
            float4 rad = radians(deg);
            suite.assert_approximately_equal(rad.x, 0.0f, "radians(float4) x", 1e-6f);
            suite.assert_approximately_equal(rad.y, HALF_PI, "radians(float4) y", 1e-6f);
            suite.assert_approximately_equal(rad.z, PI, "radians(float4) z", 1e-6f);
            suite.assert_approximately_equal(rad.w, 3.0f * HALF_PI, "radians(float4) w", 1e-6f);
        }

        // degrees(float4)
        {
            float4 rad(0.0f, HALF_PI, PI, 3.0f * HALF_PI);
            float4 deg = degrees(rad);
            suite.assert_approximately_equal(deg.x, 0.0f, "degrees(float4) x", 1e-5f);
            suite.assert_approximately_equal(deg.y, 90.0f, "degrees(float4) y", 1e-5f);
            suite.assert_approximately_equal(deg.z, 180.0f, "degrees(float4) z", 1e-5f);
            suite.assert_approximately_equal(deg.w, 270.0f, "degrees(float4) w", 1e-5f);
        }

        // Roundtrip
        {
            float4 original(15.0f, 45.0f, 180.0f, 270.0f);
            float4 roundtrip = degrees(radians(original));
            suite.assert_approximately_equal(roundtrip, original, "radians/degrees roundtrip", 1e-5f);
        }

        // ============================================================================
        // Axis-aligned rotations — radians (rotate .xyz, preserve .w)
        // ============================================================================
        suite.section("Axis-aligned rotations (radians)");

        // rotate_x: +Y -> +Z, +Z -> -Y, +X and .w invariant
        {
            float4 v_y(0.0f, 1.0f, 0.0f, 42.0f);
            float4 v_z(0.0f, 0.0f, 1.0f, 42.0f);
            float4 v_x(1.0f, 0.0f, 0.0f, 42.0f);

            float4 rx_y = rotate_x(v_y, HALF_PI);
            suite.assert_approximately_equal(rx_y, float4(0.0f, 0.0f, 1.0f, 42.0f),
                "rotate_x +Y -> +Z (PI/2)", 1e-5f);
            suite.assert_approximately_equal(rotate_x(v_z, HALF_PI), float4(0.0f, -1.0f, 0.0f, 42.0f),
                "rotate_x +Z -> -Y (PI/2)", 1e-5f);
            suite.assert_approximately_equal(rotate_x(v_x, HALF_PI), v_x,
                "rotate_x +X invariant (PI/2)", 1e-5f);
            suite.assert_approximately_equal(rx_y.w, 42.0f, "rotate_x preserves w", 1e-6f);
        }

        // rotate_y: +X -> -Z, +Z -> +X, +Y and .w invariant
        {
            float4 v_x(1.0f, 0.0f, 0.0f, 99.0f);
            float4 v_z(0.0f, 0.0f, 1.0f, 99.0f);
            float4 v_y(0.0f, 1.0f, 0.0f, 99.0f);

            suite.assert_approximately_equal(rotate_y(v_x, HALF_PI), float4(0.0f, 0.0f, -1.0f, 99.0f),
                "rotate_y +X -> -Z (PI/2)", 1e-5f);
            suite.assert_approximately_equal(rotate_y(v_z, HALF_PI), float4(1.0f, 0.0f, 0.0f, 99.0f),
                "rotate_y +Z -> +X (PI/2)", 1e-5f);
            suite.assert_approximately_equal(rotate_y(v_y, HALF_PI), v_y,
                "rotate_y +Y invariant (PI/2)", 1e-5f);
        }

        // rotate_z: +X -> +Y, +Y -> -X, +Z and .w invariant
        {
            float4 v_x(1.0f, 0.0f, 0.0f, 7.0f);
            float4 v_y(0.0f, 1.0f, 0.0f, 7.0f);
            float4 v_z(0.0f, 0.0f, 1.0f, 7.0f);

            suite.assert_approximately_equal(rotate_z(v_x, HALF_PI), float4(0.0f, 1.0f, 0.0f, 7.0f),
                "rotate_z +X -> +Y (PI/2)", 1e-5f);
            suite.assert_approximately_equal(rotate_z(v_y, HALF_PI), float4(-1.0f, 0.0f, 0.0f, 7.0f),
                "rotate_z +Y -> -X (PI/2)", 1e-5f);
            suite.assert_approximately_equal(rotate_z(v_z, HALF_PI), v_z,
                "rotate_z +Z invariant (PI/2)", 1e-5f);
        }

        // Zero angle = identity
        {
            float4 v(5.0f, 6.0f, 7.0f, 8.0f);
            suite.assert_approximately_equal(rotate_x(v, 0.0f), v, "rotate_x 0 = identity", 1e-5f);
            suite.assert_approximately_equal(rotate_y(v, 0.0f), v, "rotate_y 0 = identity", 1e-5f);
            suite.assert_approximately_equal(rotate_z(v, 0.0f), v, "rotate_z 0 = identity", 1e-5f);
        }

        // 360° = identity
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            suite.assert_approximately_equal(rotate_x(v, TWO_PI), v, "rotate_x 360° = identity", 1e-5f);
            suite.assert_approximately_equal(rotate_y(v, TWO_PI), v, "rotate_y 360° = identity", 1e-5f);
            suite.assert_approximately_equal(rotate_z(v, TWO_PI), v, "rotate_z 360° = identity", 1e-5f);
        }

        // 180° flips perpendicular components
        {
            float4 v(1.0f, 1.0f, 1.0f, 5.0f);
            suite.assert_approximately_equal(rotate_x(v, PI), float4(1.0f, -1.0f, -1.0f, 5.0f), "rotate_x 180°", 1e-5f);
            suite.assert_approximately_equal(rotate_y(v, PI), float4(-1.0f, 1.0f, -1.0f, 5.0f), "rotate_y 180°", 1e-5f);
            suite.assert_approximately_equal(rotate_z(v, PI), float4(-1.0f, -1.0f, 1.0f, 5.0f), "rotate_z 180°", 1e-5f);
        }

        // Rotation preserves |xyz| and w
        {
            float4 v(1.0f, 2.0f, 3.0f, 11.0f);
            float len_xyz = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
            float4 rx = rotate_x(v, 0.7f);
            float4 ry = rotate_y(v, 1.3f);
            float4 rz = rotate_z(v, 2.1f);

            suite.assert_approximately_equal(std::sqrt(rx.x * rx.x + rx.y * rx.y + rx.z * rx.z), len_xyz,
                "rotate_x preserves |xyz|", 1e-5f);
            suite.assert_approximately_equal(std::sqrt(ry.x * ry.x + ry.y * ry.y + ry.z * ry.z), len_xyz,
                "rotate_y preserves |xyz|", 1e-5f);
            suite.assert_approximately_equal(std::sqrt(rz.x * rz.x + rz.y * rz.y + rz.z * rz.z), len_xyz,
                "rotate_z preserves |xyz|", 1e-5f);

            suite.assert_approximately_equal(rx.w, 11.0f, "rotate_x preserves w", 1e-6f);
            suite.assert_approximately_equal(ry.w, 11.0f, "rotate_y preserves w", 1e-6f);
            suite.assert_approximately_equal(rz.w, 11.0f, "rotate_z preserves w", 1e-6f);
        }

        // ============================================================================
        // Axis-aligned rotations — degrees
        // ============================================================================
        suite.section("Axis-aligned rotations (degrees)");

        // Same results as radians
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            float angle_deg = 40.0f;
            suite.assert_approximately_equal(rotate_x_degrees(v, angle_deg), rotate_x(v, radians(angle_deg)),
                "rotate_x_degrees matches radians", 1e-5f);
            suite.assert_approximately_equal(rotate_y_degrees(v, angle_deg), rotate_y(v, radians(angle_deg)),
                "rotate_y_degrees matches radians", 1e-5f);
            suite.assert_approximately_equal(rotate_z_degrees(v, angle_deg), rotate_z(v, radians(angle_deg)),
                "rotate_z_degrees matches radians", 1e-5f);
        }

        // 90° case + w preserved
        {
            float4 v_x(1.0f, 0.0f, 0.0f, 3.0f);
            suite.assert_approximately_equal(rotate_z_degrees(v_x, 90.0f), float4(0.0f, 1.0f, 0.0f, 3.0f),
                "rotate_z_degrees 90° on +X -> +Y, w preserved", 1e-5f);
        }

        // 360° = identity
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            suite.assert_approximately_equal(rotate_x_degrees(v, 360.0f), v, "rotate_x_degrees 360° = identity", 1e-5f);
            suite.assert_approximately_equal(rotate_y_degrees(v, 360.0f), v, "rotate_y_degrees 360° = identity", 1e-5f);
            suite.assert_approximately_equal(rotate_z_degrees(v, 360.0f), v, "rotate_z_degrees 360° = identity", 1e-5f);
        }

        // ============================================================================
        // Rotation around arbitrary axis (Rodrigues)
        // ============================================================================
        suite.section("Rotation around arbitrary axis (Rodrigues)");

        // Matches axis-aligned when axis is a unit basis vector
        {
            float4 v(1.0f, 2.0f, 3.0f, 7.0f);
            float a = 0.7f;
            suite.assert_approximately_equal(rotate(v, float3(1, 0, 0), a), rotate_x(v, a),
                "rotate(axis=+X) matches rotate_x", 1e-5f);
            suite.assert_approximately_equal(rotate(v, float3(0, 1, 0), a), rotate_y(v, a),
                "rotate(axis=+Y) matches rotate_y", 1e-5f);
            suite.assert_approximately_equal(rotate(v, float3(0, 0, 1), a), rotate_z(v, a),
                "rotate(axis=+Z) matches rotate_z", 1e-5f);
        }

        // Unnormalized axis gives the same result as normalized
        {
            float4 v(1.0f, 2.0f, 3.0f, 7.0f);
            float a = 0.7f;
            suite.assert_approximately_equal(
                rotate(v, float3(5.0f, 0.0f, 0.0f), a),
                rotate(v, float3(1.0f, 0.0f, 0.0f), a),
                "rotate accepts unnormalized axis", 1e-5f);
        }

        // Zero-length axis -> identity
        {
            float4 v(1.0f, 2.0f, 3.0f, 7.0f);
            suite.assert_approximately_equal(rotate(v, float3(0, 0, 0), 1.0f), v,
                "rotate zero axis = identity", 1e-5f);
        }

        // Vector parallel to axis is invariant (xyz AND w)
        {
            float4 v(2.0f, 0.0f, 0.0f, 5.0f);
            suite.assert_approximately_equal(rotate(v, float3(1, 0, 0), 1.5f), v,
                "rotate parallel vector invariant", 1e-5f);
        }

        // 180° around +Y flips perpendicular
        {
            float4 v(1.0f, 0.0f, 0.0f, 3.0f);
            suite.assert_approximately_equal(rotate(v, float3(0, 1, 0), PI), float4(-1.0f, 0.0f, 0.0f, 3.0f),
                "rotate 180° around +Y flips +X -> -X, w preserved", 1e-5f);
        }

        // Length preservation and w preservation
        {
            float4 v(1.0f, 2.0f, 3.0f, 9.0f);
            float4 r = rotate(v, float3(1, 1, 1), 1.0f);
            float len_before = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
            float len_after = std::sqrt(r.x * r.x + r.y * r.y + r.z * r.z);
            suite.assert_approximately_equal(len_after, len_before,
                "rotate arbitrary axis preserves |xyz|", 1e-5f);
            suite.assert_approximately_equal(r.w, 9.0f, "rotate arbitrary axis preserves w", 1e-6f);
        }

        // ============================================================================
        // Euler rotations
        // ============================================================================
        suite.section("Euler rotations");

        // rotate_euler applies X, then Y, then Z
        {
            float4 v(1.0f, 0.0f, 0.0f, 8.0f);
            float3 euler(0.0f, HALF_PI, HALF_PI);
            float4 manual = rotate_z(rotate_y(rotate_x(v, euler.x), euler.y), euler.z);
            suite.assert_approximately_equal(rotate_euler(v, euler), manual,
                "rotate_euler matches manual X->Y->Z", 1e-5f);
        }

        // All-zero -> identity
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            suite.assert_approximately_equal(rotate_euler(v, float3(0, 0, 0)), v,
                "rotate_euler zero angles = identity", 1e-5f);
        }

        // Single-axis reduces to axis-aligned
        {
            float4 v(1.0f, 2.0f, 3.0f, 5.0f);
            float a = 0.7f;
            suite.assert_approximately_equal(rotate_euler(v, float3(a, 0, 0)), rotate_x(v, a),
                "rotate_euler only X = rotate_x", 1e-5f);
            suite.assert_approximately_equal(rotate_euler(v, float3(0, a, 0)), rotate_y(v, a),
                "rotate_euler only Y = rotate_y", 1e-5f);
            suite.assert_approximately_equal(rotate_euler(v, float3(0, 0, a)), rotate_z(v, a),
                "rotate_euler only Z = rotate_z", 1e-5f);
        }

        // Specific case (90, 90, 90) on +X = -Z, w preserved
        {
            float4 v(1.0f, 0.0f, 0.0f, 12.0f);
            float3 euler(HALF_PI, HALF_PI, HALF_PI);
            suite.assert_approximately_equal(rotate_euler(v, euler), float4(0.0f, 0.0f, -1.0f, 12.0f),
                "rotate_euler (90,90,90) on +X = -Z", 1e-5f);
        }

        // rotate_euler_degrees matches radians version
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            float3 euler_deg(30.0f, 45.0f, 60.0f);
            suite.assert_approximately_equal(
                rotate_euler_degrees(v, euler_deg),
                rotate_euler(v, radians(euler_deg)),
                "rotate_euler_degrees matches radians", 1e-5f);
        }

        // Length and w preservation
        {
            float4 v(1.0f, 2.0f, 3.0f, 6.0f);
            float4 r = rotate_euler(v, float3(0.5f, 0.7f, 1.1f));
            float len_before = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
            float len_after = std::sqrt(r.x * r.x + r.y * r.y + r.z * r.z);
            suite.assert_approximately_equal(len_after, len_before,
                "rotate_euler preserves |xyz|", 1e-5f);
            suite.assert_approximately_equal(r.w, 6.0f, "rotate_euler preserves w", 1e-6f);
        }

        // ============================================================================
        // Consistency with float3 rotate_* (w ignored during rotation)
        // ============================================================================
        suite.section("Consistency with float3 rotate_*");

        // float4 rotation .xyz must match float3 rotation of the same xyz
        {
            float4 v4(1.0f, 2.0f, 3.0f, 42.0f);
            float3 v3(1.0f, 2.0f, 3.0f);
            float a = 0.7f;

            float4 r4x = rotate_x(v4, a);
            float3 r3x = rotate_x(v3, a);
            suite.assert_approximately_equal(float3(r4x.x, r4x.y, r4x.z), r3x,
                "float4 rotate_x .xyz matches float3 rotate_x", 1e-5f);

            float4 r4y = rotate_y(v4, a);
            float3 r3y = rotate_y(v3, a);
            suite.assert_approximately_equal(float3(r4y.x, r4y.y, r4y.z), r3y,
                "float4 rotate_y .xyz matches float3 rotate_y", 1e-5f);

            float4 r4z = rotate_z(v4, a);
            float3 r3z = rotate_z(v3, a);
            suite.assert_approximately_equal(float3(r4z.x, r4z.y, r4z.z), r3z,
                "float4 rotate_z .xyz matches float3 rotate_z", 1e-5f);
        }

        // Euler consistency
        {
            float4 v4(1.0f, 2.0f, 3.0f, 42.0f);
            float3 v3(1.0f, 2.0f, 3.0f);
            float3 euler(0.5f, 0.7f, 1.1f);

            float4 r4 = rotate_euler(v4, euler);
            float3 r3 = rotate_euler(v3, euler);
            suite.assert_approximately_equal(float3(r4.x, r4.y, r4.z), r3,
                "float4 rotate_euler .xyz matches float3 rotate_euler", 1e-5f);
            suite.assert_approximately_equal(r4.w, 42.0f,
                "float4 rotate_euler preserves w", 1e-6f);
        }

        // Arbitrary-axis consistency
        {
            float4 v4(1.0f, 2.0f, 3.0f, 42.0f);
            float3 v3(1.0f, 2.0f, 3.0f);
            float3 axis(1.0f, 2.0f, 3.0f);

            float4 r4 = rotate(v4, axis, 0.9f);
            float3 r3 = rotate(v3, axis, 0.9f);
            suite.assert_approximately_equal(float3(r4.x, r4.y, r4.z), r3,
                "float4 rotate .xyz matches float3 rotate", 1e-5f);
            suite.assert_approximately_equal(r4.w, 42.0f,
                "float4 rotate preserves w", 1e-6f);
        }

        // ============================================================================
        // Consistency with float4x4::rotation_*
        // ============================================================================
        suite.section("Consistency with float4x4::rotation_*");

        // Rotating a homogeneous point with w=1: rotate_x(v, a) must match v * rotation_x(a)
        {
            float4 p(1.0f, 2.0f, 3.0f, 1.0f);
            float a = 0.7f;

            float4 rx_mat = p * float4x4::rotation_x(a);
            float4 rx_fn = rotate_x(p, a);
            suite.assert_approximately_equal(rx_fn, rx_mat,
                "rotate_x matches float4x4::rotation_x (w=1)", 1e-5f);

            float4 ry_mat = p * float4x4::rotation_y(a);
            float4 ry_fn = rotate_y(p, a);
            suite.assert_approximately_equal(ry_fn, ry_mat,
                "rotate_y matches float4x4::rotation_y (w=1)", 1e-5f);

            float4 rz_mat = p * float4x4::rotation_z(a);
            float4 rz_fn = rotate_z(p, a);
            suite.assert_approximately_equal(rz_fn, rz_mat,
                "rotate_z matches float4x4::rotation_z (w=1)", 1e-5f);
        }

        // rotate_euler matches float4x4::rotation_euler
        {
            float4 p(1.0f, 2.0f, 3.0f, 1.0f);
            float3 angles(0.5f, 0.7f, 1.1f);
            float4 r_mat = p * float4x4::rotation_euler(angles);
            float4 r_fn = rotate_euler(p, angles);
            suite.assert_approximately_equal(r_fn, r_mat,
                "rotate_euler matches float4x4::rotation_euler", 1e-5f);
        }

        // ============================================================================
        // Rotation composition properties
        // ============================================================================
        suite.section("Rotation composition properties");

        // Composition: rotate(a) ∘ rotate(b) == rotate(a + b)
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            float a = 0.3f, b = 0.5f;

            suite.assert_approximately_equal(
                rotate_x(rotate_x(v, a), b),
                rotate_x(v, a + b),
                "rotate_x composition: (a then b) == (a+b)", 1e-5f);
            suite.assert_approximately_equal(
                rotate_y(rotate_y(v, a), b),
                rotate_y(v, a + b),
                "rotate_y composition: (a then b) == (a+b)", 1e-5f);
            suite.assert_approximately_equal(
                rotate_z(rotate_z(v, a), b),
                rotate_z(v, a + b),
                "rotate_z composition: (a then b) == (a+b)", 1e-5f);
        }

        // Negative angle = inverse rotation
        {
            float4 v(1.0f, 2.0f, 3.0f, 4.0f);
            float a = 0.7f;
            suite.assert_approximately_equal(rotate_x(rotate_x(v, a), -a), v,
                "rotate_x(+a, -a) = identity", 1e-5f);
            suite.assert_approximately_equal(rotate_y(rotate_y(v, a), -a), v,
                "rotate_y(+a, -a) = identity", 1e-5f);
            suite.assert_approximately_equal(rotate_z(rotate_z(v, a), -a), v,
                "rotate_z(+a, -a) = identity", 1e-5f);
        }

        // Rotations around different axes do NOT commute
        {
            float4 v(1.0f, 0.0f, 0.0f, 4.0f);
            float a = HALF_PI;
            float4 x_then_y = rotate_y(rotate_x(v, a), a);
            float4 y_then_x = rotate_x(rotate_y(v, a), a);
            suite.assert_false(approximately(x_then_y, y_then_x, 1e-4f),
                "rotate_x and rotate_y do not commute");
        }

        // ============================================================================
        // Edge cases
        // ============================================================================
        suite.section("Rotation edge cases");

        // w = 0 (direction vector): rotation still only affects xyz
        {
            float4 dir(0.0f, 0.0f, 1.0f, 0.0f);
            float4 r = rotate_x(dir, HALF_PI);
            suite.assert_approximately_equal(r, float4(0.0f, -1.0f, 0.0f, 0.0f),
                "rotate_x direction (w=0) +Z -> -Y", 1e-5f);
            suite.assert_approximately_equal(r.w, 0.0f, "rotate_x preserves w=0", 1e-6f);
        }

        // w = -1 (negative homogeneous coordinate): preserved
        {
            float4 v(1.0f, 0.0f, 0.0f, -1.0f);
            float4 r = rotate_z(v, HALF_PI);
            suite.assert_approximately_equal(r, float4(0.0f, 1.0f, 0.0f, -1.0f),
                "rotate_z with w=-1 preserves w", 1e-5f);
        }

        // Very large w — must not affect xyz rotation
        {
            float4 v(1.0f, 0.0f, 0.0f, 1e10f);
            float4 r = rotate_z(v, HALF_PI);
            suite.assert_approximately_equal(r.w, 1e10f, "large w preserved", 1e2f);
            suite.assert_approximately_equal(float3(r.x, r.y, r.z),
                float3(0.0f, 1.0f, 0.0f), "xyz rotated correctly with large w", 1e-5f);
        }

        // Very small w — preserved
        {
            float4 v(1.0f, 0.0f, 0.0f, 1e-20f);
            float4 r = rotate_z(v, HALF_PI);
            suite.assert_approximately_equal(r.w, 1e-20f, "tiny w preserved", 1e-25f);
        }

        // Zero xyz vector: rotation should leave it zero, w unchanged
        {
            float4 v(0.0f, 0.0f, 0.0f, 5.0f);
            suite.assert_approximately_equal(rotate_x(v, 1.0f), float4(0.0f, 0.0f, 0.0f, 5.0f),
                "rotate_x zero-vector = identity (w preserved)", 1e-5f);
            suite.assert_approximately_equal(rotate(v, float3(1, 2, 3), 1.0f), float4(0.0f, 0.0f, 0.0f, 5.0f),
                "rotate arbitrary-axis zero-vector = identity", 1e-5f);
        }
    }
}
