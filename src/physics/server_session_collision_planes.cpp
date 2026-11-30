#include "../core/protected_integer_lifecycle_internal.h"
#include "../core/session_model_geometry.h"
#include "../menus/audio_backend_dispatch.h"
#include "track_coordinates.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "../core/recorded_model_activation.h"
#include "../runtime/rts_startup.h"

namespace nr2003::physics {
void __fastcall collision_no_update_004348d0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall collision_no_remove_004348c0(void*, void*, std::uint32_t);
void __fastcall collision_no_contacts_00434860(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
}

namespace nr2003::server {
void __cdecl pure_call_006c45d0();
extern const std::uint32_t session_collision_base_table_006ed630[6];
extern const std::uint32_t plane_base_table_006ed620[4];
extern std::uint8_t* track_segments_00bce7a4;
void __cdecl normalize_track_vector_005f6580(float *);
void __fastcall transform_collision_query_part_00516dda(void*, void*, const void*);
void* __fastcall query_part_value_00519260(void*, void*, void*);
void* __fastcall delete_collision_query_part_005192b0(void*, void*, std::uint32_t);
void* __fastcall delete_collision_query_part_00519290(void*, void*, std::uint32_t);
void* __fastcall delete_collision_query_part_00519270(void*, void*, std::uint32_t);
void* __fastcall delete_collision_query_part_00519230(void*, void*, std::uint32_t);
void* __fastcall delete_collision_query_part_00519210(void*, void*, std::uint32_t);
extern const void* const collision_query_part_table_006f36b8[4];
extern const void* const collision_query_part_table_006f36c8[4];
extern const void* const collision_query_part_table_006f36d8[4];
extern const void* const collision_query_part_table_006f36e8[4];
extern const void* const collision_query_part_table_006f36f8[4];
}
#else
#include "../core/background_state_release.h"
#include "../core/physical_model_contact_pass.h"
#include "../menus/sound_curves.h"
#include "session_collision_link_lifetime.h"
#include "session_collision_primitive_delete.h"
#include "track_links.h"

namespace nr2003::physics::main_collision_primitives {
void __fastcall collision_no_contacts_00434860(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
}
#endif

namespace SESSION_MODEL_NAMESPACE {
using core::integer_lifecycle_detail::word;
using menus::transform_listener_vector_005f6dc0;
using nr::physics::track_half_006ea44c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_three_halves_006ea494;
using nr::physics::track_zero_006ea454;

#if defined(NR2003_SERVER_FOREGROUND)
using model_bank_property_detail::bank_negative_one_006e94a8;
#else
using menus::exponential_curve_negative_one_006ea4a8;
using physics::collision_base_table_006ee630;
using physics::collision_part_base_table_006ee620;
using nr::physics::normalize_track_vector_005f6a70;
using nr::physics::track_segments_00bcf734;
#endif

namespace {
using Word = std::uint32_t;
static_assert(sizeof(Word) == sizeof(void*));


__forceinline void* delete_with_base(void* object, const Word& flags, const void* base) {
    const auto mode = reinterpret_cast<const volatile std::uint8_t&>(flags);
    word(object) = reinterpret_cast<Word>(base);
    if (mode & 1u) SESSION_MODEL_PROFILE(memory_free_005cfccc, ::_memFree)(object);
    return object;
}

void* __fastcall delete_plane_00434820(void* plane, void*, Word flags) {
    return delete_with_base(plane, flags,
        SESSION_MODEL_PROFILE(collision_part_base_table_006ee620, plane_base_table_006ed620));
}

void* __fastcall delete_holder_004348a0(void* holder, void*, Word flags) {
    return delete_with_base(holder, flags,
        SESSION_MODEL_PROFILE(collision_base_table_006ee630, session_collision_base_table_006ed630));
}

#if defined(NR2003_SERVER_FOREGROUND)
void* __fastcall delete_plane_base_00434840(void* plane, void*, Word flags) {
    return delete_with_base(plane, flags, plane_base_table_006ed620);
}

void* __fastcall delete_holder_base_004348e0(void* holder, void*, Word flags) {
    return delete_with_base(holder, flags, session_collision_base_table_006ed630);
}
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 005172CA. Store each result as a 32-bit float and return the matrix.
__declspec(naked) const float* __fastcall
transform_contact_part_plane_005172ca(void*, void*, const float*) {
    __asm {
        mov eax, [esp+4]
        fld dword ptr [eax+0Ch]
        fmul dword ptr [ecx+34h]
        fld dword ptr [eax+18h]
        fmul dword ptr [ecx+38h]
        faddp st(1), st(0)
        fld dword ptr [ecx+30h]
        fmul dword ptr [eax]
        faddp st(1), st(0)
        fstp dword ptr [ecx+8]

        fld dword ptr [eax+10h]
        fmul dword ptr [ecx+34h]
        fld dword ptr [eax+4]
        fmul dword ptr [ecx+30h]
        faddp st(1), st(0)
        fld dword ptr [eax+1Ch]
        fmul dword ptr [ecx+38h]
        faddp st(1), st(0)
        fstp dword ptr [ecx+0Ch]

        fld dword ptr [eax+14h]
        fmul dword ptr [ecx+34h]
        fld dword ptr [eax+8]
        fmul dword ptr [ecx+30h]
        faddp st(1), st(0)
        fld dword ptr [eax+20h]
        fmul dword ptr [ecx+38h]
        faddp st(1), st(0)
        fstp dword ptr [ecx+10h]

        fld dword ptr [eax+28h]
        fmul dword ptr [ecx+34h]
        fld dword ptr [eax+24h]
        fmul dword ptr [ecx+30h]
        faddp st(1), st(0)
        fld dword ptr [eax+2Ch]
        fmul dword ptr [ecx+38h]
        faddp st(1), st(0)
        fadd dword ptr [ecx+3Ch]
        fstp dword ptr [ecx+14h]
        ret 4
    }
}

// Main 005197C0. Pass only the first stack argument to the transform.
const float* __fastcall forward_contact_part_transform_005197c0(
    void* part, void* unused_edx, const float* matrix, Word, Word) {
    return transform_contact_part_plane_005172ca(part, unused_edx, matrix);
}

// Main 00519750. Return the address of the stored plane coefficients.
void* __fastcall contact_part_plane_coefficients_00519750(void* part, void*, Word) {
    return static_cast<unsigned char*>(part) + 0x30;
}
#endif

// The arithmetic stays on x87 through each final float store. In particular,
// the first component uses (y + z) + x, unlike the other transform columns.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(transform_plane_00575560, transform_plane_00575070)(void*, void*, const float*) {
    __asm {
        mov eax, [esp+4]
        fld dword ptr [eax+0Ch]
        fmul dword ptr [ecx+44h]
        fld dword ptr [eax+18h]
        fmul dword ptr [ecx+48h]
        faddp st(1), st(0)
        fld dword ptr [ecx+40h]
        fmul dword ptr [eax]
        faddp st(1), st(0)
        fstp dword ptr [ecx+8]

        fld dword ptr [eax+10h]
        fmul dword ptr [ecx+44h]
        fld dword ptr [eax+4]
        fmul dword ptr [ecx+40h]
        faddp st(1), st(0)
        fld dword ptr [eax+1Ch]
        fmul dword ptr [ecx+48h]
        faddp st(1), st(0)
        fstp dword ptr [ecx+0Ch]

        fld dword ptr [eax+14h]
        fmul dword ptr [ecx+44h]
        fld dword ptr [eax+8]
        fmul dword ptr [ecx+40h]
        faddp st(1), st(0)
        fld dword ptr [eax+20h]
        fmul dword ptr [ecx+48h]
        faddp st(1), st(0)
        fstp dword ptr [ecx+10h]

        fld dword ptr [eax+28h]
        fmul dword ptr [ecx+44h]
        fld dword ptr [eax+24h]
        fmul dword ptr [ecx+40h]
        faddp st(1), st(0)
        fld dword ptr [eax+2Ch]
        fmul dword ptr [ecx+48h]
        mov dword ptr [ecx+50h], 0
        faddp st(1), st(0)
        fadd dword ptr [ecx+4Ch]
        fstp dword ptr [ecx+14h]
        ret 4
    }
}

// Both wrappers forward the callee's result without converting it. The
// holder inserts an uninitialized three-word output buffer before arg 3.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(update_plane_005755e0, update_plane_005750f0)(void*, void*, const float*, Word, Word) {
    __asm {
        mov edx, [esp+4]
        mov eax, [ecx]
        push edx
        call dword ptr [eax+8]
        ret 0Ch
    }
}
} // namespace

__declspec(naked) std::uint8_t __fastcall query_holder_00434870(void*, void*, Word, Word, Word) {
    __asm {
        mov edx, [esp+0Ch]
        sub esp, 0Ch
        mov eax, [ecx]
        push edx
        lea edx, [esp+4]
        push edx
        mov edx, [esp+1Ch]
        push edx
        mov edx, [esp+1Ch]
        push edx
        call dword ptr [eax+8]
        add esp, 0Ch
        ret 0Ch
    }
}

namespace {

__declspec(naked) float* __fastcall
SESSION_MODEL_PROFILE(cache_plane_005755f0, cache_plane_00575100)(void*, void*, const unsigned char*) {
    __asm {
        sub esp, 0Ch
        push esi
        mov esi, ecx
        mov eax, [esi+50h]
        test eax, eax
        jnz cached

        push ebx
        push edi
        mov edi, [esp+1Ch]
        lea ecx, [esp+0Ch]
        lea eax, [edi+98h]
        lea ebx, [edi+0F0h]
        push eax
        push ebx
        push ecx
        // Server 005F68D0 and Main 005F6DC0 have the same projection body.
        call transform_listener_vector_005f6dc0
        fld dword ptr [esp+18h]
        fmul dword ptr [SESSION_MODEL_PROFILE(exponential_curve_negative_one_006ea4a8, bank_negative_one_006e94a8)]
        fld dword ptr [esp+1Ch]
        fmul dword ptr [SESSION_MODEL_PROFILE(exponential_curve_negative_one_006ea4a8, bank_negative_one_006e94a8)]
        fld dword ptr [esp+20h]
        fmul dword ptr [SESSION_MODEL_PROFILE(exponential_curve_negative_one_006ea4a8, bank_negative_one_006e94a8)]

        fld dword ptr [edi+0F4h]
        fmul dword ptr [esi+44h]
        fld dword ptr [edi+0F8h]
        fmul dword ptr [esi+48h]
        add esp, 0Ch
        faddp st(1), st(0)
        fld dword ptr [ebx]
        fmul dword ptr [esi+40h]
        faddp st(1), st(0)
        fstp dword ptr [esi+30h]

        fld dword ptr [edi+100h]
        fmul dword ptr [esi+44h]
        fld dword ptr [edi+104h]
        fmul dword ptr [esi+48h]
        faddp st(1), st(0)
        fld dword ptr [edi+0FCh]
        fmul dword ptr [esi+40h]
        faddp st(1), st(0)
        fstp dword ptr [esi+34h]

        fld dword ptr [edi+10Ch]
        fmul dword ptr [esi+44h]
        fld dword ptr [edi+110h]
        fmul dword ptr [esi+48h]
        faddp st(1), st(0)
        fld dword ptr [edi+108h]
        fmul dword ptr [esi+40h]
        pop edi
        mov dword ptr [esi+50h], 1
        pop ebx
        faddp st(1), st(0)
        fstp dword ptr [esi+38h]

        fmul dword ptr [esi+48h]
        fxch st(1)
        fmul dword ptr [esi+44h]
        faddp st(1), st(0)
        fxch st(1)
        fmul dword ptr [esi+40h]
        faddp st(1), st(0)
        fadd dword ptr [esi+4Ch]
        fstp dword ptr [esi+3Ch]

    cached:
        lea eax, [esi+30h]
        pop esi
        add esp, 0Ch
        ret 4
    }
}
} // namespace

// This holder variant never reports a hit; the native result is AL only.
__declspec(naked) std::uint8_t __fastcall
SESSION_MODEL_PROFILE(holder_has_hit_005756d0, holder_has_hit_005751e0)(void*, void*, Word, Word, void*, Word) {
    __asm {
        xor al, al
        ret 10h
    }
}

// Load each link after updating its node, and dispatch with the child as
// ECX and only the native thiscall arguments on the stack.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(set_holder_id_005756e0, set_holder_id_005751f0)(void*, void*, Word) {
    __asm {
        mov eax, [ecx+10h]
        push esi
        push edi
        mov edi, [esp+0Ch]
        test eax, eax
        jz children
    planes:
        mov [eax+1Ch], edi
        mov eax, [eax+18h]
        test eax, eax
        jnz planes
    children:
        mov esi, [ecx+0Ch]
        test esi, esi
        jz done
    child:
        mov eax, [esi]
        push edi
        mov ecx, esi
        call dword ptr [eax+10h]
        mov esi, [esi+8]
        test esi, esi
        jnz child
    done:
        pop edi
        pop esi
        ret 4
    }
}

