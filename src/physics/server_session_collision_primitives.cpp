#include "session_collision_helpers.h"
#include "core/session_model_geometry.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts_startup.h"

namespace nr2003::server {
extern const std::uint32_t session_collision_base_table_006ed630[6];
}
#else
#include "session_collision_primitive_delete.h"
#include "track_coordinates.h"
#include "core/game_server_track_updates.h"
#include "menus/resource_objects.h"
#endif

namespace nr2003::physics {
using U = CollisionWord;
static_assert(sizeof(void*) == 4);

// Both profile objects enter the same archive; keep their bare-tail exports distinct.
#if !defined(NR2003_SERVER_FOREGROUND)
namespace main_collision_primitives {
#endif

// The inherited virtuals preserve EAX and consume only their stack arguments.
__declspec(naked) void __fastcall collision_no_update_004348d0(void*, void*, U, U, U) {
    __asm ret 0Ch
}
__declspec(naked) void __fastcall collision_no_remove_004348c0(void*, void*, U) {
    __asm ret 4
}
__declspec(naked) void __fastcall collision_no_contacts_00434860(void*, void*, U, U, U, U, U) {
    __asm ret 14h
}
#if !defined(NR2003_SERVER_FOREGROUND)
} // namespace main_collision_primitives
#endif

#if defined(NR2003_SERVER_FOREGROUND)
using server::session_zero_006e9454;
#else
using core::track_lower_limit_006e981c;
using nr::physics::track_zero_006ea454;
#endif

namespace {
// Both images read these little-endian m32real words from .rdata.
const U opposed_006ee368_006ed368 = 0xbf000000u;
struct Plane {
    const void* const* table;
    U flags;
    float normal[3];
    float offset;
    Plane* next;
    void* attachment;
    float attachment_point[3];
    int attachment_index;
};
struct PlaneLists {
    U unused[4];
    Plane* secondary;
};
static_assert(sizeof(Plane) == 0x30);

template<class T> T& field(void* object, U offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(object) + offset);
}

#if defined(NR2003_SERVER_FOREGROUND)
const U aligned_006e881c = 0x3f333333u;

void* delete_primitive(void* object, U flags) {
    field<const U*>(object, 0) = server::session_collision_base_table_006ed630;
    if (flags & 1) ::_memFree(object); // Server 005CF7DC.
    return object;
}

#endif
} // namespace

// Main 00579900 / Server 00579410: 61 paired bytes. Detach through the live
// table, then clear only the fields written by the native path.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(reset_collision_plane_attachment_00579900, reset_collision_plane_attachment_00579410)(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov eax, [esi + 1Ch]
        test eax, eax
        jz reset_done
        mov ecx, [esi + 2Ch]
        mov edx, [esi]
        test ecx, ecx
        jl reset_unindexed
        push ecx
        lea ecx, [esi + 20h]
        push ecx
        push eax
        mov ecx, esi
        call dword ptr [edx + 4]
        mov dword ptr [esi + 2Ch], -1
        mov dword ptr [esi + 1Ch], 0
        pop esi
        ret
    reset_unindexed:
        push eax
        mov ecx, esi
        call dword ptr [edx + 8]
        mov dword ptr [esi + 1Ch], 0
    reset_done:
        pop esi
        ret
    }
}

