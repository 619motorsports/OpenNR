#include "rts_archive_hash_insert.h"
#include "rts_profile.h"
#include <intrin.h>

namespace nr::physics {
#pragma pack(push, 1)
struct ArchiveInsertWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ArchiveInsertWord) == 4 && alignof(ArchiveInsertWord) == 1);

// RTS 10002390: allocation replaces the original public pointer word.
std::uint32_t __thiscall RtsArchiveHashView::add_by_pointer_10002390(void*, std::int32_t) {
    auto* homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto key = homes[0];
    const auto bucket = reinterpret_cast<std::uintptr_t>(this) + 4u * ((key >> 4) & 0xfffu);
    if (rts_memory_allocate_1000c530(reinterpret_cast<void**>(const_cast<std::uint32_t*>(homes)), 12) == 0)
        return 0;
    const auto node = homes[0];
    if (node == 0)
        return 0;
    const auto previous = reinterpret_cast<ArchiveInsertWord*>(bucket)->value;
    const auto identifier = homes[1];
    reinterpret_cast<ArchiveInsertWord*>(bucket)->value = node;
    reinterpret_cast<ArchiveInsertWord*>(node)->value = key;
    reinterpret_cast<ArchiveInsertWord*>(node + 4u)->value = identifier;
    reinterpret_cast<ArchiveInsertWord*>(node + 8u)->value = previous;
    return 1;
}

// RTS 100023F0: capture the identifier before its public word becomes the node.
std::uint32_t __thiscall RtsArchiveHashView::add_by_identifier_100023f0(void*, std::int32_t) {
    auto* homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto identifier = homes[1];
    const auto bucket = reinterpret_cast<std::uintptr_t>(this) + 4u * (identifier & 0xfffu);
    if (rts_memory_allocate_1000c530(reinterpret_cast<void**>(const_cast<std::uint32_t*>(homes + 1)), 12) == 0)
        return 0;
    const auto node = homes[1];
    if (node == 0)
        return 0;
    const auto previous = reinterpret_cast<ArchiveInsertWord*>(bucket)->value;
    const auto key = homes[0];
    reinterpret_cast<ArchiveInsertWord*>(bucket)->value = node;
    reinterpret_cast<ArchiveInsertWord*>(node)->value = key;
    reinterpret_cast<ArchiveInsertWord*>(node + 4u)->value = identifier;
    reinterpret_cast<ArchiveInsertWord*>(node + 8u)->value = previous;
    return 1;
}
}
