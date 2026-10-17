#pragma once
#include "network/record_bank.h"

namespace nr2003::network {
void __fastcall trim_record_bank_00540e30(RecordBankView*, void*, std::int32_t);
void __fastcall trim_outer_record_bank_00540bc0(std::uint8_t*, void*, std::int32_t);
void __fastcall clear_record_bank_priority_one_00540740(std::uint8_t*, void*);
}
