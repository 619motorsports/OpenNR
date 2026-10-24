#pragma once
#include <cstdint>

namespace nr2003::core {
using PhysicalBankLookup=unsigned char* (__cdecl*)(int);
using PhysicalBankNext=bool (__cdecl*)(void**);
std::uint32_t __fastcall begin_physical_contact_pass_005789c0(void*,void*,PhysicalBankLookup,PhysicalBankNext);

// Genuine unresolved callees; these declarations provide no implementation.
std::uint32_t __fastcall build_selected_physical_contacts_005790c0(void*,void*,std::uint32_t);
std::uint32_t __fastcall build_physical_contact_lists_00578700(void*,void*,std::uint32_t);
}
