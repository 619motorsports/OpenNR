#include "crt_x87_error.h"

// Main 006CD762 / Server 006CD272: merge a DWORD and reload from the mask's stack slot.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) std::int32_t __cdecl nr2003::server::crt_x87_control_006cd272(
#else
__declspec(naked) std::int32_t __cdecl nr2003::core::crt_x87_control_006cd762(
#endif
    std::uint32_t, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        PUSH ECX // FSTCW replaces only the low word of this DWORD.
        FSTCW word ptr [EBP - 4]
        MOV EAX, dword ptr [EBP + 0xc]
        MOV ECX, EAX
        AND EAX, dword ptr [EBP + 8]
        NOT ECX
        AND ECX, dword ptr [EBP - 4]
        OR ECX, EAX
        MOV dword ptr [EBP + 0xc], ECX
        FLDCW word ptr [EBP + 0xc]
        MOVSX EAX, word ptr [EBP - 4]
        LEAVE
        RET
    }
}

// Main 006CD745 / Server 006CD255: wait before reading the x87 status word.
#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __cdecl nr2003::server::crt_x87_status_006cd255() {
#else
std::int32_t __cdecl nr2003::core::crt_x87_status_006cd745() {
#endif
    std::uint16_t status{};
    __asm {
        FSTSW status
    }
    return static_cast<std::int16_t>(status);
}

// Main 006CD753 / Server 006CD263: read before clearing, without waiting.
#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __cdecl nr2003::server::crt_x87_clear_status_006cd263() {
#else
std::int32_t __cdecl nr2003::core::crt_x87_clear_status_006cd753() {
#endif
    std::uint16_t status{};
    __asm {
        FNSTSW status
        FNCLEX
    }
    return static_cast<std::int16_t>(status);
}

