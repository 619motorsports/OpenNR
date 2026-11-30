#include "core/session_model_geometry.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_initialization.h"

#if !defined(NR2003_SERVER_FOREGROUND)
#include "core/physical_model_contact_pass.h"
#include "physics/session_collision_link_lifetime.h"

namespace nr2003::physics::main_collision_primitives {
void __fastcall collision_no_contacts_00434860(void *, void *, std::uint32_t,
                                               std::uint32_t, std::uint32_t,
                                               std::uint32_t, std::uint32_t);
}
#endif

#pragma runtime_checks("", off)
#pragma optimize("", off)

#define QUERY_TRACK_SEGMENTS                                                   \
  SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4)
#define QUERY_TRACK_LENGTH                                                     \
  SESSION_MODEL_PROFILE(track_length_value_00bad918, track_length_00bac988)
#define QUERY_TRACK_SEGMENT_COUNT                                              \
  SESSION_MODEL_PROFILE(track_segment_count_00bad920,                          \
                        track_segment_count_00bac990)
#define QUERY_ADJUST_TRACK_SURFACE                                             \
  SESSION_MODEL_PROFILE(adjust_track_surface_00513eaa,                         \
                        adjust_track_surface_005139ba)
#define QUERY_SET_HOLDER_ID                                                    \
  SESSION_MODEL_PROFILE(set_holder_id_005756e0, set_holder_id_005751f0)
#define QUERY_SET_HOLDER_CONTACT                                               \
  SESSION_MODEL_PROFILE(set_holder_contact_00575720,                           \
                        set_holder_contact_00575230)

