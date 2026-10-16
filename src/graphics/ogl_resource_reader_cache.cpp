#include "ogl_resource_reader_cache.h"

namespace nr::graphics {

// rend_ogl.dll 10006090, 6 bytes. The registry owner remains undefined.
void* __cdecl get_ogl_resource_reader_registry_10006090() {
    return ogl_resource_reader_registry_10075c5c;
}

// rend_ogl.dll 10006150, 67 bytes. Keep the unsigned key and late output-word read.
void** __fastcall find_ogl_resource_reader_10006150(void* tree, void*, void**, const void*) {
    auto* node = ogl_frame_field<void*>(tree, 12);
    void* candidate = nullptr;
    if (node != nullptr) {
        const void* source;
        __asm {
            mov eax, dword ptr [ebp + 0x0c]
            mov source, eax
        }
        const auto key = ogl_frame_field<std::uint32_t>(const_cast<void*>(source), 0);
        do {
            if (ogl_frame_field<std::uint32_t>(node, 16) < key) node = ogl_frame_field<void*>(node, 12);
            else {
                candidate = node;
                node = ogl_frame_field<void*>(node, 8);
            }
        } while (node != nullptr);
        if (candidate != nullptr && key >= ogl_frame_field<std::uint32_t>(candidate, 16)) {
            void** output;
            __asm {
                mov eax, dword ptr [ebp + 0x08]
                mov output, eax
            }
            ogl_frame_field<void*>(output, 0) = candidate;
            return output;
        }
    }
    void** output;
    __asm {
        mov eax, dword ptr [ebp + 0x08]
        mov output, eax
    }
    ogl_frame_field<void*>(output, 0) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4u);
    return output;
}

// rend_ogl.dll 10005F70, 284 bytes. Search and insertion overwrite the actual incoming first word.
__declspec(noinline) void* __cdecl acquire_ogl_resource_reader_10005f70(void*, std::uint32_t, std::uint32_t) {
    void* reader;
    void** output;
    __asm {
        mov eax, dword ptr [ebp + 0x08]
        mov reader, eax
        lea eax, [ebp + 0x08]
        mov output, eax
    }
    using Name = const char* (__thiscall*)(void*);
    const auto table = ogl_frame_field<void*>(reader, 0);
    const auto name_method = ogl_frame_field<Name>(table, 4);
    const auto name = name_method(reader);
    struct Pair { void* key; void* value; } pair;
    static_assert(sizeof(Pair) == 8);
    void* found;
    if (ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 0) != 0) {
        auto* root = ogl_frame_field<void*>(ogl_resource_reader_cache_10075c44, 12);
        pair.key = reader;
        pair.value = ogl_frame_field<void*>(root, 20);
        found = ogl_frame_field<void*>(find_ogl_resource_reader_10006150(
            ogl_resource_reader_cache_10075c44, nullptr, output, &pair), 0);
    } else {
        found = ogl_frame_field<void*>(end_ogl_texture_cache_10006140(
            ogl_resource_reader_cache_10075c44, nullptr, output), 0);
    }
    auto* sentinel = ogl_resource_reader_cache_10075c44 + 4;
    if (found != sentinel) {
        auto* object = ogl_frame_field<void*>(found, 20);
        add_reference_ogl_object_100060d0(object);
        return object;
    }
    auto* entry = ogl_frame_field<void*>(get_ogl_resource_reader_registry_10006090(), 0);
    while (entry != nullptr) {
        auto* registered = ogl_frame_field<const char*>(entry, 4);
        auto* cursor = name;
        bool equal;
        for (;;) {
            const auto first = ogl_frame_field<std::uint8_t>(const_cast<char*>(cursor), 0);
            const auto other = ogl_frame_field<std::uint8_t>(const_cast<char*>(registered), 0);
            if (first != other) { equal = false; break; }
            if (first == 0) { equal = true; break; }
            const auto second = ogl_frame_field<std::uint8_t>(const_cast<char*>(cursor), 1);
            const auto next = ogl_frame_field<std::uint8_t>(const_cast<char*>(registered), 1);
            if (second != next) { equal = false; break; }
            cursor += 2;
            registered += 2;
            if (second == 0) { equal = true; break; }
        }
        if (equal) {
            std::uint32_t second;
            std::uint32_t third;
            __asm {
                mov eax, dword ptr [ebp + 0x10]
                mov third, eax
                mov eax, dword ptr [ebp + 0x0c]
                mov second, eax
            }
            using Create = void* (__cdecl*)(void*, std::uint32_t, std::uint32_t);
            const auto create = ogl_frame_field<Create>(entry, 8);
            auto* object = create(reader, second, third);
            if (object == nullptr) return nullptr;
            pair.key = reader;
            pair.value = object;
            if (ogl_frame_field<void*>(insert_ogl_resource_reader_100061a0(
                    ogl_resource_reader_cache_10075c44, nullptr, output, &pair), 0) != sentinel) return object;
            release_ogl_object_100060a0(object);
            return nullptr;
        }
        entry = ogl_frame_field<void*>(entry, 0);
    }
    return nullptr;
}

}
