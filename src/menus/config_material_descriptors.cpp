#include "../platform/msvc_alias.h"
#include "config_section_data.h"
#include "../runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <intrin.h>

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr2003::menus::config {
void* __fastcall construct_clone_base_0040bb90(void*);
void __fastcall destroy_clone_base_0040bbb0(void*);
bool __fastcall copy_clone_base_0040bc80(void*, void*, void*, void*);
std::uint32_t __fastcall transfer_clone_base_00413290(void*, void*, ::Archive*);
void* __fastcall construct_scene_base_0040bd10(void*);
void __fastcall destroy_scene_base_0040bd20(void*);
std::uint32_t __fastcall transfer_scene_base_004132f0(void*, void*, ::Archive*);
void* __fastcall construct_transform_base_0040bd30(void*);
void __fastcall destroy_transform_base_0040bd50(void*);
bool __fastcall copy_transform_base_0040bd60(void*, void*, void*, void*);
std::uint32_t __fastcall transfer_transform_base_00413350(void*, void*, ::Archive*);
void* __fastcall begin_clone_description_0040bb20(void*, void*, void*, void*);
void __fastcall end_clone_description_0040bb70(void*);
void __fastcall write_config_descriptor_0040bc50(void*, void*, void*);
void* __fastcall dispatch_descriptor_cleanup_0040bc70(void*, void*, void*);
std::int32_t __cdecl print_config_0042519b(const char*, ...);

// EDX is unused. The remaining arguments use the native thiscall stack layout.
struct MaterialDescriptorTable {
    std::uint32_t (__fastcall* transfer)(void*, void*, ::Archive*);
    const char* (__fastcall* name)(void*);
    void* (__fastcall* delete_object)(void*, void*, std::uint32_t);
    void (__fastcall* describe)(void*, void*, void*);
    void* (__fastcall* visit)(void*, void*, void*);
    ::PersistentObject* (__fastcall* clone)(void*, void*, void*);
};
struct TextureDescriptorTable {
    MaterialDescriptorTable common;
    std::uint32_t (__fastcall* load)(void*, void*, std::uint8_t, std::uint8_t);
    std::uint32_t (__fastcall* set_filename)(void*, void*, const char*);
};
NR_ASSERT_LAYOUT_32((sizeof(MaterialDescriptorTable) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(TextureDescriptorTable, load) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(TextureDescriptorTable, set_filename) == 0x1c), "");
NR_ASSERT_LAYOUT_32((sizeof(TextureDescriptorTable) == 0x20), "");

extern const TextureDescriptorTable texture_descriptor_vtable_0042f75c;
extern const MaterialDescriptorTable appearance_descriptor_vtable_0042f77c;
extern const MaterialDescriptorTable shape_descriptor_vtable_0042f794;
extern const MaterialDescriptorTable infinite_light_descriptor_vtable_0042f7ac;
extern const MaterialDescriptorTable point_light_descriptor_vtable_0042f7c4;
extern const MaterialDescriptorTable portal_descriptor_vtable_0042f7dc;
extern const MaterialDescriptorTable progressive_modification_descriptor_vtable_0042f7f4;
extern const MaterialDescriptorTable progressive_mesh_descriptor_vtable_0042f80c;
extern const MaterialDescriptorTable app_node_descriptor_vtable_0042f834;

::PersistentObject* __cdecl create_TextureDescriptor_0040b690();
::PersistentObject* __cdecl create_AppearanceDescriptor_0040b700();
::PersistentObject* __cdecl create_ShapeDescriptor_0040b780();
::PersistentObject* __cdecl create_PointLightDescriptor_0040b7f0();
::PersistentObject* __cdecl create_InfiniteLightDescriptor_0040b860();
::PersistentObject* __cdecl create_PortalDescriptor_0040b8d0();
::PersistentObject* __cdecl create_ProgressiveModificationDescriptor_0040b940();
::PersistentObject* __cdecl create_ProgressiveMeshDescriptor_0040b9b0();
::PersistentObject* __cdecl create_AppNodeDescriptor_0040baa0();

extern void* volatile renderer_interface_00436c88;
extern std::uint8_t config_exit_tree_0044687c[];
extern std::uint8_t volatile config_tree_flag_004470db;
extern std::uint32_t volatile texture_surface_bytes_00446c9c;
std::uint8_t* __cdecl config_resource_004177f0();
void __cdecl unused_exit_00402960();
std::int32_t __cdecl register_exit_00424a85(void (__cdecl*)());
char* __cdecl bounded_copy_00424900(char*, const char*, std::uint32_t);
std::int32_t __cdecl compare_prefix_00424d70(const char*, const char*, std::uint32_t);

struct TextureSurface {
    std::uint32_t format;
    std::int32_t width, height;
    std::uint32_t stride;
    char* pixels;
    std::uint32_t bytes;
};
NR_ASSERT_LAYOUT_32((sizeof(TextureSurface) == 0x18), "");

namespace {

template<class T> __forceinline T volatile& field(void* object, std::size_t offset) {
    return *reinterpret_cast<T volatile*>(static_cast<std::uint8_t*>(object) + offset);
}
__forceinline void* at(void* object, std::size_t offset) {
    return static_cast<std::uint8_t*>(object) + offset;
}
__forceinline void clear_words(void* object, std::size_t begin, std::size_t end) {
    for (auto offset = begin; offset != end; offset += 4) field<std::uint32_t>(object, offset) = 0;
}
__forceinline void set_table(void* object, const MaterialDescriptorTable& table) {
    field<const MaterialDescriptorTable*>(object, 0) = &table;
}
const MaterialDescriptorTable& table_of(void* object) {
    return *field<const MaterialDescriptorTable*>(object, 0);
}
::PersistentObject* child_at(void* object, std::size_t offset) {
    return field<::PersistentObject*>(object, offset);
}
void release_child(void* object, std::size_t offset) {
    ::PersistentObject::release(child_at(object, offset));
}
void free_field(void* object, std::size_t offset) {
    if (auto* storage = field<void*>(object, offset)) ::_memFree(storage);
}
void* allocate(std::uint32_t bytes) {
    void* storage;
    return ::_memAlloc(&storage, bytes) != 0 ? storage : nullptr;
}

struct TextureImage;
using DeleteTextureImage = void* (__fastcall*)(TextureImage*, void*, std::uint32_t);

#pragma pack(push, 1)
struct TextureImage {
    const DeleteTextureImage* table;
    std::uint32_t references;
    char* key;
    std::uint32_t file_position;
    char* filename;
    char* directory;
    void* renderer_image;
    std::uint32_t width, height;
    std::uint16_t flags_u, flags_v;
    std::int32_t mip_count;
    std::uint32_t field_2c;
    TextureSurface** mips;
    std::uint8_t flag_34;
    float mip_bias;
    std::uint32_t untouched_39;
    std::int32_t skipped_mips;
    std::uint8_t field_41;
};

struct TextureFileHeader {
    std::uint16_t version;
    std::uint8_t field_02, flags;
    std::int32_t width_exponent, height_exponent;
    std::uint32_t field_0c;
    std::int32_t mip_count;
    std::uint32_t field_14;
    float mip_bias;
    std::uint8_t flag_1c, field_1d;
    std::uint16_t field_1e;
};

struct TextureSurfaceReader {
    std::uint8_t format;
    std::int32_t width, height;
    std::uint32_t stride;
    std::uint8_t compression, header_read, allocate_pixels;
    TextureSurface* surface;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TextureImage) == 0x42 && offsetof(TextureImage, skipped_mips) == 0x3d), "");
NR_ASSERT_LAYOUT_32((sizeof(TextureFileHeader) == 0x20 && offsetof(TextureFileHeader, mip_bias) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(TextureSurfaceReader) == 0x14 && offsetof(TextureSurfaceReader, surface) == 0x10), "");

struct TextureCacheLinks {
    std::uint32_t red;
    TextureCacheLinks* parent;
    TextureCacheLinks* left;
    TextureCacheLinks* right;
};
struct TextureCacheNode {
    TextureCacheLinks links;
    char filename[0x100];
    TextureImage* image;
};
struct TextureCache {
    std::uint32_t count;
    TextureCacheLinks end;
};
NR_ASSERT_LAYOUT_32((sizeof(TextureCacheNode) == 0x114 && offsetof(TextureCacheNode, image) == 0x110), "");
NR_ASSERT_LAYOUT_32((offsetof(TextureCache, end) == 4), "");

TextureCache& texture_cache() {
    return *reinterpret_cast<TextureCache*>(config_exit_tree_0044687c);
}

