#pragma once
#include "record_bank.h"

namespace nr2003::network {
std::uint32_t __fastcall write_record_00540e70(
    RecordEntryView*, void*, std::int32_t, const std::uint8_t*,
    std::uint8_t*, std::uint32_t);
void* __fastcall move_record_00540f00(RecordEntryView*, void*, std::uint8_t*);
}
