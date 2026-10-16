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

// rts.dll 10006BF0, 27 bytes. The dispatcher reads the actual eight incoming bytes without an FP conversion.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_double_10006bf0(void*, double) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(words + 1), 8) == 1;
}

// rts.dll 10006C10, 27 bytes. The incoming float remains a raw four-byte value.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_float_10006c10(void*, float) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(words + 1), 4) == 1;
}

// rts.dll 10006C30, 27 bytes. Only the low incoming byte enters the transfer.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_int8_10006c30(void*, signed char) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(words + 1), 1) == 1;
}

// rts.dll 10006C50, 27 bytes. Only the low incoming WORD enters the transfer.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_int16_10006c50(void*, short) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(words + 1), 2) == 1;
}

// rts.dll 10006C90, 27 bytes. Signedness does not change the single-byte transfer.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_uint8_10006c90(void*, unsigned char) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(words + 1), 1) == 1;
}

// rts.dll 10006CB0, 27 bytes. Signedness does not change the two-byte transfer.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_uint16_10006cb0(void*, unsigned short) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(words + 1), 2) == 1;
}

}