namespace SESSION_MODEL_NAMESPACE {
using U = std::uint32_t;

#if defined(NR2003_SERVER_FOREGROUND)
extern std::uint8_t *track_segments_00bce7a4;
extern float track_length_00bac988;
extern std::int32_t track_segment_count_00bac990;
void __cdecl adjust_track_surface_005139ba(void *, U, float, float, float,
                                           float *, float *);
#else
using nr::physics::adjust_track_surface_00513eaa;
using nr::physics::track_length_value_00bad918;
using nr::physics::track_segment_count_00bad920;
using nr::physics::track_segments_00bcf734;
std::uint8_t __fastcall query_holder_00434870(void *, void *, U, U, U);
std::uint8_t __fastcall holder_has_hit_005756d0(void *, void *, U, U, void *,
                                                U);
#endif

void __fastcall QUERY_SET_HOLDER_ID(void *, void *, U);
void __fastcall QUERY_SET_HOLDER_CONTACT(void *, void *, U, const U *, U);

using nr::physics::track_constant_006ea478;
using nr::physics::track_edge_constant_006ea668;
using nr::physics::track_half_006ea44c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_three_halves_006ea494;
using nr::physics::track_zero_006ea454;

namespace {
// Main 006EA4CC and Server 006E94CC store the same curved-segment margin.
const U gather_curve_margin = 0x3dcccccd;
} // namespace

// Main [005155BA, 005163EE), Server [005150CA, 00515EFE).
// Walk the track interval, recording each group
// length and its parallel part rows.
__declspec(naked) U __cdecl SESSION_MODEL_PROFILE(
    gather_physical_contact_geometry_005155ba,
    gather_physical_contact_geometry_005150ca)(U *, U *, U *, U *, U *, U *,
                                               U *, U *, U, U, U, U, U) {
  __asm {
        sub esp, 0x58
        push ebx
        mov ebx, dword ptr [esp + 0x90]
        push ebp
        push esi
        mov esi, dword ptr [QUERY_TRACK_SEGMENT_COUNT]
        xor eax, eax
        mov al, byte ptr [esp + 0x9a]
        push edi
        and ebx, 0x7fff
        xor edi, edi
        xor ecx, ecx
        cmp ebx, 0xffff
        mov dword ptr [esp + 0x1c], edi
        mov dword ptr [esp + 0x18], edi
        mov dword ptr [esp + 0x14], ebx
        mov dword ptr [esp + 0x64], eax
        jne loc_51510e
        lea ebx, [esi - 0x1]
        jmp loc_515114
    loc_51510e:
        cmp ebx, esi
        jl loc_515118
        xor ebx, ebx
    loc_515114:
        mov dword ptr [esp + 0x14], ebx

         // Move from the packed segment hint to the segment at the query
         // position.
    loc_515118:
        mov eax, ebx
        shl eax, 0x4
        add eax, ebx
        fld dword ptr [esp + 0x8c]
        lea edx, [eax + 4 * eax]
        mov eax, dword ptr [QUERY_TRACK_SEGMENTS]
        lea edx, [ebx + 4 * edx]
        shl edx, 0x4
        add edx, eax
        fcomp dword ptr [edx + 0x4]
        fnstsw ax
        test ah, 0x5
        jp loc_515163
    loc_515140:
        cmp ebx, edi
        jle loc_51515f
        fld dword ptr [esp + 0x8c]
        fcomp dword ptr [edx - 0x154c]
        sub edx, 0x1550
        dec ebx
        fnstsw ax
        test ah, 0x5
        jnp loc_515140
    loc_51515f:
        mov dword ptr [esp + 0x14], ebx
    loc_515163:
        dec esi
        cmp ebx, esi
        jge loc_51518d
    loc_515168:
        fld dword ptr [esp + 0x8c]
        fcomp dword ptr [edx + 0x1554]
        fnstsw ax
        and eax, 0x100
        jne loc_515189
        add edx, 0x1550
        inc ebx
        cmp ebx, esi
        jl loc_515168
    loc_515189:
        mov dword ptr [esp + 0x14], ebx

         // Project into the straight or curved segment frame.
    loc_51518d:
        mov eax, dword ptr [edx]
        fld dword ptr [esp + 0x8c]
        fsub dword ptr [edx + 0x4]
        cmp eax, 0x1
        jne loc_5151fa
        fst dword ptr [esp + 0x20]
        fmul dword ptr [edx + 0xc]
        fstp dword ptr [esp + 0x10]
        fld dword ptr [track_one_006e97d8]
        fld dword ptr [esp + 0x90]
        fadd dword ptr [esp + 0x94]
        fld dword ptr [edx + 0x44]
        fmul dword ptr [esp + 0x20]
        fld st(1)
        fmul dword ptr [edx + 0x40]
        fmul dword ptr [track_half_006ea44c]
        faddp st(1), st(0)
        fadd dword ptr [edx + 0x30]
        fstp dword ptr [esp + 0x28]
        fld dword ptr [edx + 0x40]
        fchs
        fmul dword ptr [esp + 0x20]
        fxch st(1)
        fmul dword ptr [edx + 0x44]
        fmul dword ptr [track_half_006ea44c]
        faddp st(1), st(0)
        fadd dword ptr [edx + 0x34]
        fstp dword ptr [esp + 0x24]
        jmp loc_515282
    loc_5151fa:
        fmul dword ptr [edx + 0xc]
        fst dword ptr [esp + 0x10]
        fmul dword ptr [edx + 0x50]
        fadd dword ptr [edx + 0x4c]
        fstp dword ptr [esp + 0x50]
        fld dword ptr [esp + 0x50]
        fsincos
        fstp dword ptr [esp + 0x48]
        fstp dword ptr [esp + 0x4c]
        fld dword ptr [esp + 0x90]
        fadd dword ptr [esp + 0x94]
        fmul dword ptr [track_half_006ea44c]
        fsubr dword ptr [edx + 0x44]
        fld dword ptr [esp + 0x4c]
        fmul st(0), st(1)
        fadd dword ptr [edx + 0x30]
        fstp dword ptr [esp + 0x28]
        fld dword ptr [esp + 0x48]
        fmul st(0), st(1)
        fsubr dword ptr [edx + 0x34]
        fstp dword ptr [esp + 0x24]
        fstp dword ptr [esp + 0x50]
        mov eax, dword ptr [esp + 0x50]
        and eax, 0x7fffffff
        mov dword ptr [esp + 0x4c], eax
        fld dword ptr [esp + 0x4c]
        fsub dword ptr [esp + 0x98]
        fcom dword ptr [gather_curve_margin]
        fnstsw ax
        and eax, 0x4100
        jne loc_51527a
        fdivr dword ptr [edx + 0x40]
        jmp loc_515282
    loc_51527a:
        fstp st(0)
        fld dword ptr [track_constant_006ea478]

    // Expand the lateral interval and find the extreme band indices.
    loc_515282:
        fld dword ptr [esp + 0x90]
        fcomp dword ptr [esp + 0x94]
        fnstsw ax
        and eax, 0x4100
        jne loc_5152b4
        fld dword ptr [esp + 0x94]
        fsub dword ptr [esp + 0x98]
        fstp dword ptr [esp + 0x50]
        fld dword ptr [esp + 0x90]
        jmp loc_5152cd
    loc_5152b4:
        fld dword ptr [esp + 0x90]
        fsub dword ptr [esp + 0x98]
        fstp dword ptr [esp + 0x50]
        fld dword ptr [esp + 0x94]
    loc_5152cd:
        fadd dword ptr [esp + 0x98]
        mov ebp, dword ptr [edx + 0x54]
        mov edi, dword ptr [esp + 0x64]
        cmp edi, ebp
        fstp dword ptr [esp + 0x54]
        jl loc_5152e5
        mov edi, ebp
    loc_5152e5:
        fld dword ptr [esp + 0x10]
        lea eax, [edi + 8 * edi]
        fmul dword ptr [edx + 8 * eax + 0x6c]
        lea esi, [edx + 8 * eax + 0x68]
        fadd dword ptr [esi]
        fcomp dword ptr [esp + 0x50]
        fnstsw ax
        test ah, 0x5
        jp loc_515319
    loc_515301:
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esi + 0x4c]
        add esi, 0x48
        inc edi
        fadd dword ptr [esi]
        fcomp dword ptr [esp + 0x50]
        fnstsw ax
        test ah, 0x5
        jnp loc_515301
    loc_515319:
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esi - 0x44]
        sub esi, 0x48
        dec edi
        mov dword ptr [esp + 0x60], edi
        fadd dword ptr [esi]
        fcomp dword ptr [esp + 0x50]
        fnstsw ax
        and eax, 0x4100
        jne loc_515355
    loc_515337:
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esi - 0x44]
        sub esi, 0x48
        dec edi
        fadd dword ptr [esi]
        fcomp dword ptr [esp + 0x50]
        fnstsw ax
        and eax, 0x4100
        je loc_515337
        mov dword ptr [esp + 0x60], edi
    loc_515355:
        mov edi, dword ptr [esp + 0x64]
        cmp edi, ebp
        jl loc_51535f
        mov edi, ebp
    loc_51535f:
        fld dword ptr [esp + 0x10]
        lea eax, [edi + 8 * edi]
        fmul dword ptr [edx + 8 * eax + 0x6c]
        lea esi, [edx + 8 * eax + 0x68]
        fadd dword ptr [esi]
        fcomp dword ptr [esp + 0x54]
        fnstsw ax
        test ah, 0x5
        jp loc_515393
    loc_51537b:
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esi + 0x4c]
        add esi, 0x48
        inc edi
        fadd dword ptr [esi]
        fcomp dword ptr [esp + 0x54]
        fnstsw ax
        test ah, 0x5
        jnp loc_51537b
    loc_515393:
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esi - 0x44]
        sub esi, 0x48
        dec edi
        mov dword ptr [esp + 0x64], edi
        fadd dword ptr [esi]
        fcomp dword ptr [esp + 0x54]
        fnstsw ax
        and eax, 0x4100
        jne loc_5153cf
    loc_5153b1:
        fld dword ptr [esp + 0x10]
        fmul dword ptr [esi - 0x44]
        sub esi, 0x48
        dec edi
        fadd dword ptr [esi]
        fcomp dword ptr [esp + 0x54]
        fnstsw ax
        and eax, 0x4100
        je loc_5153b1
        mov dword ptr [esp + 0x64], edi

         // Emit kind-0/1 rows for the selected bands.
    loc_5153cf:
        mov eax, dword ptr [esp + 0x60]
        mov esi, dword ptr [esp + 0x64]
        mov ebp, dword ptr [esp + 0x7c]
        mov edi, dword ptr [esp + 0x74]
        cmp eax, esi
        mov esi, dword ptr [esp + 0x80]
        mov dword ptr [esp + 0x94], 0xe753c21c
        mov dword ptr [esp + 0x90], eax
        jg loc_515554
        lea eax, [eax + 8 * eax]
        lea edx, [edx + 8 * eax + 0x70]
        mov dword ptr [esp + 0x80], edx
    loc_51540e:
        mov eax, dword ptr [esp + 0x90]
        mov dword ptr [ebp + 4 * ecx], ebx
        mov dword ptr [esi + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x84]
        fld dword ptr [esp + 0x10]
        mov dword ptr [eax + 4 * ecx], 0x0
        mov eax, dword ptr [esp + 0x88]
        mov dword ptr [eax + 4 * ecx], 0x0
        mov dword ptr [edi + 4 * ecx], 0x1
        fmul dword ptr [edx + 0x28]
        fadd dword ptr [edx + 0x2c]
        fmul dword ptr [esp + 0x10]
        fadd dword ptr [edx + 0x30]
        fmul dword ptr [esp + 0x10]
        fadd dword ptr [edx + 0x34]
        fld dword ptr [esp + 0x10]
        fmul dword ptr [edx + 0x4]
        fadd dword ptr [edx]
        fdivr dword ptr [track_one_006e97d8]
        fmulp st(1), st(0)
        fchs
        fld dword ptr [esp + 0x94]
        fsubr st(0), st(1)
        fcomp dword ptr [gather_curve_margin]
        fnstsw ax
        test ah, 0x5
        jp loc_515519
        mov edx, dword ptr [esp + 0x84]
        mov eax, dword ptr [esp + 0x1c]
        mov ebx, dword ptr [esp + 0x70]
        mov dword ptr [esp + 0x1c], 0x1
        mov dword ptr [edx + 4 * ecx], 0x1
        lea edx, [eax + 0x1]
        mov eax, dword ptr [esp + 0x18]
        mov dword ptr [edi + 4 * ecx], 0x0
        mov dword ptr [ebx + 4 * eax], edx
        mov ebx, dword ptr [esp + 0x14]
        mov edx, dword ptr [esp + 0x84]
        inc eax
        inc ecx
        mov dword ptr [esp + 0x18], eax
        mov eax, dword ptr [esp + 0x90]
        mov dword ptr [ebp + 4 * ecx], ebx
        mov dword ptr [esi + 4 * ecx], eax
        mov dword ptr [edx + 4 * ecx], 0x0
        mov edx, dword ptr [esp + 0x88]
        mov dword ptr [edx + 4 * ecx], 0x0
        mov dword ptr [edi + 4 * ecx], 0x0
        inc ecx
        mov dword ptr [ebp + 4 * ecx], ebx
        mov dword ptr [esi + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x84]
        mov dword ptr [eax + 4 * ecx], 0x0
        mov dword ptr [edx + 4 * ecx], 0x0
        mov edx, dword ptr [esp + 0x80]
        mov dword ptr [edi + 4 * ecx], 0x1
    loc_515519:
        mov eax, dword ptr [esp + 0x1c]
        add edx, 0x48
        inc eax
        mov dword ptr [esp + 0x80], edx
        mov dword ptr [esp + 0x1c], eax
        mov eax, dword ptr [esp + 0x90]
        fstp dword ptr [esp + 0x94]
        inc eax
        inc ecx
        mov dword ptr [esp + 0x90], eax
        mov eax, dword ptr [esp + 0x64]
        cmp dword ptr [esp + 0x90], eax
        jle loc_51540e

         // Publish the band group length and locate the interval endpoints.
    loc_515554:
        fmul dword ptr [esp + 0x98]
        fld dword ptr [esp + 0x8c]
        mov edx, dword ptr [esp + 0x70]
        mov eax, dword ptr [esp + 0x18]
        mov ebx, dword ptr [esp + 0x1c]
        fadd st(0), st(1)
        mov dword ptr [edx + 4 * eax], ebx
        mov edx, dword ptr [esp + 0x14]
        inc eax
        mov ebx, edx
        fcom dword ptr [QUERY_TRACK_LENGTH]
        mov dword ptr [esp + 0x18], eax
        mov dword ptr [esp + 0x58], ebx
        mov dword ptr [esp + 0x5c], edx
        fnstsw ax
        and eax, 0x100
        jne loc_5155a1
        fsub dword ptr [QUERY_TRACK_LENGTH]
        xor edx, edx
        mov dword ptr [esp + 0x5c], edx
    loc_5155a1:
        cmp edx, dword ptr [QUERY_TRACK_SEGMENT_COUNT]
        jge loc_515721
        mov ebx, dword ptr [QUERY_TRACK_SEGMENTS]
    loc_5155b3:
        mov eax, edx
        shl eax, 0x4
        add eax, edx
        lea eax, [eax + 4 * eax]
        lea eax, [edx + 4 * eax]
        shl eax, 0x4
        fcom dword ptr [eax + ebx + 0x4]
        fnstsw ax
        test ah, 0x5
        mov eax, dword ptr [QUERY_TRACK_SEGMENT_COUNT]
        jnp loc_5155ea
        inc edx
        cmp edx, eax
        jl loc_5155b3
        mov dword ptr [esp + 0x5c], edx
        fstp st(0)
    loc_5155de:
        mov ebx, dword ptr [esp + 0x58]
        xor edx, edx
        mov dword ptr [esp + 0x5c], edx
        jmp loc_5155f8
    loc_5155ea:
        cmp edx, eax
        mov dword ptr [esp + 0x5c], edx
        fstp st(0)
        jge loc_5155de
        mov ebx, dword ptr [esp + 0x58]
    loc_5155f8:
        fsubr dword ptr [esp + 0x8c]
        fcom dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 0x5
        jp loc_51561e
        mov eax, dword ptr [QUERY_TRACK_SEGMENT_COUNT]
        fadd dword ptr [QUERY_TRACK_LENGTH]
        lea ebx, [eax - 0x1]
        mov dword ptr [esp + 0x58], ebx
    loc_51561e:
        test ebx, ebx
        jle loc_515677
        mov eax, ebx
        shl eax, 0x4
        add eax, ebx
        lea eax, [eax + 4 * eax]
        lea eax, [ebx + 4 * eax]
        mov ebx, dword ptr [QUERY_TRACK_SEGMENTS]
        shl eax, 0x4
        lea eax, [eax + ebx + 0x4]
        mov ebx, dword ptr [esp + 0x58]
        mov dword ptr [esp + 0x8c], eax
    loc_515647:
        mov eax, dword ptr [esp + 0x8c]
        fld st(0)
        fcomp dword ptr [eax]
        fnstsw ax
        and eax, 0x100
        je loc_515673
        mov eax, dword ptr [esp + 0x8c]
        dec ebx
        sub eax, 0x1550
        test ebx, ebx
        mov dword ptr [esp + 0x8c], eax
        jg loc_515647
    loc_515673:
        mov dword ptr [esp + 0x58], ebx
    loc_515677:
        fstp st(0)
        fld dword ptr [esp + 0x54]
        fsub dword ptr [esp + 0x50]
        cmp ebx, edx
        mov dword ptr [esp + 0x98], ebx
        mov dword ptr [esp + 0x3c], 0x3f800000
        fabs
        fmul qword ptr [track_edge_constant_006ea668]
        fstp dword ptr [esp + 0x48]
        je loc_515ece

             // Walk the selected segment interval, wrapping at the end of the
             // track.
    loc_5156a4:
        mov edx, dword ptr [QUERY_TRACK_SEGMENT_COUNT]
        lea eax, [ebx + 0x1]
        cmp eax, edx
        mov dword ptr [esp + 0x20], eax
        jl loc_5156bd
        mov dword ptr [esp + 0x20], 0x0
    loc_5156bd:
        mov eax, ebx
        shl eax, 0x4
        add eax, ebx
        lea edx, [eax + 4 * eax]
        lea eax, [ebx + 4 * edx]
        mov edx, dword ptr [QUERY_TRACK_SEGMENTS]
        shl eax, 0x4
        add eax, edx
        mov edx, dword ptr [esp + 0x3c]
        mov dword ptr [esp + 0x8c], edx
        mov edx, dword ptr [esp + 0x14]
        cmp ebx, edx
        mov dword ptr [esp + 0x1c], eax
        jne loc_5156ff
        mov edx, dword ptr [esp + 0x10]
        mov dword ptr [esp + 0x3c], 0x0
        mov dword ptr [esp + 0x8c], edx
    loc_5156ff:
        mov edx, dword ptr [eax + 0x5c]
        mov dword ptr [esp + 0x80], 0x0
        test edx, edx
        jle loc_515eb7
        mov eax, dword ptr [esp + 0x1c]
        lea edx, [eax + 0x974]
        jmp loc_515735
    loc_515721:
        xor edx, edx
        fstp st(0)
        mov dword ptr [esp + 0x5c], edx
        jmp loc_5155f8
    loc_51572e:
        mov ebx, dword ptr [esp + 0x98]

     // Evaluate an extra row against the query interval.
    loc_515735:
        fld dword ptr [esp + 0x8c]
        fmul dword ptr [edx - 0x8]
        mov eax, 0xbe7ffffd
        fld st(0)
        fadd dword ptr [edx - 0x4]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x90]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx]
        fld dword ptr [esp + 0x90]
        fmul dword ptr [esp + 0x8c]
        fadd st(0), st(1)
        fxch st(1)
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx + 0x4]
        fstp dword ptr [esp + 0x44]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [esp + 0x44]
        fld dword ptr [esp + 0x8c]
        fmul dword ptr [edx + 0xc]
        fld st(0)
        fadd dword ptr [edx + 0x10]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x90]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx + 0x14]
        fld dword ptr [esp + 0x90]
        fmul dword ptr [esp + 0x8c]
        fadd st(0), st(1)
        fxch st(1)
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx + 0x18]
        fstp dword ptr [esp + 0x40]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [esp + 0x40]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fstp dword ptr [esp + 0x90]
        fld dword ptr [esp + 0x90]
        fmul dword ptr [track_half_006ea44c]
        sub eax, dword ptr [esp + 0x90]
        shr eax, 1
        fstp dword ptr [esp + 0x90]
        mov dword ptr [esp + 0x94], eax
        fld dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x90]
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 0x94]
        fld st(0)
        fmul st(0), st(1)
        fmul dword ptr [esp + 0x90]
        fsubr dword ptr [track_three_halves_006ea494]
        fmulp st(1), st(0)
        fld st(0)
        fmul st(0), st(1)
        fmul dword ptr [esp + 0x90]
        fsubr dword ptr [track_three_halves_006ea494]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x2c]
        fstp st(0)
        fld dword ptr [esp + 0x8c]
        fmul dword ptr [edx - 0x44]
        fld st(0)
        fadd dword ptr [edx - 0x40]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx - 0x3c]
        fld dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x8c]
        fadd st(0), st(1)
        fxch st(1)
        fmul dword ptr [esp + 0x8c]
        mov eax, 0xbe7ffffd
        fadd dword ptr [edx - 0x38]
        fstp dword ptr [esp + 0x30]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [esp + 0x30]
        fld dword ptr [esp + 0x8c]
        fmul dword ptr [edx - 0x30]
        fld st(0)
        fadd dword ptr [edx - 0x2c]
        fxch st(1)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx - 0x28]
        fld dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x8c]
        fadd st(0), st(1)
        fxch st(1)
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx - 0x24]
        fstp dword ptr [esp + 0x34]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [esp + 0x34]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fstp dword ptr [esp + 0x38]
        sub eax, dword ptr [esp + 0x38]
        fld dword ptr [esp + 0x38]
        fmul dword ptr [track_half_006ea44c]
        shr eax, 1
        mov dword ptr [esp + 0x94], eax
        fld dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x94]
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 0x94]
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
        fld dword ptr [esp + 0x34]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx - 0x20]
        fsubr dword ptr [esp + 0x24]
        fmul st(0), st(4)
        fld dword ptr [esp + 0x30]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx - 0x34]
        fsubr dword ptr [esp + 0x28]
        fmul st(0), st(4)
        fsubp st(1), st(0)
        fld st(1)
        fmul st(0), st(2)
        fmul st(0), st(3)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul st(0), st(2)
        fmulp st(1), st(0)
        fcomp dword ptr [esp + 0x48]
        fstp st(0)
        fstp st(0)
        fnstsw ax
        fstp st(0)
        test ah, 0x5
        fstp st(0)
        jp loc_515e91
        fld dword ptr [esp + 0x40]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx + 0x1c]
        fsub dword ptr [esp + 0x24]
        fmul st(0), st(2)
        fld dword ptr [esp + 0x44]
        fmul dword ptr [esp + 0x8c]
        fadd dword ptr [edx + 0x8]
        fsub dword ptr [esp + 0x28]
        fmul st(0), st(2)
        fsubp st(1), st(0)
        fld dword ptr [esp + 0x2c]
        fmul dword ptr [esp + 0x2c]
        fmul dword ptr [esp + 0x90]
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 0x2c]
        fmulp st(1), st(0)
        fcomp dword ptr [esp + 0x48]
        fnstsw ax
        fstp st(0)
        test ah, 0x5
        fstp st(0)
        jp loc_515e95
        mov eax, dword ptr [esp + 0x1c]
        mov eax, dword ptr [eax + 0x54]
        test eax, eax
        mov dword ptr [esp + 0x94], eax
        jl loc_515a53
        mov ebx, dword ptr [esp + 0x1c]
        lea eax, [eax + 8 * eax]
        lea ebx, [ebx + 8 * eax + 0x68]
    loc_515a21:
        fld dword ptr [ebx + 0x4]
        fmul dword ptr [track_zero_006ea454]
        fadd dword ptr [ebx]
        fcomp dword ptr [edx - 0x4c]
        fnstsw ax
        test ah, 0x41
        jnp loc_515a4c
        mov eax, dword ptr [esp + 0x94]
        sub ebx, 0x48
        dec eax
        test eax, eax
        mov dword ptr [esp + 0x94], eax
        jge loc_515a21

         // Write the surviving extra row and its group metadata.
    loc_515a4c:
        mov ebx, dword ptr [esp + 0x98]
    loc_515a53:
        mov eax, dword ptr [esp + 0x58]
        mov dword ptr [esp + 0x40], ecx
        cmp ebx, eax
        mov eax, dword ptr [esp + 0x5c]
        mov ebx, dword ptr [esp + 0x20]
        setne byte ptr [esp + 0x4c]
        cmp ebx, eax
        mov eax, dword ptr [esp + 0x4c]
        setne byte ptr [esp + 0x50]
        mov ebx, dword ptr [esp + 0x50]
        and eax, 0xff
        add eax, eax
        and ebx, 0xff
        or eax, ebx
        mov ebx, dword ptr [esp + 0x98]
        shl eax, 0x16
        or eax, ebx
        mov ebx, dword ptr [esp + 0x84]
        mov dword ptr [ebp + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x94]
        mov dword ptr [esi + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x80]
        mov dword ptr [ebx + 4 * ecx], eax
        mov eax, dword ptr [edx - 0x9c]
        mov ebx, dword ptr [esp + 0x88]
        or eax, 0x80000000
        mov dword ptr [ebx + 4 * ecx], eax
        mov al, byte ptr [esp + 0x4c]
        mov dword ptr [edi + 4 * ecx], 0x4
        inc ecx
        test al, al
        je loc_515c46
        mov eax, dword ptr [esp + 0x98]
        mov ebx, dword ptr [esp + 0x84]
        mov dword ptr [ebp + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x94]
        mov dword ptr [esi + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x80]
        mov dword ptr [ebx + 4 * ecx], eax
        mov al, byte ptr [edx - 0x94]
        test al, al
        mov eax, dword ptr [edx - 0x9c]
        je loc_515b19
        or eax, 0x80000000
        jmp loc_515b1e
    loc_515b19:
        or eax, 0x40000000
    loc_515b1e:
        mov ebx, dword ptr [esp + 0x88]
        sub ebp, esi
        mov dword ptr [esp + 0x2c], ebp
        mov ebp, dword ptr [esp + 0x84]
        mov dword ptr [ebx + 4 * ecx], eax
        mov ebx, dword ptr [esp + 0x78]
        mov dword ptr [edi + 4 * ecx], 0x5
        mov edi, dword ptr [esp + 0x1c]
        mov eax, ecx
        sub ebp, esi
        fld dword ptr [edi + 0x20]
        shl eax, 0x4
        add eax, ebx
        mov dword ptr [esp + 0x30], ebp
        fchs
        fstp dword ptr [eax]
        fld dword ptr [edi + 0x24]
        fchs
        fstp dword ptr [eax + 0x4]
        fld dword ptr [edi + 0x28]
        mov ebp, dword ptr [esp + 0x88]
        inc ecx
        fchs
        fstp dword ptr [eax + 0x8]
        fld dword ptr [edi + 0x2c]
        mov edi, ecx
        sub ebp, esi
        shl edi, 0x4
        mov dword ptr [esp + 0x34], ebp
        mov ebp, dword ptr [esp + 0x74]
        fchs
        fstp dword ptr [eax + 0xc]
        lea edi, [edi + ebx + 0x8]
        sub ebp, esi
        mov dword ptr [esp + 0x90], 0x0
        lea ebx, [edx - 0x88]
        mov dword ptr [esp + 0x38], ebp
        mov ebp, dword ptr [esp + 0x90]
        lea eax, [esi + 4 * ecx]
        mov dword ptr [esp + 0x44], ebx
    loc_515bb0:
        cmp byte ptr [edx + ebp - 0x90], 0x0
        je loc_515c26
        mov ebp, dword ptr [esp + 0x2c]
        mov ebx, dword ptr [esp + 0x98]
        mov dword ptr [eax + ebp], ebx
        mov ebx, dword ptr [esp + 0x94]
        mov ebp, dword ptr [esp + 0x30]
        mov dword ptr [eax], ebx
        mov ebx, dword ptr [esp + 0x80]
        mov dword ptr [eax + ebp], ebx
        mov ebx, dword ptr [edx - 0x9c]
        mov ebp, dword ptr [esp + 0x34]
        or ebx, 0x40000000
        inc ecx
        mov dword ptr [eax + ebp], ebx
        mov ebx, dword ptr [esp + 0x38]
        mov dword ptr [ebx + eax], 0x5
        mov ebx, dword ptr [esp + 0x44]
        add eax, 0x4
        add edi, 0x10
        mov ebp, dword ptr [ebx - 0x4]
        mov dword ptr [edi - 0x18], ebp
        mov ebp, dword ptr [ebx]
        mov dword ptr [edi - 0x14], ebp
        mov ebp, dword ptr [ebx + 0x4]
        mov dword ptr [edi - 0x10], ebp
        mov ebp, dword ptr [ebx + 0x8]
        mov dword ptr [edi - 0xc], ebp
        mov ebp, dword ptr [esp + 0x90]
    loc_515c26:
        inc ebp
        add ebx, 0x10
        cmp ebp, 0x2
        mov dword ptr [esp + 0x90], ebp
        mov dword ptr [esp + 0x44], ebx
        jl loc_515bb0
        mov ebp, dword ptr [esp + 0x7c]
        mov edi, dword ptr [esp + 0x74]
    loc_515c46:
        mov al, byte ptr [esp + 0x50]
        test al, al
        je loc_515df0
        sub ebp, esi
        mov ebx, dword ptr [esp + 0x78]
        mov dword ptr [esp + 0x2c], ebp
        mov ebp, dword ptr [esp + 0x84]
        sub ebp, esi
        mov edi, ecx
        mov dword ptr [esp + 0x30], ebp
        mov ebp, dword ptr [esp + 0x88]
        sub ebp, esi
        mov dword ptr [esp + 0x90], 0x2
        shl edi, 0x4
        mov dword ptr [esp + 0x34], ebp
        mov ebp, dword ptr [esp + 0x74]
        lea edi, [edi + ebx + 0x8]
        sub ebp, esi
        lea ebx, [edx - 0x68]
        mov dword ptr [esp + 0x38], ebp
        mov ebp, dword ptr [esp + 0x90]
        lea eax, [esi + 4 * ecx]
        mov dword ptr [esp + 0x44], ebx
    loc_515ca5:
        cmp byte ptr [edx + ebp - 0x90], 0x0
        je loc_515d1b
        mov ebp, dword ptr [esp + 0x2c]
        mov ebx, dword ptr [esp + 0x98]
        mov dword ptr [eax + ebp], ebx
        mov ebx, dword ptr [esp + 0x94]
        mov ebp, dword ptr [esp + 0x30]
        mov dword ptr [eax], ebx
        mov ebx, dword ptr [esp + 0x80]
        mov dword ptr [eax + ebp], ebx
        mov ebx, dword ptr [edx - 0x9c]
        mov ebp, dword ptr [esp + 0x34]
        or ebx, 0x40000000
        inc ecx
        mov dword ptr [eax + ebp], ebx
        mov ebx, dword ptr [esp + 0x38]
        mov dword ptr [eax + ebx], 0x5
        mov ebx, dword ptr [esp + 0x44]
        add eax, 0x4
        add edi, 0x10
        mov ebp, dword ptr [ebx - 0x4]
        mov dword ptr [edi - 0x18], ebp
        mov ebp, dword ptr [ebx]
        mov dword ptr [edi - 0x14], ebp
        mov ebp, dword ptr [ebx + 0x4]
        mov dword ptr [edi - 0x10], ebp
        mov ebp, dword ptr [ebx + 0x8]
        mov dword ptr [edi - 0xc], ebp
        mov ebp, dword ptr [esp + 0x90]
    loc_515d1b:
        inc ebp
        add ebx, 0x10
        cmp ebp, 0x4
        mov dword ptr [esp + 0x90], ebp
        mov dword ptr [esp + 0x44], ebx
        jl loc_515ca5
        mov ebp, dword ptr [esp + 0x7c]
        mov eax, dword ptr [esp + 0x98]
        mov edi, dword ptr [esp + 0x80]
        mov dword ptr [ebp + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x94]
        mov dword ptr [esi + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x84]
        mov dword ptr [eax + 4 * ecx], edi
        mov al, byte ptr [edx - 0x93]
        test al, al
        mov eax, dword ptr [edx - 0x9c]
        je loc_515d74
        or eax, 0x80000000
        jmp loc_515d79
    loc_515d74:
        or eax, 0x40000000
    loc_515d79:
        mov edi, dword ptr [esp + 0x88]
        mov ebx, dword ptr [esp + 0x20]
        mov dword ptr [edi + 4 * ecx], eax
        mov edi, dword ptr [esp + 0x74]
        mov eax, ebx
        shl eax, 0x4
        add eax, ebx
        mov dword ptr [edi + 4 * ecx], 0x5
        lea eax, [eax + 4 * eax]
        lea eax, [ebx + 4 * eax]
        mov ebx, dword ptr [QUERY_TRACK_SEGMENTS]
        shl eax, 0x4
        add eax, ebx
        mov ebx, dword ptr [esp + 0x78]
        mov dword ptr [esp + 0x90], eax
        mov eax, ecx
        shl eax, 0x4
        add eax, ebx
        mov ebx, dword ptr [esp + 0x90]
        inc ecx
        mov ebx, dword ptr [ebx + 0x20]
        mov dword ptr [eax], ebx
        mov ebx, dword ptr [esp + 0x90]
        mov ebx, dword ptr [ebx + 0x24]
        mov dword ptr [eax + 0x4], ebx
        mov ebx, dword ptr [esp + 0x90]
        mov ebx, dword ptr [ebx + 0x28]
        mov dword ptr [eax + 0x8], ebx
        mov ebx, dword ptr [esp + 0x90]
        mov ebx, dword ptr [ebx + 0x2c]
        mov dword ptr [eax + 0xc], ebx
    loc_515df0:
        mov eax, dword ptr [esp + 0x98]
        mov ebx, dword ptr [esp + 0x80]
        mov dword ptr [ebp + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x94]
        mov dword ptr [esi + 4 * ecx], eax
        mov eax, dword ptr [esp + 0x84]
        mov dword ptr [eax + 4 * ecx], ebx
        mov ebx, dword ptr [edx - 0x9c]
        mov eax, dword ptr [esp + 0x88]
        or ebx, 0x80000000
        mov dword ptr [eax + 4 * ecx], ebx
        mov ebx, dword ptr [esp + 0x98]
        mov dword ptr [edi + 4 * ecx], 0x2
        inc ecx
        mov dword ptr [ebp + 4 * ecx], ebx
        mov ebx, dword ptr [esp + 0x94]
        mov ebp, dword ptr [esp + 0x84]
        mov dword ptr [esi + 4 * ecx], ebx
        mov ebx, dword ptr [esp + 0x80]
        mov dword ptr [ebp + 4 * ecx], ebx
        mov ebx, dword ptr [edx - 0x9c]
        mov ebp, dword ptr [esp + 0x40]
        or ebx, 0x80000000
        mov dword ptr [eax + 4 * ecx], ebx
        mov eax, dword ptr [esp + 0x18]
        mov dword ptr [edi + 4 * ecx], 0x3
        inc ecx
        mov ebx, ecx
        sub ebx, ebp
        mov ebp, dword ptr [esp + 0x70]
        mov dword ptr [ebp + 4 * eax], ebx
        mov ebp, dword ptr [esp + 0x7c]
        inc eax
        mov dword ptr [esp + 0x18], eax
        jmp loc_515e95
    loc_515e91:
        fstp st(0)
        fstp st(0)
    loc_515e95:
        mov eax, dword ptr [esp + 0x80]
        mov ebx, dword ptr [esp + 0x1c]
        inc eax
        add edx, 0x108
        cmp eax, dword ptr [ebx + 0x5c]
        mov dword ptr [esp + 0x80], eax
        jl loc_51572e
    loc_515eb7:
        mov ebx, dword ptr [esp + 0x20]
        mov eax, dword ptr [esp + 0x5c]
        cmp ebx, eax
        mov dword ptr [esp + 0x98], ebx
        jne loc_5156a4

         // Publish the group count and repack the traversal hint.
    loc_515ece:
        mov ecx, dword ptr [esp + 0x6c]
        mov edx, dword ptr [esp + 0x18]
        mov eax, dword ptr [esp + 0x9c]
        pop edi
        mov dword ptr [ecx], edx
        mov ecx, dword ptr [esp + 0x5c]
        mov edx, dword ptr [esp + 0x10]
        and eax, 0xff008000
        shl ecx, 0x10
        or eax, ecx
        pop esi
        or eax, edx
        pop ebp
        or ah, -0x80
        pop ebx
        add esp, 0x58
        ret
  }
}

