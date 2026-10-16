#include "game_server_track_convert.h"

namespace nr2003::core {
using namespace nr::physics;

// NR2003.exe 0051370A, 1942 bytes. Keep actual argument-word scratch and late output pointers.
__declspec(noinline) std::uint32_t __cdecl convert_track_position_0051370a(
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    volatile std::uint32_t*, volatile std::uint32_t*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    const auto cache = incoming[16];
    const auto strip_byte = reinterpret_cast<volatile std::uint8_t*>(incoming + 16)[2];
    incoming[16] = strip_byte;
    volatile std::uint32_t boundary_index = cache >> 24;
    const auto count = *reinterpret_cast<volatile std::int32_t*>(&track_segment_count_00bad920);
    volatile std::uint32_t segment_index = cache & 0x7FFFu;
    if (static_cast<std::int32_t>(segment_index) >= count) {
        segment_index = 0;
        incoming[16] = 0;
        boundary_index = 0;
    }
    auto* row = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(
        *reinterpret_cast<std::uint8_t* volatile*>(&track_segments_00bcf734)) + segment_index * 0x1550u);
    volatile std::uint32_t along = 0, lateral = 0, direction_x = 0, direction_y = 0;
    volatile std::uint32_t temporary, fraction, inverse_width, saved_along, saved_lateral;
    std::uint16_t status;
    __asm {
        mov ecx, row
        fld dword ptr [ebp + 60]
        fsub dword ptr [ecx + 0x30]
        fld dword ptr [ebp + 64]
        fsub dword ptr [ecx + 0x34]
        fld st(0)
    }
    if (server_packet_field<std::uint32_t>(row, 0) == 1) {
        __asm {
            mov ecx, row
            fmul dword ptr [ecx + 0x3c]
            fld st(2)
            fmul dword ptr [ecx + 0x38]
            faddp st(1), st(0)
            fstp dword ptr along
            fmul dword ptr [ecx + 0x44]
            fxch
            fmul dword ptr [ecx + 0x40]
            faddp st(1), st(0)
            fstp dword ptr lateral
            mov eax,dword ptr [ecx + 0x44]
            mov dword ptr direction_x,eax
            fld dword ptr [ecx + 0x40]
            fchs
        }
    } else {
        __asm {
            mov ecx, row
            fmul st(0), st(1)
            fld st(2)
            fmul st(0), st(3)
            mov eax,0xbe7ffffd
            faddp st(1), st(0)
            fst dword ptr temporary
            mov edi,dword ptr temporary
            fld dword ptr [track_half_006ea44c]
            sub eax,edi
            shr eax,0x1
            fmul st(0), st(1)
            mov dword ptr temporary,eax
            fld dword ptr temporary
            fmul dword ptr temporary
            fmul st(0), st(1)
            fsubr dword ptr [track_three_halves_006ea494]
            fmul dword ptr temporary
            fld st(0)
            fmul st(0), st(1)
            fmul st(0), st(2)
            fsubr dword ptr [track_three_halves_006ea494]
            fmulp st(1), st(0)
            fld st(0)
            fmul st(0), st(1)
            fmul st(0), st(2)
            fsubr dword ptr [track_three_halves_006ea494]
            fmulp st(1), st(0)
            fld st(0)
            fmul st(0), st(1)
            fmulp st(2), st(0)
            fxch
            fsubr dword ptr [track_three_halves_006ea494]
            fmul st(0), st(1)
            fxch
            fstp st(0)
            fld st(2)
            fmul dword ptr [ecx + 0x38]
            fld st(4)
            fmul dword ptr [ecx + 0x3c]
            fsubp st(1), st(0)
            fld st(3)
            fmul dword ptr [ecx + 0x3c]
            fld st(5)
            fmul dword ptr [ecx + 0x38]
            faddp st(1), st(0)
            fpatan
            fmul dword ptr [ecx + 0x48]
            fstp dword ptr along
            fxch
            fmul st(0), st(1)
            fsubr dword ptr [ecx + 0x40]
            fmul dword ptr [ecx + 0x10]
            fstp dword ptr lateral
            fmul dword ptr [ecx + 0x10]
            fstp dword ptr temporary
            fmul dword ptr temporary
            fchs
            fstp dword ptr direction_x
            fmul dword ptr temporary
        }
    }
    __asm {
        fstp dword ptr direction_y
        fld dword ptr along
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        mov status, ax
    }
    volatile std::uint32_t distance, absolute;
    std::uint32_t search_direction;
    bool interior = (status & 0x100u) == 0;
    if (!interior) {
        absolute = lateral & 0x7FFFFFFFu;
        __asm {
            mov ecx, row
            fld dword ptr absolute
            fld dword ptr along
            fmul dword ptr [ecx + 8]
            fsubp st(1), st(0)
            fstp dword ptr distance
        }
        search_direction = 0xFFFFFFFFu;
    } else {
        __asm {
            mov ecx, row
            fld dword ptr along
            fcomp dword ptr [ecx + 0x14]
            fnstsw status
        }
        interior = (((status >> 8) ^ (status >> 14)) & 1u) != 0;
        if (!interior) {
            absolute = lateral & 0x7FFFFFFFu;
            __asm {
                mov ecx, row
                fld dword ptr along
                fsub dword ptr [track_one_006e97d8]
                fmul dword ptr [ecx + 8]
                fadd dword ptr absolute
                fstp dword ptr distance
            }
            search_direction = 1;
        }
    }
    std::uint32_t fallback_x, fallback_y;
    if (interior) {
        saved_along = along;
        saved_lateral = lateral;
        const auto boundary_limit = server_packet_field<std::int32_t>(row, 0x58);
        if (static_cast<std::int32_t>(boundary_index) >= boundary_limit)
            boundary_index = static_cast<std::uint32_t>(boundary_limit);
        auto* boundary = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(row) +
            boundary_index * 0x24u + 0x578u);
        for (;;) {
            if (server_packet_field<std::uint32_t>(boundary, 8) != 0) {
                __asm {
                    mov esi, boundary
                    fld dword ptr [ebp + 60]
                    fsub dword ptr [esi + 0x14]
                    fmul dword ptr [esi + 0x20]
                    fld dword ptr [ebp + 64]
                    fsub dword ptr [esi + 0x18]
                    fmul dword ptr [esi + 0x1c]
                    fsubp st(1), st(0)
                }
            } else {
                __asm {
                    mov esi, boundary
                    fld dword ptr along
                    fmul dword ptr [esi + 0x10]
                    fadd dword ptr [esi + 0xc]
                    fsub dword ptr lateral
                }
            }
            __asm {
                fcomp dword ptr [track_zero_006ea454]
                fnstsw status
            }
            if ((status & 0x100u) == 0) break;
            ++boundary_index;
            boundary += 0x24;
        }
        const auto raw_y = incoming[14];
        const auto raw_x = incoming[13];
        fallback_y = raw_y;
        fallback_x = raw_x;
        std::uint32_t nonnegative;
        do {
            --boundary_index;
            boundary -= 0x24;
            __asm {
                push raw_y
                push raw_x
                push saved_lateral
                push saved_along
                mov ecx, boundary
                call track_boundary_nonnegative_005195d0
                mov nonnegative, eax
            }
        } while ((nonnegative & 0xFFu) != 0);
        if (static_cast<std::int32_t>(boundary_index) > 0 &&
            static_cast<std::int32_t>(boundary_index) < server_packet_field<std::int32_t>(row, 0x58)) {
            const auto strip_limit = server_packet_field<std::int32_t>(row, 0x54);
            auto strip_index = incoming[16];
            if (static_cast<std::int32_t>(strip_index) >= strip_limit)
                strip_index = static_cast<std::uint32_t>(strip_limit);
            auto* strip = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(row) +
                strip_index * 0x48u + 0x68u);
            __asm {
                mov ecx, strip
                fld dword ptr along
                mov eax, strip_index
                mov [ebp + 72], eax
                fmul dword ptr [ecx + 4]
                fadd dword ptr [ecx]
                fcomp dword ptr lateral
                fnstsw status
            }
            while ((((status >> 8) ^ (status >> 10)) & 1u) != 0) {
                strip += 0x48;
                __asm {
                    mov ecx, strip
                    fld dword ptr along
                    mov eax, [ebp + 72]
                    inc eax
                    mov [ebp + 72], eax
                    fmul dword ptr [ecx + 4]
                    fadd dword ptr [ecx]
                    fcomp dword ptr lateral
                    fnstsw status
                }
            }
            do {
                strip -= 0x48;
                __asm {
                    mov ecx, strip
                    fld dword ptr along
                    mov eax, [ebp + 72]
                    dec eax
                    mov [ebp + 72], eax
                    fmul dword ptr [ecx + 4]
                    fadd dword ptr [ecx]
                    fcomp dword ptr lateral
                    fnstsw status
                }
            } while ((status & 0x4100u) == 0);
            void* height_output;
            void* surface_output;
            __asm {
                mov ecx, strip
                fld dword ptr along
                mov eax,ecx
                mov esi,dword ptr [ebp + 16]
                mov dword ptr strip,eax
                mov ebx,dword ptr [ebp + 28]
                fmul dword ptr [ecx + 0xc]
                fadd dword ptr [ecx + 0x8]
                fdivr dword ptr [track_one_006e97d8]
                fstp dword ptr inverse_width
                fld dword ptr along
                fmul dword ptr [ecx + 0x4]
                fadd dword ptr [ecx]
                fsubr dword ptr lateral
                fmul dword ptr inverse_width
                fstp dword ptr fraction
                fld dword ptr [ebp + 60]
                fstp dword ptr [esi]
                fld dword ptr [ebp + 64]
                mov esi,dword ptr [ebp + 20]
                fstp dword ptr [esi]
                fld dword ptr along
                fmul dword ptr [ecx + 0x30]
                fadd dword ptr [ecx + 0x34]
                fmul dword ptr along
                fadd dword ptr [ecx + 0x38]
                fmul dword ptr along
                fadd dword ptr [ecx + 0x3c]
                fmul dword ptr fraction
                fld dword ptr along
                fmul dword ptr [ecx + 0x18]
                fadd dword ptr [ecx + 0x1c]
                fmul dword ptr along
                fadd dword ptr [ecx + 0x20]
                fmul dword ptr along
                fadd dword ptr [ecx + 0x24]
                mov ecx,dword ptr [ebp + 24]
                faddp st(1), st(0)
                fld st(0)
                fstp dword ptr [ecx]
                fstp dword ptr [ebx]
                mov height_output, ecx
                mov surface_output, ebx
            }
            if (server_packet_field<std::uint32_t>(row, 0x1C) != 0) {
                select_linked_track_surface_0051413a(
                    &row, const_cast<std::uint32_t*>(&segment_index), const_cast<std::uint32_t*>(&along),
                    const_cast<std::uint32_t*>(&fraction), const_cast<std::uint32_t*>(&inverse_width),
                    const_cast<std::uint32_t*>(&lateral), const_cast<std::uint32_t*>(&direction_x),
                    const_cast<std::uint32_t*>(&direction_y), &strip,
                    const_cast<std::uint32_t*>(incoming + 16), &boundary,
                    const_cast<std::uint32_t*>(&boundary_index), height_output, surface_output,
                    raw_x, raw_y, incoming[15]);
            }
            __asm {
                mov edx, row
                mov eax, strip
                fld dword ptr along
                fmul dword ptr [eax + 0x30]
                cmp dword ptr [edx],0x1
                fadd dword ptr [eax + 0x34]
                fmul dword ptr along
                fadd dword ptr [eax + 0x38]
                fmul dword ptr along
                fadd dword ptr [eax + 0x3c]
                fmul dword ptr inverse_width
                fchs
            }
            if (server_packet_field<std::uint32_t>(row, 0) == 1) {
                __asm {
                    mov edx, row
                    fld dword ptr [edx + 0xc]
                }
            } else {
                __asm {
                    mov edx, row
                    fld dword ptr [edx + 0x44]
                    fsub dword ptr lateral
                    fmul dword ptr [edx + 0x50]
                    fdivr dword ptr [track_one_006e97d8]
                }
            }
            std::uint32_t seed_bits, final_strip;
            __asm {
                mov eax, strip
                fld dword ptr along
                fmul dword ptr [eax + 0x40]
                mov esi,dword ptr [ebp + 32]
                mov edi,dword ptr [ebp + 36]
                fadd dword ptr [eax + 0x44]
                fmul dword ptr along
                fadd dword ptr [eax + 0x38]
                fmul dword ptr fraction
                fld dword ptr along
                fmul dword ptr [eax + 0x28]
                fadd dword ptr [eax + 0x2c]
                fmul dword ptr along
                fadd dword ptr [eax + 0x20]
                faddp st(1), st(0)
                fld dword ptr fraction
                fmul dword ptr [eax + 0xc]
                fadd dword ptr [eax + 0x4]
                mov eax,0xbe7ffffd
                fmul st(0), st(3)
                faddp st(1), st(0)
                fmul st(0), st(1)
                fchs
                fstp dword ptr temporary
                fstp st(0)
                fld dword ptr temporary
                fmul dword ptr direction_x
                fld st(1)
                fmul dword ptr direction_y
                fsubp st(1), st(0)
                fstp dword ptr [esi]
                fmul dword ptr direction_x
                fld dword ptr temporary
                fmul dword ptr direction_y
                faddp st(1), st(0)
                fld st(0)
                fstp dword ptr [edi]
                fld dword ptr [esi]
                fld st(0)
                fmul st(0), st(1)
                fld st(2)
                fmul st(0), st(3)
                faddp st(1), st(0)
                fadd dword ptr [track_one_006e97d8]
                fstp dword ptr [ebp + 60]
                mov ecx,dword ptr [ebp + 60]
                mov seed_bits,ecx
                fstp st(0)
                fstp st(0)
                fld dword ptr [ebp + 60]
                fmul dword ptr [track_half_006ea44c]
                sub eax,seed_bits
                shr eax,0x1
                mov dword ptr [ebp + 64],eax
                fld dword ptr [ebp + 64]
                fmul dword ptr [ebp + 64]
                fmul st(0), st(1)
                fsubr dword ptr [track_three_halves_006ea494]
                fmul dword ptr [ebp + 64]
                fld st(1)
                fmul st(0), st(1)
                fmul st(0), st(1)
                fsubr dword ptr [track_three_halves_006ea494]
                fmulp st(1), st(0)
                fld st(1)
                fmul st(0), st(1)
                fmul st(0), st(1)
                fsubr dword ptr [track_three_halves_006ea494]
                fmulp st(1), st(0)
                fxch
                fmul st(0), st(1)
                fmul st(0), st(1)
                fsubr dword ptr [track_three_halves_006ea494]
                fmul st(0), st(1)
                mov ebx, surface_output
                mov edx, row
                mov eax,dword ptr along
                lea ecx,temporary
                push ecx
                mov ecx,dword ptr lateral
                fstp dword ptr [ebp + 64]
                push ebx
                push eax
                fstp st(0)
                fld dword ptr along
                fmul dword ptr [edx + 0x8]
                mov eax,dword ptr boundary
                push ecx
                fadd dword ptr [edx + 0x4]
                mov ecx,dword ptr [eax]
                fstp dword ptr [ebp + 60]
                mov ebx,dword ptr [ebp + 60]
                push ebx
                push ecx
                push edx
                call adjust_track_surface_00513eaa
                fld dword ptr [ebp + 64]
                fmul dword ptr [esi]
                mov edx,dword ptr [ebp + 40]
                mov eax,dword ptr boundary
                mov ecx,dword ptr [ebp + 52]
                push ebx
                fstp dword ptr [esi]
                fld dword ptr [ebp + 64]
                fmul dword ptr [edi]
                fstp dword ptr [edi]
                fld dword ptr [ebp + 64]
                fstp dword ptr [edx]
                fild dword ptr [eax]
                mov edx,dword ptr [ebp + 56]
                fstp dword ptr [ecx]
                fild dword ptr [eax + 0x4]
                mov eax,dword ptr [ebp + 44]
                mov ecx,dword ptr [ebp + 48]
                fstp dword ptr [edx]
                fld dword ptr direction_x
                fstp dword ptr [eax]
                fld dword ptr direction_y
                fstp dword ptr [ecx]
                call track_position_wrap_0051700a
                mov edx,dword ptr [ebp + 8]
                mov eax,dword ptr [ebp + 12]
                mov edi,dword ptr [ebp + 72]
                mov final_strip, edi
                add esp,0x20
                fstp dword ptr [edx]
                fld dword ptr lateral
                mov edx,dword ptr segment_index
                fstp dword ptr [eax]
            }
            return ((boundary_index << 8 | final_strip) << 16) | segment_index | 0x8000u;
        }
        incoming[14] = lateral;
        incoming[13] = incoming[14] & 0x7FFFFFFFu;
        __asm {
            fld dword ptr [ebp + 60]
            fstp dword ptr distance
        }
        search_direction = 1;
    } else {
        fallback_x = incoming[13];
        fallback_y = incoming[14];
    }
    return search_track_position_005144fa(
        reinterpret_cast<void*>(incoming[0]), reinterpret_cast<void*>(incoming[1]),
        reinterpret_cast<void*>(incoming[2]), reinterpret_cast<void*>(incoming[3]),
        reinterpret_cast<void*>(incoming[4]), reinterpret_cast<void*>(incoming[5]),
        reinterpret_cast<void*>(incoming[6]), reinterpret_cast<void*>(incoming[7]),
        reinterpret_cast<void*>(incoming[8]), reinterpret_cast<void*>(incoming[9]),
        reinterpret_cast<void*>(incoming[10]), reinterpret_cast<void*>(incoming[11]),
        reinterpret_cast<void*>(incoming[12]), fallback_x, fallback_y, incoming[15],
        segment_index, search_direction, distance, segment_index, boundary_index, incoming[16]);
}
}
