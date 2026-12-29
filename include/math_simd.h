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

#if defined(AFTERMATH_FORCE_SCALAR)
#define #define AFTERMATH_SIMD_SCALAR 1
#elif defined(__SSE__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 1)
#define AFTERMATH_SIMD_SSE 1
#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
#define AFTERMATH_SIMD_NEON 1
#else
#define AFTERMATH_SIMD_SCALAR 1
#endif

#if AFTERMATH_SIMD_SSE
#include "math_simd_sse.h"
#elif AFTERMATH_SIMD_NEON
#include "math_simd_neon.h"
#else
#include "math_simd_scalar.h"
#endif

