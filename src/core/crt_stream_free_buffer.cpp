#include "crt_descriptor_state.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D43B5..006D43DF. Capture full flags; clear only the low word after free.
__declspec(noinline) void __cdecl crt_free_stream_buffer_006d43b5(CrtStream* stream) {
    using Word = std::uint32_t;
    const Word address = reinterpret_cast<Word>(stream);
    const Word flags = *reinterpret_cast<const volatile Word*>(address + 12u);
    if ((flags & 0x83u) != 0 && (flags & 8u) != 0) {
        const Word buffer = *reinterpret_cast<const volatile Word*>(address + 8u);
        crt_free_006c6751(reinterpret_cast<void*>(buffer));
        *reinterpret_cast<volatile std::uint16_t*>(address + 12u) &= 0xfbf7u;
        *reinterpret_cast<volatile Word*>(address) = 0;
        *reinterpret_cast<volatile Word*>(address + 8u) = 0;
        *reinterpret_cast<volatile Word*>(address + 4u) = 0;
    }
}

}
#pragma runtime_checks("", restore)
