#include "record_bank_trim_callers.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
// Main 00540E30..00540E68 and Server 00540940..00540978 are byte-identical.
// Keep the first count check, the per-iteration reload, and free space before count.
void __fastcall trim_record_bank_00540e30(
    RecordBankView* bank, void*, std::int32_t priority) {
    if (bank->count <= 0) return;
    const auto threshold = *reinterpret_cast<volatile std::int32_t*>(&priority);
    for (;;) {
        const auto count = bank->count;
        const auto address = reinterpret_cast<std::uintptr_t>(bank)
            + static_cast<std::uint32_t>(count) * sizeof(RecordEntryView) - 0x10u;
        auto* entry = reinterpret_cast<RecordEntryView*>(address);
        if (entry->priority < threshold) return;
        const auto size = entry->size;
        const auto free_bytes = bank->free_bytes;
        const auto next = static_cast<std::uint32_t>(count) - 1u;
        bank->free_bytes = free_bytes + size;
        bank->count = static_cast<std::int32_t>(next);
        if (static_cast<std::int32_t>(next) <= 0) return;
    }
}
}
