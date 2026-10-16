#include "game_server_frame_decode.h"

namespace nr2003::core {
// NR2003.exe 005A0390, 498 bytes. The frame has no synthetic initial state.
__declspec(noinline) std::uint32_t __thiscall ServerModelDecoder::decode_extended_005a0390(std::uint8_t*, std::uint32_t) {
    volatile std::uint32_t frame[38];
    static_assert(sizeof(frame) == 0x98);
    struct Capture { void* model; void* packet; volatile std::uint32_t* incoming; } volatile saved;
    __asm {
        mov saved.model, ecx
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        mov eax, [eax]
        mov saved.packet, eax
    }
    decode_extended_frame_005a2d70(const_cast<std::uint32_t*>(frame), saved.packet);
    track_reset_field<std::uint32_t>(saved.model, 0xC4) = 0;
    track_reset_field<std::uint32_t>(saved.model, 0xC8) = 0;
    track_reset_field<std::uint32_t>(saved.model, 0xB4) = 0;
    track_reset_field<std::uint32_t>(saved.model, 0xB8) = 0;
    track_reset_field<std::uint32_t>(saved.model, 0xBC) = 0;
    const auto encoded = track_reset_field<std::uint32_t>(saved.packet, 0x3C);
    const auto previous_sign = track_reset_field<std::uint32_t>(saved.model, 0x328);
    if (previous_sign != static_cast<std::uint32_t>(static_cast<std::int32_t>(encoded) >> 31)) {
        const auto index = encoded & 0x7Fu;
        __asm {
            mov ecx, saved.model
            mov edx, [ecx]
            push index
            call dword ptr [edx + 4]
        }
        nr::physics::initialize_model_aux_0059fa90(saved.model);
    }
    std::uint32_t result;
    if (track_reset_field<std::uint8_t>(saved.model, 0x324) & 1u) {
        const auto tick = track_reset_field<std::uint16_t>(saved.packet, 2) & 0x3FFu;
        const auto previous = track_reset_field<std::uint32_t>(saved.model, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        result = static_cast<std::uint32_t>(difference);
        track_reset_field<std::uint32_t>(saved.model, 0x320) = result;
        if (difference > 0 && difference <= 36) {
            if (track_reset_field<std::uint8_t>(saved.model, 0x324) & 2u) {
                __asm {
                    mov ebx, saved.model
                    fld dword ptr frame[12]
                    fsub dword ptr [ebx + 09ch]
                    fstp dword ptr [ebx + 0b4h]
                    fld dword ptr frame[16]
                    fsub dword ptr [ebx + 0a0h]
                    fstp dword ptr [ebx + 0b8h]
                    fld dword ptr frame[20]
                    fsub dword ptr [ebx + 0a4h]
                    fstp dword ptr [ebx + 0bch]
                    fild dword ptr [ebx + 0320h]
                    mov eax, saved.incoming
                    fdivr dword ptr [eax + 4]
                    fld st(0)
                    fmul dword ptr [ebx + 0b4h]
                    fstp dword ptr [ebx + 0b4h]
                    fld st(0)
                    fmul dword ptr [ebx + 0b8h]
                    fstp dword ptr [ebx + 0b8h]
                    fmul dword ptr [ebx + 0bch]
                    fstp dword ptr [ebx + 0bch]
                }
            }
        } else if (difference < -36) {
            nr::physics::initialize_model_aux_0059fa90(saved.model);
        } else if (difference <= 0) {
            return result;
        }
    }
    const auto z = frame[5];
    const auto x = frame[3];
    const auto y = frame[4];
    track_reset_field<std::uint32_t>(saved.model, 0xA4) = z;
    const auto angular_z = frame[37];
    track_reset_field<std::uint32_t>(saved.model, 0x9C) = x;
    const auto angular_x = frame[35];
    track_reset_field<std::uint32_t>(saved.model, 0xA0) = y;
    const auto angular_y = frame[36];
    track_reset_field<std::uint32_t>(saved.model, 0xB0) = angular_z;
    track_reset_field<std::uint32_t>(saved.model, 0xA8) = angular_x;
    track_reset_field<std::uint32_t>(saved.model, 0xAC) = angular_y;
    for (std::uint32_t index = 0; index != 38; ++index)
        track_reset_field<std::uint32_t>(saved.model, 4 + index * 4) = frame[index];
    std::uint8_t flags;
    __asm {
        mov ebx, saved.model
        fld dword ptr [ebx + 0ch]
        fsub dword ptr [ebx + 024h]
        fmul dword ptr [ebx + 030h]
        mov cl, [ebx + 0324h]
        mov flags, cl
        fstp dword ptr [ebx + 0c0h]
    }
    result = track_reset_field<std::uint16_t>(saved.packet, 2) & 0x3FFu;
    track_reset_field<std::uint32_t>(saved.model, 0x314) = result;
    bool retain = false;
    if (flags & 0x10u) {
        const auto previous = track_reset_field<std::uint32_t>(saved.model, 0x318);
        const auto difference = network::difference10_005ceb90(result, previous);
        result = static_cast<std::uint32_t>(difference);
        retain = difference <= 36;
    }
    if (!retain) {
        result = network::count10_005cebb0(track_reset_field<std::uint32_t>(saved.model, 0x314) - 36u);
        track_reset_field<std::uint32_t>(saved.model, 0x318) = result;
    }
    const auto state = track_reset_field<std::uint32_t>(saved.model, 0x324);
    track_reset_field<std::uint32_t>(saved.model, 0x324) = state | 7u;
    const auto sign = track_reset_field<std::int32_t>(saved.packet, 0x3C) >> 31;
    track_reset_field<std::uint32_t>(saved.model, 0x328) = static_cast<std::uint32_t>(sign);
    return result;
}
}
