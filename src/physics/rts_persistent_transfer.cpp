#include "rts_persistent_transfer.h"
#include "rts_persistent_fields.h"
#include "rts_archive_transfer_data.h"
#include "rts_archive_hash_insert.h"
#include "rts_profile_native_error.h"
#include <cstddef>

namespace nr::physics {
using namespace persistent_detail;
namespace {
struct TransferScratch {
    volatile std::uint32_t word_c;
    volatile std::uint32_t class_id;
    volatile std::uint32_t word_14;
    volatile std::uint32_t word_18;
    volatile std::uint32_t word_1c;
    volatile std::uint32_t word_20;
    volatile std::uint32_t word_24;
    char class_name[32];
    char pair_name[32];
    volatile std::uint32_t pair_id;
};
static_assert(offsetof(TransferScratch, class_id) == 4);
static_assert(offsetof(TransferScratch, class_name) == 0x1c);
static_assert(offsetof(TransferScratch, pair_name) == 0x3c);
static_assert(offsetof(TransferScratch, pair_id) == 0x5c);
static_assert(sizeof(TransferScratch) == 0x60);
using Transfer = std::uint32_t (__thiscall*)(void*, void*);
using ClassName = const char* (__thiscall*)(void*);
}

// Keep the writable transfer word in its actual public argument home.
#pragma optimize("", off)
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_persistent_10002000(
    void* archive, void*, void** volatile output) {
    TransferScratch scratch;
    if (word(archive, 5) == 0) {
        auto* destination = output;
        word(destination) = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<void***>(&output), 4) != 1) return 0;
        if (output == nullptr) return 1;
        auto* object = find_archive_pointer_10001da0(archive, nullptr, static_cast<std::int32_t>(address(output)));
        word(destination) = address(object);
        if (object != nullptr) {
            ++word(object, 4);
            return 1;
        }
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<std::uint32_t*>(&scratch.class_id), 4) != 1) return 0;
        auto* tree = reinterpret_cast<RtsPersistentIdTree*>(add(archive, 0x4023));
        if (word(tree) != 0) {
            scratch.word_18 = scratch.class_id;
            const auto root = word(tree, 12);
            scratch.word_1c = word(pointer(root), 20);
            auto* selected = tree->find_100028a0(const_cast<std::uint32_t*>(&scratch.word_14), const_cast<const std::uint32_t*>(&scratch.word_18));
            scratch.word_c = word(selected);
        } else {
            tree->end_10002500(const_cast<std::uint32_t*>(&scratch.word_c));
        }
        const char* class_name;
        if (scratch.word_c == address(archive) + 0x4027u) {
            if (rts_archive_transfer_string_10001e60(archive, nullptr, reinterpret_cast<char**>(const_cast<std::uint32_t*>(&scratch.word_14))) != 1) return 0;
            scratch.word_20 = scratch.class_id;
            scratch.word_24 = scratch.word_14;
            tree->insert_100028f0(const_cast<std::uint32_t*>(&scratch.word_18), const_cast<const std::uint32_t*>(&scratch.word_20));
            class_name = reinterpret_cast<const char*>(scratch.word_14);
        } else {
            class_name = reinterpret_cast<const char*>(word(pointer(scratch.word_c), 20));
        }
        object = instantiate_persistent_10001b00(class_name);
        word(destination) = address(object);
        if (object == nullptr) return 0;
        const auto identifier = static_cast<std::int32_t>(address(output));
        if (publish_archive_identifier_10001de0(archive, nullptr, identifier, object) != 1) return 0;
        const auto table = word(object);
        const auto target = word(pointer(table));
        return reinterpret_cast<Transfer>(target)(object, archive);
    }

    void* object = nullptr;
    if (output != nullptr) object = pointer(word(output));
    if (object == nullptr) {
        output = nullptr;
        return rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<void***>(&output), 4) == 1;
    }
    const auto known_identifier = find_archive_identifier_10001dc0(archive, nullptr, object);
    output = reinterpret_cast<void**>(known_identifier);
    if (known_identifier != 0)
        return rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<void***>(&output), 4) == 1;
    const auto identifier = word(archive, 11);
    output = reinterpret_cast<void**>(identifier);
    word(archive, 11) = identifier + 1u;
    if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<void***>(&output), 4) != 1) return 0;
    const auto table = word(object);
    const auto name_target = word(pointer(table), 4);
    scratch.word_c = address(reinterpret_cast<ClassName>(name_target)(object));
    rts_strncpy(scratch.class_name, reinterpret_cast<const char*>(scratch.word_c), 32);
    auto* tree = reinterpret_cast<RtsPersistentNameTree*>(add(archive, 0x400f));
    if (word(tree) != 0) {
        rts_strncpy(scratch.pair_name, scratch.class_name, 32);
        const auto root = word(tree, 12);
        scratch.pair_id = word(pointer(root), 48);
        auto* selected = tree->find_10002510(const_cast<std::uint32_t*>(&scratch.word_18), scratch.pair_name);
        scratch.word_14 = word(selected);
    } else {
        tree->end_100024f0(const_cast<std::uint32_t*>(&scratch.word_14));
    }
    if (scratch.word_14 == address(archive) + 0x4013u) {
        scratch.class_id = word(archive, 11);
        word(archive, 11) = scratch.class_id + 1u;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<std::uint32_t*>(&scratch.class_id), 4) != 1) return 0;
        if (rts_archive_transfer_string_10001e60(archive, nullptr, reinterpret_cast<char**>(const_cast<std::uint32_t*>(&scratch.word_c))) != 1) return 0;
        rts_strncpy(scratch.pair_name, scratch.class_name, 32);
        scratch.pair_id = scratch.class_id;
        tree->insert_10002580(const_cast<std::uint32_t*>(&scratch.word_18), scratch.pair_name);
    } else {
        scratch.class_id = word(pointer(scratch.word_14), 48);
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, const_cast<std::uint32_t*>(&scratch.class_id), 4) != 1) return 0;
    }
    const auto current_identifier = static_cast<std::int32_t>(address(output));
    if (publish_archive_pointer_10001e00(archive, nullptr, current_identifier, object) != 1) return 0;
    const auto current_table = word(object);
    const auto transfer_target = word(pointer(current_table));
    return reinterpret_cast<Transfer>(transfer_target)(object, archive);
}
#pragma optimize("", on)
}
