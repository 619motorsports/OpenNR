#include "../runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace nr2003::menus::config {
void* __fastcall construct_clone_base_0040bb90(void*);
void __fastcall destroy_clone_base_0040bbb0(void*);
bool __fastcall copy_clone_base_0040bc80(void*, void*, void*, void*);
std::uint32_t __fastcall transfer_clone_base_00413290(void*, void*, ::Archive*);
void __fastcall write_config_descriptor_0040bc50(void*, void*, void*);
void* __fastcall dispatch_descriptor_cleanup_0040bc70(void*, void*, void*);
void* __fastcall begin_clone_description_0040bb20(void*, void*, void*, void*);
void __fastcall end_clone_description_0040bb70(void*);
void __cdecl pure_call_004249fe();
std::int32_t __cdecl print_config_0042519b(const char*, ...);

::PersistentObject* __cdecl create_TextureCoordsDescriptor_0040b0e0();
::PersistentObject* __cdecl create_PlainVertexListDescriptor_0040b150();
::PersistentObject* __cdecl create_RegionMorphVertexListDescriptor_0040b1d0();
::PersistentObject* __cdecl create_MorphVertexListDescriptor_0040b250();
::PersistentObject* __cdecl create_LodMorphVertexListDescriptor_0040b2d0();
::PersistentObject* __cdecl create_StateMorphVertexListDescriptor_0040b350();
::PersistentObject* __cdecl create_SpanningVertexListDescriptor_0040b3d0();

double* __cdecl allocate_vertex_channel_0040cfa0(std::uint32_t);
void** __cdecl allocate_vertex_pointer_array_0040cfd0(std::uint32_t);
std::uint32_t __fastcall transfer_vertex_list_base_00413b70(void*, void*, ::Archive*);

