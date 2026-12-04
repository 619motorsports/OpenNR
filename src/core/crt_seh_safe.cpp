#include "crt_seh.h"
#include <cstddef>

// These are linker records, not recovered instructions or callable anchors.
// lower-safeseh.py replaces the two pointers with COFF symbol-table indexes.
namespace {
struct CrtSafeSehHandlers {
    decltype(&nr2003::core::crt_seh_handler_006ca5d0) dispatcher;
    decltype(&nr2003::core::crt_seh_guard_006c8058) unwind_guard;
};
static_assert(sizeof(CrtSafeSehHandlers) == 8);
static_assert(offsetof(CrtSafeSehHandlers, unwind_guard) == 4);
}

#pragma section(".nrseh", read)
extern "C" __declspec(allocate(".nrseh")) const CrtSafeSehHandlers crt_seh_safe_handlers = {
    &nr2003::core::crt_seh_handler_006ca5d0,
    &nr2003::core::crt_seh_guard_006c8058,
};
