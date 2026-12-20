#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace aura {

// Unoptimized field order: 10 bytes of data + 14 bytes of padding = 24 bytes
struct BadPacket {
    std::uint8_t  header{0};
    std::uint64_t timestamp_us{0};
    std::uint8_t  checksum{0};
};

// Reordered largest-to-smallest: 10 bytes of data + 6 trailing padding = 16 bytes
struct GoodPacket {
    std::uint64_t timestamp_us{0};
    std::uint8_t  header{0};
    std::uint8_t  checksum{0};
};

// Wire format for UART/LoRa: strictly 10 bytes, zero padding
#pragma pack(push, 1)
struct PackedWirePacket {
    std::uint8_t  header{0};
    std::uint64_t timestamp_us{0};
    std::uint8_t  checksum{0};
};
#pragma pack(pop)

// Compile-time safety locks: build fails if layout ever drifts by 1 byte
static_assert(sizeof(BadPacket) == 24);
static_assert(alignof(BadPacket) == 8);
static_assert(sizeof(GoodPacket) == 16);
static_assert(alignof(GoodPacket) == 8);
static_assert(sizeof(PackedWirePacket) == 10);
static_assert(alignof(PackedWirePacket) == 1);

// 1. Return how many bytes are saved per packet by reordering BadPacket -> GoodPacket.
std::size_t bytes_saved_by_reordering();

// 2. Safely unpack a 10-byte PackedWirePacket into a naturally aligned GoodPacket (by value).
GoodPacket unpack_safely(const PackedWirePacket& wire);

// 3. Pack a naturally aligned GoodPacket into a 10-byte PackedWirePacket for wire transmission.
PackedWirePacket pack_to_wire(const GoodPacket& pkt);

// 4. Copy the exact 10 raw bytes of wire into a std::array using std::memcpy.
std::array<std::uint8_t, sizeof(PackedWirePacket)> serialize_wire_packet(
    const PackedWirePacket& wire);

// 5. Class protecting a safety invariant (RPM always clamped within [-max_rpm, +max_rpm]).
class MotorController {
public:
    explicit MotorController(double max_rpm)
        : m_max_rpm{max_rpm < 0.0 ? -max_rpm : max_rpm}, m_current_rpm{0.0} {}

    void set_rpm(double target);
    double current_rpm() const { return m_current_rpm; }
    double max_rpm() const { return m_max_rpm; }

private:
    double m_max_rpm{};
    double m_current_rpm{};
};

}  // namespace aura
