#include "ogl_material_lifetime.h"
#include <intrin.h>
namespace nr::graphics {
// rend_ogl.dll 10028910..10028A14.
#pragma runtime_checks("", off)
#pragma optimize("", off)
void __fastcall destroy_ogl_material_10028910(void* self, void*) {
    using Word = std::uint32_t;
    auto* const object = static_cast<volatile Word*>(self);
    object[0] = reinterpret_cast<Word>(ogl_material_table_10066760);
    object[2] = reinterpret_cast<Word>(ogl_material_link_table_10066758);
    object[11] = reinterpret_cast<Word>(ogl_material_shader_table_10066754);
    object[13] = reinterpret_cast<Word>(ogl_material_property_table_1006673c);
    for (unsigned i = 14; i != 23; ++i) {
        release_ogl_object_100060a0(reinterpret_cast<void*>(object[i]));
        object[i] = 0;
    }
    const auto auxiliary = object[23];
    if (auxiliary != 0) {
        if (*reinterpret_cast<const volatile Word*>(auxiliary + 4u) == 1u &&
            *reinterpret_cast<const volatile Word*>(ogl_material_cache_100dc384) != 0) {
            const auto root = *reinterpret_cast<const volatile Word*>(ogl_material_cache_100dc384 + 12);
            Word key[2];
            key[0] = auxiliary;
            const auto payload = *reinterpret_cast<const volatile Word*>(root + 20u);
            key[1] = payload;
            void* output;
            auto* const node = *find_ogl_material_cache_1002e460(ogl_material_cache_100dc384,
                reinterpret_cast<void*>(payload), &output, key);
            if (node != ogl_material_cache_100dc384 + 4) {
                if (*reinterpret_cast<const volatile Word*>(ogl_material_cache_100dc384) != 0) {
                    next_ogl_named_node_1002ddc0(node);
                    const auto count = *reinterpret_cast<const volatile Word*>(ogl_material_cache_100dc384);
                    *reinterpret_cast<volatile Word*>(ogl_material_cache_100dc384) = count - 1u;
                    remove_ogl_node_10057dce(ogl_material_cache_100dc384 + 4, nullptr, node);
                    auto* const fields = static_cast<volatile Word*>(node);
                    fields[2] = 0;
                    fields[3] = 0;
                    fields[1] = 0;
                    get_ogl_material_allocator_1002e7a0();
                    get_ogl_material_allocator_1002e7a0();
                    ogl_mem_free_10057d08(node);
                } else {
                    void* end;
                    end_ogl_texture_cache_10006140(ogl_material_cache_100dc384, nullptr, &end);
                }
            }
        }
        auto* const live_auxiliary = reinterpret_cast<void*>(object[23]);
        const auto table = *static_cast<const volatile Word*>(live_auxiliary);
        using Release = void (__thiscall*)(void*);
        const auto release = reinterpret_cast<Release>(*reinterpret_cast<const volatile Word*>(table + 4u));
        release(live_auxiliary);
    }
    object[23] = 0;
    object[11] = reinterpret_cast<Word>(ogl_pool_table_10065ef4);
    object[0] = reinterpret_cast<Word>(ogl_pool_table_100658bc);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// rend_ogl.dll 1002DD60..1002DD81.
#pragma runtime_checks("", off)
#pragma optimize("", off)
void* __fastcall delete_ogl_material_aux_1002dd60(void* self, void*, std::uint32_t) {
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    destroy_ogl_material_aux_10028a20(self, nullptr);
    if ((*flag & 1u) != 0 && self != nullptr) ogl_mem_free_10057d08(self);
    return self;
}
// rend_ogl.dll 1002DD90..1002DDB1.
void* __fastcall delete_ogl_material_1002dd90(void* self, void*, std::uint32_t) {
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    destroy_ogl_material_10028910(self, nullptr);
    if ((*flag & 1u) != 0 && self != nullptr) ogl_mem_free_10057d08(self);
    return self;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// rend_ogl.dll 1002DA00, 21 bytes; retain original public words and callback frames.
__declspec(naked) void* __cdecl create_ogl_material_reader_1002da00(void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_1002da00:
        mov eax, dword ptr [esp + 0ch]
    loc_1002da04:
        mov ecx, dword ptr [esp + 08h]
    loc_1002da08:
        mov dword ptr [esp + 0ch], eax
    loc_1002da0c:
        mov dword ptr [esp + 08h], ecx
    loc_1002da10:
        jmp create_ogl_material_100282e0
    }
}
// rend_ogl.dll 10028A20..10028A63.
#pragma runtime_checks("", off)
#pragma optimize("gs", on)
void __fastcall destroy_ogl_material_aux_10028a20(void* self, void*) {
    using Word = std::uint32_t;
    const Word base = reinterpret_cast<Word>(self);
    const Word initial_count = *reinterpret_cast<const volatile Word*>(base + 0x1cu);
    *reinterpret_cast<volatile Word*>(base) = reinterpret_cast<Word>(ogl_material_aux_table_10066730);
    if (static_cast<std::int32_t>(initial_count) > 0) {
        Word index = 0;
        Word cursor = base + 8u;
        Word limit;
        do {
            const Word child = *reinterpret_cast<const volatile Word*>(cursor);
            if (child != 0) {
                const Word table = *reinterpret_cast<const volatile Word*>(child);
                using Release = void (__thiscall*)(void*);
                const auto release = reinterpret_cast<Release>(
                    *reinterpret_cast<const volatile Word*>(table + 4u));
                release(reinterpret_cast<void*>(child));
                *reinterpret_cast<volatile Word*>(cursor) = 0;
            }
            limit = *reinterpret_cast<const volatile Word*>(base + 0x1cu);
            index += 1u;
            cursor += 4u;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(limit));
    }
    *reinterpret_cast<volatile Word*>(base + 0x1cu) = 0;
    destroy_ogl_named_base_10005f60(self);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