// Main [005176CA, 00517762), Server [005171DA, 00517272).
// Refresh the group height and propagate the ID.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(set_collision_query_group_id_005176ca,
                      set_collision_query_group_id_005171da)(void *, void *,
                                                             U) {
  __asm {
        push ecx
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esi + 0x14]
        lea edx, [esi + 0x34]
        mov eax, ecx
        shl eax, 0x4
        add eax, ecx
        lea eax, [eax + 4 * eax]
        lea ecx, [ecx + 4 * eax]
        mov eax, dword ptr [QUERY_TRACK_SEGMENTS]
        shl ecx, 0x4
        add ecx, eax
        mov dword ptr [edx], 0x0
        fld dword ptr [ecx + 0x8]
        fmul dword ptr [esi + 0x18]
        fadd dword ptr [ecx + 0x4]
        fst dword ptr [esp + 0x4]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 0x5
        jp loc_517225
        mov dword ptr [esp + 0x4], 0x0
        jmp loc_517241
    loc_517225:
        fld dword ptr [esp + 0x4]
        fcomp dword ptr [QUERY_TRACK_LENGTH]
        fnstsw ax
        and eax, 0x4100
        jne loc_517241
        mov eax, dword ptr [QUERY_TRACK_LENGTH]
        mov dword ptr [esp + 0x4], eax
    loc_517241:
        lea eax, [esp + 0xc]
        push eax
        mov eax, dword ptr [esi + 0x1c]
        push edx
        mov edx, dword ptr [esi + 0x18]
        push edx
        mov edx, dword ptr [esp + 0x10]
        push eax
        mov eax, dword ptr [esi + 0x38]
        push edx
        push eax
        push ecx
        call QUERY_ADJUST_TRACK_SURFACE
        mov ecx, dword ptr [esp + 0x28]
        add esp, 0x1c
        push ecx
        mov ecx, esi
        call QUERY_SET_HOLDER_ID
        pop esi
        pop ecx
        ret 0x4
  }
}