// 004173e0 / 0041c730: the cache's end marker also holds its root link.
TextureCacheLinks* find_texture_image(TextureCache& cache, const char* filename) {
    if (cache.count == 0) return &cache.end;
    TextureCacheLinks* match = nullptr;
    for (auto* node = cache.end.left; node;) {
        const auto* name = reinterpret_cast<TextureCacheNode*>(node)->filename;
        if (name != filename && compare_prefix_00424d70(name, filename, 0x100) >= 0) {
            match = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    if (match) {
        const auto* name = reinterpret_cast<TextureCacheNode*>(match)->filename;
        if (filename != name && compare_prefix_00424d70(filename, name, 0x100) >= 0) return match;
    }
    return &cache.end;
}

// A left rotation lifts the right child. A right rotation lifts the left child.
void rotate_texture_cache(TextureCacheLinks* node, bool left) {
    auto* outer = left ? node->right : node->left;
    auto*& inner = left ? outer->left : outer->right;
    (left ? node->right : node->left) = inner;
    if (inner) inner->parent = node;
    auto* parent = node->parent;
    outer->parent = parent;
    (node == parent->left ? parent->left : parent->right) = outer;
    inner = node;
    node->parent = outer;
}

// 00417460: equal keys go left. The cache does not take an image reference.
void insert_texture_image(TextureCache& cache, const char* filename, TextureImage* image) {
    config_resource_004177f0();
    auto* entry = static_cast<TextureCacheNode*>(allocate(sizeof(TextureCacheNode)));
    if (!entry) return;
    auto* node = &entry->links;
    *node = {};
    bounded_copy_00424900(entry->filename, filename, 0x100);
    entry->image = image;
    auto* parent = &cache.end;
    auto** link = &parent->left;
    while (*link) {
        parent = *link;
        const auto* name = reinterpret_cast<TextureCacheNode*>(parent)->filename;
        link = filename == name || compare_prefix_00424d70(filename, name, 0x100) >= 0
            ? &parent->left : &parent->right;
    }
    node->parent = parent;
    *link = node;
    node->red = 1;
    while (node->parent != &cache.end && node->parent->red == 1) {
        parent = node->parent;
        auto* grandparent = parent->parent;
        const bool parent_is_left = parent == grandparent->left;
        auto* uncle = parent_is_left ? grandparent->right : grandparent->left;
        if (uncle && uncle->red == 1) {
            parent->red = 0;
            uncle->red = 0;
            grandparent->red = 1;
            node = grandparent;
        } else {
            if (node == (parent_is_left ? parent->right : parent->left)) {
                node = parent;
                rotate_texture_cache(node, parent_is_left);
                parent = node->parent;
            }
            parent->red = 0;
            grandparent->red = 1;
            rotate_texture_cache(grandparent, !parent_is_left);
        }
    }
    cache.end.left->red = 0;
    ++cache.count;
}

// 00419080: this caller discards the successor, but keeps the shared tree removal.
void erase_texture_image(TextureCache& cache, TextureCacheLinks* node) {
    --cache.count;
    reinterpret_cast<RBNodeBase*>(&cache.end)->Remove(reinterpret_cast<RBNodeBase*>(node));
    node->left = nullptr;
    node->right = nullptr;
    node->parent = nullptr;
    if ((config_tree_flag_004470db & 1u) == 0) {
        config_tree_flag_004470db |= 1u;
        register_exit_00424a85(unused_exit_00402960);
        if ((config_tree_flag_004470db & 1u) == 0) {
            config_tree_flag_004470db |= 1u;
            register_exit_00424a85(unused_exit_00402960);
        }
    }
    ::_memFree(node);
}

// 0041a220 / 00417a70: pixels and the mip pointer array have separate allocations.
void free_texture_surface(TextureSurface* surface) {
    texture_surface_bytes_00446c9c -= surface->bytes;
    surface->bytes = 0;
    if (surface->pixels) ::_memFree(surface->pixels);
    surface->pixels = nullptr;
    ::_memFree(surface);
}

void clear_texture_mips(TextureImage* image) {
    for (auto i = image->mip_count; i > 0;) {
        if (auto* surface = image->mips[--i]) free_texture_surface(surface);
    }
    image->mip_count = 0;
    if (image->mips) ::_memFree(image->mips);
    image->mips = nullptr;
}

void* __fastcall delete_texture_image_00406170(TextureImage*, void*, std::uint32_t);
const DeleteTextureImage texture_image_table_0042f2f0[] = {delete_texture_image_00406170};

// 00417970: the image owns its names, renderer object and mip levels.
void* __fastcall delete_texture_image_00406170(TextureImage* image, void*, std::uint32_t flags) {
    image->table = texture_image_table_0042f2f0;
    if (image->key) {
        char name[0x100];
        bounded_copy_00424900(name, image->key, sizeof(name));
        auto& cache = texture_cache();
        if (auto* node = find_texture_image(cache, name); node != &cache.end) erase_texture_image(cache, node);
        if (image->key) ::_memFree(image->key);
    }
    if (image->filename) ::_memFree(image->filename);
    if (image->directory) ::_memFree(image->directory);
    if (auto* object = image->renderer_image) {
        using Release = void (__fastcall*)(void*, void*);
        auto* table = field<void*>(object, 0);
        field<Release>(table, 4)(object, table);
    }
    image->renderer_image = nullptr;
    clear_texture_mips(image);
    if ((flags & 1u) != 0) ::_memFree(image);
    return image;
}

void release_texture_image(TextureImage* image) {
    if (image && static_cast<std::int32_t>(--image->references) <= 0)
        (*image->table)(image, const_cast<DeleteTextureImage*>(image->table), 1);
}

TextureImage* allocate_texture_image() {
    auto* image = static_cast<TextureImage*>(allocate(sizeof(TextureImage)));
    if (!image) return nullptr;
    image->references = 1;
    image->key = nullptr;
    image->file_position = 0;
    image->filename = nullptr;
    image->directory = nullptr;
    image->renderer_image = nullptr;
    image->flags_u = 1;
    image->flags_v = 1;
    image->mip_count = 0;
    image->mips = nullptr;
    image->flag_34 = 0;
    image->mip_bias = 0;
    image->skipped_mips = 0;
    image->field_41 = 0;
    image->table = texture_image_table_0042f2f0;
    return image;
}

// 00417f10 / 00418020: strip the common path prefix and retain a final | suffix.
char* relative_texture_path(char* path) {
    const auto* home = ::fileGetHomeDir();
    while (*path && *home && *path == *home) {
        ++path;
        ++home;
    }
    return *path == '\\' ? path + 1 : path;
}

void copy_texture_string(char* output, const char* input) {
    char byte;
    do {
        byte = *input++;
        *output++ = byte;
    } while (byte != '\0');
}

char* texture_cache_name(::PapyFile* file, const char* filename) {
    char path[0x404];
    copy_texture_string(path, ::fileName(file));
    const auto* relative = std::strlen(path) > 1 ? relative_texture_path(path) : "\\";
    const auto length = std::strlen(relative);
    auto* name = static_cast<char*>(allocate(length + 12));
    if (!name) return nullptr;
    std::memcpy(name, relative, length + 1);
    if (const auto* suffix = std::strrchr(filename, '|'))
        std::memcpy(name + length, suffix, std::strlen(suffix) + 1);
    return name;
}

void prepare_texture_names(TextureImage* image, ::PapyFile* file, const char* filename) {
    if (image->filename) ::_memFree(image->filename);
    if (image->directory) ::_memFree(image->directory);
    image->filename = nullptr;
    image->directory = nullptr;
    char path[0x404];
    copy_texture_string(path, ::fileName(file));
    auto end = static_cast<std::ptrdiff_t>(std::strlen(path)) - 1;
    const auto* relative = end > 0 ? relative_texture_path(path) : "\\";
    if (end > 0) {
        const auto* suffix = std::strrchr(filename, '|');
        auto i = (suffix ? suffix - filename : static_cast<std::ptrdiff_t>(std::strlen(filename))) - 1;
        while (i >= 0 && end >= 0 && filename[i] == path[end]) {
            --i;
            --end;
        }
        if (end > 0 && path[end] == '\\') path[end] = '\0';
    }
    const auto directory_bytes = std::strlen(relative) + 1;
    image->directory = static_cast<char*>(allocate(directory_bytes));
    std::memcpy(image->directory, relative, directory_bytes);
    const auto filename_bytes = std::strlen(filename) + 1;
    image->filename = static_cast<char*>(allocate(filename_bytes));
    std::memcpy(image->filename, filename, filename_bytes);
}

// 004191f0: stride and storage size depend on the pixel format.
bool allocate_texture_surface(TextureSurface** output, std::uint32_t format,
    std::int32_t width, std::int32_t height) {
    auto* surface = static_cast<TextureSurface*>(allocate(sizeof(TextureSurface)));
    *output = surface;
    if (!surface) return false;
    surface->bytes = 0;
    const auto columns = static_cast<std::uint32_t>(width);
    auto rows = static_cast<std::uint32_t>(height);
    switch (format) {
    case 3: case 4: case 5: case 12: case 13: case 17:
        surface->stride = (columns * 2 + 2) & ~3u;
        break;
    case 6: case 15:
        surface->stride = (columns * 3 + 3) & ~3u;
        break;
    case 7: case 14: case 16:
        surface->stride = columns * 4;
        break;
    case 8: case 9:
        surface->stride = (columns + 3) & ~3u;
        break;
    case 10: case 11:
        surface->stride = width < 4 ? 4u : columns;
        if (format == 10) surface->stride >>= 1;
        if (height < 4) rows = 4;
        break;
    default:
        // This native branch passes the output cell, not the surface.
        ::_memFree(output);
        return false;
    }
    surface->bytes = surface->stride * rows;
    surface->pixels = static_cast<char*>(allocate(surface->bytes));
    if (!surface->pixels) {
        ::_memFree(surface);
        *output = nullptr;
        return false;
    }
    surface->format = format;
    surface->width = width;
    surface->height = height;
    texture_surface_bytes_00446c9c += surface->bytes;
    return true;
}

bool texture_chunk_matches(::PapyFile* file, unsigned long tag, unsigned long version, long size) {
    unsigned long actual_tag, actual_version;
    long actual_size;
    return ::piffReadChunkHeader(&actual_tag, &actual_version, &actual_size, file) != 0 &&
        actual_tag == tag && actual_version == version && actual_size == size;
}

// 0041a260 / 0041a310: the skip table records the header without allocating pixels.
std::uint32_t __cdecl read_texture_surface_header(void* state, unsigned long tag,
    unsigned long version, long size, ::PapyFile* file) {
    if (!texture_chunk_matches(file, tag, version, size) || size != 14 ||
        ::_fileReadExact(file, state, 14) == 0) return 0;
    auto* reader = static_cast<TextureSurfaceReader*>(state);
    reader->header_read = 1;
    return reader->allocate_pixels == 0 ||
        allocate_texture_surface(static_cast<TextureSurface**>(at(reader, offsetof(TextureSurfaceReader, surface))),
            reader->format, reader->width, reader->height);
}

std::uint32_t __cdecl skip_texture_surface_header(void* state, unsigned long tag,
    unsigned long version, long size, ::PapyFile* file) {
    if (!texture_chunk_matches(file, tag, version, size) || size != 14 ||
        ::_fileReadExact(file, state, 14) == 0) return 0;
    static_cast<TextureSurfaceReader*>(state)->header_read = 1;
    return 1;
}

// 0041a390: the native reader rejects the color-map chunk.
std::uint32_t __cdecl reject_texture_surface_color_map(void*, unsigned long,
    unsigned long, long, ::PapyFile*) {
    return 0;
}

// 0041a3a0 / 0041a4c0: read or seek past the pixel data.
std::uint32_t __cdecl read_texture_surface_pixels(void* state, unsigned long tag,
    unsigned long version, long size, ::PapyFile* file) {
    if (!texture_chunk_matches(file, tag, version, size)) return 0;
    const auto* reader = static_cast<const TextureSurfaceReader*>(state);
    if (!reader->header_read || !reader->surface) return 0;
    const bool small_block = (reader->format == 10 || reader->format == 11) && reader->height < 4;
    const auto rows = small_block ? 4u : static_cast<std::uint32_t>(reader->height);
    const auto bytes = rows * reader->stride;
    if (reader->compression == 0) {
        return bytes == static_cast<std::uint32_t>(size) &&
            ::_fileReadExact(file, reader->surface->pixels, bytes) != 0;
    }
    return reader->compression == 1 &&
        ::fileReadCompressed(file, reader->surface->pixels, static_cast<unsigned long>(size), bytes) != 0;
}

std::uint32_t __cdecl skip_texture_surface_pixels(void*, unsigned long tag,
    unsigned long version, long size, ::PapyFile* file) {
    if (!texture_chunk_matches(file, tag, version, size)) return 0;
    return static_cast<std::uint32_t>(::fileSeekFromCurrent(file, size));
}

struct TextureSurfaceChunk {
    unsigned long tag;
    std::uint32_t (__cdecl* read)(void*, unsigned long, unsigned long, long, ::PapyFile*);
};
NR_ASSERT_LAYOUT_32((sizeof(TextureSurfaceChunk) == 8), "");

TextureSurfaceChunk texture_surface_read_chunks_0043320c[] = {
    {0x424d4844, read_texture_surface_header},
    {0x434d4150, reject_texture_surface_color_map},
    {0x44415441, read_texture_surface_pixels},
};
TextureSurfaceChunk texture_surface_skip_chunks_00433224[] = {
    {0x424d4844, skip_texture_surface_header},
    {0x434d4150, reject_texture_surface_color_map},
    {0x44415441, skip_texture_surface_pixels},
};

// 0041a110 / 0041a1a0: a null output selects the native skip table.
bool transfer_texture_surface(::PapyFile* file, TextureSurface** output) {
    unsigned long tag, version;
    long size;
    if (::piffPeekChunkHeader(&tag, &version, &size, file) == 0 || tag != 0x424d4150) return false;
    TextureSurfaceReader reader;
    reader.header_read = 0;
    reader.allocate_pixels = 1;
    reader.surface = nullptr;
    auto* chunks = output ? texture_surface_read_chunks_0043320c : texture_surface_skip_chunks_00433224;
    if (::piffParseContainer(&reader, reinterpret_cast<::piffParseList*>(chunks), 3, file) != 0 &&
        reader.header_read) {
        if (output) *output = reader.surface;
        return true;
    }
    if (output && reader.surface) free_texture_surface(reader.surface);
    return false;
}

bool read_texture_file_header(::PapyFile* file, TextureFileHeader& header) {
    return ::_fileReadExact(file, &header, 2) == 1 && header.version >= 2 && header.version <= 4 &&
        ::_fileReadExact(file, reinterpret_cast<char*>(&header) + 2, 30) == 1;
}

// 00418c30: consume the stored mip levels without allocating them.
bool skip_texture_mips(::PapyFile* file) {
    TextureFileHeader header{};
    if (!read_texture_file_header(file, header)) return false;
    for (std::int32_t i = 0; i < header.mip_count; ++i) {
        if (!transfer_texture_surface(file, nullptr)) return false;
    }
    return true;
}

// 00418a40: drop the requested top levels, then read the remaining levels in reverse.
bool read_texture_mips(TextureImage* image, ::PapyFile* file, bool adjust_bias) {
    TextureFileHeader header{};
    if (!read_texture_file_header(file, header)) return false;
    if (adjust_bias) {
        double bias = 0;
        if (auto* renderer = renderer_interface_00436c88) {
            using Query = double (__fastcall*)(void*, void*);
            auto* table = field<void*>(renderer, 0);
            bias = field<Query>(table, 0xf0)(renderer, table);
        }
        bias -= header.mip_bias;
        image->skipped_mips = 0;
        while (bias > 0 && header.mip_count > 1 && header.width_exponent > 2 && header.height_exponent > 2) {
            bias -= 1;
            --header.mip_count;
            --header.width_exponent;
            --header.height_exponent;
            ++image->skipped_mips;
        }
    }
    auto** levels = static_cast<TextureSurface**>(allocate(static_cast<std::uint32_t>(header.mip_count) << 2));
    if (!levels) return false;
    for (std::int32_t i = 0; i < header.mip_count; ++i) levels[i] = nullptr;
    image->mips = levels;
    image->mip_count = header.mip_count;
    image->width = 1u << (header.width_exponent & 31);
    image->height = 1u << (header.height_exponent & 31);
    image->flags_v = static_cast<std::uint16_t>((header.flags >> 1) & 1u);
    std::memcpy(at(image, offsetof(TextureImage, mip_bias)),
        at(&header, offsetof(TextureFileHeader, mip_bias)), sizeof(header.mip_bias));
    image->flags_u = static_cast<std::uint16_t>(header.flags & 1u);
    image->field_2c = header.field_14;
    image->field_41 = header.field_1d;
    image->flag_34 = header.flag_1c != 0;
    for (auto i = header.mip_count; i > 0;) {
        if (!transfer_texture_surface(file, levels + --i)) return false;
    }
    for (std::int32_t i = 0; i < image->skipped_mips; ++i) {
        if (!transfer_texture_surface(file, nullptr)) return false;
    }
    return true;
}

using AcquireTextureImage = std::uint32_t (__fastcall*)(void*, void*, void**, const char*, std::uint32_t);

// 004181d0: this path asks the renderer to load by name, without reading mip levels here.
std::uint32_t read_renderer_texture(TextureImage* image, ::PapyFile* file,
    const char* filename, std::uint32_t flags) {
    if (!renderer_interface_00436c88) return 0;
    prepare_texture_names(image, file, filename);
    image->key = texture_cache_name(file, image->filename);
    if (image->key) {
        auto* renderer = renderer_interface_00436c88;
        auto* table = field<void*>(renderer, 0);
        auto* output = static_cast<void**>(at(image, offsetof(TextureImage, renderer_image)));
        if (field<AcquireTextureImage>(table, 0xf8)(renderer, table, output, image->key, flags) == 1)
            return 1;
        if (image->key) ::_memFree(image->key);
        image->key = nullptr;
    }
    if (image->filename) ::_memFree(image->filename);
    if (image->directory) ::_memFree(image->directory);
    image->filename = nullptr;
    image->directory = nullptr;
    return 0;
}

// 00418960: renderer acquisition and file decoding share the same name and file position.
bool load_texture_image(TextureImage* image, const char* filename, ::PapyFile* file,
    std::uint8_t force_file, bool consume_mips, bool read_mip_records) {
    prepare_texture_names(image, file, filename);
    if (image->key) ::_memFree(image->key);
    image->key = texture_cache_name(file, image->filename);
    if (!image->key) return false;
    const auto position = ::fileGetCurrentPosition(file);
    if (static_cast<std::int32_t>(position) > 0) image->file_position = position;
    auto* renderer = renderer_interface_00436c88;
    if (renderer && force_file == 0) {
        auto* output = static_cast<void**>(at(image, offsetof(TextureImage, renderer_image)));
        auto* table = field<void*>(renderer, 0);
        if (field<AcquireTextureImage>(table, 0xf8)(renderer, output, output, image->key, 1) == 1)
            return !consume_mips || !read_mip_records || (file && skip_texture_mips(file));
    }
    if (file && read_texture_mips(image, file, force_file == 0)) return true;
    clear_texture_mips(image);
    return false;
}

// 00418730: discard local mip levels only after the renderer accepts them.
void upload_texture_mips(TextureImage* image, std::uint32_t flags) {
    if (auto* renderer = renderer_interface_00436c88) {
        using Upload = std::uint32_t (__fastcall*)(void*, void*, void**, TextureImage*, std::uint32_t);
        auto* table = field<void*>(renderer, 0);
        auto* output = static_cast<void**>(at(image, offsetof(TextureImage, renderer_image)));
        if (field<Upload>(table, 0xf4)(renderer, output, output, image, flags) == 1) clear_texture_mips(image);
    }
}

// The same context both finds and publishes copies, or visits the children.
using Lookup = ::PersistentObject* (__fastcall*)(void*, void*, void*);
using Publish = void (__fastcall*)(void*, void*, void*, ::PersistentObject*);
using Notify = void* (__fastcall*)(void*, void*, void*);
struct CloneContextTable {
    void* prefix[2];
    Publish publish;
    Lookup lookup;
};
struct VisitContextTable {
    void* prefix[2];
    Notify notify;
};

template<auto Create, auto Copy>
::PersistentObject* clone_descriptor(void* object, void* edx, void* context) {
    if (auto* copy = field<const CloneContextTable*>(context, 0)->lookup(context, edx, object)) return copy;
    auto* copy = Create();
    if (!copy) return nullptr;
    if (!Copy(object, nullptr, copy, context)) {
        ::PersistentObject::release(copy);
        return nullptr;
    }
    const auto* table = field<const CloneContextTable*>(context, 0);
    table->publish(context, const_cast<CloneContextTable*>(table), object, copy);
    return copy;
}

bool clone_child(void* source, void* dest, std::size_t offset, void* context) {
    auto* child = child_at(source, offset);
    if (!child) return true;
    auto* copy = table_of(child).clone(child, nullptr, context);
    field<::PersistentObject*>(dest, offset) = copy;
    return copy != nullptr;
}
void describe_child(void* object, std::size_t offset, void* context) {
    if (auto* child = child_at(object, offset)) table_of(child).describe(child, nullptr, context);
}
template<std::size_t... Offsets> void* visit_children(void* object, void* context) {
    const auto* table = static_cast<const VisitContextTable*>(field<const VisitContextTable*>(context, 0));
    if (auto* result = table->notify(context, const_cast<VisitContextTable*>(table), object)) return result;
    constexpr std::size_t offsets[] = {Offsets...};
    for (const auto offset : offsets) {
        auto* child = child_at(object, offset);
        if (child) {
            if (auto* result = table_of(child).visit(child, nullptr, context)) return result;
        }
    }
    return nullptr;
}

template<auto Destroy> void* delete_descriptor(void* object, std::uint32_t flags) {
    Destroy(object);
    if ((flags & 1u) && object) ::_memFree(object);
    return object;
}

#pragma pack(push, 1)
struct ArchiveModeView {
    std::uint8_t prefix[5];
    std::uint32_t mode;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(ArchiveModeView, mode) == 5), "");

std::uint32_t archive_mode(::Archive* archive) {
    return reinterpret_cast<const volatile ArchiveModeView*>(archive)->mode;
}
bool version_one(::Archive* archive) {
    std::int32_t version = 1;
    return archive->transferBytes(&version, 4) != 0 && (archive_mode(archive) != 0 || version == 1);
}
success transfer_child(::Archive* archive, void* object, std::size_t offset) {
    return archive->transferPersistentObject(static_cast<::PersistentObject**>(at(object, offset)));
}
success transfer_words(::Archive* archive, void* object, std::size_t offset, std::uint32_t count) {
    return archive->transferBytes(at(object, offset), count * 4u);
}
success transfer_index_array(::Archive* archive, void* object, std::size_t offset, std::size_t count_offset) {
    return archive->transferPointer(static_cast<void**>(at(object, offset)), field<std::uint32_t>(object, count_offset) << 2);
}
bool copy_array(void* source, void* dest, std::size_t offset, std::size_t count_offset) {
    if (!field<void*>(source, offset)) return true;
    auto* copy = allocate(field<std::uint32_t>(source, count_offset) << 2);
    field<void*>(dest, offset) = copy;
    if (!copy) return false;
    std::memcpy(copy, field<void*>(source, offset), field<std::uint32_t>(source, count_offset) << 2);
    return true;
}

char texture_name_00433108[] = "TextureDescriptor";
char appearance_name_0043311c[] = "AppearanceDescriptor";
char shape_name_00433134[] = "ShapeDescriptor";
char infinite_light_name_00433144[] = "InfiniteLightDescriptor";
char point_light_name_0043315c[] = "PointLightDescriptor";
char portal_name_00433174[] = "PortalDescriptor";
char progressive_modification_name_00433188[] = "ProgressiveModificationDescriptor";
char progressive_mesh_name_004331ac[] = "ProgressiveMeshDescriptor";
char app_node_name_004331c8[] = "AppNodeDescriptor";
}