std::uint32_t __fastcall transfer_texture_channels_00413bd0(void*, void*, ::Archive*, std::uint32_t);
std::uint32_t __fastcall transfer_plain_vertex_list_00414180(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_region_morph_vertex_list_004142e0(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_morph_vertex_list_004146c0(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_lod_morph_vertex_list_00415100(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_state_morph_vertex_list_00415170(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_spanning_vertex_list_004151e0(void*, void*, ::Archive*);
bool __fastcall copy_texture_channels_0040d250(void*, void*, void*, void*, std::uint32_t);
bool __fastcall copy_plain_vertex_list_0040dcf0(void*, void*, void*, void*);
bool __fastcall copy_morph_vertex_list_0040eaa0(void*, void*, void*, void*);
bool __fastcall copy_region_morph_vertex_list_00410030(void*, void*, void*, void*);
bool __fastcall copy_spanning_vertex_list_00410b70(void*, void*, void*, void*);
std::uint32_t __fastcall remap_region_morph_record_0040fb80(void*, void*, void*, void*);
void __fastcall remap_plain_vertex_0040dad0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall remap_morph_vertex_0040e8e0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall remap_spanning_vertex_00410920(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

namespace {
// Leave EDX unused so the native thiscall arguments stay on the stack.
using Transfer = std::uint32_t (__fastcall*)(void*, void*, ::Archive*);
using Name = const char* (__fastcall*)(void*);
using Delete = void* (__fastcall*)(void*, void*, std::uint32_t);
using Describe = void (__fastcall*)(void*, void*, void*);
using Visit = void* (__fastcall*)(void*, void*, void*);
using Clone = ::PersistentObject* (__fastcall*)(void*, void*, void*);
using Copy = bool (__fastcall*)(void*, void*, void*, void*);
using Factory = ::PersistentObject* (__cdecl*)();
using Position = void (__fastcall*)(void*, void*, std::uint32_t, float*);
using Count = std::uint32_t (__fastcall*)(void*);
using Remap = void (__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
using Publish = void (__fastcall*)(void*, const void*, void*, ::PersistentObject*);

struct VertexSlots {
    Transfer transfer;
    Name name;
    Delete deleting_destructor;
    Describe describe;
    Visit visit;
};
struct TextureTable { VertexSlots slots; Clone clone; };
struct VertexBaseTable { VertexSlots slots; void (__cdecl* clone)(); Clone build; Position position; Count count; };
struct VertexTable { TextureTable persistent; Clone build; Position position; Count count; };
struct EmbeddedTextureTable { Delete deleting_destructor; };
struct RemapTable { Remap apply; };
struct RemapVisitor {
    const RemapTable* table;
    void* target;
    void* source;
};
using ApplyRemap = void (__fastcall*)(void*, const void*, RemapVisitor*);

static_assert(sizeof(void*) == 4);
static_assert(sizeof(TextureTable) == 0x18);
static_assert(sizeof(VertexBaseTable) == 0x24);
static_assert(sizeof(VertexTable) == 0x24);
static_assert(sizeof(EmbeddedTextureTable) == 4);
static_assert(sizeof(RemapTable) == 4);
static_assert(sizeof(RemapVisitor) == 0xc);

extern const VertexBaseTable vertex_list_base_table_0042f580;
extern const EmbeddedTextureTable texture_channels_table_0042f5a4;
extern const EmbeddedTextureTable plain_embedded_table_0042f5a8;
extern const VertexTable plain_vertex_table_0042f5ac;
extern const TextureTable texture_coords_table_0042f5d4;
extern const EmbeddedTextureTable texture_coords_embedded_table_0042f5ec;
extern const VertexTable morph_vertex_table_0042f5f0;
extern const EmbeddedTextureTable region_embedded_table_0042f618;
extern const VertexTable region_vertex_table_0042f61c;
extern const VertexTable lod_morph_vertex_table_0042f644;
extern const VertexTable state_morph_vertex_table_0042f668;
extern const EmbeddedTextureTable spanning_embedded_table_0042f68c;
extern const VertexTable spanning_vertex_table_0042f690;

#pragma pack(push, 1)
template<class T> struct PackedField {
    T value;
    __forceinline operator T() const volatile { return value; }
    __forceinline void operator=(T replacement) volatile { value = replacement; }
};
#pragma pack(pop)

__forceinline unsigned char* at(void* object, std::size_t offset) {
    return static_cast<unsigned char*>(object) + offset;
}

template<class T> __forceinline volatile PackedField<T>& field(void* object, std::size_t offset) {
    return *reinterpret_cast<volatile PackedField<T>*>(at(object, offset));
}

template<std::size_t Start, std::size_t... Index>
__forceinline void clear_words(void* object, std::index_sequence<Index...>) {
    ((field<std::uint32_t>(object, Start + 4 * Index) = 0), ...);
}

template<class Method, std::size_t Slot>
Method table_slot(const void* table) {
    return *reinterpret_cast<const Method*>(static_cast<const unsigned char*>(table) + 4 * Slot);
}

const void* dispatch(void* object) { return field<const void*>(object, 0); }

template<class T> T* allocate_bytes(std::uint32_t bytes) {
    void* storage;
    if (::_memAlloc(&storage, bytes) == 0) return nullptr;
    return static_cast<T*>(storage);
}

void free_if_present(void* storage) {
    if (storage) ::_memFree(storage);
}

void free_fields(void* object, std::size_t first, std::size_t last) {
    for (std::size_t offset = first; offset <= last; offset += 4)
        free_if_present(field<void*>(object, offset));
}

template<class Index>
void free_rows(void* object, std::size_t offset, std::size_t count_offset) {
    if (!field<void**>(object, offset)) return;
    for (Index index = 0; index < field<Index>(object, count_offset); ++index)
        free_if_present(static_cast<void**>(field<void**>(object, offset))[index]);
}

template<class Index>
void free_row_group(void* object, std::size_t first, std::size_t last, std::size_t count_offset) {
    for (std::size_t offset = first; offset <= last; offset += 4)
        free_rows<Index>(object, offset, count_offset);
    free_fields(object, first, last);
}

char vertex_list_name_00432f48[] = "VertexListDescriptor";
char plain_vertex_name_00432f60[] = "PlainVertexListDescriptor";
char texture_coords_name_00432f7c[] = "TextureCoordsDescriptor";
char morph_vertex_name_00432f94[] = "MorphVertexListDescriptor";
char region_vertex_name_00433004[] = "RegionMorphVertexListDescriptor";
char lod_morph_vertex_name_00433024[] = "LodMorphVertexListDescriptor";
char state_morph_vertex_name_00433044[] = "StateMorphVertexListDescriptor";
char spanning_vertex_name_00433064[] = "SpanningVertexListDescriptor";

const char* __fastcall vertex_list_name_00416d10(void*) { return vertex_list_name_00432f48; }
const char* __fastcall plain_vertex_name_00416d80(void*) { return plain_vertex_name_00432f60; }
const char* __fastcall texture_coords_name_00416dc0(void*) { return texture_coords_name_00432f7c; }
const char* __fastcall morph_vertex_name_00416e00(void*) { return morph_vertex_name_00432f94; }
const char* __fastcall region_vertex_name_00416e40(void*) { return region_vertex_name_00433004; }
const char* __fastcall lod_morph_vertex_name_00416f50(void*) { return lod_morph_vertex_name_00433024; }
const char* __fastcall state_morph_vertex_name_00416f90(void*) { return state_morph_vertex_name_00433044; }
const char* __fastcall spanning_vertex_name_00416fd0(void*) { return spanning_vertex_name_00433064; }

void __fastcall destroy_vertex_base_0040d000(void* object) {
    field<const void*>(object, 0) = &vertex_list_base_table_0042f580;
    destroy_clone_base_0040bbb0(object);
}

void __fastcall destroy_texture_channels_0040d070(void* channels) {
    void* const first = field<void*>(channels, 4);
    field<const void*>(channels, 0) = &texture_channels_table_0042f5a4;
    free_if_present(first);
    free_fields(channels, 8, 0x60);
    clear_words<4>(channels, std::make_index_sequence<24>{});
}

void __fastcall destroy_plain_vertex_0040da00(void* object) {
    void* const first = field<void*>(object, 0x74);
    field<const void*>(object, 0) = &plain_vertex_table_0042f5ac;
    field<const void*>(object, 0xc) = &plain_embedded_table_0042f5a8;
    free_if_present(first);
    free_fields(object, 0x78, 0x8c);
    clear_words<0x70>(object, std::make_index_sequence<8>{});
    destroy_texture_channels_0040d070(at(object, 0xc));
    destroy_vertex_base_0040d000(object);
}

void __fastcall destroy_texture_coords_0040dff0(void* object) {
    field<const void*>(object, 0) = &texture_coords_table_0042f5d4;
    field<std::uint32_t>(object, 0x70) = 0;
    field<const void*>(object, 0xc) = &texture_coords_embedded_table_0042f5ec;
    destroy_texture_channels_0040d070(at(object, 0xc));
    destroy_clone_base_0040bbb0(object);
}

void __fastcall destroy_morph_vertex_0040e140(void* object) {
    const bool has_first = field<void**>(object, 0x14) != nullptr;
    field<const void*>(object, 0) = &morph_vertex_table_0042f5f0;
    if (has_first) {
        for (std::int32_t index = 0; index < field<std::int32_t>(object, 0x10); ++index)
            free_if_present(static_cast<void**>(field<void**>(object, 0x14))[index]);
    }
    for (std::size_t offset = 0x18; offset <= 0x20; offset += 4)
        free_rows<std::int32_t>(object, offset, 0x10);
    free_fields(object, 0x14, 0x20);
    free_row_group<std::int32_t>(object, 0x24, 0x2c, 0x10);
    for (std::size_t first = 0x30; first <= 0x80; first += 0x10)
        free_row_group<std::int32_t>(object, first, first + 0xc, 0x10);
    clear_words<0xc>(object, std::make_index_sequence<33>{});
    destroy_vertex_base_0040d000(object);
}

constexpr std::uint32_t region_record_size = 0x34;

void __fastcall destroy_region_record_00416e80(void* record) {
    free_if_present(field<void*>(record, 0));
    free_fields(record, 0x14, 0x30);
    free_if_present(field<void*>(record, 0x10));
    clear_words<0x10>(record, std::make_index_sequence<9>{});
    field<std::uint32_t>(record, 0xc) = 0;
}

void __fastcall destroy_region_vertex_0040f820(void* object) {
    void* const first = field<void*>(object, 0x74);
    field<const void*>(object, 0) = &region_vertex_table_0042f61c;
    field<const void*>(object, 0xc) = &region_embedded_table_0042f618;
    free_if_present(first);
    free_fields(object, 0x78, 0x90);
    if (auto* records = static_cast<unsigned char*>(field<unsigned char*>(object, 0x98))) {
        auto* const cookie = records - 4;
        auto count = static_cast<std::uint32_t>(field<std::uint32_t>(cookie, 0));
        if (static_cast<std::int32_t>(count - 1) >= 0) {
            auto* end = records + count * region_record_size;
            do {
                end -= region_record_size;
                destroy_region_record_00416e80(end);
            } while (--count);
        }
        free_if_present(cookie);
    }
    clear_words<0x74>(object, std::make_index_sequence<8>{});
    field<std::uint32_t>(object, 0x98) = 0;
    field<std::uint32_t>(object, 0x70) = 0;
    field<std::uint32_t>(object, 0x94) = 0;
    destroy_texture_channels_0040d070(at(object, 0xc));
    destroy_vertex_base_0040d000(object);
}

void destroy_derived_morph(void* object, const VertexTable* table) {
    void* const keys = field<void*>(object, 0x90);
    field<const void*>(object, 0) = table;
    free_if_present(keys);
    field<std::uint32_t>(object, 0x90) = 0;
    destroy_morph_vertex_0040e140(object);
}

void __fastcall destroy_lod_morph_vertex_00410400(void* object) {
    destroy_derived_morph(object, &lod_morph_vertex_table_0042f644);
}

void __fastcall destroy_state_morph_vertex_00410520(void* object) {
    destroy_derived_morph(object, &state_morph_vertex_table_0042f668);
}

void __fastcall destroy_spanning_vertex_00410680(void* object) {
    const bool has_references = field<void**>(object, 0x78) != nullptr;
    field<const void*>(object, 0) = &spanning_vertex_table_0042f690;
    field<const void*>(object, 0xc) = &spanning_embedded_table_0042f68c;
    if (has_references) {
        for (std::uint32_t index = 0; index < field<std::uint32_t>(object, 0x74); ++index) {
            ::PersistentObject** const references = field<::PersistentObject**>(object, 0x78);
            ::PersistentObject::release(references[index]);
        }
    }
    free_if_present(field<void*>(object, 0x78));
    free_row_group<std::uint32_t>(object, 0x7c, 0x7c, 0x74);
    free_row_group<std::uint32_t>(object, 0x80, 0x8c, 0x74);
    free_row_group<std::uint32_t>(object, 0x90, 0x98, 0x74);
    clear_words<0x70>(object, std::make_index_sequence<11>{});
    destroy_texture_channels_0040d070(at(object, 0xc));
    destroy_vertex_base_0040d000(object);
}

template<void (__fastcall* Destroy)(void*)>
void* delete_object(void* object, std::uint32_t flags) {
    Destroy(object);
    if (flags & 1) free_if_present(object);
    return object;
}

void* __fastcall delete_vertex_base_00416d20(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_vertex_base_0040d000>(object, flags);
}
void* __fastcall delete_texture_channels_00416d50(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_texture_channels_0040d070>(object, flags);
}
void* __fastcall delete_plain_vertex_00416d90(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_plain_vertex_0040da00>(object, flags);
}
void* __fastcall delete_texture_coords_00416dd0(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_texture_coords_0040dff0>(object, flags);
}
void* __fastcall delete_morph_vertex_00416e10(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_morph_vertex_0040e140>(object, flags);
}
void* __fastcall delete_region_vertex_00416e50(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_region_vertex_0040f820>(object, flags);
}
void* __fastcall delete_lod_morph_vertex_00416f60(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_lod_morph_vertex_00410400>(object, flags);
}
void* __fastcall delete_state_morph_vertex_00416fa0(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_state_morph_vertex_00410520>(object, flags);
}
void* __fastcall delete_spanning_vertex_00416fe0(void* object, void*, std::uint32_t flags) {
    return delete_object<destroy_spanning_vertex_00410680>(object, flags);
}

#define VERTEX_DELETE_ADJUSTOR(Name, Target) \
    __declspec(naked) void* __fastcall Name(void*, void*, std::uint32_t) { \
        __asm sub ecx, 0ch \
        __asm jmp Target \
    }
VERTEX_DELETE_ADJUSTOR(delete_plain_embedded_00417850, delete_plain_vertex_00416d90)
VERTEX_DELETE_ADJUSTOR(delete_region_embedded_00417860, delete_region_vertex_00416e50)
VERTEX_DELETE_ADJUSTOR(delete_spanning_embedded_00417870, delete_spanning_vertex_00416fe0)
VERTEX_DELETE_ADJUSTOR(delete_texture_coords_embedded_00417880, delete_texture_coords_00416dd0)
#undef VERTEX_DELETE_ADJUSTOR

void __fastcall describe_plain_vertex_0040df30(void* object, void* edx, void* context) {
    void* state;
    begin_clone_description_0040bb20(&state, edx, context, object);
    print_config_0042519b("%snum_vertices = %d\n", at(context, 4),
        static_cast<std::int32_t>(field<std::int32_t>(object, 0x70)));
    end_clone_description_0040bb70(&state);
}

char morph_vertices_format_00432aa8[] = "%snum_vertices = %f\n";
char morph_frames_format_00432ac0[] = "%snum_keyframes = %f\n";
char spanning_vertices_format_00432ad8[] = "%snum_vertices = %f\n";
char spanning_frames_format_00432af0[] = "%snum_ref_frames = %f\n";

// These native %f calls push one count word each. Keep the adjacent stack words.
#define VERTEX_DESCRIBE(Name, Vertices, Frames, FirstFormat, SecondFormat) \
    __declspec(naked) void __fastcall Name(void*, void*, void*) { \
        __asm push esi \
        __asm push edi \
        __asm mov edi, [esp+0ch] \
        __asm mov esi, ecx \
        __asm push esi \
        __asm push edi \
        __asm lea ecx, [esp+14h] \
        __asm call begin_clone_description_0040bb20 \
        __asm mov eax, [esi+Vertices] \
        __asm add edi, 4 \
        __asm push eax \
        __asm push edi \
        __asm push offset FirstFormat \
        __asm call print_config_0042519b \
        __asm mov ecx, [esi+Frames] \
        __asm push ecx \
        __asm push edi \
        __asm push offset SecondFormat \
        __asm call print_config_0042519b \
        __asm add esp, 18h \
        __asm lea ecx, [esp+0ch] \
        __asm call end_clone_description_0040bb70 \
        __asm pop edi \
        __asm pop esi \
        __asm ret 4 \
    }
VERTEX_DESCRIBE(describe_morph_vertex_0040f720, 0ch, 10h, morph_vertices_format_00432aa8, morph_frames_format_00432ac0)
VERTEX_DESCRIBE(describe_spanning_vertex_00411070, 70h, 74h, spanning_vertices_format_00432ad8, spanning_frames_format_00432af0)
#undef VERTEX_DESCRIBE

void __fastcall describe_region_vertex_00410010(void* object, void* edx, void* context) {
    write_config_descriptor_0040bc50(object, edx, context);
}

void* __fastcall visit_spanning_vertex_004110c0(void* object, void*, void* context) {
    const auto* const table = dispatch(context);
    if (void* result = table_slot<Visit, 2>(table)(context, const_cast<void*>(table), object)) return result;
    for (std::uint32_t index = 0; index < field<std::uint32_t>(object, 0x74); ++index) {
        void** const references = field<void**>(object, 0x78);
        if (void* child = references[index]) {
            const auto* const child_table = dispatch(child);
            if (void* result = table_slot<Visit, 4>(child_table)(child, const_cast<void*>(child_table), context))
                return result;
        }
    }
    return nullptr;
}

bool __fastcall copy_texture_coords_0040e020(void* object, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(object, nullptr, destination, context)) return false;
    field<std::uint32_t>(destination, 0x70) = field<std::uint32_t>(object, 0x70);
    return copy_texture_channels_0040d250(at(object, 0xc), nullptr, at(destination, 0xc), context,
        field<std::uint32_t>(object, 0x70));
}

bool copy_derived_morph(void* object, void* destination, void* context) {
    if (!copy_morph_vertex_list_0040eaa0(object, nullptr, destination, context)) return false;
    if (!field<void*>(object, 0x90)) return true;
    void* const keys = allocate_vertex_channel_0040cfa0(field<std::uint32_t>(object, 0x10));
    field<void*>(destination, 0x90) = keys;
    if (!keys) return false;
    const auto bytes = field<std::uint32_t>(object, 0x10) * 8u;
    if (bytes != 0) std::memcpy(keys, field<void*>(object, 0x90), bytes);
    return true;
}

bool __fastcall copy_lod_morph_vertex_00410430(void* object, void*, void* destination, void* context) {
    return copy_derived_morph(object, destination, context);
}
bool __fastcall copy_state_morph_vertex_00410550(void* object, void*, void* destination, void* context) {
    return copy_derived_morph(object, destination, context);
}

template<Factory Create, Copy CopyObject>
::PersistentObject* clone_vertex(void* object, void* context) {
    const auto* const table = dispatch(context);
    if (auto* existing = table_slot<Clone, 3>(table)(context, nullptr, object)) return existing;
    auto* const clone = Create();
    if (!clone) return nullptr;
    if (!CopyObject(object, nullptr, clone, context)) {
        ::PersistentObject::release(clone);
        return nullptr;
    }
    const auto* const publication = dispatch(context);
    table_slot<Publish, 2>(publication)(context, publication, object, clone);
    return clone;
}

::PersistentObject* __fastcall clone_texture_coords_0040e060(void* object, void*, void* context) {
    return clone_vertex<create_TextureCoordsDescriptor_0040b0e0, copy_texture_coords_0040e020>(object, context);
}
::PersistentObject* __fastcall clone_plain_vertex_0040df70(void* object, void*, void* context) {
    return clone_vertex<create_PlainVertexListDescriptor_0040b150, copy_plain_vertex_list_0040dcf0>(object, context);
}
::PersistentObject* __fastcall clone_region_vertex_00410390(void* object, void*, void* context) {
    return clone_vertex<create_RegionMorphVertexListDescriptor_0040b1d0, copy_region_morph_vertex_list_00410030>(object, context);
}
::PersistentObject* __fastcall clone_morph_vertex_0040f770(void* object, void*, void* context) {
    return clone_vertex<create_MorphVertexListDescriptor_0040b250, copy_morph_vertex_list_0040eaa0>(object, context);
}
::PersistentObject* __fastcall clone_lod_morph_vertex_004104b0(void* object, void*, void* context) {
    return clone_vertex<create_LodMorphVertexListDescriptor_0040b2d0, copy_lod_morph_vertex_00410430>(object, context);
}
::PersistentObject* __fastcall clone_state_morph_vertex_004105d0(void* object, void*, void* context) {
    return clone_vertex<create_StateMorphVertexListDescriptor_0040b350, copy_state_morph_vertex_00410550>(object, context);
}
::PersistentObject* __fastcall clone_spanning_vertex_00411100(void* object, void*, void* context) {
    return clone_vertex<create_SpanningVertexListDescriptor_0040b3d0, copy_spanning_vertex_list_00410b70>(object, context);
}

::PersistentObject* __fastcall build_vertex_base_00416cf0(void*, void*, void*) { return nullptr; }
void __fastcall position_vertex_base_00416d00(void*, void*, std::uint32_t, float*) {}
std::uint32_t __fastcall count_vertex_base_0040ac30(void*) { return 0; }
std::uint32_t __fastcall count_plain_vertex_0040dcb0(void* object) { return field<std::uint32_t>(object, 0x70); }
std::uint32_t __fastcall count_morph_vertex_0040ea60(void* object) { return field<std::uint32_t>(object, 0xc); }
std::uint32_t __fastcall count_region_vertex_0040fb40(void* object) { return field<std::uint32_t>(object, 0x70); }
std::uint32_t __fastcall count_spanning_vertex_00410b60(void* object) { return field<std::uint32_t>(object, 0x70); }

// Use the x87 control word for the native binary64-to-binary32 conversion.
#define VERTEX_POSITION_FLAT(Name) \
    __declspec(naked) void __fastcall Name(void*, void*, std::uint32_t, float*) { \
        __asm mov eax, [esp+4] \
        __asm mov edx, [ecx+74h] \
        __asm push esi \
        __asm fld qword ptr [edx+eax*8] \
        __asm mov edx, [esp+0ch] \
        __asm fstp dword ptr [edx] \
        __asm mov esi, [ecx+78h] \
        __asm fld qword ptr [esi+eax*8] \
        __asm fstp dword ptr [edx+4] \
        __asm mov ecx, [ecx+7ch] \
        __asm pop esi \
        __asm fld qword ptr [ecx+eax*8] \
        __asm fstp dword ptr [edx+8] \
        __asm ret 8 \
    }
VERTEX_POSITION_FLAT(position_plain_vertex_0040dcc0)
VERTEX_POSITION_FLAT(position_region_vertex_0040fb50)
#undef VERTEX_POSITION_FLAT

#define VERTEX_POSITION_INDIRECT(Name, X, Y, Z) \
    __declspec(naked) void __fastcall Name(void*, void*, std::uint32_t, float*) { \
        __asm mov edx, [ecx+X] \
        __asm mov eax, [esp+4] \
        __asm push esi \
        __asm mov edx, [edx] \
        __asm fld qword ptr [edx+eax*8] \
        __asm mov edx, [esp+0ch] \
        __asm fstp dword ptr [edx] \
        __asm mov esi, [ecx+Y] \
        __asm mov esi, [esi] \
        __asm fld qword ptr [esi+eax*8] \
        __asm fstp dword ptr [edx+4] \
        __asm mov ecx, [ecx+Z] \
        __asm pop esi \
        __asm mov ecx, [ecx] \
        __asm fld qword ptr [ecx+eax*8] \
        __asm fstp dword ptr [edx+8] \
        __asm ret 8 \
    }
VERTEX_POSITION_INDIRECT(position_morph_vertex_0040ea70, 14h, 18h, 1ch)
VERTEX_POSITION_INDIRECT(position_spanning_vertex_004109f0, 80h, 84h, 88h)
#undef VERTEX_POSITION_INDIRECT

void __fastcall remap_region_vertex_0040f950(void* visitor, void*, std::uint32_t destination,
    std::uint32_t source, std::uint32_t, std::uint32_t) {
    for (std::size_t offset = 0x74; offset <= 0x7c; offset += 4) {
        auto* const from = static_cast<void*>(field<void*>(field<void*>(visitor, 8), offset));
        auto* const to = static_cast<void*>(field<void*>(field<void*>(visitor, 4), offset));
        field<std::uint32_t>(to, 8u * destination) = field<std::uint32_t>(from, 8u * source);
        field<std::uint32_t>(to, 8u * destination + 4) = field<std::uint32_t>(from, 8u * source + 4);
    }
}

const RemapTable plain_remap_table_0042f5d0{remap_plain_vertex_0040dad0};
const RemapTable morph_remap_table_0042f614{remap_morph_vertex_0040e8e0};
const RemapTable region_remap_table_0042f640{remap_region_vertex_0040f950};
const RemapTable spanning_remap_table_0042f6b4{remap_spanning_vertex_00410920};

void apply_remap(void* context, void* source, void* target, const RemapTable& table) {
    RemapVisitor visitor{&table, target, source};
    const auto* const context_table = dispatch(context);
    table_slot<ApplyRemap, 3>(context_table)(context, context_table, &visitor);
}

std::uint32_t remap_count(void* context) {
    return table_slot<Count, 2>(dispatch(context))(context);
}

template<std::size_t... Offsets>
void allocate_flat_channels(void* target, std::index_sequence<Offsets...>) {
    ((field<double*>(target, Offsets) =
        allocate_vertex_channel_0040cfa0(field<std::uint32_t>(target, 0x70))), ...);
}

template<std::size_t CountOffset, std::size_t... Offsets, class Index>
void allocate_row_channels(void* target, Index index, std::index_sequence<Offsets...>) {
    const auto allocate = [=](std::size_t offset) {
        auto* const channel = allocate_vertex_channel_0040cfa0(field<std::uint32_t>(target, CountOffset));
        double** const rows = field<double**>(target, offset);
        rows[index] = channel;
    };
    (allocate(Offsets), ...);
}

using FlatChannels = std::index_sequence<0x74, 0x78, 0x7c, 0x84, 0x88, 0x8c>;

::PersistentObject* __fastcall build_plain_vertex_0040dc10(void* object, void*, void* context) {
    auto* const target = create_PlainVertexListDescriptor_0040b150();
    if (!target) return nullptr;
    field<std::uint32_t>(target, 0x70) = remap_count(context);
    allocate_flat_channels(target, FlatChannels{});
    apply_remap(context, object, target, plain_remap_table_0042f5d0);
    return target;
}

::PersistentObject* __fastcall build_morph_vertex_0040e990(void* object, void*, void* context) {
    auto* const target = create_MorphVertexListDescriptor_0040b250();
    if (!target) return nullptr;
    field<std::uint32_t>(target, 0xc) = remap_count(context);
    field<std::uint32_t>(target, 0x10) = field<std::uint32_t>(object, 0x10);
    for (std::int32_t index = 0; index < field<std::int32_t>(object, 0x10); ++index)
        allocate_row_channels<0xc>(target, index,
            std::index_sequence<0x14, 0x18, 0x1c, 0x24, 0x28, 0x2c>{});
    apply_remap(context, object, target, morph_remap_table_0042f614);
    return target;
}

unsigned char* allocate_region_records(std::uint32_t count) {
    auto* const storage = allocate_bytes<unsigned char>(count * region_record_size + 4);
    if (!storage) return nullptr;
    field<std::uint32_t>(storage, 0) = count;
    auto* const records = storage + 4;
    for (std::uint32_t index = 0; index < count; ++index)
        clear_words<0>(records + index * region_record_size, std::make_index_sequence<13>{});
    return records;
}

::PersistentObject* __fastcall build_region_vertex_0040f9b0(void* object, void*, void* context) {
    auto* const target = create_RegionMorphVertexListDescriptor_0040b1d0();
    if (!target) return nullptr;
    field<std::uint32_t>(target, 0x70) = remap_count(context);
    allocate_flat_channels(target, FlatChannels{});
    apply_remap(context, object, target, region_remap_table_0042f640);
    field<std::uint32_t>(target, 0x94) = 0;
    const auto count = static_cast<std::int32_t>(field<std::int32_t>(object, 0x94));
    if (count <= 0) return target;
    auto* const records = allocate_region_records(static_cast<std::uint32_t>(count));
    field<void*>(target, 0x98) = records;
    if (!records) return target;
    for (std::int32_t index = 0; index < field<std::int32_t>(object, 0x94); ++index) {
        const auto offset = static_cast<std::uint32_t>(index) * region_record_size;
        if (remap_region_morph_record_0040fb80(at(field<void*>(target, 0x98), offset), nullptr,
                at(field<void*>(object, 0x98), offset), context) != 1) {
            ::PersistentObject::release(target);
            return nullptr;
        }
        field<std::uint32_t>(target, 0x94) = field<std::uint32_t>(target, 0x94) + 1u;
    }
    return target;
}

::PersistentObject* __fastcall build_spanning_vertex_00410a30(void* object, void*, void* context) {
    auto* const target = create_SpanningVertexListDescriptor_0040b3d0();
    if (!target) return nullptr;
    field<std::uint32_t>(target, 0x70) = remap_count(context);
    field<std::uint32_t>(target, 0x74) = field<std::uint32_t>(object, 0x74);
    if (field<void**>(object, 0x78)) {
        auto** references = allocate_vertex_pointer_array_0040cfd0(field<std::uint32_t>(object, 0x74));
        field<void**>(target, 0x78) = references;
        if (references) {
            using CopyFrame = ::PersistentObject* (__fastcall*)(void*);
            for (std::uint32_t index = 0; index < field<std::uint32_t>(object, 0x74); ++index) {
                void** const source = field<void**>(object, 0x78);
                void* const child = source[index];
                auto* const copy = table_slot<CopyFrame, 6>(dispatch(child))(child);
                static_cast<void**>(field<void**>(target, 0x78))[index] = copy;
                if (!static_cast<void**>(field<void**>(target, 0x78))[index]) break;
            }
        }
    }
    for (std::uint32_t index = 0; index < field<std::uint32_t>(object, 0x74); ++index)
        allocate_row_channels<0x70>(target, index,
            std::index_sequence<0x80, 0x84, 0x88, 0x90, 0x94, 0x98>{});
    apply_remap(context, object, target, spanning_remap_table_0042f6b4);
    return target;
}

bool transfer_word(::Archive* archive, void* word) {
    return archive->transferBytes(word, 4) != 0;
}

bool transfer_version_one(::Archive* archive) {
    std::uint32_t version = 1;
    return transfer_word(archive, &version) && (field<std::uint32_t>(archive, 5) != 0 || version == 1);
}

std::uint32_t __fastcall transfer_texture_coords_00413e60(void* object, void* edx, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, edx, archive) != 1 || !transfer_version_one(archive)) return 0;
    if (!transfer_word(archive, at(object, 0x70))) return 0;
    const auto count = static_cast<std::uint32_t>(field<std::uint32_t>(object, 0x70));
    if (count > 0x4098) return 0;
    return transfer_texture_channels_00413bd0(at(object, 0xc), nullptr, archive, count) == 1;
}

const VertexBaseTable vertex_list_base_table_0042f580{
    {transfer_vertex_list_base_00413b70, vertex_list_name_00416d10, delete_vertex_base_00416d20,
     write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70},
    pure_call_004249fe, build_vertex_base_00416cf0, position_vertex_base_00416d00, count_vertex_base_0040ac30
};
const EmbeddedTextureTable texture_channels_table_0042f5a4{delete_texture_channels_00416d50};
const EmbeddedTextureTable plain_embedded_table_0042f5a8{delete_plain_embedded_00417850};
const VertexTable plain_vertex_table_0042f5ac{
    {{transfer_plain_vertex_list_00414180, plain_vertex_name_00416d80, delete_plain_vertex_00416d90,
      describe_plain_vertex_0040df30, dispatch_descriptor_cleanup_0040bc70}, clone_plain_vertex_0040df70},
    build_plain_vertex_0040dc10, position_plain_vertex_0040dcc0, count_plain_vertex_0040dcb0
};
const TextureTable texture_coords_table_0042f5d4{
    {transfer_texture_coords_00413e60, texture_coords_name_00416dc0, delete_texture_coords_00416dd0,
     write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70}, clone_texture_coords_0040e060
};
const EmbeddedTextureTable texture_coords_embedded_table_0042f5ec{delete_texture_coords_embedded_00417880};
const VertexTable morph_vertex_table_0042f5f0{
    {{transfer_morph_vertex_list_004146c0, morph_vertex_name_00416e00, delete_morph_vertex_00416e10,
      describe_morph_vertex_0040f720, dispatch_descriptor_cleanup_0040bc70}, clone_morph_vertex_0040f770},
    build_morph_vertex_0040e990, position_morph_vertex_0040ea70, count_morph_vertex_0040ea60
};
const EmbeddedTextureTable region_embedded_table_0042f618{delete_region_embedded_00417860};
const VertexTable region_vertex_table_0042f61c{
    {{transfer_region_morph_vertex_list_004142e0, region_vertex_name_00416e40, delete_region_vertex_00416e50,
      describe_region_vertex_00410010, dispatch_descriptor_cleanup_0040bc70}, clone_region_vertex_00410390},
    build_region_vertex_0040f9b0, position_region_vertex_0040fb50, count_region_vertex_0040fb40
};
const VertexTable lod_morph_vertex_table_0042f644{
    {{transfer_lod_morph_vertex_list_00415100, lod_morph_vertex_name_00416f50, delete_lod_morph_vertex_00416f60,
      describe_morph_vertex_0040f720, dispatch_descriptor_cleanup_0040bc70}, clone_lod_morph_vertex_004104b0},
    build_morph_vertex_0040e990, position_morph_vertex_0040ea70, count_morph_vertex_0040ea60
};
const VertexTable state_morph_vertex_table_0042f668{
    {{transfer_state_morph_vertex_list_00415170, state_morph_vertex_name_00416f90, delete_state_morph_vertex_00416fa0,
      describe_morph_vertex_0040f720, dispatch_descriptor_cleanup_0040bc70}, clone_state_morph_vertex_004105d0},
    build_morph_vertex_0040e990, position_morph_vertex_0040ea70, count_morph_vertex_0040ea60
};
const EmbeddedTextureTable spanning_embedded_table_0042f68c{delete_spanning_embedded_00417870};
const VertexTable spanning_vertex_table_0042f690{
    {{transfer_spanning_vertex_list_004151e0, spanning_vertex_name_00416fd0, delete_spanning_vertex_00416fe0,
      describe_spanning_vertex_00411070, visit_spanning_vertex_004110c0}, clone_spanning_vertex_00411100},
    build_spanning_vertex_00410a30, position_spanning_vertex_004109f0, count_spanning_vertex_00410b60
};
} // namespace

double* __cdecl allocate_vertex_channel_0040cfa0(std::uint32_t count) {
    return allocate_bytes<double>(count * 8u);
}

void** __cdecl allocate_vertex_pointer_array_0040cfd0(std::uint32_t count) {
    return allocate_bytes<void*>(count * 4u);
}

std::uint32_t __fastcall transfer_vertex_list_base_00413b70(void* object, void* edx, ::Archive* archive) {
    return transfer_clone_base_00413290(object, edx, archive) == 1 && transfer_version_one(archive);
}

// Config 00413BD0. Version 3 adds four channels to the serialized block.
std::uint32_t __fastcall transfer_texture_channels_00413bd0(
    void* channels, void*, ::Archive* archive, std::uint32_t count) {
    std::int32_t version = 3;
    if (archive->transferBytes(&version, 4) == 0 ||
        (field<std::int32_t>(archive, 5) == 0 && version > 3))
        return 0;
    const auto bytes = count * 8u;
    for (std::size_t offset = 4; offset <= 0x60; offset += 4) {
        if (offset == 0x14 && version < 3 && field<std::int32_t>(archive, 5) == 0)
            offset = 0x24;
        if (archive->transferPointer(reinterpret_cast<void**>(at(channels, offset)), bytes) == 0)
            return 0;
    }
    return 1;
}

// Config 0040D250. A failed allocation does not stop later channel copies.
bool __fastcall copy_texture_channels_0040d250(
    void* channels, void*, void* destination, void*, std::uint32_t count) {
    bool ok = true;
    const auto bytes = count * 8u;
    for (std::size_t offset = 4; offset <= 0x60; offset += 4) {
        if (field<void*>(channels, offset) == nullptr)
            continue;
        auto* copy = allocate_bytes<void>(bytes);
        field<void*>(destination, offset) = copy;
        if (copy == nullptr) {
            ok = false;
        } else {
            const auto* source = static_cast<void*>(field<void*>(channels, offset));
            if (bytes != 0)
                std::memcpy(copy, source, bytes);
        }
    }
    return ok;
}

namespace {
bool copy_flat_vertex_channels(void* object, void* destination, std::size_t first, std::size_t end,
                               std::size_t count_offset) {
    for (auto offset = first; offset < end; offset += 4) {
        if (field<void*>(object, offset) == nullptr)
            continue;
        auto* const copy = allocate_vertex_channel_0040cfa0(field<std::uint32_t>(object, count_offset));
        field<void*>(destination, offset) = copy;
        if (copy == nullptr)
            return false;
        const auto bytes = static_cast<std::uint32_t>(field<std::uint32_t>(object, count_offset)) * 8u;
        if (bytes != 0) std::memcpy(copy, field<void*>(object, offset), bytes);
    }
    return true;
}

// Config 00417740. Row and vertex loop bounds are signed.
bool copy_vertex_rows_00417740(void** destination_slot, void* const* source,
                              std::int32_t rows, std::int32_t vertices) {
    auto** const destination = allocate_vertex_pointer_array_0040cfd0(static_cast<std::uint32_t>(rows));
    *destination_slot = destination;
    if (destination == nullptr)
        return false;
    for (std::int32_t row = 0; row < rows; ++row) {
        auto* const values = allocate_vertex_channel_0040cfa0(static_cast<std::uint32_t>(vertices));
        destination[row] = values;
        if (values == nullptr)
            return false;
        if (vertices > 0)
            std::memcpy(values, source[row], static_cast<std::uint32_t>(vertices) * 8u);
    }
    return true;
}

bool copy_vertex_row_channels(void* object, void* destination, std::size_t first, std::size_t end,
                              std::size_t count_offset, std::size_t row_offset) {
    for (auto offset = first; offset < end; offset += 4) {
        auto** const rows = static_cast<void**>(field<void**>(object, offset));
        if (rows != nullptr && !copy_vertex_rows_00417740(reinterpret_cast<void**>(at(destination, offset)),
                rows, field<std::int32_t>(object, row_offset), field<std::int32_t>(object, count_offset)))
            return false;
    }
    return true;
}

bool copy_region_record_name(void* destination, void* object) {
    if (const auto* name = static_cast<char*>(field<char*>(object, 0))) {
        auto* const copy = allocate_bytes<char>(static_cast<std::uint32_t>(std::strlen(name)) + 1u);
        field<char*>(destination, 0) = copy;
        if (copy == nullptr)
            return false;
        const auto* current = static_cast<char*>(field<char*>(object, 0));
        for (auto* cursor = copy; (*cursor++ = *current++) != '\0';) {}
    }
    return true;
}

// Config 0040FDA0. Copy the name, indices, then the optional coordinate arrays.
bool copy_region_morph_record_0040fda0(void* destination, void* object) {
    if (!copy_region_record_name(destination, object))
        return false;
    field<std::uint32_t>(destination, 4) = field<std::uint32_t>(object, 4);
    field<std::uint32_t>(destination, 8) = field<std::uint32_t>(object, 8);
    const auto count = static_cast<std::int32_t>(field<std::int32_t>(object, 0xc));
    if (count <= 0)
        return true;
    auto* const indices = allocate_bytes<std::uint32_t>(static_cast<std::uint32_t>(count) * 4u);
    field<void*>(destination, 0x10) = indices;
    if (indices == nullptr)
        return false;
    const auto current_count = static_cast<std::uint32_t>(field<std::uint32_t>(object, 0xc));
    field<std::uint32_t>(destination, 0xc) = current_count;
    if (current_count != 0)
        std::memcpy(indices, field<void*>(object, 0x10), current_count * 4u);
    return copy_flat_vertex_channels(object, destination, 0x14, 0x34, 0xc);
}
}

// Config 0040DCF0. Unlike the texture copy, the flat copy stops on allocation failure.
bool __fastcall copy_plain_vertex_list_0040dcf0(void* object, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(object, nullptr, destination, context))
        return false;
    field<std::uint32_t>(destination, 0x70) = field<std::uint32_t>(object, 0x70);
    if (!copy_texture_channels_0040d250(at(object, 0xc), nullptr, at(destination, 0xc), context,
            field<std::uint32_t>(object, 0x70)))
        return false;
    return copy_flat_vertex_channels(object, destination, 0x74, 0x90, 0x70);
}

// Config 0040EAA0. Copy each row array in field order.
bool __fastcall copy_morph_vertex_list_0040eaa0(void* object, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(object, nullptr, destination, context))
        return false;
    field<std::uint32_t>(destination, 0xc) = field<std::uint32_t>(object, 0xc);
    field<std::uint32_t>(destination, 0x10) = field<std::uint32_t>(object, 0x10);
    return copy_vertex_row_channels(object, destination, 0x14, 0x90, 0xc, 0x10);
}

// Config 00410030. The record count only advances after a successful copy.
bool __fastcall copy_region_morph_vertex_list_00410030(void* object, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(object, nullptr, destination, context))
        return false;
    field<std::uint32_t>(destination, 0x70) = field<std::uint32_t>(object, 0x70);
    const bool ok = copy_texture_channels_0040d250(at(object, 0xc), nullptr, at(destination, 0xc),
                        context, field<std::uint32_t>(object, 0x70)) &&
                    copy_flat_vertex_channels(object, destination, 0x74, 0x94, 0x70);
    field<std::uint32_t>(destination, 0x94) = 0;
    const auto count = static_cast<std::int32_t>(field<std::int32_t>(object, 0x94));
    if (!ok || count <= 0)
        return ok;
    auto* const records = allocate_region_records(static_cast<std::uint32_t>(count));
    field<void*>(destination, 0x98) = records;
    if (records == nullptr)
        return false;
    for (std::int32_t index = 0; index < field<std::int32_t>(object, 0x94); ++index) {
        const auto offset = static_cast<std::uint32_t>(index) * region_record_size;
        if (!copy_region_morph_record_0040fda0(at(field<void*>(destination, 0x98), offset),
                at(field<void*>(object, 0x98), offset)))
            return false;
        field<std::uint32_t>(destination, 0x94) = field<std::uint32_t>(destination, 0x94) + 1u;
    }
    return true;
}

// Config 00410B70. Clone the children before copying the row arrays.
bool __fastcall copy_spanning_vertex_list_00410b70(void* object, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(object, nullptr, destination, context))
        return false;
    field<std::uint32_t>(destination, 0x70) = field<std::uint32_t>(object, 0x70);
    field<std::uint32_t>(destination, 0x74) = field<std::uint32_t>(object, 0x74);
    if (field<void*>(object, 0x78) != nullptr) {
        auto** const children = allocate_vertex_pointer_array_0040cfd0(field<std::uint32_t>(object, 0x74));
        field<void*>(destination, 0x78) = children;
        if (children == nullptr)
            return false;
        for (std::uint32_t row = 0; row < field<std::uint32_t>(object, 0x74); ++row) {
            auto** const source_children = static_cast<void**>(field<void**>(object, 0x78));
            auto* const child = source_children[row];
            const auto* const table = dispatch(child);
            auto* const copy = table_slot<Clone, 5>(table)(child, const_cast<void*>(table), context);
            auto** const destination_children = static_cast<void**>(field<void**>(destination, 0x78));
            destination_children[row] = copy;
            if (copy == nullptr)
                return false;
        }
    }
    return copy_vertex_row_channels(object, destination, 0x7c, 0x9c, 0x70, 0x74);
}