__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(set_holder_contact_00575720, set_holder_contact_00575230)(void*, void*, Word, const Word*, Word) {
    __asm {
        mov eax, [ecx+10h]
        push ebx
        mov ebx, [esp+10h]
        push ebp
        mov ebp, [esp+0Ch]
        push esi
        push edi
        mov edi, [esp+18h]
        test eax, eax
        jz children
    planes:
        mov [eax+1Ch], ebp
        mov edx, [edi]
        mov [eax+20h], edx
        mov edx, [edi+4]
        mov [eax+24h], edx
        mov edx, [edi+8]
        mov [eax+28h], edx
        mov [eax+2Ch], ebx
        mov eax, [eax+18h]
        test eax, eax
        jnz planes
    children:
        mov esi, [ecx+0Ch]
        test esi, esi
        jz done
    child:
        mov eax, [esi]
        push ebx
        push edi
        push ebp
        mov ecx, esi
        call dword ptr [eax+0Ch]
        mov esi, [esi+8]
        test esi, esi
        jnz child
    done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 0Ch
    }
}

// Keep the original stack homes, x87 operation order and status-word branches.
// Main 0051718A–005171F6, Server 00516C9A–00516D06. Kinds 0 and 1
// store their local plane one word later than kinds 2 through 5.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(transform_contact_part_plane_0051718a, transform_collision_query_part_00516c9a)(
    void *, void *, const void *) {
  __asm {
        mov eax, dword ptr [esp + 0x4]
        fld dword ptr [eax + 0xc]
        fmul dword ptr [ecx + 0x38]
        fld dword ptr [eax + 0x18]
        fmul dword ptr [ecx + 0x3c]
        faddp st(1), st(0)
        fld dword ptr [ecx + 0x34]
        fmul dword ptr [eax]
        faddp st(1), st(0)
        fstp dword ptr [ecx + 0x8]
        fld dword ptr [eax + 0x10]
        fmul dword ptr [ecx + 0x38]
        fld dword ptr [eax + 0x4]
        fmul dword ptr [ecx + 0x34]
        faddp st(1), st(0)
        fld dword ptr [eax + 0x1c]
        fmul dword ptr [ecx + 0x3c]
        faddp st(1), st(0)
        fstp dword ptr [ecx + 0xc]
        fld dword ptr [eax + 0x14]
        fmul dword ptr [ecx + 0x38]
        fld dword ptr [eax + 0x8]
        fmul dword ptr [ecx + 0x34]
        faddp st(1), st(0)
        fld dword ptr [eax + 0x20]
        fmul dword ptr [ecx + 0x3c]
        faddp st(1), st(0)
        fstp dword ptr [ecx + 0x10]
        fld dword ptr [eax + 0x28]
        fmul dword ptr [ecx + 0x38]
        fld dword ptr [eax + 0x24]
        fmul dword ptr [ecx + 0x34]
        faddp st(1), st(0)
        fld dword ptr [eax + 0x2c]
        fmul dword ptr [ecx + 0x3c]
        faddp st(1), st(0)
        fadd dword ptr [ecx + 0x40]
        fstp dword ptr [ecx + 0x14]
        ret 0x4
  }
}

