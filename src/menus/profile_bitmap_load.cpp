#include "application_profile.h"
#include "../core/crt_locale.h"
#include "../core/crt_formatted_output.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00611F50..00612036.
__declspec(noinline) void* __fastcall load_bitmap_name_00611f50(ResourceManager* manager, void*, const char* name) {
    struct Capture { ResourceManager* manager; const char* name; std::uint32_t index, extension; };
    volatile Capture saved;
    saved.manager = manager;
    saved.name = name;
    if (!saved.name || !*reinterpret_cast<const volatile char*>(saved.name)) return nullptr;
    char buffer[256];
    buffer[0] = *reinterpret_cast<volatile std::uint8_t*>(bitmap_name_initial_00f72935);
    for (std::uint32_t i = 1; i < 256; ++i) reinterpret_cast<volatile char*>(buffer)[i] = 0;
    saved.extension = 0;
    saved.index = 0;
    std::uint32_t length = 0;
    while (reinterpret_cast<const volatile char*>(saved.name)[length]) ++length;
    while (saved.index < length) {
        auto value = reinterpret_cast<const volatile std::uint8_t*>(saved.name)[saved.index];
        auto lower = static_cast<char>(core::lower_char_006c6254(value));
        reinterpret_cast<volatile char*>(buffer)[saved.index] = lower;
        if (lower == '.') saved.extension = saved.index;
        ++saved.index;
        length = 0;
        while (reinterpret_cast<const volatile char*>(saved.name)[length]) ++length;
    }
    reinterpret_cast<volatile char*>(buffer)[saved.index] = 0;
    if (!saved.extension) {
        char* end = buffer;
        while (*reinterpret_cast<volatile char*>(end)) ++end;
        auto word = *reinterpret_cast<const volatile std::uint32_t*>(bitmap_extension_word_007565ac);
        auto tail = *reinterpret_cast<const volatile std::uint8_t*>(bitmap_extension_tail_007565b0);
        *reinterpret_cast<volatile std::uint32_t*>(end) = word;
        *reinterpret_cast<volatile std::uint8_t*>(end + 4) = tail;
    }
    auto* resource = saved.manager->load_00612160(bitmap_directory_007565b4, buffer);
    if (!resource || field<std::uint32_t>(resource, 8) == 1) return resource;
    saved.manager->release_00612950(resource);
    return nullptr;
}

// NR2003.exe 006146A0..00614741.
__declspec(noinline) std::uint8_t __fastcall load_profile_image_006146a0(void*, void*, void** output, void** raw_output, const char* name, std::uint32_t suffix_word) {
    if (!output) return 0;
    if (!name || !*reinterpret_cast<const volatile char*>(name)) return 0;
    const std::int32_t suffix = static_cast<std::int8_t>(suffix_word & 0xffu);
    if (!suffix) return 0;
    char buffer[32];
    core::format_006c4f81(buffer, image_suffix_format_007565fc, name, suffix);
    auto* manager = resource_manager_00611db0();
    auto* resource = load_bitmap_name_00611f50(manager, nullptr, buffer);
    *output = resource;
    if (!resource) return 0;
    if (!raw_output) return 1;
    auto* raw = field<void*>(resource, 0xC);
    const auto height = bitmap_height_0061a8d0(raw);
    const auto width = bitmap_width_0061a8c0(raw);
    return store_profile_bitmap_0061aa20(raw_output, raw, 0, 0, width, height) != 0;
}
}
