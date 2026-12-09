#include "span_telemetry.hpp"
#include <gtest/gtest.h>
#include <array>
#include <vector>

TEST(SpanTelemetryTest, ComputeXorChecksumHandlesDataAndEmptySpan) {
    const std::array<std::uint8_t, 3> bytes{0xAA, 0x01, 0x05};
    EXPECT_EQ(aura::compute_xor_checksum(bytes), 0xAEu);

    const std::span<const std::uint8_t> empty_view{};
    EXPECT_EQ(aura::compute_xor_checksum(empty_view), 0x00u);
}

TEST(SpanTelemetryTest, ReadU16LeDecodesAndGuardsBounds) {
    const std::array<std::uint8_t, 4> buf{0x10, 0x02, 0x01, 0xFF};
    std::uint16_t value = 999;

    EXPECT_TRUE(aura::read_u16_le(buf, 1, value));
    EXPECT_EQ(value, 258u);

    // Offset 3 only has 1 byte left (needs 2) -> must fail without changing `value`
    EXPECT_FALSE(aura::read_u16_le(buf, 3, value));
    EXPECT_EQ(value, 258u);
}

TEST(SpanTelemetryTest, ExtractPayloadReturnsZeroCopySubspan) {
    const std::vector<std::uint8_t> packet{0xAA, 0x03, 0x2C, 0x01, 0x74, 0x0E, 0x01, 0xFF};
    const auto payload = aura::extract_payload(packet);

    ASSERT_EQ(payload.size(), 4u);
    EXPECT_EQ(payload.data(), packet.data() + 2);  // Proves zero-copy view into original RAM
    EXPECT_EQ(payload[0], 0x2Cu);
    EXPECT_EQ(payload[3], 0x0Eu);

    const std::array<std::uint8_t, 3> short_pkt{0xAA, 0x03, 0x2C};
    EXPECT_TRUE(aura::extract_payload(short_pkt).empty());
}

TEST(SpanTelemetryTest, IsValidFrameVerifiesLengthSyncAndChecksum) {
    // Node 3 | Distance 300 mm (0x012C) | Battery 3700 mV (0x0E74) | Flags 0x01 | Checksum 0xFF
    std::array<std::uint8_t, 8> valid{0xAA, 0x03, 0x2C, 0x01, 0x74, 0x0E, 0x01, 0xFF};
    EXPECT_TRUE(aura::is_valid_frame(valid));

    // Flip 1 bit in payload -> checksum must catch corruption
    auto corrupted = valid;
    corrupted[2] ^= 0x01;
    EXPECT_FALSE(aura::is_valid_frame(corrupted));

    // Bad sync byte
    auto bad_sync = valid;
    bad_sync[0] = 0x55;
    EXPECT_FALSE(aura::is_valid_frame(bad_sync));

    // Truncated packet
    EXPECT_FALSE(aura::is_valid_frame(std::span<const std::uint8_t>(valid).subspan(0, 7)));
}

TEST(SpanTelemetryTest, ParseTelemetryFrameDecodesAllFields) {
    const std::array<std::uint8_t, 8> valid{0xAA, 0x03, 0x2C, 0x01, 0x74, 0x0E, 0x01, 0xFF};
    aura::TelemetryPacket packet{};

    ASSERT_TRUE(aura::parse_telemetry_frame(valid, packet));
    EXPECT_EQ(packet.node_id, 3u);
    EXPECT_EQ(packet.distance_mm, 300u);
    EXPECT_EQ(packet.battery_mv, 3700u);
    EXPECT_EQ(packet.status_flags, 0x01u);

    const std::array<std::uint8_t, 8> invalid{0xAA, 0x03, 0x2C, 0x01, 0x74, 0x0E, 0x01, 0x00};
    EXPECT_FALSE(aura::parse_telemetry_frame(invalid, packet));
}
