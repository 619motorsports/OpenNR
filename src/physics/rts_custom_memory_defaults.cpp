#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 0x10014650/0x10014660/0x10014670: three actual three-byte callbacks.
std::uint8_t __cdecl rts_memory_default_unavailable_10014650() { return 0; }
std::uint8_t __cdecl rts_memory_default_dispatch_enabled_10014660() { return 0; }
std::uint8_t __cdecl rts_memory_default_direct_enabled_10014670() { return 1; }

// rts.dll 0x10014680, one-byte RET. The original default dispatcher does nothing.
void __cdecl rts_memory_default_dispatch_10014680(RtsMemoryOperation, void**, std::uint32_t*) {}

}