// Config's stamp loader shares the texture surface reader and its accounting.
std::uint32_t __cdecl read_texture_surface_0041a110(TextureSurface** output, ::PapyFile* file) {
    return transfer_texture_surface(file, output) ? 1u : 0u;
}

void __cdecl free_texture_surface_0041a220(TextureSurface* surface) {
    free_texture_surface(surface);
}

void* __fastcall construct_TextureDescriptor_00411a50(void* object) {
    construct_clone_base_0040bb90(object);
    field<std::uint8_t>(object, 0x15) = 1;
    clear_words(object, 0x0c, 0x14);
    field<std::uint8_t>(object, 0x14) = 0;
    set_table(object, texture_descriptor_vtable_0042f75c.common);
    return object;
}

void* __fastcall construct_AppearanceDescriptor_00411cc0(void* object) {
    construct_clone_base_0040bb90(object);
    for (std::size_t offset = 0x90; offset != 0x9c; offset += 4)
        field<float>(object, offset) = 1.0f;
    clear_words(object, 0x0c, 0x28);
    clear_words(object, 0x70, 0x84);
    field<std::uint32_t>(object, 0x84) = 0x3ff00000;
    field<std::uint32_t>(object, 0x88) = 0;
    field<std::uint32_t>(object, 0x8c) = 0xffffffffu;
    field<std::uint8_t>(object, 0x9c) = 0;
    set_table(object, appearance_descriptor_vtable_0042f77c);
    for (std::size_t component = 0; component != 0x18; component += 8) {
        clear_words(object, 0x28 + component, 0x30 + component);
        clear_words(object, 0x40 + component, 0x48 + component);
        clear_words(object, 0x58 + component, 0x60 + component);
    }
    return object;
}