// Kind 1: Main 0051892A–00518BE0, Server 0051843A–005186F0.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_0051892a, update_collision_query_part_0051843a)(
    void *, void *, const void *, Word, Word) {
  __asm {
        sub esp, 0x20
        mov eax, dword ptr [ecx + 0x44]
        push esi
        mov esi, dword ptr [eax + 0x14]
        mov edx, esi
        shl edx, 0x4
        add edx, esi
        fld dword ptr [eax + 0x18]
        lea edx, [edx + 4 * edx]
        fld st(0)
        lea esi, [esi + 4 * edx]
        mov edx, dword ptr [SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4)]
        shl esi, 0x4
        add esi, edx
        mov edx, dword ptr [eax + 0x1c]
        mov dword ptr [esp + 0x8], edx
        mov edx, dword ptr [eax + 0x20]
        mov dword ptr [esp + 0x1c], edx
        mov edx, dword ptr [eax + 0x24]
        mov dword ptr [esp + 0x18], edx
        mov edx, dword ptr [eax + 0x38]
        mov dword ptr [ecx + 0x4], edx
        mov edx, dword ptr [ecx + 0x30]
        lea edx, [edx + 8 * edx]
        fmul dword ptr [esi + 8 * edx + 0x74]
        lea edx, [esi + 8 * edx + 0x68]
        fadd dword ptr [edx + 0x8]
        fdivr dword ptr [track_one_006e97d8]
        fld st(1)
        fmul dword ptr [edx + 0x4]
        fadd dword ptr [edx]
        fstp dword ptr [esp + 0xc]
        fld dword ptr [esp + 0x8]
        fsub dword ptr [esp + 0xc]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x10]
        fld st(1)
        fmul dword ptr [edx + 0x30]
        fadd dword ptr [edx + 0x34]
        fmul st(0), st(2)
        fadd dword ptr [edx + 0x38]
        fmul st(0), st(2)
        fadd dword ptr [edx + 0x3c]
        fld st(2)
        fmul dword ptr [edx + 0x18]
        fadd dword ptr [edx + 0x1c]
        fmul st(0), st(3)
        fadd dword ptr [edx + 0x20]
        fmul st(0), st(3)
        fadd dword ptr [edx + 0x24]
        fld st(1)
        fmul dword ptr [esp + 0x10]
        faddp st(1), st(0)
        fadd dword ptr [eax + 0x34]
        fstp dword ptr [esp + 0x20]
        fmul st(0), st(1)
        fchs
        fstp dword ptr [esp + 0x4]
        fstp st(0)
        fld st(0)
        fmul dword ptr [edx + 0x4c]
        fadd dword ptr [edx + 0x48]
        fstp dword ptr [esp + 0x14]
        fld dword ptr [esp + 0x8]
        fcomp dword ptr [esp + 0x14]
        fnstsw ax
        and eax, 0x100
        jne loc_51855c
        cmp dword ptr [esi], 0x1
        jne loc_518510
        fld dword ptr [esi + 0xc]
        jmp loc_518520
    loc_518510:
        fld dword ptr [esi + 0x44]
        fsub dword ptr [esp + 0x14]
        fmul dword ptr [esi + 0x50]
        fdivr dword ptr [track_one_006e97d8]
    loc_518520:
        fld st(1)
        fmul dword ptr [edx + 0x88]
        fadd dword ptr [edx + 0x8c]
        fmul st(0), st(2)
        fadd dword ptr [edx + 0x80]
        fmul dword ptr [track_zero_006ea454]
        fld st(2)
        fmul dword ptr [edx + 0x70]
        fadd dword ptr [edx + 0x74]
        fmul st(0), st(3)
        fadd dword ptr [edx + 0x68]
        faddp st(1), st(0)
        fld dword ptr [edx + 0x54]
        fmul dword ptr [track_zero_006ea454]
        fadd dword ptr [edx + 0x4c]
        jmp loc_5185f8
    loc_51855c:
        fld dword ptr [esp + 0x8]
        fcomp dword ptr [esp + 0xc]
        fnstsw ax
        test ah, 0x41
        mov eax, dword ptr [esi]
        jp loc_5185b4
        cmp eax, 0x1
        jne loc_518577
        fld dword ptr [esi + 0xc]
        jmp loc_518587
    loc_518577:
        fld dword ptr [esi + 0x44]
        fsub dword ptr [esp + 0xc]
        fmul dword ptr [esi + 0x50]
        fdivr dword ptr [track_one_006e97d8]
    loc_518587:
        fld st(1)
        fmul dword ptr [edx + 0x40]
        fadd dword ptr [edx + 0x44]
        fmul st(0), st(2)
        fadd dword ptr [edx + 0x38]
        fmul dword ptr [track_zero_006ea454]
        fld st(2)
        fmul dword ptr [edx + 0x28]
        fadd dword ptr [edx + 0x2c]
        fmul st(0), st(3)
        fadd dword ptr [edx + 0x20]
        faddp st(1), st(0)
        fld dword ptr [edx + 0xc]
        fmul dword ptr [track_zero_006ea454]
        jmp loc_5185f5
    loc_5185b4:
        cmp eax, 0x1
        jne loc_5185be
        fld dword ptr [esi + 0xc]
        jmp loc_5185ce
    loc_5185be:
        fld dword ptr [esi + 0x44]
        fsub dword ptr [esp + 0x8]
        fmul dword ptr [esi + 0x50]
        fdivr dword ptr [track_one_006e97d8]
    loc_5185ce:
        fld st(1)
        fmul dword ptr [edx + 0x40]
        fadd dword ptr [edx + 0x44]
        fmul st(0), st(2)
        fadd dword ptr [edx + 0x38]
        fmul dword ptr [esp + 0x10]
        fld st(2)
        fmul dword ptr [edx + 0x28]
        fadd dword ptr [edx + 0x2c]
        fmul st(0), st(3)
        fadd dword ptr [edx + 0x20]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x10]
        fmul dword ptr [edx + 0xc]
    loc_5185f5:
        fadd dword ptr [edx + 0x4]
    loc_5185f8:
        fmul dword ptr [esp + 0x4]
        mov edx, 0xbe7ffffd
        faddp st(1), st(0)
        fmul st(0), st(1)
        fchs
        fstp st(2)
        fstp st(0)
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(1)
        fld dword ptr [esp + 0x4]
        fmul dword ptr [esp + 0x18]
        fsubp st(1), st(0)
        fst dword ptr [ecx + 0x34]
        fxch st(1)
        fmul dword ptr [esp + 0x18]
        fld dword ptr [esp + 0x4]
        fmul dword ptr [esp + 0x1c]
        faddp st(1), st(0)
        fstp dword ptr [esp + 0x8]
        fld dword ptr [esp + 0x8]
        fmul dword ptr [esp + 0x8]
        fld st(1)
        fmul st(0), st(2)
        mov eax, dword ptr [esp + 0x8]
        mov dword ptr [ecx + 0x38], eax
        faddp st(1), st(0)
        fadd dword ptr [track_one_006e97d8]
        fstp dword ptr [esp + 0x1c]
        mov eax, dword ptr [esp + 0x1c]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [track_half_006ea44c]
        sub edx, eax
        shr edx, 1
        mov dword ptr [esp + 0x10], edx
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esp + 0x10]
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 0x10]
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
        fxch st(1)
        fmul st(0), st(1)
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x4]
        mov eax, dword ptr [esp + 0x4]
        fstp st(0)
        fmul dword ptr [esp + 0x4]
        mov dword ptr [ecx + 0x3c], eax
        mov eax, dword ptr [esp + 0x2c]
        fst dword ptr [ecx + 0x34]
        fld dword ptr [esp + 0x8]
        fmul dword ptr [esp + 0x4]
        fst dword ptr [ecx + 0x38]
        fmul dword ptr [eax + 0x4]
        fxch st(1)
        fmul dword ptr [eax]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x4]
        fmul dword ptr [esp + 0x20]
        faddp st(1), st(0)
        fchs
        fstp dword ptr [ecx + 0x40]
        mov edx, dword ptr [esp + 0x28]
        push edx
        call SESSION_MODEL_PROFILE(transform_contact_part_plane_0051718a, transform_collision_query_part_00516c9a)
        pop esi
        add esp, 0x20
        ret 0xc
  }
}