// Main 00577280 / Server 00576D90: only the five absolute operand bytes
// differ. Preserve reads across detach callbacks and keep unrounded x87
// distances on the stack until the native stores. Returns AL; ret 10h.
__declspec(naked) bool __fastcall
SESSION_MODEL_PROFILE(query_collision_normal_00577280, query_collision_normal_00576d90)(void*, void*, U, U, U, U) {
    __asm {
        sub esp, 10h
        push ebx
        push ebp
        push esi
        push edi
        mov edi, ecx
        mov al, [edi + 40h]
        test al, al
        je query_load_selected
        pop edi
        pop esi
        pop ebp
        xor al, al
        pop ebx
        add esp, 10h
        ret 10h

    query_load_selected:
        mov ebx, [esp + 28h]
        xor ebp, ebp
        mov esi, [ebx]
        cmp esi, ebp
        je query_uncached
        mov eax, [esi + 4]
        test eax, eax
        jns query_uncached
        mov eax, [edi + 30h]
        mov ecx, esi
        mov [esp + 28h], eax
        call SESSION_MODEL_PROFILE(reset_collision_plane_attachment_00579900, reset_collision_plane_attachment_00579410)
        fld dword ptr [edi + 2Ch]
        fmul dword ptr [esi + 10h]
        fld dword ptr [edi + 28h]
        fmul dword ptr [esi + 0Ch]
        faddp st(1), st(0)
        fld dword ptr [esi + 8]
        fmul dword ptr [edi + 24h]
        faddp st(1), st(0)
        fadd dword ptr [esi + 14h]
        fsub dword ptr [esp + 28h]
        fcom dword ptr [SESSION_MODEL_PROFILE(track_zero_006ea454, session_zero_006e9454)]
        fnstsw ax
        and eax, 4100h
        jne query_cached_accept
        pop edi
        pop esi
        pop ebp
        xor al, al
        fstp st(0)
        pop ebx
        add esp, 10h
        ret 10h

    query_cached_accept:
        mov ecx, [ebx]
        mov dword ptr [esp + 10h], 0
        fst dword ptr [esp + 28h]
        fstp dword ptr [esp + 1Ch]
        mov esi, [ecx + 18h]
        mov [esp + 14h], ecx
    query_cached_check_chain:
        cmp esi, ebp
        je query_cached_next_chain
    query_cached_plane:
        mov ecx, [edi + 30h]
        mov [esp + 18h], ecx
        mov ecx, esi
        call SESSION_MODEL_PROFILE(reset_collision_plane_attachment_00579900, reset_collision_plane_attachment_00579410)
        fld dword ptr [edi + 24h]
        fmul dword ptr [esi + 8]
        fld dword ptr [edi + 28h]
        fmul dword ptr [esi + 0Ch]
        faddp st(1), st(0)
        fld dword ptr [edi + 2Ch]
        fmul dword ptr [esi + 10h]
        faddp st(1), st(0)
        fadd dword ptr [esi + 14h]
        fsub dword ptr [esp + 18h]
        fcom dword ptr [SESSION_MODEL_PROFILE(track_zero_006ea454, session_zero_006e9454)]
        fnstsw ax
        and eax, 4100h
        jne query_cached_compare
        mov eax, [ebx]
        fld dword ptr [eax + 10h]
        fmul dword ptr [esi + 10h]
        fld dword ptr [eax + 0Ch]
        fmul dword ptr [esi + 0Ch]
        faddp st(1), st(0)
        fld dword ptr [eax + 8]
        fmul dword ptr [esi + 8]
        faddp st(1), st(0)
        fcomp dword ptr [opposed_006ee368_006ed368]
        fnstsw ax
        and eax, 4100h
        je query_reject_plane
    query_cached_compare:
        fcom dword ptr [esp + 28h]
        fnstsw ax
        and eax, 4100h
        jne query_cached_discard
        fstp dword ptr [esp + 28h]
        mov [esp + 14h], esi
        jmp query_cached_next_plane
    query_cached_discard:
        fstp st(0)
    query_cached_next_plane:
        mov esi, [esi + 18h]
        cmp esi, ebp
        jne query_cached_plane
        mov ecx, [esp + 14h]
    query_cached_next_chain:
        mov eax, [esp + 10h]
        mov edx, [esp + 24h]
        mov ebp, [ebx]
        inc eax
        mov esi, [edx + 10h]
        cmp eax, 2
        mov [esp + 10h], eax
        jl query_cached_check_chain
        mov eax, ebp
        cmp ecx, eax
        je query_cached_same_winner
        fld dword ptr [eax + 10h]
        fmul dword ptr [ecx + 10h]
        fld dword ptr [eax + 0Ch]
        fmul dword ptr [ecx + 0Ch]
        faddp st(1), st(0)
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx + 8]
        faddp st(1), st(0)
        fcomp dword ptr [SESSION_MODEL_PROFILE(track_lower_limit_006e981c, aligned_006e881c)]
        fnstsw ax
        and eax, 4100h
        mov eax, [esp + 30h]
        jne query_keep_cached
        fld dword ptr [esp + 28h]
        mov [ebx], ecx
        fstp dword ptr [eax]
        jmp query_check_hit
    query_keep_cached:
        fld dword ptr [esp + 1Ch]
        fstp dword ptr [eax]
        jmp query_check_hit
    query_cached_same_winner:
        fld dword ptr [esp + 28h]
        mov eax, [esp + 30h]
        fstp dword ptr [eax]
        jmp query_check_hit

    query_uncached:
        mov dword ptr [esp + 28h], 0ce6e6b28h
        mov [esp + 14h], esi
        mov [esp + 10h], ebp
    query_uncached_check_chain:
        cmp esi, ebp
        je query_uncached_next_chain
    query_uncached_plane:
        mov eax, [edi + 30h]
        mov ecx, esi
        mov [esp + 1Ch], eax
        call SESSION_MODEL_PROFILE(reset_collision_plane_attachment_00579900, reset_collision_plane_attachment_00579410)
        fld dword ptr [esi + 0Ch]
        fmul dword ptr [edi + 28h]
        fld dword ptr [esi + 8]
        fmul dword ptr [edi + 24h]
        faddp st(1), st(0)
        fld dword ptr [esi + 10h]
        fmul dword ptr [edi + 2Ch]
        faddp st(1), st(0)
        fadd dword ptr [esi + 14h]
        fsub dword ptr [esp + 1Ch]
        fcom dword ptr [SESSION_MODEL_PROFILE(track_zero_006ea454, session_zero_006e9454)]
        fnstsw ax
        and eax, 4100h
        je query_reject_plane
        fcom dword ptr [esp + 28h]
        fnstsw ax
        and eax, 4100h
        jne query_uncached_discard
        fstp dword ptr [esp + 28h]
        mov [esp + 14h], esi
        jmp query_uncached_next_plane
    query_uncached_discard:
        fstp st(0)
    query_uncached_next_plane:
        mov esi, [esi + 18h]
        cmp esi, ebp
        jne query_uncached_plane
    query_uncached_next_chain:
        mov eax, [esp + 10h]
        mov ecx, [esp + 24h]
        mov ebp, [ebx]
        inc eax
        mov esi, [ecx + 10h]
        cmp eax, 2
        mov [esp + 10h], eax
        jl query_uncached_check_chain
        fld dword ptr [esp + 28h]
        mov eax, [esp + 30h]
        mov edx, [esp + 14h]
        fstp dword ptr [eax]
        mov [ebx], edx

    query_check_hit:
        mov ecx, [ebx]
        test dword ptr [ecx + 4], 40000000h
        je query_project
        pop edi
        pop esi
        pop ebp
        xor al, al
        pop ebx
        add esp, 10h
        ret 10h
    query_reject_plane:
        mov [ebx], esi
        pop edi
        pop esi
        pop ebp
        fstp st(0)
        xor al, al
        pop ebx
        add esp, 10h
        ret 10h
    query_project:
        fld dword ptr [edi + 30h]
        fadd dword ptr [eax]
        mov eax, [esp + 2Ch]
        fld st(0)
        fmul dword ptr [ecx + 8]
        fsubr dword ptr [edi + 24h]
        fstp dword ptr [eax]
        mov ecx, [ebx]
        fld st(0)
        fmul dword ptr [ecx + 0Ch]
        fsubr dword ptr [edi + 28h]
        fstp dword ptr [eax + 4]
        mov edx, [ebx]
        fmul dword ptr [edx + 10h]
        fsubr dword ptr [edi + 2Ch]
        pop edi
        pop esi
        pop ebp
        pop ebx
        fstp dword ptr [eax + 8]
        mov al, 1
        add esp, 10h
        ret 10h
    }
}

