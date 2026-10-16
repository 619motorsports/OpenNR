#include "rts_public_write.h"

namespace nr::physics {
using archive_detail::field;
using nr2003::menus::seek_stream_file_10006900;

// rts.dll 1000D330, 61 bytes. Unaligned padding returns the raw write result.
__declspec(noinline) std::uint32_t __cdecl rts_piff_pad_1000d330(void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    volatile std::uint32_t spaces = 0x20202020;
    const auto remainder = rts_archive_file_position_100060d0(file) & 3;
    if (!remainder) return 1;
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(&spaces), 4 - remainder);
}

// rts.dll 1000D370, 75 bytes. Each later value reload follows the preceding write callback.
__declspec(noinline) std::uint32_t __cdecl rts_piff_header_1000d370(void*, std::uint32_t, std::uint32_t, std::int32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    const auto identifier = words[1];
    auto* file = reinterpret_cast<void*>(words[0]);
    if (rts_file_write_uint32_10006cd0(file, identifier) != 1) return 0;
    const auto version = words[2];
    if (rts_file_write_uint32_10006cd0(file, version) != 1) return 0;
    const auto size = words[3];
    return rts_file_write_int32_10006c70(file, static_cast<std::int32_t>(size)) == 1;
}

// rts.dll 1000D3C0, 40 bytes. The position argument remains below the later four header arguments.
__declspec(noinline) std::uint32_t __cdecl rts_piff_start_1000d3c0(void*, void*, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    std::uint32_t position, result;
    __asm {
        push file
        call rts_archive_file_position_100060d0
        mov position, eax
    }
    auto* bookmark = reinterpret_cast<void*>(words[1]);
    const auto version = words[3];
    __asm {
        push 0
        push version
    }
    field<std::uint32_t>(bookmark) = position;
    const auto identifier = words[2];
    __asm {
        push identifier
        push file
        call rts_piff_header_1000d370
        add esp, 20
        mov result, eax
    }
    return result;
}

// rts.dll 1000D3F0, 100 bytes. Both bookmark arithmetic and payload length wrap at 32 bits.
__declspec(noinline) std::uint32_t __cdecl rts_piff_end_1000d3f0(void*, const void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* file = reinterpret_cast<void*>(words[0]);
    std::uint32_t position, result;
    __asm {
        push file
        call rts_archive_file_position_100060d0
        mov position, eax
    }
    auto* bookmark = reinterpret_cast<void*>(words[1]);
    const auto start = field<std::uint32_t>(bookmark);
    const auto size_position = start + 8;
    __asm {
        push size_position
        push file
        call seek_stream_file_10006900
        add esp, 12
        mov result, eax
    }
    if (result != 1) return 0;
    if (rts_file_write_uint32_10006cd0(file, position - start - 12) != 1) return 0;
    if (seek_stream_file_10006900(file, position) != 1) return 0;
    return rts_piff_pad_1000d330(file);
}

// rts.dll 1000D460, 83 bytes. The payload pointer reload follows the complete header call.
__declspec(noinline) std::uint32_t __cdecl rts_piff_write_1000d460(void*, std::uint32_t, std::uint32_t, std::int32_t, const void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    const auto version = words[2];
    const auto identifier = words[1];
    auto* file = reinterpret_cast<void*>(words[0]);
    const auto size = words[3];
    if (rts_piff_header_1000d370(file, identifier, version, static_cast<std::int32_t>(size)) != 1) return 0;
    const auto* payload = reinterpret_cast<const void*>(words[4]);
    if (rts_archive_file_write_10006a80(file, payload, size) != 1) return 0;
    return rts_piff_pad_1000d330(file) == 1;
}

}
