#include "ogl_texture_interface.h"
#include "physics/rts_profile.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered import bridges require MSVC x86 inline assembly.
#endif

namespace nr::graphics {
using nr::physics::rts_memory_allocate_1000c530;
using nr::physics::rts_memory_free_1000c5b0;

// Native 10057D0E imports RTS 1000C530. Keep the tail packet on the recovered provider.
__declspec(naked) success __cdecl ogl_mem_allocate_10057d0e(void**, unsigned long) {
    __asm { JMP rts_memory_allocate_1000c530 }
}

// Native 10057D08 imports RTS 1000C5B0. Free also forwards the live register packet.
__declspec(naked) void __cdecl ogl_mem_free_10057d08(void*) {
    __asm { JMP rts_memory_free_1000c5b0 }
}

}
