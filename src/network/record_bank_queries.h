#pragma once
#include "network/record_bank.h"

namespace nr2003::network {
// Native results occupy AL. The remaining EAX bits are not a scalar result.
bool __fastcall query_record_bank_00540da0(
    RecordBankView*, void*, std::uint32_t, std::uint32_t);
bool __fastcall query_record_bank_00540df0(
    RecordBankView*, void*, std::uint32_t, std::uint32_t);
bool __fastcall query_outer_record_bank_00540ba0(
    std::uint8_t*, void*, std::uint32_t, std::uint32_t);
bool __fastcall query_outer_record_bank_00540bb0(
    std::uint8_t*, void*, std::uint32_t, std::uint32_t);
}