// Config 0040FB80. The map callback receives space for 32 indices.
std::uint32_t __fastcall remap_region_morph_record_0040fb80(
    void* destination, void*, void* object, void* context) {
    if (!copy_region_record_name(destination, object))
        return 0;
    field<std::uint32_t>(destination, 4) = field<std::uint32_t>(object, 4);
    field<std::uint32_t>(destination, 8) = field<std::uint32_t>(object, 8);
    if (field<std::int32_t>(object, 0xc) <= 0)
        return 1;

    using MapIndices = std::int32_t (__fastcall*)(void*, const void*, std::uint32_t, std::uint32_t*, std::uint32_t);
    std::uint32_t indices[32];
    const auto map = [&](std::int32_t row) {
        auto* const source = static_cast<std::uint32_t*>(field<std::uint32_t*>(object, 0x10));
        const auto* const table = dispatch(context);
        return table_slot<MapIndices, 4>(table)(context, table, source[row], indices, 32);
    };
    field<std::uint32_t>(destination, 0xc) = 0;
    for (std::int32_t row = 0; row < field<std::int32_t>(object, 0xc); ++row) {
        const auto count = static_cast<std::uint32_t>(map(row));
        field<std::uint32_t>(destination, 0xc) = field<std::uint32_t>(destination, 0xc) + count;
    }
    auto* const mapped = allocate_bytes<std::uint32_t>(
        static_cast<std::uint32_t>(field<std::uint32_t>(destination, 0xc)) * 4u);
    field<void*>(destination, 0x10) = mapped;
    if (mapped == nullptr) {
        field<std::uint32_t>(destination, 0xc) = 0;
        return 0;
    }
    for (std::size_t offset = 0x14; offset <= 0x1c; offset += 4) {
        if (field<void*>(object, offset) == nullptr)
            continue;
        auto* const values = allocate_vertex_channel_0040cfa0(field<std::uint32_t>(destination, 0xc));
        field<void*>(destination, offset) = values;
        if (values == nullptr)
            return 0;
    }

    std::uint32_t first = 0;
    for (std::int32_t row = 0; row < field<std::int32_t>(object, 0xc); ++row) {
        const auto count = map(row);
        auto* const output = static_cast<std::uint32_t*>(field<std::uint32_t*>(destination, 0x10));
        if (count != 0)
            std::memcpy(output + first, indices, static_cast<std::uint32_t>(count) * 4u);
        if (field<void*>(destination, 0x14) != nullptr && field<void*>(destination, 0x18) != nullptr &&
            field<void*>(destination, 0x1c) != nullptr) {
            // The native loop writes only the first coordinate slot of each group.
            for (std::int32_t index = 0; index < count; ++index)
                for (std::size_t offset = 0x14; offset <= 0x1c; offset += 4) {
                    auto* const source = static_cast<std::uint32_t*>(field<std::uint32_t*>(object, offset));
                    auto* const values = static_cast<std::uint32_t*>(field<std::uint32_t*>(destination, offset));
                    const auto word = static_cast<std::uint32_t>(row) * 2u;
                    values[first * 2u] = source[word];
                    values[first * 2u + 1] = source[word + 1];
                }
        }
        first += static_cast<std::uint32_t>(count);
    }
    return 1;
}

