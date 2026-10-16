#include "ogl_crt_output.h"

namespace nr::graphics {

// rend_ogl.dll 1005C054, 53 bytes. Reload the actual count-pointer word after flushing.
__declspec(noinline) std::uint32_t __cdecl ogl_output_character_1005c054(
    std::uint32_t, OglCrtStream*, volatile std::int32_t*) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto stream = reinterpret_cast<OglCrtStream*>(packet[1]);
    const auto available = static_cast<std::int32_t>(static_cast<std::uint32_t>(stream->count) - 1u);
    stream->count = available;
    std::uint32_t result;
    if (available >= 0) {
        auto destination = stream->cursor;
        const auto character = *reinterpret_cast<volatile std::uint8_t*>(packet);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = character;
        stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(stream->cursor) + 1u);
        result = character;
    } else result = ogl_flush_character_1005c6fc(packet[0], stream);
    auto count = reinterpret_cast<volatile std::uint32_t*>(packet[2]);
    if (result == 0xffffffffu) *count |= 0xffffffffu;
    else *count = *count + 1u;
    return reinterpret_cast<std::uintptr_t>(count);
}

// rend_ogl.dll 1005C089, 49 bytes.
__declspec(noinline) std::uint32_t __cdecl ogl_repeat_character_1005c089(
    std::uint32_t, std::int32_t, OglCrtStream*, volatile std::int32_t*) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    volatile std::uint32_t remaining = packet[1];
    auto result = remaining;
    remaining = remaining - 1u;
    if (static_cast<std::int32_t>(result) <= 0) return result;
    auto count = reinterpret_cast<volatile std::int32_t*>(packet[3]);
    do {
        auto stream = reinterpret_cast<OglCrtStream*>(packet[2]);
        result = ogl_output_character_1005c054(packet[0], stream, count);
        if (*count == -1) return result;
        result = remaining;
        remaining = remaining - 1u;
    } while (static_cast<std::int32_t>(result) > 0);
    return result;
}

// rend_ogl.dll 1005C0BA, 56 bytes.
__declspec(noinline) std::uint32_t __cdecl ogl_output_span_1005c0ba(
    const char*, std::int32_t, OglCrtStream*, volatile std::int32_t*) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    volatile std::uint32_t remaining = packet[1];
    auto result = remaining;
    remaining = remaining - 1u;
    if (static_cast<std::int32_t>(result) <= 0) return result;
    auto count = reinterpret_cast<volatile std::int32_t*>(packet[3]);
    auto input = reinterpret_cast<const volatile signed char*>(packet[0]);
    do {
        const auto character = static_cast<std::uint32_t>(static_cast<std::int32_t>(*input));
        ++input;
        result = ogl_output_character_1005c054(character, reinterpret_cast<OglCrtStream*>(packet[2]), count);
        if (*count == -1) return result;
        result = remaining;
        remaining = remaining - 1u;
    } while (static_cast<std::int32_t>(result) > 0);
    return result;
}

// rend_ogl.dll 10061CE2, 41 bytes.
std::uint32_t __cdecl ogl_descriptor_terminal_10061ce2(volatile std::uint32_t descriptor) {
    const auto value = descriptor;
    if (value >= ogl_descriptor_limit_10194500) return 0;
    return ogl_descriptor_entry(value)->flags & 0x40u;
}

// rend_ogl.dll 1006221D, 68 bytes.
__declspec(noinline) char* __cdecl ogl_allocate_stream_buffer_1006221d(OglCrtStream*) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto& requests = *reinterpret_cast<volatile std::uint32_t*>(ogl_buffer_requests_1017a9c4);
    requests = requests + 1u;
    auto allocation = static_cast<char*>(allocate_ogl_crt_heap_1005aea9(0x1000));
    auto stream = reinterpret_cast<OglCrtStream*>(packet[0]);
    stream->base = allocation;
    if (allocation) {
        stream->flags |= 8u;
        stream->word_18 = 0x1000;
    } else {
        stream->flags |= 4u;
        stream->base = reinterpret_cast<char*>(const_cast<std::uint32_t*>(&stream->word_14));
        stream->word_18 = 2;
    }
    auto base = stream->base;
    stream->count &= 0;
    stream->cursor = base;
    return base;
}

// rend_ogl.dll 10062145, 101 bytes. Keep all five outgoing words pending until unlock.
__declspec(noinline) std::uint32_t __cdecl ogl_seek_descriptor_10062145(
    std::uint32_t, std::int32_t, std::uint32_t) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    const auto descriptor = packet[0];
    if (descriptor < ogl_descriptor_limit_10194500 && (ogl_descriptor_entry(descriptor)->flags & 1)) {
        std::uint32_t result;
        __asm {
            push descriptor
            call ogl_lock_descriptor_10063a83
            mov edx, packet
            push dword ptr [edx + 8]
            push dword ptr [edx + 4]
            push descriptor
            call ogl_seek_descriptor_lk_100621aa
            mov result, eax
            push descriptor
            call ogl_unlock_descriptor_10063ae2
            add esp, 0x14
        }
        return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return 0xffffffffu;
}

}
