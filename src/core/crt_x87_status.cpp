#include "crt_x87_error.h"

namespace nr2003::core {

// NR2003.exe 0x006CD762. Keep FSTCW and FLDCW for x87 state.
std::int32_t __cdecl crt_x87_control_006cd762(std::uint32_t bits, std::uint32_t mask) {
    std::uint16_t saved_control{};
    __asm { FSTCW saved_control }

    const auto write_mask = static_cast<std::uint16_t>(mask);
    const auto requested_bits = static_cast<std::uint16_t>(bits);
    const auto preserved_bits = static_cast<std::uint16_t>(~write_mask);
    const auto updated_control = static_cast<std::uint16_t>(
        (saved_control & preserved_bits) | (requested_bits & write_mask));
    __asm { FLDCW updated_control }

    return static_cast<std::int16_t>(saved_control);
}

// NR2003.exe 0x006CD745. FSTSW reads the x87 status word.
std::int32_t __cdecl crt_x87_status_006cd745() {
    std::uint16_t status{};
    __asm {
        FSTSW status
    }
    return static_cast<std::int16_t>(status);
}

// NR2003.exe 0x006CD753. Read status before FNCLEX clears it.
std::int32_t __cdecl crt_x87_clear_status_006cd753() {
    std::uint16_t status{};
    __asm {
        FNSTSW status
        FNCLEX
    }
    return static_cast<std::int16_t>(status);
}

}