// Kind 0: Main 00518BEA–00518D03, Server 005186FA–00518813. Normalize the lateral plane.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_00518bea, update_collision_query_part_005186fa)(
    void *, void *, const void *, Word, Word) {
  __asm {
        sub esp, 0xc
        push esi
        mov esi, ecx
        push edi
        mov ecx, dword ptr [esi + 0x44]
        mov edx, dword ptr [ecx + 0x14]
        mov edi, dword ptr [ecx + 0x18]
        mov eax, edx
        mov dword ptr [esp + 0xc], edi
        shl eax, 0x4
        add eax, edx
        fld dword ptr [esp + 0xc]
        lea eax, [eax + 4 * eax]
        lea eax, [edx + 4 * eax]
        mov edx, dword ptr [SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4)]
        shl eax, 0x4
        add eax, edx
        mov edx, dword ptr [esi + 0x30]
        lea edx, [edx + 8 * edx]
        fmul dword ptr [eax + 8 * edx + 0x6c]
        lea edx, [eax + 8 * edx + 0x68]
        fadd dword ptr [edx]
        fstp dword ptr [esp + 0x8]
        fld dword ptr [ecx + 0x20]
        fld dword ptr [ecx + 0x24]
        mov ecx, dword ptr [eax]
        cmp ecx, 0x1
        jne loc_51877b
        fld st(1)
        fmul dword ptr [eax + 0x8]
        fmul dword ptr [esp + 0xc]
        fld dword ptr [esp + 0x8]
        fmul dword ptr [eax + 0x40]
        faddp st(1), st(0)
        fadd dword ptr [eax + 0x30]
        fstp dword ptr [esp + 0x10]
        fld st(0)
        fmul dword ptr [eax + 0x8]
        fmul dword ptr [esp + 0xc]
        fld dword ptr [esp + 0x8]
        fmul dword ptr [eax + 0x44]
        faddp st(1), st(0)
        fadd dword ptr [eax + 0x34]
        jmp loc_518792
    loc_51877b:
        fld dword ptr [eax + 0x44]
        fsub dword ptr [esp + 0x8]
        fld st(0)
        fmul st(0), st(2)
        fadd dword ptr [eax + 0x30]
        fstp dword ptr [esp + 0x10]
        fmul st(0), st(2)
        fsubr dword ptr [eax + 0x34]
    loc_518792:
        fstp dword ptr [esp + 0xc]
        cmp ecx, 0x1
        jne loc_5187a0
        fld dword ptr [eax + 0xc]
        jmp loc_5187b0
    loc_5187a0:
        fld dword ptr [eax + 0x44]
        fsub dword ptr [esp + 0x8]
        fmul dword ptr [eax + 0x50]
        fdivr dword ptr [track_one_006e97d8]
    loc_5187b0:
        fmul dword ptr [edx + 0x4]
        mov eax, dword ptr [esi + 0x48]
        lea edi, [esi + 0x34]
        test eax, eax
        fld st(0)
        fmul st(0), st(3)
        je loc_5187cd
        fchs
        fsub st(0), st(2)
        fstp dword ptr [edi]
        fmul st(0), st(1)
        fsubr st(0), st(2)
        jmp loc_5187d5
    loc_5187cd:
        fadd st(0), st(2)
        fstp dword ptr [edi]
        fmul st(0), st(1)
        fsub st(0), st(2)
    loc_5187d5:
        fstp dword ptr [esi + 0x38]
        push edi
        mov dword ptr [esi + 0x3c], 0x0
        fstp st(0)
        fstp st(0)
        call SESSION_MODEL_PROFILE(normalize_track_vector_005f6a70, normalize_track_vector_005f6580)
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esi + 0x38]
        fld dword ptr [esp + 0x14]
        fmul dword ptr [edi]
        mov eax, dword ptr [esp + 0x1c]
        add esp, 0x4
        mov ecx, esi
        faddp st(1), st(0)
        push eax
        fchs
        fstp dword ptr [esi + 0x40]
        call SESSION_MODEL_PROFILE(transform_contact_part_plane_0051718a, transform_collision_query_part_00516c9a)
        pop edi
        pop esi
        add esp, 0xc
        ret 0xc
  }
}

