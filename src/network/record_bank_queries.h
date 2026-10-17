#pragma once
#include "network/record_bank.h"

namespace nr2003::network {
// DWORD return views retain native EAX. They do not normalize AL.
std::uint32_t __fastcall query_record_bank_00540da0(
    RecordBankView*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall query_record_bank_00540df0(
    RecordBankView*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall query_outer_record_bank_00540ba0(
    std::uint8_t*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall query_outer_record_bank_00540bb0(
    std::uint8_t*, void*, std::uint32_t, std::uint32_t);
}
