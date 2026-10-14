#pragma once

#include "crt_locks.h"

namespace nr2003::core {

struct CrtSehScope {
    std::int32_t previous;
    void* filter;
    void* handler;
};
static_assert(sizeof(CrtSehScope) == 12);

std::int32_t __cdecl crt_seh_handler_006ca5d0(EXCEPTION_RECORD*, void*, CONTEXT*, void*);
void __cdecl crt_seh_global_unwind_006c8038(void*);
void __cdecl crt_seh_local_unwind_006c807a(void*, std::int32_t);
// Private entries retain incoming EBP, EAX, and the original registration frame.
void __stdcall crt_seh_notify_006c810e(std::int32_t);
std::int32_t __cdecl crt_seh_guard_006c8058(EXCEPTION_RECORD*, void*, CONTEXT*, void**);
void __stdcall crt_seh_rtl_unwind_006da0da(void*, void*, EXCEPTION_RECORD*, void*);
extern std::uint32_t crt_seh_notification_0075cf10[4];
void check_crt_seh_data();

}
