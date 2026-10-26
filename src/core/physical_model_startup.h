#pragma once
#include <cstdint>

namespace nr2003::core {
// Private candidates; no shared startup registration is installed here.
void __cdecl initialize_physical_model_storage_004f55c0();
void __cdecl construct_physical_models_004f55d0();
std::int32_t __cdecl register_physical_model_exit_004f56a0();
void __cdecl destroy_physical_models_004f56b0();
void __cdecl initialize_physical_model_bank_00579750();
void* __cdecl construct_physical_model_bank_storage_00579760();
void* __fastcall construct_physical_model_bank_00578590(void*);
std::int32_t __cdecl register_physical_model_bank_exit_00579770();
void __cdecl destroy_physical_model_bank_00579780();

// Bank tree cleanup and observed dispatch storage.
void __fastcall destroy_physical_model_bank_tree_00579ab0(void*,void*,void*);
struct PhysicalModelBankDispatchStorage;
extern const PhysicalModelBankDispatchStorage physical_model_bank_table_006f611c;
}