namespace {
std::uint32_t transfer_derived_morph(void* object, void* edx, ::Archive* archive) {
    if (transfer_morph_vertex_list_004146c0(object, edx, archive) != 1 ||
        !transfer_version_one(archive))
        return 0;
    return archive->transferPointer(reinterpret_cast<void**>(at(object, 0x90)),
                                    static_cast<std::uint32_t>(field<std::uint32_t>(object, 0x10)) * 8u) != 0;
}
}

// Config 00415100 and 00415170. Both append an array of morph keys.
std::uint32_t __fastcall transfer_lod_morph_vertex_list_00415100(void* object, void* edx, ::Archive* archive) {
    return transfer_derived_morph(object, edx, archive);
}
std::uint32_t __fastcall transfer_state_morph_vertex_list_00415170(void* object, void* edx, ::Archive* archive) {
    return transfer_derived_morph(object, edx, archive);
}

// Config 00414180. Each transfer reads the current count.
std::uint32_t __fastcall transfer_plain_vertex_list_00414180(void* object, void* edx, ::Archive* archive) {
    if (transfer_vertex_list_base_00413b70(object, edx, archive) != 1 ||
        !transfer_version_one(archive) ||
        archive->transferBytes(at(object, 0x70), 4) == 0 ||
        field<std::int32_t>(object, 0x70) > 0x4098)
        return 0;
    for (std::size_t offset = 0x74; offset <= 0x8c; offset += 4) {
        const auto bytes = static_cast<std::uint32_t>(field<std::uint32_t>(object, 0x70)) * 8u;
        if (archive->transferPointer(reinterpret_cast<void**>(at(object, offset)), bytes) == 0)
            return 0;
    }
    return transfer_texture_channels_00413bd0(at(object, 0xc), nullptr, archive,
                                             field<std::uint32_t>(object, 0x70)) == 1;
}

