#include "record_bank_trim_callers.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
void __fastcall clear_record_bank_priority_one_00540740(
    std::uint8_t* outer, void* register_edx) {
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx, 1);
    *reinterpret_cast<volatile std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x43eu) = 0;
}
}
