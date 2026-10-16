#include "game_server_track_convert.h"

namespace nr2003::core {
using namespace nr::physics;

// NR2003.exe 0051413A, 959 bytes. Read the next node after every accepted output store.
__declspec(noinline) void __cdecl select_linked_track_surface_0051413a(
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    auto* row = *reinterpret_cast<std::uint8_t* volatile*>(incoming[0]);
    auto* node = server_packet_field<std::uint8_t*>(row, 0x1C);
    while (node != nullptr) {
        const auto segment_index = server_packet_field<std::uint32_t>(node, 0);
        row = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(
            *reinterpret_cast<std::uint8_t* volatile*>(&track_segments_00bcf734)) + segment_index * 0x1550u);
        volatile std::uint32_t along, lateral, direction_x, direction_y, temporary, fraction, inverse_width;
        std::uint16_t status;
        __asm {
            mov ebx, incoming
            mov edx, row
            fld dword ptr [ebx + 56]
            fsub dword ptr [edx + 0x30]
            fld dword ptr [ebx + 60]
            fsub dword ptr [edx + 0x34]
            fld st(0)
        }
        if (server_packet_field<std::uint32_t>(row, 0) == 1) {
            __asm {
                mov edx, row
                fmul dword ptr [edx + 0x3c]
                fld st(2)
                fmul dword ptr [edx + 0x38]
                mov ecx,dword ptr [edx + 0x44]
                mov dword ptr direction_x,ecx
                faddp st(1), st(0)
                fstp dword ptr along
                fmul dword ptr [edx + 0x44]
                fxch
                fmul dword ptr [edx + 0x40]
                faddp st(1), st(0)
                fstp dword ptr lateral
                fld dword ptr [edx + 0x40]
                fchs
            }
        } else {
            __asm {
                mov edx, row
                fmul st(0), st(1)
                fld st(2)
                fmul st(0), st(3)
                mov eax,0xbe7ffffd
                faddp st(1), st(0)
                fst dword ptr direction_y
                mov esi,dword ptr direction_y
                fld dword ptr [track_half_006ea44c]
                sub eax,esi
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
                fmul dword ptr [edx + 0x38]
                fld st(4)
                fmul dword ptr [edx + 0x3c]
                fsubp st(1), st(0)
                fld st(3)
                fmul dword ptr [edx + 0x3c]
                fld st(5)
                fmul dword ptr [edx + 0x38]
                faddp st(1), st(0)
                fpatan
                fmul dword ptr [edx + 0x48]
                fstp dword ptr along
                fxch
                fmul st(0), st(1)
                fsubr dword ptr [edx + 0x40]
                fmul dword ptr [edx + 0x10]
                fstp dword ptr lateral
                fmul dword ptr [edx + 0x10]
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
        bool inside = (status & 0x100u) == 0;
        if (inside) {
            __asm {
                mov edx, row
                fld dword ptr along
                fcomp dword ptr [edx + 0x14]
                fnstsw status
            }
            inside = (((status >> 8) ^ (status >> 14)) & 1u) != 0;
        }
        if (inside) {
            auto boundary_index = *reinterpret_cast<volatile std::uint32_t*>(incoming[11]);
            const auto boundary_limit = server_packet_field<std::int32_t>(row, 0x58);
            if (static_cast<std::int32_t>(boundary_index) >= boundary_limit)
                boundary_index = static_cast<std::uint32_t>(boundary_limit);
            auto* boundary = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(row) +
                boundary_index * 0x24u + 0x578u);
            for (;;) {
                if (server_packet_field<std::uint32_t>(boundary, 8) != 0) {
                    __asm {
                        mov ebx, incoming
                        mov esi, boundary
                        fld dword ptr [ebx + 56]
                        fsub dword ptr [esi + 0x14]
                        fmul dword ptr [esi + 0x20]
                        fld dword ptr [ebx + 60]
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
            do {
                boundary -= 0x24;
                --boundary_index;
                if (server_packet_field<std::uint32_t>(boundary, 8) != 0) {
                    __asm {
                        mov ebx, incoming
                        mov esi, boundary
                        fld dword ptr [ebx + 56]
                        fsub dword ptr [esi + 0x14]
                        fmul dword ptr [esi + 0x20]
                        fld dword ptr [ebx + 60]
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
            } while ((status & 0x100u) == 0);
            if (static_cast<std::int32_t>(boundary_index) > 0 &&
                static_cast<std::int32_t>(boundary_index) < boundary_limit) {
                auto* hint = reinterpret_cast<volatile std::uint32_t*>(incoming[9]);
                auto strip_index = server_packet_field<std::uint32_t>(row, 0x54);
                const auto candidate_hint = *hint;
                if (static_cast<std::int32_t>(candidate_hint) < static_cast<std::int32_t>(strip_index))
                    strip_index = candidate_hint;
                auto* strip = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(row) +
                    strip_index * 0x48u + 0x68u);
                __asm {
                    mov ecx, strip
                    fld dword ptr along
                    fmul dword ptr [ecx + 4]
                    fadd dword ptr [ecx]
                    fcomp dword ptr lateral
                    fnstsw status
                }
                while ((((status >> 8) ^ (status >> 10)) & 1u) != 0) {
                    __asm {
                        mov ecx, strip
                        fld dword ptr along
                        fmul dword ptr [ecx + 0x4c]
                        add ecx, 0x48
                        mov strip, ecx
                        fadd dword ptr [ecx]
                        fcomp dword ptr lateral
                        fnstsw status
                    }
                    ++strip_index;
                }
                do {
                    __asm {
                        mov ecx, strip
                        fld dword ptr along
                        fmul dword ptr [ecx - 0x44]
                        sub ecx, 0x48
                        mov strip, ecx
                        fadd dword ptr [ecx]
                        fcomp dword ptr lateral
                        fnstsw status
                    }
                    --strip_index;
                } while ((status & 0x4100u) == 0);
                __asm {
                    mov ecx, strip
                    fld dword ptr along
                    fmul dword ptr [ecx + 0xc]
                    mov ebx, incoming
                    mov eax, [ebx + 48]
                    fadd dword ptr [ecx + 8]
                    fdivr dword ptr [track_one_006e97d8]
                    fstp dword ptr inverse_width
                    fld dword ptr along
                    fmul dword ptr [ecx + 4]
                    fadd dword ptr [ecx]
                    fsubr dword ptr lateral
                    fmul dword ptr inverse_width
                    fstp dword ptr fraction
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
                    faddp st(1), st(0)
                    fstp dword ptr temporary
                    fld dword ptr [eax]
                    fsub dword ptr [track_one_006e97d8]
                    fcomp dword ptr [ebx + 64]
                    fld dword ptr temporary
                    fnstsw ax
                    mov status, ax
                }
                bool accept;
                if ((((status >> 8) ^ (status >> 14)) & 1u) == 0) {
                    __asm {
                        mov ebx, incoming
                        mov eax,dword ptr [ebx + 48]
                        fcomp dword ptr [eax]
                        fnstsw ax
                        mov status, ax
                    }
                    accept = (((status >> 8) ^ (status >> 10)) & 1u) != 0;
                } else {
                    __asm {
                        mov ebx, incoming
                        fsub dword ptr [track_one_006e97d8]
                        fcomp dword ptr [ebx + 64]
                        fnstsw ax
                        mov status, ax
                    }
                    accept = (((status >> 8) ^ (status >> 14)) & 1u) != 0;
                    if (accept) {
                        __asm {
                            mov ebx, incoming
                            mov eax,dword ptr [ebx + 48]
                            fld dword ptr temporary
                            fcomp dword ptr [eax]
                            fnstsw ax
                            mov status, ax
                            and eax,0x4100
                        }
                        accept = (status & 0x4100u) == 0;
                    }
                }
                if (accept) {
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[0]) = reinterpret_cast<std::uint32_t>(row);
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[1]) = segment_index;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[2]) = along;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[3]) = fraction;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[4]) = inverse_width;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[5]) = lateral;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[6]) = direction_x;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[7]) = direction_y;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[8]) = reinterpret_cast<std::uint32_t>(strip);
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[9]) = strip_index;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[10]) = reinterpret_cast<std::uint32_t>(boundary);
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[11]) = boundary_index;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[12]) = temporary;
                    *reinterpret_cast<volatile std::uint32_t*>(incoming[13]) = temporary;
                }
            }
        }
        node = server_packet_field<std::uint8_t*>(node, 4);
    }
}
}
