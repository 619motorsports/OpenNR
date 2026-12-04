#include "crt_x87_error.h"

#include <cfloat>
#include <cstdint>

namespace {

std::uint16_t crt_control_to_x87(unsigned int crt_cw) {
    // Bit 6 (0x0040) is reserved and set in standard x87 control words (e.g. 0x027F).
    std::uint16_t cw = 0x0040u;
    if (crt_cw & _EM_INVALID) cw |= 0x0001u;
    if (crt_cw & _EM_DENORMAL) cw |= 0x0002u;
    if (crt_cw & _EM_ZERODIVIDE) cw |= 0x0004u;
    if (crt_cw & _EM_OVERFLOW) cw |= 0x0008u;
    if (crt_cw & _EM_UNDERFLOW) cw |= 0x0010u;
    if (crt_cw & _EM_INEXACT) cw |= 0x0020u;

#if defined(_MCW_PC)
    switch (crt_cw & _MCW_PC) {
    case _PC_24: cw |= 0x0000u; break;
    case _PC_53: cw |= 0x0200u; break;
    case _PC_64: cw |= 0x0300u; break;
    default: cw |= 0x0200u; break;
    }
#else
    cw |= 0x0200u;
#endif

    switch (crt_cw & _MCW_RC) {
    case _RC_NEAR: cw |= 0x0000u; break;
    case _RC_DOWN: cw |= 0x0400u; break;
    case _RC_UP: cw |= 0x0800u; break;
    case _RC_CHOP: cw |= 0x0c00u; break;
    default: break;
    }

#if defined(_MCW_IC)
    if ((crt_cw & _MCW_IC) == _IC_AFFINE) {
        cw |= 0x1000u;
    }
#endif
    return cw;
}

void apply_x87_control(std::uint16_t cw) {
    unsigned int crt_cw = 0;
    unsigned int crt_mask = _MCW_EM | _MCW_RC;

    if (cw & 0x0001u) crt_cw |= _EM_INVALID;
    if (cw & 0x0002u) crt_cw |= _EM_DENORMAL;
    if (cw & 0x0004u) crt_cw |= _EM_ZERODIVIDE;
    if (cw & 0x0008u) crt_cw |= _EM_OVERFLOW;
    if (cw & 0x0010u) crt_cw |= _EM_UNDERFLOW;
    if (cw & 0x0020u) crt_cw |= _EM_INEXACT;

    switch (cw & 0x0c00u) {
    case 0x0000u: crt_cw |= _RC_NEAR; break;
    case 0x0400u: crt_cw |= _RC_DOWN; break;
    case 0x0800u: crt_cw |= _RC_UP; break;
    case 0x0c00u: crt_cw |= _RC_CHOP; break;
    default: break;
    }

#if defined(_MCW_PC)
    crt_mask |= _MCW_PC;
    switch (cw & 0x0300u) {
    case 0x0000u: crt_cw |= _PC_24; break;
    case 0x0200u: crt_cw |= _PC_53; break;
    case 0x0300u: crt_cw |= _PC_64; break;
    default: crt_cw |= _PC_53; break;
    }
#endif

#if defined(_MCW_IC)
    crt_mask |= _MCW_IC;
    crt_cw |= (cw & 0x1000u) ? _IC_AFFINE : _IC_PROJECTIVE;
#endif

    (void)_control87(crt_cw, crt_mask);
}

std::uint16_t crt_status_to_x87(unsigned int crt_sw) {
    std::uint16_t sw = 0;
    if (crt_sw & _SW_INVALID) sw |= 0x0001u;
    if (crt_sw & _SW_DENORMAL) sw |= 0x0002u;
    if (crt_sw & _SW_ZERODIVIDE) sw |= 0x0004u;
    if (crt_sw & _SW_OVERFLOW) sw |= 0x0008u;
    if (crt_sw & _SW_UNDERFLOW) sw |= 0x0010u;
    if (crt_sw & _SW_INEXACT) sw |= 0x0020u;
    return sw;
}

} // namespace

// Main 006CD762 / Server 006CD272: update floating-point control word and return previous CW.
#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __cdecl nr2003::server::crt_x87_control_006cd272(
#else
std::int32_t __cdecl nr2003::core::crt_x87_control_006cd762(
#endif
    std::uint32_t new_bits, std::uint32_t mask) {
    const std::uint16_t previous = crt_control_to_x87(_control87(0, 0));
    if (mask != 0) {
        const auto mask16 = static_cast<std::uint16_t>(mask);
        const auto merged = static_cast<std::uint16_t>(
            (previous & static_cast<std::uint16_t>(~mask16)) |
            (static_cast<std::uint16_t>(new_bits) & mask16));
        apply_x87_control(merged);
    }
    return static_cast<std::int16_t>(previous);
}

// Main 006CD745 / Server 006CD255: read floating-point status word.
#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __cdecl nr2003::server::crt_x87_status_006cd255() {
#else
std::int32_t __cdecl nr2003::core::crt_x87_status_006cd745() {
#endif
    return static_cast<std::int16_t>(crt_status_to_x87(_status87()));
}

// Main 006CD753 / Server 006CD263: read and clear floating-point status word.
#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __cdecl nr2003::server::crt_x87_clear_status_006cd263() {
#else
std::int32_t __cdecl nr2003::core::crt_x87_clear_status_006cd753() {
#endif
    return static_cast<std::int16_t>(crt_status_to_x87(_clear87()));
}
