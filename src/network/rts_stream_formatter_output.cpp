#include "rts_stream_formatter.h"

namespace nr2003::network {

// rts.dll 10018B9A, 53 bytes. Reload the cursor after the character store can alias it.
std::int32_t* __cdecl rts_formatter_character_10018b9a(
    std::int32_t character, nr::physics::RtsFile* stream, std::int32_t* count) {
    auto* file = *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream);
    const auto remaining = static_cast<std::uint32_t>(file->count) - 1u;
    file->count = static_cast<std::int32_t>(remaining);
    std::int32_t result;
    if (static_cast<std::int32_t>(remaining) >= 0) {
        auto* target = file->cursor;
        const auto value = *reinterpret_cast<volatile std::uint8_t*>(&character);
        *reinterpret_cast<volatile std::uint8_t*>(target) = value;
        file->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(file->cursor) + 1u);
        result = value;
    } else {
        const auto value = *reinterpret_cast<volatile std::int32_t*>(&character);
        result = rts_flush_character_10018341(value, file);
    }
    auto* output = *reinterpret_cast<std::int32_t* volatile*>(&count);
    auto& bits = *reinterpret_cast<volatile std::uint32_t*>(output);
    if (result == -1) bits |= 0xffffffffu;
    else bits = bits + 1u;
    return output;
}

// rts.dll 10018BCF, 49 bytes. Retain the native full register result on every exit.
std::uint32_t __cdecl rts_formatter_repeat_10018bcf(std::int32_t character, std::int32_t count,
    nr::physics::RtsFile* stream, std::int32_t* output) {
    const auto initial = *reinterpret_cast<volatile std::int32_t*>(&count);
    auto remaining = static_cast<std::uint32_t>(initial) - 1u;
    if (initial <= 0) return static_cast<std::uint32_t>(initial);
    auto* total = *reinterpret_cast<std::int32_t* volatile*>(&output);
    do {
        auto* file = *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream);
        const auto value = *reinterpret_cast<volatile std::int32_t*>(&character);
        auto* result = rts_formatter_character_10018b9a(value, file, total);
        if (*reinterpret_cast<volatile std::int32_t*>(total) == -1)
            return reinterpret_cast<std::uintptr_t>(result);
        const auto previous = static_cast<std::int32_t>(remaining);
        --remaining;
        if (previous <= 0) return static_cast<std::uint32_t>(previous);
    } while (true);
}

// rts.dll 10018C00, 56 bytes. Each source character enters the output helper with signed extension.
std::uint32_t __cdecl rts_formatter_text_10018c00(const char* text, std::int32_t count,
    nr::physics::RtsFile* stream, std::int32_t* output) {
    const auto initial = *reinterpret_cast<volatile std::int32_t*>(&count);
    auto remaining = static_cast<std::uint32_t>(initial) - 1u;
    if (initial <= 0) return static_cast<std::uint32_t>(initial);
    auto* total = *reinterpret_cast<std::int32_t* volatile*>(&output);
    auto* cursor = *reinterpret_cast<const char* volatile*>(&text);
    do {
        const auto value = *reinterpret_cast<const volatile std::int8_t*>(cursor);
        cursor = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
        auto* file = *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream);
        auto* result = rts_formatter_character_10018b9a(value, file, total);
        if (*reinterpret_cast<volatile std::int32_t*>(total) == -1)
            return reinterpret_cast<std::uintptr_t>(result);
        const auto previous = static_cast<std::int32_t>(remaining);
        --remaining;
        if (previous <= 0) return static_cast<std::uint32_t>(previous);
    } while (true);
}

}
