#include "struct_packing.hpp"
#include <cstring>

namespace aura {

std::size_t bytes_saved_by_reordering() {
   return sizeof(BadPacket)-sizeof(GoodPacket);
}
GoodPacket unpack_safely(const PackedWirePacket& wire) {
    GoodPacket b{
        .timestamp_us = wire.timestamp_us,
        .header = wire.header,
        .checksum = wire.checksum,
    };
    return b;
}
PackedWirePacket pack_to_wire(const GoodPacket& pkt) {
    PackedWirePacket wire{};
    wire.header = pkt.header;
    wire.timestamp_us = pkt.timestamp_us;
    wire.checksum = pkt.checksum;
    return wire;
}


std::array<std::uint8_t, sizeof(PackedWirePacket)> serialize_wire_packet(
    const PackedWirePacket& wire) {
    std::array<std::uint8_t, sizeof(PackedWirePacket)> bytes{};
    std::memcpy(bytes.data(), &wire, sizeof(PackedWirePacket));
    return bytes;
}
    


void MotorController::set_rpm(double target) {
    if (target > m_max_rpm) {
        target = m_max_rpm;
    } else if (target < -m_max_rpm) {
        target = -m_max_rpm;
    }
    m_current_rpm = target;
}

}  // namespace aura
