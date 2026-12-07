#include "../platform/msvc_alias.h"
#include "resource_objects.h"
#include "bff_tree.h"
#include "runtime/rts.h"
#include "core/crt_locale.h"

#include <cstring>

namespace nr2003::menus {

using nr2003::core::lower_char_006c6254;
std::int32_t __cdecl load_stp_005d3ad0(PapyFile*, void**);
std::int32_t __cdecl load_bitmap_005d5670(PapyFile*, void**);
bool __cdecl bind_bitmap_005d3930(void*, void**);
std::int32_t __fastcall read_bff_header_005f9eb0(BffResource*, void*, PapyFile*);
std::int32_t __fastcall read_bff_glyphs_005f9c50(BffResource*, void*, PapyFile*);
std::int32_t __fastcall read_bff_bitmap_005f9f30(BffResource*, void*, PapyFile*);
using nr2003::core::register_exit_006c4f40;
void __cdecl cleanup_bff_allocator_005face0();
extern std::uint8_t bff_allocator_state_00fae8e0[0x2E];

bool __fastcall read_bitmap_0061b6b0(BitmapResource* object, void*, PapyFile* file) {
    if (file == nullptr) return false;
    char path[256]{};
    const char* name = ::fileName(reinterpret_cast<::PapyFile*>(file));
    std::uint32_t extension = 0;
    std::uint32_t index = 0;
    while (index < std::strlen(name)) {
        path[index] = static_cast<char>(lower_char_006c6254(static_cast<unsigned char>(name[index])));
        if (path[index] == '.') extension = index;
        ++index;
    }
    path[index] = '\0';
    void* image;
    std::int32_t loaded;
    if (extension == 0 || std::strncmp(path + extension, ".stp", 5) == 0) {
        loaded = load_stp_005d3ad0(file, &image);
    } else if (std::strncmp(path + extension, ".bmp", 5) == 0) {
        loaded = load_bitmap_005d5670(file, &image);
    } else return false;
    return loaded == 1 && bind_bitmap_005d3930(image, &object->bitmap);
}

std::int32_t __cdecl parse_bff_header_005f9ad0(void* object, unsigned long, unsigned long,
                                            long, ::PapyFile* file) {
    unsigned long id;
    unsigned long type;
    long size;
    if (static_cast<int>(::piffReadChunkHeader(&id, &type, &size, file)) == 0 || id != 0x50464844) return 0;
    return read_bff_header_005f9eb0(static_cast<BffResource*>(object), nullptr, reinterpret_cast<PapyFile*>(file));
}

std::int32_t __cdecl parse_bff_bitmap_005f9b20(void* object, unsigned long, unsigned long,
                                            long, ::PapyFile* file) {
    return read_bff_bitmap_005f9f30(static_cast<BffResource*>(object), nullptr, reinterpret_cast<PapyFile*>(file));
}

std::int32_t __cdecl parse_bff_glyphs_005f9b30(void* object, unsigned long, unsigned long,
                                            long, ::PapyFile* file) {
    unsigned long id;
    unsigned long type;
    long size;
    if (static_cast<int>(::piffReadChunkHeader(&id, &type, &size, file)) == 0 || id != 0x50464744) return 0;
    return read_bff_glyphs_005f9c50(static_cast<BffResource*>(object), nullptr, reinterpret_cast<PapyFile*>(file));
}

struct BffParseEntry {
    unsigned long id;
    std::int32_t (__cdecl* parse)(void*, unsigned long, unsigned long, long, ::PapyFile*);
};

NR_ASSERT_LAYOUT_32((sizeof(BffParseEntry) == 8), "");
BffParseEntry bff_parse_table_00755e2c[3] = {
    {0x50464844, parse_bff_header_005f9ad0},
    {0x50464744, parse_bff_glyphs_005f9b30},
    {0x53544D50, parse_bff_bitmap_005f9b20}
};

bool __fastcall read_bff_005f9fa0(BffResource* object, void*, PapyFile* file) {
    // The original peek output overwrites the incoming file argument.
    unsigned long id = reinterpret_cast<std::uintptr_t>(file);
    unsigned long type;
    long size;
    auto* native_file = reinterpret_cast<::PapyFile*>(file);
    ::piffPeekChunkHeader(&id, &type, &size, native_file);
    if (id == 0x50464E54 && static_cast<int>(::piffParseContainer(object,
        reinterpret_cast<::piffParseList*>(bff_parse_table_00755e2c), 3, native_file)) != 0) {
        object->valid = 1;
        return true;
    }
    if (object->bitmap != nullptr) {
        using Release = void (__thiscall*)(void*);
        auto** table = *static_cast<void***>(object->bitmap);
        reinterpret_cast<Release>(table[1])(object->bitmap);
        object->bitmap = nullptr;
    }
    auto& tree = object->tree;
    while (static_cast<std::int32_t>(tree.count) > 0) {
        auto* node = tree.sentinel.left == nullptr ? &tree.sentinel : bff_minimum_0045b2b0(tree.sentinel.left);
        if (tree.count == 0) break;
        bff_successor_0045b280(node);
        --tree.count;
        tree.sentinel.remove_10012af0(node);
        node->left = nullptr;
        node->right = nullptr;
        node->parent = nullptr;
        auto& guard = bff_allocator_state_00fae8e0[0x2D];
        if ((guard & 1u) == 0) {
            guard |= 1u;
            register_exit_006c4f40(cleanup_bff_allocator_005face0);
            if ((guard & 1u) == 0) {
                guard |= 1u;
                register_exit_006c4f40(cleanup_bff_allocator_005face0);
            }
        }
        ::_memFree(node);
    }
    object->valid = 0;
    return false;
}

}