// Config 004142E0. Read mode creates the region record array and its count cookie.
std::uint32_t __fastcall transfer_region_morph_vertex_list_004142e0(void* object, void* edx, ::Archive* archive) {
    if (transfer_vertex_list_base_00413b70(object, edx, archive) != 1 ||
        !transfer_version_one(archive) ||
        archive->transferBytes(at(object, 0x70), 4) == 0 ||
        field<std::int32_t>(object, 0x70) > 0x4098)
        return 0;
    for (std::size_t offset = 0x74; offset <= 0x90; offset += 4) {
        const auto bytes = static_cast<std::uint32_t>(field<std::uint32_t>(object, 0x70)) * 8u;
        if (archive->transferPointer(reinterpret_cast<void**>(at(object, offset)), bytes) == 0)
            return 0;
    }
    if (transfer_texture_channels_00413bd0(at(object, 0xc), nullptr, archive,
            field<std::uint32_t>(object, 0x70)) != 1 ||
        archive->transferBytes(at(object, 0x94), 4) == 0)
        return 0;
    if (field<std::int32_t>(archive, 5) == 0) {
        const auto count = static_cast<std::int32_t>(field<std::int32_t>(object, 0x94));
        auto* const records = count > 0 ? allocate_region_records(static_cast<std::uint32_t>(count)) : nullptr;
        field<void*>(object, 0x98) = records;
        if (count > 0 && records == nullptr)
            return 0;
    }
    for (std::int32_t index = 0; index < field<std::int32_t>(object, 0x94); ++index) {
        auto* const record = at(field<void*>(object, 0x98), static_cast<std::uint32_t>(index) * region_record_size);
        if (archive->transferString(reinterpret_cast<char**>(record)) == 0)
            return 0;
        for (std::size_t offset = 4; offset <= 0xc; offset += 4)
            if (archive->transferBytes(record + offset, 4) == 0) return 0;
        for (std::size_t offset = 0x14; offset <= 0x30; offset += 4) {
            const auto bytes = static_cast<std::uint32_t>(field<std::uint32_t>(record, 0xc)) * 8u;
            if (archive->transferPointer(reinterpret_cast<void**>(record + offset), bytes) == 0)
                return 0;
        }
        const auto index_bytes = static_cast<std::uint32_t>(field<std::uint32_t>(record, 0xc)) * 4u;
        if (archive->transferPointer(reinterpret_cast<void**>(record + 0x10), index_bytes) == 0)
            return 0;
    }
    return 1;
}

