#include "tapi_static_startup.h"
#include <array>
#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_tapi_static_startup() {
    std::array<std::uint8_t, sizeof(tapi_record_storage_00f54908)> saved;
    std::memcpy(saved.data(), tapi_record_storage_00f54908, saved.size());
    std::memset(tapi_record_storage_00f54908, 0xA5, saved.size());
    start_tapi_records_005c8640();
    for (unsigned record = 0; record != 4; ++record) {
        for (unsigned offset = 0; offset != 0xB02; ++offset) {
            const auto filled = (offset >= 0xC5 && offset < 0x4C5) ||
                (offset >= 0x4DD && offset < 0x8DD);
            const auto cleared = (offset >= 0x4C5 && offset < 0x4C9) ||
                (offset >= 0x8DD && offset < 0x8E1) || (offset >= 0x8E9 && offset < 0x8F2);
            assert(tapi_record_storage_00f54908[record][offset] ==
                (filled ? 0xFF : cleared ? 0 : 0xA5));
        }
    }
    std::memcpy(tapi_record_storage_00f54908, saved.data(), saved.size());
    float* values[] = {&tapi_phase_scale_00f57514, &tapi_phase_inverse_00f542f8,
        &tapi_frame_scale_00f57510, &tapi_frame_inverse_00f54900};
    std::uint32_t old_values[4];
    for (unsigned index = 0; index != 4; ++index)
        std::memcpy(old_values + index, values[index], 4);
    alignas(16) std::uint8_t saved_fpu[108];
    __asm fnsave saved_fpu
    start_tapi_phase_scale_005c8580();
    start_tapi_phase_inverse_005c85b0();
    start_tapi_frame_scale_005c85e0();
    start_tapi_frame_inverse_005c8610();
    constexpr std::uint32_t expected[] = {0x44DA73F2, 0x3A160013, 0x4322A806, 0x3BC97496};
    for (unsigned index = 0; index != 4; ++index) {
        std::uint32_t bits;
        std::memcpy(&bits, values[index], 4);
        assert(bits == expected[index]);
        std::memcpy(values[index], old_values + index, 4);
    }
    __asm frstor saved_fpu
}

}