// Kind 2: Main 00518D0A–00518F70, Server 0051881A–00518A80.
// These updates build the local plane and leave the transform's EAX intact.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_00518d0a, update_collision_query_part_0051881a)(
    void *, void *, const void *, Word, Word) {
  __asm {
        sub esp, 0x1c
        mov edx, dword ptr [ecx + 0x40]
        push esi
        mov esi, dword ptr [edx + 0x14]
        fld dword ptr [edx + 0x20]
        mov eax, esi
        mov edx, dword ptr [edx + 0x1c]
        shl eax, 0x4
        add eax, esi
        fld st(0)
        lea eax, [eax + 4 * eax]
        lea eax, [esi + 4 * eax]
        mov esi, edx
        shl esi, 0x5
        add esi, edx
        mov edx, dword ptr [SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4)]
        shl eax, 0x4
        add edx, eax
        fmul dword ptr [edx + 8 * esi + 0x930]
        lea eax, [edx + 8 * esi + 0x8d8]
        fld st(0)
        fadd dword ptr [eax + 0x5c]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul st(0), st(1)
        fadd dword ptr [eax + 0x60]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(2)
        fadd st(0), st(1)
        fxch st(1)
        fmul st(0), st(2)
        fadd dword ptr [eax + 0x64]
        fstp dword ptr [esp + 0xc]
        fmul st(0), st(1)
        fadd dword ptr [esp + 0xc]
        fld dword ptr [esp + 0xc]
        fmul st(0), st(2)
        fadd dword ptr [eax + 0x68]
        fstp dword ptr [esp + 0xc]
        fld st(1)
        fmul dword ptr [eax + 0x6c]
        fld st(0)
        fadd dword ptr [eax + 0x70]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul st(0), st(2)
        fadd dword ptr [eax + 0x74]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(3)
        fadd st(0), st(1)
        fxch st(1)
        fmul st(0), st(3)
        fadd dword ptr [eax + 0x78]
        fstp dword ptr [esp + 0x8]
        fmul st(0), st(2)
        fadd dword ptr [esp + 0x8]
        fld dword ptr [esp + 0x8]
        fmul st(0), st(3)
        fadd dword ptr [eax + 0x7c]
        fstp dword ptr [esp + 0x8]
        fld st(2)
        fmul dword ptr [eax + 0x80]
        fld st(0)
        fadd dword ptr [eax + 0x84]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul st(0), st(3)
        fadd dword ptr [eax + 0x88]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(4)
        fadd st(0), st(1)
        fxch st(1)
        fmul st(0), st(4)
        fadd dword ptr [eax + 0x8c]
        fstp dword ptr [esp + 0x4]
        fmul st(0), st(3)
        fadd dword ptr [esp + 0x4]
        fld dword ptr [esp + 0x4]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0x90]
        fstp dword ptr [esp + 0x4]
        fld st(3)
        fmul dword ptr [eax + 0xd0]
        fadd dword ptr [eax + 0xd4]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xd8]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xdc]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xe0]
        fstp dword ptr [esp + 0x10]
        fld st(3)
        fmul dword ptr [eax + 0xe4]
        fadd dword ptr [eax + 0xe8]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xec]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xf0]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xf4]
        fstp dword ptr [esp + 0x1c]
        fxch st(3)
        fmul dword ptr [eax + 0x104]
        fadd dword ptr [eax + 0x100]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(4)
        fld st(1)
        fmul st(0), st(3)
        mov eax, 0xbe7ffffd
        fsubp st(1), st(0)
        fst dword ptr [esp + 0x14]
        fstp dword ptr [ecx + 0x30]
        fmul st(0), st(2)
        fld dword ptr [esp + 0x10]
        fmul st(0), st(4)
        fsubp st(1), st(0)
        fst dword ptr [esp + 0x18]
        fstp st(3)
        fxch st(2)
        fstp dword ptr [ecx + 0x34]
        fld dword ptr [esp + 0x10]
        fmul st(0), st(2)
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(2)
        fsubp st(1), st(0)
        fstp st(2)
        fstp st(0)
        fst dword ptr [ecx + 0x38]
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [esp + 0x18]
        fmul dword ptr [esp + 0x18]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x14]
        fmul dword ptr [esp + 0x14]
        faddp st(1), st(0)
        fstp dword ptr [esp + 0x1c]
        mov esi, dword ptr [esp + 0x1c]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [track_half_006ea44c]
        sub eax, esi
        shr eax, 1
        mov dword ptr [esp + 0x10], eax
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esp + 0x10]
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 0x10]
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [track_three_halves_006ea494]
        fmulp st(1), st(0)
        mov edx, dword ptr [esp + 0x24]
        push edx
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [track_three_halves_006ea494]
        fmulp st(1), st(0)
        fld st(0)
        fmul st(0), st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul st(0), st(1)
        fxch st(1)
        fstp st(0)
        fld dword ptr [esp + 0x18]
        fmul st(0), st(1)
        fst dword ptr [esp + 0x18]
        fstp dword ptr [ecx + 0x30]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(1)
        fst dword ptr [esp + 0x20]
        fstp dword ptr [ecx + 0x34]
        fmulp st(1), st(0)
        fst dword ptr [ecx + 0x38]
        fmul dword ptr [esp + 0x8]
        fld dword ptr [esp + 0x20]
        fmul dword ptr [esp + 0xc]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x18]
        fmul dword ptr [esp + 0x10]
        faddp st(1), st(0)
        fchs
        fstp dword ptr [ecx + 0x3c]
        call SESSION_MODEL_PROFILE(transform_contact_part_plane_005172ca, transform_collision_query_part_00516dda)
        pop esi
        add esp, 0x1c
        ret 0xc
  }
}

