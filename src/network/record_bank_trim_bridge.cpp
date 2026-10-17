#include "record_bank_trim_callers.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
void __fastcall trim_outer_record_bank_00540bc0(
    std::uint8_t* outer, void* register_edx, std::int32_t priority) {
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx, priority);
}
}
