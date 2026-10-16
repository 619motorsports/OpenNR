#include "rts_public_write.h"

namespace nr::physics {

// rts.dll 10006C70, 27 bytes. The file provider receives the actual incoming value-word address.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_int32_10006c70(void*, std::int32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(words + 1), 4) == 1;
}

// rts.dll 10006CD0, 27 bytes. The unsigned variant has the same raw four-byte transfer.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_uint32_10006cd0(void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(words + 1), 4) == 1;
}

}
