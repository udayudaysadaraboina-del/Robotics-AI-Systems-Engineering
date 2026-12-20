#include "struct_packing.hpp"
#include <cstddef>
#include <iostream>

int main() {
    std::cout << "=== Struct Alignment & Padding Inspector ===\n";
    std::cout << "BadPacket:        sizeof=" << sizeof(aura::BadPacket)
              << " | alignof=" << alignof(aura::BadPacket)
              << " | offsets(header=" << offsetof(aura::BadPacket, header)
              << ", ts=" << offsetof(aura::BadPacket, timestamp_us)
              << ", crc=" << offsetof(aura::BadPacket, checksum) << ")\n";

    std::cout << "GoodPacket:       sizeof=" << sizeof(aura::GoodPacket)
              << " | alignof=" << alignof(aura::GoodPacket)
              << " | offsets(ts=" << offsetof(aura::GoodPacket, timestamp_us)
              << ", header=" << offsetof(aura::GoodPacket, header)
              << ", crc=" << offsetof(aura::GoodPacket, checksum) << ")\n";

    std::cout << "PackedWirePacket: sizeof=" << sizeof(aura::PackedWirePacket)
              << " | alignof=" << alignof(aura::PackedWirePacket)
              << " | offsets(header=" << offsetof(aura::PackedWirePacket, header)
              << ", ts=" << offsetof(aura::PackedWirePacket, timestamp_us)
              << ", crc=" << offsetof(aura::PackedWirePacket, checksum) << ")\n";
    return 0;
}
