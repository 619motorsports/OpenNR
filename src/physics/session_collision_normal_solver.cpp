#include "session_collision_helpers.h"
#include "core/game_server_model_updates.h"
#include "core/model_frame_lookups.h"
#include "core/session_model_geometry.h"
#include "physics/damage_update.h"
#include "physics/model_material_force.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "graphics/main_model_render_selection.h"

namespace nr2003::server {
std::uint32_t __cdecl transform_replay_vector_005f6830(float*, const float*, const float*);
}
#else
#include "graphics/main_model_render_update.h"
#include "menus/audio_tick.h"
#endif

#define NORMAL_SOLVER SESSION_MODEL_PROFILE(solve_normal_contact_00575920, solve_normal_contact_00575430)
#define NORMAL_FORCE_SCALE SESSION_MODEL_PROFILE(compute_normal_force_scale_00575890, compute_normal_force_scale_005753a0)
#define NORMAL_TRANSFORM SESSION_MODEL_PROFILE(menus::transform_audio_voice_vector_005f6d20, server::transform_replay_vector_005f6830)
#define NORMAL_DAMAGE_SCALE SESSION_MODEL_PROFILE(nr::physics::get_damage_scale_00547ec0, server::get_damage_scale_005479d0)
#define NORMAL_FRAME_CHANNEL SESSION_MODEL_PROFILE(core::model_frame_channel_00579ec0, server::model_frame_channel_005799d0)
#define NORMAL_MATERIAL_FORCE SESSION_MODEL_PROFILE(nr::physics::solve_material_force_00579f10, server::solve_material_force_00579a20)
#define NORMAL_MATERIAL_RESPONSE SESSION_MODEL_PROFILE(core::model_material_response_00579e50, server::model_material_response_00579960)
#define NORMAL_SELECTED_MODEL SESSION_MODEL_PROFILE(core::selected_server_model_0055ab00, server::selected_model_index_0055a610)
#define NORMAL_BANK_REFRESH SESSION_MODEL_PROFILE(core::ServerBankModel::refresh_00577cb0, server::ServerBankModel::refresh_005777c0)
#define NORMAL_LOCATE_REGION SESSION_MODEL_PROFILE(locate_model_contact_region_0054a710, locate_model_contact_region_0054a220)
#define NORMAL_REGION_MATERIAL SESSION_MODEL_PROFILE(contact_region_material_00547dd0, contact_region_material_005478e0)
#define NORMAL_QUEUE_CONTACT SESSION_MODEL_PROFILE(queue_model_contact_0054a760, queue_model_contact_0054a270)
#define NORMAL_FRAME_SOURCE SESSION_MODEL_PROFILE(server_bank_counter_00d358f4, server_zero_state_00760000 + 0x5d4964)
#define NORMAL_RENDER_PACKET SESSION_MODEL_PROFILE(model_render_packet_00c7e75c, server_zero_state_00760000 + 0x51d7cc)
#define NORMAL_MODEL_OBJECTS SESSION_MODEL_PROFILE(server_model_objects_00883500, server_zero_state_00760000 + 0x122570)
#define NORMAL_CONTACT_EPSILON SESSION_MODEL_PROFILE(collision_contact_epsilon_006f49d4, collision_contact_epsilon_006f39d4)

