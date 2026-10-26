#include "filter_startup.h"
#include <intrin.h>

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 004697B0..004697CC, 29 bytes. The allocator writes the actual size argument home.
__declspec(noinline) void* __cdecl allocate_filter_004697b0(std::uint32_t) {
    using Word = std::uint32_t;
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word size = home[0];
    const auto status = mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<Word*>(home)), size);
    const Word cell = home[0];
    return reinterpret_cast<void*>((0u - static_cast<Word>(status != 0)) & cell);
}
#pragma optimize("", on)

}