// Kind 3: Main 00518F7A–005191FD, Server 00518A8A–00518D0D.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_00518f7a, update_collision_query_part_00518a8a)(
    void *, void *, const void *, Word, Word) {
  __asm {
        sub esp, 0x1c
        mov edx, dword ptr [ecx + 0x40]
        push esi
        mov esi, dword ptr [edx + 0x14]
        fld dword ptr [edx + 0x20]
        mov eax, esi
        mov edx, dword ptr [edx + 0x1c]
        shl eax, 0x4
        add eax, esi
        fld st(0)
        lea eax, [eax + 4 * eax]
        lea eax, [esi + 4 * eax]
        mov esi, edx
        shl esi, 0x5
        add esi, edx
        mov edx, dword ptr [SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4)]
        shl eax, 0x4
        add edx, eax
        fmul dword ptr [edx + 8 * esi + 0x96c]
        lea eax, [edx + 8 * esi + 0x8d8]
        fld st(0)
        fadd dword ptr [eax + 0x98]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul st(0), st(1)
        fadd dword ptr [eax + 0x9c]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(2)
        fadd st(0), st(1)
        fxch st(1)
        fmul st(0), st(2)
        fadd dword ptr [eax + 0xa0]
        fstp dword ptr [esp + 0xc]
        fmul st(0), st(1)
        fadd dword ptr [esp + 0xc]
        fld dword ptr [esp + 0xc]
        fmul st(0), st(2)
        fadd dword ptr [eax + 0xa4]
        fstp dword ptr [esp + 0xc]
        fld st(1)
        fmul dword ptr [eax + 0xa8]
        fld st(0)
        fadd dword ptr [eax + 0xac]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul st(0), st(2)
        fadd dword ptr [eax + 0xb0]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(3)
        fadd st(0), st(1)
        fxch st(1)
        fmul st(0), st(3)
        fadd dword ptr [eax + 0xb4]
        fstp dword ptr [esp + 0x8]
        fmul st(0), st(2)
        fadd dword ptr [esp + 0x8]
        fld dword ptr [esp + 0x8]
        fmul st(0), st(3)
        fadd dword ptr [eax + 0xb8]
        fstp dword ptr [esp + 0x8]
        fld st(2)
        fmul dword ptr [eax + 0xbc]
        fld st(0)
        fadd dword ptr [eax + 0xc0]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul st(0), st(3)
        fadd dword ptr [eax + 0xc4]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(4)
        fadd st(0), st(1)
        fxch st(1)
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xc8]
        fstp dword ptr [esp + 0x4]
        fmul st(0), st(3)
        fadd dword ptr [esp + 0x4]
        fld dword ptr [esp + 0x4]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xcc]
        fstp dword ptr [esp + 0x4]
        fld st(3)
        fmul dword ptr [eax + 0xd0]
        fadd dword ptr [eax + 0xd4]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xd8]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xdc]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xe0]
        fstp dword ptr [esp + 0x1c]
        fld st(3)
        fmul dword ptr [eax + 0xe4]
        fadd dword ptr [eax + 0xe8]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xec]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xf0]
        fmul st(0), st(4)
        fadd dword ptr [eax + 0xf4]
        fstp dword ptr [esp + 0x10]
        fxch st(3)
        fmul dword ptr [eax + 0x104]
        fadd dword ptr [eax + 0x100]
        mov eax, 0xbe7ffffd
        fld st(0)
        fmul st(0), st(2)
        fld dword ptr [esp + 0x10]
        fmul st(0), st(5)
        fsubp st(1), st(0)
        fst dword ptr [esp + 0x14]
        fstp dword ptr [ecx + 0x30]
        fld dword ptr [esp + 0x1c]
        fmulp st(4), st(0)
        fmul st(0), st(2)
        fsubp st(3), st(0)
        fxch st(2)
        fst dword ptr [esp + 0x18]
        fxch st(2)
        fxch st(2)
        fstp dword ptr [ecx + 0x34]
        fld dword ptr [esp + 0x10]
        fmul st(0), st(1)
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(3)
        fsubp st(1), st(0)
        fstp st(2)
        fstp st(0)
        fst dword ptr [ecx + 0x38]
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [esp + 0x18]
        fmul dword ptr [esp + 0x18]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x14]
        fmul dword ptr [esp + 0x14]
        faddp st(1), st(0)
        fstp dword ptr [esp + 0x1c]
        mov esi, dword ptr [esp + 0x1c]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [track_half_006ea44c]
        sub eax, esi
        shr eax, 1
        mov dword ptr [esp + 0x10], eax
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esp + 0x10]
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 0x10]
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [track_three_halves_006ea494]
        fmulp st(1), st(0)
        mov edx, dword ptr [esp + 0x24]
        push edx
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [track_three_halves_006ea494]
        fmulp st(1), st(0)
        fld st(0)
        fmul st(0), st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul st(0), st(1)
        fxch st(1)
        fstp st(0)
        fld dword ptr [esp + 0x18]
        fmul st(0), st(1)
        fst dword ptr [esp + 0x18]
        fstp dword ptr [ecx + 0x30]
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(1)
        fst dword ptr [esp + 0x20]
        fstp dword ptr [ecx + 0x34]
        fmulp st(1), st(0)
        fst dword ptr [ecx + 0x38]
        fmul dword ptr [esp + 0x8]
        fld dword ptr [esp + 0x20]
        fmul dword ptr [esp + 0xc]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x18]
        fmul dword ptr [esp + 0x10]
        faddp st(1), st(0)
        fchs
        fstp dword ptr [ecx + 0x3c]
        call SESSION_MODEL_PROFILE(transform_contact_part_plane_005172ca, transform_collision_query_part_00516dda)
        pop esi
        add esp, 0x1c
        ret 0xc
  }
}