void* __fastcall construct_ShapeDescriptor_00412510(void* object) {
    construct_scene_base_0040bd10(object);
    set_table(object, shape_descriptor_vtable_0042f794);
    clear_words(object, 0x0c, 0x14);
    return object;
}

namespace {
void initialize_light_colors(void* object) {
    field<float>(object, 0x14) = 1.0f;
    field<float>(object, 0x10) = 1.0f;
    field<float>(object, 0x0c) = 1.0f;
    field<float>(object, 0x20) = 1.0f;
    field<float>(object, 0x1c) = 1.0f;
    field<float>(object, 0x18) = 1.0f;
}
}

void* __fastcall construct_PointLightDescriptor_00412850(void* object) {
    construct_scene_base_0040bd10(object);
    field<std::uint32_t>(object, 0x28) = 0x40100000;
    field<std::uint32_t>(object, 0x24) = 0;
    clear_words(object, 0x2c, 0x44);
    initialize_light_colors(object);
    set_table(object, point_light_descriptor_vtable_0042f7c4);
    return object;
}

void* __fastcall construct_InfiniteLightDescriptor_00412690(void* object) {
    construct_scene_base_0040bd10(object);
    field<std::uint32_t>(object, 0x38) = 0xbff00000u;
    clear_words(object, 0x24, 0x38);
    initialize_light_colors(object);
    set_table(object, infinite_light_descriptor_vtable_0042f7ac);
    return object;
}

