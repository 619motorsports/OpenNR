#include "game_server_track_response.h"

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;

// NR2003.exe 00534050, 1498 bytes. Byte flags retain their incoming-word aliases.
void __cdecl apply_track_response_00534050(void* volatile input, std::uint32_t first,
    std::uint32_t second, std::uint32_t left, std::uint32_t right) {
    struct Scratch {
        std::uint32_t flags, upper, step, anchor, positive_barrier;
        std::uint32_t negative_best, lower, positive_best, center, negative_barrier;
    };
    volatile Scratch scratch;
    std::uint16_t status;
    std::uint32_t center, lower, upper;
    __asm {
        mov esi, input
        push esi
        mov ecx, dword ptr [esi + 013b3h]
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04ch]
        mov ecx, dword ptr [esi + 0186eh]
        mov eax, dword ptr [eax + 0ch]
        push ecx
        lea edx, [ecx * 8]
        sub edx, ecx
        fld dword ptr [eax + edx * 4 + 014h]
        fsubr dword ptr [esi + 01886h]
        fstp dword ptr [esp]
        call track_response_index_005337e0
        mov center, eax
        mov ecx, first
        push ecx
        call track_response_index_005337e0
        mov lower, eax
        mov edx, second
        push edx
        call track_response_index_005337e0
        mov upper, eax
        add esp, 0ch
    }
    scratch.center = center;
    scratch.lower = lower;
    scratch.upper = upper;
    if (static_cast<std::int32_t>(lower) > static_cast<std::int32_t>(upper)) {
        upper = static_cast<std::int32_t>(upper + lower) / 2;
        lower = upper;
        scratch.upper = upper;
        scratch.lower = lower;
    }
    if (static_cast<std::int32_t>(center) < static_cast<std::int32_t>(lower)) {
        center = lower;
        scratch.center = center;
    }
    if (static_cast<std::int32_t>(center) > static_cast<std::int32_t>(upper)) {
        center = upper;
        scratch.center = center;
    }
    std::uint32_t samples;
    __asm {
        mov edx, dword ptr [track_response_samples_0074bf4c]
        mov samples, edx
        mov esi, center
        mov dword ptr [track_response_selected_00bdaf6c], esi
        fld dword ptr [edx + esi * 4]
        fst second
        fstp scratch.anchor
        fld dword ptr [track_response_baseline_006ee5e0]
        fld dword ptr [track_response_baseline_006ee5e0]
        fld dword ptr [track_zero_006ea454]
        fld dword ptr [track_zero_006ea454]
        mov ecx, second
        mov first, ecx
    }
    scratch.positive_best = center;
    scratch.negative_best = center;
    scratch.negative_barrier = lower;
    scratch.positive_barrier = upper;
    scratch.step = 0;
    std::uint32_t barrier = lower;
    std::uint32_t cursor = center - 1u;
    const std::uint32_t negative_start = cursor;
    if (static_cast<std::int32_t>(cursor) >= static_cast<std::int32_t>(lower)) {
        do {
            if (barrier == lower) {
                __asm {
                    mov eax, dword ptr [track_response_limits_0074bf54]
                    mov ecx, cursor
                    fld dword ptr [eax + ecx * 4]
                    fcomp st(3)
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0 &&
                    static_cast<std::int32_t>(cursor) < static_cast<std::int32_t>(negative_start)) {
                    barrier = cursor;
                    scratch.step = 0xBAC63BB9;
                }
            }
            __asm {
                mov edx, samples
                mov ecx, cursor
                fld dword ptr [edx + ecx * 4]
                fcomp first
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm {
                    mov edx, samples
                    mov ecx, cursor
                    fld dword ptr [edx + ecx * 4]
                    fstp first
                    fld second
                    fsub dword ptr [model_prepare_numerator_006e9818]
                    fcomp first
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm {
                        fstp st(0)
                        fld first
                        fsub second
                        fmul dword ptr [track_half_006ea44c]
                    }
                }
            }
            __asm {
                mov edx, samples
                mov ecx, cursor
                fxch
                fadd scratch.step
                fxch
                fld st(0)
                fadd dword ptr [edx + ecx * 4]
                fadd st(0), st(2)
                fcomp second
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    mov edx, samples
                    mov ecx, cursor
                    fld dword ptr [edx + ecx * 4]
                    mov dword ptr [track_response_selected_00bdaf6c], ecx
                    mov scratch.negative_best, ecx
                    fstp second
                }
            }
            if (static_cast<std::int32_t>(barrier) < static_cast<std::int32_t>(cursor)) {
                std::uint32_t mark;
                __asm {
                    mov eax, dword ptr [track_response_marks_0074bf50]
                    mov ecx, cursor
                    mov eax, dword ptr [eax + ecx * 4]
                    mov mark, eax
                }
                if (!mark) {
                    __asm {
                        mov edx, input
                        mov byte ptr [edx + 016b7h], 0
                        mov edx, dword ptr [track_response_samples_0074bf4c]
                        mov samples, edx
                    }
                }
            }
            __asm fld dword ptr [track_response_negative_00bdb20c]
            --cursor;
            __asm { faddp st(3), st(0) }
        } while (static_cast<std::int32_t>(cursor) >= static_cast<std::int32_t>(lower));
        scratch.negative_barrier = barrier;
    }
    __asm {
        mov eax, scratch.anchor
        fstp st(0)
        fstp st(0)
        fstp st(0)
        fld dword ptr [track_zero_006ea454]
        fld dword ptr [track_zero_006ea454]
        mov first, eax
    }
    scratch.step = 0;
    cursor = center + 1u;
    const std::uint32_t positive_start = cursor;
    if (static_cast<std::int32_t>(cursor) <= static_cast<std::int32_t>(scratch.upper)) {
        do {
            if (scratch.positive_barrier == scratch.upper) {
                __asm {
                    mov eax, dword ptr [track_response_limits_0074bf54]
                    mov ecx, cursor
                    fld dword ptr [eax + ecx * 4]
                    fcomp st(3)
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0 &&
                    static_cast<std::int32_t>(cursor) > static_cast<std::int32_t>(positive_start)) {
                    scratch.positive_barrier = cursor;
                    scratch.step = 0xBAC63BB9;
                }
            }
            __asm {
                mov edx, samples
                mov ecx, cursor
                fld dword ptr [edx + ecx * 4]
                fcomp first
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm {
                    mov edx, samples
                    mov ecx, cursor
                    fld dword ptr [edx + ecx * 4]
                    fstp first
                    fld scratch.anchor
                    fsub dword ptr [model_prepare_numerator_006e9818]
                    fcomp first
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm {
                        fstp st(0)
                        fld first
                        fsub scratch.anchor
                        fmul dword ptr [track_half_006ea44c]
                    }
                }
            }
            __asm {
                mov edx, samples
                mov ecx, cursor
                fxch
                fadd scratch.step
                fxch
                fld st(0)
                fadd dword ptr [edx + ecx * 4]
                fadd st(0), st(2)
                fcomp scratch.anchor
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    mov edx, samples
                    mov ecx, cursor
                    fld dword ptr [edx + ecx * 4]
                    mov scratch.positive_best, ecx
                    fstp scratch.anchor
                    fld st(1)
                    fadd dword ptr [edx + ecx * 4]
                    fcomp second
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm {
                        mov edx, samples
                        mov ecx, cursor
                        fld dword ptr [edx + ecx * 4]
                        mov dword ptr [track_response_selected_00bdaf6c], ecx
                        fstp second
                    }
                }
            }
            if (static_cast<std::int32_t>(scratch.positive_barrier) > static_cast<std::int32_t>(cursor)) {
                std::uint32_t mark;
                __asm {
                    mov eax, dword ptr [track_response_marks_0074bf50]
                    mov ecx, cursor
                    mov eax, dword ptr [eax + ecx * 4]
                    mov mark, eax
                }
                if (!mark) {
                    __asm {
                        mov edx, input
                        mov byte ptr [edx + 016b7h], 0
                        mov edx, dword ptr [track_response_samples_0074bf4c]
                        mov samples, edx
                    }
                }
            }
            ++cursor;
            __asm {
                fld dword ptr [track_response_positive_00bdb208]
                faddp st(3), st(0)
            }
        } while (static_cast<std::int32_t>(cursor) <= static_cast<std::int32_t>(scratch.upper));
    }
    std::uint32_t positive_left = scratch.positive_best;
    __asm {
        mov byte ptr first, 0
        fstp st(0)
        fstp st(0)
        fstp st(0)
        mov edx, samples
        mov eax, positive_left
        fld dword ptr [edx + eax * 4]
        fcom dword ptr [track_response_speed_limit_00bdb224]
        mov byte ptr scratch.flags + 2, 0
        mov byte ptr second, 0
        mov byte ptr scratch.flags + 3, 0
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm { fstp st(0) }
        __asm fld dword ptr [track_response_speed_limit_00bdb224]
    }
    __asm {
        fsub dword ptr [track_response_boundary_bias_006f52e0]
        fstp scratch.anchor
    }
    scratch.step = positive_left;
    cursor = positive_left + 1u;
    upper = scratch.upper;
    while (static_cast<std::int32_t>(cursor) <= static_cast<std::int32_t>(upper)) {
        __asm {
            mov edx, samples
            mov ecx, cursor
            fld dword ptr [edx + ecx * 4]
            fcomp scratch.anchor
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm mov byte ptr first, 1
            break;
        }
        scratch.step = cursor;
        ++cursor;
    }
    if (static_cast<std::uint8_t>(right)) { __asm mov byte ptr first, 1 }
    cursor = positive_left - 1u;
    while (static_cast<std::int32_t>(cursor) >= static_cast<std::int32_t>(lower)) {
        __asm {
            mov edx, samples
            mov ecx, cursor
            fld dword ptr [edx + ecx * 4]
            fcomp scratch.anchor
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm mov byte ptr scratch.flags + 2, 1
            break;
        }
        positive_left = cursor;
        --cursor;
    }
    const std::uint8_t force_left = static_cast<std::uint8_t>(left);
    if (force_left) { __asm mov byte ptr scratch.flags + 2, 1 }
    std::uint32_t negative_right, negative_left;
    if (scratch.negative_best == center) {
        __asm {
            mov al, byte ptr first
            mov cl, byte ptr scratch.flags + 2
            mov byte ptr second, al
            mov byte ptr scratch.flags + 3, cl
        }
        negative_right = scratch.step;
        negative_left = positive_left;
    } else {
        __asm {
            mov edx, samples
            mov ecx, scratch.negative_best
            fld dword ptr [edx + ecx * 4]
            fcom dword ptr [track_response_speed_limit_00bdb224]
            fnstsw status
        }
        if ((status & 0x4100u) == 0) {
            __asm { fstp st(0) }
            __asm fld dword ptr [track_response_speed_limit_00bdb224]
        }
        __asm {
            fsub dword ptr [track_response_boundary_bias_006f52e0]
            fstp scratch.anchor
        }
        negative_right = scratch.negative_best;
        cursor = negative_right + 1u;
        upper = scratch.upper;
        while (static_cast<std::int32_t>(cursor) <= static_cast<std::int32_t>(upper)) {
            __asm {
                mov edx, samples
                mov ecx, cursor
                fld dword ptr [edx + ecx * 4]
                fcomp scratch.anchor
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm mov byte ptr second, 1
                break;
            }
            negative_right = cursor;
            ++cursor;
        }
        if (static_cast<std::uint8_t>(right)) { __asm mov byte ptr second, 1 }
        negative_left = scratch.negative_best;
        cursor = negative_left - 1u;
        lower = scratch.lower;
        while (static_cast<std::int32_t>(cursor) >= static_cast<std::int32_t>(lower)) {
            __asm {
                mov edx, samples
                mov ecx, cursor
                fld dword ptr [edx + ecx * 4]
                fcomp scratch.anchor
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm mov byte ptr scratch.flags + 3, 1
                break;
            }
            lower = scratch.lower;
            negative_left = cursor;
            --cursor;
        }
        if (force_left) { __asm mov byte ptr scratch.flags + 3, 1 }
    }
    std::uint32_t selected, positive_best;
    __asm {
        mov eax, dword ptr [track_response_selected_00bdaf6c]
        mov selected, eax
        mov ecx, scratch.positive_best
        mov positive_best, ecx
    }
    std::uint8_t flag;
    std::uint32_t boundary;
    if (selected == positive_best) {
        __asm mov al, byte ptr first
        __asm mov flag, al
        boundary = scratch.step;
    } else {
        __asm mov al, byte ptr second
        __asm mov flag, al
        boundary = negative_right;
    }
    if (flag) {
        __asm {
            push boundary
            call track_response_position_00533810
            fstp dword ptr [track_response_first_00bdaa4c]
            add esp, 4
        }
    } else *reinterpret_cast<volatile std::uint32_t*>(track_response_first_00bdaa4c) = 0x461C4000;
    if (selected == positive_best) {
        __asm mov cl, byte ptr scratch.flags + 2
        __asm mov flag, cl
        boundary = positive_left;
    } else {
        __asm mov cl, byte ptr scratch.flags + 3
        __asm mov flag, cl
        boundary = negative_left;
    }
    if (flag) {
        __asm {
            push boundary
            call track_response_position_00533810
            fstp dword ptr [track_response_second_00bdaa40]
            add esp, 4
        }
    } else *reinterpret_cast<volatile std::uint32_t*>(track_response_second_00bdaa40) = 0xC61C4000;
    __asm {
        push selected
        call track_response_position_00533810
        add esp, 4
        fstp dword ptr [track_response_value_00bdaf58]
    }
    if (static_cast<std::int32_t>(selected) < static_cast<std::int32_t>(scratch.negative_barrier)) {
        selected = scratch.negative_barrier;
        *reinterpret_cast<volatile std::uint32_t*>(track_response_selected_00bdaf6c) = selected;
    }
    if (static_cast<std::int32_t>(selected) > static_cast<std::int32_t>(scratch.positive_barrier))
        *reinterpret_cast<volatile std::uint32_t*>(track_response_selected_00bdaf6c) = scratch.positive_barrier;
    __asm {
        mov esi, input
        mov eax, dword ptr [track_response_selected_00bdaf6c]
        push esi
        mov ecx, dword ptr [esi + 013b3h]
        mov edx, samples
        fld dword ptr [edx + eax * 4]
        mov edx, dword ptr [esi + 0186ah]
        mov eax, dword ptr [ecx]
        fstp second
        mov right, edx
        call dword ptr [eax + 04ch]
        fld right
        fmul dword ptr [track_response_row_scale_00bdaf68]
        fstp right
        fld right
        fistp left
        mov ecx, left
        mov edx, dword ptr [eax + 018h]
        mov eax, dword ptr [esi + 01966h]
        shl ecx, 6
        mov right, eax
        fld dword ptr [ecx + edx + 030h]
        fstp left
        fld dword ptr [esi + 01b79h]
        fcom right
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) == 0) {
        __asm { fstp st(0) }
        __asm fld right
    }
    __asm { fcom left }
    __asm fnstsw status
    if (((status ^ (status >> 2)) & 0x100u) == 0) {
        __asm { fstp st(0) }
        __asm fld left
    }
    __asm {
        fld dword ptr [coefficient_records_0074aa70 + ai_panic_decel_offset]
        fmul dword ptr [model_prepare_numerator_006e9818]
        fsubr st(0), st(1)
        fld second
        fcompp
        fnstsw status
        fstp st(0)
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov esi, input
            mov byte ptr [esi + 016b7h], 0
        }
    }
    __asm {
        mov ecx, dword ptr [track_response_selected_00bdaf6c]
        mov cursor, ecx
        mov edx, dword ptr [track_response_samples_0074bf4c]
        mov samples, edx
        fld dword ptr [edx + ecx * 4]
        fstp dword ptr [track_response_limit_00bdaf5c]
    }
    const std::uint32_t target = scratch.center;
    const std::uint32_t step = static_cast<std::int32_t>(target) > static_cast<std::int32_t>(cursor) ? 1u : 0xFFFFFFFFu;
    while (cursor != target) {
        __asm {
            mov edx, samples
            mov ecx, cursor
            fld dword ptr [track_response_limit_00bdaf5c]
            fcomp dword ptr [edx + ecx * 4]
            fnstsw status
        }
        if ((status & 0x4100u) == 0) {
            __asm {
                mov edx, samples
                mov ecx, cursor
                fld dword ptr [edx + ecx * 4]
                fstp dword ptr [track_response_limit_00bdaf5c]
            }
        }
        cursor += step;
    }
}
}