// Main 00579870 / Server 00579380: slot 1 forwards a scratch point and
// leaves the result of slot 2 in AL.
__declspec(naked) bool __fastcall
SESSION_MODEL_PROFILE(query_collision_normal_distance_00579870, query_collision_normal_distance_00579380)(void*, void*, U, U, U) {
    __asm {
        mov edx, [esp + 0Ch]
        sub esp, 0Ch
        mov eax, [ecx]
        push edx
        lea edx, [esp + 4]
        push edx
        mov edx, [esp + 1Ch]
        push edx
        mov edx, [esp + 1Ch]
        push edx
        call dword ptr [eax + 8]
        add esp, 0Ch
        ret 0Ch
    }
}

// Main 005775B0 / Server 005770C0: walk the two chains in order.
// The corner index uses raw words; x87 rereads the chosen operands.
bool __fastcall
SESSION_MODEL_PROFILE(query_collision_bounds_005775b0, query_collision_bounds_005770c0)(
    void* object, void*, const PlaneLists* lists, Plane** selected, float* distance) {
    auto* const selected_slot = static_cast<Plane* volatile*>(selected);
    auto* current = *selected_slot;
    U best = 0xc9742400u;
    Plane* winner = nullptr;
    Plane* sentinel = nullptr;
    for (int chain = 0; chain != 2; ++chain) {
        for (; current != sentinel; current = static_cast<const volatile Plane*>(current)->next) {
            SESSION_MODEL_PROFILE(reset_collision_plane_attachment_00579900, reset_collision_plane_attachment_00579410)(
                current, nullptr);
            const U x = field<const volatile U>(current, 8);
            const U y = field<const volatile U>(current, 12);
            const U z = field<const volatile U>(current, 16);
            const U corner = ((((y & 0xbfffffffu) | (z >> 1)) >> 1) | (x & 0x9fffffffu)) >> 29;
            const auto* const box = field<const float* const volatile>(object, 0x40);
            bool rejected;
            __asm {
                mov ecx, current
                mov edx, box
                mov eax, corner
                test al, 1
                jnz bounds_z_min
                fld dword ptr [edx + 14h]
                jmp bounds_mul_z
            bounds_z_min:
                fld dword ptr [edx + 10h]
            bounds_mul_z:
                fmul dword ptr [ecx + 10h]
                test al, 4
                jnz bounds_y_first
                fld dword ptr [edx + 4]
                fmul dword ptr [ecx + 8]
                faddp st(1), st(0)
                and eax, 2
                neg eax
                fld dword ptr [edx + eax * 2 + 0Ch]
                fmul dword ptr [ecx + 0Ch]
                jmp bounds_sum
            bounds_y_first:
                and eax, 2
                neg eax
                fld dword ptr [edx + eax * 2 + 0Ch]
                fmul dword ptr [ecx + 0Ch]
                faddp st(1), st(0)
                fld dword ptr [ecx + 8]
                fmul dword ptr [edx]
            bounds_sum:
                faddp st(1), st(0)
                fadd dword ptr [ecx + 14h]
                fcom dword ptr [SESSION_MODEL_PROFILE(track_zero_006ea454, session_zero_006e9454)]
                fnstsw ax
                and eax, 100h
                setz rejected
                jz bounds_reject
                fcom dword ptr [best]
                fnstsw ax
                and eax, 4100h
                jne bounds_keep_best
                fstp dword ptr [best]
                mov winner, ecx
                jmp bounds_compared
            bounds_keep_best:
                fstp st(0)
                jmp bounds_compared
            bounds_reject:
                mov edx, distance
                fstp dword ptr [edx]
            bounds_compared:
            }
            if (rejected) {
                *selected_slot = current;
                return false;
            }
        }
        // Both chain exits reload the live sentinel and secondary head.
        sentinel = *selected_slot;
        current = static_cast<const volatile PlaneLists*>(lists)->secondary;
    }
    __asm {
        fld dword ptr [best]
        mov eax, distance
        fstp dword ptr [eax]
    }
    *selected_slot = winner;
    return true;
}

