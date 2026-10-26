#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10066ee4; adjacent 0x10066ee8 contains float data.
void* ogl_texture_key_table_10066ee4[1] = {
    reinterpret_cast<void*>(&destroy_ogl_texture_key_10036ca0),
};

// rend_ogl.dll 100369D0..100369DF, 16 bytes. Clear text before publishing the table.
__declspec(noinline) void* __fastcall initialize_ogl_texture_key_100369d0(void* object) {
    auto* key = static_cast<volatile OglTextureKey*>(object);
    key->text = nullptr;
    key->table = ogl_texture_key_table_10066ee4;
    return object;
}

// rend_ogl.dll 0x100369e0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall set_ogl_texture_image_key_100369e0(void*, void*, const void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        MOV EAX,dword ptr [EAX + 08h]
        MOV dword ptr [ESP + 04h],EAX
        JMP set_ogl_texture_key_10036a00
    }
}

// rend_ogl.dll 10036A00..10036A53, 84 bytes. Allocate through the original public text word.
__declspec(noinline) std::uint32_t __fastcall set_ogl_texture_key_10036a00(void* object, void*, const char* volatile text_home) {
    auto* source = reinterpret_cast<const volatile std::uint8_t*>(text_home);
    auto* scan = source;
    std::uint32_t remaining = 0xFFFFFFFFu;
    do {
        const auto byte = *scan;
        ++scan;
        --remaining;
        if (byte == 0) break;
    } while (remaining != 0);
    const auto allocated = ogl_mem_allocate_10057d0e(
        reinterpret_cast<void**>(const_cast<char**>(&text_home)), ~remaining);
    const auto candidate = text_home;
    auto* destination = allocated != 0 ? const_cast<char*>(candidate) : nullptr;
    static_cast<volatile OglTextureKey*>(object)->text = destination;
    if (!destination) return 0;
    auto* written = reinterpret_cast<volatile std::uint8_t*>(destination);
    for (;;) {
        const auto byte = *source;
        *written = byte;
        ++source;
        ++written;
        if (byte == 0) break;
    }
    return 1;
}

// rend_ogl.dll 10036AA0..10036AC1, 34 bytes. Free the captured text, then clear the field.
__declspec(noinline) void __fastcall dispose_ogl_texture_key_10036aa0(void* object) {
    auto* key = static_cast<volatile OglTextureKey*>(object);
    auto* text = key->text;
    key->table = ogl_texture_key_table_10066ee4;
    if (text) ogl_mem_free_10057d08(text);
    key->text = nullptr;
}

// rend_ogl.dll 10037100..1003712D, 46 bytes. Read the public payload word after the setter.
void* __fastcall copy_ogl_texture_record_10037100(void* destination, void*,
    const void* source, const void* volatile payload_home) {
    const auto text = static_cast<const volatile OglTextureKey*>(source)->text;
    auto* record = static_cast<volatile OglTextureRecord*>(destination);
    record->key.text = nullptr;
    record->key.table = ogl_texture_key_table_10066ee4;
    set_ogl_texture_key_10036a00(destination, nullptr, text);
    const auto payload = payload_home;
    record->texture = *reinterpret_cast<void* const volatile*>(payload);
    return destination;
}

// rend_ogl.dll 10036CA0..10036CC1, 34 bytes. Read the deleting flag only after disposal.
#pragma optimize("g",off)
__declspec(noinline) void* __fastcall destroy_ogl_texture_key_10036ca0(
    void* object, void*, std::uint32_t volatile flags_home) {
    dispose_ogl_texture_key_10036aa0(object);
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
    if ((flags & 1u) != 0 && object) ogl_mem_free_10057d08(object);
    return object;
}
#pragma optimize("",on)

}
