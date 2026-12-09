#include "span_telemetry.hpp"

namespace aura {

std::uint8_t compute_xor_checksum(std::span<const std::uint8_t> data) {
    std::uint8_t checksum =0;
    for(const auto & bytes : data){
        checksum^= bytes;
    }
    return checksum;
}

bool read_u16_le(std::span<const std::uint8_t> buffer, std::size_t offset, std:: uint16_t & out_value) {
    if (buffer.size() < 2 || offset > buffer.size() - 2) {
         return false;
   }   
   const auto low = static_cast<std::uint16_t>(buffer[offset]);
const auto high = static_cast<std::uint16_t>(buffer[offset + 1]);
out_value = static_cast<std::uint16_t>(low | (high << 8));

return out_value;    
}

std::span<const std::uint8_t> extract_payload(std::span<const std::uint8_t> frame) {
    if(frame.size()< kFrameSize){
        return {};
    }
    return frame.subspan(2,4);
}

bool is_valid_frame(std::span<const std::uint8_t> frame) {
    if (frame.size() != kFrameSize) {
        return false;
    }
    if (frame[0] != kSyncByte) {
        return false;
    }

    const std::uint8_t checksum = compute_xor_checksum(frame.subspan(0, 7));
    if (checksum == frame[7]) {
        return true;
    } else {
        return false;
    }
}
    

bool parse_telemetry_frame(std::span<const std::uint8_t> frame, TelemetryPacket& out_packet) {
    if(! is_valid_frame(frame)){
        return false;
    }
    out_packet.node_id = frame[1];
    out_packet.status_flags = frame[6];
    if(!read_u16_le(frame,2,out_packet.distance_mm)){
        return false;
    }
    if (!read_u16_le(frame,4,out_packet.battery_mv) ){
       return false;
    }
    return true;
}
}
   

