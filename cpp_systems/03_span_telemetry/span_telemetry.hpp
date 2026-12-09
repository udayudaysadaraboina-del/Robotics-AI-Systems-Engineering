#pragma once
#include <cstddef>
#include <cstdint>
#include <span>

namespace aura {

// 8-byte binary telemetry packet layout (UART / LoRa):
//   [0]    : Sync byte (0xAA)
//   [1]    : Node ID (uint8_t)
//   [2..3] : Distance in mm (uint16_t, little-endian)
//   [4..5] : Battery voltage in mV (uint16_t, little-endian)
//   [6]    : Status flags (uint8_t)
//   [7]    : XOR checksum of bytes [0..6]
constexpr std::uint8_t kSyncByte = 0xAA;
constexpr std::size_t kFrameSize = 8;

struct TelemetryPacket {
    std::uint8_t node_id;
    std::uint16_t distance_mm;
    std::uint16_t battery_mv;
    std::uint8_t status_flags;
};

// 1. Compute bitwise XOR across all bytes in `data` (returns 0x00 if empty).
std::uint8_t compute_xor_checksum(std::span<const std::uint8_t> data);

// 2. Bounds-safe little-endian uint16_t reader at `offset`.
//    If fewer than 2 bytes remain from `offset`, return false and leave `out_value` unchanged.
bool read_u16_le(std::span<const std::uint8_t> buffer, std::size_t offset, std::uint16_t& out_value);

// 3. Return a zero-copy 4-byte subspan [2..5] containing the sensor payload.
//    If frame.size() < kFrameSize, return an empty std::span<const std::uint8_t>{}.
std::span<const std::uint8_t> extract_payload(std::span<const std::uint8_t> frame);

// 4. Return true iff frame.size() == kFrameSize, frame[0] == kSyncByte,
//    and compute_xor_checksum(frame.subspan(0, 7)) == frame[7].
bool is_valid_frame(std::span<const std::uint8_t> frame);

// 5. Validate `frame` and decode all fields into `out_packet` with zero copies.
bool parse_telemetry_frame(std::span<const std::uint8_t> frame, TelemetryPacket& out_packet);

}  // namespace aura
