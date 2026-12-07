#pragma once
#include "../platform/msvc_alias.h"

#include "ogl_texture_runtime.h"
#include <cstddef>

struct _EXCEPTION_RECORD;
struct _CONTEXT;

namespace nr::graphics {

struct OglTextScope {
    std::int32_t enclosing;
    const unsigned char* filter;
    const unsigned char* handler;
};
NR_ASSERT_LAYOUT_32((sizeof(OglTextScope) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextScope, filter) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextScope, handler) == 8), "");

extern const OglTextScope ogl_classify_scopes_100679b0[1];
extern const OglTextScope ogl_mapping_scopes_100679f8[2];
extern const std::uint32_t ogl_probe_ansi_100679a8;
extern const std::uint32_t ogl_probe_wide_100679ac;

// Four genuine DWORD owners retain the original loader-zero initial values.
extern std::uint32_t ogl_classify_mode_1017ab60;
extern std::uint32_t ogl_mapping_mode_1017abb4;
extern std::uint32_t ogl_locale_codepage_1017abac;

// The dispatcher retains its Win32 ABI; the probe takes its size in EAX.
int __cdecl ogl_exception_handler_10061aa8(_EXCEPTION_RECORD*, void*, _CONTEXT*, void*);
void __cdecl probe_ogl_stack_10059d80();
void* __cdecl zero_ogl_memory_1005ffc0(void*, int, std::uint32_t);

std::uint32_t __cdecl ogl_text_length_10063458(const char*, std::uint32_t);
void check_ogl_text_length();
void check_ogl_memory_fill();
void check_ogl_native_text();

}
