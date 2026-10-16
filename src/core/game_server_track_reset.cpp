#include "game_server_track_reset.h"

namespace nr2003::core {
// NR2003.exe 0052D910, 658 bytes. The actual incoming flag becomes a floating-point output word.
__declspec(noinline) std::uint32_t __thiscall TrackInitialModel::reset_0052d910(std::uint32_t) {
    struct Capture {
        std::uint8_t* model;
        std::uint8_t* frame;
        volatile std::uint32_t* incoming;
        std::uint32_t first, second, third, mode, result;
        std::uint8_t flag, alternate;
    } volatile saved;
    volatile std::uint32_t scratch[6];
    __asm {
        mov saved.model, ecx
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        mov dl, [eax]
        mov saved.flag, dl
    }
    saved.frame = reinterpret_cast<std::uint8_t*>(server_packet_field<std::uint32_t>(saved.model, 0x1A76));
    if (!saved.flag) {
        auto* backup = server_packet_field<std::uint8_t*>(saved.model, 0x5AE);
        if (backup) {
            auto* output = saved.frame;
            saved.frame = backup;
            for (std::uint32_t offset = 0; offset != 0x98; offset += 4) {
                server_packet_field<std::uint32_t>(output, offset) = server_packet_field<std::uint32_t>(backup, offset);
            }
        }
    }
    __asm {
        mov ebx, saved.frame
        mov esi, saved.model
        fld dword ptr [ebx + 038h]
        fld dword ptr [ebx + 034h]
        fpatan
        fstp dword ptr [esi + 01a92h]
    }
    if ((server_packet_field<std::uint32_t>(saved.model, 0x139F) & 0x10000000u) || saved.flag) {
        __asm {
            mov esi, saved.model
            mov ecx, [esi + 013a7h]
            push esi
            mov eax, [ecx]
            call dword ptr [eax + 010h]
        }
    }
    write_track_reset_coordinates_0051e1c0(saved.frame,
        server_packet_field<std::uint32_t>(saved.model, 0x18D2),
        saved.model + 0x186A, saved.model + 0x1886, saved.model + 0x18B6, saved.model + 0x18AA,
        saved.model + 0x1872, saved.model + 0x188A, saved.model + 0x18BA, saved.model + 0x18AE,
        saved.model + 0x1AA6, saved.model + 0x1AB2);
    if (*reinterpret_cast<volatile std::uint8_t*>(saved.incoming)) {
        saved.first = server_packet_field<std::uint32_t>(saved.model, 0x186A);
        saved.second = server_packet_field<std::uint32_t>(saved.model, 0x1886);
        saved.third = server_packet_field<std::uint32_t>(saved.model, 0x18AA);
        server_packet_field<std::uint32_t>(saved.model, 0x1B54) = saved.first;
        server_packet_field<std::uint32_t>(saved.model, 0x1B50) = saved.second;
        server_packet_field<std::uint32_t>(saved.model, 0x1B58) = saved.third;
    }
    __asm {
        mov ebx, saved.frame
        mov esi, saved.model
        fld dword ptr [ebx + 014h]
        fmul dword ptr [ebx + 074h]
        fld dword ptr [ebx + 010h]
        fmul dword ptr [ebx + 068h]
        mov edx, [esi + 01862h]
        mov eax, saved.incoming
        mov [eax], edx
        faddp st(1), st(0)
        fld dword ptr [ebx + 05ch]
        fmul dword ptr [ebx + 0ch]
        faddp st(1), st(0)
        fchs
        fld dword ptr [ebx + 0ch]
        fmul dword ptr [ebx + 058h]
        fld dword ptr [ebx + 014h]
        fmul dword ptr [ebx + 070h]
        faddp st(1), st(0)
        fld dword ptr [ebx + 010h]
        fmul dword ptr [ebx + 064h]
        faddp st(1), st(0)
        fpatan
        fstp dword ptr [esi + 0197eh]
        lea edi, [esi + 01ab2h]
        fld dword ptr [edi]
        fmul dword ptr [ebx + 058h]
        fld dword ptr [edi + 8]
        fmul dword ptr [ebx + 070h]
        faddp st(1), st(0)
        fld dword ptr [edi + 4]
        fmul dword ptr [ebx + 064h]
        faddp st(1), st(0)
        fstp dword ptr [esi + 01a9eh]
        fld dword ptr [edi + 8]
        fmul dword ptr [ebx + 074h]
        fld dword ptr [edi + 4]
        fmul dword ptr [ebx + 068h]
        faddp st(1), st(0)
        fld dword ptr [ebx + 05ch]
        fmul dword ptr [edi]
        faddp st(1), st(0)
        fst dword ptr [esi + 01aa2h]
        fld dword ptr [esi + 01a9eh]
        fxch st(1)
        fpatan
        fstp dword ptr [esi + 018a6h]
    }
    scratch[0] = *saved.incoming & 0x7FFFFFFFu;
    __asm {
        fld dword ptr scratch[0]
        fcomp dword ptr [track_reset_angle_limit_006f51ec]
        fnstsw ax
        test ah, 5
        setp saved.alternate
    }
    if (!saved.alternate) {
        server_packet_field<std::uint32_t>(saved.model, 0x197A) = server_packet_field<std::uint32_t>(saved.model, 0x18A6);
    } else {
        __asm {
            mov esi, saved.model
            fld dword ptr [esi + 0188ah]
            fld dword ptr [esi + 01872h]
            fpatan
            fstp dword ptr [esi + 0197ah]
        }
    }
    *saved.incoming = server_packet_field<std::uint32_t>(saved.model, 0x1A9E);
    scratch[0] = *saved.incoming & 0x7FFFFFFFu;
    __asm {
        mov esi, saved.model
        fld dword ptr scratch[0]
        mov eax, [esi + 4]
        mov saved.mode, eax
        fmul dword ptr [track_reset_projection_scale_006f51dc]
        fadd dword ptr [track_finish_limit_006ef678]
        fstp dword ptr [esi + 018f2h]
    }
    saved.result = 0;
    if (saved.mode) {
        reinterpret_cast<TrackInitialModel*>(saved.model)->smooth_0052dbb0();
        saved.mode = track_reset_mode_005a1f80(saved.model);
        if (saved.mode == 2) {
            build_track_reset_packet_005a2980(const_cast<std::uint32_t*>(scratch + 2), saved.model);
            __asm {
                lea eax, scratch[8]
                mov ecx, saved.model
                push eax
                call ServerModelReceiver::receive_short_005a1810
                mov saved.result, eax
            }
            return saved.result;
        }
        if (saved.mode == 1) {
            build_track_reset_three_005a2bc0(const_cast<std::uint32_t*>(scratch), saved.incoming,
                const_cast<std::uint32_t*>(scratch + 1), saved.model);
            const auto tick = server_simulation_tick_00546840();
            saved.third = scratch[1];
            saved.second = *saved.incoming;
            saved.first = scratch[0];
            return reinterpret_cast<TrackResetReceiver*>(saved.model)->receive_three_005a1880(tick, saved.first, saved.second, saved.third);
        }
        if (saved.mode == 0) {
            build_track_reset_two_005a2c10(const_cast<std::uint32_t*>(scratch), saved.incoming, saved.model);
            const auto tick = server_simulation_tick_00546840();
            saved.second = *saved.incoming;
            saved.first = scratch[0];
            return reinterpret_cast<TrackResetReceiver*>(saved.model)->receive_two_005a18d0(tick, saved.first, saved.second);
        }
        saved.result = saved.mode - 2u;
    }
    __asm {
        mov eax, saved.result
        mov ecx, saved.model
        call ModelPreparation::set_state_005a1730
        mov saved.result, eax
    }
    return saved.result;
}
}
