#include "../platform/ptr32.h"
#include "lap_time_menu.h"
#include "layout_text_methods.h"
#include "../core/application.h"
#include <cstdarg>
#include <cstring>
#include <windows.h>

namespace nr2003::menus {

// Main 005F9900..005F99D4.
std::uint32_t __cdecl format_lap_localized_005f9900(
    void* catalog, std::uint32_t resource_id, std::uint16_t* output, std::uint32_t capacity, ...) {
    if (output == nullptr) return 0;
    if (resource_id == 0) {
        *output = 0;
        return 1u;
    }

    char template_buf[0x1100];
    if (load_lap_localized_bytes_005f9820(catalog, nullptr, resource_id, template_buf,
            static_cast<std::int32_t>(capacity)) == 0) {
        return 0;
    }

    std::uint32_t ok = 0;
    char* formatted = nullptr;
    va_list args;
    va_start(args, capacity);
    const DWORD count = FormatMessageA(0x500u, template_buf, resource_id, 0u,
        reinterpret_cast<LPSTR>(&formatted), capacity - 1u, &args);
    va_end(args);

    if (count > 0 && formatted != nullptr) {
        widen_lap_bytes_005faa20(output, reinterpret_cast<const std::uint8_t*>(formatted),
            static_cast<std::int32_t>(std::strlen(formatted)));
        ok = 1u;
    }

    LocalFree(formatted);
    if (ok == 0) *output = 0;
    return ok;
}

// Main 005F9820..005F98F8.
std::uint32_t __fastcall load_lap_localized_bytes_005f9820(
    void*, void*, std::uint32_t resource_id, char* output, std::int32_t capacity) {
    if (output == nullptr) return 0;
    if (resource_id == 0) {
        *output = '\0';
        return 1u;
    }

    char buffer[0x1100];
    int length = LoadStringA(static_cast<HINSTANCE>(core::application_instance_005f50c0()),
        resource_id, buffer, capacity);
    if (length == 0) {
        if (layout_missing_text_enabled_00f72795 == 0) {
            *output = '\0';
            return 0;
        }
        std::strcpy(buffer, reinterpret_cast<const char*>(layout_missing_text_00755dec));
        length = static_cast<int>(std::strlen(buffer));
    }

    if (length > 0) {
        std::strcpy(output, buffer);
        output[std::strlen(buffer)] = '\0';
        return 1u;
    }
    *output = '\0';
    return 0;
}

// Separate cursors leave the original public pointer words untouched.
#pragma optimize("", off)
std::uint32_t __cdecl widen_lap_bytes_005faa20(std::uint16_t* volatile output, const std::uint8_t* volatile source, std::int32_t volatile limit) {
    auto* next = source;
    auto* target = output;
    auto current = *reinterpret_cast<const volatile std::uint8_t*>(next);
    if (current) {
        const auto maximum = limit;
        std::int32_t count = 0;
        while (count < maximum) {
            const auto value = *reinterpret_cast<const volatile std::uint8_t*>(next);
            current = *reinterpret_cast<const volatile std::uint8_t*>(next + 1);
            *reinterpret_cast<volatile std::uint16_t*>(target) = value;
            ++target;
            ++next;
            ++count;
            if (!current) break;
        }
    }
    *reinterpret_cast<volatile std::uint16_t*>(target) = 0;
    return nr::platform::ptr_to_u32(next);
}
#pragma optimize("", on)

} // namespace nr2003::menus
