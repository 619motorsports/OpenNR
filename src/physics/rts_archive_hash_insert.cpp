#include "rts_archive_hash_insert.h"
#include "rts_profile.h"

namespace nr::physics {
#pragma pack(push, 1)
struct ArchiveHashWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ArchiveHashWord) == 4 && alignof(ArchiveHashWord) == 1);
static_assert(sizeof(void*) == sizeof(std::int32_t));

std::uint32_t __thiscall RtsArchiveHashView::add_by_pointer_10002390(
    void* volatile pointer, std::int32_t volatile identifier) {
    const auto key = reinterpret_cast<std::uintptr_t>(pointer);
    const auto index = (key >> 4) & 0xfffu;
    auto* bucket = reinterpret_cast<ArchiveHashWord*>(reinterpret_cast<std::uintptr_t>(this) + index * 4u);
    const auto status = rts_memory_allocate_1000c530(const_cast<void**>(&pointer), 12);
    if (status == 0) return 0;
    auto* entry = static_cast<ArchiveHashWord*>(pointer);
    if (entry == nullptr) return 0;
    const auto previous = bucket->value;
    const auto current_identifier = identifier;
    bucket->value = reinterpret_cast<std::uintptr_t>(entry);
    entry[0].value = key;
    entry[1].value = static_cast<std::uint32_t>(current_identifier);
    entry[2].value = previous;
    return 1;
}

std::uint32_t __thiscall RtsArchiveHashView::add_by_identifier_100023f0(
    void* volatile pointer, std::int32_t volatile identifier) {
    const auto key = identifier;
    const auto index = static_cast<std::uint32_t>(key) & 0xfffu;
    auto* bucket = reinterpret_cast<ArchiveHashWord*>(reinterpret_cast<std::uintptr_t>(this) + index * 4u);
    const auto status = rts_memory_allocate_1000c530(reinterpret_cast<void**>(const_cast<std::int32_t*>(&identifier)), 12);
    if (status == 0) return 0;
    auto* entry = reinterpret_cast<ArchiveHashWord*>(static_cast<std::uint32_t>(identifier));
    if (entry == nullptr) return 0;
    const auto previous = bucket->value;
    const auto current_pointer = pointer;
    bucket->value = reinterpret_cast<std::uintptr_t>(entry);
    entry[0].value = reinterpret_cast<std::uintptr_t>(current_pointer);
    entry[1].value = static_cast<std::uint32_t>(key);
    entry[2].value = previous;
    return 1;
}
}