void* __fastcall construct_PortalDescriptor_00412a20(void* object) {
    construct_scene_base_0040bd10(object);
    set_table(object, portal_descriptor_vtable_0042f7dc);
    clear_words(object, 0x0c, 0x18);
    return object;
}

void* __fastcall construct_ProgressiveModificationDescriptor_00412c10(void* object) {
    construct_clone_base_0040bb90(object);
    set_table(object, progressive_modification_descriptor_vtable_0042f7f4);
    clear_words(object, 0x0c, 0x2c);
    return object;
}

void* __fastcall construct_ProgressiveMeshDescriptor_00412f40(void* object) {
    construct_scene_base_0040bd10(object);
    set_table(object, progressive_mesh_descriptor_vtable_0042f80c);
    clear_words(object, 0x0c, 0x28);
    return object;
}

void* __fastcall construct_AppNodeDescriptor_00416680(void* object) {
    construct_transform_base_0040bd30(object);
    field<std::uint32_t>(object, 0x3c) = 0xffffffffu;
    clear_words(object, 0x40, 0x4c);
    set_table(object, app_node_descriptor_vtable_0042f834);
    return object;
}

std::uint32_t __fastcall set_texture_filename_00411a70(void* object, void*, const char* filename) {
    if (auto* old = field<char*>(object, 0x10)) {
        ::_memFree(old);
        field<char*>(object, 0x10) = nullptr;
    }
    const auto bytes = std::strlen(filename) + 1;
    auto* copy = static_cast<char*>(allocate(bytes));
    field<char*>(object, 0x10) = copy;
    if (!copy) return 0;
    char byte;
    do {
        byte = *filename++;
        *copy++ = byte;
    } while (byte != '\0');
    return 1;
}

// 00411b30..00411c65: the reload receiver is the source image, not the new image.
bool __fastcall copy_texture_descriptor_00411b30(void* source, void* edx, void* dest, void* context) {
    if (!copy_clone_base_0040bc80(source, edx, dest, context)) return false;
    field<std::uint8_t>(dest, 0x14) = field<std::uint8_t>(source, 0x14);
    field<std::uint8_t>(dest, 0x15) = field<std::uint8_t>(source, 0x15);
    if (const auto* filename = field<char*>(source, 0x10)) {
        auto* copy = static_cast<char*>(allocate(std::strlen(filename) + 1));
        field<char*>(dest, 0x10) = copy;
        if (!copy) return false;
        copy_texture_string(copy, field<char*>(source, 0x10));
    }
    if (!field<TextureImage*>(source, 0x0c)) return true;
    auto* created = allocate_texture_image();
    field<TextureImage*>(dest, 0x0c) = created;
    if (!created) return false;
    ::PapyFile* file;
    if (::libfileOpenRead(&file, field<char*>(source, 0x10)) != 1) return false;
    const bool loaded = load_texture_image(field<TextureImage*>(source, 0x0c),
        field<char*>(source, 0x10), file, 0, false, true);
    ::fileClose(file);
    return loaded;
}

// 00415ac0..00415d7f: try the renderer, then the shared cache, then the file.
__declspec(noinline) std::uint32_t __fastcall load_texture_descriptor_00415ac0(
    void* object, void* edx, std::uint8_t force_file, std::uint8_t) {
    using Query = std::uint8_t (__fastcall*)(void*, void*);
    // The renderer receives the full second stack word. The query changes only its low byte.
    const auto* flags_home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 2;
    bool force_mips = false;
    if (auto* renderer = renderer_interface_00436c88) {
        auto* table = field<void*>(renderer, 0);
        force_mips = field<Query>(table, 0x104)(renderer, edx) == 0;
    }
    auto* image = allocate_texture_image();
    field<TextureImage*>(object, 0x0c) = image;
    if (!image) return 0;
    ::PapyFile* file;
    if (::libfileOpenRead(&file, field<char*>(object, 0x10)) != 1) return 0;
    auto* key = texture_cache_name(file, field<char*>(object, 0x10));
    if (!key) {
        ::fileClose(file);
        return 0;
    }
    char filename[0x100];
    bounded_copy_00424900(filename, key, sizeof(filename));
    const auto raw_flags = *flags_home;
    const auto flags = force_mips ? (raw_flags & 0xffffff00u) | 1u : raw_flags;
    const auto loaded = read_renderer_texture(image, file, field<char*>(object, 0x10), flags);
    ::_memFree(key);
    auto& cache = texture_cache();
    if (loaded == 1) {
        insert_texture_image(cache, filename, field<TextureImage*>(object, 0x0c));
        ::fileClose(file);
        return 1;
    }
    auto* entry = find_texture_image(cache, filename);
    const bool cached = entry != &cache.end;
    if (cached) {
        release_texture_image(field<TextureImage*>(object, 0x0c));
        image = reinterpret_cast<TextureCacheNode*>(entry)->image;
        field<TextureImage*>(object, 0x0c) = image;
        ++image->references;
        if (static_cast<std::uint8_t>(flags) == 0 || image->mip_count > 0) {
            ::fileClose(file);
            return 1;
        }
    }
    const auto read = load_texture_image(field<TextureImage*>(object, 0x0c),
        field<char*>(object, 0x10), file, force_file, false, true);
    ::fileClose(file);
    if (!read) return 0;
    if (static_cast<std::uint8_t>(flags) == 0)
        upload_texture_mips(field<TextureImage*>(object, 0x0c), flags);
    if (!cached) insert_texture_image(cache, filename, field<TextureImage*>(object, 0x0c));
    return 1;
}

void __fastcall destroy_texture_descriptor_00411ae0(void* object) {
    set_table(object, texture_descriptor_vtable_0042f75c.common);
    free_field(object, 0x10);
    auto* image = field<TextureImage*>(object, 0x0c);
    field<char*>(object, 0x10) = nullptr;
    release_texture_image(image);
    field<TextureImage*>(object, 0x0c) = nullptr;
    destroy_clone_base_0040bbb0(object);
}

void __fastcall destroy_appearance_descriptor_00411fd0(void* object) {
    set_table(object, appearance_descriptor_vtable_0042f77c);
    for (std::size_t offset = 0x0c; offset != 0x28; offset += 4) release_child(object, offset);
    clear_words(object, 0x0c, 0x28);
    destroy_clone_base_0040bbb0(object);
}

void __fastcall destroy_shape_descriptor_00412530(void* object) {
    set_table(object, shape_descriptor_vtable_0042f794);
    release_child(object, 0x0c);
    release_child(object, 0x10);
    clear_words(object, 0x0c, 0x14);
    destroy_scene_base_0040bd20(object);
}

void __fastcall destroy_infinite_light_descriptor_004126e0(void* object) {
    set_table(object, infinite_light_descriptor_vtable_0042f7ac);
    destroy_scene_base_0040bd20(object);
}

void __fastcall destroy_point_light_descriptor_004128a0(void* object) {
    set_table(object, point_light_descriptor_vtable_0042f7c4);
    destroy_scene_base_0040bd20(object);
}

void __fastcall destroy_portal_descriptor_00412a40(void* object) {
    set_table(object, portal_descriptor_vtable_0042f7dc);
    free_field(object, 0x10);
    release_child(object, 0x14);
    field<void*>(object, 0x10) = nullptr;
    field<void*>(object, 0x14) = nullptr;
    field<std::uint32_t>(object, 0x0c) = 0;
    destroy_scene_base_0040bd20(object);
}

void __fastcall destroy_progressive_modification_descriptor_00412c40(void* object) {
    set_table(object, progressive_modification_descriptor_vtable_0042f7f4);
    free_field(object, 0x14);
    release_child(object, 0x18);
    free_field(object, 0x24);
    release_child(object, 0x28);
    clear_words(object, 0x0c, 0x2c);
    destroy_clone_base_0040bbb0(object);
}

void __fastcall destroy_progressive_mesh_descriptor_00412f70(void* object) {
    set_table(object, progressive_mesh_descriptor_vtable_0042f80c);
    release_child(object, 0x0c);
    release_child(object, 0x10);
    release_child(object, 0x14);
    if (field<::PersistentObject**>(object, 0x24)) {
        for (std::int32_t i = 0; i < field<std::int32_t>(object, 0x20); ++i)
            ::PersistentObject::release(field<::PersistentObject**>(object, 0x24)[i]);
    }
    free_field(object, 0x24);
    clear_words(object, 0x0c, 0x18);
    clear_words(object, 0x20, 0x28);
    clear_words(object, 0x18, 0x20);
    destroy_scene_base_0040bd20(object);
}

