#include "record_bank_insertion.h"
#include "record_entry_operations.h"

namespace nr2003::network {
#pragma pack(push, 1)
struct RecordBankCopyWord {
    volatile std::uint32_t value;
};
#pragma pack(pop)
static_assert(sizeof(RecordBankCopyWord) == 4);
static_assert(alignof(RecordBankCopyWord) == 1);

void __fastcall insert_record_bank_00540bd0(
    RecordBankView* bank, void*, std::int32_t priority, const std::uint8_t* source,
    std::uint32_t bytes, std::uint32_t overwrite) {
    const auto count = bank->count;
    std::int32_t match = -1;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(index) * sizeof(RecordEntryView);
        auto* entry = reinterpret_cast<RecordEntryView*>(address);
        const auto nonce = entry->nonce;
        const auto encoded = entry->encoded_source;
        const auto current_source = *static_cast<const std::uint8_t* const volatile*>(&source);
        if ((encoded ^ nonce) == reinterpret_cast<std::uintptr_t>(current_source)) {
            match = index;
            break;
        }
    }
    std::uint32_t active_bytes;
    if (match >= 0 && *reinterpret_cast<volatile std::uint8_t*>(&overwrite) != 0) {
        active_bytes = *static_cast<volatile std::uint32_t*>(&bytes);
    } else {
        if (count >= 0x100) return;
        active_bytes = *static_cast<volatile std::uint32_t*>(&bytes);
        const auto free_bytes = bank->free_bytes;
        if (static_cast<std::int32_t>(free_bytes) < static_cast<std::int32_t>(active_bytes)) return;
    }
    if (match >= 0) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(match) * sizeof(RecordEntryView);
        auto* entry = reinterpret_cast<RecordEntryView*>(address);
        const auto current_source = *static_cast<const std::uint8_t* const volatile*>(&source);
        auto* output = entry->destination;
        const auto current_priority = *static_cast<volatile std::int32_t*>(&priority);
        write_record_00540e70(entry, nullptr, current_priority, current_source, output, active_bytes);
        return;
    }
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
    auto position = last;
    while (position >= 0) {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(position) * sizeof(RecordEntryView);
        const auto entry_priority = reinterpret_cast<RecordEntryView*>(address)->priority;
        const auto current_priority = *static_cast<volatile std::int32_t*>(&priority);
        if (entry_priority <= current_priority) break;
        --position;
    }
    if (position < last) {
        *static_cast<volatile std::uint32_t*>(&overwrite) =
            static_cast<std::uint32_t>(last) - static_cast<std::uint32_t>(position);
        auto target = reinterpret_cast<std::uintptr_t>(bank) + 0x20u
            + static_cast<std::uint32_t>(last) * sizeof(RecordEntryView);
        std::uint32_t remaining;
        do {
            const auto old_output = reinterpret_cast<RecordEntryView*>(target - 0x18u)->destination;
            auto input = target - 0x18u;
            auto output = target;
            for (unsigned word = 0; word != 6; ++word) {
                const auto value = reinterpret_cast<const RecordBankCopyWord*>(input)->value;
                reinterpret_cast<RecordBankCopyWord*>(output)->value = value;
                input += 4u;
                output += 4u;
            }
            active_bytes = *static_cast<volatile std::uint32_t*>(&bytes);
            move_record_00540f00(reinterpret_cast<RecordEntryView*>(target), nullptr,
                reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(old_output) + active_bytes));
            remaining = *static_cast<volatile std::uint32_t*>(&overwrite) - 1u;
            target -= 0x18u;
            *static_cast<volatile std::uint32_t*>(&overwrite) = remaining;
        } while (remaining != 0);
    }
    std::uintptr_t output;
    if (position < 0) {
        output = reinterpret_cast<std::uintptr_t>(bank) + 0x1808u;
    } else {
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + static_cast<std::uint32_t>(position) * sizeof(RecordEntryView);
        auto* previous = reinterpret_cast<RecordEntryView*>(address);
        const auto previous_size = previous->size;
        output = reinterpret_cast<std::uintptr_t>(previous->destination) + previous_size;
    }
    const auto current_source = *static_cast<const std::uint8_t* const volatile*>(&source);
    const auto current_priority = *static_cast<volatile std::int32_t*>(&priority);
    const auto address = reinterpret_cast<std::uintptr_t>(bank) + 0x20u
        + static_cast<std::uint32_t>(position) * sizeof(RecordEntryView);
    write_record_00540e70(reinterpret_cast<RecordEntryView*>(address), nullptr,
        current_priority, current_source, reinterpret_cast<std::uint8_t*>(output), active_bytes);
    const auto free_bytes = bank->free_bytes;
    const auto final_count = bank->count;
    bank->free_bytes = free_bytes - active_bytes;
    bank->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(final_count) + 1u);
}

void __fastcall insert_outer_record_bank_00540b80(
    std::uint8_t* outer, void* register_edx, std::int32_t priority,
    const std::uint8_t* source, std::uint32_t bytes, std::uint32_t overwrite) {
    const auto saved_overwrite = *static_cast<volatile std::uint32_t*>(&overwrite);
    *static_cast<volatile std::uint32_t*>(&overwrite) = saved_overwrite;
    insert_record_bank_00540bd0(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx,
        priority, source, bytes, overwrite);
}

// Server 005406E0 matches 00540BD0 after relocating branches and the entry helpers.
void __fastcall insert_record_bank_005406e0(
    RecordBankView* bank, void* register_edx, std::int32_t priority, const std::uint8_t* source,
    std::uint32_t bytes, std::uint32_t overwrite) {
    insert_record_bank_00540bd0(bank, register_edx, priority, source, bytes, overwrite);
}

// Server 00540690 advances ECX to the packed bank at outer + 0x9f1.
void __fastcall insert_outer_record_bank_00540690(
    std::uint8_t* outer, void* register_edx, std::int32_t priority,
    const std::uint8_t* source, std::uint32_t bytes, std::uint32_t overwrite) {
    const auto saved_overwrite = *static_cast<volatile std::uint32_t*>(&overwrite);
    *static_cast<volatile std::uint32_t*>(&overwrite) = saved_overwrite;
    insert_record_bank_005406e0(reinterpret_cast<RecordBankView*>(
        reinterpret_cast<std::uintptr_t>(outer) + 0x9f1u), register_edx,
        priority, source, bytes, overwrite);
}
}
