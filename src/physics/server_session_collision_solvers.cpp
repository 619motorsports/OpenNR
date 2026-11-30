#include "core/model_frame_lookups.h"
#include "core/session_model_geometry.h"
#include "physics/session_collision_contacts.h"
#include "physics/session_collision_helpers.h"
#include "physics/model_material_force.h"

#include <cstdint>

#if defined(NR2003_SERVER_FOREGROUND)
#include "menus/audio_backend_dispatch.h"

namespace nr2003::server {
bool __cdecl in_server_005f83a0();
std::uint32_t __cdecl transform_replay_vector_005f6830(float*, const float*, const float*);
}
#else
#include "core/game_server_session_transition.h"
#include "core/game_server_track_step.h"
#include "core/task_scheduler.h"
#include "menus/audio_buffer_layout.h"
#include "menus/audio_tick.h"
#include "physics/model_damage_totals.h"
#include "physics/track_coordinates.h"
#endif

#define VARIANT_B_FRAME_SOURCE SESSION_MODEL_PROFILE(core::server_bank_counter_00d358f4, server_zero_state_00760000 + 0x5d4964)
#define VARIANT_B_TRANSFORM SESSION_MODEL_PROFILE(menus::transform_audio_voice_vector_005f6d20, server::transform_replay_vector_005f6830)
#define VARIANT_B_FRAME_CHANNEL SESSION_MODEL_PROFILE(core::model_frame_channel_00579ec0, server::model_frame_channel_005799d0)
#define VARIANT_B_IN_SERVER SESSION_MODEL_PROFILE(core::in_server_005f8890, server::in_server_005f83a0)
#define VARIANT_B_GET_MODEL_RECORD SESSION_MODEL_PROFILE(nr::physics::get_model_record_004f5970, get_contact_model_004f5480)
#define VARIANT_B_MATERIAL_FORCE SESSION_MODEL_PROFILE(nr::physics::solve_material_force_00579f10, server::solve_material_force_00579a20)
#define VARIANT_B_MATERIAL_RESPONSE SESSION_MODEL_PROFILE(core::model_material_response_00579e50, server::model_material_response_00579960)
#define VARIANT_B_QUEUE_CONTACT SESSION_MODEL_PROFILE(queue_model_contact_0054a760, queue_model_contact_0054a270)
#define VARIANT_B_CONTACT_EPSILON SESSION_MODEL_PROFILE(collision_contact_epsilon_006f49d4, collision_contact_epsilon_006f39d4)
#define VARIANT_B_ONE SESSION_MODEL_PROFILE(nr::physics::track_one_006e97d8, one)
#define VARIANT_B_ZERO SESSION_MODEL_PROFILE(nr::physics::track_zero_006ea454, zero)
#define VARIANT_B_DOUBLE_TWO SESSION_MODEL_PROFILE(core::controller_step_constant_006e9830, double_two)
#define VARIANT_B_CONTACT_CLIP SESSION_MODEL_PROFILE(menus::audio_pan_scale_006f5214, contact_clip)