// Kind 4: Main 0051920A–005194FE, Server 00518D1A–0051900E.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_0051920a, update_collision_query_part_00518d1a)(
    void *, void *, const void *, Word, Word) {
  __asm {
        sub esp, 0x1c
        mov edx, dword ptr [ecx + 0x40]
        push esi
        mov esi, dword ptr [edx + 0x14]
        mov eax, esi
        shl eax, 0x4
        add eax, esi
        lea eax, [eax + 4 * eax]
        lea eax, [esi + 4 * eax]
        mov esi, dword ptr [SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4)]
        shl eax, 0x4
        add eax, esi
        mov esi, dword ptr [edx + 0x20]
        mov edx, dword ptr [edx + 0x1c]
        mov dword ptr [esp + 0x4], esi
        mov esi, edx
        shl esi, 0x5
        add esi, edx
        xor edx, edx
        lea eax, [eax + 8 * esi]
        cmp dword ptr [eax + 0x8d8], edx
        jne loc_518d72
        mov dword ptr [ecx + 0x30], edx
        mov dword ptr [ecx + 0x34], edx
        mov dword ptr [ecx + 0x38], 0x3f800000
        fld dword ptr [eax + 0x9d8]
        jmp loc_518ff9
    loc_518d72:
        fld dword ptr [esp + 0x4]
        fmul dword ptr [eax + 0x930]
        fld st(0)
        fadd dword ptr [eax + 0x934]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x938]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x4]
        fadd st(0), st(1)
        fxch st(1)
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x93c]
        fstp dword ptr [esp + 0x10]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [esp + 0x10]
        fld dword ptr [esp + 0x4]
        fmul dword ptr [eax + 0x944]
        fld st(0)
        fadd dword ptr [eax + 0x948]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x94c]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x4]
        fadd st(0), st(1)
        fxch st(1)
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x950]
        fstp dword ptr [esp + 0xc]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [esp + 0xc]
        fld dword ptr [esp + 0x4]
        fmul dword ptr [eax + 0x958]
        fld st(0)
        fadd dword ptr [eax + 0x95c]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x960]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x4]
        fadd st(0), st(1)
        fxch st(1)
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x964]
        fstp dword ptr [esp + 0x8]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [esp + 0x8]
        fld dword ptr [esp + 0x4]
        fmul dword ptr [eax + 0x9a8]
        fadd dword ptr [eax + 0x9ac]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x9b0]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x9b4]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x9b8]
        fld dword ptr [esp + 0x4]
        fmul dword ptr [eax + 0x9bc]
        fadd dword ptr [eax + 0x9c0]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x9c4]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x9c8]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x9cc]
        fld dword ptr [esp + 0x4]
        fmul dword ptr [eax + 0x9dc]
        fadd dword ptr [eax + 0x9d8]
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esp + 0x4]
        mov edx, 0xbe7ffffd
        fadd dword ptr [eax + 0x940]
        fadd st(0), st(3)
        fstp dword ptr [esp + 0x10]
        fld dword ptr [esp + 0xc]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x954]
        fadd st(0), st(2)
        fstp dword ptr [esp + 0xc]
        fld dword ptr [esp + 0x8]
        fmul dword ptr [esp + 0x4]
        fadd dword ptr [eax + 0x968]
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x8]
        fld st(1)
        fmul st(0), st(4)
        fld st(1)
        fmul st(0), st(6)
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x1c]
        fmul st(0), st(5)
        fld st(2)
        fmul st(0), st(4)
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x4]
        fxch st(1)
        fmul st(0), st(3)
        fxch st(1)
        fmul st(0), st(4)
        fsubp st(1), st(0)
        fld st(0)
        fmul st(0), st(3)
        fld dword ptr [esp + 0x4]
        fmul st(0), st(3)
        fsubp st(1), st(0)
        fst dword ptr [esp + 0x14]
        fstp dword ptr [ecx + 0x30]
        fld dword ptr [esp + 0x1c]
        fmulp st(2), st(0)
        fmul st(0), st(3)
        fsubp st(1), st(0)
        fst dword ptr [esp + 0x18]
        fstp dword ptr [ecx + 0x34]
        fld dword ptr [esp + 0x4]
        fmulp st(2), st(0)
        fld dword ptr [esp + 0x1c]
        fmul st(0), st(1)
        fsubp st(2), st(0)
        fstp st(0)
        fst dword ptr [ecx + 0x38]
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [esp + 0x18]
        fmul dword ptr [esp + 0x18]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x14]
        fmul dword ptr [esp + 0x14]
        faddp st(1), st(0)
        fstp dword ptr [esp + 0x1c]
        mov esi, dword ptr [esp + 0x1c]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [track_half_006ea44c]
        sub edx, esi
        shr edx, 1
        mov dword ptr [esp + 0x4], edx
        fld dword ptr [esp + 0x4]
        fmul dword ptr [esp + 0x4]
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 0x4]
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
        fxch st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul st(0), st(1)
        fxch st(1)
        fstp st(0)
        fld dword ptr [esp + 0x14]
        fmul st(0), st(1)
        fst dword ptr [esp + 0x14]
        fstp dword ptr [ecx + 0x30]
        fld dword ptr [esp + 0x18]
        fmul st(0), st(1)
        fst dword ptr [esp + 0x1c]
        fstp dword ptr [ecx + 0x34]
        fmulp st(1), st(0)
        fst dword ptr [ecx + 0x38]
        fmul dword ptr [esp + 0x8]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0xc]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x14]
        fmul dword ptr [esp + 0x10]
        faddp st(1), st(0)
    loc_518ff9:
        mov eax, dword ptr [esp + 0x24]
        fchs
        fstp dword ptr [ecx + 0x3c]
        push eax
        call SESSION_MODEL_PROFILE(transform_contact_part_plane_005172ca, transform_collision_query_part_00516dda)
        pop esi
        add esp, 0x1c
        ret 0xc
  }
}

