#include "record_bank_queries.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
std::uint32_t __fastcall query_outer_record_bank_00540ba0(
    std::uint8_t* outer, void* register_edx,
    std::uint32_t comparison_word, std::uint32_t unused_word) {
    return query_record_bank_00540da0(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u),
        register_edx, comparison_word, unused_word);
}
}
