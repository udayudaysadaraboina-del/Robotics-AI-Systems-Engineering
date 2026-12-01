#include "sensor_memory.hpp"
#include <gtest/gtest.h>
#include <array>

TEST(MemoryPointersTest, ExceedsGLimitChecksAllAxesAndNegatives) {
    const aura::ImuSample safe{100, 0.5, -1.2, 1.8, 0.0};
    const aura::ImuSample shock{200, 0.1, -3.5, 0.9, 0.0};

    EXPECT_FALSE(aura::exceeds_g_limit(safe, 2.0));
    EXPECT_TRUE(aura::exceeds_g_limit(shock, 2.0));
}

TEST(MemoryPointersTest, ApplyAccelBiasMutatesInPlace) {
    aura::ImuSample s{300, 1.5, -0.5, 10.0, 0.2};
    aura::apply_accel_bias(s, 0.5, -0.5, 0.19);

    EXPECT_DOUBLE_EQ(s.accel_x, 1.0);
    EXPECT_DOUBLE_EQ(s.accel_y, 0.0);
    EXPECT_NEAR(s.accel_z, 9.81, 1e-9);
}

TEST(MemoryPointersTest, ResetGyroHandlesNullptrSafely) {
    aura::ImuSample s{400, 0.0, 0.0, 9.81, 1.25};

    EXPECT_FALSE(aura::reset_gyro_if_valid(nullptr));
    EXPECT_TRUE(aura::reset_gyro_if_valid(&s));
    EXPECT_DOUBLE_EQ(s.gyro_z, 0.0);
}

TEST(MemoryPointersTest, ConstRefDoesNotCopyStruct) {
    const aura::ImuSample s{500, 0.0, 0.0, 9.81, 0.0};
    EXPECT_EQ(aura::get_sample_address(s), reinterpret_cast<std::uintptr_t>(&s));
}

TEST(MemoryPointersTest, MeanAccelZHandlesValidEmptyAndNull) {
    const std::array<aura::ImuSample, 3> batch{{
        {1, 0.0, 0.0, 9.80, 0.0},
        {2, 0.0, 0.0, 9.81, 0.0},
        {3, 0.0, 0.0, 9.82, 0.0},
    }};

    EXPECT_NEAR(aura::mean_accel_z(batch.data(), batch.size()), 9.81, 1e-9);
    EXPECT_DOUBLE_EQ(aura::mean_accel_z(batch.data(), 0), 0.0);
    EXPECT_DOUBLE_EQ(aura::mean_accel_z(nullptr, 3), 0.0);
}
