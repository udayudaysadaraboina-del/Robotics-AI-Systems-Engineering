#include "vector_memory.hpp"
#include <gtest/gtest.h>

TEST(VectorMemoryTest, CountReallocationsDropsToZeroWithReserve) {
    EXPECT_GT(aura::count_reallocations(1000, false), 0u);
    EXPECT_EQ(aura::count_reallocations(1000, true), 0u);
    EXPECT_EQ(aura::count_reallocations(0, false), 0u);
}

TEST(VectorMemoryTest, BuildReservedLogPreallocatesAndPopulates) {
    const auto log = aura::build_reserved_log(500);
    ASSERT_EQ(log.size(), 500u);
    EXPECT_GE(log.capacity(), 500u);
    EXPECT_EQ(log.front().timestamp_us, 0u);
    EXPECT_EQ(log.back().timestamp_us, 499u);
    EXPECT_DOUBLE_EQ(log.back().accel_z, 9.81);
}

TEST(VectorMemoryTest, MeanAccelZHandlesValidAndEmptyVectors) {
    const std::vector<aura::ImuSample> empty_log;
    EXPECT_DOUBLE_EQ(aura::mean_accel_z(empty_log), 0.0);

    const std::vector<aura::ImuSample> batch{
        {1, 0.0, 0.0, 9.80, 0.0},
        {2, 0.0, 0.0, 9.81, 0.0},
        {3, 0.0, 0.0, 9.82, 0.0},
    };
    EXPECT_NEAR(aura::mean_accel_z(batch), 9.81, 1e-9);
}

TEST(VectorMemoryTest, MaxWheelSpeedUsesStackArrayAndAbsoluteValue) {
    const std::array<double, 4> speeds{1.2, -3.8, 2.5, -0.5};
    EXPECT_DOUBLE_EQ(aura::max_wheel_speed(speeds), 3.8);
}

TEST(VectorMemoryTest, TryGetAccelZRejectsOutOfBoundsSafely) {
    const std::vector<aura::ImuSample> batch{
        {10, 0.0, 0.0, 9.81, 0.0},
    };
    double value = -1.0;

    EXPECT_FALSE(aura::try_get_accel_z(batch, 1, value));
    EXPECT_DOUBLE_EQ(value, -1.0);

    EXPECT_TRUE(aura::try_get_accel_z(batch, 0, value));
    EXPECT_DOUBLE_EQ(value, 9.81);
}