namespace nr2003::physics {
using Word = std::uint32_t;
const Word NORMAL_CONTACT_EPSILON = 0x33d6bf95u;

int __cdecl NORMAL_LOCATE_REGION(Word, const void*);
Word __cdecl NORMAL_REGION_MATERIAL(Word);
void __cdecl NORMAL_QUEUE_CONTACT(void*, float, Word, Word, const void*,
    const void*, const void*, const void*, Word, float, void*, const void*);

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
using server::server_zero_state_00760000;
#else
using core::server_bank_counter_00d358f4;
using core::server_model_objects_00883500;
using network::model_render_packet_00c7e75c;
#endif

// Both images use the same immutable bits and operand widths.
const Word one = 0x3f800000u;
const std::uint64_t double_two = 0x4000000000000000ull;
const Word half = 0x3f000000u;
const Word zero = 0x00000000u;
const Word angle_bias = 0x3dcccccdu;
const Word angle_limit = 0x3f666666u;
const Word negative_slop = 0xbc23d70au;
const Word contact_clip = 0x461c4000u;
const std::uint8_t normal_material_enabled[20] = {1, 1, 1, 1, 1};
const Word force_numerator = 0x482fc800u;
const Word force_offset = 0x47ea6000u;
const Word force_threshold = 0x476a6000u;
const Word angle_ratio = 0x41855555u;
const Word angle_boundary = 0x3f75c28fu;

// Keep the original ECX receiver and the solver's return address in the callee.
__declspec(naked) void __fastcall refresh_collision_bank(void*, void*) {
    __asm { jmp NORMAL_BANK_REFRESH }
}

// Main 00575890 / Server 005753A0: returns the projected damage scale in ST0.
__declspec(naked) void __fastcall NORMAL_FORCE_SCALE(void*, void*, Word, Word, Word, Word) {
    __asm {
        sub esp, 0xc
        push esi
        mov esi, ecx
        lea edx, [esp + 0x4]
        mov ecx, dword ptr [esi + 0x4]
        lea eax, [esi + 0x14]
        add ecx, 0xf0
        push eax
        push ecx
        push edx
        call NORMAL_TRANSFORM
        mov eax, dword ptr [esp + 0x24]
        add esp, 0xc
        fld dword ptr [esp + 0xc]
        fmul dword ptr [eax + 0x8]
        fld dword ptr [esp + 0x8]
        fmul dword ptr [eax + 0x4]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x4]
        fmul dword ptr [eax]
        faddp st(1), st(0)
        fstp dword ptr [esp + 0x18]
        call NORMAL_DAMAGE_SCALE
        fmul dword ptr [esi + 0x20]
        mov al, byte ptr [esp + 0x20]
        test al, al
        fmul dword ptr [esp + 0x18]
        fchs
        je slot_5753f9
        fchs
    slot_5753f9:
        fcom dword ptr [force_threshold]
        fnstsw ax
        test ah, 0x5
        jnp slot_575422
        fadd dword ptr [force_offset]
        fdivr dword ptr [force_numerator]
        fsubr dword ptr [one]
        fcom dword ptr [esi + 0x3c]
        fnstsw ax
        test ah, 0x5
        jp slot_575427
    slot_575422:
        fstp st(0)
        fld dword ptr [esi + 0x3c]
    slot_575427:
        pop esi
        add esp, 0xc
        ret 0x10
    }
}

} // namespace

