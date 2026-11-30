#include "game_server_track_response.h"
#include "game_server_track_step.h"
#include "crt_curve_math.h"
#include "../network/discovery_configuration.h"

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using network::discovery_minimum_interval_006e9804;
extern const std::uint8_t track_child_forward_scale_006f410c[];
extern const std::uint8_t controller_step_constant_006e9830[];

// NR2003.exe 00533830, 1636 bytes. The incoming word and ten contiguous scratch words retain their native aliases.
void __cdecl prepare_track_response_00533830(void* input) {
    auto* volatile captured = static_cast<std::uint8_t*>(input);
    struct Scratch {
        std::uint32_t blend, positive_step, second, speed_first, first;
        std::uint32_t speed_third, speed_second, sample, position, temporary;
    };
    volatile Scratch scratch;
    std::uint16_t status;
    std::uint32_t row;
    __asm {
        mov esi, captured
        fld dword ptr [esi + 01872h]
        fmul dword ptr [track_child_forward_scale_006f410c]
        fadd dword ptr [esi + 0186ah]
        push ecx
        fstp dword ptr [esp]
        call track_position_wrap_0051700a
        fld dword ptr [track_response_row_scale_00bdaf68]
        fmul st(0), st(1)
        add esp, 4
        fstp input
        fstp st(0)
        fld input
        fistp scratch.sample
        mov ecx, dword ptr [esi + 013b3h]
        mov ebx, scratch.sample
        mov row, ebx
        lea edx, scratch.second
        mov eax, dword ptr [ecx]
        push edx
        lea edx, scratch.first
        push edx
        push ebx
        push esi
        call dword ptr [eax + 048h]
        mov ecx, dword ptr [esi + 013b3h]
        push ebx
        push esi
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 040h]
        fstp input
    }
    *reinterpret_cast<volatile std::uint32_t*>(track_response_lower_00bdaf64) = 0xFFFFFFB0u;
    *reinterpret_cast<volatile std::uint32_t*>(track_response_upper_00bdb214) = 0x4F;
    std::int32_t center;
    __asm {
        mov esi, captured
        mov ecx, dword ptr [esi + 013b3h]
        push esi
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04ch]
        mov ecx, dword ptr [esi + 0186eh]
        mov eax, dword ptr [eax + 0ch]
        push ecx
        lea edx, [ecx * 8]
        sub edx, ecx
        fld dword ptr [eax + edx * 4 + 014h]
        fsubr dword ptr [esi + 01886h]
        fstp dword ptr [esp]
        call track_response_index_005337e0
        fld input
        fmul scratch.second
        mov center, eax
        fstp dword ptr [esp]
        call track_response_index_005337e0
        add esp, 4
    }
    std::int32_t lower;
    __asm mov lower, eax
    *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64) = lower;
    if (lower >= center) *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64) = center;
    __asm {
        fld input
        fmul scratch.first
        push ecx
        fstp dword ptr [esp]
        call track_response_index_005337e0
        add esp, 4
    }
    std::int32_t upper;
    __asm mov upper, eax
    *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214) = upper;
    if (upper <= center) *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214) = center;
    __asm {
        mov esi, captured
        fld dword ptr [track_response_time_006f525c]
        fmul dword ptr [esi + 01872h]
        fst input
        fcomp dword ptr [track_response_minimum_006f5244]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            mov ecx, dword ptr [track_response_minimum_006f5244]
            mov input, ecx
        }
    }
    __asm {
        mov esi, captured
        fld input
        fadd dword ptr [esi + 0186ah]
        push ecx
        fstp dword ptr [esp]
        call track_position_wrap_0051700a
        add esp, 4
        mov ecx, dword ptr [esi + 013b3h]
        fstp scratch.sample
        lea eax, scratch.speed_third
        mov edx, dword ptr [ecx]
        push eax
        lea eax, scratch.speed_second
        push eax
        lea eax, scratch.speed_first
        push eax
        mov eax, scratch.sample
        push eax
        push esi
        call dword ptr [edx + 014h]
        fld dword ptr [track_one_006e97d8]
        fdiv dword ptr [track_response_time_006f525c]
        fld input
        fdiv scratch.speed_first
        fsub dword ptr [esi + 01872h]
        fmul st(0), st(1)
        fmul dword ptr [discovery_minimum_interval_006e9804]
        fstp scratch.positive_step
        fld input
        fdiv scratch.speed_second
        fsub dword ptr [esi + 01872h]
        fmul st(0), st(1)
        fmul dword ptr [discovery_minimum_interval_006e9804]
        fstp scratch.sample
        fld input
        fdiv scratch.speed_third
        fsub dword ptr [esi + 01872h]
        fmulp st(1), st(0)
        fmul dword ptr [discovery_minimum_interval_006e9804]
        fst input
        fld scratch.sample
        fsub dword ptr [track_curve_limit_bias_006f5198]
        fstp dword ptr [track_response_speed_limit_00bdb224]
        fld scratch.positive_step
        fcomp dword ptr [track_response_speed_limit_00bdb224]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov ecx, dword ptr [track_response_speed_limit_00bdb224]
            mov scratch.positive_step, ecx
        }
    }
    __asm {
        fcomp dword ptr [track_response_speed_limit_00bdb224]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov edx, dword ptr [track_response_speed_limit_00bdb224]
            mov input, edx
        }
    }
    __asm {
        mov esi, captured
        mov ecx, dword ptr [esi + 013b3h]
        push esi
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 034h]
        fadd st(0), st(0)
        fst scratch.blend
        fcomp dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) scratch.blend = 0x3F800000;
    else {
        __asm {
            fld scratch.blend
            fcomp dword ptr [track_zero_006ea454]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) scratch.blend = 0;
    }
    std::uint32_t lower_start;
    __asm {
        mov esi, captured
        mov ecx, dword ptr [esi + 013b3h]
        mov edx, dword ptr [esi + 0186ah]
        push esi
        mov scratch.position, edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04ch]
        fld scratch.position
        fmul dword ptr [track_response_row_scale_00bdaf68]
        fstp scratch.position
        fld scratch.position
        fistp scratch.temporary
        mov ecx, scratch.temporary
        mov edx, dword ptr [eax + 018h]
        shl ecx, 6
        fld dword ptr [ecx + edx + 02ch]
        fmul scratch.blend
        fld dword ptr [coefficient_records_0074aa70 + ai_drafting_distance_offset]
        fmul dword ptr [track_pair_three_006ea448]
        fld dword ptr [track_one_006e97d8]
        fsub scratch.blend
        fmulp st(1), st(0)
        faddp st(1), st(0)
        fstp dword ptr [esi + 01be6h]
        mov edx, dword ptr [track_response_lower_00bdaf64]
        mov lower_start, edx
        fld input
        fsub scratch.sample
        mov eax, edx
        neg eax
        mov input, eax
        fidiv input
        fstp input
        fld scratch.positive_step
        fsub scratch.sample
        fidiv dword ptr [track_response_upper_00bdb214]
        fstp scratch.positive_step
        fld dword ptr [esi + 01962h]
        fld dword ptr [esi + 01b79h]
        fst scratch.temporary
        fcomp
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm { fstp st(0) }
        __asm fld scratch.temporary
    }
    __asm fld scratch.sample
    std::uint32_t cursor = 0;
    if (static_cast<std::int32_t>(lower_start) <= 0) {
        do {
            __asm { fcom }
            __asm fnstsw status
            if (((status ^ (status >> 2)) & 0x100u) != 0) { __asm fld st(0) }
            else { __asm fld st(1) }
            __asm {
                mov edx, dword ptr [track_response_samples_0074bf4c]
                mov ecx, cursor
                dec ecx
                mov cursor, ecx
                fstp dword ptr [edx + ecx * 4 + 4]
                mov eax, dword ptr [track_response_lower_00bdaf64]
                mov lower_start, eax
                fadd input
            }
        } while (static_cast<std::int32_t>(cursor) >= static_cast<std::int32_t>(lower_start));
    }
    upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
    cursor = 1;
    __asm {
        fstp st(0)
        fld scratch.sample
        fadd scratch.positive_step
    }
    if (upper >= 1) {
        do {
            __asm { fcom }
            __asm fnstsw status
            if (((status ^ (status >> 2)) & 0x100u) != 0) { __asm fld st(0) }
            else { __asm fld st(1) }
            __asm {
                mov eax, dword ptr [track_response_samples_0074bf4c]
                mov ecx, cursor
                inc ecx
                mov cursor, ecx
                fstp dword ptr [eax + ecx * 4 - 4]
                mov eax, dword ptr [track_response_upper_00bdb214]
                mov upper, eax
                fadd scratch.positive_step
            }
        } while (static_cast<std::int32_t>(cursor) <= upper);
    }
    __asm fstp st(0)
    std::uint32_t response_offset = 0;
    std::uint8_t alternate;
    __asm {
        mov esi, captured
        push esi
        fstp st(0)
        call track_model_alternate_00535410
        add esp, 4
        mov alternate, al
    }
    if (!alternate) {
        __asm {
            mov esi, captured
            mov eax, dword ptr [esi + 01b99h]
            mov ecx, dword ptr [esi + 013b3h]
            push eax
            mov eax, dword ptr [esi + 01b95h]
            mov edx, dword ptr [ecx]
            push eax
            mov eax, dword ptr [esi + 0186eh]
            push eax
            push esi
            call dword ptr [edx + 018h]
            mov ecx, dword ptr [esi + 013b3h]
            mov edi, dword ptr [esi + 0186eh]
            fstp input
            mov edx, dword ptr [ecx]
            push esi
            call dword ptr [edx + 04ch]
            mov edx, dword ptr [eax + 0ch]
            lea ecx, [edi * 8]
            sub ecx, edi
            push ecx
            fld dword ptr [edx + ecx * 4 + 014h]
            fld input
            fadd st(0), st(1)
            fmul dword ptr [track_half_006ea44c]
            fld dword ptr [esi + 01886h]
            fsub st(0), st(1)
            fmul dword ptr [controller_step_constant_006efb28]
            fadd st(0), st(1)
            fsub st(0), st(2)
            fstp dword ptr [esp]
            fstp st(0)
            fstp st(0)
            call track_response_index_005337e0
            add esp, 4
            mov response_offset, eax
        }
    }
    __asm {
        mov esi, captured
        fld dword ptr [esi + 01972h]
        fadd dword ptr [track_response_power_bias_006f52d8]
        mov ecx, dword ptr [esi + 013b3h]
        push esi
        fmul dword ptr [track_response_index_scale_006f5258]
        mov eax, dword ptr [ecx]
        fdivr dword ptr [model_prepare_numerator_006e9818]
        fstp input
        call dword ptr [eax + 04ch]
        mov edx, dword ptr [eax + 0ch]
        mov ebx, row
        lea ecx, [ebx * 8]
        sub ecx, ebx
        push esi
        fld dword ptr [edx + ecx * 4 + 010h]
        mov ecx, dword ptr [esi + 013b3h]
        fmul dword ptr [esi + 01872h]
        mov eax, dword ptr [ecx]
        fmul dword ptr [esi + 01872h]
        fstp scratch.sample
        call dword ptr [eax + 04ch]
        mov edx, dword ptr [eax]
        push ebx
        push esi
        mov ecx, eax
        call dword ptr [edx + 01ch]
        fsubr dword ptr [esi + 0188ah]
        fstp scratch.positive_step
        fld scratch.sample
        fcomp dword ptr [track_zero_006ea454]
        fld qword ptr [controller_step_constant_006e9830]
        fld scratch.positive_step
        fmul dword ptr [track_response_power_first_006f52d4]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            call crt_x87_pow_006c5c40
            fmul input
            fmul dword ptr [track_response_power_scale_006ea620]
            fstp dword ptr [track_response_positive_00bdb208]
            fld qword ptr [controller_step_constant_006e9830]
            fld scratch.positive_step
            fmul dword ptr [track_response_power_second_006f52d0]
            call crt_x87_pow_006c5c40
            fmul input
            fmul dword ptr [track_response_power_scale_006ea620]
            fld scratch.sample
            fmul dword ptr [track_response_limit_scale_006f49ac]
            fadd dword ptr [track_one_006e97d8]
            fdivp st(1), st(0)
            fstp dword ptr [track_response_negative_00bdb20c]
            fld scratch.sample
            fmul dword ptr [track_response_positive_scale_006f52cc]
        }
    } else {
        __asm {
            call crt_x87_pow_006c5c40
            fmul input
            fmul dword ptr [track_response_power_scale_006ea620]
            fld scratch.sample
            fmul dword ptr [track_response_limit_scale_006f49ac]
            fsubr dword ptr [track_one_006e97d8]
            fdivp st(1), st(0)
            fstp dword ptr [track_response_positive_00bdb208]
            fld qword ptr [controller_step_constant_006e9830]
            fld scratch.positive_step
            fmul dword ptr [track_response_power_second_006f52d0]
            call crt_x87_pow_006c5c40
            fmul input
            fmul dword ptr [track_response_power_scale_006ea620]
            fstp dword ptr [track_response_negative_00bdb20c]
            fld scratch.sample
            fmul dword ptr [track_response_negative_scale_006f52c8]
        }
    }
    __asm {
        fsub dword ptr [track_response_step_bias_006f52c4]
        fmul input
        fstp input
        fld input
    }
    if (static_cast<std::int32_t>(response_offset) < 0) {
        cursor = response_offset - 1u;
        lower = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
        if (static_cast<std::int32_t>(cursor) >= lower) {
            do {
                __asm {
                    mov ecx, dword ptr [track_response_samples_0074bf4c]
                    mov eax, cursor
                    dec eax
                    mov cursor, eax
                    fld st(0)
                    fadd dword ptr [ecx + eax * 4 + 4]
                    fstp dword ptr [ecx + eax * 4 + 4]
                    mov ecx, dword ptr [track_response_lower_00bdaf64]
                    mov lower, ecx
                    fadd input
                }
            } while (static_cast<std::int32_t>(cursor) >= lower);
        }
        cursor = response_offset + 1u;
        __asm { fstp st(0) }
        __asm fld input
        if (static_cast<std::int32_t>(cursor) <= 0) {
            do {
                __asm {
                    mov ecx, dword ptr [track_response_samples_0074bf4c]
                    mov eax, cursor
                    inc eax
                    mov cursor, eax
                    fld st(0)
                    fadd dword ptr [ecx + eax * 4 - 4]
                    fstp dword ptr [ecx + eax * 4 - 4]
                    fadd input
                }
            } while (static_cast<std::int32_t>(cursor) <= 0);
        }
        if (static_cast<std::int32_t>(cursor) <= *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214)) {
            do {
                __asm {
                    mov ecx, dword ptr [track_response_samples_0074bf4c]
                    mov eax, cursor
                    inc eax
                    mov cursor, eax
                    fld st(0)
                    fadd dword ptr [ecx + eax * 4 - 4]
                    fstp dword ptr [ecx + eax * 4 - 4]
                    mov ecx, dword ptr [track_response_upper_00bdb214]
                    mov upper, ecx
                    fadd input
                }
            } while (static_cast<std::int32_t>(cursor) <= upper);
        }
    } else {
        cursor = response_offset + 1u;
        upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
        if (static_cast<std::int32_t>(cursor) <= upper) {
            do {
                __asm {
                    mov ecx, dword ptr [track_response_samples_0074bf4c]
                    mov eax, cursor
                    inc eax
                    mov cursor, eax
                    fld st(0)
                    fadd dword ptr [ecx + eax * 4 - 4]
                    fstp dword ptr [ecx + eax * 4 - 4]
                    mov ecx, dword ptr [track_response_upper_00bdb214]
                    mov upper, ecx
                    fadd input
                }
            } while (static_cast<std::int32_t>(cursor) <= upper);
        }
        cursor = response_offset - 1u;
        __asm { fstp st(0) }
        __asm fld input
        if (static_cast<std::int32_t>(cursor) >= 0) {
            do {
                __asm {
                    mov ecx, dword ptr [track_response_samples_0074bf4c]
                    mov eax, cursor
                    dec eax
                    mov cursor, eax
                    fld st(0)
                    fadd dword ptr [ecx + eax * 4 + 4]
                    fstp dword ptr [ecx + eax * 4 + 4]
                    fadd input
                }
            } while (static_cast<std::int32_t>(cursor) >= 0);
        }
        if (static_cast<std::int32_t>(cursor) >= *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64)) {
            do {
                __asm {
                    mov ecx, dword ptr [track_response_samples_0074bf4c]
                    mov eax, cursor
                    dec eax
                    mov cursor, eax
                    fld st(0)
                    fadd dword ptr [ecx + eax * 4 + 4]
                    fstp dword ptr [ecx + eax * 4 + 4]
                    mov ecx, dword ptr [track_response_lower_00bdaf64]
                    mov lower, ecx
                    fadd input
                }
            } while (static_cast<std::int32_t>(cursor) >= lower);
        }
    }
    cursor = *reinterpret_cast<volatile std::uint32_t*>(track_response_lower_00bdaf64);
    upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
    __asm fstp st(0)
    if (static_cast<std::int32_t>(cursor) <= upper) {
        do {
            __asm {
                mov ecx, dword ptr [track_response_marks_0074bf50]
                mov eax, cursor
                inc eax
                mov cursor, eax
                mov dword ptr [ecx + eax * 4 - 4], 0
                mov edx, dword ptr [track_response_limits_0074bf54]
                fld dword ptr [track_response_cell_limit_006f5254]
                fstp dword ptr [edx + eax * 4 - 4]
            }
        } while (static_cast<std::int32_t>(cursor) <= *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214));
    }
}
}
