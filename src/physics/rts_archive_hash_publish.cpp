#include "rts_archive_hash_insert.h"

// Keep the return temporary out of the public argument words.
#pragma optimize("", off)
namespace nr::physics {
std::uint32_t __fastcall publish_archive_identifier_10001de0(
    void* archive, void*, std::int32_t identifier, void* pointer) {
    auto* table = reinterpret_cast<RtsArchiveHashView*>(reinterpret_cast<std::uintptr_t>(archive) + 0xfu);
    volatile std::uint32_t result = table->add_by_identifier_100023f0(pointer, identifier);
    return result;
}

std::uint32_t __fastcall publish_archive_pointer_10001e00(
    void* archive, void*, std::int32_t identifier, void* pointer) {
    auto* table = reinterpret_cast<RtsArchiveHashView*>(reinterpret_cast<std::uintptr_t>(archive) + 0xfu);
    volatile std::uint32_t result = table->add_by_pointer_10002390(pointer, identifier);
    return result;
}
}
#pragma optimize("", on)