namespace nr2003::physics {
using Word = std::uint32_t;
namespace {
// Private B operands: Main 006F60F8/FC, Server 006F50F8/FC.
const Word variant_scale = 0xc3043d7bu;
const Word variant_cutoff = 0xb89e962du;

#if defined(NR2003_SERVER_FOREGROUND)
using server::server_zero_state_00760000;
using server::transform_replay_vector_005f6830;
using server::model_material_response_00579960;
using menus::transform_listener_vector_005f6dc0;

// Immutable material and FP constants. The operands retain their native widths.
const Word one = 0x3f800000u;
const std::uint64_t double_two = 0x4000000000000000ull;
const Word zero = 0x00000000u;
const Word quarter = 0x3e800000u;
const Word contact_clip = 0x461c4000u;
const Word spring_clip = 0x47435000u;

__declspec(naked) void __cdecl get_contact_model_004f5480(Word) {
    __asm {
        mov eax, [esp + 4]
        mov ecx, eax
        shl ecx, 4
        add ecx, eax
        shl ecx, 5
        add ecx, eax
        lea edx, [eax + 4 * ecx]
        lea eax, [4 * edx + server_zero_state_00760000 + 0x36baa0]
        ret
    }
}

__declspec(naked) void __cdecl dispatch_variant_callback_005b9820(Word) {
    __asm { jmp dword ptr [esp + 4] }
}

// 0055DCF0: marshal the spring state, invoke the installed model evaluator, and read its output.
__declspec(naked) void __cdecl solve_variant_model_0055dcf0() {
    __asm {
        push ebx
        push esi
        mov esi, dword ptr [esp + 0x1c]
        mov edx, dword ptr [esp + 0x10]
        fld dword ptr [esp + 0x24]
        mov eax, dword ptr [esi + 0xc]
        push edi
        mov dword ptr [server_zero_state_00760000 + 0x4a7690], eax
        mov ecx, dword ptr [esi + 0x10]
        mov eax, dword ptr [esp + 0x24]
        mov dword ptr [server_zero_state_00760000 + 0x4a72fc], ecx
        mov dword ptr [server_zero_state_00760000 + 0x4a74b4], edx
        lea ecx, [eax + 2*eax]
        lea ecx, [ecx + 8*ecx]
        lea ecx, [eax + 4*ecx]
        lea edx, [ecx + 2*ecx]
        mov ecx, dword ptr [esp + 0x38]
        lea edi, [eax + 8*edx]
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a7698]
        mov dword ptr [edi + server_zero_state_00760000 + 0x492d50], ecx
        fstp dword ptr [edx]
        fld dword ptr [esp + 0x2c]
        mov ecx, dword ptr [server_zero_state_00760000 + 0x4a769c]
        fstp dword ptr [ecx]
        fld dword ptr [esp + 0x30]
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a76a0]
        fstp dword ptr [edx]
        fld dword ptr [esp + 0x34]
        mov ecx, dword ptr [server_zero_state_00760000 + 0x4a75d8]
        fstp dword ptr [ecx]
        mov ecx, dword ptr [esp + 0x1c]
        mov ebx, dword ptr [server_zero_state_00760000 + 0x4a7374]
        mov edx, dword ptr [ecx]
        mov dword ptr [ebx], edx
        mov ebx, dword ptr [server_zero_state_00760000 + 0x4a7378]
        mov edx, dword ptr [ecx + 0x4]
        mov dword ptr [ebx], edx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a737c]
        mov ecx, dword ptr [ecx + 0x8]
        mov dword ptr [edx], ecx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a75a8]
        mov ecx, dword ptr [esi]
        mov dword ptr [edx], ecx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a75ac]
        mov ecx, dword ptr [esi + 0x4]
        mov dword ptr [edx], ecx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a75b0]
        mov ecx, dword ptr [esi + 0x8]
        mov dword ptr [edx], ecx
        mov eax, dword ptr [4*eax + server_zero_state_00760000 + 0x723c00]
        push eax
        call dispatch_variant_callback_005b9820
        mov ecx, dword ptr [server_zero_state_00760000 + 0x4a763c]
        add esp, 0x4
        mov edx, dword ptr [ecx]
        mov ecx, dword ptr [esp + 0x10]
        mov dword ptr [ecx], edx
        mov eax, dword ptr [server_zero_state_00760000 + 0x4a7640]
        mov edx, dword ptr [eax]
        mov dword ptr [ecx + 0x4], edx
        mov eax, dword ptr [server_zero_state_00760000 + 0x4a7644]
        mov edx, dword ptr [eax]
        mov dword ptr [ecx + 0x8], edx
        mov eax, dword ptr [server_zero_state_00760000 + 0x4a7690]
        mov dword ptr [esi + 0xc], eax
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a72fc]
        mov dword ptr [esi + 0x10], edx
        mov eax, dword ptr [server_zero_state_00760000 + 0x4a75c4]
        mov edx, dword ptr [eax]
        mov eax, dword ptr [esp + 0x18]
        mov dword ptr [eax], edx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a75c8]
        mov edx, dword ptr [edx]
        mov dword ptr [eax + 0x4], edx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a75cc]
        mov edx, dword ptr [edx]
        mov dword ptr [eax + 0x8], edx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a72f4]
        cmp edx, 0x2
        jne slot_55de26
        mov edx, dword ptr [eax]
        mov dword ptr [esi], edx
        mov edx, dword ptr [eax + 0x4]
        mov dword ptr [esi + 0x4], edx
        mov edx, dword ptr [eax + 0x8]
        mov dword ptr [esi + 0x8], edx
        jmp slot_55de65
    slot_55de26:
        cmp edx, 0x1
        jne slot_55de65
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a7604]
        fld dword ptr [server_zero_state_00760000 + 0x4a7694]
        fmul dword ptr [edx]
        fsubr dword ptr [eax]
        fstp dword ptr [esi]
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a7608]
        fld dword ptr [server_zero_state_00760000 + 0x4a7694]
        fmul dword ptr [edx]
        fsubr dword ptr [eax + 0x4]
        fstp dword ptr [esi + 0x4]
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a760c]
        fld dword ptr [server_zero_state_00760000 + 0x4a7694]
        fmul dword ptr [edx]
        fsubr dword ptr [eax + 0x8]
        fstp dword ptr [esi + 0x8]
    slot_55de65:
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a7310]
        mov edx, dword ptr [edx]
        mov dword ptr [edi + server_zero_state_00760000 + 0x493488], edx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a7314]
        mov edx, dword ptr [edx]
        mov dword ptr [edi + server_zero_state_00760000 + 0x49348c], edx
        mov edx, dword ptr [server_zero_state_00760000 + 0x4a7318]
        mov edx, dword ptr [edx]
        mov dword ptr [edi + server_zero_state_00760000 + 0x493490], edx
        mov edx, dword ptr [eax]
        mov dword ptr [edi + server_zero_state_00760000 + 0x49347c], edx
        mov edx, dword ptr [eax + 0x4]
        mov dword ptr [edi + server_zero_state_00760000 + 0x493480], edx
        mov eax, dword ptr [eax + 0x8]
        mov dword ptr [edi + server_zero_state_00760000 + 0x493484], eax
        mov edx, dword ptr [ecx]
        mov dword ptr [esp + 0x20], edx
        mov eax, dword ptr [esp + 0x20]
        and eax, 0x7fffffff
        mov dword ptr [esp + 0x14], eax
        mov eax, dword ptr [ecx + 0x4]
        mov dword ptr [esp + 0x20], eax
        mov eax, dword ptr [esp + 0x20]
        and eax, 0x7fffffff
        mov dword ptr [esp + 0x24], eax
        fld dword ptr [esp + 0x14]
        fmul dword ptr [quarter]
        pop edi
        pop esi
        pop ebx
        fadd dword ptr [esp + 0x18]
        ret
    }
}
#endif

} // namespace

