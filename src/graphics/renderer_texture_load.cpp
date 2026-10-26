#include "renderer_texture_cache.h"
#include "menus/bff_input.h"
#include "core/task_thread.h"
#include <intrin.h>

using nr2003::core::copy_n_006c4b00;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86.
#endif

namespace nr2003::menus {

#pragma runtime_checks("", off)
// NR2003.exe 005E2B30..005E2DEF, 704 bytes. Keep actual flag homes and late cache payloads.
__declspec(noinline) std::uint32_t __fastcall load_texture_descriptor_005e2b30(
    void* object, void* inherited_edx, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<Byte*>(object);
    auto* cache = reinterpret_cast<Byte*>(&texture_cache_state_00f6e468);
    auto* renderer = *static_cast<void* volatile*>(&renderer_00f5e874);
    if (renderer) {
        auto* table = *reinterpret_cast<void** volatile*>(renderer);
        using Query = Byte (__fastcall*)(void*, void*);
        const auto query = *reinterpret_cast<Query volatile*>(reinterpret_cast<Byte*>(table) + 0x104);
        if (query(renderer, inherited_edx) == 0)
            *reinterpret_cast<volatile Byte*>(homes + 1) = 1;
    }
    void* volatile temporary;
    Byte* image = nullptr;
    if (_memAlloc(const_cast<void**>(&temporary), 0x42) != 0) {
        image = static_cast<Byte*>(temporary);
        if (image) {
            *reinterpret_cast<volatile Word*>(image + 8) = 0;
            *reinterpret_cast<volatile Word*>(image + 4) = 1;
            for (Word offset = 0xC; offset <= 0x18; offset += 4)
                *reinterpret_cast<volatile Word*>(image + offset) = 0;
            *reinterpret_cast<volatile std::uint16_t*>(image + 0x24) = 1;
            *reinterpret_cast<volatile std::uint16_t*>(image + 0x26) = 1;
            *reinterpret_cast<volatile Word*>(image + 0x28) = 0;
            *reinterpret_cast<volatile Word*>(image + 0x30) = 0;
            *reinterpret_cast<volatile Byte*>(image + 0x34) = 0;
            *reinterpret_cast<volatile Word*>(image + 0x35) = 0;
            *reinterpret_cast<volatile Word*>(image + 0x3D) = 0;
            *reinterpret_cast<volatile Byte*>(image + 0x41) = 0;
            *reinterpret_cast<void** volatile*>(image) = texture_image_table_006f85d8;
        }
    }
    *reinterpret_cast<void* volatile*>(base + 0xC) = image;
    if (!image) return 0;
    const auto opening_name = *reinterpret_cast<const char* volatile*>(base + 0x10);
    PapyFile* volatile file;
    if (libfileOpenRead(reinterpret_cast<::PapyFile**>(const_cast<PapyFile**>(&file)), opening_name) != 1)
        return 0;
    const auto header_name = *reinterpret_cast<const char* volatile*>(base + 0x10);
    auto* header_file = file;
    auto* header = read_texture_header_005e9740(header_file, header_name, 0);
    if (!header) {
        fileClose(reinterpret_cast<::PapyFile*>(file));
        return 0;
    }
    char copied_name[0x100];
    RendererTextureCacheKey record;
    static_assert(offsetof(RendererTextureCacheKey, image) == 0x100);
    copy_n_006c4b00(copied_name, header, 0x100);
    const Word read_flags = homes[1];
    const auto read_name = *reinterpret_cast<const char* volatile*>(base + 0x10);
    auto* read_file = file;
    auto* read_image = *reinterpret_cast<void* volatile*>(base + 0xC);
    const Word read_result = read_texture_image_005e9a00(read_image, const_cast<char*>(read_name),
        read_file, read_name, read_flags);
    _memFree(header);
    if (read_result == 1) {
        copy_n_006c4b00(record.filename, copied_name, 0x100);
        record.image = *reinterpret_cast<void* volatile*>(base + 0xC);
        texture_cache_insert_005e4630(cache, const_cast<void**>(&temporary),
            const_cast<void**>(&temporary), &record);
        fileClose(reinterpret_cast<::PapyFile*>(file));
        return 1;
    }
    bool cached = false;
    void* returned_cell;
    if (*reinterpret_cast<const volatile Word*>(cache) != 0) {
        auto* root = *reinterpret_cast<Byte* volatile*>(cache + 0xC);
        auto* key = texture_cache_key_005e4880(&record, nullptr, copied_name, root + 0x110);
        returned_cell = texture_cache_find_005e45b0(cache, const_cast<void**>(&temporary),
            const_cast<void**>(&temporary), static_cast<const char*>(key));
    } else {
        returned_cell = texture_cache_end_005e45a0(cache, nullptr, const_cast<void**>(&temporary));
    }
    auto* selected = *static_cast<Byte* volatile*>(returned_cell);
    if (selected != cache + 4) {
        auto* old_image = *reinterpret_cast<Byte* volatile*>(base + 0xC);
        const Word remaining = *reinterpret_cast<const volatile Word*>(old_image + 4) - 1u;
        *reinterpret_cast<volatile Word*>(old_image + 4) = remaining;
        if (static_cast<std::int32_t>(remaining) <= 0) {
            auto* table = *reinterpret_cast<void** volatile*>(old_image);
            using Destroy = void* (__fastcall*)(void*, void*, Word);
            const auto destroy = *reinterpret_cast<Destroy volatile*>(table);
            destroy(old_image, table, 1);
        }
        auto* replacement = *reinterpret_cast<Byte* volatile*>(selected + 0x110);
        cached = true;
        *reinterpret_cast<void* volatile*>(base + 0xC) = replacement;
        const Word count = *reinterpret_cast<const volatile Word*>(replacement + 4);
        *reinterpret_cast<volatile Word*>(replacement + 4) = count + 1u;
        if (*reinterpret_cast<const volatile Byte*>(homes + 1) == 0) {
            fileClose(reinterpret_cast<::PapyFile*>(file));
            return 1;
        }
        auto* current = *reinterpret_cast<Byte* volatile*>(base + 0xC);
        if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(current + 0x28)) > 0) {
            fileClose(reinterpret_cast<::PapyFile*>(file));
            return 1;
        }
    }
    const Word load_flags = homes[0];
    auto* load_file = file;
    const auto load_name = *reinterpret_cast<const char* volatile*>(base + 0x10);
    auto* load_image = *reinterpret_cast<void* volatile*>(base + 0xC);
    if (load_texture_image_005ea190(load_image, reinterpret_cast<void*>(load_flags), load_name,
            load_file, load_flags, 0, 1) != 1) {
        fileClose(reinterpret_cast<::PapyFile*>(file));
        return 0;
    }
    fileClose(reinterpret_cast<::PapyFile*>(file));
    if (*reinterpret_cast<const volatile Byte*>(homes) == 0) {
        const Word flags = homes[1];
        auto* current = *reinterpret_cast<void* volatile*>(base + 0xC);
        finish_texture_image_005e9f60(current, nullptr, flags);
    }
    if (!cached) {
        copy_n_006c4b00(record.filename, copied_name, 0x100);
        record.image = *reinterpret_cast<void* volatile*>(base + 0xC);
        texture_cache_insert_005e4630(cache, const_cast<void**>(&temporary),
            const_cast<void**>(&temporary), &record);
    }
    return 1;
}
#pragma runtime_checks("", restore)

}