// Main 00579940 / Server 00579450: omit the point when forwarding to
// bounds slot 1; preserve its EAX and consume four stack words.
__declspec(naked) bool __fastcall
SESSION_MODEL_PROFILE(query_collision_bounds_without_point_00579940, query_collision_bounds_without_point_00579450)(
    void*, void*, U, U, U, U) {
    __asm {
        mov edx, [esp + 10h]
        mov eax, [ecx]
        push edx
        mov edx, [esp + 0Ch]
        push edx
        mov edx, [esp + 0Ch]
        push edx
        call dword ptr [eax + 4]
        ret 10h
    }
}

#if defined(NR2003_SERVER_FOREGROUND)
void* __fastcall delete_collision_normal_005793b0(void* object, void*, U flags) {
    return delete_primitive(object, flags);
}
void* __fastcall delete_collision_variant_a_005793d0(void* object, void*, U flags) {
    return delete_primitive(object, flags);
}
void* __fastcall delete_collision_variant_b_005793f0(void* object, void*, U flags) {
    return delete_primitive(object, flags);
}
void* __fastcall delete_collision_bounds_00579470(void* object, void*, U flags) {
    return delete_primitive(object, flags);
}

void __fastcall solve_normal_contact_00575430(void*, void*, U, U, U, U, U);
void __fastcall solve_variant_b_contact_00575ff0(void*, void*, U, U, U, U, U);

