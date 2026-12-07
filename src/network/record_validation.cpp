#include "../platform/msvc_alias.h"
#include "record_validation.h"
#include "crc32.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {
#pragma pack(push, 1)
struct RecordValidationWordView {
    volatile std::uint32_t value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RecordValidationWordView) == 4), "");
static_assert(alignof(RecordValidationWordView) == 1);

bool __fastcall validate_record_00540f30(RecordEntryView* record, void*) {
    const auto nonce = record->nonce;
    auto source = record->encoded_source;
    auto remaining = record->size;
    auto destination = reinterpret_cast<std::uintptr_t>(record->destination);
    source ^= nonce;
    while (static_cast<std::int32_t>(remaining) >= 4) {
        const auto destination_word =
            reinterpret_cast<const RecordValidationWordView*>(destination)->value;
        const auto source_word =
            reinterpret_cast<const RecordValidationWordView*>(source)->value;
        destination += 4u;
        source += 4u;
        if (source_word != (destination_word ^ nonce)) return false;
        remaining -= 4u;
    }
    if (static_cast<std::int32_t>(remaining) > 0) {
        const auto destination_offset = destination - source;
        do {
            const auto source_byte = *reinterpret_cast<const volatile std::uint8_t*>(source);
            const auto destination_byte = *reinterpret_cast<const volatile std::uint8_t*>(
                source + destination_offset);
            ++source;
            if (source_byte != destination_byte) return false;
            --remaining;
        } while (static_cast<std::int32_t>(remaining) > 0);
    }
    const auto crc_size = record->size;
    const auto crc_destination = record->destination;
    const auto computed_crc = crc32_005f75c0(crc_destination, crc_size, 0xffffffffu);
    const auto stored_crc = record->crc;
    return computed_crc == stored_crc;
}
}
