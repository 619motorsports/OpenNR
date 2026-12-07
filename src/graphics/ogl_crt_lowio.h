#pragma once
#include "../platform/msvc_alias.h"

#include "ogl_crt_stream.h"
#include "ogl_integer_runtime.h"

namespace nr::graphics {

struct OglDescriptorEntry {
    HANDLE volatile handle;
    volatile std::uint8_t flags;
    volatile std::uint8_t lookahead;
    std::uint8_t bytes_06[2];
    volatile std::int32_t lock_initialized;
    CRITICAL_SECTION lock;
};
NR_ASSERT_LAYOUT_32((sizeof(OglDescriptorEntry) == 36), "");
NR_ASSERT_LAYOUT_32((offsetof(OglDescriptorEntry, flags) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(OglDescriptorEntry, lookahead) == 5), "");
NR_ASSERT_LAYOUT_32((offsetof(OglDescriptorEntry, lock_initialized) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(OglDescriptorEntry, lock) == 12), "");
extern OglDescriptorEntry* volatile ogl_descriptor_blocks_10194400[64];
extern volatile std::uint32_t ogl_descriptor_limit_10194500;
struct OglWin32Error { std::uint32_t windows_error; std::int32_t runtime_error; };
extern volatile OglWin32Error ogl_win32_errors_10074f40[45];
NR_ASSERT_LAYOUT_32((sizeof(OglWin32Error) == 8), "");

std::int32_t __cdecl ogl_write_descriptor_lk_10061fba(std::uint32_t, char*, std::uint32_t);
std::int32_t __cdecl ogl_read_descriptor_10063b04(std::uint32_t, char*, std::uint32_t);
std::int32_t __cdecl ogl_read_descriptor_lk_10063b69(std::uint32_t, char*, std::uint32_t);
std::int32_t __cdecl ogl_close_descriptor_lk_10063914(std::uint32_t);
HANDLE __cdecl ogl_descriptor_handle_10063a41(std::uint32_t);
void __cdecl ogl_lock_descriptor_10063a83(std::uint32_t);
void __cdecl ogl_unlock_descriptor_10063ae2(std::uint32_t);
volatile std::uint32_t* __cdecl ogl_os_error_pointer_100626be();
void __cdecl ogl_map_os_error_10062642(std::uint32_t);
std::int32_t __cdecl ogl_detach_descriptor_handle_100639c2(std::uint32_t);
std::uint32_t __cdecl ogl_seek_descriptor_lk_100621aa(std::uint32_t, std::int32_t, std::uint32_t);

inline OglDescriptorEntry* ogl_descriptor_entry(std::uint32_t descriptor) {
    return ogl_descriptor_blocks_10194400[static_cast<std::int32_t>(descriptor) >> 5] + (descriptor & 31);
}

}
