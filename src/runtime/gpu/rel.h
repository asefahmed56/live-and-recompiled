// Rel and AddRel4 measure how far apart two values are, relative to their size. They are in a header so that
// tests/interp_rel_test.cpp can use them.
#pragma once

#include <cfloat>
#include <cmath>

#ifdef __SSE2__
#include <emmintrin.h>
#endif

namespace gpu::interp {

inline float Rel(float u, float v) {
    if (u == v || !std::isfinite(u) || !std::isfinite(v)) return 0;
    return std::fabs(u - v) / (1.0f + std::fabs(u) + std::fabs(v));
}
// Rel of four values at once, each as Rel has it, times w; added into d in turn, as four calls would. Distance was
// most of the matching's time
inline void AddRel4(const float* u, const float* v, float w, float& d) {
#ifndef __SSE2__
    // without SSE (ARM): each lane as the vector code has it, a NaN or infinity counting 0
    for (int k = 0; k < 4; k++) {
        const float au = std::fabs(u[k]), av = std::fabs(v[k]);
        const bool counted = u[k] != v[k] && au <= FLT_MAX && av <= FLT_MAX;
        d += counted ? std::fabs(u[k] - v[k]) / (1.0f + au + av) * w : 0.0f;
    }
#else
    const __m128 sign = _mm_set1_ps(-0.0f), one = _mm_set1_ps(1.0f), big = _mm_set1_ps(FLT_MAX);
    __m128 a = _mm_loadu_ps(u), b = _mm_loadu_ps(v);
    __m128 au = _mm_andnot_ps(sign, a), av = _mm_andnot_ps(sign, b);
    __m128 q = _mm_div_ps(_mm_andnot_ps(sign, _mm_sub_ps(a, b)), _mm_add_ps(_mm_add_ps(one, au), av));
    __m128 counted = _mm_and_ps(_mm_cmpneq_ps(a, b), _mm_and_ps(_mm_cmple_ps(au, big), _mm_cmple_ps(av, big)));
    alignas(16) float r[4];
    _mm_store_ps(r, _mm_mul_ps(_mm_and_ps(counted, q), _mm_set1_ps(w)));
    d += r[0];
    d += r[1];
    d += r[2];
    d += r[3];
#endif
}

}  // namespace gpu::interp
