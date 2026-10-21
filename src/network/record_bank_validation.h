#pragma once
#include "record_bank.h"

namespace nr2003::network {
extern std::uint8_t record_validation_failure_00be0e68[];
bool __fastcall validate_record_bank_00540d20(
    RecordBankView*, void*, std::int32_t, const std::uint8_t* volatile*);
}