namespace {
template<class Count>
bool transfer_vertex_rows(::Archive* archive, void* object, std::size_t first, std::size_t end,
                          std::size_t vertex_count, std::size_t row_count) {
    for (auto offset = first; offset < end; offset += 4) {
        const auto bytes = static_cast<std::uint32_t>(field<std::uint32_t>(object, row_count)) * 4u;
        if (archive->transferPointerButNotData(reinterpret_cast<void**>(at(object, offset)), bytes) == 0)
            return false;
    }
    for (Count row = 0; row < field<Count>(object, row_count); ++row) {
        for (auto offset = first; offset < end; offset += 4) {
            auto** const rows = static_cast<void**>(field<void**>(object, offset));
            if (rows != nullptr) {
                const auto bytes = static_cast<std::uint32_t>(field<std::uint32_t>(object, vertex_count)) * 8u;
                if (archive->transferPointer(rows + row, bytes) == 0)
                    return false;
            }
        }
    }
    return true;
}
}

// Config 004146C0. Each group transfers all pointer arrays before its rows.
std::uint32_t __fastcall transfer_morph_vertex_list_004146c0(void* object, void* edx, ::Archive* archive) {
    if (transfer_vertex_list_base_00413b70(object, edx, archive) != 1)
        return 0;
    std::int32_t version = 2;
    if (archive->transferBytes(&version, 4) == 0 ||
        (field<std::int32_t>(archive, 5) == 0 && version != 2) ||
        archive->transferBytes(at(object, 0xc), 4) == 0 ||
        archive->transferBytes(at(object, 0x10), 4) == 0 ||
        field<std::int32_t>(object, 0xc) > 0x4098)
        return 0;
    if (!transfer_vertex_rows<std::int32_t>(archive, object, 0x14, 0x24, 0xc, 0x10) ||
        !transfer_vertex_rows<std::int32_t>(archive, object, 0x24, 0x30, 0xc, 0x10) ||
        !transfer_vertex_rows<std::int32_t>(archive, object, 0x30, 0x40, 0xc, 0x10))
        return 0;
    const std::size_t start = version < 2 && field<std::int32_t>(archive, 5) == 0 ? 0x50 : 0x40;
    for (std::size_t offset = start; offset < 0x90; offset += 0x10)
        if (!transfer_vertex_rows<std::int32_t>(archive, object, offset, offset + 0x10, 0xc, 0x10))
            return 0;
    return 1;
}