void __fastcall destroy_app_node_descriptor_004166b0(void* object) {
    set_table(object, app_node_descriptor_vtable_0042f834);
    if (auto* data = field<void*>(object, 0x40)) {
        ::_memFree(data);
        field<void*>(object, 0x40) = nullptr;
    }
    release_child(object, 0x48);
    field<void*>(object, 0x48) = nullptr;
    destroy_transform_base_0040bd50(object);
}

#define MATERIAL_LIFETIME(Name, NameAddress, DeleteAddress, DestroyAddress, StringAddress) \
    const char* __fastcall name_##Name##_descriptor_##NameAddress(void*) { return Name##_name_##StringAddress; } \
    void* __fastcall delete_##Name##_descriptor_##DeleteAddress(void* object, void*, std::uint32_t flags) { \
        return delete_descriptor<destroy_##Name##_descriptor_##DestroyAddress>(object, flags); \
    }
MATERIAL_LIFETIME(texture, 004171a0, 004171b0, 00411ae0, 00433108)
MATERIAL_LIFETIME(appearance, 004171e0, 004171f0, 00411fd0, 0043311c)
MATERIAL_LIFETIME(shape, 00417220, 00417230, 00412530, 00433134)
MATERIAL_LIFETIME(infinite_light, 00417260, 00417270, 004126e0, 00433144)
MATERIAL_LIFETIME(point_light, 004172a0, 004172b0, 004128a0, 0043315c)
MATERIAL_LIFETIME(portal, 004172e0, 004172f0, 00412a40, 00433174)
MATERIAL_LIFETIME(progressive_modification, 00417320, 00417330, 00412c40, 00433188)
MATERIAL_LIFETIME(progressive_mesh, 00417360, 00417370, 00412f70, 004331ac)
MATERIAL_LIFETIME(app_node, 004173a0, 004173b0, 004166b0, 004331c8)
#undef MATERIAL_LIFETIME

namespace {
bool copy_light(void* source, void* dest, void* context, std::size_t vector) {
    if (!copy_clone_base_0040bc80(source, nullptr, dest, context)) return false;
    std::memcpy(at(dest, 0x0c), at(source, 0x0c), 0x18);
    std::memcpy(at(dest, vector), at(source, vector), 0x18);
    if (vector == 0x2c) std::memcpy(at(dest, 0x24), at(source, 0x24), 8);
    return true;
}

const char* indent(void* context) { return static_cast<const char*>(context) + 4; }

double read_double(void* object, std::size_t offset) {
    double value;
    std::memcpy(&value, at(object, offset), sizeof(value));
    return value;
}

void describe_light(void* object, void* edx, void* context, std::size_t vector, const char* format,
    const char* diffuse, const char* ambient) {
    void* state;
    begin_clone_description_0040bb20(&state, edx, context, object);
    const auto* prefix = indent(context);
    print_config_0042519b(format, prefix, read_double(object, vector),
        read_double(object, vector + 8), read_double(object, vector + 16));
    print_config_0042519b(diffuse, prefix, double(field<float>(object, 0x0c)),
        double(field<float>(object, 0x10)), double(field<float>(object, 0x14)));
    print_config_0042519b(ambient, prefix, double(field<float>(object, 0x18)),
        double(field<float>(object, 0x1c)), double(field<float>(object, 0x20)));
    end_clone_description_0040bb70(&state);
}

std::uint32_t transfer_light_vector(::Archive* archive, void* object, std::size_t offset) {
    return transfer_words(archive, object, offset, 2) != 0 &&
        transfer_words(archive, object, offset + 8, 2) != 0 &&
        transfer_words(archive, object, offset + 16, 2) != 0;
}

// The legacy color product rounds to binary32.
void scale_light_color(void* destination, const double* color, const double* scale) {
    auto* const out = static_cast<float*>(destination);
    const double factor = *scale;
    out[0] = static_cast<float>(color[0] * factor);
    out[1] = static_cast<float>(color[1] * factor);
    out[2] = static_cast<float>(color[2] * factor);
}

bool transfer_light_colors(::Archive* archive, void* object, std::int32_t version, std::int32_t latest) {
    const auto loading = archive_mode(archive) == 0;
    if (loading && version < latest) {
        double color[4], diffuse, ambient;
        if (!archive->transferBytes(color, sizeof(color)) || !archive->transferBytes(&diffuse, 8) ||
            !archive->transferBytes(&ambient, 8)) return false;
        scale_light_color(at(object, 0x0c), color, &diffuse);
        scale_light_color(at(object, 0x18), color, &ambient);
        return true;
    }
    if (version != latest) return !loading;
    return transfer_words(archive, object, 0x0c, 3) != 0 && transfer_words(archive, object, 0x18, 3) != 0;
}
}

bool __fastcall copy_appearance_descriptor_00412040(void* source, void* edx, void* dest, void* context) {
    if (!copy_clone_base_0040bc80(source, edx, dest, context)) return false;
    std::memcpy(at(dest, 0x28), at(source, 0x28), 0x64);
    bool copied = true;
    for (std::size_t offset = 0x0c; copied && offset != 0x28; offset += 4)
        copied = clone_child(source, dest, offset, context);
    std::memcpy(at(dest, 0x8c), at(source, 0x8c), 0x11);
    return copied;
}

bool __fastcall copy_shape_descriptor_00412560(void* source, void* edx, void* dest, void* context) {
    return copy_clone_base_0040bc80(source, edx, dest, context) &&
        clone_child(source, dest, 0x0c, context) && clone_child(source, dest, 0x10, context);
}

bool __fastcall copy_infinite_light_descriptor_004126f0(void* source, void*, void* dest, void* context) {
    return copy_light(source, dest, context, 0x24);
}

bool __fastcall copy_point_light_descriptor_004128b0(void* source, void*, void* dest, void* context) {
    return copy_light(source, dest, context, 0x2c);
}

bool __fastcall copy_portal_descriptor_00412a90(void* source, void* edx, void* dest, void* context) {
    if (!copy_clone_base_0040bc80(source, edx, dest, context)) return false;
    field<std::uint32_t>(dest, 0x0c) = field<std::uint32_t>(source, 0x0c);
    return copy_array(source, dest, 0x10, 0x0c) && clone_child(source, dest, 0x14, context);
}

bool __fastcall copy_progressive_modification_descriptor_00412cb0(void* source, void* edx, void* dest, void* context) {
    if (!copy_clone_base_0040bc80(source, edx, dest, context)) return false;
    for (const auto offset : {0x0cu, 0x10u, 0x1cu, 0x20u})
        field<std::uint32_t>(dest, offset) = field<std::uint32_t>(source, offset);
    return copy_array(source, dest, 0x14, 0x10) &&
        clone_child(source, dest, 0x18, context) &&
        copy_array(source, dest, 0x24, 0x20) &&
        clone_child(source, dest, 0x28, context);
}

bool __fastcall copy_progressive_mesh_descriptor_00413000(void* source, void* edx, void* dest, void* context) {
    if (!copy_clone_base_0040bc80(source, edx, dest, context)) return false;
    for (auto offset = 0x18u; offset != 0x24; offset += 4)
        field<std::uint32_t>(dest, offset) = field<std::uint32_t>(source, offset);
    if (!clone_child(source, dest, 0x0c, context) || !clone_child(source, dest, 0x10, context) ||
        !clone_child(source, dest, 0x14, context)) return false;
    if (!field<::PersistentObject**>(source, 0x24)) return true;
    const auto bytes = field<std::uint32_t>(source, 0x20) << 2;
    auto* array = static_cast<::PersistentObject**>(allocate(bytes));
    field<::PersistentObject**>(dest, 0x24) = array;
    if (!array) return false;
    for (std::int32_t i = 0; i < field<std::int32_t>(source, 0x20); ++i) {
        auto* child = field<::PersistentObject**>(source, 0x24)[i];
        auto* copy = table_of(child).clone(child, nullptr, context);
        field<::PersistentObject**>(dest, 0x24)[i] = copy;
        if (!field<::PersistentObject**>(dest, 0x24)[i]) return false;
    }
    return true;
}

bool __fastcall copy_app_node_descriptor_004166f0(void* source, void* edx, void* dest, void* context) {
    if (!copy_transform_base_0040bd60(source, edx, dest, context)) return false;
    field<std::uint32_t>(dest, 0x3c) = field<std::uint32_t>(source, 0x3c);
    const auto bytes = field<std::uint32_t>(source, 0x44);
    field<std::uint32_t>(dest, 0x44) = bytes;
    auto* copy = allocate(bytes);
    field<void*>(dest, 0x40) = copy;
    if (copy) {
        const auto copied_bytes = field<std::uint32_t>(source, 0x44);
        if (copied_bytes != 0) std::memcpy(copy, field<void*>(source, 0x40), copied_bytes);
    }
    // The native path still clones the child if data allocation fails.
    return clone_child(source, dest, 0x48, context);
}