// Main 005196F0, Server 00519200. Return the stored plane coefficients for kinds 0 and 1.
void* __fastcall
SESSION_MODEL_PROFILE(contact_part_plane_coefficients_005196f0, query_part_value_00519200)(
    void* part, void*, void*) {
    return static_cast<unsigned char*>(part) + 0x34;
}

#if defined(NR2003_SERVER_FOREGROUND)
const Word plane_base_table_006ed620[4] = {
    reinterpret_cast<Word>(&delete_plane_base_00434840),
    reinterpret_cast<Word>(&pure_call_006c45d0),
    reinterpret_cast<Word>(&pure_call_006c45d0),
    reinterpret_cast<Word>(&pure_call_006c45d0),
};
#endif

// The last word closes the physical span; it is not a callable slot.
const Word SESSION_MODEL_PROFILE(session_plane_table_006ee5ec, session_plane_table_006ed5ec)[5] = {
    reinterpret_cast<Word>(&delete_plane_00434820),
    reinterpret_cast<Word>(&SESSION_MODEL_PROFILE(update_plane_005755e0, update_plane_005750f0)),
    reinterpret_cast<Word>(&SESSION_MODEL_PROFILE(transform_plane_00575560, transform_plane_00575070)),
    reinterpret_cast<Word>(&SESSION_MODEL_PROFILE(cache_plane_005755f0, cache_plane_00575100)),
    0,
};

const Word SESSION_MODEL_PROFILE(session_plane_holder_table_006ee608, session_plane_holder_table_006ed608)[6] = {
    reinterpret_cast<Word>(&delete_holder_004348a0),
    reinterpret_cast<Word>(&query_holder_00434870),
    reinterpret_cast<Word>(&SESSION_MODEL_PROFILE(holder_has_hit_005756d0, holder_has_hit_005751e0)),
    reinterpret_cast<Word>(&SESSION_MODEL_PROFILE(set_holder_contact_00575720, set_holder_contact_00575230)),
    reinterpret_cast<Word>(&SESSION_MODEL_PROFILE(set_holder_id_005756e0, set_holder_id_005751f0)),
    reinterpret_cast<Word>(&SESSION_MODEL_PROFILE(
        physics::main_collision_primitives::collision_no_contacts_00434860, physics::collision_no_contacts_00434860)),
};

#if defined(NR2003_SERVER_FOREGROUND)
const std::uint32_t session_collision_base_table_006ed630[6] = {
    reinterpret_cast<Word>(&delete_holder_base_004348e0),
    reinterpret_cast<Word>(&pure_call_006c45d0),
    reinterpret_cast<Word>(&pure_call_006c45d0),
    reinterpret_cast<Word>(&physics::collision_no_update_004348d0),
    reinterpret_cast<Word>(&physics::collision_no_remove_004348c0),
    reinterpret_cast<Word>(&physics::collision_no_contacts_00434860),
};

const void *const collision_query_part_table_006f36b8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_005192b0),
    reinterpret_cast<const void *>(&update_collision_query_part_00518d1a),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516dda),
    reinterpret_cast<const void *>(&query_part_value_00519260),
};

const void *const collision_query_part_table_006f36c8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_00519290),
    reinterpret_cast<const void *>(&update_collision_query_part_00518a8a),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516dda),
    reinterpret_cast<const void *>(&query_part_value_00519260),
};

const void *const collision_query_part_table_006f36d8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_00519270),
    reinterpret_cast<const void *>(&update_collision_query_part_0051881a),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516dda),
    reinterpret_cast<const void *>(&query_part_value_00519260),
};

const void *const collision_query_part_table_006f36e8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_00519230),
    reinterpret_cast<const void *>(&update_collision_query_part_005186fa),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516c9a),
    reinterpret_cast<const void *>(&query_part_value_00519200),
};

const void *const collision_query_part_table_006f36f8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_00519210),
    reinterpret_cast<const void *>(&update_collision_query_part_0051843a),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516c9a),
    reinterpret_cast<const void *>(&query_part_value_00519200),
};
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 006F46A8. All four entries are callable.
const void* const contact_part_table_006f46a8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_005197d0),
    reinterpret_cast<const void*>(&forward_contact_part_transform_005197c0),
    reinterpret_cast<const void*>(&transform_contact_part_plane_005172ca),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_00519750),
};

const void* const contact_part_table_006f46b8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_005197a0),
    reinterpret_cast<const void*>(&update_contact_part_plane_0051920a),
    reinterpret_cast<const void*>(&transform_contact_part_plane_005172ca),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_00519750),
};

const void* const contact_part_table_006f46c8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_00519780),
    reinterpret_cast<const void*>(&update_contact_part_plane_00518f7a),
    reinterpret_cast<const void*>(&transform_contact_part_plane_005172ca),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_00519750),
};

const void* const contact_part_table_006f46d8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_00519760),
    reinterpret_cast<const void*>(&update_contact_part_plane_00518d0a),
    reinterpret_cast<const void*>(&transform_contact_part_plane_005172ca),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_00519750),
};

const void* const contact_part_table_006f46e8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_00519720),
    reinterpret_cast<const void*>(&update_contact_part_plane_00518bea),
    reinterpret_cast<const void*>(&transform_contact_part_plane_0051718a),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_005196f0),
};

const void* const contact_part_table_006f46f8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_00519700),
    reinterpret_cast<const void*>(&update_contact_part_plane_0051892a),
    reinterpret_cast<const void*>(&transform_contact_part_plane_0051718a),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_005196f0),
};
#endif
} // namespace SESSION_MODEL_NAMESPACE
