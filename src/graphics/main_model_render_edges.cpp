#include "main_model_render_preparation.h"
#include "core/game_server_phase_service.h"
#include "core/task_clock_math.h"
#include "physics/track_coordinates.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using core::server_phase_margin_006f3fe8;

// Readable math behind the native16-byte packet and the preserved incoming EDX.
static std::uint64_t __cdecl build_edge_packet(volatile std::uint32_t* incoming, volatile std::uint32_t* packet, std::uint32_t incoming_ebx) {
    auto* direction = reinterpret_cast<void*>(incoming[4]);
    std::uint16_t status;
    __asm {
        mov ecx, direction
        fld dword ptr [ecx + 8]
        fld dword ptr [ecx + 4]
        fld dword ptr [ecx]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld st(3)
        fmul st(0), st(4)
        faddp st(1), st(0)
        fsqrt
        fstp st(3)
        fstp st(0)
        fstp st(0)
        fcom dword ptr [server_phase_margin_006f3fe8]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) != 0) {
        __asm fstp st(0)
        return 0;
    }
    __asm {fld dword ptr [track_one_006e97d8]
        fdiv st(0), st(1)}
    auto* frame = reinterpret_cast<void*>(incoming[0]);
    packet[-1] = incoming_ebx;
    std::uint32_t saved_ebx;
    __asm {
        mov edx, incoming
        mov edi, packet
        mov ecx, direction
        mov eax, frame
        fstp dword ptr [edx + 10h]
        fstp st(0)
        fld dword ptr [eax + 24h]
        fmul dword ptr [ecx + 4]
        fld dword ptr [eax + 28h]
        fmul dword ptr [ecx]
        fsubp st(1), st(0)
        fstp dword ptr [edi + 0Ch]
        fld dword ptr [eax + 28h]
        fmul dword ptr [ecx + 8]
        fld dword ptr [eax + 2Ch]
        fmul dword ptr [ecx + 4]
        fsubp st(1), st(0)
        fstp dword ptr [edi + 4]
        fld dword ptr [eax + 2Ch]
        fmul dword ptr [ecx]
        fld dword ptr [eax + 24h]
        fmul dword ptr [ecx + 8]
        fsubp st(1), st(0)
        fstp dword ptr [edi + 8]
        fld dword ptr [eax + 58h]
        fmul dword ptr [ecx]
        fld dword ptr [eax + 70h]
        fmul dword ptr [ecx + 8]
        faddp st(1), st(0)
        fld dword ptr [eax + 64h]
        fmul dword ptr [ecx + 4]
        faddp st(1), st(0)
        fmul dword ptr [edx + 10h]
        fstp dword ptr [edx]
        mov eax, [edx]
        and eax, 7FFFFFFFh
        mov [edi], eax
        fld dword ptr [edi]
        fadd dword ptr [track_one_006e97d8]
        lea eax, [edi + 4]
        fmul dword ptr [edx + 4]
        fmul dword ptr [edx + 10h]
        mov [edx + 10h], eax
        fmul dword ptr [track_half_006ea44c]
        fld dword ptr [edi + 4]
        fmul st(0), st(1)
        fstp dword ptr [edi + 4]
        fld dword ptr [edi + 8]
        fmul st(0), st(1)
        fstp dword ptr [edi + 8]
        fld dword ptr [edi + 0Ch]
        fmul st(0), st(1)
        fstp dword ptr [edi + 0Ch]
        fstp st(0)
        mov eax, [edx + 8]
        mov ebx, [edx + 0Ch]
        mov ecx, [edx + 10h]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
        mov ecx, [edx + 0Ch]
        mov eax, [edx + 8]
        mov esi, [edi - 4]
        mov saved_ebx, esi
        fld dword ptr [ecx]
        fsub dword ptr [edi + 4]
        fstp dword ptr [eax + 0Ch]
        fld dword ptr [ecx + 4]
        fsub dword ptr [edi + 8]
        fstp dword ptr [eax + 10h]
        fld dword ptr [ecx + 8]
        fsub dword ptr [edi + 0Ch]
        fstp dword ptr [eax + 14h]
    }
    return (std::uint64_t{1} << 32) | saved_ebx;
}

// NR2003.exe 0054D430..0054D570. EDX survives this native math entry in every path.
__declspec(naked) void __cdecl build_model_render_edge_0054d430(void*, std::uint32_t, void*, void*, void*) {
    __asm {
        sub esp, 10h
        sub esp, 10h
        mov [esp], edx
        lea eax, [esp + 24h]
        lea ecx, [esp + 10h]
        push ebx
        push ecx
        push eax
        call build_edge_packet
        add esp, 0Ch
        test edx, edx
        jz edge_no_saved_ebx
        mov ebx, eax
    edge_no_saved_ebx:
        mov edx, [esp]
        add esp, 20h
        ret
    }
}

// NR2003.exe 0054D400..0054D42B. Five child words stay pending until both late reads.
__declspec(noinline) void __cdecl write_model_render_edge_0054d400(
    void*, std::uint32_t, void*, void*, void*, void*, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    __asm {
        mov ebx, incoming
        mov eax, [ebx + 14h]
        mov ecx, [ebx + 10h]
        mov edx, [ebx + 8]
        push eax
        mov eax, [ebx + 4]
        push ecx
        mov ecx, [ebx]
        push edx
        push eax
        push ecx
        call build_model_render_edge_0054d430
        mov ebx, incoming
        fld dword ptr [ebx + 18h]
        mov edx, [ebx + 0Ch]
        add esp, 14h
        fstp dword ptr [edx]
    }
}