#define MATERIAL_CLONE(Name, Address, Factory, Copy) \
    ::PersistentObject* __fastcall clone_##Name##_##Address(void* object, void* edx, void* context) { \
        return clone_descriptor<create_##Name##_##Factory, Copy>(object, edx, context); \
    }
MATERIAL_CLONE(TextureDescriptor, 00411c70, 0040b690, copy_texture_descriptor_00411b30)
MATERIAL_CLONE(AppearanceDescriptor, 004124c0, 0040b700, copy_appearance_descriptor_00412040)
MATERIAL_CLONE(ShapeDescriptor, 00412640, 0040b780, copy_shape_descriptor_00412560)
MATERIAL_CLONE(InfiniteLightDescriptor, 00412800, 0040b860, copy_infinite_light_descriptor_004126f0)
MATERIAL_CLONE(PointLightDescriptor, 004129d0, 0040b7f0, copy_point_light_descriptor_004128b0)
MATERIAL_CLONE(PortalDescriptor, 00412bc0, 0040b8d0, copy_portal_descriptor_00412a90)
MATERIAL_CLONE(ProgressiveModificationDescriptor, 00412ef0, 0040b940, copy_progressive_modification_descriptor_00412cb0)
MATERIAL_CLONE(ProgressiveMeshDescriptor, 004131c0, 0040b9b0, copy_progressive_mesh_descriptor_00413000)
MATERIAL_CLONE(AppNodeDescriptor, 00416800, 0040baa0, copy_app_node_descriptor_004166f0)
#undef MATERIAL_CLONE

void __fastcall describe_appearance_descriptor_004121f0(void* object, void* edx, void* context) {
    void* state;
    begin_clone_description_0040bb20(&state, edx, context, object);
    const auto* prefix = indent(context);
    constexpr const char* children[] = {
        "%sBase Texture:\n", "%sDetail Texture:\n", "%sLight Map:\n", "%sBump Map:\n",
        "%sEnvironment Map:\n", "%sSpecular Map:\n", "%sMorph Texture:\n",
    };
    for (std::size_t i = 0; i != 7; ++i) {
        const auto offset = 0x0c + 4 * i;
        if (child_at(object, offset)) {
            print_config_0042519b(children[i], prefix);
            auto* child = child_at(object, offset);
            table_of(child).describe(child, nullptr, context);
        }
    }
    constexpr const char* colors[] = {
        "%sambient = %f, %f, %f\n", "%sdiffuse = %f, %f, %f\n", "%sspecular = %f, %f, %f\n",
    };
    for (std::size_t i = 0; i != 3; ++i) {
        const auto offset = 0x28 + 0x18 * i;
        print_config_0042519b(colors[i], prefix, read_double(object, offset),
            read_double(object, offset + 8), read_double(object, offset + 0x10));
    }
    print_config_0042519b("%sshinyness = %f\n", prefix, read_double(object, 0x70));
    print_config_0042519b("%sreflectivity = %f\n", prefix, read_double(object, 0x78));
    print_config_0042519b("%sopacity = %f\n", prefix, read_double(object, 0x80));
    // The original call passes one word even though the format contains %f.
    print_config_0042519b("%senvmap_index = %f\n", prefix, std::uint32_t(field<std::uint32_t>(object, 0x8c)));
    print_config_0042519b("%sforced_bumpmap = %d\n", prefix, int(field<std::uint8_t>(object, 0x9c)));
    print_config_0042519b("%sEMBM_TexCoordScale = %f\n", prefix, double(field<float>(object, 0x90)));
    print_config_0042519b("%sEMBM_NormalScale = %f\n", prefix, double(field<float>(object, 0x94)));
    print_config_0042519b("%sEMBM_LuminosityScale = %f\n", prefix, double(field<float>(object, 0x98)));
    end_clone_description_0040bb70(&state);
}

void __fastcall describe_shape_descriptor_004125c0(void* object, void* edx, void* context) {
    void* state;
    begin_clone_description_0040bb20(&state, edx, context, object);
    describe_child(object, 0x0c, context);
    describe_child(object, 0x10, context);
    end_clone_description_0040bb70(&state);
}

void __fastcall describe_infinite_light_descriptor_00412760(void* object, void* edx, void* context) {
    describe_light(object, edx, context, 0x24, "%si, j, k= %f, %f, %f\n",
        "%sdcolor = %f, %f, %f\n", "%sacolor = %f, %f, %f\n");
}

void __fastcall describe_point_light_descriptor_00412930(void* object, void* edx, void* context) {
    describe_light(object, edx, context, 0x2c, "%sx, y, z= %f, %f, %f\n",
        "%sdcolor = %f, %f, %f\n", "%sacolor = %f, %f, %f\n");
}

void __fastcall describe_portal_descriptor_00412b40(void* object, void* edx, void* context) {
    void* state;
    begin_clone_description_0040bb20(&state, edx, context, object);
    print_config_0042519b("%snum_vertices = %d\n", indent(context), int(field<std::int32_t>(object, 0x0c)));
    describe_child(object, 0x14, context);
    end_clone_description_0040bb70(&state);
}

void __fastcall describe_progressive_modification_descriptor_00412e20(void* object, void* edx, void* context) {
    void* state;
    begin_clone_description_0040bb20(&state, edx, context, object);
    const auto* prefix = indent(context);
    print_config_0042519b("%schange_num_vertices = %d\n", prefix, int(field<std::int32_t>(object, 0x0c)));
    print_config_0042519b("%snum_modified_vertices = %d\n", prefix, int(field<std::int32_t>(object, 0x10)));
    describe_child(object, 0x18, context);
    print_config_0042519b("%schange_num_tris = %d\n", prefix, int(field<std::int32_t>(object, 0x1c)));
    print_config_0042519b("%snum_modified_tris = %d\n", prefix, int(field<std::int32_t>(object, 0x20)));
    describe_child(object, 0x28, context);
    end_clone_description_0040bb70(&state);
}

void __fastcall describe_progressive_mesh_descriptor_004130f0(void* object, void* edx, void* context) {
    void* state;
    begin_clone_description_0040bb20(&state, edx, context, object);
    describe_child(object, 0x0c, context);
    describe_child(object, 0x10, context);
    describe_child(object, 0x14, context);
    const auto* prefix = indent(context);
    print_config_0042519b("%snum_active_vertices = %d\n", prefix, int(field<std::int32_t>(object, 0x18)));
    print_config_0042519b("%snum_active_triangles = %d\n", prefix, int(field<std::int32_t>(object, 0x1c)));
    print_config_0042519b("%snum_changes = %d\n", prefix, int(field<std::int32_t>(object, 0x20)));
    end_clone_description_0040bb70(&state);
}

void __fastcall describe_app_node_descriptor_00416790(void* object, void* edx, void* context) {
    void* state;
    begin_clone_description_0040bb20(&state, edx, context, object);
    print_config_0042519b("%type = %d\n", int(field<std::int32_t>(object, 0x3c)));
    describe_child(object, 0x48, context);
    end_clone_description_0040bb70(&state);
}

void* __fastcall visit_appearance_descriptor_00412430(void* object, void*, void* context) {
    return visit_children<0x0c, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24>(object, context);
}
void* __fastcall visit_shape_descriptor_00412600(void* object, void*, void* context) {
    return visit_children<0x0c, 0x10>(object, context);
}
void* __fastcall visit_portal_descriptor_00412b90(void* object, void*, void* context) {
    return visit_children<0x14>(object, context);
}
void* __fastcall visit_progressive_modification_descriptor_00412eb0(void* object, void*, void* context) {
    return visit_children<0x18, 0x28>(object, context);
}
void* __fastcall visit_progressive_mesh_descriptor_00413170(void* object, void*, void* context) {
    return visit_children<0x0c, 0x10, 0x14>(object, context);
}
void* __fastcall visit_app_node_descriptor_004167d0(void* object, void*, void* context) {
    return visit_children<0x48>(object, context);
}

std::uint32_t __fastcall transfer_texture_descriptor_00415970(void* object, void* edx, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, edx, archive) != 1) return 0;
    std::int32_t version = 2;
    if (!archive->transferBytes(&version, 4) ||
        !archive->transferString(static_cast<char**>(at(object, 0x10)))) return 0;
    if (archive_mode(archive) == 0 && version < 2) field<std::uint8_t>(object, 0x14) = 0;
    else if (!archive->transferBytes(at(object, 0x14), 1)) return 0;
    if (archive_mode(archive) != 0) return 1;

    eFailedLoadReturnFlags (__cdecl* on_failure)(int) = nullptr;
    ::fileGetFailedLoadCallback(&on_failure);
    auto load = [&] {
        const auto* table = field<const TextureDescriptorTable*>(object, 0);
        return table->load(object, nullptr, 0, field<std::uint8_t>(archive, 0x0a)) == 1;
    };
    if (field<std::uint8_t>(object, 0x14) == 0 || on_failure == nullptr) return load();
    ::filePushDir();
    for (;;) {
        const auto action = static_cast<int>(on_failure(0));
        if (action == 0) {
            ::filePopDir();
            return 0;
        }
        if (action == 2 && load()) {
            ::filePopDir();
            return 1;
        }
    }
}

