#include "game_server_track_response.h"
#include "game_server_track_notify_gates.h"
#include "../network/discovery_configuration.h"

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::track_edge_constant_006ecfc8;
using menus::audio_percent_scale_006ea4a4;
using network::discovery_minimum_interval_006e9804;
extern const std::uint8_t track_finish_limit_006ef678[];
extern const std::uint8_t track_child_update_front_006f527c[];
extern const std::uint8_t track_child_update_back_006f5274[];
extern const std::uint8_t track_child_update_speed_bias_006efe48[];
extern const std::uint8_t track_child_update_time_scale_006f5278[];
extern const std::uint8_t track_child_update_speed_margin_006f4988[];
extern const std::uint8_t track_child_update_speed_limit_006ea61c[];
extern const std::uint8_t track_child_update_power_scale_006ed740[];

// NR2003.exe 00530CA0, 2584 bytes. The projection callback replaces the actual incoming model word.
__declspec(noinline) void __thiscall SessionTrackFinishChild::update_00530ca0(void*) {
    auto* child = reinterpret_cast<std::uint8_t*>(this);
    if (server_packet_field<std::uint32_t>(child, 0x10) == 0) return;
    auto* neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
    if (server_packet_field<std::uint32_t>(neighbor, 4) == 0) goto reset_child;
    {
        struct Captures {
            std::uint8_t* child;
            std::uint8_t* model;
            std::uint8_t* neighbor;
            std::uint8_t* receiver;
            std::uint8_t* table;
            std::uint8_t* second_table;
            std::uint32_t index;
            std::uint8_t* vtable;
        };
        volatile Captures captured;
        captured.child = child;
        __asm {
            mov eax, dword ptr [ebp + 8]
            mov captured.model, eax
        }
        if (!reinterpret_cast<SessionTrackModel*>(captured.model)->accept_neighbor_0052bee0(neighbor)) goto reset_child;
        struct Scratch { std::uint32_t output, width, position, auxiliary, value, other; };
        static_assert(sizeof(Scratch) == 24);
        volatile Scratch scratch;
        std::uint16_t status;
        std::uint32_t selector, kind;
        using Query = std::uint8_t* (__thiscall*)(void*, void*);
        using Distance = void (__thiscall*)(void*, void*, std::uint32_t);
        using Interval = void (__thiscall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
        using Project = void (__thiscall*)(void*, void*, volatile std::uint32_t*, void*, std::uint32_t, std::uint32_t);
        Distance distance;
        Interval interval;
        Project project;
        std::uint32_t argument;
        void* incoming_output;

        captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
        captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
        argument = server_packet_field<std::uint32_t>(captured.neighbor, 0x186A);
        distance = server_packet_field<Distance>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x3C);
        distance(captured.receiver, captured.model, argument);
        captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
        __asm {
            mov edi, captured.child
            fstp dword ptr [edi + 030h]
        }
        track_pair_wrap_00516d3a(server_packet_field<std::uint32_t>(captured.model, 0x186A),
            server_packet_field<std::uint32_t>(captured.neighbor, 0x186A));
        __asm {
            fst scratch.width
            fstp scratch.auxiliary
        }
        scratch.position = scratch.auxiliary & 0x7FFFFFFFu;
        __asm {
            fld scratch.position
            fcomp dword ptr [track_edge_constant_006ecfc8]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm fld dword ptr [track_zero_006ea454]
        } else {
            __asm {
                fld scratch.position
                fcomp dword ptr [track_pair_blend_upper_006f51a4]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm {
                    fld scratch.position
                    fsub dword ptr [track_edge_constant_006ecfc8]
                    fmul dword ptr [track_pair_blend_scale_006f51a0]
                }
            } else {
                __asm fld dword ptr [track_one_006e97d8]
            }
        }
        captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
        __asm {
            mov ecx, captured.neighbor
            mov esi, captured.model
            mov edi, captured.child
            fld dword ptr [ecx + 01ac2h]
            fadd dword ptr [esi + 01ac2h]
            fld dword ptr [track_one_006e97d8]
            fsub st(0), st(2)
            fmulp st(1), st(0)
            fmul scratch.width
            fmul dword ptr [track_half_006ea44c]
            fxch st(1)
            fmul dword ptr [edi + 030h]
            faddp st(1), st(0)
            fstp scratch.width
            fld scratch.width
            fcomp dword ptr [track_child_update_front_006f527c]
            mov eax, scratch.width
            mov dword ptr [edi + 030h], eax
            fnstsw status
        }
        if ((status & 0x4100u) == 0) {
            __asm {
                mov esi, captured.model
                mov ecx, captured.neighbor
                fld dword ptr [esi + 01872h]
                fsub dword ptr [ecx + 01872h]
                fadd dword ptr [track_child_update_speed_bias_006efe48]
                fcom dword ptr [track_zero_006ea454]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    mov edi, captured.child
                    fld scratch.width
                    fsub dword ptr [track_child_update_front_006f527c]
                    fdiv st(0), st(1)
                    fst dword ptr [edi + 020h]
                    fcomp dword ptr [track_response_cell_limit_006f5254]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0)
                    server_packet_field<std::uint32_t>(captured.child, 0x20) =
                        *reinterpret_cast<const std::uint32_t*>(track_response_cell_limit_006f5254);
                __asm {
                    mov edi, captured.child
                    fmul dword ptr [track_child_update_time_scale_006f5278]
                    fadd dword ptr [track_response_baseline_006ee5e0]
                    fld dword ptr [edi + 020h]
                    fst scratch.auxiliary
                    fcomp st(1)
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm fstp st(0)
                    __asm fld scratch.auxiliary
                }
                __asm {
                    mov ecx, captured.neighbor
                    fmul dword ptr [ecx + 01872h]
                    fadd dword ptr [ecx + 0186ah]
                    push ecx
                    fstp dword ptr [esp]
                    call track_position_wrap_0051700a
                    mov edi, captured.child
                    fstp dword ptr [edi + 024h]
                    fld dword ptr [edi + 020h]
                    fsub dword ptr [track_neighbor_speed_scale_006f5150]
                    add esp, 4
                    fcom dword ptr [track_neighbor_speed_scale_006f5150]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm fstp st(0)
                    __asm fld dword ptr [track_neighbor_speed_scale_006f5150]
                } else {
                    __asm fcom dword ptr [track_zero_006ea454]
                    __asm fnstsw status
                    if (((status ^ (status >> 2)) & 0x100u) != 0) {
                        __asm fstp st(0)
                        __asm fld dword ptr [track_zero_006ea454]
                    }
                }
                captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
                __asm {
                    mov eax, captured.neighbor
                    fmul dword ptr [eax + 01872h]
                    fadd dword ptr [eax + 0186ah]
                    push ecx
                    fstp dword ptr [esp]
                    call track_position_wrap_0051700a
                    fstp scratch.position
                    add esp, 4
                }
            } else {
                server_packet_field<std::uint32_t>(captured.child, 0x20) =
                    *reinterpret_cast<const std::uint32_t*>(track_response_cell_limit_006f5254);
                __asm {
                    fstp st(0)
                    mov esi, captured.model
                    fld dword ptr [esi + 01872h]
                    fmul dword ptr [track_response_baseline_006ee5e0]
                    fadd dword ptr [esi + 0186ah]
                    push ecx
                    fstp dword ptr [esp]
                    call track_position_wrap_0051700a
                    mov edi, captured.child
                    fstp dword ptr [edi + 024h]
                    mov esi, captured.model
                    push dword ptr [esi + 0186ah]
                    call track_position_wrap_0051700a
                    fstp scratch.position
                    add esp, 8
                }
            }
        } else {
            __asm {
                fld scratch.width
                fcomp dword ptr [track_child_update_back_006f5274]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm {
                    mov esi, captured.model
                    mov ecx, captured.neighbor
                    fld dword ptr [esi + 01872h]
                    fsub dword ptr [ecx + 01872h]
                    fsub dword ptr [track_child_update_speed_margin_006f4988]
                    fcom dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm {
                        mov edi, captured.child
                        fld scratch.width
                        fadd dword ptr [track_child_update_front_006f527c]
                        fdivrp st(1), st(0)
                        fst dword ptr [edi + 020h]
                        fcomp dword ptr [track_response_cell_limit_006f5254]
                        fnstsw status
                    }
                    if ((status & 0x4100u) == 0)
                        server_packet_field<std::uint32_t>(captured.child, 0x20) =
                            *reinterpret_cast<const std::uint32_t*>(track_response_cell_limit_006f5254);
                    __asm {
                        mov edi, captured.child
                        mov esi, captured.model
                        fld dword ptr [edi + 020h]
                        fmul dword ptr [esi + 01872h]
                        fadd dword ptr [esi + 0186ah]
                        push ecx
                        fstp dword ptr [esp]
                        call track_position_wrap_0051700a
                        mov edi, captured.child
                        fstp dword ptr [edi + 024h]
                        fld dword ptr [edi + 020h]
                        fsub dword ptr [track_neighbor_speed_scale_006f5150]
                        add esp, 4
                        fcom dword ptr [track_zero_006ea454]
                        fnstsw status
                    }
                    if (((status ^ (status >> 2)) & 0x100u) != 0) {
                        __asm fstp st(0)
                        __asm fld dword ptr [track_zero_006ea454]
                    }
                    __asm {
                        mov esi, captured.model
                        fld dword ptr [esi + 01872h]
                        fcom dword ptr [track_zero_006ea454]
                        fnstsw status
                    }
                    if (((status ^ (status >> 2)) & 0x100u) != 0) {
                        __asm fstp st(0)
                        __asm fld dword ptr [track_zero_006ea454]
                    }
                    __asm {
                        mov esi, captured.model
                        fmul st(0), st(1)
                        fadd dword ptr [esi + 0186ah]
                    }
                } else {
                    server_packet_field<std::uint32_t>(captured.child, 0x20) =
                        *reinterpret_cast<const std::uint32_t*>(track_response_cell_limit_006f5254);
                    __asm {
                        fstp st(0)
                        mov ecx, captured.neighbor
                        fld dword ptr [track_response_cell_limit_006f5254]
                        fmul dword ptr [ecx + 01872h]
                        fadd dword ptr [ecx + 0186ah]
                        push ecx
                        fstp dword ptr [esp]
                        call track_position_wrap_0051700a
                        mov edi, captured.child
                        fstp dword ptr [edi + 024h]
                        fld dword ptr [edi + 020h]
                        fsub dword ptr [track_neighbor_speed_scale_006f5150]
                        add esp, 4
                    }
                    captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
                    __asm {
                        mov ecx, captured.neighbor
                        fld dword ptr [ecx + 01872h]
                        fcom dword ptr [track_zero_006ea454]
                        fnstsw status
                    }
                    if (((status ^ (status >> 2)) & 0x100u) != 0) {
                        __asm fstp st(0)
                        __asm fld dword ptr [track_zero_006ea454]
                    }
                    __asm {
                        mov ecx, captured.neighbor
                        fmul st(0), st(1)
                        fadd dword ptr [ecx + 0186ah]
                    }
                }
                __asm {
                    push ecx
                    fstp dword ptr [esp]
                    fstp st(0)
                    call track_position_wrap_0051700a
                    fstp scratch.position
                    add esp, 4
                }
            } else {
                server_packet_field<std::uint32_t>(captured.child, 0x20) = 0;
                server_packet_field<std::uint32_t>(captured.child, 0x24) =
                    server_packet_field<std::uint32_t>(captured.model, 0x186A);
                scratch.position = server_packet_field<std::uint32_t>(captured.model, 0x186A);
            }
        }
        __asm {
            mov edi, captured.child
            fld dword ptr [edi + 024h]
            fmul dword ptr [track_response_row_scale_00bdaf68]
            fstp scratch.auxiliary
            fld scratch.auxiliary
            fistp scratch.value
        }
        captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
        captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
        __asm {
            mov ebx, captured.neighbor
            fld dword ptr [ebx + 018f2h]
            fadd dword ptr [track_finish_limit_006ef678]
            fmul dword ptr [track_half_006ea44c]
            fstp scratch.width
        }
        captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
        if (captured.table != server_packet_field<std::uint8_t*>(captured.neighbor, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(captured.neighbor)->refresh_primary_0052bf80(captured.model);
        scratch.auxiliary = server_packet_field<std::uint32_t>(captured.neighbor, 0x1BD6);
        captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
        captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
        captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
        if (captured.table != server_packet_field<std::uint8_t*>(captured.neighbor, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(captured.neighbor)->refresh_primary_0052bf80(captured.model);
        captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
        scratch.other = server_packet_field<std::uint32_t>(captured.neighbor, 0x1BD2);
        captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
        captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
        captured.second_table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
        captured.index = scratch.value;
        __asm {
            mov eax, captured.second_table
            mov edx, dword ptr [eax + 0ch]
            mov ebx, captured.index
            mov eax, captured.table
            mov eax, dword ptr [eax]
            mov captured.vtable, eax
            lea ecx, [ebx * 8]
            sub ecx, ebx
            fld dword ptr [edx + ecx * 4 + 014h]
            fstp scratch.value
        }
        interval = server_packet_field<Interval>(captured.vtable, 0x18);
        interval(captured.table, server_packet_field<void*>(captured.child, 0x1C), captured.index, scratch.other, scratch.auxiliary);
        __asm {
            mov edi, captured.child
            mov ebx, captured.index
            fsub scratch.value
            fld scratch.width
            mov dword ptr [edi + 02ch], ebx
            mov dword ptr [edi + 028h], ebx
            fadd st(0), st(1)
            fstp dword ptr [edi + 4]
            fld scratch.width
            fsubr st(0), st(1)
            fstp dword ptr [edi]
            fstp dword ptr [edi + 8]
            fld scratch.position
            fsub dword ptr [edi + 024h]
            fabs
            fcomp dword ptr [track_one_006e97d8]
            fnstsw status
        }
        if ((status & 0x100u) == 0) {
            __asm {
                fld dword ptr [track_response_row_scale_00bdaf68]
                fmul scratch.position
                fstp scratch.other
                fld scratch.other
                fistp scratch.value
            }
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
            if (captured.table != server_packet_field<std::uint8_t*>(captured.neighbor, 0x1BCE))
                reinterpret_cast<SessionTrackModel*>(captured.neighbor)->refresh_primary_0052bf80(captured.model);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            scratch.other = server_packet_field<std::uint32_t>(captured.neighbor, 0x1BD6);
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
            if (captured.table != server_packet_field<std::uint8_t*>(captured.neighbor, 0x1BCE))
                reinterpret_cast<SessionTrackModel*>(captured.neighbor)->refresh_primary_0052bf80(captured.model);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            scratch.auxiliary = server_packet_field<std::uint32_t>(captured.neighbor, 0x1BD2);
            captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            captured.second_table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
            captured.index = scratch.value;
            __asm {
                mov eax, captured.second_table
                mov edx, dword ptr [eax + 0ch]
                mov ebx, captured.index
                mov eax, captured.table
                mov eax, dword ptr [eax]
                mov captured.vtable, eax
                lea ecx, [ebx * 8]
                sub ecx, ebx
                fld dword ptr [edx + ecx * 4 + 014h]
                fstp scratch.value
            }
            interval = server_packet_field<Interval>(captured.vtable, 0x18);
            interval(captured.table, server_packet_field<void*>(captured.child, 0x1C), captured.index, scratch.auxiliary, scratch.other);
            __asm {
                mov edi, captured.child
                fsub scratch.value
                fld scratch.width
                fadd st(0), st(1)
                fcom dword ptr [edi + 4]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    mov edi, captured.child
                    mov ebx, captured.index
                    fstp dword ptr [edi + 4]
                    mov dword ptr [edi + 02ch], ebx
                }
            } else {
                __asm fstp st(0)
            }
            __asm {
                mov edi, captured.child
                fld scratch.width
                fsubr st(0), st(1)
                fcom dword ptr [edi]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm {
                    mov edi, captured.child
                    mov ebx, captured.index
                    fstp dword ptr [edi]
                    mov dword ptr [edi + 028h], ebx
                }
            } else {
                __asm fstp st(0)
            }
            __asm {
                mov edi, captured.child
                fstp dword ptr [edi + 8]
            }
        }
        kind = server_packet_field<std::uint32_t>(captured.child, 0x10);
        selector = server_packet_field<std::uint32_t>(captured.child, 0x14);
        if (kind == 6) selector = server_packet_field<std::uint32_t>(captured.child, 0x18);
        switch (selector) {
        case 3:
        case 9:
            __asm {
                mov edi, captured.child
                fld dword ptr [edi + 020h]
                fcomp dword ptr [track_one_006e97d8]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) goto response_gate;
        case 5:
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            scratch.width = server_packet_field<std::uint32_t>(captured.neighbor, 0x18F2);
            captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
            captured.index = server_packet_field<std::uint32_t>(captured.model, 0x186E);
            captured.second_table = server_packet_field<std::uint8_t*>(captured.table, 0xC);
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            __asm {
                mov eax, captured.second_table
                mov ecx, captured.index
                lea edx, [ecx * 8]
                sub edx, ecx
                fld dword ptr [eax + edx * 4 + 014h]
                mov ecx, captured.neighbor
                mov ecx, dword ptr [ecx + 0186eh]
                mov argument, ecx
                mov ecx, captured.receiver
                mov eax, dword ptr [ecx]
                mov captured.vtable, eax
                fstp scratch.other
            }
            distance = server_packet_field<Distance>(captured.vtable, 0x1C);
            distance(captured.receiver, captured.model, argument);
            __asm {
                mov eax, captured.neighbor
                fsubr dword ptr [eax + 0188ah]
            }
            goto positive_limit;
        case 7:
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            scratch.width = server_packet_field<std::uint32_t>(captured.neighbor, 0x18F2);
            captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.second_table = server_packet_field<std::uint8_t*>(captured.table, 0xC);
            captured.index = server_packet_field<std::uint32_t>(captured.neighbor, 0x186E);
            __asm {
                mov eax, captured.second_table
                mov ecx, captured.index
                lea edx, [ecx * 8]
                sub edx, ecx
                fld dword ptr [eax + edx * 4 + 014h]
                mov ecx, captured.receiver
                mov eax, dword ptr [ecx]
                mov captured.vtable, eax
                fstp scratch.other
            }
            distance = server_packet_field<Distance>(captured.vtable, 0x1C);
            distance(captured.receiver, captured.model, captured.index);
            __asm {
                mov eax, captured.neighbor
                fsubr dword ptr [eax + 0188ah]
            }
        positive_limit:
            __asm fmul dword ptr [track_response_baseline_006ee5e0]
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            __asm {
                mov ecx, captured.neighbor
                mov esi, captured.model
                fadd dword ptr [ecx + 01886h]
                fsub scratch.other
                fsub scratch.width
                fcom dword ptr [esi + 01bc1h]
                fnstsw status
            }
            if (((status ^ (status >> 6)) & 0x100u) != 0) {
                __asm {
                    mov esi, captured.model
                    mov al, byte ptr [esi + 01bcdh]
                    fstp dword ptr [esi + 01bc1h]
                    or al, 2
                    mov byte ptr [esi + 01bcdh], al
                }
            } else {
                __asm fstp st(0)
            }
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            __asm {
                mov eax, captured.neighbor
                fld dword ptr [eax + 01886h]
                fsub scratch.width
                fstp argument
                lea eax, [ebp + 8]
                mov incoming_output, eax
            }
            project = server_packet_field<Project>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0xC);
            project(captured.receiver, captured.model, &scratch.output, incoming_output,
                server_packet_field<std::uint32_t>(captured.neighbor, 0x186E), argument);
            __asm {
                mov esi, captured.model
                fld dword ptr [esi + 01bb9h]
                fcom scratch.output
                fnstsw status
            }
            if ((status & 0x4100u) != 0) {
                __asm fstp st(0)
                __asm fld scratch.output
            }
            __asm {
                mov esi, captured.model
                fstp dword ptr [esi + 01bb9h]
                fld dword ptr [esi + 01bc9h]
                fcom dword ptr [ebp + 8]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) == 0) {
                __asm fstp st(0)
                __asm fld dword ptr [ebp + 8]
            }
            __asm {
                mov esi, captured.model
                fstp dword ptr [esi + 01bc9h]
            }
            break;
        case 4:
        case 10:
            __asm {
                mov edi, captured.child
                fld dword ptr [edi + 020h]
                fcomp dword ptr [track_one_006e97d8]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) goto response_gate;
        case 6:
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            scratch.width = server_packet_field<std::uint32_t>(captured.neighbor, 0x18F2);
            captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
            captured.index = server_packet_field<std::uint32_t>(captured.model, 0x186E);
            captured.second_table = server_packet_field<std::uint8_t*>(captured.table, 0xC);
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            __asm {
                mov eax, captured.second_table
                mov ecx, captured.index
                lea edx, [ecx * 8]
                sub edx, ecx
                fld dword ptr [eax + edx * 4 + 014h]
                mov ecx, captured.neighbor
                mov ecx, dword ptr [ecx + 0186eh]
                mov argument, ecx
                mov ecx, captured.receiver
                mov eax, dword ptr [ecx]
                mov captured.vtable, eax
                fstp scratch.other
            }
            distance = server_packet_field<Distance>(captured.vtable, 0x1C);
            distance(captured.receiver, captured.model, argument);
            __asm {
                mov eax, captured.neighbor
                fsubr dword ptr [eax + 0188ah]
            }
            goto negative_limit;
        case 8:
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            scratch.width = server_packet_field<std::uint32_t>(captured.neighbor, 0x18F2);
            captured.table = server_packet_field<Query>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0x4C)(captured.receiver, captured.model);
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.second_table = server_packet_field<std::uint8_t*>(captured.table, 0xC);
            captured.index = server_packet_field<std::uint32_t>(captured.neighbor, 0x186E);
            __asm {
                mov eax, captured.second_table
                mov ecx, captured.index
                lea edx, [ecx * 8]
                sub edx, ecx
                fld dword ptr [eax + edx * 4 + 014h]
                mov ecx, captured.receiver
                mov eax, dword ptr [ecx]
                mov captured.vtable, eax
                fstp scratch.other
            }
            distance = server_packet_field<Distance>(captured.vtable, 0x1C);
            distance(captured.receiver, captured.model, captured.index);
            __asm {
                mov eax, captured.neighbor
                fsubr dword ptr [eax + 0188ah]
            }
        negative_limit:
            __asm fmul dword ptr [track_response_baseline_006ee5e0]
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            __asm {
                mov ecx, captured.neighbor
                mov esi, captured.model
                fadd dword ptr [ecx + 01886h]
                fsub scratch.other
                fadd scratch.width
                fcom dword ptr [esi + 01bb5h]
                fnstsw status
            }
            if ((status & 0x100u) == 0) {
                __asm {
                    mov esi, captured.model
                    mov al, byte ptr [esi + 01bcdh]
                    fstp dword ptr [esi + 01bb5h]
                    or al, 1
                    mov byte ptr [esi + 01bcdh], al
                }
            } else {
                __asm fstp st(0)
            }
            captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
            captured.receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            __asm {
                mov eax, captured.neighbor
                fld scratch.width
                fadd dword ptr [eax + 01886h]
                fstp argument
                lea eax, [ebp + 8]
                mov incoming_output, eax
            }
            project = server_packet_field<Project>(server_packet_field<std::uint8_t*>(captured.receiver, 0), 0xC);
            project(captured.receiver, captured.model, &scratch.output, incoming_output,
                server_packet_field<std::uint32_t>(captured.neighbor, 0x186E), argument);
            __asm {
                mov esi, captured.model
                fld dword ptr [esi + 01bbdh]
                fcom dword ptr [ebp + 8]
                fnstsw status
            }
            if ((status & 0x4100u) != 0) {
                __asm fstp st(0)
                __asm fld dword ptr [ebp + 8]
            }
            __asm {
                mov esi, captured.model
                fstp dword ptr [esi + 01bbdh]
                fld dword ptr [esi + 01bc5h]
                fcom scratch.output
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) == 0) {
                __asm fstp st(0)
                __asm fld scratch.output
            }
            __asm {
                mov esi, captured.model
                fstp dword ptr [esi + 01bc5h]
            }
            break;
        }
    response_gate:
        kind = server_packet_field<std::uint32_t>(captured.child, 0x10);
        if (kind != 4 && kind != 6) return;
        selector = server_packet_field<std::uint32_t>(captured.child, 0x14);
        if (static_cast<std::int32_t>(selector) < 9 && static_cast<std::int32_t>(selector) > 2) return;
        captured.neighbor = server_packet_field<std::uint8_t*>(captured.child, 0x1C);
        if ((server_packet_field<std::uint32_t>(captured.neighbor, 0x139F) & 0x200u) &&
            !(server_packet_field<std::uint32_t>(captured.model, 0x139F) & 0x200u)) {
            auto* pit = server_packet_field<TrackPitSelection*>(captured.neighbor, 0x21E8);
            scratch.position = 0xBD9ADEA8u;
            if (pit->flag_004fffa0()) server_packet_field<std::uint32_t>(captured.child, 0) = 0xC61C4000u;
            else server_packet_field<std::uint32_t>(captured.child, 4) = 0x461C4000u;
        } else if (selector != 0 && selector != 1) {
            scratch.position = kind == 6 ? 0xBC77CAA7u : 0;
        } else {
            __asm {
                mov ecx, captured.neighbor
                fld dword ptr [ecx + 01862h]
                fcomp dword ptr [audio_percent_scale_006ea4a4]
                fnstsw status
            }
            if ((status & 0x4100u) != 0) {
                scratch.position = 0;
            } else {
                __asm {
                    mov ecx, captured.neighbor
                    mov esi, captured.model
                    fld dword ptr [ecx + 01862h]
                    fsub dword ptr [esi + 01862h]
                    fcom dword ptr [track_child_update_speed_limit_006ea61c]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm fsubr dword ptr [track_notify_speed_limit_006f49d8]
                }
                __asm {
                    mov ecx, captured.neighbor
                    mov esi, captured.model
                    mov edi, captured.child
                    fld dword ptr [track_child_forward_scale_006f410c]
                    fdiv dword ptr [esi + 0185eh]
                    fmul dword ptr [ecx + 01862h]
                    fld st(0)
                    fmul st(0), st(1)
                    fld st(0)
                    fmul dword ptr [ecx + 01862h]
                    fmul st(0), st(2)
                    fmul dword ptr [track_neighbor_speed_scale_006f5150]
                    fdivr dword ptr [edi + 030h]
                    fsubr dword ptr [track_one_006e97d8]
                    fld st(1)
                    fmul st(0), st(4)
                    fmul dword ptr [discovery_minimum_interval_006e9804]
                    fadd dword ptr [track_one_006e97d8]
                    fmulp st(1), st(0)
                    fmul dword ptr [esi + 01afah]
                    fmul st(0), st(1)
                    fmul st(0), st(1)
                    fmul st(0), st(1)
                    fmul st(0), st(1)
                    fmul st(0), st(1)
                    fmul dword ptr [track_child_update_power_scale_006ed740]
                    fst scratch.position
                    fstp st(3)
                    fstp st(0)
                    fstp st(0)
                    fcomp dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) scratch.position = 0;
            }
        }
        if (server_packet_field<std::uint32_t>(captured.child, 0x10) == 4) {
            __asm {
                mov esi, captured.model
                mov edi, captured.child
                fld dword ptr [esi + 01beah]
                fadd dword ptr [edi + 4]
                mov scratch.width, 040a0cec4h
                fstp dword ptr [edi + 4]
                fld dword ptr [edi]
                fsub dword ptr [esi + 01beah]
                fstp dword ptr [edi]
            }
        } else {
            __asm {
                fld dword ptr [coefficient_records_0074aa70 + ai_drafting_distance_offset]
                fmul dword ptr [track_pair_three_006ea448]
                fstp scratch.width
            }
        }
        // Keep the fourth staged word across the three-argument response call.
        __asm {
            mov esi, captured.model
            mov edi, captured.child
            mov ecx, scratch.position
            mov edx, scratch.width
            mov eax, dword ptr [edi + 01ch]
            push ecx
            push edx
            push eax
            push esi
            call track_pair_response_0052ac80
            fstp dword ptr [esp + 8]
            add esp, 8
            mov ecx, edi
            push esi
            call deposit_response_00533ea0
        }
        return;
    }
reset_child:
    const auto flags = server_packet_field<std::uint8_t>(child, 0x48);
    server_packet_field<std::uint32_t>(child, 8) = 0;
    server_packet_field<std::uint32_t>(child, 4) = 0;
    server_packet_field<std::uint32_t>(child, 0) = 0;
    server_packet_field<std::uint32_t>(child, 0xC) = 0;
    server_packet_field<std::uint32_t>(child, 0x10) = 0;
    server_packet_field<std::uint32_t>(child, 0x14) = 0;
    server_packet_field<std::uint32_t>(child, 0x18) = 0;
    server_packet_field<std::uint32_t>(child, 0x1C) = 0;
    server_packet_field<std::uint32_t>(child, 0x20) = 0;
    server_packet_field<std::uint32_t>(child, 0x24) = 0;
    server_packet_field<std::uint8_t>(child, 0x48) = flags & 0xEFu;
}
}
