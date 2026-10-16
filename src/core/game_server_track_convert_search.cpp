#include "game_server_track_convert.h"

namespace nr2003::core {
using namespace nr::physics;

// NR2003.exe 005144FA, 3064 bytes. Integer search words retain their raw packet representation.
__declspec(noinline) std::uint32_t __cdecl search_track_position_005144fa(
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    volatile std::uint32_t segment_index = incoming[16] + incoming[17];
    auto count = *reinterpret_cast<volatile std::int32_t*>(&track_segment_count_00bad920);
    if (static_cast<std::int32_t>(segment_index) < 0) segment_index += static_cast<std::uint32_t>(count);
    if (static_cast<std::int32_t>(segment_index) >= count) segment_index -= static_cast<std::uint32_t>(count);
    auto boundary_index = incoming[20];
    bool clamped = segment_index == incoming[16];
    if (clamped) segment_index = incoming[19];
    for (;;) {
        auto* row = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(
            *reinterpret_cast<std::uint8_t* volatile*>(&track_segments_00bcf734)) + segment_index * 0x1550u);
        volatile std::uint32_t along, lateral, direction_x, direction_y;
        volatile std::uint32_t absolute, absolute2, absolute3, absolute4, saved_lateral, saved_lateral2;
        std::uint16_t status;
        __asm {
            mov edi, row
            fld dword ptr [ebp + 60]
            fsub dword ptr [edi + 0x30]
            fld dword ptr [ebp + 64]
            fsub dword ptr [edi + 0x34]
            fld st(0)
        }
        if (server_packet_field<std::uint32_t>(row, 0) == 1) {
            __asm {
                mov edi, row
                fmul dword ptr [edi + 0x3c]
                fld st(2)
                fmul dword ptr [edi + 0x38]
                mov eax,dword ptr [edi + 0x44]
                mov dword ptr direction_x,eax
                faddp st(1), st(0)
                fstp dword ptr along
                fmul dword ptr [edi + 0x44]
                fxch
                fmul dword ptr [edi + 0x40]
                faddp st(1), st(0)
                fstp dword ptr lateral
                fld dword ptr [edi + 0x40]
                fchs
            }
        } else {
            __asm {
                mov edi, row
                fmul st(0), st(1)
                fld st(2)
                fmul st(0), st(3)
                mov edx,0xbe7ffffd
                faddp st(1), st(0)
                fst dword ptr [ebp + 88]
                mov esi,dword ptr [ebp + 88]
                fld dword ptr [track_half_006ea44c]
                sub edx,esi
                shr edx,0x1
                fmul st(0), st(1)
                mov dword ptr [ebp + 88],edx
                fld dword ptr [ebp + 88]
                fmul dword ptr [ebp + 88]
                fmul st(0), st(1)
                fsubr dword ptr [track_three_halves_006ea494]
                fmul dword ptr [ebp + 88]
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
                fmul dword ptr [edi + 0x38]
                fld st(4)
                fmul dword ptr [edi + 0x3c]
                fsubp st(1), st(0)
                fld st(3)
                fmul dword ptr [edi + 0x3c]
                fld st(5)
                fmul dword ptr [edi + 0x38]
                faddp st(1), st(0)
                fpatan
                fmul dword ptr [edi + 0x48]
                fstp dword ptr along
                fxch
                fmul st(0), st(1)
                fsubr dword ptr [edi + 0x40]
                fmul dword ptr [edi + 0x10]
                fstp dword ptr lateral
                fmul dword ptr [edi + 0x10]
                fstp dword ptr [ebp + 88]
                fmul dword ptr [ebp + 88]
                fchs
                fstp dword ptr direction_x
                fmul dword ptr [ebp + 88]
            }
        }
        __asm {
            fstp dword ptr direction_y
            fld dword ptr along
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status, ax
        }
        bool inside;
        if (clamped) {
            if ((((status >> 8) ^ (status >> 10)) & 1u) != 0) {
                along = 0;
            } else {
                __asm {
                    mov edx, row
                    fld dword ptr along
                    fcomp dword ptr [edx + 0x14]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0)
                    along = server_packet_field<std::uint32_t>(row, 0x14);
            }
            inside = true;
        } else {
            inside = (status & 0x100u) == 0;
            if (inside) {
                __asm {
                    mov edi, row
                    fld dword ptr along
                    fcomp dword ptr [edi + 0x14]
                    fnstsw status
                }
                inside = (((status >> 8) ^ (status >> 14)) & 1u) != 0;
            }
        }
        bool rejected_boundary = false;
        auto* boundary = static_cast<std::uint8_t*>(nullptr);
        if (inside) {
            const auto boundary_limit = server_packet_field<std::int32_t>(row, 0x58);
            if (static_cast<std::int32_t>(boundary_index) >= boundary_limit)
                boundary_index = static_cast<std::uint32_t>(boundary_limit);
            boundary = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(row) +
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
            if (clamped) {
                --boundary_index;
                incoming[20] = boundary_index;
                for (;;) {
                    boundary -= 0x24;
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
                    if ((status & 0x100u) != 0) break;
                    --boundary_index;
                }
                incoming[20] = boundary_index;
            } else {
                std::uint32_t nonnegative;
                do {
                    boundary -= 0x24;
                    --boundary_index;
                    __asm {
                        push dword ptr [ebp + 64]
                        push dword ptr [ebp + 60]
                        push lateral
                        push along
                        mov ecx, boundary
                        call track_boundary_nonnegative_005195d0
                        mov nonnegative, eax
                    }
                } while ((nonnegative & 0xFFu) != 0);
                rejected_boundary = static_cast<std::int32_t>(boundary_index) <= 0 ||
                    static_cast<std::int32_t>(boundary_index) >= server_packet_field<std::int32_t>(row, 0x58);
            }
            if (!rejected_boundary) {
                const auto strip_limit = server_packet_field<std::int32_t>(row, 0x54);
                auto strip_index = incoming[21];
                if (static_cast<std::int32_t>(strip_index) >= strip_limit)
                    strip_index = static_cast<std::uint32_t>(strip_limit);
                if (!clamped) incoming[20] = boundary_index;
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
                    }
                    ++strip_index;
                    __asm {
                        mov ecx, strip
                        fadd dword ptr [ecx]
                        fcomp dword ptr lateral
                        fnstsw status
                    }
                }
                __asm {
                    mov ecx, strip
                    fld dword ptr along
                    fmul dword ptr [ecx - 0x44]
                    sub ecx, 0x48
                    mov strip, ecx
                }
                --strip_index;
                if (!clamped) incoming[21] = strip_index;
                __asm {
                    mov ecx, strip
                    fadd dword ptr [ecx]
                    fcomp dword ptr lateral
                    fnstsw status
                }
                const bool further_strip = (status & 0x4100u) == 0;
                while ((status & 0x4100u) == 0) {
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
                }
                if (!clamped && further_strip) incoming[21] = strip_index;
                void* height_output;
                void* surface_output;
                std::uint32_t final_strip, final_segment;
                if (!clamped) {
                    auto final_boundary = boundary_index;
                    __asm {
                        mov ecx, strip
                        fld dword ptr along
                        fmul dword ptr [ecx + 0xc]
                        mov edx,dword ptr [ebp + 16]
                        mov eax,ecx
                        mov dword ptr [ebp + 76],eax
                        fadd dword ptr [ecx + 0x8]
                        fdivr dword ptr [track_one_006e97d8]
                        fstp dword ptr [ebp + 84]
                        fld dword ptr along
                        fmul dword ptr [ecx + 0x4]
                        fadd dword ptr [ecx]
                        fsubr dword ptr lateral
                        fmul dword ptr [ebp + 84]
                        fstp dword ptr [ebp + 80]
                        fld dword ptr [ebp + 60]
                        fstp dword ptr [edx]
                        fld dword ptr [ebp + 64]
                        mov edx,dword ptr [ebp + 20]
                        fstp dword ptr [edx]
                        fld dword ptr along
                        fmul dword ptr [ecx + 0x30]
                        mov edx,dword ptr [ebp + 28]
                        fadd dword ptr [ecx + 0x34]
                        fmul dword ptr along
                        fadd dword ptr [ecx + 0x38]
                        fmul dword ptr along
                        fadd dword ptr [ecx + 0x3c]
                        fmul dword ptr [ebp + 80]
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
                        fstp dword ptr [edx]
                        mov height_output, ecx
                        mov surface_output, edx
                    }
                    if (server_packet_field<std::uint32_t>(row, 0x1C) != 0) {
                        select_linked_track_surface_0051413a(
                            &row, const_cast<std::uint32_t*>(&segment_index), const_cast<std::uint32_t*>(&along),
                            const_cast<std::uint32_t*>(incoming + 18), const_cast<std::uint32_t*>(incoming + 19),
                            const_cast<std::uint32_t*>(&lateral), const_cast<std::uint32_t*>(&direction_x),
                            const_cast<std::uint32_t*>(&direction_y), const_cast<std::uint32_t*>(incoming + 17),
                            const_cast<std::uint32_t*>(incoming + 21), &boundary,
                            const_cast<std::uint32_t*>(incoming + 20), height_output, surface_output,
                            incoming[13], incoming[14], incoming[15]);
                        final_boundary = incoming[20];
                        strip = reinterpret_cast<std::uint8_t*>(incoming[17]);
                    }
                    __asm {
                        mov eax, strip
                        mov edi, row
                        fld dword ptr along
                        fmul dword ptr [eax + 0x30]
                        cmp dword ptr [edi],0x1
                        fadd dword ptr [eax + 0x34]
                        fmul dword ptr along
                        fadd dword ptr [eax + 0x38]
                        fmul dword ptr along
                        fadd dword ptr [eax + 0x3c]
                        fmul dword ptr [ebp + 84]
                        fchs
                    }
                    if (server_packet_field<std::uint32_t>(row, 0) == 1) {
                        __asm {
                            mov edi, row
                            fld dword ptr [edi + 0xc]
                        }
                    } else {
                        __asm {
                            mov edi, row
                            fld dword ptr [edi + 0x44]
                            fsub dword ptr lateral
                            fmul dword ptr [edi + 0x50]
                            fdivr dword ptr [track_one_006e97d8]
                        }
                    }
                    __asm {
                        mov eax, strip
                        fld dword ptr along
                        fmul dword ptr [eax + 0x40]
                        mov ebx,dword ptr [ebp + 32]
                        mov esi,dword ptr [ebp + 36]
                        mov ecx,0xbe7ffffd
                        fadd dword ptr [eax + 0x44]
                        fmul dword ptr along
                        fadd dword ptr [eax + 0x38]
                        fmul dword ptr [ebp + 80]
                        fld dword ptr along
                        fmul dword ptr [eax + 0x28]
                        fadd dword ptr [eax + 0x2c]
                        fmul dword ptr along
                        fadd dword ptr [eax + 0x20]
                        faddp st(1), st(0)
                        fld dword ptr [ebp + 80]
                        fmul dword ptr [eax + 0xc]
                        fadd dword ptr [eax + 0x4]
                        fmul st(0), st(3)
                        faddp st(1), st(0)
                        fmulp st(1), st(0)
                        fchs
                        fld dword ptr direction_x
                        fmul st(0), st(1)
                        fld st(2)
                        fmul dword ptr direction_y
                        fsubp st(1), st(0)
                        fstp dword ptr [ebx]
                        fxch
                        fmul dword ptr direction_x
                        fxch
                        fmul dword ptr direction_y
                        faddp st(1), st(0)
                        fld st(0)
                        fstp dword ptr [esi]
                        fld dword ptr [ebx]
                        fld st(0)
                        fmul st(0), st(1)
                        fld st(2)
                        fmul st(0), st(3)
                        faddp st(1), st(0)
                        fadd dword ptr [track_one_006e97d8]
                        fstp dword ptr [ebp + 64]
                        mov eax,dword ptr [ebp + 64]
                        fstp st(0)
                        fstp st(0)
                        fld dword ptr [ebp + 64]
                        fmul dword ptr [track_half_006ea44c]
                        sub ecx,eax
                        shr ecx,0x1
                        mov dword ptr [ebp + 60],ecx
                        fld dword ptr [ebp + 60]
                        fmul dword ptr [ebp + 60]
                        fmul st(0), st(1)
                        fsubr dword ptr [track_three_halves_006ea494]
                        fmul dword ptr [ebp + 60]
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
                        mov edi, row
                        mov eax, surface_output
                        mov eax,dword ptr [ebp + 28]
                        mov ecx,dword ptr along
                        lea edx,[ebp + 60]
                        fstp dword ptr [ebp + 64]
                        push edx
                        mov edx,dword ptr lateral
                        fstp st(0)
                        fld dword ptr along
                        fmul dword ptr [edi + 0x8]
                        push eax
                        push ecx
                        mov ecx,dword ptr boundary
                        push edx
                        fadd dword ptr [edi + 0x4]
                        mov edx,dword ptr [ecx]
                        fstp dword ptr [ebp + 60]
                        mov eax,dword ptr [ebp + 60]
                        push eax
                        push edx
                        push edi
                        call adjust_track_surface_00513eaa
                        fld dword ptr [ebp + 64]
                        fmul dword ptr [ebx]
                        mov eax,dword ptr [ebp + 40]
                        mov ecx,dword ptr [ebp + 52]
                        mov edx,dword ptr [ebp + 56]
                        fstp dword ptr [ebx]
                        fld dword ptr [ebp + 64]
                        fmul dword ptr [esi]
                        fstp dword ptr [esi]
                        fld dword ptr [ebp + 64]
                        fstp dword ptr [eax]
                        mov eax,dword ptr boundary
                        fild dword ptr [eax]
                        fstp dword ptr [ecx]
                        fild dword ptr [eax + 0x4]
                        mov eax,dword ptr [ebp + 44]
                        mov ecx,dword ptr [ebp + 48]
                        fstp dword ptr [edx]
                        fld dword ptr direction_x
                        mov edx,dword ptr [ebp + 60]
                        fstp dword ptr [eax]
                        fld dword ptr direction_y
                        push edx
                        fstp dword ptr [ecx]
                        call track_position_wrap_0051700a
                        mov eax,dword ptr [ebp + 8]
                        mov edi,dword ptr [ebp + 92]
                        mov final_strip, edi
                        mov edx,dword ptr segment_index
                        mov final_segment, edx
                        mov ecx,dword ptr [ebp + 12]
                        fstp dword ptr [eax]
                        fld dword ptr lateral
                        add esp, 0x20
                        fstp dword ptr [ecx]
                    }
                    return ((final_boundary << 8 | final_strip) << 16) | final_segment | 0x8000u;
                }
                final_strip = strip_index;
                __asm {
                    mov ecx, strip
                    mov edx, row
                    fld dword ptr along
                    fmul dword ptr [ecx + 0xc]
                    mov eax,dword ptr [ebp + 16]
                    fadd dword ptr [ecx + 0x8]
                    fdivr dword ptr [track_one_006e97d8]
                    fld dword ptr along
                    fmul dword ptr [ecx + 0x4]
                    fadd dword ptr [ecx]
                    fsubr dword ptr lateral
                    fmul st(0), st(1)
                    fstp dword ptr [ebp + 80]
                    fld dword ptr [ebp + 60]
                    fstp dword ptr [eax]
                    fld dword ptr [ebp + 64]
                    mov eax,dword ptr [ebp + 20]
                    fstp dword ptr [eax]
                    fld dword ptr along
                    fmul dword ptr [ecx + 0x18]
                    mov eax,dword ptr [ebp + 24]
                    fadd dword ptr [ecx + 0x1c]
                    fmul dword ptr along
                    fadd dword ptr [ecx + 0x20]
                    fmul dword ptr along
                    fadd dword ptr [ecx + 0x24]
                    fld dword ptr along
                    fmul dword ptr [ecx + 0x30]
                    fadd dword ptr [ecx + 0x34]
                    fmul dword ptr along
                    fadd dword ptr [ecx + 0x38]
                    fmul dword ptr along
                    fadd dword ptr [ecx + 0x3c]
                    fmul dword ptr [ebp + 80]
                    faddp st(1), st(0)
                    fld st(0)
                    fstp dword ptr [eax]
                    mov eax,dword ptr [ebp + 28]
                    fstp dword ptr [eax]
                    mov surface_output, eax
                    fld dword ptr along
                    fmul dword ptr [ecx + 0x30]
                    cmp dword ptr [edx],0x1
                    fadd dword ptr [ecx + 0x34]
                    fmul dword ptr along
                    fadd dword ptr [ecx + 0x38]
                    fmul dword ptr along
                    fadd dword ptr [ecx + 0x3c]
                    fmulp st(1), st(0)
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
                __asm {
                    mov ecx, strip
                    mov eax, surface_output
                    fld dword ptr along
                    fmul dword ptr [ecx + 0x40]
                    mov edi,dword ptr [ebp + 32]
                    mov ebx,dword ptr [ebp + 36]
                    fadd dword ptr [ecx + 0x44]
                    fmul dword ptr along
                    fadd dword ptr [ecx + 0x38]
                    fmul dword ptr [ebp + 80]
                    fld dword ptr along
                    fmul dword ptr [ecx + 0x28]
                    fadd dword ptr [ecx + 0x2c]
                    fmul dword ptr along
                    fadd dword ptr [ecx + 0x20]
                    faddp st(1), st(0)
                    fld dword ptr [ebp + 80]
                    fmul dword ptr [ecx + 0xc]
                    fadd dword ptr [ecx + 0x4]
                    mov ecx,0xbe7ffffd
                    fmul st(0), st(3)
                    faddp st(1), st(0)
                    fmulp st(1), st(0)
                    fchs
                    fld dword ptr direction_x
                    fmul st(0), st(1)
                    fld st(2)
                    fmul dword ptr direction_y
                    fsubp st(1), st(0)
                    fstp dword ptr [edi]
                    fxch
                    fmul dword ptr direction_x
                    fxch
                    fmul dword ptr direction_y
                    faddp st(1), st(0)
                    fld st(0)
                    fstp dword ptr [ebx]
                    fld dword ptr [edi]
                    fld st(1)
                    fmul st(0), st(2)
                    fld st(1)
                    fmul st(0), st(2)
                    faddp st(1), st(0)
                    fadd dword ptr [track_one_006e97d8]
                    fstp dword ptr [ebp + 64]
                    sub ecx,dword ptr [ebp + 64]
                    fstp st(0)
                    fstp st(0)
                    fld dword ptr [ebp + 64]
                    fmul dword ptr [track_half_006ea44c]
                    shr ecx,0x1
                    mov dword ptr [ebp + 60],ecx
                    fld dword ptr [ebp + 60]
                    fmul dword ptr [ebp + 60]
                    fmul st(0), st(1)
                    fsubr dword ptr [track_three_halves_006ea494]
                    fmul dword ptr [ebp + 60]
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
                    fstp dword ptr [ebp + 64]
                    mov edx, row
                    mov eax, surface_output
                    mov esi, boundary
                    lea ecx,[ebp + 60]
                    fstp st(0)
                    fld dword ptr along
                    fmul dword ptr [edx + 0x8]
                    push ecx
                    mov ecx,dword ptr lateral
                    push eax
                    mov eax,dword ptr along
                    fadd dword ptr [edx + 0x4]
                    push eax
                    push ecx
                    mov ecx,dword ptr [esi]
                    fstp dword ptr [ebp + 60]
                    mov eax,dword ptr [ebp + 60]
                    push eax
                    push ecx
                    push edx
                    call adjust_track_surface_00513eaa
                    fld dword ptr [ebp + 64]
                    fmul dword ptr [edi]
                    mov edx,dword ptr [ebp + 40]
                    mov eax,dword ptr [ebp + 52]
                    mov ecx,dword ptr [ebp + 56]
                    fstp dword ptr [edi]
                    fld dword ptr [ebp + 64]
                    fmul dword ptr [ebx]
                    fstp dword ptr [ebx]
                    fld dword ptr [ebp + 64]
                    fstp dword ptr [edx]
                    fild dword ptr [esi]
                    mov edx,dword ptr [ebp + 44]
                    fstp dword ptr [eax]
                    fild dword ptr [esi + 0x4]
                    mov eax,dword ptr [ebp + 48]
                    fstp dword ptr [ecx]
                    fld dword ptr direction_x
                    mov ecx,dword ptr [ebp + 60]
                    fstp dword ptr [edx]
                    fld dword ptr direction_y
                    push ecx
                    fstp dword ptr [eax]
                    call track_position_wrap_0051700a
                    mov edx,dword ptr [ebp + 8]
                    mov eax,dword ptr [ebp + 12]
                    mov ecx,dword ptr [ebp + 84]
                    mov final_segment, ecx
                    add esp,0x20
                    fstp dword ptr [edx]
                    fld dword ptr lateral
                    fstp dword ptr [eax]
                }
                return ((incoming[20] << 8 | final_strip) << 16) | final_segment;
            }
        }
        if (rejected_boundary) {
            absolute = lateral & 0x7FFFFFFFu;
            __asm {
                fld dword ptr absolute
                fcomp dword ptr [ebp + 80]
                fnstsw status
            }
            if ((((status >> 8) ^ (status >> 10)) & 1u) != 0) {
                incoming[18] = absolute;
                incoming[19] = segment_index;
            }
        } else {
            __asm {
                fld dword ptr along
                fcomp dword ptr [track_zero_006ea454]
                fnstsw status
            }
            if ((((status >> 8) ^ (status >> 10)) & 1u) != 0) {
                saved_lateral = lateral;
                absolute3 = saved_lateral & 0x7FFFFFFFu;
                __asm {
                    mov edi, row
                    fld dword ptr absolute3
                    fld dword ptr along
                    fmul dword ptr [edi + 8]
                    fsubp st(1), st(0)
                }
            } else {
                saved_lateral2 = lateral;
                absolute4 = saved_lateral2 & 0x7FFFFFFFu;
                __asm {
                    mov edi, row
                    fld dword ptr along
                    fsub dword ptr [track_one_006e97d8]
                    fmul dword ptr [edi + 8]
                    fadd dword ptr absolute4
                }
            }
            __asm {
                fcom dword ptr [ebp + 80]
                fnstsw status
            }
            if ((((status >> 8) ^ (status >> 10)) & 1u) != 0) {
                __asm fstp dword ptr [ebp + 80]
                incoming[19] = segment_index;
            } else {
                __asm fstp st(0)
            }
        }
        segment_index += incoming[17];
        count = *reinterpret_cast<volatile std::int32_t*>(&track_segment_count_00bad920);
        if (static_cast<std::int32_t>(segment_index) < 0) segment_index += static_cast<std::uint32_t>(count);
        if (static_cast<std::int32_t>(segment_index) >= count) segment_index -= static_cast<std::uint32_t>(count);
        if (segment_index == incoming[16]) {
            incoming[20] = boundary_index;
            segment_index = incoming[19];
            clamped = true;
        }
    }
}
}
