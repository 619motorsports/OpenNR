#include "physical_model_bank_visit.h"
#include "embedded_car_interface.h"
#include "physical_model_contact_pass.h"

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
std::uint32_t __cdecl session_contact_iteration_limit_00554c50() {
    return *reinterpret_cast<const volatile std::uint32_t*>(server_zero_state_00760000 + iteration_limit);
}

// Server 005B1CA0..005B1DB3.
std::uint32_t __cdecl visit_session_models_005b1ca0(PhysicalBankLookup lookup, PhysicalBankNext next) {
    auto* const bank_ptr = server_zero_state_00760000 + bank;
    auto& iter = *reinterpret_cast<volatile std::int32_t*>(server_zero_state_00760000 + iteration);
    auto& phase_flag = server_zero_state_00760000[phase];

    begin_physical_contact_pass_005784d0(bank_ptr, nullptr, lookup, next);
    prepare_physical_contacts_00578570(bank_ptr, nullptr);
    visit_other_model_payloads_00578e20(bank_ptr, nullptr, &prepare_contact_model_005b1dc0);
    prepare_session_contacts_00551990();

    iter = 0;
    while (iter < static_cast<std::int32_t>(session_contact_iteration_limit_00554c50())) {
        phase_flag = 1;
        visit_other_model_payloads_00578e20(bank_ptr, nullptr, &advance_contact_model_005b1f00);
        solve_session_contacts_005534d0();
        solve_physical_contact_links_005788b0(bank_ptr, nullptr);
        visit_other_model_payloads_00578e20(bank_ptr, nullptr, &update_contact_model_005b1f40);
        refresh_session_contacts_00553fe0();

        phase_flag = 0;
        visit_other_model_payloads_00578e20(bank_ptr, nullptr, &apply_contact_model_005b1f20);
        apply_session_contacts_00553ff0();
        apply_physical_contact_links_005788f0(bank_ptr, nullptr);
        visit_other_model_payloads_00578e20(bank_ptr, nullptr, &update_contact_model_005b1f40);
        refresh_session_contacts_00553fe0();

        visit_other_model_payloads_00578e20(bank_ptr, nullptr, &restore_car_samples_005f6020);
        restore_session_contacts_00554020();
        update_contact_session_models_005543e0(lookup, next);
        iter = iter + 1;
    }

    visit_other_model_payloads_00578e20(bank_ptr, nullptr, &finish_contact_model_005b20b0);
    return finish_session_contacts_00554030();
}
} // namespace nr2003::server