// Readable continuation around the two native child packets. The eight-byte pair is supplied by the outer entry.
static void __cdecl update_edge_packet(volatile std::uint32_t* incoming, volatile std::uint32_t* pair) {
    const auto captured_velocity = incoming[5];
    const auto captured_position = incoming[4];
    const auto captured_width = incoming[1];
    auto* node = reinterpret_cast<std::uint8_t*>(incoming[2]);
    auto* next = node + 0x18;
    __asm {
        mov ebx, incoming
        mov eax, captured_velocity
        mov ecx, captured_position
        mov edx, captured_width
        push eax
        push ecx
        push next
        push edx
        mov edx, [ebx]
        push edx
        call build_model_render_edge_0054d430
    }
    void* previous;
    __asm {
        mov ebx, incoming
        mov eax, [ebx + 0Ch]
        mov previous, eax
        mov ecx, [ebx + 18h]
        mov edx, [edx + 3Ch]
        mov edi, pair
        mov [edi + 4], ecx
        mov eax, [eax]
        mov [edi], eax
        mov eax, [ebx + 1Ch]
        push eax
        push edi
        push edx
        push node
        call submit_model_render_quad_005b5800
    }
    const auto x = *reinterpret_cast<volatile std::uint32_t*>(next);
    const auto y = *reinterpret_cast<volatile std::uint32_t*>(next + 4);
    __asm add esp, 24h
    *reinterpret_cast<volatile std::uint32_t*>(node) = x;
    const auto z = *reinterpret_cast<volatile std::uint32_t*>(next + 8);
    *reinterpret_cast<volatile std::uint32_t*>(node + 4) = y;
    *reinterpret_cast<volatile std::uint32_t*>(node + 8) = z;
    const auto second_x = *reinterpret_cast<volatile std::uint32_t*>(node + 0x24);
    *reinterpret_cast<volatile std::uint32_t*>(node + 0xC) = second_x;
    const auto strength = incoming[6];
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x10) = *reinterpret_cast<volatile std::uint32_t*>(node + 0x28);
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x14) = *reinterpret_cast<volatile std::uint32_t*>(node + 0x2C);
    *reinterpret_cast<volatile std::uint32_t*>(previous) = strength;
}

// NR2003.exe 0054D580..0054D604. Keep its exposed two-word pair at entry ESP minus eight.
__declspec(naked) void __cdecl update_model_render_edge_0054d580(
    void*, std::uint32_t, void*, void*, void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 8
        lea eax, [esp + 0Ch]
        lea edx, [esp]
        push edx
        push eax
        call update_edge_packet
        add esp, 8
        add esp, 8
        ret
    }
}

// Readable packed writer behind the original56-byte frame. Three tail bytes stay untouched.
static void __cdecl submit_quad_packet(volatile std::uint32_t* incoming, volatile std::uint8_t* packet, std::uint32_t enabled) {
    if ((enabled & 0xFFu) == 0) return;
    auto* values = reinterpret_cast<void*>(incoming[2]);
    __asm {
        mov esi, values
        fld dword ptr [esi]
        fmul dword ptr [preparation_literal_006ee4d0]
        call core::ftol_006c5018
        mov bl, al
        mov esi, values
        fld dword ptr [esi + 4]
        fmul dword ptr [preparation_literal_006ee4d0]
        call core::ftol_006c5018
        mov edi, incoming
        mov [edi + 9], al
        mov eax, [edi]
        mov ecx, eax
        mov edi, packet
        mov [edi + 0Ch], bl
        mov [edi + 19h], bl
        mov edx, [ecx]
        mov [edi], edx
        mov edx, [ecx + 4]
        mov [edi + 4], edx
        lea edx, [eax + 0Ch]
        mov ecx, [ecx + 8]
        mov [edi + 8], ecx
        mov ecx, [edx]
        mov [edi + 0Dh], ecx
        mov ecx, [edx + 4]
        mov [edi + 11h], ecx
        lea ecx, [eax + 24h]
        mov edx, [edx + 8]
        add eax, 18h
        mov [edi + 15h], edx
        mov edx, [ecx]
        mov [edi + 1Ah], edx
        mov edx, [ecx + 4]
        mov [edi + 1Eh], edx
        mov edx, [eax]
        mov ecx, [ecx + 8]
        mov [edi + 27h], edx
        mov [edi + 22h], ecx
        mov ecx, [eax + 4]
        mov [edi + 2Bh], ecx
        mov edx, [eax + 8]
        mov esi, incoming
        mov al, [esi + 9]
        mov [edi + 26h], al
        mov [edi + 33h], al
        mov al, [esi + 0Ch]
        mov [edi + 2Fh], edx
        mov [edi + 34h], al
    }
    reinterpret_cast<ModelRenderQuadQueue*>(preparation_state_00e85580)->append_005b5290(const_cast<std::uint8_t*>(packet));
}

// NR2003.exe 005B5800..005B58C6. The original queue receives the exact entry-relative packed payload.
__declspec(naked) void __cdecl submit_model_render_quad_005b5800(void*, std::uint32_t, void*, std::uint32_t) {
    __asm {
        mov al, byte ptr [preparation_state_007522b8]
        sub esp, 38h
        movzx ecx, al
        lea eax, [esp + 3Ch]
        lea edx, [esp]
        push ecx
        push edx
        push eax
        call submit_quad_packet
        add esp, 0Ch
        add esp, 38h
        ret
    }
}
}
#pragma optimize("", on)
