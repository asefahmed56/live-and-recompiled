// Rel and AddRel4 measure how far apart two values are, relative to their size. They are in a header so that
// tests/interp_rel_test.cpp can use them.
#pragma once

#include <bit>
#include <cfloat>
#include <cmath>
#include <cstdint>

namespace gpu::interp {

inline float Rel(float u, float v) {
    if (u == v || !std::isfinite(u) || !std::isfinite(v)) return 0;
    return std::fabs(u - v) / (1.0f + std::fabs(u) + std::fabs(v));
}
// These types keep four values in one register. The compiler uses SSE on x86 and NEON on ARM.
typedef float Float4 __attribute__((vector_size(16)));
typedef int32_t Mask4 __attribute__((vector_size(16)));

// Rel of four values at once, each as Rel has it, times w; added into d in turn, as four calls would. Distance was
// most of the matching's time. Equal values need no special test: their difference is +0, so they add +0.
inline void AddRel4(const float* u, const float* v, float w, float& d) {
    const Float4 a = {u[0], u[1], u[2], u[3]}, b = {v[0], v[1], v[2], v[3]};
    const auto fabs4 = [](Float4 x) { return std::bit_cast<Float4>(std::bit_cast<Mask4>(x) & 0x7FFFFFFF); };
    const Float4 au = fabs4(a), av = fabs4(b);
    const Float4 q = fabs4(a - b) / (1.0f + au + av);
    const Mask4 finite = (au <= FLT_MAX) & (av <= FLT_MAX);  // false for a NaN or an infinity
    const Float4 r = std::bit_cast<Float4>(std::bit_cast<Mask4>(q) & finite) * w;
    d += r[0];
    d += r[1];
    d += r[2];
    d += r[3];
}

}  // namespace gpu::interp