// Main [0051776A, 00517B87), Server [0051727A, 00517697).
// Project the contact into track coordinates, then propagate it to the holder
// children.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(update_collision_query_group_0051776a,
                      update_collision_query_group_0051727a)(void *, void *, U,
                                                             const U *, U) {
  __asm {
        sub esp, 0x10
        mov eax, dword ptr [esp + 0x14]
        push ebx
        push ebp
        push esi
        mov esi, ecx
        push edi
        mov dword ptr [esp + 0x10], 0x0
        mov ecx, dword ptr [esi + 0x40]
        mov edx, dword ptr [esi + 0x14]
        mov dword ptr [esi + 0x30], eax
        mov dword ptr [esp + 0x1c], ecx
    loc_51729c:
        mov eax, edx
        mov ecx, dword ptr [QUERY_TRACK_SEGMENTS]
        shl eax, 0x4
        add eax, edx
        lea eax, [eax + 4 * eax]
        lea ebp, [edx + 4 * eax]
        shl ebp, 0x4
        add ecx, ebp
        mov dword ptr [esp + 0x18], ebp
        mov eax, dword ptr [ecx]
        cmp eax, 0x1
        mov eax, dword ptr [esp + 0x28]
        fld dword ptr [eax]
        fsub dword ptr [ecx + 0x30]
        fld dword ptr [eax + 0x4]
        fsub dword ptr [ecx + 0x34]
        fld st(0)
        jne loc_5172fd
        fmul dword ptr [ecx + 0x3c]
        fld st(2)
        fmul dword ptr [ecx + 0x38]
        faddp st(1), st(0)
        fstp dword ptr [esi + 0x18]
        fmul dword ptr [ecx + 0x44]
        fxch st(1)
        fmul dword ptr [ecx + 0x40]
        faddp st(1), st(0)
        fstp dword ptr [esi + 0x1c]
        mov eax, dword ptr [ecx + 0x44]
        mov dword ptr [esi + 0x20], eax
        fld dword ptr [ecx + 0x40]
        fchs
        fstp dword ptr [esi + 0x24]
        jmp loc_5173b4
    loc_5172fd:
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        mov eax, 0xbe7ffffd
        faddp st(1), st(0)
        fst dword ptr [esp + 0x14]
        mov ebx, dword ptr [esp + 0x14]
        fld dword ptr [track_half_006ea44c]
        sub eax, ebx
        shr eax, 1
        fmul st(0), st(1)
        mov dword ptr [esp + 0x14], eax
        fld dword ptr [esp + 0x14]
        fmul dword ptr [esp + 0x14]
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 0x14]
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
        fstp dword ptr [esi + 0x18]
        fld st(0)
        fmul st(0), st(2)
        fsubr dword ptr [ecx + 0x40]
        fmul dword ptr [ecx + 0x10]
        fstp dword ptr [esi + 0x1c]
        fmul dword ptr [ecx + 0x10]
        fstp dword ptr [esp + 0x14]
        fstp st(0)
        fld dword ptr [esp + 0x14]
        fmul st(0), st(1)
        fchs
        fstp dword ptr [esi + 0x20]
        fstp st(0)
        fld dword ptr [esp + 0x14]
        fmul st(0), st(1)
        fstp dword ptr [esi + 0x24]
        fstp st(0)
    loc_5173b4:
        fld dword ptr [esi + 0x18]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 0x100
        jne loc_517479
        fld dword ptr [esi + 0x18]
        fcomp dword ptr [ecx + 0x14]
        fnstsw ax
        test ah, 0x41
        jnp loc_517514
        mov ecx, dword ptr [QUERY_TRACK_SEGMENTS]
        mov al, byte ptr [ecx + ebp + 0x18]
        lea edi, [ecx + ebp]
        test al, 0x1
        jne loc_51743b
        mov ecx, dword ptr [esi + 0x3c]
        lea eax, [ecx + 8 * ecx]
        mov eax, dword ptr [edi + 8 * eax + 0x78]
        test eax, eax
        mov dword ptr [esp + 0x14], eax
        jl loc_517514
        mov ebx, dword ptr [esi + 0x40]
        inc ecx
        cmp ecx, ebx
        jg loc_51742b
        lea ebp, [ecx + 8 * ecx]
        lea ebp, [edi + 8 * ebp + 0x78]
    loc_517411:
        mov edi, dword ptr [ebp]
        inc eax
        cmp edi, eax
        jne loc_517514
        inc ecx
        add ebp, 0x48
        cmp ecx, ebx
        mov eax, edi
        jle loc_517411
        mov ebp, dword ptr [esp + 0x18]
    loc_51742b:
        mov ecx, dword ptr [esp + 0x14]
        mov dword ptr [esi + 0x3c], ecx
        mov dword ptr [esi + 0x40], eax
        mov ecx, dword ptr [QUERY_TRACK_SEGMENTS]
    loc_51743b:
        fld dword ptr [esi + 0x18]
        fsub dword ptr [track_one_006e97d8]
        mov eax, dword ptr [QUERY_TRACK_SEGMENT_COUNT]
        inc edx
        cmp edx, eax
        fmul dword ptr [ecx + ebp + 0x8]
        jl loc_517454
        xor edx, edx
    loc_517454:
        mov eax, edx
        shl eax, 0x4
        add eax, edx
        lea eax, [eax + 4 * eax]
        lea eax, [edx + 4 * eax]
        shl eax, 0x4
        fmul dword ptr [eax + ecx + 0xc]
        mov eax, dword ptr [esp + 0x10]
        mov dword ptr [esp + 0x10], 0x1
        jmp loc_517502
    loc_517479:
        mov ecx, dword ptr [QUERY_TRACK_SEGMENTS]
        mov al, byte ptr [ecx + ebp + 0x18]
        lea edi, [ecx + ebp]
        test al, 0x2
        jne loc_5174d1
        mov ecx, dword ptr [esi + 0x3c]
        lea eax, [ecx + 8 * ecx]
        mov eax, dword ptr [edi + 8 * eax + 0x7c]
        test eax, eax
        mov dword ptr [esp + 0x14], eax
        jl loc_517514
        mov ebx, dword ptr [esi + 0x40]
        inc ecx
        cmp ecx, ebx
        jg loc_5174c1
        lea ebp, [ecx + 8 * ecx]
        lea ebp, [edi + 8 * ebp + 0x7c]
    loc_5174ab:
        mov edi, dword ptr [ebp]
        inc eax
        cmp edi, eax
        jne loc_517514
        inc ecx
        add ebp, 0x48
        cmp ecx, ebx
        mov eax, edi
        jle loc_5174ab
        mov ebp, dword ptr [esp + 0x18]
    loc_5174c1:
        mov ecx, dword ptr [esp + 0x14]
        mov dword ptr [esi + 0x3c], ecx
        mov dword ptr [esi + 0x40], eax
        mov ecx, dword ptr [QUERY_TRACK_SEGMENTS]
    loc_5174d1:
        fld dword ptr [ecx + ebp + 0x8]
        fmul dword ptr [esi + 0x18]
        dec edx
        jns loc_5174e2
        mov edx, dword ptr [QUERY_TRACK_SEGMENT_COUNT]
        dec edx
    loc_5174e2:
        mov eax, edx
        shl eax, 0x4
        add eax, edx
        lea eax, [eax + 4 * eax]
        lea eax, [edx + 4 * eax]
        shl eax, 0x4
        fmul dword ptr [eax + ecx + 0xc]
        mov eax, dword ptr [esp + 0x10]
        mov dword ptr [esp + 0x10], 0x2
    loc_517502:
        mov ecx, dword ptr [esp + 0x10]
        fstp dword ptr [esi + 0x18]
        or ecx, eax
        cmp ecx, 0x3
        jne loc_51729c
    loc_517514:
        cmp edx, dword ptr [esi + 0x14]
        je loc_51753d
        mov ecx, dword ptr [esi + 0x40]
        mov eax, dword ptr [esp + 0x1c]
        sub ecx, eax
        mov dword ptr [esi + 0x14], edx
        je loc_51753d
        mov eax, dword ptr [esi + 0x10]
        test eax, eax
        je loc_51753d
    loc_51752e:
        mov ebx, dword ptr [eax + 0x30]
        add ebx, ecx
        mov dword ptr [eax + 0x30], ebx
        mov eax, dword ptr [eax + 0x18]
        test eax, eax
        jne loc_51752e
    loc_51753d:
        mov eax, edx
        mov ebx, dword ptr [esp + 0x28]
        shl eax, 0x4
        add eax, edx
        mov edi, dword ptr [QUERY_TRACK_SEGMENTS]
        mov ecx, dword ptr [ebx + 0x4]
        lea eax, [eax + 4 * eax]
        lea edx, [edx + 4 * eax]
        shl edx, 0x4
        add edx, edi
        mov edi, dword ptr [esp + 0x2c]
        mov dword ptr [esp + 0x2c], ecx
        mov ecx, dword ptr [ebx]
        mov dword ptr [esp + 0x28], ecx
        mov ecx, dword ptr [esi + 0x18]
        mov dword ptr [esp + 0x18], ecx
        mov ecx, dword ptr [esi + 0x1c]
        mov eax, edi
        mov dword ptr [esp + 0x14], ecx
        mov ecx, dword ptr [edx + 0x58]
        shr eax, 0x18
        cmp eax, ecx
        jl loc_517586
        mov eax, ecx
    loc_517586:
        lea eax, [eax + 8 * eax]
        lea ecx, [edx + 4 * eax + 0x578]
    loc_517590:
        mov eax, dword ptr [ecx + 0x8]
        test eax, eax
        je loc_5175af
        fld dword ptr [esp + 0x28]
        fsub dword ptr [ecx + 0x14]
        fmul dword ptr [ecx + 0x20]
        fld dword ptr [esp + 0x2c]
        fsub dword ptr [ecx + 0x18]
        fmul dword ptr [ecx + 0x1c]
        fsubp st(1), st(0)
        jmp loc_5175bd
    loc_5175af:
        fld dword ptr [esp + 0x18]
        fmul dword ptr [ecx + 0x10]
        fadd dword ptr [ecx + 0xc]
        fsub dword ptr [esp + 0x14]
    loc_5175bd:
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 0x100
        je loc_5175d1
        add ecx, 0x24
        jmp loc_517590
    loc_5175d1:
        mov eax, dword ptr [ecx - 0x1c]
        sub ecx, 0x24
        test eax, eax
        je loc_5175f3
        fld dword ptr [esp + 0x28]
        fsub dword ptr [ecx + 0x14]
        fmul dword ptr [ecx + 0x20]
        fld dword ptr [esp + 0x2c]
        fsub dword ptr [ecx + 0x18]
        fmul dword ptr [ecx + 0x1c]
        fsubp st(1), st(0)
        jmp loc_517601
    loc_5175f3:
        fld dword ptr [esp + 0x18]
        fmul dword ptr [ecx + 0x10]
        fadd dword ptr [ecx + 0xc]
        fsub dword ptr [esp + 0x14]
    loc_517601:
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 0x100
        je loc_5175d1
        mov ecx, dword ptr [ecx]
        mov dword ptr [esi + 0x34], 0x0
        mov dword ptr [esi + 0x38], ecx
        lea ecx, [esi + 0x34]
        fld dword ptr [edx + 0x8]
        fmul dword ptr [esi + 0x18]
        fadd dword ptr [edx + 0x4]
        fst dword ptr [esp + 0x28]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 0x5
        jp loc_517643
        mov dword ptr [esp + 0x28], 0x0
        jmp loc_51765f
    loc_517643:
        fld dword ptr [esp + 0x28]
        fcomp dword ptr [QUERY_TRACK_LENGTH]
        fnstsw ax
        and eax, 0x4100
        jne loc_51765f
        mov eax, dword ptr [QUERY_TRACK_LENGTH]
        mov dword ptr [esp + 0x28], eax
    loc_51765f:
        lea eax, [esp + 0x28]
        push eax
        mov eax, dword ptr [esi + 0x1c]
        push ecx
        mov ecx, dword ptr [esi + 0x18]
        push ecx
        mov ecx, dword ptr [esp + 0x34]
        push eax
        mov eax, dword ptr [esi + 0x38]
        push ecx
        push eax
        push edx
        call QUERY_ADJUST_TRACK_SURFACE
        mov ecx, dword ptr [esp + 0x40]
        add esp, 0x1c
        push edi
        push ebx
        push ecx
        mov ecx, esi
        call QUERY_SET_HOLDER_CONTACT
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x10
        ret 0xc
  }
}

