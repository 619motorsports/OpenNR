#include "game_server_track_frame.h"

namespace nr2003::core {

// Main 0052E0A0. The conversion uses the current x87 rounding mode.
void TrackFrameModel::activate_bank_0052e0a0(std::uint32_t amount_bits) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto index = server_packet_field<std::uint32_t>(model, 0x5b2);
    activate_bank_model_00578ec0(server_model_bank_00c74e20, nullptr, index);
    std::int32_t rounded;
    __asm {
        fld dword ptr amount_bits
        fistp dword ptr rounded
    }
    server_packet_field<std::int32_t>(model, 0x1b12) = rounded;
}

// Main 0052E0D0, 18 bytes.
void TrackFrameModel::detach_bank_0052e0d0() {
    const auto index = server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0x5b2);
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->detach_model_00578f20(index);
}

}
