#include "perf_common.hpp"
#include <linux/perf_event.h>
#include <asm/unistd.h>
#include <unistd.h>
#include <sys/ioctl.h>

#if defined(scalar)
#define MOD scalar
#define IAMIN_FUNC iamin_scalar
#elif defined(rvv)
#define MOD rvv
#define IAMIN_FUNC iamin_rvv
#else
#error "Tested function is not defined"
#endif

static inline void bench_iamin(int length, int iterations) {
    std::vector<float> src1(length, 0);

    //prepareVector(src1.data(), length);

    volatile uint64_t start = 0,
                    end = 0,
                    totalCycles = 0,
                    minCycles = std::numeric_limits<uint64_t>::max(),
                    diff;

    for(int i = 0; i < iterations; i++){
        start = rdcycle();
        IAMIN_FUNC(length, src1.data());
        end = rdcycle();
        diff = end - start;
        totalCycles += diff;
        if (diff < minCycles)
            minCycles = diff;
    }
#if defined(scalar)
    std::string funcName = std::string{"Scalar IAMIN with length "} + std::to_string(length);
#elif defined(rvv)
    std::string funcName = std::string{"RVV IAMIN with length "} + std::to_string(length);
#else
#error "Tested function is not defined"
#endif

    printStat(minCycles, totalCycles, iterations, length, funcName);
}

int main() {
    // struct perf_event_attr pe = { 0 }; 
    // pe.type = PERF_TYPE_HARDWARE; 
    // pe.size = sizeof pe;
    // pe.config = PERF_COUNT_HW_CPU_CYCLES;
    // pe.disabled = 0;
    // pe.exclude_kernel = 1;
    // long fd = syscall(__NR_perf_event_open, &pe, 0, -1, -1, 0);
    //
    // Bench small sizes
    //
    // constexpr int small_length = 64;
    // constexpr int small_iterations = 100'000;
    // bench_iamin(small_length, small_iterations);

    // constexpr int small_length2 = 128;
    // constexpr int small_iterations2 = 100'000;
    // bench_iamin(small_length2, small_iterations2);

    // constexpr int small_length3 = 256;
    // constexpr int small_iterations3 = 100'000;
    // bench_iamin(small_length3, small_iterations3);

    // constexpr int small_length4 = 512;
    // constexpr int small_iterations4 = 100'000;
    // bench_iamin(small_length4, small_iterations4);

    // //
    // // Bench medium sizes
    // //
    // constexpr int medium_length = 1024;
    // constexpr int medium_iterations = 1'000;
    // bench_iamin(medium_length, medium_iterations);

    // constexpr int medium_length2 = 2048;
    // constexpr int medium_iterations2 = 1'000;
    // bench_iamin(medium_length2, medium_iterations2);

    // constexpr int medium_length3 = 4096;
    // constexpr int medium_iterations3 = 1'000;
    // bench_iamin(medium_length3, medium_iterations3);

    // //
    // // Bench big sizes
    // //
    // constexpr int big_length = 262144;
    // constexpr int big_iterations = 100;
    // bench_iamin(big_length, big_iterations);

    // constexpr int big_length2 = 524288;
    // constexpr int big_iterations2 = 100;
    // bench_iamin(big_length2, big_iterations2);

    // constexpr int big_length3 = 1'048'576;
    // constexpr int big_iterations3 = 100;
    // bench_iamin(big_length3, big_iterations3);

     bench_iamin(2000, 2);

    return 0;
}

