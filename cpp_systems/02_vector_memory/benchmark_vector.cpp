#include "vector_memory.hpp"
#include <chrono>
#include <iostream>
#include <vector>

namespace {

struct BenchResult {
    long long elapsed_us;
    std::size_t final_capacity;
    double checksum;
};

BenchResult run_benchmark(std::size_t count, bool use_reserve) {
    const auto start = std::chrono::steady_clock::now();

    std::vector<aura::ImuSample> log;
    if (use_reserve) {
        log.reserve(count);
    }
    for (std::size_t i = 0; i < count; ++i) {
        log.push_back(aura::ImuSample{i, 0.0, 0.0, 9.81, 0.0});
    }

    const auto end = std::chrono::steady_clock::now();
    const auto elapsed_us =
        std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    return BenchResult{elapsed_us, log.capacity(), log.back().accel_z};
}

}  // namespace

int main() {
    constexpr std::size_t kSamples = 100000;

    const auto no_reserve = run_benchmark(kSamples, false);
    const auto with_reserve = run_benchmark(kSamples, true);

    const std::size_t reallocs_without = aura::count_reallocations(kSamples, false);
    const std::size_t reallocs_with = aura::count_reallocations(kSamples, true);

    std::cout << "=== 100,000 ImuSample std::vector Benchmark (-O2) ===\n";
    std::cout << "sizeof(ImuSample): " << sizeof(aura::ImuSample) << " bytes\n\n";
    std::cout << "Without .reserve(): " << no_reserve.elapsed_us << " us"
              << " | reallocations: " << reallocs_without
              << " | final capacity: " << no_reserve.final_capacity << "\n";
    std::cout << "With    .reserve(): " << with_reserve.elapsed_us << " us"
              << " | reallocations: " << reallocs_with
              << " | final capacity: " << with_reserve.final_capacity << "\n";
    std::cout << "(checksum: " << (no_reserve.checksum + with_reserve.checksum) << ")\n";
    return 0;
}
