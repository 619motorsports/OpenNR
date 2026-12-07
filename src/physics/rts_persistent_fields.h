#pragma once
#include "../platform/msvc_alias.h"
#include <cstdint>

namespace nr::physics::persistent_detail {
#pragma pack(push, 1)
struct Word { volatile std::uint32_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(Word) == 4 && alignof(Word) == 1), "");
inline volatile std::uint32_t& word(const void* p, std::uint32_t offset = 0) {
    return reinterpret_cast<Word*>(reinterpret_cast<std::uintptr_t>(p) + offset)->value;
}
inline void* add(const void* p, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
inline void* pointer(std::uint32_t value) { return reinterpret_cast<void*>(value); }
inline std::uint32_t address(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
}
