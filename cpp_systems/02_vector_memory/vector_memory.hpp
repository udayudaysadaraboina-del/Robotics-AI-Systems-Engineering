#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace aura {

struct ImuSample {
    std::uint64_t timestamp_us;
    double accel_x;
    double accel_y;
    double accel_z;
    double gyro_z;
};

// 1. Push num_elements samples (reserving first if use_reserve is true).
//    Return how many times the Heap buffer moved (.data() changed after initial allocation).
std::size_t count_reallocations(std::size_t num_elements, bool use_reserve);

// 2. Pre-allocate with .reserve(count), push count samples with timestamp_us = i and accel_z = 9.81,
//    and return the vector by value.
std::vector<ImuSample> build_reserved_log(std::size_t count);

// 3. Zero-copy const reference: return mean accel_z, or 0.0 if samples is empty.
double mean_accel_z(const std::vector<ImuSample>& samples);

// 4. Zero-heap std::array: return the largest absolute wheel speed (std::abs) across all 4 wheels.
double max_wheel_speed(const std::array<double, 4>& speeds);

// 5. Bounds-safe lookup: if index >= samples.size() return false (leave out_accel_z unchanged);
//    otherwise set out_accel_z = samples[index].accel_z and return true.
bool try_get_accel_z(const std::vector<ImuSample>& samples, std::size_t index, double& out_accel_z);

}  // namespace aura
