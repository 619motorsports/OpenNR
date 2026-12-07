#include "../platform/msvc_alias.h"
#include "ogl_texture_dimensions.h"
#include "ogl_texture_budget.h"
#include "ogl_framebuffer.h"
#include <GL/gl.h>
#include "ogl_texture_create.h"
#include "ogl_texture_upload.h"
#include "ogl_texture_convert.h"
#include "ogl_texture_pressure.h"
#include "ogl_texture_refresh.h"
#include "ogl_texture_residency.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_startup_fallback.h"
#include <intrin.h>
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"
#include <Windows.h>

// === src/graphics/ogl_texture_locale_locks.cpp ===
namespace nr::graphics {

NR_ASSERT_LAYOUT_32((sizeof(CRITICAL_SECTION) == 0x18), "");

// rend_ogl.dll 1005B7E6..1005B846, 97 bytes. Recheck the slot under lock 17 before publication.
__declspec(noinline) void __cdecl lock_ogl_locale_1005b7e6(int index) {
    auto* slot = reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(ogl_lock_table_100728a0)
        + static_cast<std::uint32_t>(index) * 4u);
    if (*slot == nullptr) {
        auto* allocated = allocate_ogl_crt_heap_1005aea9(0x18);
        if (!allocated) ogl_amsg_exit_1005a5ba(17);
        lock_ogl_locale_1005b7e6(17);
        if (*slot == nullptr) {
            InitializeCriticalSection(static_cast<CRITICAL_SECTION*>(allocated));
            *slot = allocated;
        } else {
            free_ogl_crt_heap_100618c5(allocated);
        }
        unlock_ogl_locale_1005b847(17);
    }
    EnterCriticalSection(static_cast<CRITICAL_SECTION*>(*slot));
}

// rend_ogl.dll 1005B847..1005B85B, 21 bytes. Read the actual slot before the Windows call.
__declspec(noinline) void __cdecl unlock_ogl_locale_1005b847(int index) {
    auto* slot = reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(ogl_lock_table_100728a0)
        + static_cast<std::uint32_t>(index) * 4u);
    LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(*slot));
}

}

// === src/graphics/ogl_texture_exit_list.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10059555..100595D2, 126 bytes. Capture the public callback after heap callbacks.
OglExitCallback __cdecl append_ogl_exit_callback_10059555(OglExitCallback volatile callback_home) {
    auto& begin = *reinterpret_cast<OglExitCallback* volatile*>(&ogl_exit_list_begin_10195530);
    auto& current = *reinterpret_cast<OglExitCallback* volatile*>(&ogl_exit_list_current_1019552c);
    lock_ogl_exit_list_10059a2e();
    const auto capacity = size_ogl_crt_heap_1005adbb(begin);
    auto* previous = begin;
    auto* cursor = current;
    const auto required = reinterpret_cast<std::uintptr_t>(cursor)
        - reinterpret_cast<std::uintptr_t>(previous) + 4u;
    if (capacity < required) {
        const auto expanded = size_ogl_crt_heap_1005adbb(previous) + 16u;
        auto* resized = resize_ogl_crt_heap_1005aa8c(begin, expanded);
        if (!resized) {
            unlock_ogl_exit_list_10059a37();
            return nullptr;
        }
        const auto old_cursor = reinterpret_cast<std::uintptr_t>(current);
        const auto old_begin = reinterpret_cast<std::uintptr_t>(begin);
        const auto offset = old_cursor - old_begin;
        begin = static_cast<OglExitCallback*>(resized);
        // Native SAR then scaled LEA discards the low two offset bits.
        cursor = reinterpret_cast<OglExitCallback*>(reinterpret_cast<std::uintptr_t>(resized) + (offset & ~3u));
        current = cursor;
    }
    const auto callback = callback_home;
    *reinterpret_cast<OglExitCallback volatile*>(cursor) = callback;
    current = reinterpret_cast<OglExitCallback*>(reinterpret_cast<std::uintptr_t>(current) + 4u);
    unlock_ogl_exit_list_10059a37();
    return callback;
}

// rend_ogl.dll 10059A2E..10059A36, 9 bytes. Callers discard the locale helper's result.
__declspec(noinline) void __cdecl lock_ogl_exit_list_10059a2e() {
    lock_ogl_locale_1005b7e6(13);
}

// rend_ogl.dll 10059A37..10059A3F, 9 bytes. Callers discard the locale helper's result.
__declspec(noinline) void __cdecl unlock_ogl_exit_list_10059a37() {
    unlock_ogl_locale_1005b847(13);
}

}

// === src/graphics/ogl_texture_key.cpp ===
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
std::uint32_t __fastcall set_ogl_texture_image_key_100369e0(void* self, void* edx, const void* image) {
    const char* key = *reinterpret_cast<const char* const*>(static_cast<const std::uint8_t*>(image) + 8);
    return set_ogl_texture_key_10036a00(self, edx, key);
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
#pragma optimize("", on)
