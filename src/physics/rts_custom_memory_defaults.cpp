#include "rts_custom_memory.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// rts.dll 0x10014650/0x10014660/0x10014670: three actual three-byte callbacks.
__declspec(noinline) std::uint8_t __cdecl rts_memory_default_unavailable_10014650() { return 0; }
__declspec(noinline) std::uint8_t __cdecl rts_memory_default_dispatch_enabled_10014660() { return 0; }
__declspec(noinline) std::uint8_t __cdecl rts_memory_default_direct_enabled_10014670() { return 1; }

// rts.dll 0x10014680, one-byte RET. The original default dispatcher does nothing.
__declspec(noinline) void __cdecl rts_memory_default_dispatch_10014680(RtsMemoryOperation, void**, std::uint32_t*) {}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
