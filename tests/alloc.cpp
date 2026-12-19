// process() runs on the audio thread and must not allocate: count operator new while the settings change in linear phase.
#include "../plugins/Magma/ParamDefs.hpp"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <new>
#include <random>
using namespace magma;

static bool counting = false; static long count = 0;
void* operator new(std::size_t n) { if (counting) ++count; void* p = std::malloc(n ? n : 1); if (!p) throw std::bad_alloc(); return p; }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

int main() {
    std::mt19937 g(5); std::uniform_real_distribution<float> u(0, 1); long total = 0;
    for (int sr : { 44100, 96000, 192000 }) {
        std::unique_ptr<Engine> e(new Engine); e->setSampleRate((float)sr);
        static float a[512], b[512], L[512], R[512];
        for (int k = 0; k < 600; ++k) {
            for (int i = 0; i < 512; ++i) { a[i] = u(g) - 0.5f; b[i] = u(g) - 0.5f; }
            if (k % 100 == 0) e->p[kXPhase] = (float)((k / 100 + 1) % 2);
            if (k % 60 == 0) e->p[kNumBands] = (float)(2 + (k / 60) % (kMaxBands - 1));
            if (k % 45 == 0) e->p[kXSlope] = (float)((k / 45) % 4);
            if (k % 5 == 0) for (int i = 0; i < 5; ++i) e->p[kX1 + i] = 60.f * std::pow(3.f, (float)i) * (1.f + u(g));
            counting = true; e->process(a, b, nullptr, nullptr, L, R, 512); counting = false;
        }
        printf("  %d Hz: %ld allocations\n", sr, count); total += count; count = 0;
    }
    printf("alloc allocations=%ld\n", total); return total != 0;
}
