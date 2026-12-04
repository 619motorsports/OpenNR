#pragma once
#include <cstddef>
#include <cstdint>

namespace nr2003::network {
#pragma pack(push, 1)
// Non-owning views. Storage and lifetime remain external.
struct RecordEntryView {
    volatile std::int32_t priority;
    volatile std::uint32_t size;
    volatile std::uint32_t encoded_source;
    std::uint8_t* volatile destination;
    volatile std::uint32_t nonce;
    volatile std::uint32_t crc;
};

struct RecordBankView {
    volatile std::int32_t count;
    volatile std::uint32_t field_04;
    RecordEntryView entries[256];
    std::uint8_t payload[0x8000];
    volatile std::uint32_t free_bytes;
};
#pragma pack(pop)

static_assert(sizeof(void*) == 4);
static_assert(alignof(RecordEntryView) == 1);
static_assert(sizeof(RecordEntryView) == 0x18);
static_assert(offsetof(RecordEntryView, priority) == 0);
static_assert(offsetof(RecordEntryView, size) == 4);
static_assert(offsetof(RecordEntryView, encoded_source) == 8);
static_assert(offsetof(RecordEntryView, destination) == 0x0c);
static_assert(offsetof(RecordEntryView, nonce) == 0x10);
static_assert(offsetof(RecordEntryView, crc) == 0x14);
static_assert(alignof(RecordBankView) == 1);
static_assert(offsetof(RecordBankView, count) == 0);
static_assert(offsetof(RecordBankView, field_04) == 4);
static_assert(offsetof(RecordBankView, entries) == 8);
static_assert(offsetof(RecordBankView, payload) == 0x1808);
static_assert(offsetof(RecordBankView, free_bytes) == 0x9808);
static_assert(sizeof(RecordBankView) == 0x980c);
}
