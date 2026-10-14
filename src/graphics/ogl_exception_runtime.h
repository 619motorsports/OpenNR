#pragma once

#include "ogl_text_wrappers.h"
#include <Windows.h>

namespace nr::graphics {

struct OglJumpRecord {
    std::uint32_t signature;
    void* target;
    std::uint32_t code;
    void* frame;
};
static_assert(sizeof(OglJumpRecord) == 16);
static_assert(offsetof(OglJumpRecord, target) == 4);
static_assert(offsetof(OglJumpRecord, code) == 8);
static_assert(offsetof(OglJumpRecord, frame) == 12);
static_assert(offsetof(EXCEPTION_RECORD, ExceptionFlags) == 4);

extern OglJumpRecord ogl_jump_record_10074f30;
void __cdecl global_ogl_unwind_100619b0(void*);
void __cdecl local_ogl_unwind_100619f2(void*, std::int32_t);
int __cdecl guard_ogl_unwind_100619d0(EXCEPTION_RECORD*, void*, CONTEXT*, void**);
// This private entry retains the original incoming EAX and EBP.
void __stdcall notify_ogl_jump_10061a86(std::uint32_t);
// Original six-byte native IAT bridge; not another recovered body count.
void __stdcall native_ogl_unwind_100643d0(void*, void*, EXCEPTION_RECORD*, void*);

void check_ogl_unwind_guard();

}
