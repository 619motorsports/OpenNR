#include "game_server_track_child_rank.h"

namespace nr2003::core {
using nr::physics::track_half_006ea44c;

// NR2003.exe 00533560, 613 bytes. The two endpoint arrays retain their native FLOAT rounding.
void __thiscall SessionTrackFinishChild::rank_00533560(void* input) {
    auto* volatile child = reinterpret_cast<std::uint8_t*>(this);
    struct Scratch {
        std::uint32_t direction, cursor_width, temporary, base, child;
        std::uint8_t enabled[8];
        std::uint32_t upper[8], lower[8], ranks[8];
    };
    static_assert(sizeof(Scratch) == 124);
    static_assert(offsetof(Scratch, enabled) == 20 && offsetof(Scratch, upper) == 28);
    static_assert(offsetof(Scratch, lower) == 60 && offsetof(Scratch, ranks) == 92);
    volatile Scratch scratch;
    scratch.child = reinterpret_cast<std::uintptr_t>(child);
    scratch.direction = 0x3F800000;
    const auto kind = server_packet_field<std::uint32_t>(child, 0x14);
    server_packet_field<std::uint32_t>(child, 0x38) = 0x3F800000;
    switch (kind) {
    case 6:
    case 8:
        scratch.direction = 0xBF800000;
        break;
    case 5:
    case 7:
        break;
    default:
        return;
    }
    std::uint8_t* volatile model;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov model, eax
    }
    scratch.base = reinterpret_cast<std::uintptr_t>(model) + 0x13DFu;
    scratch.temporary = scratch.base;
    std::uint16_t status;
    std::uint32_t index = 0;
    std::uint32_t row, row_offset, tables;
    do {
        auto* volatile other = *reinterpret_cast<std::uint8_t* volatile*>(scratch.temporary);
        if (other) {
            __asm {
                mov ebx, child
                mov esi, other
                mov eax, dword ptr [ebx + 01ch]
                push ecx
                fld dword ptr [eax + 01ac2h]
                fadd dword ptr [esi + 01ac2h]
                mov eax, dword ptr [eax + 0186ah]
                fmul dword ptr [track_half_006ea44c]
                fstp scratch.cursor_width
                fld dword ptr [esi + 0186ah]
                fsub dword ptr [track_rank_position_bias_006f52c0]
                fstp dword ptr [esp]
                push eax
                call track_pair_wrap_00516d3a
                fmul scratch.cursor_width
                mov ebx, child
                mov ecx, dword ptr [ebx + 01ch]
                add esp, 4
                mov edx, dword ptr [ecx + 0186ah]
                mov edi, index
                fstp scratch.lower[edi * 4]
                fld dword ptr [esi + 0186ah]
                fadd dword ptr [track_rank_position_bias_006f52c0]
                fstp dword ptr [esp]
                push edx
                call track_pair_wrap_00516d3a
                fmul scratch.cursor_width
                mov ebx, model
                mov ecx, dword ptr [ebx + 013b3h]
                mov edi, index
                mov eax, dword ptr [esi + 0186eh]
                mov row, eax
                add esp, 8
                mov scratch.ranks[edi * 4], 1
                mov eax, dword ptr [ecx]
                fstp scratch.upper[edi * 4]
                push ebx
                call dword ptr [eax + 04ch]
                mov tables, eax
                fld dword ptr [esi + 01886h]
                fsub dword ptr [track_rank_lateral_bias_006f52bc]
                mov ecx, row
                lea edx, [ecx * 8]
                sub edx, ecx
                shl edx, 2
                mov row_offset, edx
                mov eax, dword ptr [eax + 010h]
                fld dword ptr [eax + edx + 014h]
                fcompp
                fnstsw status
            }
            volatile std::uint32_t enabled = 0;
            if ((status & 0x4100u) == 0) {
                __asm {
                    mov esi, other
                    fld dword ptr [esi + 01886h]
                    mov edx, tables
                    mov edx, dword ptr [edx + 014h]
                    fadd dword ptr [track_rank_lateral_bias_006f52bc]
                    mov ecx, row_offset
                    fld dword ptr [edx + ecx + 014h]
                    fcompp
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) enabled = 1;
            }
            scratch.enabled[index] = static_cast<std::uint8_t>(enabled);
        }
        ++index;
        scratch.temporary = scratch.temporary + 0x5Du;
    } while (static_cast<std::int32_t>(index) < 8);
    auto* volatile target = server_packet_field<std::uint8_t*>(child, 0x1C);
    volatile std::uint8_t changed;
    do {
        scratch.cursor_width = scratch.base;
        changed = 0;
        index = 0;
        do {
            auto* volatile candidate = *reinterpret_cast<std::uint8_t* volatile*>(scratch.cursor_width);
            if (candidate != target) {
                if (!candidate) goto next_candidate;
                __asm {
                    mov edi, index
                    fld scratch.lower[edi * 4]
                    fcomp dword ptr [controller_step_constant_006ed000]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) == 0) goto next_candidate;
                __asm {
                    mov edi, index
                    fld scratch.upper[edi * 4]
                    fcomp dword ptr [track_rank_forward_limit_006f52b8]
                    fnstsw status
                }
                if ((status & 0x4100u) != 0) goto next_candidate;
                __asm {
                    mov esi, candidate
                    mov ebx, target
                    fld scratch.direction
                    fmul dword ptr [esi + 01886h]
                    fld scratch.direction
                    fmul dword ptr [ebx + 01886h]
                    fcompp
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) == 0) goto next_candidate;
            }
            {
                std::uint32_t inner = 0;
                auto cursor = scratch.base;
                do {
                    auto* other = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
                    if (other && candidate != other && scratch.enabled[inner]) {
                        __asm {
                            mov eax, other
                            mov esi, candidate
                            fld scratch.direction
                            fmul dword ptr [eax + 01886h]
                            fld scratch.direction
                            fmul dword ptr [esi + 01886h]
                            fcompp
                            fnstsw status
                        }
                        if (((status ^ (status >> 2)) & 0x100u) == 0) goto next_inner;
                        __asm {
                            mov ecx, inner
                            mov edi, index
                            fld scratch.lower[ecx * 4]
                            fcomp scratch.upper[edi * 4]
                            fnstsw status
                        }
                        if (((status ^ (status >> 2)) & 0x100u) == 0) goto next_inner;
                        __asm {
                            mov ecx, inner
                            mov edi, index
                            fld scratch.upper[ecx * 4]
                            fcomp scratch.lower[edi * 4]
                            fnstsw status
                        }
                        if ((status & 0x4100u) != 0) goto next_inner;
                        const auto previous = scratch.ranks[inner];
                        if (static_cast<std::int32_t>(scratch.ranks[index]) <= static_cast<std::int32_t>(previous)) {
                            scratch.temporary = previous + 1u;
                            changed = 1;
                            scratch.ranks[index] = scratch.temporary;
                            if (candidate == target) {
                                __asm {
                                    fild scratch.temporary
                                    mov eax, scratch.child
                                    fstp dword ptr [eax + 038h]
                                }
                            }
                        }
                    }
                next_inner:
                    ++inner;
                    cursor += 0x5Du;
                } while (static_cast<std::int32_t>(inner) < 8);
            }
        next_candidate:
            ++index;
            scratch.cursor_width = scratch.cursor_width + 0x5Du;
        } while (static_cast<std::int32_t>(index) < 8);
    } while (changed);
}
}
