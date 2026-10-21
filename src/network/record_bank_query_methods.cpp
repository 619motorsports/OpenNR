#include "record_bank_queries.h"
#include "record_validation.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
bool __fastcall query_record_bank_00540da0(
    RecordBankView* bank, void*, std::uint32_t comparison_word, std::uint32_t) {
    const auto count = bank->count;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(index) * sizeof(RecordEntryView);
        auto* record = reinterpret_cast<RecordEntryView*>(address);
        const auto nonce = record->nonce;
        const auto encoded_source = record->encoded_source;
        if ((encoded_source ^ nonce) == comparison_word) {
            return validate_record_00540f30(record,
                reinterpret_cast<void*>(address + 8u));
        }
    }
    return false;
}

bool __fastcall query_record_bank_00540df0(
    RecordBankView* bank, void*, std::uint32_t comparison_word, std::uint32_t) {
    const auto count = bank->count;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(index) * sizeof(RecordEntryView);
        auto* record = reinterpret_cast<RecordEntryView*>(address);
        const auto nonce = record->nonce;
        const auto encoded_source = record->encoded_source;
        if ((encoded_source ^ nonce) == comparison_word) return true;
    }
    return false;
}
}
