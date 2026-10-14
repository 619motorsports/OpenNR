#include "crt_math_startup.h"

#include <cassert>

namespace nr2003::core {

void check_crt_math_control() {
    const auto saved_error = GetLastError();
    for (const auto entry : crt_float_entries_0075d468) assert(entry == crt_float_unavailable_006d7112);
    alignas(4) unsigned char saved_fpu[108];
    __asm {
        lea eax, saved_fpu
        fnsave [eax]
    }
    const std::uint32_t raw_bits[] = {1, 4, 8, 16, 32, 2, 0x1000};
    const std::uint32_t crt_bits[] = {16, 8, 4, 2, 1, 0x80000, 0x40000};
    for (std::uint32_t raw = 0; raw < 65536; ++raw) {
        std::uint32_t expected = (raw & 0xC00) >> 2;
        for (unsigned i = 0; i < 7; ++i) if (raw & raw_bits[i]) expected |= crt_bits[i];
        if ((raw & 0x300) == 0) expected |= 0x20000;
        else if ((raw & 0x300) == 0x200) expected |= 0x10000;
        assert(crt_decode_x87_control_006d69a5(raw) == expected);
        const auto normalized = (raw & 0x1F3F) | ((raw & 0x300) == 0x100 ? 0x300 : raw & 0x300);
        assert(crt_encode_x87_control_006d6a37(expected) == normalized);
    }
    const std::uint32_t precisions[] = {0, 0x10000, 0x20000};
    for (const auto precision : precisions) {
        for (std::uint32_t round = 0; round < 0x400; round += 0x100) {
            const auto value = precision | round;
            const auto actual = crt_control_fp_006d6964(value, 0x30300);
            assert((actual & 0x30300) == value);
            unsigned short control = 0;
            __asm { fnstcw control }
            assert((control & 0x3F) == 0x3F);
            assert(crt_decode_x87_control_006d69a5(control) == actual);
        }
    }
    const auto before = crt_control_x87_006d692f(0, 0);
    assert(crt_control_fp_006d6964(0, 0x80000) == before);
    crt_initialize_precision_006cbbf0();
    unsigned short control = 0;
    __asm { fnstcw control }
    assert((control & 0x300) == 0x200 && (control & 0x3F) == 0x3F);
    assert(crt_processor_fdiv_flag_006cbc40() == static_cast<std::uint32_t>(IsProcessorFeaturePresent(0)));
    assert(crt_fdiv_probe_006cbc02() == 0);
    __asm {
        lea eax, saved_fpu
        frstor [eax]
    }
    SetLastError(saved_error);
}

}
