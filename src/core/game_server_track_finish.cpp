#include "game_server_track_updates.h"
#include "../menus/audio_buffer_layout.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using menus::audio_fade_step_006ea4cc;

// Native views do not establish complete constant or child-object extents.
extern const std::uint8_t track_finish_span_006f51cc[];
extern const std::uint8_t track_finish_scale_006f51c8[];
extern const std::uint8_t track_finish_bias_006efb28[];
extern const std::uint8_t track_finish_floor_006ed020[];
extern const std::uint8_t track_finish_limit_006ef678[];
struct SessionTrackFinishChild { void __thiscall finish_00530110(void*); };

// NR2003.exe 0052B520, 1038 bytes. Keep live extended values across the native FLOAT stores and clamps.
void __thiscall SessionTrackModel::finish_0052b520() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    if (server_packet_field<std::uint32_t>(model, 4) == 0) return;
    const auto first = server_packet_field<std::uint32_t>(model, 0x1B71);
    const auto second = server_packet_field<std::uint32_t>(model, 0x1B85);
    server_packet_field<std::uint32_t>(model, 0x1B79) = first;
    const auto third = server_packet_field<std::uint32_t>(model, 0x1B89);
    server_packet_field<std::uint32_t>(model, 0x1B75) = first;
    server_packet_field<std::uint32_t>(model, 0x1BAD) = second;
    server_packet_field<std::uint32_t>(model, 0x1BB1) = third;
    for (std::uint32_t offset = 0x13C3, count = 8; count != 0; --count, offset += 0x5D)
        reinterpret_cast<SessionTrackFinishChild*>(model + offset)->finish_00530110(model);

    std::uint32_t target, capacity, first_rate, second_rate, sum, scratch;
    std::uint16_t status;
    __asm {
        mov esi, model
        fld dword ptr [esi + 01b85h]
        fadd dword ptr [esi + 01b89h]
        fstp scratch
        mov eax, scratch
        and eax, 07fffffffh
        mov sum, eax
        fld sum
        fcomp dword ptr [audio_fade_step_006ea4cc]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            mov esi, model
            fld dword ptr [esi + 01b95h]
            fld dword ptr [esi + 01badh]
            fst scratch
            fcomp
            fnstsw status
        }
        if ((status & 0x4100u) == 0) {
            __asm {
                fstp st(0)
                fld scratch
            }
        }
        __asm {
            mov esi, model
            fstp dword ptr [esi + 01badh]
            fld dword ptr [esi + 01b99h]
            fld dword ptr [esi + 01bb1h]
            fst scratch
            fcomp
            fnstsw status
        }
        if ((status & 0x4100u) == 0) {
            __asm {
                fstp st(0)
                fld scratch
            }
        }
        __asm {
            mov esi, model
            fstp dword ptr [esi + 01bb1h]
        }
    }
    __asm {
        mov esi, model
        fld dword ptr [esi + 01bb1h]
        fadd dword ptr [esi + 01badh]
        mov ecx, dword ptr [esi + 013b3h]
        mov eax, dword ptr [esi + 0186eh]
        push eax
        push esi
        mov edx, dword ptr [ecx]
        fstp sum
        call dword ptr [edx + 040h]
        fstp capacity
        fld sum
        fcomp capacity
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov esi, model
            fld capacity
            fdiv sum
            fld st(0)
            fmul dword ptr [esi + 01badh]
            fstp dword ptr [esi + 01badh]
            fmul dword ptr [esi + 01bb1h]
            fstp dword ptr [esi + 01bb1h]
        }
    }
    __asm {
        mov esi, model
        mov ecx, dword ptr [esi + 013b3h]
        lea eax, second_rate
        push eax
        lea eax, first_rate
        mov edx, dword ptr [ecx]
        push eax
        mov eax, dword ptr [esi + 0186eh]
        push eax
        push esi
        call dword ptr [edx + 048h]
        fld first_rate
        fmul dword ptr [esi + 01bb1h]
        fld second_rate
        fmul dword ptr [esi + 01badh]
        mov ecx, dword ptr [esi + 013b3h]
        push esi
        mov edx, dword ptr [ecx]
        faddp st(1), st(0)
        fstp sum
        call dword ptr [edx + 04ch]
        mov ecx, dword ptr [esi + 0186eh]
        mov eax, dword ptr [eax + 0ch]
        lea edx, [ecx * 8]
        sub edx, ecx
        mov ecx, sum
        mov target, ecx
        fld dword ptr [eax + edx * 4 + 014h]
        fsubr dword ptr [esi + 01886h]
        fstp scratch
        fld sum
        fcomp dword ptr [esi + 01ba1h]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        target = server_packet_field<std::uint32_t>(model, 0x1BA1);
    } else {
        __asm {
            mov esi, model
            fld sum
            fcomp dword ptr [esi + 01ba5h]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0)
            target = server_packet_field<std::uint32_t>(model, 0x1BA5);
    }
    __asm {
        fld target
        fcomp sum
        fnstsw status
    }
    if (((status ^ (status >> 4)) & 0x400u) != 0) goto finish_distribution;
    __asm {
        fld sum
        fcomp target
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov esi, model
            fld first_rate
            fmul dword ptr [esi + 01bb1h]
            fsubr target
            fdiv second_rate
            fst dword ptr [esi + 01badh]
            fadd dword ptr [esi + 01bb1h]
            fcomp capacity
            fnstsw status
        }
        if ((status & 0x4100u) != 0) goto finish_distribution;
        __asm {
            mov esi, model
            fld capacity
            fsub dword ptr [esi + 01bb1h]
            fst dword ptr [esi + 01badh]
            fld second_rate
            fmul capacity
            fcomp target
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) == 0) goto pop_distribution;
        __asm {
            mov esi, model
            fld second_rate
            fmul st(0), st(1)
            fld first_rate
            fmul dword ptr [esi + 01bb1h]
            faddp st(1), st(0)
            fsub target
            fxch st(1)
            fadd st(0), st(1)
            fstp dword ptr [esi + 01badh]
            fsubr dword ptr [esi + 01bb1h]
            fst dword ptr [esi + 01bb1h]
            fld dword ptr [esi + 01badh]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm {
                mov esi, model
                mov dword ptr [esi + 01badh], 0
            }
        }
        __asm {
            fcomp dword ptr [track_zero_006ea454]
        }
    } else {
        __asm {
            mov esi, model
            fld second_rate
            fmul dword ptr [esi + 01badh]
            fsubr target
            fdiv first_rate
            fst dword ptr [esi + 01bb1h]
            fadd dword ptr [esi + 01badh]
            fcomp capacity
            fnstsw status
        }
        if ((status & 0x4100u) != 0) goto finish_distribution;
        __asm {
            mov esi, model
            fld capacity
            fsub dword ptr [esi + 01badh]
            fst dword ptr [esi + 01bb1h]
            fld first_rate
            fmul capacity
            fcomp target
            fnstsw status
        }
        if ((status & 0x4100u) != 0) goto pop_distribution;
        __asm {
            mov esi, model
            fmul first_rate
            fld second_rate
            fmul dword ptr [esi + 01badh]
            faddp st(1), st(0)
            fsub target
            fld st(0)
            fadd dword ptr [esi + 01badh]
            fstp dword ptr [esi + 01badh]
            fld dword ptr [esi + 01bb1h]
            fsub st(0), st(1)
            fstp dword ptr [esi + 01bb1h]
            fstp st(0)
            fld dword ptr [esi + 01badh]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm {
                mov esi, model
                mov dword ptr [esi + 01badh], 0
            }
        }
        __asm {
            mov esi, model
            fld dword ptr [esi + 01bb1h]
            fcomp dword ptr [track_zero_006ea454]
        }
    }
    __asm fnstsw status
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            mov esi, model
            mov dword ptr [esi + 01bb1h], 0
        }
    }
    goto finish_distribution;