// Main 00575920 / Server 00575430: resolve the frame, solve, and queue the contact.
// Branch labels use Server addresses; keep the live loads at their original sites.
__declspec(naked) void __fastcall NORMAL_SOLVER(void*, void*, Word, Word, Word, Word, Word) {
    __asm {
        mov eax, dword ptr [esp + 0x8]
        sub esp, 0xb4
        push esi
        mov esi, ecx
        test dword ptr [eax + 0x4], 0x40000000
        jne slot_575fdb
        mov ecx, dword ptr [NORMAL_FRAME_SOURCE]
        push ebx
        push ebp
        push edi
        mov edi, dword ptr [esp + 0xd0]
        lea edx, [esp + 0x74]
        push edi
        push ecx
        push edx
        call NORMAL_TRANSFORM
        mov ecx, dword ptr [NORMAL_FRAME_SOURCE]
        lea eax, [esp + 0x80]
        add ecx, 0x24
        lea edx, [esp + 0x80]
        add esp, 0xc
        mov dword ptr [esp + 0x18], eax
        mov dword ptr [esp + 0x10], ecx
        mov dword ptr [esp + 0x14], edx
        mov eax, dword ptr [esp + 0x14]
        mov ebx, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esp + 0x18]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 0x4]
        fadd dword ptr [ecx + 0x4]
        fld dword ptr [ebx + 0x8]
        fadd dword ptr [ecx + 0x8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 0x4]
        fstp dword ptr [eax + 0x8]
        mov eax, dword ptr [esp + 0xd8]
        lea ecx, [esp + 0x24]
        fld dword ptr [esp + 0x74]
        fsub dword ptr [eax]
        push ecx
        lea edx, [esp + 0x28]
        fstp dword ptr [esp + 0x64]
        fld dword ptr [esp + 0x7c]
        fsub dword ptr [eax + 0x4]
        fstp dword ptr [esp + 0x68]
        fld dword ptr [esp + 0x80]
        fsub dword ptr [eax + 0x8]
        mov eax, dword ptr [esi + 0x4]
        add eax, 0xf0
        push eax
        push edx
        fstp dword ptr [esp + 0x74]
        fld dword ptr [edi + 0x8]
        fmul dword ptr [eax + 0x38]
        fld dword ptr [edi + 0x4]
        fmul dword ptr [eax + 0x3c]
        fsubp st(1), st(0)
        fld dword ptr [edi]
        fmul dword ptr [eax + 0x3c]
        fld dword ptr [eax + 0x34]
        fmul dword ptr [edi + 0x8]
        fsubp st(1), st(0)
        fld dword ptr [eax + 0x34]
        fmul dword ptr [edi + 0x4]
        fld dword ptr [edi]
        fmul dword ptr [eax + 0x38]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x38]
        fxch st(1)
        fstp dword ptr [esp + 0x30]
        fstp dword ptr [esp + 0x34]
        call NORMAL_TRANSFORM
        mov eax, dword ptr [esi + 0x4]
        lea ecx, [esp + 0x30]
        add eax, 0xa4
        lea edx, [esp + 0x30]
        add esp, 0xc
        mov dword ptr [esp + 0x18], eax
        mov dword ptr [esp + 0x10], ecx
        mov dword ptr [esp + 0x14], edx
        mov eax, dword ptr [esp + 0x14]
        mov ebx, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esp + 0x18]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 0x4]
        fadd dword ptr [ecx + 0x4]
        fld dword ptr [ebx + 0x8]
        fadd dword ptr [ecx + 0x8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 0x4]
        fstp dword ptr [eax + 0x8]
        mov eax, dword ptr [esi + 0x4]
        push edi
        add eax, 0xf0
        lea ecx, [esp + 0x90]
        push eax
        push ecx
        call NORMAL_TRANSFORM
        mov ebp, dword ptr [esp + 0xd4]
        add esp, 0xc
        mov eax, dword ptr [ebp + 0x4]
        test eax, eax
        je slot_575712
        lea edx, [esp + 0x60]
        add eax, 0xf0
        push edx
        push eax
        lea eax, [esp + 0x38]
        push eax
        call NORMAL_TRANSFORM
        mov eax, dword ptr [ebp + 0x4]
        lea edx, [esp + 0xb4]
        lea ecx, [eax + 0x124]
        add eax, 0xf0
        push ecx
        push eax
        push edx
        call NORMAL_TRANSFORM
        mov ecx, dword ptr [esi + 0x4]
        mov eax, dword ptr [ebp + 0x4]
        add ecx, 0x98
        add eax, 0x98
        lea edx, [esp + 0x6c]
        add esp, 0x18
        fld dword ptr [ecx]
        fsub dword ptr [eax]
        mov dword ptr [esp + 0x14], edx
        fstp dword ptr [esp + 0x54]
        fld dword ptr [ecx + 0x4]
        fsub dword ptr [eax + 0x4]
        fstp dword ptr [esp + 0x58]
        fld dword ptr [ecx + 0x8]
        fsub dword ptr [eax + 0x8]
        lea eax, [esp + 0x8c]
        lea ecx, [esp + 0x54]
        mov dword ptr [esp + 0x18], eax
        mov dword ptr [esp + 0x10], ecx
        fstp dword ptr [esp + 0x5c]
        mov eax, dword ptr [esp + 0x14]
        mov ebx, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esp + 0x18]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 0x4]
        fadd dword ptr [ecx + 0x4]
        fld dword ptr [ebx + 0x8]
        fadd dword ptr [ecx + 0x8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 0x4]
        fstp dword ptr [eax + 0x8]
        fld dword ptr [esp + 0x58]
        fmul dword ptr [esp + 0xa8]
        fld dword ptr [esp + 0xac]
        fmul dword ptr [esp + 0x54]
        mov eax, dword ptr [ebp + 0x4]
        lea ecx, [esp + 0x98]
        add eax, 0xa4
        lea edx, [esp + 0x98]
        fsubp st(1), st(0)
        mov dword ptr [esp + 0x18], eax
        mov dword ptr [esp + 0x10], ecx
        mov dword ptr [esp + 0x14], edx
        fstp dword ptr [esp + 0xa0]
        fld dword ptr [esp + 0xac]
        fmul dword ptr [esp + 0x5c]
        fld dword ptr [esp + 0xb0]
        fmul dword ptr [esp + 0x58]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x98]
        fld dword ptr [esp + 0xb0]
        fmul dword ptr [esp + 0x54]
        fld dword ptr [esp + 0x5c]
        fmul dword ptr [esp + 0xa8]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x9c]
        mov eax, dword ptr [esp + 0x14]
        mov ebx, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esp + 0x18]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 0x4]
        fadd dword ptr [ecx + 0x4]
        fld dword ptr [ebx + 0x8]
        fadd dword ptr [ecx + 0x8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 0x4]
        fstp dword ptr [eax + 0x8]
        fld dword ptr [esp + 0x24]
        fsub dword ptr [esp + 0x98]
        fstp dword ptr [esp + 0x24]
        fld dword ptr [esp + 0x28]
        fsub dword ptr [esp + 0x9c]
        fstp dword ptr [esp + 0x28]
        fld dword ptr [esp + 0x2c]
        fsub dword ptr [esp + 0xa0]
        fstp dword ptr [esp + 0x2c]
        jmp slot_57572a
    slot_575712:
        mov eax, dword ptr [esp + 0x60]
        mov ecx, dword ptr [esp + 0x64]
        mov edx, dword ptr [esp + 0x68]
        mov dword ptr [esp + 0x30], eax
        mov dword ptr [esp + 0x34], ecx
        mov dword ptr [esp + 0x38], edx
    slot_57572a:
        mov ecx, dword ptr [esp + 0xcc]
        mov edx, dword ptr [ebp + 0x4]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0xc]
        fld dword ptr [esp + 0x28]
        mov ebp, eax
        fmul dword ptr [ebp + 0x4]
        fld dword ptr [esp + 0x2c]
        fmul dword ptr [ebp + 0x8]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x24]
        fmul dword ptr [ebp]
        faddp st(1), st(0)
        fst dword ptr [esp + 0xa4]
        fmul dword ptr [ebp]
        fstp dword ptr [esp + 0x48]
        fld dword ptr [esp + 0xa4]
        fmul dword ptr [ebp + 0x4]
        fstp dword ptr [esp + 0x4c]
        fld dword ptr [esp + 0xa4]
        fmul dword ptr [ebp + 0x8]
        fld dword ptr [esp + 0x24]
        fsub dword ptr [esp + 0x48]
        fstp dword ptr [esp + 0x48]
        fld dword ptr [esp + 0x28]
        fsub dword ptr [esp + 0x4c]
        fstp dword ptr [esp + 0x4c]
        fsubr dword ptr [esp + 0x2c]
        fld dword ptr [esp + 0x48]
        fmul dword ptr [esp + 0x48]
        fld st(1)
        fmul st(0), st(2)
        faddp st(1), st(0)
        fld dword ptr [esp + 0x4c]
        fmul dword ptr [esp + 0x4c]
        faddp st(1), st(0)
        fsqrt
        fst dword ptr [esp + 0x6c]
        fcomp dword ptr [NORMAL_CONTACT_EPSILON]
        fnstsw ax
        and eax, 0x4100
        jne slot_5757ec
        fld dword ptr [one]
        fdiv dword ptr [esp + 0x6c]
        fld dword ptr [esp + 0x48]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x48]
        fld dword ptr [esp + 0x4c]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x4c]
        fxch st(1)
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x50]
        jmp slot_57580c
    slot_5757ec:
        mov dword ptr [esp + 0x48], 0x0
        mov dword ptr [esp + 0x4c], 0x0
        mov dword ptr [esp + 0x50], 0x0
        mov dword ptr [esp + 0x6c], 0x0
    slot_57580c:
        fstp st(0)
        fld dword ptr [esp + 0x38]
        fmul dword ptr [ebp + 0x8]
        fld dword ptr [esp + 0x34]
        fmul dword ptr [ebp + 0x4]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x30]
        fmul dword ptr [ebp]
        faddp st(1), st(0)
        fld st(0)
        fmul dword ptr [ebp]
        fstp dword ptr [esp + 0x24]
        fld st(0)
        fmul dword ptr [ebp + 0x4]
        fstp dword ptr [esp + 0x28]
        fmul dword ptr [ebp + 0x8]
        fstp dword ptr [esp + 0x2c]
        fld dword ptr [esp + 0x30]
        fsub dword ptr [esp + 0x24]
        fld dword ptr [esp + 0x34]
        fsub dword ptr [esp + 0x28]
        fstp dword ptr [esp + 0x34]
        fld dword ptr [esp + 0x38]
        fsub dword ptr [esp + 0x2c]
        fld st(1)
        fmul st(0), st(2)
        fld st(1)
        fmul st(0), st(2)
        faddp st(1), st(0)
        fld dword ptr [esp + 0x34]
        fmul dword ptr [esp + 0x34]
        faddp st(1), st(0)
        fsqrt
        fst dword ptr [esp + 0x70]
        fcomp dword ptr [NORMAL_CONTACT_EPSILON]
        fnstsw ax
        and eax, 0x4100
        jne slot_5758ab
        fld dword ptr [one]
        fdiv dword ptr [esp + 0x70]
        fld st(0)
        fmul st(0), st(3)
        fstp dword ptr [esp + 0x30]
        fld dword ptr [esp + 0x34]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x34]
        fxch st(1)
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x38]
        jmp slot_5758cb
    slot_5758ab:
        mov dword ptr [esp + 0x30], 0x0
        mov dword ptr [esp + 0x34], 0x0
        mov dword ptr [esp + 0x38], 0x0
        mov dword ptr [esp + 0x70], 0x0
    slot_5758cb:
        mov eax, dword ptr [esi + 0x4]
        mov edx, dword ptr [esp + 0xc8]
        fstp st(0)
        mov ecx, dword ptr [eax + 0x1ac]
        mov eax, dword ptr [edx + 0x4]
        test eax, eax
        fstp st(0)
        mov dword ptr [esp + 0x18], ecx
        je slot_5758f8
        fld dword ptr [esp + 0x18]
        fmul dword ptr [eax + 0x1ac]
        fstp dword ptr [esp + 0x18]
    slot_5758f8:
        mov ebx, dword ptr [esp + 0xcc]
        mov eax, dword ptr [esi + 0x10]
        mov ecx, dword ptr [ebx + 0x4]
        and ecx, 0x3fffffff
        push ecx
        push eax
        call NORMAL_FRAME_CHANNEL
        mov ecx, dword ptr [esi + 0x10]
        add esp, 0x8
        fstp dword ptr [esp + 0x14]
        fld dword ptr [one]
        cmp ecx, 0x11
        jne slot_5759d9
        mov edx, dword ptr [ebx + 0x4]
        and edx, 0x3fffffff
        mov al, byte ptr [edx + normal_material_enabled]
        test al, al
        je slot_5759d9
        fld dword ptr [esi + 0x2c]
        fsub dword ptr [edi + 0x8]
        fdiv dword ptr [esi + 0x30]
        fst dword ptr [esp + 0x10]
        fcomp dword ptr [angle_limit]
        fnstsw ax
        and eax, 0x4100
        jne slot_5759d9
        fstp st(0)
        fld dword ptr [esp + 0x10]
        fcomp dword ptr [angle_boundary]
        fnstsw ax
        and eax, 0x4100
        jne slot_57598d
        fld dword ptr [esp + 0x6c]
        fsqrt
        fmul dword ptr [half]
        fadd dword ptr [one]
        fld dword ptr [angle_bias]
        jmp slot_5759cf
    slot_57598d:
        fld dword ptr [angle_boundary]
        fsub dword ptr [esp + 0x10]
        fmul dword ptr [angle_ratio]
        fstp dword ptr [esp + 0x10]
        fld dword ptr [esp + 0x6c]
        fsqrt
        fld dword ptr [one]
        fsub dword ptr [esp + 0x10]
        fmulp st(1), st(0)
        fmul dword ptr [half]
        fadd dword ptr [one]
        fld dword ptr [esp + 0x10]
        fmul dword ptr [angle_limit]
        fadd dword ptr [angle_bias]
    slot_5759cf:
        fdiv st(0), st(1)
        fmul dword ptr [esp + 0x14]
        fstp dword ptr [esp + 0x14]
    slot_5759d9:
        mov eax, dword ptr [esp + 0x18]
        mov edx, dword ptr [esp + 0x70]
        fmul dword ptr [esp + 0xd4]
        push eax
        mov eax, dword ptr [esp + 0x70]
        push edx
        mov edx, dword ptr [esp + 0xac]
        push ecx
        fstp dword ptr [esp]
        push eax
        push edx
        lea eax, [esp + 0x44]
        lea edx, [esp + 0x5c]
        push eax
        mov eax, dword ptr [esp + 0x2c]
        push edx
        mov edx, dword ptr [ebx + 0x4]
        push ebp
        and edx, 0x3fffffff
        push eax
        push edx
        push ecx
        lea eax, [esp + 0x48]
        lea ecx, [esp + 0x4c]
        push eax
        lea edx, [esp + 0x6c]
        push ecx
        push edx
        call NORMAL_MATERIAL_FORCE
        fstp dword ptr [esp + 0x50]
        fld dword ptr [esp + 0xa8]
        fcomp dword ptr [esp + 0x54]
        add esp, 0x38
        fnstsw ax
        and eax, 0x4100
        jne slot_575a94
        fld dword ptr [esp + 0x1c]
        fdiv dword ptr [esp + 0x70]
        mov eax, dword ptr [esp + 0xd8]
        fld dword ptr [esp + 0x60]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x60]
        fld dword ptr [esp + 0x64]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x64]
        fld dword ptr [esp + 0x68]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x68]
        fstp st(0)
        fld dword ptr [esp + 0x74]
        fsub dword ptr [esp + 0x60]
        fstp dword ptr [eax]
        fld dword ptr [esp + 0x78]
        fsub dword ptr [esp + 0x64]
        fstp dword ptr [eax + 0x4]
        fld dword ptr [esp + 0x7c]
        fsub dword ptr [esp + 0x68]
        fstp dword ptr [eax + 0x8]
    slot_575a94:
        mov eax, dword ptr [ebx + 0x4]
        and eax, 0x3fffffff
        push eax
        call NORMAL_MATERIAL_RESPONSE
        fld dword ptr [esp + 0x40]
        fmul st(0), st(1)
        add esp, 0x4
        fstp dword ptr [esp + 0xb8]
        fld dword ptr [esp + 0x40]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0xbc]
        fld dword ptr [esp + 0x44]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0xc0]
        fstp st(0)
        call NORMAL_DAMAGE_SCALE
        fcomp dword ptr [zero]
        fnstsw ax
        and eax, 0x4100
        jne slot_575cd5
        fld dword ptr [esp + 0xd4]
        fcomp dword ptr [negative_slop]
        fnstsw ax
        test ah, 0x5
        jp slot_575cd5
        fld dword ptr [esp + 0xb8]
        fmul dword ptr [esp + 0xb8]
        fld dword ptr [esp + 0xc0]
        fmul dword ptr [esp + 0xc0]
        faddp st(1), st(0)
        fld dword ptr [esp + 0xbc]
        fmul dword ptr [esp + 0xbc]
        faddp st(1), st(0)
        fsqrt
        fcomp dword ptr [force_threshold]
        fnstsw ax
        and eax, 0x4100
        jne slot_575cd5
        fld dword ptr [esi + 0x38]
        fcomp dword ptr [zero]
        fnstsw ax
        and eax, 0x4100
        jne slot_575be0
        mov ecx, dword ptr [esp + 0xd4]
        push 0x0
        lea edx, [esp + 0xbc]
        push ecx
        push edx
        push ebp
        mov ecx, esi
        call NORMAL_FORCE_SCALE
        fcom dword ptr [esi + 0x3c]
        fnstsw ax
        test ah, 0x44
        jnp slot_575bde
        fadd dword ptr [esi + 0x3c]
        fmul dword ptr [half]
        fst dword ptr [esi + 0x3c]
        fmul dword ptr [esi + 0x20]
        fmul dword ptr [esi + 0x38]
        fsubr dword ptr [one]
        fld st(0)
        fmul dword ptr [esi + 0x14]
        fstp dword ptr [esi + 0x24]
        fld st(0)
        fmul dword ptr [esi + 0x18]
        fstp dword ptr [esi + 0x28]
        fmul dword ptr [esi + 0x1c]
        fstp dword ptr [esi + 0x2c]
        mov eax, dword ptr [esi + 0x4]
        mov ecx, dword ptr [eax + 0x1a4]
        mov dword ptr [esp + 0x10], ecx
        call NORMAL_SELECTED_MODEL
        mov ecx, dword ptr [esp + 0x10]
        cmp ecx, eax
        jne slot_575bd0
        mov ecx, dword ptr [NORMAL_RENDER_PACKET]
        call refresh_collision_bank
        jmp slot_575be0
    slot_575bd0:
        mov ecx, dword ptr [4*ecx + NORMAL_MODEL_OBJECTS]
        call refresh_collision_bank
        jmp slot_575be0
    slot_575bde:
        fstp st(0)
    slot_575be0:
        mov ecx, dword ptr [esp + 0xc8]
        mov eax, dword ptr [ecx + 0x4]
        test eax, eax
        je slot_575cd5
        mov edx, dword ptr [eax + 0x1a4]
        test edx, edx
        jl slot_575cd5
        mov edx, eax
        mov eax, dword ptr [edx + 0x1a4]
        mov dword ptr [esp + 0x10], eax
        call NORMAL_SELECTED_MODEL
        mov ecx, dword ptr [esp + 0x10]
        cmp ecx, eax
        jne slot_575c25
        mov edx, dword ptr [NORMAL_RENDER_PACKET]
        mov dword ptr [esp + 0x14], edx
        jmp slot_575c30
    slot_575c25:
        mov eax, dword ptr [4*ecx + NORMAL_MODEL_OBJECTS]
        mov dword ptr [esp + 0x14], eax
    slot_575c30:
        mov eax, dword ptr [esp + 0x14]
        test eax, eax
        je slot_575cd5
        lea edx, [esp + 0x74]
        push edx
        push ecx
        call NORMAL_LOCATE_REGION
        add esp, 0x8
        cmp eax, -0x1
        je slot_575cd5
        push eax
        call NORMAL_REGION_MATERIAL
        add esp, 0x4
        cmp eax, -0x1
        je slot_575cd5
        mov ecx, dword ptr [esp + 0x14]
        mov edx, dword ptr [esp + 0xd4]
        push 0x1
        push edx
        mov ebx, dword ptr [ecx + 4*eax + 0x28]
        lea eax, [esp + 0xc0]
        push eax
        push ebp
        mov ecx, ebx
        call NORMAL_FORCE_SCALE
        fld dword ptr [ebx + 0x3c]
        fld st(1)
        fcompp
        fnstsw ax
        test ah, 0x44
        jnp slot_575ccc
        fadd dword ptr [ebx + 0x3c]
        mov ecx, dword ptr [esp + 0x14]
        fmul dword ptr [half]
        fst dword ptr [ebx + 0x3c]
        fld dword ptr [ebx + 0x38]
        fmul dword ptr [ebx + 0x20]
        fmulp st(1), st(0)
        fsubr dword ptr [one]
        fld st(0)
        fmul dword ptr [ebx + 0x14]
        fstp dword ptr [ebx + 0x24]
        fld st(0)
        fmul dword ptr [ebx + 0x18]
        fstp dword ptr [ebx + 0x28]
        fmul dword ptr [ebx + 0x1c]
        fstp dword ptr [ebx + 0x2c]
        call refresh_collision_bank
        jmp slot_575cce
    slot_575ccc:
        fstp st(0)
    slot_575cce:
        mov ebx, dword ptr [esp + 0xcc]
    slot_575cd5:
        mov ecx, dword ptr [ebx + 0x4]
        and ecx, 0x3fffffff
        push ecx
        call NORMAL_MATERIAL_RESPONSE
        fmul dword ptr [esp + 0x1c]
        fld dword ptr [esp + 0x1c]
        mov edx, dword ptr [esi + 0x4]
        add esp, 0x4
        fcomp dword ptr [zero]
        lea eax, [edx + 0xa4]
        mov dword ptr [esp + 0xb4], eax
        fnstsw ax
        and eax, 0x4100
        jne slot_575d3b
        fld dword ptr [esp + 0xa4]
        fabs
        fcomp qword ptr [double_two]
        fnstsw ax
        and eax, 0x4100
        je slot_575d50
        fld dword ptr [esp + 0x6c]
        fabs
        fcomp qword ptr [double_two]
        fnstsw ax
        and eax, 0x4100
        je slot_575d50
    slot_575d3b:
        fcomp dword ptr [contact_clip]
        fnstsw ax
        and eax, 0x4100
        jne slot_575e0e
        jmp slot_575d52
    slot_575d50:
        fstp st(0)
    slot_575d52:
        mov eax, dword ptr [esp + 0xc8]
        lea ecx, [esp + 0x74]
        cmp dword ptr [eax + 0x4], 0x0
        je slot_575db7
        add edx, 0x98
        lea ecx, [esp + 0x8c]
        mov dword ptr [esp + 0x14], edx
        lea edx, [esp + 0xb8]
        mov dword ptr [esp + 0x10], ecx
        mov dword ptr [esp + 0x70], edx
        mov eax, dword ptr [esp + 0x70]
        mov ebx, dword ptr [esp + 0x14]
        mov ecx, dword ptr [esp + 0x10]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 0x4]
        fadd dword ptr [ecx + 0x4]
        fld dword ptr [ebx + 0x8]
        fadd dword ptr [ecx + 0x8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 0x4]
        fstp dword ptr [eax + 0x8]
        mov ebx, dword ptr [esp + 0xcc]
        lea ecx, [esp + 0xb8]
    slot_575db7:
        mov eax, dword ptr [esp + 0xc8]
        mov eax, dword ptr [eax + 0x4]
        test eax, eax
        je slot_575dcf
        mov edx, dword ptr [eax + 0x1a4]
        test edx, edx
        jge slot_575dd1
    slot_575dcf:
        xor eax, eax
    slot_575dd1:
        mov edx, dword ptr [esp + 0x6c]
        push ebp
        push eax
        mov eax, dword ptr [esp + 0xac]
        push edx
        mov edx, dword ptr [esp + 0xc0]
        push eax
        lea eax, [esp + 0x84]
        push edx
        mov edx, dword ptr [esi + 0x10]
        push eax
        mov eax, dword ptr [esp + 0x30]
        push edi
        push ecx
        mov ecx, dword ptr [ebx + 0x4]
        and ecx, 0x3fffffff
        push ecx
        push edx
        push eax
        push esi
        call NORMAL_QUEUE_CONTACT
        add esp, 0x30
    slot_575e0e:
        mov eax, dword ptr [esi + 0x4]
        mov ecx, dword ptr [eax + 0x1a0]
        test ecx, ecx
        jne slot_575e2d
        mov ecx, dword ptr [ebx + 0x4]
        and ecx, 0x3fffffff
        cmp ecx, 0x11
        jge slot_575f13
    slot_575e2d:
        lea edx, [esp + 0x3c]
        add eax, 0x160
        mov dword ptr [esp + 0xb4], edx
        mov dword ptr [esp + 0x18], eax
        mov dword ptr [esp + 0x10], eax
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 0x18]
        mov ecx, dword ptr [esp + 0xb4]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 0x4]
        fadd dword ptr [ecx + 0x4]
        fld dword ptr [ebx + 0x8]
        fadd dword ptr [ecx + 0x8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 0x4]
        fstp dword ptr [eax + 0x8]
        fld dword ptr [esp + 0x40]
        fmul dword ptr [esp + 0x8c]
        fld dword ptr [esp + 0x90]
        fmul dword ptr [esp + 0x3c]
        mov esi, dword ptr [esi + 0x4]
        lea eax, [esp + 0x80]
        mov dword ptr [esp + 0xb4], eax
        fsubp st(1), st(0)
        lea eax, [esi + 0x16c]
        mov dword ptr [esp + 0x18], eax
        mov dword ptr [esp + 0x10], eax
        fstp dword ptr [esp + 0x88]
        fld dword ptr [esp + 0x90]
        fmul dword ptr [esp + 0x44]
        fld dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x40]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x80]
        fld dword ptr [esp + 0x94]
        fmul dword ptr [esp + 0x3c]
        fld dword ptr [esp + 0x44]
        fmul dword ptr [esp + 0x8c]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x84]
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 0x18]
        mov ecx, dword ptr [esp + 0xb4]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 0x4]
        fadd dword ptr [ecx + 0x4]
        fld dword ptr [ebx + 0x8]
        fadd dword ptr [ecx + 0x8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 0x4]
        fstp dword ptr [eax + 0x8]
    slot_575f13:
        mov ecx, dword ptr [esp + 0xc8]
        pop edi
        pop ebp
        pop ebx
        mov eax, dword ptr [ecx + 0x4]
        test eax, eax
        je slot_575fdb
        mov edx, dword ptr [eax + 0x1a0]
        test edx, edx
        je slot_575fdb
        fld dword ptr [eax + 0x160]
        fsub dword ptr [esp + 0x30]
        fstp dword ptr [eax + 0x160]
        fld dword ptr [eax + 0x164]
        fsub dword ptr [esp + 0x34]
        fstp dword ptr [eax + 0x164]
        fld dword ptr [eax + 0x168]
        fsub dword ptr [esp + 0x38]
        fstp dword ptr [eax + 0x168]
        fld dword ptr [esp + 0x34]
        fmul dword ptr [esp + 0x48]
        fld dword ptr [esp + 0x4c]
        fmul dword ptr [esp + 0x30]
        mov eax, dword ptr [ecx + 0x4]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x7c]
        fld dword ptr [esp + 0x38]
        fmul dword ptr [esp + 0x4c]
        fld dword ptr [esp + 0x34]
        fmul dword ptr [esp + 0x50]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x74]
        fld dword ptr [esp + 0x50]
        fmul dword ptr [esp + 0x30]
        fld dword ptr [esp + 0x38]
        fmul dword ptr [esp + 0x48]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x78]
        fld dword ptr [eax + 0x16c]
        fsub dword ptr [esp + 0x74]
        fstp dword ptr [eax + 0x16c]
        fld dword ptr [eax + 0x170]
        fsub dword ptr [esp + 0x78]
        fstp dword ptr [eax + 0x170]
        fld dword ptr [eax + 0x174]
        fsub dword ptr [esp + 0x7c]
        fstp dword ptr [eax + 0x174]
    slot_575fdb:
        pop esi
        add esp, 0xb4
        ret 0x14
    }
}

} // namespace nr2003::physics
