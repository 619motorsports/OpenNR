#include "crt_stream_open.h"
#include "crt_formatted_output.h"

namespace nr2003::core {

// NR2003.exe 006C8B4D, 19 bytes.
CrtStream* __cdecl crt_open_stream_006c8b4d(const char* path, const char* mode) {
    return crt_open_shared_stream_006c8b1c(path, mode, 0x40);
}

// NR2003.exe 006C8B1C, 49 bytes.
CrtStream* __cdecl crt_open_shared_stream_006c8b1c(
    const char* path, const char* mode, std::uint32_t sharing) {
    auto* stream = crt_find_free_stream_006d3ce4();
    if (!stream) return nullptr;
    auto* result = crt_open_stream_locked_006d3b74(path, mode, sharing, stream);
    crt_unlock_stream_006c7cde(stream);
    return result;
}

// NR2003.exe 006D3B74, 368 bytes. An invalid suffix stops parsing, not opening.
CrtStream* __cdecl crt_open_stream_locked_006d3b74(
    const char* path, const char* mode, std::uint32_t sharing, CrtStream* stream) {
    auto flags = crt_default_stream_flags_00f9f568;
    auto* cursor = reinterpret_cast<const volatile std::int8_t*>(mode);
    std::uint32_t options;
    switch (*cursor) {
    case 'r': options = 0; flags |= 1; break;
    case 'w': options = 0x301; flags |= 2; break;
    case 'a': options = 0x109; flags |= 2; break;
    default: return nullptr;
    }
    bool scanning = true, access_hint = false, commit_mode = false;
    for (;;) {
        const auto suffix = *++cursor;
        if (suffix == 0 || !scanning) break;
        switch (suffix) {
        case '+':
            if (options & 2) scanning = false;
            else { options = (options & ~1u) | 2; flags = (flags & ~3u) | 0x80; }
            break;
        case 'b':
        case 't':
            if (options & 0xc000) scanning = false;
            else options |= suffix == 'b' ? 0x8000 : 0x4000;
            break;
        case 'c':
        case 'n':
            if (commit_mode) scanning = false;
            else {
                commit_mode = true;
                flags = suffix == 'c' ? flags | 0x4000 : flags & ~0x4000u;
            }
            break;
        case 'R':
        case 'S':
            if (access_hint) scanning = false;
            else { access_hint = true; options |= suffix == 'R' ? 0x10 : 0x20; }
            break;
        case 'D':
            if (options & 0x40) scanning = false;
            else options |= 0x40;
            break;
        case 'T':
            if (options & 0x1000) scanning = false;
            else options |= 0x1000;
            break;
        default: scanning = false; break;
        }
    }
    const auto descriptor = crt_open_descriptor_006d7752(path, options, sharing, 0x1a4);
    if (descriptor < 0) return nullptr;
    ++*reinterpret_cast<volatile std::uint32_t*>(&crt_stream_buffer_requests_00f9f240);
    stream->flags = flags;
    stream->remaining = 0;
    stream->current = nullptr;
    stream->buffer = nullptr;
    *reinterpret_cast<std::uint32_t*>(stream->unknown_14 + 8) = 0;
    stream->descriptor = descriptor;
    return stream;
}

}