// Config 004151E0. Spanning lists transfer their child objects before the vertex rows.
std::uint32_t __fastcall transfer_spanning_vertex_list_004151e0(void* object, void* edx, ::Archive* archive) {
    if (transfer_vertex_list_base_00413b70(object, edx, archive) != 1 ||
        !transfer_version_one(archive) ||
        archive->transferBytes(at(object, 0x70), 4) == 0 ||
        archive->transferBytes(at(object, 0x74), 4) == 0 ||
        field<std::uint32_t>(object, 0x70) > 0x4098)
        return 0;
    const auto pointer_bytes = static_cast<std::uint32_t>(field<std::uint32_t>(object, 0x74)) * 4u;
    if (archive->transferPointerButNotData(reinterpret_cast<void**>(at(object, 0x78)), pointer_bytes) == 0)
        return 0;
    if (field<void*>(object, 0x78) != nullptr) {
        for (std::uint32_t row = 0; row < field<std::uint32_t>(object, 0x74); ++row) {
            auto** const objects = static_cast<::PersistentObject**>(field<::PersistentObject**>(object, 0x78));
            if (archive->transferPersistentObject(objects + row) == 0)
                return 0;
        }
    }
    if (!transfer_vertex_rows<std::uint32_t>(archive, object, 0x7c, 0x80, 0x70, 0x74) ||
        !transfer_vertex_rows<std::uint32_t>(archive, object, 0x80, 0x90, 0x70, 0x74) ||
        !transfer_vertex_rows<std::uint32_t>(archive, object, 0x90, 0x9c, 0x70, 0x74))
        return 0;
    return transfer_texture_channels_00413bd0(at(object, 0xc), nullptr, archive,
                                             field<std::uint32_t>(object, 0x70)) == 1;
}

