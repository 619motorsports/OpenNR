#include "../platform/msvc_alias.h"
#include "ogl_environment.h"

// === src/graphics/ogl_environment_native.cpp ===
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

// === src/graphics/ogl_environment_initialize.cpp ===
namespace nr::graphics {
// rend_ogl.dll 1005EE76, 185 bytes.
void __cdecl initialize_ogl_environment_1005ee76() {
    if (ogl_multibyte_initialized_10195528 == 0) initialize_ogl_multibyte_10062f73();
    auto cursor = reinterpret_cast<std::uintptr_t>(ogl_environment_block_1017a9cc);
    std::uint32_t count = 0;
    for (;;) {
        const auto first = ogl_small_byte(cursor);
        if (!first) break;
        if (first != '=') ++count;
        cursor += ogl_strlen_1005d2d0(reinterpret_cast<const char*>(cursor)) + 1;
    }
    auto slots = reinterpret_cast<std::uintptr_t>(allocate_ogl_crt_heap_1005aea9(count * 4 + 4));
    ogl_environment_vector_1017a9a0 = reinterpret_cast<char**>(slots);
    if (!slots) ogl_amsg_exit_1005a5ba(9);
    cursor = reinterpret_cast<std::uintptr_t>(ogl_environment_block_1017a9cc);
    while (ogl_small_byte(cursor) != 0) {
        const auto bytes = ogl_strlen_1005d2d0(reinterpret_cast<const char*>(cursor)) + 1;
        if (ogl_small_byte(cursor) != '=') {
            auto* entry = static_cast<char*>(allocate_ogl_crt_heap_1005aea9(bytes));
            ogl_heap_field<char*>(reinterpret_cast<void*>(slots), 0) = entry;
            if (!entry) ogl_amsg_exit_1005a5ba(9);
            ogl_strcpy_1005fed0(ogl_heap_field<char*>(reinterpret_cast<void*>(slots), 0), reinterpret_cast<const char*>(cursor));
            slots += 4;
        }
        cursor += bytes;
    }
    free_ogl_crt_heap_100618c5(ogl_environment_block_1017a9cc);
    ogl_environment_block_1017a9cc = nullptr;
    ogl_small_word(slots) = 0;
    ogl_environment_initialized_10195524 = 1;
}

// rend_ogl.dll 10062F73, 28 bytes.
void __cdecl initialize_ogl_multibyte_10062f73() {
    if (ogl_multibyte_initialized_10195528 == 0) {
        set_ogl_multibyte_codepage_10062b9b(-3);
        ogl_multibyte_initialized_10195528 = 1;
    }
}
}

// === src/graphics/ogl_environment_data.cpp ===
namespace nr::graphics {
volatile std::uint32_t ogl_environment_api_1017ab4c = 0;
char* volatile ogl_environment_block_1017a9cc = nullptr;
char** volatile ogl_environment_vector_1017a9a0 = nullptr;
volatile std::uint32_t ogl_environment_initialized_10195524 = 0;
volatile std::uint32_t ogl_multibyte_initialized_10195528 = 0;
NR_ASSERT_LAYOUT_32((sizeof(char*) == 4), "");
}