std::uint32_t __fastcall transfer_appearance_descriptor_00415d80(void* object, void* edx, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, edx, archive) != 1) return 0;
    std::int32_t version = 2;
    if (!archive->transferBytes(&version, 4) || (archive_mode(archive) == 0 && version > 2)) return 0;
    for (std::size_t offset = 0x0c; offset != 0x24; offset += 4)
        if (!transfer_child(archive, object, offset)) return 0;
    if (archive_mode(archive) == 0 && version < 2) field<::PersistentObject*>(object, 0x24) = nullptr;
    else if (!transfer_child(archive, object, 0x24)) return 0;
    if (!transfer_words(archive, object, 0x28, 6) || !transfer_words(archive, object, 0x40, 6) ||
        !transfer_words(archive, object, 0x58, 6) || !transfer_words(archive, object, 0x70, 2) ||
        !transfer_words(archive, object, 0x78, 2) || !transfer_words(archive, object, 0x80, 2) ||
        !transfer_words(archive, object, 0x88, 1)) return 0;
    field<std::uint32_t>(object, 0x8c) = 0xffffffffu;
    if (auto hook = appearance_load_hook_00446870) hook(object);
    return 1;
}

std::uint32_t __fastcall transfer_shape_descriptor_00415f40(void* object, void* edx, ::Archive* archive) {
    return transfer_scene_base_004132f0(object, edx, archive) == 1 && version_one(archive) &&
        transfer_child(archive, object, 0x0c) != 0 && transfer_child(archive, object, 0x10) != 0;
}

std::uint32_t __fastcall transfer_point_light_descriptor_00415fc0(void* object, void* edx, ::Archive* archive) {
    if (transfer_scene_base_004132f0(object, edx, archive) != 1) return 0;
    std::int32_t version = 3;
    if (!archive->transferBytes(&version, 4)) return 0;
    if (archive_mode(archive) == 0 && version < 2) {
        field<std::uint32_t>(object, 0x24) = 0;
        field<std::uint32_t>(object, 0x28) = 0x40100000;
    } else if (!transfer_words(archive, object, 0x24, 2)) return 0;
    return transfer_light_colors(archive, object, version, 3) && transfer_light_vector(archive, object, 0x2c);
}

std::uint32_t __fastcall transfer_infinite_light_descriptor_00416140(void* object, void* edx, ::Archive* archive) {
    if (transfer_scene_base_004132f0(object, edx, archive) != 1) return 0;
    std::int32_t version = 2;
    return archive->transferBytes(&version, 4) != 0 && transfer_light_colors(archive, object, version, 2) &&
        transfer_light_vector(archive, object, 0x24);
}

std::uint32_t __fastcall transfer_portal_descriptor_00416290(void* object, void* edx, ::Archive* archive) {
    return transfer_scene_base_004132f0(object, edx, archive) == 1 && version_one(archive) &&
        transfer_child(archive, object, 0x14) != 0 && transfer_words(archive, object, 0x0c, 1) != 0 &&
        transfer_index_array(archive, object, 0x10, 0x0c) != 0;
}

std::uint32_t __fastcall transfer_progressive_modification_descriptor_00416330(void* object, void* edx, ::Archive* archive) {
    return transfer_clone_base_00413290(object, edx, archive) == 1 && version_one(archive) &&
        transfer_words(archive, object, 0x0c, 1) != 0 && transfer_words(archive, object, 0x10, 1) != 0 &&
        transfer_index_array(archive, object, 0x14, 0x10) != 0 && transfer_child(archive, object, 0x18) != 0 &&
        transfer_words(archive, object, 0x1c, 1) != 0 && transfer_words(archive, object, 0x20, 1) != 0 &&
        transfer_index_array(archive, object, 0x24, 0x20) != 0 && transfer_child(archive, object, 0x28) != 0;
}

std::uint32_t __fastcall transfer_progressive_mesh_descriptor_00416440(void* object, void* edx, ::Archive* archive) {
    if (transfer_scene_base_004132f0(object, edx, archive) != 1 || !version_one(archive) ||
        !transfer_child(archive, object, 0x0c) || !transfer_child(archive, object, 0x10) ||
        !transfer_child(archive, object, 0x14) || !transfer_words(archive, object, 0x18, 1) ||
        !transfer_words(archive, object, 0x1c, 1) || !transfer_words(archive, object, 0x20, 1)) return 0;
    if (!archive->transferPointerButNotData(static_cast<void**>(at(object, 0x24)),
        field<std::uint32_t>(object, 0x20) << 2)) return 0;
    if (field<::PersistentObject**>(object, 0x24)) {
        for (std::int32_t i = 0; i < field<std::int32_t>(object, 0x20); ++i) {
            if (!archive->transferPersistentObject(field<::PersistentObject**>(object, 0x24) + i)) return 0;
        }
    }
    return 1;
}

std::uint32_t __fastcall transfer_app_node_descriptor_00416590(void* object, void* edx, ::Archive* archive) {
    if (transfer_transform_base_00413350(object, edx, archive) != 1 || !version_one(archive) ||
        !transfer_words(archive, object, 0x3c, 1) || !transfer_words(archive, object, 0x44, 1)) return 0;
    const auto bytes = field<std::uint32_t>(object, 0x44);
    if (bytes != 0) {
        if (archive_mode(archive) == 0) field<void*>(object, 0x40) = allocate(bytes);
        auto* data = field<void*>(object, 0x40);
        if (!data || !archive->transferBytes(data, field<std::uint32_t>(object, 0x44))) return 0;
    }
    return transfer_child(archive, object, 0x48) != 0;
}

const TextureDescriptorTable texture_descriptor_vtable_0042f75c = {{
    transfer_texture_descriptor_00415970, name_texture_descriptor_004171a0, delete_texture_descriptor_004171b0,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_TextureDescriptor_00411c70,
}, load_texture_descriptor_00415ac0, set_texture_filename_00411a70};
const MaterialDescriptorTable appearance_descriptor_vtable_0042f77c = {
    transfer_appearance_descriptor_00415d80, name_appearance_descriptor_004171e0, delete_appearance_descriptor_004171f0,
    describe_appearance_descriptor_004121f0, visit_appearance_descriptor_00412430, clone_AppearanceDescriptor_004124c0,
};
const MaterialDescriptorTable shape_descriptor_vtable_0042f794 = {
    transfer_shape_descriptor_00415f40, name_shape_descriptor_00417220, delete_shape_descriptor_00417230,
    describe_shape_descriptor_004125c0, visit_shape_descriptor_00412600, clone_ShapeDescriptor_00412640,
};
const MaterialDescriptorTable infinite_light_descriptor_vtable_0042f7ac = {
    transfer_infinite_light_descriptor_00416140, name_infinite_light_descriptor_00417260, delete_infinite_light_descriptor_00417270,
    describe_infinite_light_descriptor_00412760, dispatch_descriptor_cleanup_0040bc70, clone_InfiniteLightDescriptor_00412800,
};
const MaterialDescriptorTable point_light_descriptor_vtable_0042f7c4 = {
    transfer_point_light_descriptor_00415fc0, name_point_light_descriptor_004172a0, delete_point_light_descriptor_004172b0,
    describe_point_light_descriptor_00412930, dispatch_descriptor_cleanup_0040bc70, clone_PointLightDescriptor_004129d0,
};
const MaterialDescriptorTable portal_descriptor_vtable_0042f7dc = {
    transfer_portal_descriptor_00416290, name_portal_descriptor_004172e0, delete_portal_descriptor_004172f0,
    describe_portal_descriptor_00412b40, visit_portal_descriptor_00412b90, clone_PortalDescriptor_00412bc0,
};
const MaterialDescriptorTable progressive_modification_descriptor_vtable_0042f7f4 = {
    transfer_progressive_modification_descriptor_00416330, name_progressive_modification_descriptor_00417320,
    delete_progressive_modification_descriptor_00417330, describe_progressive_modification_descriptor_00412e20,
    visit_progressive_modification_descriptor_00412eb0, clone_ProgressiveModificationDescriptor_00412ef0,
};
const MaterialDescriptorTable progressive_mesh_descriptor_vtable_0042f80c = {
    transfer_progressive_mesh_descriptor_00416440, name_progressive_mesh_descriptor_00417360,
    delete_progressive_mesh_descriptor_00417370, describe_progressive_mesh_descriptor_004130f0,
    visit_progressive_mesh_descriptor_00413170, clone_ProgressiveMeshDescriptor_004131c0,
};
const MaterialDescriptorTable app_node_descriptor_vtable_0042f834 = {
    transfer_app_node_descriptor_00416590, name_app_node_descriptor_004173a0, delete_app_node_descriptor_004173b0,
    describe_app_node_descriptor_00416790, visit_app_node_descriptor_004167d0, clone_AppNodeDescriptor_00416800,
};
}