extern const void* const server_collision_normal_table_006f509c[6] = {
    reinterpret_cast<const void*>(&delete_collision_normal_005793b0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579380),
    reinterpret_cast<const void*>(&query_collision_normal_00576d90),
    reinterpret_cast<const void*>(&collision_no_update_004348d0),
    reinterpret_cast<const void*>(&collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_normal_contact_00575430),
};

extern const void* const server_collision_variant_b_table_006f50cc[6] = {
    reinterpret_cast<const void*>(&delete_collision_variant_b_005793f0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579380),
    reinterpret_cast<const void*>(&query_collision_normal_00576d90),
    reinterpret_cast<const void*>(&collision_no_update_004348d0),
    reinterpret_cast<const void*>(&collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_variant_b_contact_00575ff0),
};

extern const void* const server_collision_bounds_table_006f5100[6] = {
    reinterpret_cast<const void*>(&delete_collision_bounds_00579470),
    reinterpret_cast<const void*>(&query_collision_bounds_005770c0),
    reinterpret_cast<const void*>(&query_collision_bounds_without_point_00579450),
    reinterpret_cast<const void*>(&collision_no_update_004348d0),
    reinterpret_cast<const void*>(&collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&collision_no_contacts_00434860),
};
#else
void __fastcall solve_normal_contact_00575920(void*, void*, U, U, U, U, U);
void __fastcall solve_variant_b_contact_005764e0(void*, void*, U, U, U, U, U);

const void* const collision_normal_table_006f609c[6] = {
    reinterpret_cast<const void*>(&delete_collision_normal_005798a0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579870),
    reinterpret_cast<const void*>(&query_collision_normal_00577280),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_update_004348d0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_normal_contact_00575920),
};

const void* const collision_variant_b_table_006f60cc[6] = {
    reinterpret_cast<const void*>(&delete_collision_variant_b_005798e0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579870),
    reinterpret_cast<const void*>(&query_collision_normal_00577280),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_update_004348d0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_variant_b_contact_005764e0),
};

const void* const collision_bounds_table_006f6100[6] = {
    reinterpret_cast<const void*>(&delete_collision_bounds_00579960),
    reinterpret_cast<const void*>(&query_collision_bounds_005775b0),
    reinterpret_cast<const void*>(&query_collision_bounds_without_point_00579940),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_update_004348d0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_contacts_00434860),
};

const void* const collision_base_table_006ee630[6] = {
    reinterpret_cast<const void*>(&delete_collision_base_004348e0),
    reinterpret_cast<const void*>(&menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(&menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_update_004348d0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_contacts_00434860),
};
#endif
} // namespace nr2003::physics
