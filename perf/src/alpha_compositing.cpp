#include "perf_common.hpp"
#include <linux/perf_event.h>
#include <asm/unistd.h>
#include <unistd.h>
#include <sys/ioctl.h>

#if defined(scalar)
#define MOD scalar
#define ALPHA_COMPOSITING_FUNC alpha_compositing_scalar
#elif defined(rvv)
#define MOD rvv
#define ALPHA_COMPOSITING_FUNC alpha_compositing_rvv
#else
#error "Tested function is not defined"
#endif

static inline void bench_alpha_compositing(float alpha, int width, int height, int channels, int iterations) {
    int len = width * height * channels;
    std::vector<uint8_t> foreground(len, 0);
    std::vector<uint8_t> background(len, 0);
    std::vector<uint8_t> dst(len, 0);

    //prepareImage(foreground.data(), width, height, channels);
    //prepareImage(background.data(), width, height, channels);
    //prepareImage(dst.data(), width, height, channels);

    volatile uint64_t start = 0,
                    end = 0,
                    totalCycles = 0,
                    minCycles = std::numeric_limits<uint64_t>::max(),
                    diff;

    for(int i = 0; i < iterations; i++){
        start = rdcycle();
        ALPHA_COMPOSITING_FUNC(foreground.data(), background.data(), alpha, dst.data(), width, height, channels);
        end = rdcycle();
        diff = end - start;
        totalCycles += diff;
        if (diff < minCycles)
            minCycles = diff;
    }
#if defined(scalar)
    std::string funcName = std::string{"Scalar ALPHA_COMPOSITING with WxHxC - "} + "W:" + std::to_string(width) + " H:" 
    + std::to_string(height) + " C:" +  std::to_string(channels);
#elif defined(rvv)
    std::string funcName = std::string{"RVV ALPHA_COMPOSITING with WxHxC - "} + "W:" + std::to_string(width) + " H:" 
    + std::to_string(height) + " C :" +  std::to_string(channels);
#else
#error "Tested function is not defined"
#endif

    printStat(minCycles, totalCycles, iterations, len, funcName);
}

int main() {
    // struct perf_event_attr pe = { 0 }; 
    // pe.type = PERF_TYPE_HARDWARE; 
    // pe.size = sizeof pe;
    // pe.config = PERF_COUNT_HW_CPU_CYCLES;
    // pe.disabled = 0;
    // pe.exclude_kernel = 1;
    // long fd = syscall(__NR_perf_event_open, &pe, 0, -1, -1, 0);

    // bench_alpha_compositing(0.666, 10, 10, 1, 100);

    // bench_alpha_compositing(0.666, 100, 100, 1, 100);

    bench_alpha_compositing(0.666, 30, 30, 1, 2);

    // bench_alpha_compositing(0.666, 500, 500, 2, 100);

    // bench_alpha_compositing(0.666, 1000, 1000, 3, 10);

    // bench_alpha_compositing(0.666, 2000, 2000, 3, 10);

    return 0;
}