pop_distribution:
    __asm fstp st(0)
finish_distribution:
    __asm {
        mov esi, model
        fld dword ptr [esi + 01ba1h]
        fsub dword ptr [esi + 01ba5h]
        mov dword ptr [esi + 01ba9h], 03f800000h
        fcom dword ptr [track_finish_span_006f51cc]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            mov esi, model
            fmul dword ptr [track_finish_scale_006f51c8]
            fadd dword ptr [track_finish_bias_006efb28]
            fstp dword ptr [esi + 01ba9h]
        }
    } else {
        __asm fstp st(0)
    }
    __asm {
        mov esi, model
        fld dword ptr [esi + 01ba1h]
        fsub scratch
        fld scratch
        fsub dword ptr [esi + 01ba5h]
        fstp scratch
        fcom scratch
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            fstp st(0)
            fld scratch
        }
    }
    __asm {
        fcom dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fstp st(0)
            fld dword ptr [track_zero_006ea454]
        }
    } else {
        __asm {
            fcom dword ptr [track_finish_limit_006ef678]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) == 0) {
            __asm fstp st(0)
            return;
        }
    }
    __asm {
        mov esi, model
        fmul dword ptr [track_finish_scale_006f51c8]
        fadd dword ptr [track_finish_floor_006ed020]
        fmul dword ptr [esi + 01ba9h]
        fstp dword ptr [esi + 01ba9h]
    }
}
}
