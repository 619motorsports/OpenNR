#pragma once
#include "protected_integer_pool.h"

namespace nr2003::core {
void __fastcall destroy_session_protected_fields_005a4eb0(void*);
void* __fastcall initialize_integer_record_005a5110(void*);
void __fastcall destroy_integer_record_005a5350(void*);
std::uint32_t __fastcall load_integer_record_005a57f0(void*);
void __cdecl initialize_integer_storage_005a5880();
void* __fastcall relocate_integer_cell_005a5970(void*,void*,void*);
}