// Main [00517CAA, 00517D68), Server [005177BA, 00517878).
__declspec(naked) void __fastcall SESSION_MODEL_PROFILE(
    update_collision_query_variant_00517caa,
    update_collision_query_variant_005177ba)(void *, void *, U, const U *, U) {
  __asm {
        mov edx, [ecx+14h]
        push esi
        mov eax, edx
        mov esi, [esp+8]
        shl eax, 4
        add eax, edx
        mov [ecx+24h], esi
        lea eax, [eax+eax*4]
        lea eax, [edx+eax*4]
        mov edx, dword ptr [QUERY_TRACK_SEGMENTS]
        shl eax, 4
        add eax, edx
        mov edx, dword ptr [eax]
        cmp edx, 1
        mov edx, [esp+0Ch]
        jne curved
        fld dword ptr [edx+4]
        fsub dword ptr [eax+34h]
        fmul dword ptr [eax+3Ch]
        fld dword ptr [edx]
        fsub dword ptr [eax+30h]
        fmul dword ptr [eax+38h]
        mov eax, [esp+10h]
        push eax
        push edx
        faddp st(1), st(0)
        push esi
        fstp dword ptr [ecx+20h]
        call QUERY_SET_HOLDER_CONTACT
        pop esi
        ret 0Ch
    curved:
        fld dword ptr [edx]
        fsub dword ptr [eax+30h]
        fld dword ptr [edx+4]
        fsub dword ptr [eax+34h]
        fld st(0)
        fmul dword ptr [eax+38h]
        fld st(2)
        fmul dword ptr [eax+3Ch]
        fsubp st(1), st(0)
        fxch st(1)
        fmul dword ptr [eax+3Ch]
        fxch st(2)
        fmul dword ptr [eax+38h]
        faddp st(2), st(0)
        fxch st(1)
        fpatan
        fmul dword ptr [eax+48h]
        fst dword ptr [ecx+20h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp lower_done
        mov dword ptr [ecx+20h], 0
    lower_done:
        fld dword ptr [ecx+20h]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 4100h
        jne upper_done
        mov dword ptr [ecx+20h], 3F800000h
    upper_done:
        mov eax, [esp+10h]
        push eax
        push edx
        push esi
        call QUERY_SET_HOLDER_CONTACT
        pop esi
        ret 0Ch
  }
}

#if !defined(NR2003_SERVER_FOREGROUND)
const void *const contact_group_table_006f4660[6] = {
    reinterpret_cast<const void *>(
        &physics::delete_collision_query_group_00519620),
    reinterpret_cast<const void *>(&query_holder_00434870),
    reinterpret_cast<const void *>(&holder_has_hit_005756d0),
    reinterpret_cast<const void *>(&update_collision_query_group_0051776a),
    reinterpret_cast<const void *>(&set_collision_query_group_id_005176ca),
    reinterpret_cast<const void *>(
        &physics::main_collision_primitives::collision_no_contacts_00434860),
};

const void *const contact_group_table_006f4678[6] = {
    reinterpret_cast<const void *>(
        &physics::delete_collision_query_group_00519640),
    reinterpret_cast<const void *>(&query_holder_00434870),
    reinterpret_cast<const void *>(&holder_has_hit_005756d0),
    reinterpret_cast<const void *>(&update_collision_query_variant_00517caa),
    reinterpret_cast<const void *>(&set_holder_id_005756e0),
    reinterpret_cast<const void *>(
        &physics::main_collision_primitives::collision_no_contacts_00434860),
};
#endif
} // namespace SESSION_MODEL_NAMESPACE

#undef QUERY_TRACK_SEGMENTS
#undef QUERY_TRACK_LENGTH
#undef QUERY_TRACK_SEGMENT_COUNT
#undef QUERY_ADJUST_TRACK_SURFACE
#undef QUERY_SET_HOLDER_ID
#undef QUERY_SET_HOLDER_CONTACT

#pragma optimize("", on)
#pragma runtime_checks("", restore)