namespace {
template<class Count, std::size_t CountOffset, std::size_t FirstChannel>
void remap_frame_positions(void* visitor, std::uint32_t destination, std::uint32_t source) {
    const auto source_word = source * 2u;
    const auto destination_word = destination * 2u;
    for (Count frame = 0; frame < field<Count>(field<void*>(visitor, 4), CountOffset); ++frame) {
        for (std::size_t channel = FirstChannel; channel < FirstChannel + 12; channel += 4) {
            auto** input_rows = static_cast<void**>(field<void**>(field<void*>(visitor, 8), channel));
            auto** output_rows = static_cast<void**>(field<void**>(field<void*>(visitor, 4), channel));
            auto* input = static_cast<const volatile std::uint32_t*>(input_rows[frame]) + source_word;
            auto* output = static_cast<volatile std::uint32_t*>(output_rows[frame]) + destination_word;
            output[0] = input[0];
            output[1] = input[1];
        }
    }
}
}

// Config 0040E8E0 and 00410920. Copy the raw coordinate words for each frame.
void __fastcall remap_morph_vertex_0040e8e0(void* visitor, void*, std::uint32_t destination,
    std::uint32_t source, std::uint32_t, std::uint32_t) {
    remap_frame_positions<std::int32_t, 0x10, 0x14>(visitor, destination, source);
}
void __fastcall remap_spanning_vertex_00410920(void* visitor, void*, std::uint32_t destination,
    std::uint32_t source, std::uint32_t, std::uint32_t) {
    remap_frame_positions<std::uint32_t, 0x74, 0x80>(visitor, destination, source);
}

__declspec(noinline) void* __fastcall construct_vertex_list_base_0040cf90(void* object) {
    construct_clone_base_0040bb90(object);
    field<const void*>(object, 0) = &vertex_list_base_table_0042f580;
    return object;
}

__declspec(noinline) void* __fastcall construct_texture_channels_0040d010(void* channels) {
    clear_words<4>(channels, std::make_index_sequence<24>{});
    field<const void*>(channels, 0) = &texture_channels_table_0042f5a4;
    return channels;
}

__declspec(noinline) void* __fastcall construct_TextureCoordsDescriptor_0040dfc0(void* object) {
    construct_clone_base_0040bb90(object);
    construct_texture_channels_0040d010(at(object, 0xc));
    field<const void*>(object, 0xc) = &texture_coords_embedded_table_0042f5ec;
    field<std::uint32_t>(object, 0x70) = 0;
    field<const void*>(object, 0) = &texture_coords_table_0042f5d4;
    return object;
}

__declspec(noinline) void* __fastcall construct_PlainVertexListDescriptor_0040d9b0(void* object) {
    construct_vertex_list_base_0040cf90(object);
    construct_texture_channels_0040d010(at(object, 0xc));
    field<const void*>(object, 0) = &plain_vertex_table_0042f5ac;
    clear_words<0x70>(object, std::make_index_sequence<8>{});
    field<const void*>(object, 0xc) = &plain_embedded_table_0042f5a8;
    return object;
}

__declspec(noinline) void* __fastcall construct_RegionMorphVertexListDescriptor_0040f7c0(void* object) {
    construct_vertex_list_base_0040cf90(object);
    construct_texture_channels_0040d010(at(object, 0xc));
    field<const void*>(object, 0) = &region_vertex_table_0042f61c;
    clear_words<0x70>(object, std::make_index_sequence<11>{});
    field<const void*>(object, 0xc) = &region_embedded_table_0042f618;
    return object;
}

__declspec(noinline) void* __fastcall construct_MorphVertexListDescriptor_0040e0b0(void* object) {
    construct_vertex_list_base_0040cf90(object);
    field<const void*>(object, 0) = &morph_vertex_table_0042f5f0;
    clear_words<0xc>(object, std::make_index_sequence<33>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_LodMorphVertexListDescriptor_004103e0(void* object) {
    construct_MorphVertexListDescriptor_0040e0b0(object);
    field<std::uint32_t>(object, 0x90) = 0;
    field<const void*>(object, 0) = &lod_morph_vertex_table_0042f644;
    return object;
}

__declspec(noinline) void* __fastcall construct_StateMorphVertexListDescriptor_00410500(void* object) {
    construct_MorphVertexListDescriptor_0040e0b0(object);
    field<std::uint32_t>(object, 0x90) = 0;
    field<const void*>(object, 0) = &state_morph_vertex_table_0042f668;
    return object;
}

__declspec(noinline) void* __fastcall construct_SpanningVertexListDescriptor_00410620(void* object) {
    construct_vertex_list_base_0040cf90(object);
    construct_texture_channels_0040d010(at(object, 0xc));
    field<const void*>(object, 0) = &spanning_vertex_table_0042f690;
    clear_words<0x70>(object, std::make_index_sequence<11>{});
    field<const void*>(object, 0xc) = &spanning_embedded_table_0042f68c;
    return object;
}
} // namespace nr2003::menus::config