// Main 005764E0 / Server 00575FF0: resolve the frame and solve the material response.
__declspec(naked) void __fastcall
SESSION_MODEL_PROFILE(solve_variant_b_contact_005764e0, solve_variant_b_contact_00575ff0)(
    void*, void*, Word, Word, Word, Word, Word) {
    __asm {
        mov eax, dword ptr [esp + 0x8]
        sub esp, 0xb4
        push esi
        mov esi, ecx
        test dword ptr [eax + 0x4], 0x40000000
        jne slot_576906
        mov ecx, dword ptr [VARIANT_B_FRAME_SOURCE]
        push ebx
        push ebp
        push edi
        mov edi, dword ptr [esp + 0xd0]
        lea edx, [esp + 0x70]
        push edi
        push ecx
        push edx
        call VARIANT_B_TRANSFORM
        mov ecx, dword ptr [VARIANT_B_FRAME_SOURCE]
        lea eax, [esp + 0x7c]
        add ecx, 0x24
        lea edx, [esp + 0x7c]
        add esp, 0xc
        mov dword ptr [esp + 0x10], eax
        mov dword ptr [esp + 0x18], ecx
        mov dword ptr [esp + 0x1c], edx
        mov eax, dword ptr [esp + 0x1c]
        mov ebx, dword ptr [esp + 0x18]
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
        mov eax, dword ptr [esp + 0xd8]
        lea ecx, [esp + 0x24]
        fld dword ptr [esp + 0x70]
        fsub dword ptr [eax]
        push ecx
        lea edx, [esp + 0x28]
        fstp dword ptr [esp + 0x64]
        fld dword ptr [esp + 0x78]
        fsub dword ptr [eax + 0x4]
        fstp dword ptr [esp + 0x68]
        fld dword ptr [esp + 0x7c]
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
        call VARIANT_B_TRANSFORM
        mov eax, dword ptr [esi + 0x4]
        lea ecx, [esp + 0x30]
        add eax, 0xa4
        lea edx, [esp + 0x30]
        add esp, 0xc
        mov dword ptr [esp + 0x10], eax
        mov dword ptr [esp + 0x18], ecx
        mov dword ptr [esp + 0x1c], edx
        mov eax, dword ptr [esp + 0x1c]
        mov ebx, dword ptr [esp + 0x18]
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
        mov eax, dword ptr [esi + 0x4]
        push edi
        add eax, 0xf0
        lea ecx, [esp + 0x8c]
        push eax
        push ecx
        call VARIANT_B_TRANSFORM
        mov ebp, dword ptr [esp + 0xd4]
        add esp, 0xc
        mov eax, dword ptr [ebp + 0x4]
        test eax, eax
        je slot_5762c9
        lea edx, [esp + 0x60]
        add eax, 0xf0
        push edx
        push eax
        lea eax, [esp + 0x38]
        push eax
        call VARIANT_B_TRANSFORM
        mov eax, dword ptr [ebp + 0x4]
        lea edx, [esp + 0xb0]
        lea ecx, [eax + 0x124]
        add eax, 0xf0
        push ecx
        push eax
        push edx
        call VARIANT_B_TRANSFORM
        mov ecx, dword ptr [esi + 0x4]
        mov eax, dword ptr [ebp + 0x4]
        add ecx, 0x98
        add eax, 0x98
        lea edx, [esp + 0x60]
        add esp, 0x18
        fld dword ptr [ecx]
        fsub dword ptr [eax]
        mov dword ptr [esp + 0x1c], edx
        fstp dword ptr [esp + 0x48]
        fld dword ptr [ecx + 0x4]
        fsub dword ptr [eax + 0x4]
        fstp dword ptr [esp + 0x4c]
        fld dword ptr [ecx + 0x8]
        fsub dword ptr [eax + 0x8]
        lea eax, [esp + 0x88]
        lea ecx, [esp + 0x48]
        mov dword ptr [esp + 0x10], eax
        mov dword ptr [esp + 0x18], ecx
        fstp dword ptr [esp + 0x50]
        mov eax, dword ptr [esp + 0x1c]
        mov ebx, dword ptr [esp + 0x18]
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
        fld dword ptr [esp + 0x4c]
        fmul dword ptr [esp + 0xa4]
        fld dword ptr [esp + 0xa8]
        fmul dword ptr [esp + 0x48]
        mov eax, dword ptr [ebp + 0x4]
        lea ecx, [esp + 0x94]
        add eax, 0xa4
        lea edx, [esp + 0x94]
        fsubp st(1), st(0)
        mov dword ptr [esp + 0x10], eax
        mov dword ptr [esp + 0x18], ecx
        mov dword ptr [esp + 0x1c], edx
        fstp dword ptr [esp + 0x9c]
        fld dword ptr [esp + 0xa8]
        fmul dword ptr [esp + 0x50]
        fld dword ptr [esp + 0xac]
        fmul dword ptr [esp + 0x4c]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x94]
        fld dword ptr [esp + 0xac]
        fmul dword ptr [esp + 0x48]
        fld dword ptr [esp + 0x50]
        fmul dword ptr [esp + 0xa4]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x98]
        mov eax, dword ptr [esp + 0x1c]
        mov ebx, dword ptr [esp + 0x18]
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
        fld dword ptr [esp + 0x24]
        fsub dword ptr [esp + 0x94]
        fstp dword ptr [esp + 0x24]
        fld dword ptr [esp + 0x28]
        fsub dword ptr [esp + 0x98]
        fstp dword ptr [esp + 0x28]
        fld dword ptr [esp + 0x2c]
        fsub dword ptr [esp + 0x9c]
        fstp dword ptr [esp + 0x2c]
        jmp slot_5762e1
    slot_5762c9:
        mov eax, dword ptr [esp + 0x60]
        mov ecx, dword ptr [esp + 0x64]
        mov edx, dword ptr [esp + 0x68]
        mov dword ptr [esp + 0x30], eax
        mov dword ptr [esp + 0x34], ecx
        mov dword ptr [esp + 0x38], edx
    slot_5762e1:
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
        fst dword ptr [esp + 0x1c]
        fmul dword ptr [ebp]
        fstp dword ptr [esp + 0x3c]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [ebp + 0x4]
        fstp dword ptr [esp + 0x40]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [ebp + 0x8]
        fld dword ptr [esp + 0x24]
        fsub dword ptr [esp + 0x3c]
        fstp dword ptr [esp + 0x3c]
        fld dword ptr [esp + 0x28]
        fsub dword ptr [esp + 0x40]
        fstp dword ptr [esp + 0x40]
        fsubr dword ptr [esp + 0x2c]
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [esp + 0x40]
        fmul dword ptr [esp + 0x40]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x3c]
        fmul dword ptr [esp + 0x3c]
        faddp st(1), st(0)
        fsqrt
        fst dword ptr [esp + 0xa0]
        fcomp dword ptr [VARIANT_B_CONTACT_EPSILON]
        fnstsw ax
        and eax, 0x4100
        jne slot_5763a0
        fld dword ptr [VARIANT_B_ONE]
        fdiv dword ptr [esp + 0xa0]
        fld dword ptr [esp + 0x3c]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x3c]
        fld dword ptr [esp + 0x40]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x40]
        fxch st(1)
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x44]
        jmp slot_5763c3
    slot_5763a0:
        mov dword ptr [esp + 0x3c], 0x0
        mov dword ptr [esp + 0x40], 0x0
        mov dword ptr [esp + 0x44], 0x0
        mov dword ptr [esp + 0xa0], 0x0
    slot_5763c3:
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
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [esp + 0x34]
        fmul dword ptr [esp + 0x34]
        faddp st(1), st(0)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fsqrt
        fst dword ptr [esp + 0x6c]
        fcomp dword ptr [VARIANT_B_CONTACT_EPSILON]
        fnstsw ax
        and eax, 0x4100
        jne slot_576462
        fld dword ptr [VARIANT_B_ONE]
        fdiv dword ptr [esp + 0x6c]
        fld st(0)
        fmul st(0), st(3)
        fstp dword ptr [esp + 0x30]
        fld dword ptr [esp + 0x34]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x34]
        fxch st(1)
        fmul st(0), st(1)
        fstp dword ptr [esp + 0x38]
        jmp slot_576482
    slot_576462:
        mov dword ptr [esp + 0x30], 0x0
        mov dword ptr [esp + 0x34], 0x0
        mov dword ptr [esp + 0x38], 0x0
        mov dword ptr [esp + 0x6c], 0x0
    slot_576482:
        mov ecx, dword ptr [esp + 0xcc]
        mov eax, dword ptr [esi + 0x10]
        fstp st(0)
        mov edx, dword ptr [ecx + 0x4]
        and edx, 0x3fffffff
        push edx
        push eax
        fstp st(0)
        call VARIANT_B_FRAME_CHANNEL
        fstp dword ptr [esp + 0x18]
        add esp, 0x8
        call VARIANT_B_IN_SERVER
        test al, al
        je slot_576507
        mov eax, dword ptr [esi + 0x4]
        mov eax, dword ptr [eax + 0x1a4]
        test eax, eax
        jl slot_576507
        push eax
        call VARIANT_B_GET_MODEL_RECORD
        add esp, 0x4
        test eax, eax
        je slot_576507
        mov cl, byte ptr [eax + 0x59b]
        test cl, cl
        je slot_576507
        mov ecx, dword ptr [eax + 0x1876]
        mov dword ptr [esp + 0x18], ecx
        fld dword ptr [esp + 0x18]
        fcomp dword ptr [variant_cutoff]
        fnstsw ax
        test ah, 0x5
        jp slot_576507
        cmp dword ptr [esi + 0x10], 0x12
        jne slot_576507
        fld dword ptr [esp + 0x18]
        fmul dword ptr [esp + 0x10]
        fmul dword ptr [variant_scale]
        fstp dword ptr [esp + 0x10]
    slot_576507:
        mov edx, dword ptr [esi + 0x4]
        mov ecx, dword ptr [esp + 0xc8]
        mov eax, dword ptr [edx + 0x1ac]
        mov dword ptr [esp + 0x18], eax
        mov eax, dword ptr [ecx + 0x4]
        test eax, eax
        je slot_576530
        fld dword ptr [esp + 0x18]
        fmul dword ptr [eax + 0x1ac]
        fstp dword ptr [esp + 0x18]
    slot_576530:
        mov edx, dword ptr [esp + 0x18]
        mov ecx, dword ptr [esp + 0x6c]
        mov ebx, dword ptr [esp + 0xcc]
        push edx
        mov edx, dword ptr [esp + 0xd8]
        push ecx
        mov ecx, dword ptr [esp + 0xa8]
        push edx
        mov edx, dword ptr [esp + 0x28]
        mov eax, dword ptr [esi + 0x10]
        push ecx
        push edx
        lea ecx, [esp + 0x44]
        lea edx, [esp + 0x50]
        push ecx
        mov ecx, dword ptr [esp + 0x28]
        push edx
        mov edx, dword ptr [ebx + 0x4]
        push ebp
        and edx, 0x3fffffff
        push ecx
        push edx
        push eax
        lea eax, [esp + 0x40]
        lea ecx, [esp + 0x4c]
        push eax
        lea edx, [esp + 0x84]
        push ecx
        push edx
        call VARIANT_B_MATERIAL_FORCE
        fstp dword ptr [esp + 0x48]
        fld dword ptr [esp + 0xa4]
        fcomp dword ptr [esp + 0x4c]
        add esp, 0x38
        fnstsw ax
        and eax, 0x4100
        jne slot_5765f5
        fld dword ptr [esp + 0x14]
        fdiv dword ptr [esp + 0x6c]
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
        fld dword ptr [esp + 0x70]
        fsub dword ptr [esp + 0x60]
        fstp dword ptr [eax]
        fld dword ptr [esp + 0x74]
        fsub dword ptr [esp + 0x64]
        fstp dword ptr [eax + 0x4]
        fld dword ptr [esp + 0x78]
        fsub dword ptr [esp + 0x68]
        fstp dword ptr [eax + 0x8]
    slot_5765f5:
        mov eax, dword ptr [ebx + 0x4]
        and eax, 0x3fffffff
        push eax
        call VARIANT_B_MATERIAL_RESPONSE
        fmul dword ptr [esp + 0x14]
        fld dword ptr [esp + 0x14]
        fcomp dword ptr [VARIANT_B_ZERO]
        mov edx, dword ptr [esi + 0x4]
        add esp, 0x4
        lea ecx, [edx + 0xa4]
        fnstsw ax
        mov dword ptr [esp + 0xb4], ecx
        and eax, 0x4100
        jne slot_57665a
        fld dword ptr [esp + 0x1c]
        fabs
        fcomp qword ptr [VARIANT_B_DOUBLE_TWO]
        fnstsw ax
        and eax, 0x4100
        je slot_57666f
        fld dword ptr [esp + 0xa0]
        fabs
        fcomp qword ptr [VARIANT_B_DOUBLE_TWO]
        fnstsw ax
        and eax, 0x4100
        je slot_57666f
    slot_57665a:
        fcomp dword ptr [VARIANT_B_CONTACT_CLIP]
        fnstsw ax
        and eax, 0x4100
        jne slot_576733
        jmp slot_576671
    slot_57666f:
        fstp st(0)
    slot_576671:
        mov eax, dword ptr [esp + 0xc8]
        lea ecx, [esp + 0x70]
        cmp dword ptr [eax + 0x4], 0x0
        je slot_5766dc
        add edx, 0x98
        lea ecx, [esp + 0x88]
        mov dword ptr [esp + 0x6c], edx
        lea edx, [esp + 0xb8]
        mov dword ptr [esp + 0x18], ecx
        mov dword ptr [esp + 0xb0], edx
        mov eax, dword ptr [esp + 0xb0]
        mov ebx, dword ptr [esp + 0x6c]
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
        mov ebx, dword ptr [esp + 0xcc]
        lea ecx, [esp + 0xb8]
    slot_5766dc:
        mov eax, dword ptr [esp + 0xc8]
        mov eax, dword ptr [eax + 0x4]
        test eax, eax
        je slot_5766f4
        mov edx, dword ptr [eax + 0x1a4]
        test edx, edx
        jge slot_5766f6
    slot_5766f4:
        xor eax, eax
    slot_5766f6:
        mov edx, dword ptr [esp + 0xa0]
        push ebp
        push eax
        mov eax, dword ptr [esp + 0x24]
        push edx
        mov edx, dword ptr [esp + 0xc0]
        push eax
        lea eax, [esp + 0x80]
        push edx
        mov edx, dword ptr [esi + 0x10]
        push eax
        mov eax, dword ptr [esp + 0x28]
        push edi
        push ecx
        mov ecx, dword ptr [ebx + 0x4]
        and ecx, 0x3fffffff
        push ecx
        push edx
        push eax
        push esi
        call VARIANT_B_QUEUE_CONTACT
        add esp, 0x30
    slot_576733:
        mov eax, dword ptr [esi + 0x4]
        mov ecx, dword ptr [eax + 0x1a0]
        test ecx, ecx
        jne slot_576752
        mov ecx, dword ptr [ebx + 0x4]
        and ecx, 0x3fffffff
        cmp ecx, 0x11
        jge slot_57683e
    slot_576752:
        lea edx, [esp + 0x54]
        add eax, 0x160
        mov dword ptr [esp + 0xb4], edx
        mov dword ptr [esp + 0xb0], eax
        mov dword ptr [esp + 0x10], eax
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 0xb0]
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
        fld dword ptr [esp + 0x58]
        fmul dword ptr [esp + 0x88]
        fld dword ptr [esp + 0x8c]
        fmul dword ptr [esp + 0x54]
        mov esi, dword ptr [esi + 0x4]
        lea eax, [esp + 0x7c]
        mov dword ptr [esp + 0xb4], eax
        fsubp st(1), st(0)
        lea eax, [esi + 0x16c]
        mov dword ptr [esp + 0xb0], eax
        mov dword ptr [esp + 0x10], eax
        fstp dword ptr [esp + 0x84]
        fld dword ptr [esp + 0x5c]
        fmul dword ptr [esp + 0x8c]
        fld dword ptr [esp + 0x58]
        fmul dword ptr [esp + 0x90]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x7c]
        fld dword ptr [esp + 0x90]
        fmul dword ptr [esp + 0x54]
        fld dword ptr [esp + 0x5c]
        fmul dword ptr [esp + 0x88]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x80]
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 0xb0]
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
    slot_57683e:
        mov ecx, dword ptr [esp + 0xc8]
        pop edi
        pop ebp
        pop ebx
        mov eax, dword ptr [ecx + 0x4]
        test eax, eax
        je slot_576906
        mov edx, dword ptr [eax + 0x1a0]
        test edx, edx
        je slot_576906
        fld dword ptr [eax + 0x160]
        fsub dword ptr [esp + 0x48]
        fstp dword ptr [eax + 0x160]
        fld dword ptr [eax + 0x164]
        fsub dword ptr [esp + 0x4c]
        fstp dword ptr [eax + 0x164]
        fld dword ptr [eax + 0x168]
        fsub dword ptr [esp + 0x50]
        fstp dword ptr [eax + 0x168]
        fld dword ptr [esp + 0x4c]
        fmul dword ptr [esp + 0x3c]
        fld dword ptr [esp + 0x40]
        fmul dword ptr [esp + 0x48]
        mov eax, dword ptr [ecx + 0x4]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x78]
        fld dword ptr [esp + 0x50]
        fmul dword ptr [esp + 0x40]
        fld dword ptr [esp + 0x4c]
        fmul dword ptr [esp + 0x44]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x70]
        fld dword ptr [esp + 0x44]
        fmul dword ptr [esp + 0x48]
        fld dword ptr [esp + 0x50]
        fmul dword ptr [esp + 0x3c]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x74]
        fld dword ptr [eax + 0x16c]
        fsub dword ptr [esp + 0x70]
        fstp dword ptr [eax + 0x16c]
        fld dword ptr [eax + 0x170]
        fsub dword ptr [esp + 0x74]
        fstp dword ptr [eax + 0x170]
        fld dword ptr [eax + 0x174]
        fsub dword ptr [esp + 0x78]
        fstp dword ptr [eax + 0x174]
    slot_576906:
        pop esi
        add esp, 0xb4
        ret 0x14
    }
}

