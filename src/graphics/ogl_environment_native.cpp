#include "ogl_environment.h"

namespace nr::graphics {
// rend_ogl.dll 1005F17C, 306 bytes.
char* __cdecl retrieve_ogl_environment_1005f17c() {
    WCHAR* wide = nullptr;
    char* ansi = nullptr;
    const auto mode = ogl_environment_api_1017ab4c;
    if (mode == 0) {
        wide = GetEnvironmentStringsW();
        if (wide) ogl_environment_api_1017ab4c = 1;
        else {
            ansi = GetEnvironmentStringsA();
            if (!ansi) return nullptr;
            ogl_environment_api_1017ab4c = 2;
        }
    } else if (mode != 1 && mode != 2) return nullptr;

    if (wide || mode == 1) {
        if (!wide) {
            wide = GetEnvironmentStringsW();
            if (!wide) return nullptr;
        }
        const auto start = reinterpret_cast<std::uintptr_t>(wide);
        auto cursor = start;
        if (ogl_heap_field<std::uint16_t>(reinterpret_cast<void*>(cursor), 0) != 0) {
            do {
                do { cursor += 2; }
                while (ogl_heap_field<std::uint16_t>(reinterpret_cast<void*>(cursor), 0) != 0);
                cursor += 2;
            } while (ogl_heap_field<std::uint16_t>(reinterpret_cast<void*>(cursor), 0) != 0);
        }
        const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int32_t>(cursor - start) >> 1) + 1);
        const int bytes = WideCharToMultiByte(0, 0, wide, count, nullptr, 0, nullptr, nullptr);
        char* result = nullptr;
        if (bytes != 0) {
            result = static_cast<char*>(allocate_ogl_crt_heap_1005aea9(static_cast<std::uint32_t>(bytes)));
            if (result && WideCharToMultiByte(0, 0, wide, count, result, bytes, nullptr, nullptr) == 0) {
                free_ogl_crt_heap_100618c5(result);
                result = nullptr;
            }
        }
        FreeEnvironmentStringsW(wide);
        return result;
    }
    if (!ansi) {
        ansi = GetEnvironmentStringsA();
        if (!ansi) return nullptr;
    }
    const auto start = reinterpret_cast<std::uintptr_t>(ansi);
    auto cursor = start;
    if (ogl_small_byte(cursor) != 0) {
        do {
            do { ++cursor; } while (ogl_small_byte(cursor) != 0);
            ++cursor;
        } while (ogl_small_byte(cursor) != 0);
    }
    const auto bytes = cursor - start + 1;
    auto* result = static_cast<char*>(allocate_ogl_crt_heap_1005aea9(bytes));
    if (result) copy_ogl_memory_10061590(result, ansi, bytes);
    FreeEnvironmentStringsA(ansi);
    return result;
}
}
