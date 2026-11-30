#include "physical_model_bank_visit.h"
#include "embedded_car_interface.h"
#include "physical_model_contact_pass.h"

#pragma runtime_checks("", off)

namespace nr2003::server {
using core::PhysicalBankLookup;
using core::PhysicalBankNext;
using core::restore_car_samples_005f6020;
using core::visit_other_model_payloads_00578e20;

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __fastcall begin_physical_contact_pass_005784d0(void*, void*, PhysicalBankLookup, PhysicalBankNext);
std::uint32_t __fastcall prepare_physical_contacts_00578570(void*, void*);
std::uint32_t __fastcall solve_physical_contact_links_005788b0(void*, void*);
std::uint32_t __fastcall apply_physical_contact_links_005788f0(void*, void*);

void __cdecl prepare_session_contacts_00551990();
void __cdecl solve_session_contacts_005534d0();
void __cdecl refresh_session_contacts_00553fe0();
void __cdecl apply_session_contacts_00553ff0();
void __cdecl restore_session_contacts_00554020();
std::uint32_t __cdecl finish_session_contacts_00554030();
void __cdecl update_contact_session_models_005543e0(PhysicalBankLookup, PhysicalBankNext);

void* __cdecl prepare_contact_model_005b1dc0(void*);
void* __cdecl advance_contact_model_005b1f00(void*);
void* __cdecl apply_contact_model_005b1f20(void*);
void* __cdecl update_contact_model_005b1f40(void*);
void* __cdecl finish_contact_model_005b20b0(void*);

namespace {
enum : std::uint32_t {
    bank = 0x00c73e90 - 0x00760000,
    phase = 0x00e8346c - 0x00760000,
    iteration = 0x00e8348c - 0x00760000,
    iteration_limit = 0x00bf5f0c - 0x00760000,
};
}

// Server 00554C50: read the live chassis iteration limit.
__declspec(naked) std::uint32_t __cdecl session_contact_iteration_limit_00554c50() {
    __asm {
        mov eax, dword ptr [server_zero_state_00760000 + iteration_limit]
        ret
    }
}

// Server 005B1CA0..005B1DB3. Both caller homes survive the pass and final tail jump.
// Server 00578930 has no relocations and uses the shared 00578E20 visitor.
__declspec(naked) std::uint32_t __cdecl visit_session_models_005b1ca0(PhysicalBankLookup, PhysicalBankNext) {
    __asm {
        push esi
        mov esi, [esp + 0ch]
        push edi
        mov edi, [esp + 0ch]
        push esi
        push edi
        mov ecx, offset server_zero_state_00760000 + bank
        call begin_physical_contact_pass_005784d0
        mov ecx, offset server_zero_state_00760000 + bank
        call prepare_physical_contacts_00578570
        push offset prepare_contact_model_005b1dc0
        mov ecx, offset server_zero_state_00760000 + bank
        call visit_other_model_payloads_00578e20
        call prepare_session_contacts_00551990
        mov dword ptr [server_zero_state_00760000 + iteration], 0
        call session_contact_iteration_limit_00554c50
        cmp dword ptr [server_zero_state_00760000 + iteration], eax
        jge finish
    repeat_iteration:
        push offset advance_contact_model_005b1f00
        mov ecx, offset server_zero_state_00760000 + bank
        mov byte ptr [server_zero_state_00760000 + phase], 1
        call visit_other_model_payloads_00578e20
        call solve_session_contacts_005534d0
        mov ecx, offset server_zero_state_00760000 + bank
        call solve_physical_contact_links_005788b0
        push offset update_contact_model_005b1f40
        mov ecx, offset server_zero_state_00760000 + bank
        call visit_other_model_payloads_00578e20
        call refresh_session_contacts_00553fe0
        push offset apply_contact_model_005b1f20
        mov ecx, offset server_zero_state_00760000 + bank
        mov byte ptr [server_zero_state_00760000 + phase], 0
        call visit_other_model_payloads_00578e20
        call apply_session_contacts_00553ff0
        mov ecx, offset server_zero_state_00760000 + bank
        call apply_physical_contact_links_005788f0
        push offset update_contact_model_005b1f40
        mov ecx, offset server_zero_state_00760000 + bank
        call visit_other_model_payloads_00578e20
        call refresh_session_contacts_00553fe0
        // Server 005F5B30 is the same relocation-free sample copy as Main 005F6020.
        push offset restore_car_samples_005f6020
        mov ecx, offset server_zero_state_00760000 + bank
        call visit_other_model_payloads_00578e20
        call restore_session_contacts_00554020
        push esi
        push edi
        call update_contact_session_models_005543e0
        mov edx, dword ptr [server_zero_state_00760000 + iteration]
        add esp, 8
        inc edx
        mov dword ptr [server_zero_state_00760000 + iteration], edx
        call session_contact_iteration_limit_00554c50
        cmp dword ptr [server_zero_state_00760000 + iteration], eax
        jl repeat_iteration
    finish:
        push offset finish_contact_model_005b20b0
        mov ecx, offset server_zero_state_00760000 + bank
        call visit_other_model_payloads_00578e20
        pop edi
        pop esi
        jmp finish_session_contacts_00554030
    }
}
} // namespace nr2003::server

#pragma runtime_checks("", restore)
