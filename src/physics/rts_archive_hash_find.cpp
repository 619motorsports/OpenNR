#include "rts_archive_hash_insert.h"

namespace nr::physics {
#pragma pack(push, 1)
struct ArchiveFindWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ArchiveFindWord) == 4 && alignof(ArchiveFindWord) == 1);

void* __thiscall RtsArchiveHashView::find_by_pointer_10002330(void* pointer) {
    const auto key = reinterpret_cast<std::uintptr_t>(pointer);
    const auto index = (key >> 4) & 0xfffu;
    auto entry = reinterpret_cast<ArchiveFindWord*>(this)[index].value;
    while (entry != 0) {
        auto* words = reinterpret_cast<ArchiveFindWord*>(entry);
        if (words[0].value == key) break;
        entry = words[2].value;
    }
    return reinterpret_cast<void*>(entry);
}

void* __thiscall RtsArchiveHashView::find_by_identifier_10002360(std::int32_t identifier) {
    const auto key = static_cast<std::uint32_t>(identifier);
    auto entry = reinterpret_cast<ArchiveFindWord*>(this)[key & 0xfffu].value;
    while (entry != 0) {
        auto* words = reinterpret_cast<ArchiveFindWord*>(entry);
        if (words[1].value == key) break;
        entry = words[2].value;
    }
    return reinterpret_cast<void*>(entry);
}

void* __fastcall find_archive_pointer_10001da0(void* archive, void*, std::int32_t identifier) {
    auto* table = reinterpret_cast<RtsArchiveHashView*>(reinterpret_cast<std::uintptr_t>(archive) + 0xfu);
    auto* entry = static_cast<ArchiveFindWord*>(table->find_by_identifier_10002360(identifier));
    return entry == nullptr ? nullptr : reinterpret_cast<void*>(entry[0].value);
}

std::uint32_t __fastcall find_archive_identifier_10001dc0(void* archive, void*, void* pointer) {
    auto* table = reinterpret_cast<RtsArchiveHashView*>(reinterpret_cast<std::uintptr_t>(archive) + 0xfu);
    auto* entry = static_cast<ArchiveFindWord*>(table->find_by_pointer_10002330(pointer));
    return entry == nullptr ? 0 : entry[1].value;
}
}
