// AddRel4 against four Rel calls (src/runtime/gpu/rel.h): c++ -std=c++20 -O2 -I src/runtime tests/interp_rel_test.cpp
#include <bit>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <random>

#include "gpu/rel.h"

using gpu::interp::AddRel4;
using gpu::interp::Rel;
static int failures = 0;
#define CHECK(what, cond) do { std::printf("%-72s %s\n", what, (cond) ? "ok" : "FAILED"); failures += !(cond); } while (0)

// what AddRel4 must give: each lane as Rel gives it, times w, added in lane order
static float Reference(const float* u, const float* v, float w, float d) {
    for (int k = 0; k < 4; k++) d += Rel(u[k], v[k]) * w;
    return d;
}

// the same bits: two NaNs of one payload are the same result, and +0 is not -0
static bool Same(float a, float b) { return std::bit_cast<uint32_t>(a) == std::bit_cast<uint32_t>(b); }

int main() {
    const float inf = std::numeric_limits<float>::infinity(), nan = std::numeric_limits<float>::quiet_NaN();
    const float denorm = std::numeric_limits<float>::denorm_min();
    const float edges[] = {0.0f, -0.0f, 1.0f, -1.0f, 0.5f, 3.0f, 1e-30f, -1e-30f, denorm, -denorm, FLT_MIN, FLT_MAX,
                           -FLT_MAX, inf, -inf, nan, 1e30f, 123456.75f};
    constexpr int kEdges = sizeof(edges) / sizeof(edges[0]);

    // 1. each pair of edge values in each lane, with the other lanes plain
    {
        bool ok = true;
        for (int lane = 0; lane < 4; lane++)
            for (int i = 0; i < kEdges; i++)
                for (int j = 0; j < kEdges; j++) {
                    float u[4] = {1.0f, 2.0f, 3.0f, 4.0f}, v[4] = {1.5f, 2.0f, -3.0f, 8.0f};
                    u[lane] = edges[i], v[lane] = edges[j];
                    float d = 0.25f;
                    AddRel4(u, v, 0.25f, d);
                    ok = ok && Same(d, Reference(u, v, 0.25f, 0.25f));
                }
        CHECK("edge values (zeros, NaN, infinity, FLT_MAX, subnormal) in each lane", ok);
    }
    // 2. equal values count 0, as Rel has it, and +0 equals -0
    {
        const float u[4] = {5.0f, 0.0f, -7.0f, 1e20f}, v[4] = {5.0f, -0.0f, -7.0f, 1e20f};
        float d = 0;
        AddRel4(u, v, 1.0f, d);
        CHECK("equal values add nothing", Same(d, 0.0f));
    }
    // 3. a NaN or an infinity in a lane counts 0 for that lane only
    {
        const float u[4] = {nan, inf, 1.0f, -inf}, v[4] = {1.0f, 1.0f, 3.0f, -inf};
        float d = 0;
        AddRel4(u, v, 1.0f, d);
        CHECK("a NaN or an infinity counts 0, the other lanes count", Same(d, Rel(1.0f, 3.0f)));
    }
    // 4. both weights the matching uses, and random values over a wide range of sizes
    {
        std::mt19937 rng(1234);
        std::uniform_real_distribution<float> mant(-1.0f, 1.0f);
        std::uniform_int_distribution<int> exp(-40, 40), pick(0, 9);
        bool ok = true;
        for (int n = 0; n < 200000 && ok; n++) {
            float u[4], v[4];
            for (int k = 0; k < 4; k++) {
                u[k] = std::ldexp(mant(rng), exp(rng));
                v[k] = pick(rng) == 0 ? u[k] : std::ldexp(mant(rng), exp(rng));  // a tenth of the lanes equal
            }
            for (float w : {1.0f, 0.25f}) {
                float d = float(n % 7);
                AddRel4(u, v, w, d);
                ok = ok && Same(d, Reference(u, v, w, float(n % 7)));
            }
        }
        CHECK("200000 random sets, weights 1 and 0.25, bit for bit", ok);
    }
    std::printf("%s\n", failures ? "FAILED" : "all ok");
    return failures != 0;
}
