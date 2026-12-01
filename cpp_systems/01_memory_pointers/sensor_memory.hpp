#pragma once
#include <cstddef>
#include <cstdint>

namespace aura {

struct ImuSample {
    std::uint64_t timestamp_us;
    double accel_x;
    double accel_y;
    double accel_z;
    double gyro_z;
};

// 1. Read-only zero-copy reference: return true if |accel_x|, |accel_y|, or |accel_z| > threshold_g
bool exceeds_g_limit(const ImuSample& sample, double threshold_g);

// 2. Mutable reference (cannot be null): subtract bias from accel_x/y/z in place
void apply_accel_bias(ImuSample& sample, double bias_x, double bias_y, double bias_z);

// 3. Nullable pointer: if sample is nullptr return false; else set gyro_z = 0.0 and return true
bool reset_gyro_if_valid(ImuSample* sample);

// 4. Prove zero-copy: return the memory address of `sample` as an integer
std::uintptr_t get_sample_address(const ImuSample& sample);

// 5. Pointer + length traversal: return mean accel_z, or 0.0 if samples == nullptr or count == 0
double mean_accel_z(const ImuSample* samples, std::size_t count);

}  // namespace aura
