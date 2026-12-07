#include "../platform/msvc_alias.h"
#include "ogl_exception_runtime.h"

// These are linker records, not recovered instructions or callable anchors.
// lower-safeseh.py replaces the two pointers with COFF symbol-table indexes.
namespace {
struct OglSafeSehHandlers {
    decltype(&nr::graphics::ogl_exception_handler_10061aa8) dispatcher;
    decltype(&nr::graphics::guard_ogl_unwind_100619d0) unwind_guard;
};
NR_ASSERT_LAYOUT_32((sizeof(OglSafeSehHandlers) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(OglSafeSehHandlers, unwind_guard) == 4), "");
}

#pragma section(".nrseh", read)
extern "C" __declspec(allocate(".nrseh")) const OglSafeSehHandlers ogl_seh_safe_handlers = {
    &nr::graphics::ogl_exception_handler_10061aa8,
    &nr::graphics::guard_ogl_unwind_100619d0,
};
