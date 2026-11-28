#include "dxg_scene_effect.h"
#include "dxg_renderer_dispatch.h"

#include "runtime/rts.h"

#include <cstring>

namespace nr::graphics {

extern const DxgRendererDispatch<1> dxg_texture_record_table_10097010;
int __cdecl dxg_crt_sscanf_100860fe(const char*, const char*, ...);
std::uint32_t __fastcall load_dxg_texture_record_10018840(void*, void*, const char*, PapyFile*,
                                                         std::uint8_t, std::uint8_t, std::uint8_t);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

template<class T> T load(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}

template<class T> void store(void* object, std::size_t offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}

template<class Call> Call method(const void* object, std::size_t offset) {
    return load<Call>(load<const void*>(object, 0), offset);
}

// 1003958F..100395C0: initialize only the fields written by the inline constructor.
void initialize_texture_record(void* texture) {
    store(texture, 4, Word{1});
    for (unsigned offset = 8; offset <= 0x18; offset += 4) store(texture, offset, Word{0});
    store(texture, 0x24, std::uint16_t{1});
    store(texture, 0x26, std::uint16_t{1});
    store(texture, 0x28, Word{0});
    store(texture, 0x30, Word{0});
    store(texture, 0x34, Byte{0});
    store(texture, 0x35, Word{0});
    store(texture, 0x3d, Word{0});
    store(texture, 0x41, Byte{0});
    store(texture, 0, &dxg_texture_record_table_10097010);
}

// 10039540: only the group head owns a texture reference.
Byte __fastcall bind_record_texture_10039540(DxgSceneEffectRecord* record) {
    if (!record->group_head) return 1;
    record->resource = nullptr;
    void* texture;
    if (!::_memAlloc(&texture, 0x42) || !texture) return 0;
    initialize_texture_record(texture);

    PapyFile* file;
    if (::libfileOpenRead(&file, record->name)) {
        if (load_dxg_texture_record_10018840(texture, nullptr, record->name, file, 0, 0, 1)) {
            auto* const renderer = dxg_active_renderer_100b5aa0;
            void* reference = nullptr;
            using Bind = Word (__thiscall*)(DxgRenderer*, void**, void*, Word);
            if (method<Bind>(renderer, 0xf4)(renderer, &reference, texture, 1)) {
                record->resource = reference ? static_cast<Byte*>(reference) - 0x34 : nullptr;
            }
        }
        ::fileClose(file);
    }

    const Word remaining = load<Word>(texture, 4) - 1;
    store(texture, 4, remaining);
    if (static_cast<std::int32_t>(remaining) <= 0) {
        using Delete = void* (__thiscall*)(void*, Word);
        method<Delete>(texture, 0)(texture, 1);
    }
    return record->resource != nullptr;
}
}

// 100392C0: change directory, load the text, then bind records in group order.
void __fastcall dxg_scene_load_effects_100392c0(DxgSceneEffect* effect) {
    if (!::fileChDir(::fileGetHomeDir()) || !::fileChDir("effects")) return;
    PapyFile* file;
    if (!::libfileOpenRead(&file, "sunfx.txt")) return;
    const unsigned long size = ::fileSize(file);
    if (!size) {
        ::fileClose(file);
        return;
    }

    void* storage;
    // Native leaves the file open if allocation fails or returns no storage.
    if (!::_memAlloc(&storage, size) || !storage) return;
    // Native scans the reported size even if the read fails. It adds no terminator.
    ::_fileReadExact(file, storage, size);
    ::fileClose(file);
    auto* const text = static_cast<char*>(storage);
    const auto length = static_cast<std::int32_t>(size);
    std::int32_t cursor = 0;
    if (const auto* flags = dxg_scene_read_effect_line_10039170(effect, nullptr, text, &cursor, length)) {
        int reverse_order = 0;
        dxg_crt_sscanf_100860fe(flags, "%d", &reverse_order);
        effect->reverse_draw_order = reverse_order != 0;
        if (const auto* count = dxg_scene_read_effect_line_10039170(effect, nullptr, text, &cursor, length)) {
            dxg_crt_sscanf_100860fe(count, "%d", &effect->record_count);
            if (effect->record_count > 16) effect->record_count = 16;
            method<void (__thiscall*)(DxgSceneEffect*)>(effect, 0x50)(effect);
            if (effect->records) {
                std::int32_t parsed = 0;
                while (parsed < effect->record_count) {
                    const auto* line = dxg_scene_read_effect_line_10039170(effect, nullptr, text, &cursor, length);
                    if (!line) break;
                    if (dxg_scene_parse_record_100394d0(&effect->records[parsed], nullptr, line)) ++parsed;
                }
                effect->record_count = parsed;
                dxg_scene_group_records_10039200(effect);
                for (auto* record = effect->first_record; record; record = record->next)
                    bind_record_texture_10039540(record);
            }
        }
    }
    ::_memFree(storage);
}

} // namespace nr::graphics
