#include "../platform/msvc_alias.h"
#include "ogl_texture_interface.h"

namespace nr::graphics {
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

// Bind the callable import thunks, not the local compatibility IAT cells.
extern "C" success __cdecl ogl_rts_mem_alloc(void**, unsigned long);
extern "C" void __cdecl ogl_rts_mem_free(void*);
#pragma comment(linker, "/alternatename:_ogl_rts_mem_alloc=?_memAlloc@@YA?AW4success@@PAPAXK@Z")
#pragma comment(linker, "/alternatename:_ogl_rts_mem_free=?_memFree@@YAXPAX@Z")

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// Stock 10057D0E and 10057D08 jump through RTS IAT slots 100653AC and 100653B0.
success __cdecl ogl_mem_allocate_10057d0e(void** output, unsigned long size) {
    return ogl_rts_mem_alloc(output, size);
}

void __cdecl ogl_mem_free_10057d08(void* allocation) {
    ogl_rts_mem_free(allocation);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
