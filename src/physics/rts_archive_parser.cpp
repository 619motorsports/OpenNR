#include "rts_archive_manager.h"
#include "../menus/rts_streaming_source.h"

namespace nr::physics {
using namespace archive_detail;
namespace {
struct ParserScratch { alignas(4) std::uint8_t bytes[108]; };
static_assert(sizeof(ParserScratch) == 108);

void make_key(void* scratch, std::uint32_t pair, std::uint32_t temporary, void* input) {
    field<std::uint32_t>(scratch, pair) = 0;
    field<void*>(scratch, pair + 4) = nullptr;
    if (input != nullptr) {
        const auto count = length(input);
        auto** reference = rts_archive_allocate_text_1000ad30(reinterpret_cast<void**>(add(scratch, temporary)), static_cast<char*>(input), count, (count + 16u) & ~15u);
        key(add(scratch, pair + 4))->assign_reference_1000ac50(reference);
        key(add(scratch, temporary))->clear_reference_1000ac80();
        if (field<void*>(scratch, pair + 4) != nullptr) field<std::uint32_t>(scratch, pair) = count;
    }
    lower_text(add(field<void*>(scratch, pair + 4), 8), field<std::uint32_t>(scratch, pair));
}

void make_record(void* scratch, std::uint32_t record, std::uint32_t pair, std::uint32_t metadata) {
    key(add(scratch, record))->copy_key_1000a9e0(add(scratch, pair));
    const auto first = field<std::uint32_t>(scratch, metadata);
    const auto second = field<std::uint32_t>(scratch, metadata + 4);
    const auto third = field<std::uint32_t>(scratch, metadata + 8);
    field<std::uint32_t>(scratch, record + 8) = first;
    const auto last = field<std::uint16_t>(scratch, metadata + 12);
    field<std::uint32_t>(scratch, record + 12) = second;
    field<std::uint16_t>(scratch, record + 20) = last;
    field<std::uint32_t>(scratch, record + 16) = third;
}

void clear_pair(void* scratch, std::uint32_t pair) {
    auto* buffer = field<void*>(scratch, pair + 4);
    field<std::uint32_t>(scratch, pair) = 0;
    rts_archive_release_buffer_1000acb0(buffer);
    field<void*>(scratch, pair + 4) = nullptr;
}
}

// rts.dll 1000A030, 1150 bytes. The original slot word becomes the actual mutable count word.
__declspec(noinline) std::uint32_t RtsArchiveManagerOpaque::parse_1000a030(void*, std::uint32_t) {
    std::uint8_t* incoming;
    __asm {
        lea eax, dword ptr [ebp + 8]
        mov incoming, eax
    }
    ParserScratch storage;
    auto* scratch = storage.bytes;
    auto* file = field<void*>(incoming);
    field<void*>(scratch) = add(this, field<std::uint32_t>(incoming, 4) * 61u + 4u);
    field<std::uint32_t>(scratch, 12) = 0;
    nr2003::menus::seek_stream_file_10006900(file, 0);
    field<std::uint32_t>(incoming, 4) = 0;
    if (rts_archive_read_int16_10006760(file, incoming + 4) != 1) return field<std::uint32_t>(scratch, 12);
    if (field<std::int16_t>(incoming, 4) > 0) {
        const auto bytes = static_cast<std::uint32_t>(field<std::int16_t>(incoming, 4)) * 27u;
        if (rts_memory_allocate_1000c530(reinterpret_cast<void**>(scratch + 8), bytes) == 0) return field<std::uint32_t>(scratch, 12);
        auto* buffer = field<void*>(scratch, 8);
        field<void*>(scratch, 20) = buffer;
        if (buffer == nullptr) return field<std::uint32_t>(scratch, 12);
        if (rts_profile_read_file_10006680(file, buffer, bytes) == 1) {
            field<std::uint32_t>(scratch, 4) = 0;
            if (field<std::int16_t>(incoming, 4) > 0) {
                auto* record = buffer;
                for (;;) {
                    field<std::uint8_t>(scratch, 44) = field<std::uint8_t>(record);
                    field<std::uint8_t>(scratch, 45) = field<std::uint8_t>(record, 1);
                    const auto first = field<std::uint32_t>(record, 2);
                    const auto second = field<std::uint32_t>(record, 6);
                    const auto third = field<std::uint32_t>(record, 23);
                    field<std::uint32_t>(scratch, 50) = second;
                    field<std::uint32_t>(scratch, 54) = third;
                    field<std::uint32_t>(scratch, 46) = first;
                    field<std::uint8_t>(record, 22) = 0;
                    make_key(scratch, 36, 16, add(record, 10));
                    make_record(scratch, 60, 36, 44);
                    auto* tree = add(field<void*>(scratch), 40);
                    auto** result = key(tree)->tree_insert_1000a6b0(reinterpret_cast<void**>(scratch + 32), scratch + 60);
                    auto* inserted = *reinterpret_cast<void* volatile*>(result);
                    key(scratch + 60)->clear_key_1000ab30();
                    clear_pair(scratch, 36);
                    if (inserted == add(field<void*>(scratch), 44)) {
                        key(tree)->clear_subtree_1000a8f0(field<void*>(tree, 12));
                        field<void*>(tree, 12) = nullptr;
                        break;
                    }
                    record = add(record, 27);
                    const auto next = field<std::uint32_t>(scratch, 4) + 1u;
                    const auto limit = field<std::int16_t>(incoming, 4);
                    field<std::uint32_t>(scratch, 4) = next;
                    if (static_cast<std::int32_t>(next) >= limit) break;
                }
                file = field<void*>(incoming);
            }
            if (static_cast<std::int32_t>(field<std::uint32_t>(scratch, 4)) >= field<std::int16_t>(incoming, 4)) {
                const auto position = rts_archive_file_position_100060d0(file);
                field<std::uint32_t>(scratch, 12) = 1;
                field<std::uint32_t>(field<void*>(scratch), 20) = position;
            }
        }
        rts_memory_free_1000c5b0(field<void*>(scratch, 20));
    } else {
        field<std::uint32_t>(scratch, 4) = 0;
        field<std::uint32_t>(incoming, 4) = 0u - field<std::uint32_t>(incoming, 4);
        field<void*>(scratch, 20) = nullptr;
        if (rts_archive_read_uint32_100067e0(file, scratch + 4) == 0) return field<std::uint32_t>(scratch, 12);
        if (rts_archive_read_uint32_100067e0(file, scratch + 20) == 0) return field<std::uint32_t>(scratch, 12);
        const auto bytes = field<std::uint32_t>(scratch, 4);
        if (bytes == 0) return field<std::uint32_t>(scratch, 12);
        if (rts_memory_allocate_1000c530(reinterpret_cast<void**>(scratch + 16), bytes) == 0) return field<std::uint32_t>(scratch, 12);
        auto* record = field<void*>(scratch, 16);
        field<void*>(scratch, 32) = record;
        if (record == nullptr) return field<std::uint32_t>(scratch, 12);
        if (rts_profile_read_file_10006680(file, record, field<std::uint32_t>(scratch, 4)) != 0) {
            field<std::uint32_t>(scratch, 8) = 0;
            if (field<std::int16_t>(incoming, 4) > 0) {
                for (;;) {
                    field<std::uint8_t>(scratch, 60) = field<std::uint8_t>(record);
                    const auto size = field<std::uint8_t>(record, 14);
                    field<std::uint32_t>(scratch, 62) = field<std::uint32_t>(record, 2);
                    field<std::uint32_t>(scratch, 28) = size + 16u;
                    field<std::uint32_t>(scratch, 70) = field<std::uint32_t>(record, 10);
                    field<std::uint8_t>(scratch, 61) = field<std::uint8_t>(record, 1);
                    const auto middle = field<std::uint32_t>(record, 6);
                    field<std::uint8_t>(record, size + 15u) = 0;
                    field<std::uint32_t>(scratch, 66) = middle;
                    make_key(scratch, 44, 24, add(record, 15));
                    make_record(scratch, 86, 44, 60);
                    auto* tree = add(field<void*>(scratch), 40);
                    auto** result = key(tree)->tree_insert_1000a6b0(reinterpret_cast<void**>(scratch + 36), scratch + 86);
                    auto* inserted = *reinterpret_cast<void* volatile*>(result);
                    key(scratch + 86)->clear_key_1000ab30();
                    clear_pair(scratch, 44);
                    if (inserted == add(field<void*>(scratch), 44)) {
                        key(tree)->clear_subtree_1000a8f0(field<void*>(tree, 12));
                        field<void*>(tree, 12) = nullptr;
                        break;
                    }
                    const auto step = field<std::uint32_t>(scratch, 28);
                    const auto next = field<std::uint32_t>(scratch, 8) + 1u;
                    const auto limit = field<std::int16_t>(incoming, 4);
                    record = add(record, step);
                    field<std::uint32_t>(scratch, 8) = next;
                    if (static_cast<std::int32_t>(next) >= limit) break;
                }
                file = field<void*>(incoming);
            }
            if (static_cast<std::int32_t>(field<std::uint32_t>(scratch, 8)) >= field<std::int16_t>(incoming, 4)) {
                const auto position = rts_archive_file_position_100060d0(file);
                field<std::uint32_t>(scratch, 12) = 1;
                field<std::uint32_t>(field<void*>(scratch), 20) = position;
            }
        }
        rts_memory_free_1000c5b0(field<void*>(scratch, 32));
    }
    return field<std::uint32_t>(scratch, 12);
}
}
