#include "../platform/ptr32.h"
#include "crt_heap.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D0DB0..006D0DDC. Preserve the output read before clearing the word.
__declspec(noinline) void __cdecl crt_module_linker_version_006d0db0(std::uint32_t* output) {
    using Word = std::uint32_t;
    auto* const result = static_cast<volatile Word*>(output);
    const auto previous = *result;
    (void)previous;
    *result = 0;
    const Word module = nr::platform::ptr_to_u32(GetModuleHandleA(nullptr));
    if (*reinterpret_cast<const volatile std::uint16_t*>(module) != 0x5a4d) return;
    const Word offset = *reinterpret_cast<const volatile Word*>(module + 0x3cu);
    if (offset == 0) return;
    const Word header = module + offset;
    const auto major = *reinterpret_cast<const volatile std::uint8_t*>(header + 0x1au);
    *reinterpret_cast<volatile std::uint8_t*>(result) = major;
    const auto minor = *reinterpret_cast<const volatile std::uint8_t*>(header + 0x1bu);
    reinterpret_cast<volatile std::uint8_t*>(result)[1] = minor;
}

}
#pragma runtime_checks("", restore)