#if defined(NR2003_SERVER_FOREGROUND)
// Variant A: marshal the model evaluator, project its impulse and queue the contact.
__declspec(naked) void __fastcall solve_variant_a_contact_00576910(void*, void*, Word, Word, Word, Word, Word) {
    __asm {
        sub esp, 0x5c
        push ebp
        push esi
        mov esi, dword ptr [esp + 0x6c]
        push edi
        mov ebp, ecx
        test dword ptr [esi + 0x4], 0x40000000
        jne slot_576d5f
        mov edi, dword ptr [esp + 0x6c]
        push ebx
        mov eax, dword ptr [edi + 0x4]
        test eax, eax
        je slot_576a68
        mov ecx, dword ptr [ebp + 0x4]
        mov eax, dword ptr [esp + 0x78]
        add ecx, 0xf0
        push eax
        lea edx, [esp + 0x64]
        push ecx
        push edx
        call transform_replay_vector_005f6830
        mov eax, dword ptr [edi + 0x4]
        lea edx, [esp + 0x48]
        lea ecx, [eax + 0x124]
        add eax, 0xf0
        push ecx
        push eax
        push edx
        call transform_replay_vector_005f6830
        mov ecx, dword ptr [ebp + 0x4]
        mov eax, dword ptr [edi + 0x4]
        add ecx, 0x98
        add eax, 0x98
        lea edx, [esp + 0x48]
        add esp, 0x18
        fld dword ptr [ecx]
        fsub dword ptr [eax]
        mov dword ptr [esp + 0x14], edx
        fstp dword ptr [esp + 0x30]
        fld dword ptr [ecx + 0x4]
        fsub dword ptr [eax + 0x4]
        fstp dword ptr [esp + 0x34]
        fld dword ptr [ecx + 0x8]
        fsub dword ptr [eax + 0x8]
        lea eax, [esp + 0x60]
        lea ecx, [esp + 0x30]
        mov dword ptr [esp + 0x70], eax
        mov dword ptr [esp + 0x10], ecx
        fstp dword ptr [esp + 0x38]
        mov eax, dword ptr [esp + 0x14]
        mov ebx, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esp + 0x70]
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
        fld dword ptr [esp + 0x34]
        fmul dword ptr [esp + 0x3c]
        fld dword ptr [esp + 0x40]
        fmul dword ptr [esp + 0x30]
        mov eax, dword ptr [edi + 0x4]
        lea ecx, [esp + 0x48]
        add eax, 0xa4
        lea edx, [esp + 0x48]
        fsubp st(1), st(0)
        mov dword ptr [esp + 0x70], eax
        mov dword ptr [esp + 0x14], ecx
        mov dword ptr [esp + 0x10], edx
        fstp dword ptr [esp + 0x50]
        fld dword ptr [esp + 0x40]
        fmul dword ptr [esp + 0x38]
        fld dword ptr [esp + 0x44]
        fmul dword ptr [esp + 0x34]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x48]
        fld dword ptr [esp + 0x44]
        fmul dword ptr [esp + 0x30]
        fld dword ptr [esp + 0x38]
        fmul dword ptr [esp + 0x3c]
        fsubp st(1), st(0)
        fstp dword ptr [esp + 0x4c]
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 0x14]
        mov ecx, dword ptr [esp + 0x70]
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
        lea eax, [esp + 0x48]
        mov dword ptr [esp + 0x10], eax
        jmp slot_576a70
    slot_576a68:
        lea eax, [server_zero_state_00760000 + 0x5d4980]
        mov dword ptr [esp + 0x10], eax
    slot_576a70:
        mov byte ptr [server_zero_state_00760000 + 0x556368], 0x0
        mov dword ptr [server_zero_state_00760000 + 0x51d800], 0x0
        mov dword ptr [server_zero_state_00760000 + 0x51d7fc], 0x0
        mov eax, dword ptr [edi + 0x4]
        mov edx, dword ptr [esi]
        push eax
        mov ecx, esi
        call dword ptr [edx + 0xc]
        mov esi, eax
        mov eax, dword ptr [ebp + 0x4]
        mov ecx, dword ptr [eax + 0x1ac]
        mov dword ptr [esp + 0x70], ecx
        mov ecx, dword ptr [edi + 0x4]
        test ecx, ecx
        je slot_576aba
        fld dword ptr [esp + 0x70]
        fmul dword ptr [ecx + 0x1ac]
        fstp dword ptr [esp + 0x70]
    slot_576aba:
        mov ecx, dword ptr [eax + 0x1a0]
        mov ebx, dword ptr [esp + 0x74]
        test ecx, ecx
        jne slot_576b10
        mov edx, dword ptr [ebx + 0x4]
        and edx, 0x3fffffff
        cmp edx, 0x11
        jl slot_576b10
        mov dword ptr [esp + 0x74], 0x0
        mov dword ptr [esp + 0x18], 0x0
        mov dword ptr [esp + 0x1c], 0x0
        mov dword ptr [esp + 0x20], 0x0
        mov dword ptr [esp + 0x24], 0x0
        mov dword ptr [esp + 0x28], 0x0
        mov dword ptr [esp + 0x2c], 0x0
        jmp slot_576b5a
    slot_576b10:
        mov eax, dword ptr [ebx + 0x4]
        mov ecx, dword ptr [esi + 0xc]
        mov edx, dword ptr [esi + 0x8]
        and eax, 0x3fffffff
        push eax
        mov eax, dword ptr [esi + 0x4]
        push ecx
        mov ecx, dword ptr [esi]
        push edx
        mov edx, dword ptr [ebp + 0x41]
        push eax
        mov eax, dword ptr [esp + 0x90]
        push ecx
        mov ecx, dword ptr [esp + 0x24]
        push edx
        push eax
        mov eax, dword ptr [esp + 0x8c]
        lea edx, [esp + 0x40]
        push ecx
        push edx
        lea ecx, [esp + 0x3c]
        push eax
        push ecx
        call solve_variant_model_0055dcf0
        fstp dword ptr [esp + 0xa0]
        add esp, 0x2c
    slot_576b5a:
        mov edx, dword ptr [ebx + 0x4]
        and edx, 0x3fffffff
        push edx
        call model_material_response_00579960
        fmul dword ptr [esp + 0x78]
        mov eax, dword ptr [esi]
        add esp, 0x4
        mov dword ptr [esp + 0x54], eax
        mov ecx, dword ptr [esi + 0x4]
        fcomp dword ptr [spring_clip]
        mov dword ptr [esp + 0x58], ecx
        mov edx, dword ptr [esi + 0x8]
        mov esi, dword ptr [ebp + 0x4]
        mov cl, byte ptr [server_zero_state_00760000 + 0x556368]
        add esi, 0xa4
        mov dword ptr [esp + 0x5c], edx
        fnstsw ax
        and eax, 0x4100
        je slot_576bc1
        fld dword ptr [esp + 0x74]
        fcomp dword ptr [zero]
        fnstsw ax
        and eax, 0x4100
        jne slot_576c53
        test cl, cl
        je slot_576c53
    slot_576bc1:
        mov eax, dword ptr [edi + 0x4]
        neg cl
        sbb ecx, ecx
        and ecx, 0x2000000
        mov dword ptr [esp + 0x70], ecx
        lea ecx, [esp + 0x24]
        test eax, eax
        je slot_576bf6
        lea ecx, [esp + 0x30]
        add eax, 0xf0
        push ecx
        lea edx, [esp + 0x34]
        push eax
        push edx
        call transform_listener_vector_005f6dc0
        add esp, 0xc
        lea ecx, [esp + 0x30]
    slot_576bf6:
        mov eax, dword ptr [edi + 0x4]
        test eax, eax
        je slot_576c07
        mov edx, dword ptr [eax + 0x1a4]
        test edx, edx
        jge slot_576c09
    slot_576c07:
        xor eax, eax
    slot_576c09:
        lea edx, [esp + 0x54]
        push edx
        mov edx, dword ptr [server_zero_state_00760000 + 0x51d7fc]
        push eax
        mov eax, dword ptr [server_zero_state_00760000 + 0x51d800]
        push eax
        mov eax, dword ptr [esp + 0x84]
        push edx
        mov edx, dword ptr [ebx + 0x4]
        mov ebx, dword ptr [esp + 0x80]
        push esi
        push ecx
        push eax
        mov eax, dword ptr [ebp + 0x10]
        lea ecx, [esp + 0x40]
        and edx, 0x3fffffff
        push ecx
        mov ecx, dword ptr [esp + 0x94]
        or eax, ebx
        push edx
        push eax
        push ecx
        push ebp
        call queue_model_contact_0054a270
        add esp, 0x30
    slot_576c53:
        mov ecx, dword ptr [edi + 0x4]
        pop ebx
        test ecx, ecx
        je slot_576d5f
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x1c]
        fld dword ptr [esp + 0x18]
        fmul dword ptr [esp + 0x18]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x14]
        fmul dword ptr [esp + 0x14]
        faddp st(1), st(0)
        fcomp dword ptr [zero]
        fnstsw ax
        and eax, 0x4100
        jne slot_576d5f
        mov eax, dword ptr [ecx + 0x1a0]
        test eax, eax
        je slot_576d5f
        fld dword ptr [ecx + 0x160]
        fsub dword ptr [esp + 0x14]
        fstp dword ptr [ecx + 0x160]
        fld dword ptr [ecx + 0x164]
        fsub dword ptr [esp + 0x18]
        fstp dword ptr [ecx + 0x164]
        fld dword ptr [ecx + 0x168]
        fsub dword ptr [esp + 0x1c]
        fstp dword ptr [ecx + 0x168]
        mov edi, dword ptr [edi + 0x4]
        fld dword ptr [esp + 0x20]
        fsub dword ptr [edi + 0x98]
        fstp dword ptr [esp + 0x20]
        fld dword ptr [esp + 0x24]
        fsub dword ptr [edi + 0x9c]
        fstp dword ptr [esp + 0x24]
        fld dword ptr [esp + 0x28]
        fsub dword ptr [edi + 0xa0]
        fstp dword ptr [esp + 0x28]
        fld dword ptr [esp + 0x18]
        fmul dword ptr [esp + 0x20]
        fld dword ptr [esp + 0x24]
        fmul dword ptr [esp + 0x14]
        fsubp st(1), st(0)
        fld dword ptr [esp + 0x24]
        fmul dword ptr [esp + 0x1c]
        fld dword ptr [esp + 0x28]
        fmul dword ptr [esp + 0x18]
        fsubp st(1), st(0)
        fld dword ptr [esp + 0x28]
        fmul dword ptr [esp + 0x14]
        fld dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x20]
        fsubp st(1), st(0)
        fld dword ptr [edi + 0x16c]
        fsub st(0), st(2)
        fstp dword ptr [edi + 0x16c]
        fld dword ptr [edi + 0x170]
        fsub st(0), st(1)
        fstp dword ptr [edi + 0x170]
        fstp st(0)
        fstp st(0)
        fld dword ptr [edi + 0x174]
        fsub st(0), st(1)
        fstp dword ptr [edi + 0x174]
        fstp st(0)
    slot_576d5f:
        pop edi
        pop esi
        pop ebp
        add esp, 0x5c
        ret 0x14
    }
}
#endif

} // namespace nr2003::physics
