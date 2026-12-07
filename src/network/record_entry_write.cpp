#include "../platform/msvc_alias.h"
#include "record_entry_operations.h"
#include "core/game_main.h"
#include "crc32.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
#pragma pack(push, 1)
struct RecordCopyWord {
    volatile std::uint32_t value;
};
#pragma pack(pop)
static_assert(alignof(RecordCopyWord) == 1);
NR_ASSERT_LAYOUT_32((sizeof(RecordCopyWord) == 4), "");

std::uint32_t __fastcall write_record_00540e70(
    RecordEntryView* record, void*, std::int32_t priority,
    const std::uint8_t* source, std::uint8_t* output, std::uint32_t bytes) {
    std::uint32_t captured_nonce;
    do {
        captured_nonce = static_cast<std::uint32_t>(core::rdtsc_005cfcfc());
        record->nonce = captured_nonce;
    } while (captured_nonce == 0);
    const auto saved_priority = *static_cast<const volatile std::int32_t*>(&priority);
    const auto saved_source = *static_cast<const std::uint8_t* const volatile*>(&source);
    const auto saved_bytes = *static_cast<const volatile std::uint32_t*>(&bytes);
    record->priority = saved_priority;
    const auto saved_output = *static_cast<std::uint8_t* const volatile*>(&output);
    record->encoded_source = captured_nonce ^ static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(saved_source));
    record->size = saved_bytes;
    record->destination = saved_output;
    auto input = reinterpret_cast<std::uintptr_t>(saved_source);
    auto next = reinterpret_cast<std::uintptr_t>(saved_output);
    auto remaining = saved_bytes;
    if (static_cast<std::int32_t>(remaining) >= 4) {
        auto words = remaining >> 2;
        remaining -= words * 4u;
        do {
            const auto word = reinterpret_cast<const RecordCopyWord*>(input)->value;
            const auto key = record->nonce;
            input += 4u;
            reinterpret_cast<RecordCopyWord*>(next)->value = word ^ key;
            next += 4u;
        } while (--words != 0);
    }
    if (remaining != 0) {
        const auto output_offset = next - input;
        do {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(input);
            *reinterpret_cast<volatile std::uint8_t*>(input + output_offset) = byte;
            ++input;
        } while (--remaining != 0);
    }
    const auto crc_size = record->size;
    const auto crc_bytes = record->destination;
    const auto result = crc32_005f75c0(crc_bytes, crc_size, 0xffffffffu);
    record->crc = result;
    return result;
}
}
