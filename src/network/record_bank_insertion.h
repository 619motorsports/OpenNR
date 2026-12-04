#pragma once
#include "record_bank.h"

namespace nr2003::network {
void __fastcall insert_record_bank_00540bd0(
    RecordBankView*, void*, std::int32_t, const std::uint8_t*, std::uint32_t, std::uint32_t);
void __fastcall insert_outer_record_bank_00540b80(
    std::uint8_t*, void*, std::int32_t, const std::uint8_t*, std::uint32_t, std::uint32_t);

// Server entries use the same packed bank and four stack arguments.
void __fastcall insert_record_bank_005406e0(
    RecordBankView*, void*, std::int32_t, const std::uint8_t*, std::uint32_t, std::uint32_t);
void __fastcall insert_outer_record_bank_00540690(
    std::uint8_t*, void*, std::int32_t, const std::uint8_t*, std::uint32_t, std::uint32_t);
}
