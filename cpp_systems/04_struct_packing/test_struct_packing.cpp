#include "struct_packing.hpp"
#include <gtest/gtest.h>
#include <cstddef>

TEST(StructPackingTest, OffsetsMatchAlignmentRules) {
    EXPECT_EQ(offsetof(aura::BadPacket, header), 0u);
    EXPECT_EQ(offsetof(aura::BadPacket, timestamp_us), 8u);
    EXPECT_EQ(offsetof(aura::BadPacket, checksum), 16u);

    EXPECT_EQ(offsetof(aura::GoodPacket, timestamp_us), 0u);
    EXPECT_EQ(offsetof(aura::GoodPacket, header), 8u);
    EXPECT_EQ(offsetof(aura::GoodPacket, checksum), 9u);

    EXPECT_EQ(offsetof(aura::PackedWirePacket, header), 0u);
    EXPECT_EQ(offsetof(aura::PackedWirePacket, timestamp_us), 1u);
    EXPECT_EQ(offsetof(aura::PackedWirePacket, checksum), 9u);
}

TEST(StructPackingTest, BytesSavedByReorderingIsEight) {
    EXPECT_EQ(aura::bytes_saved_by_reordering(), 8u);
}

TEST(StructPackingTest, UnpackSafelyPreservesAllFields) {
    const aura::PackedWirePacket wire{.header = 0xAA, .timestamp_us = 123456789ULL, .checksum = 0x55};
    const aura::GoodPacket unpacked = aura::unpack_safely(wire);

    EXPECT_EQ(unpacked.header, 0xAAu);
    EXPECT_EQ(unpacked.timestamp_us, 123456789ULL);
    EXPECT_EQ(unpacked.checksum, 0x55u);
}

TEST(StructPackingTest, PackToWirePreservesAllFields) {
    const aura::GoodPacket pkt{.timestamp_us = 987654321ULL, .header = 0xBB, .checksum = 0x33};
    const aura::PackedWirePacket wire = aura::pack_to_wire(pkt);

    EXPECT_EQ(wire.header, 0xBBu);
    EXPECT_EQ(wire.timestamp_us, 987654321ULL);
    EXPECT_EQ(wire.checksum, 0x33u);
}

TEST(StructPackingTest, SerializeWirePacketProducesExactTenRawBytes) {
    const aura::PackedWirePacket wire{
        .header = 0xAA,
        .timestamp_us = 0x0102030405060708ULL,
        .checksum = 0x55,
    };
    const auto bytes = aura::serialize_wire_packet(wire);

    ASSERT_EQ(bytes.size(), 10u);
    EXPECT_EQ(bytes[0], 0xAAu);
    EXPECT_EQ(bytes[1], 0x08u);  // Little-endian LSB of timestamp_us
    EXPECT_EQ(bytes[8], 0x01u);  // Little-endian MSB of timestamp_us
    EXPECT_EQ(bytes[9], 0x55u);
}

TEST(StructPackingTest, MotorControllerEnforcesSafetyRpmInvariant) {
    aura::MotorController motor{300.0};
    EXPECT_DOUBLE_EQ(motor.current_rpm(), 0.0);

    motor.set_rpm(150.0);
    EXPECT_DOUBLE_EQ(motor.current_rpm(), 150.0);

    motor.set_rpm(500.0);
    EXPECT_DOUBLE_EQ(motor.current_rpm(), 300.0);

    motor.set_rpm(-450.0);
    EXPECT_DOUBLE_EQ(motor.current_rpm(), -300.0);
}
