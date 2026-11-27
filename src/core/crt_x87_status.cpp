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

// NR2003.exe 0x006CD745, complete original body.
__declspec(naked) std::int32_t __cdecl crt_x87_status_006cd745() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        FSTSW word ptr [EBP + -0x2]
        MOVSX EAX,word ptr [EBP + -0x2]
        LEAVE
        RET
    }
}

// NR2003.exe 0x006CD753, complete original body.
__declspec(naked) std::int32_t __cdecl crt_x87_clear_status_006cd753() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        FNSTSW word ptr [EBP + -0x2]
        FNCLEX
        MOVSX EAX,word ptr [EBP + -0x2]
        LEAVE
        RET
    }
}

}

