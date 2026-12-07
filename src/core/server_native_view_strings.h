#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::server {

bool __fastcall reserve_view_text_00630a40(void*, void*, std::uint32_t, bool);
bool __fastcall parse_view_endpoint_00638890(void*, void*, const void*);

namespace view_text {

#pragma pack(push, 1)
struct Text {
    volatile std::uint8_t tag;
    std::uint8_t allocator_padding[3];
    char* volatile data;
    volatile std::uint32_t length;
    volatile std::uint32_t capacity;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(Text) == 0x10 && offsetof(Text, data) == 4 &&
              offsetof(Text, length) == 8 && offsetof(Text, capacity) == 0xc), "");

constexpr std::uint32_t unbounded = 0xffffffffu;

const char* characters(const Text&);
void release_data(char*);
void destroy(Text&);
void grow(Text&, std::uint32_t);
void __fastcall reset_wide_0062e330(void*, void*, std::uint32_t);
std::uint32_t __fastcall grow_wide_00633aa0(void*, void*, std::uint32_t);
void construct_substring(Text& output, const Text& source, std::uint32_t position, std::uint32_t count);
void assign_distinct(Text& destination, const Text& source);
void erase_all(Text&);

} // namespace view_text
} // namespace nr2003::server
