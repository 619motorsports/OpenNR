#include "../platform/msvc_alias.h"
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
std::int32_t __cdecl compare_names_0042ded0(const char*, const char*);

::PersistentObject* __cdecl create_GroupDescriptor_0040adc0();
::PersistentObject* __cdecl create_LodSwitchDescriptor_0040ae30();
::PersistentObject* __cdecl create_StateSwitchDescriptor_0040aea0();
::PersistentObject* __cdecl create_AnimatedTransformDescriptor_0040af10();
::PersistentObject* __cdecl create_TransformDescriptor_0040af80();
::PersistentObject* __cdecl create_BillboardDescriptor_0040aff0();
::PersistentObject* __cdecl create_SelfLightingDescriptor_0040b060();

std::uint32_t __fastcall transfer_group_descriptor_004133c0(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_lod_switch_descriptor_00413480(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_state_switch_descriptor_004135d0(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_transform_descriptor_00413780(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_animated_transform_descriptor_00413870(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_billboard_descriptor_00413910(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_self_lighting_descriptor_00413a00(void*, void*, ::Archive*);

namespace {
using Transfer = std::uint32_t (__fastcall*)(void*, void*, ::Archive*);
using Name = const char* (__fastcall*)(void*);
using Delete = void* (__fastcall*)(void*, void*, std::uint32_t);
using Describe = void (__fastcall*)(void*, void*, void*);
using Visit = void* (__fastcall*)(void*, void*, void*);
using Clone = ::PersistentObject* (__fastcall*)(void*, void*, void*);
using DirectCopy = ::PersistentObject* (__fastcall*)(void*);
using Pure = void (__cdecl*)();
using Publish = void (__fastcall*)(void*, const void*, void*, ::PersistentObject*);

// The unused EDX parameter leaves the native thiscall arguments on the stack.
struct SceneSlots {
    Transfer transfer;
    Name name;
    Delete deleting_destructor;
    Describe describe;
    Visit visit;
};
struct SceneTable { SceneSlots slots; Clone clone; };
struct SceneBaseTable { SceneSlots slots; Pure clone; };
struct TransformTable { SceneTable common; DirectCopy copy; };
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(SceneSlots) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(SceneTable) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(SceneBaseTable) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(TransformTable) == 0x1c), "");

#pragma pack(push, 1)
template<class T> struct PackedField {
    T value;
    __forceinline operator T() const volatile { return value; }
    __forceinline void operator=(T replacement) volatile { value = replacement; }
};
#pragma pack(pop)

template<class T> __forceinline volatile PackedField<T>& field(void* object, std::size_t offset) {
    auto* const address = static_cast<unsigned char*>(object) + offset;
    return *reinterpret_cast<volatile PackedField<T>*>(address);
}

template<std::size_t Start, std::size_t... Index>
__forceinline void clear_words(void* object, std::index_sequence<Index...>) {
    ((field<std::uint32_t>(object, Start + 4 * Index) = 0), ...);
}

template<std::size_t Start, std::size_t... Index>
__forceinline void copy_words(void* source, void* destination, std::index_sequence<Index...>) {
    ((field<std::uint32_t>(destination, Start + 4 * Index) =
        field<std::uint32_t>(source, Start + 4 * Index)), ...);
}

const void* dispatch(void* object) { return field<const void*>(object, 0); }

template<class Method, std::size_t Slot>
Method table_slot(const void* table) {
    const auto* const bytes = static_cast<const unsigned char*>(table);
    return *reinterpret_cast<const Method*>(bytes + Slot * 4);
}

template<class Method, std::size_t Slot>
Method method(void* object) {
    return table_slot<Method, Slot>(dispatch(object));
}

template<class T> T* allocate_bytes(std::uint32_t bytes) {
    void* storage;
    if (::_memAlloc(&storage, bytes) == 0) return nullptr;
    return static_cast<T*>(storage);
}

void copy_c_string(char* destination, const char* source) {
    char byte;
    do {
        byte = *source++;
        *destination++ = byte;
    } while (byte != '\0');
}

void free_if_present(void* data) {
    if (data != nullptr) ::_memFree(data);
}

using Children = ::PersistentObject**;
using Child = ::PersistentObject*;

void release_children(void* object, std::size_t count, std::size_t children) {
    if (field<Children>(object, children) != nullptr) {
        for (std::int32_t i = 0; i < field<std::int32_t>(object, count); ++i)
            ::PersistentObject::release(field<Children>(object, children)[i]);
    }
    free_if_present(field<Children>(object, children));
    field<Children>(object, children) = nullptr;
    field<std::int32_t>(object, count) = 0;
}

void describe_child(Child child, void* context) {
    if (child != nullptr) method<Describe, 3>(child)(child, nullptr, context);
}

void describe_children(void* object, void* context, std::size_t count, std::size_t children) {
    for (std::int32_t i = 0; i < field<std::int32_t>(object, count); ++i) {
        auto* const child = field<Children>(object, children)[i];
        method<Describe, 3>(child)(child, nullptr, context);
    }
}

void* visit_children(void* object, void* edx, void* context, std::size_t count, std::size_t children) {
    if (auto* result = method<Visit, 2>(context)(context, edx, object)) return result;
    for (std::int32_t i = 0; i < field<std::int32_t>(object, count); ++i) {
        auto* const child = field<Children>(object, children)[i];
        if (auto* result = method<Visit, 4>(child)(child, nullptr, context)) return result;
    }
    return nullptr;
}

void* visit_child(void* object, void* edx, void* context, std::size_t child_offset) {
    if (auto* result = method<Visit, 2>(context)(context, edx, object)) return result;
    const Child child = field<Child>(object, child_offset);
    return child == nullptr ? nullptr : method<Visit, 4>(child)(child, nullptr, context);
}

bool clone_child(void* object, void* destination, void* context, std::size_t child_offset) {
    const Child child = field<Child>(object, child_offset);
    if (child == nullptr) return true;
    auto* const copy = method<Clone, 5>(child)(child, nullptr, context);
    field<Child>(destination, child_offset) = copy;
    return copy != nullptr;
}

bool clone_array_element(void* object, void* destination, void* context,
                         std::size_t array_offset, std::int32_t index) {
    auto* const child = field<Children>(object, array_offset)[index];
    auto* const copy = method<Clone, 5>(child)(child, nullptr, context);
    field<Children>(destination, array_offset)[index] = copy;
    return copy != nullptr;
}

bool transfer_version_one(::Archive* archive) {
    std::uint32_t version = 1;
    return archive->transferBytes(&version, sizeof(version)) != 0 &&
        (field<std::uint32_t>(archive, 5) != 0 || version == 1);
}

const char child_node_name_00432e84[] = "ChildNodeDescriptor";
const char grouping_node_name_00432e98[] = "GroupingNodeDescriptor";
const char group_name_00432eb0[] = "GroupDescriptor";
const char lod_switch_name_00432ec0[] = "LodSwitchDescriptor";
const char state_switch_name_00432ed4[] = "StateSwitchDescriptor";
const char transform_name_00432eec[] = "TransformDescriptor";
const char animated_transform_name_00432f00[] = "AnimatedTransformDescriptor";
const char billboard_name_00432f1c[] = "BillboardDescriptor";
const char self_lighting_name_00432f30[] = "SelfLightingDescriptor";
}

extern const SceneBaseTable child_node_table_0042f4a0;
extern const SceneBaseTable grouping_node_table_0042f4b8;
extern const SceneTable group_descriptor_vtable_0042f4d0;
extern const SceneTable lod_switch_descriptor_vtable_0042f4e8;
extern const SceneTable state_switch_descriptor_vtable_0042f500;
extern const TransformTable transform_descriptor_vtable_0042f518;
extern const TransformTable animated_transform_descriptor_vtable_0042f534;
extern const SceneTable billboard_descriptor_vtable_0042f550;
extern const SceneTable self_lighting_descriptor_vtable_0042f568;

__declspec(noinline) void* __fastcall construct_scene_base_0040bd10(void* object) {
    construct_clone_base_0040bb90(object);
    field<const SceneBaseTable*>(object, 0) = &child_node_table_0042f4a0;
    return object;
}

__declspec(noinline) void* __fastcall construct_transform_base_0040bd30(void* object) {
    construct_scene_base_0040bd10(object);
    field<const SceneBaseTable*>(object, 0) = &grouping_node_table_0042f4b8;
    clear_words<0x0c>(object, std::make_index_sequence<12>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_GroupDescriptor_0040bd90(void* object) {
    construct_transform_base_0040bd30(object);
    field<const SceneTable*>(object, 0) = &group_descriptor_vtable_0042f4d0;
    clear_words<0x3c>(object, std::make_index_sequence<2>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_LodSwitchDescriptor_0040bf60(void* object) {
    construct_transform_base_0040bd30(object);
    field<const SceneTable*>(object, 0) = &lod_switch_descriptor_vtable_0042f4e8;
    clear_words<0x3c>(object, std::make_index_sequence<9>{});
    field<std::uint8_t>(object, 0x60) = 0;
    return object;
}

__declspec(noinline) void* __fastcall construct_StateSwitchDescriptor_0040c240(void* object) {
    construct_transform_base_0040bd30(object);
    field<const SceneTable*>(object, 0) = &state_switch_descriptor_vtable_0042f500;
    field<std::uint8_t>(object, 0x3c) = 0;
    clear_words<0x3d>(object, std::make_index_sequence<6>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_TransformDescriptor_0040c550(void* object) {
    construct_transform_base_0040bd30(object);
    field<const SceneTable*>(object, 0) = &transform_descriptor_vtable_0042f518.common;
    clear_words<0x3c>(object, std::make_index_sequence<12>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_AnimatedTransformDescriptor_0040c7d0(void* object) {
    construct_TransformDescriptor_0040c550(object);
    field<const SceneTable*>(object, 0) = &animated_transform_descriptor_vtable_0042f534.common;
    clear_words<0x70>(object, std::make_index_sequence<3>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_BillboardDescriptor_0040caa0(void* object) {
    construct_transform_base_0040bd30(object);
    field<const SceneTable*>(object, 0) = &billboard_descriptor_vtable_0042f550;
    clear_words<0x3c>(object, std::make_index_sequence<12>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_SelfLightingDescriptor_0040ccb0(void* object) {
    construct_transform_base_0040bd30(object);
    field<std::uint8_t>(object, 0x3c) = 0;
    field<std::uint8_t>(object, 0x3d) = 0;
    field<std::uint8_t>(object, 0x3e) = 0;
    // Nine unaligned binary64 values of 1.0, written low words first.
    for (std::size_t offset = 0x3f; offset <= 0x87; offset += 8)
        field<std::uint32_t>(object, offset) = 0;
    for (std::size_t offset = 0x43; offset <= 0x83; offset += 8)
        field<std::uint32_t>(object, offset) = 0x3ff00000u;
    field<const SceneTable*>(object, 0) = &self_lighting_descriptor_vtable_0042f568;
    return object;
}

void __fastcall destroy_scene_base_0040bd20(void* object) {
    field<const SceneBaseTable*>(object, 0) = &child_node_table_0042f4a0;
    destroy_clone_base_0040bbb0(object);
}

void __fastcall destroy_transform_base_0040bd50(void* object) {
    field<const SceneBaseTable*>(object, 0) = &grouping_node_table_0042f4b8;
    destroy_scene_base_0040bd20(object);
}

bool __fastcall copy_transform_base_0040bd60(void* object, void* edx, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(object, edx, destination, context)) return false;
    std::memcpy(static_cast<unsigned char*>(destination) + 0x0c,
                static_cast<unsigned char*>(object) + 0x0c, 0x30);
    return true;
}

std::uint32_t __fastcall transfer_scene_base_004132f0(void* object, void* edx, ::Archive* archive) {
    return transfer_clone_base_00413290(object, edx, archive) == 1 && transfer_version_one(archive);
}

std::uint32_t __fastcall transfer_transform_base_00413350(void* object, void* edx, ::Archive* archive) {
    if (transfer_scene_base_004132f0(object, edx, archive) != 1 || !transfer_version_one(archive)) return 0;
    return archive->transferBytes(static_cast<unsigned char*>(object) + 0x0c, 0x30) != 0;
}

namespace {
// Archive providers receive the original slots, including unaligned StateSwitch fields.
template<class T = unsigned char>
T* archive_field(void* object, std::size_t offset) {
    return reinterpret_cast<T*>(static_cast<unsigned char*>(object) + offset);
}

bool archive_writes(::Archive* archive) { return field<std::uint32_t>(archive, 5) != 0; }

// 004247c8: Archive::transferPersistentObject recurses through the child's transfer slot.
bool transfer_scene_children(void* object, ::Archive* archive,
                             std::size_t count_offset, std::size_t children_offset) {
    for (std::int32_t i = 0; i < field<std::int32_t>(object, count_offset); ++i) {
        if (archive->transferPersistentObject(&field<Children>(object, children_offset)[i]) == 0)
            return false;
    }
    return true;
}

bool transfer_child_array_storage(void* object, ::Archive* archive,
                                  std::size_t count_offset, std::size_t children_offset) {
    // 00424822: transfer the pointer's storage, not the child objects in it.
    return archive->transferPointerButNotData(archive_field<void*>(object, children_offset),
        4u * field<std::uint32_t>(object, count_offset)) != 0;
}

bool transfer_scene_doubles(void* object, ::Archive* archive, std::size_t first, std::size_t end) {
    // 00424828: keep each double in its own transfer, even on partial failure.
    for (std::size_t offset = first; offset < end; offset += 8) {
        if (archive->transferBytes(archive_field(object, offset), 8) == 0) return false;
    }
    return true;
}

std::uint32_t transfer_transform_child(void* object, void* edx, ::Archive* archive) {
    if (transfer_transform_base_00413350(object, edx, archive) != 1 || !transfer_version_one(archive))
        return 0;
    return transfer_scene_doubles(object, archive, 0x3c, 0x6c) &&
        archive->transferPersistentObject(archive_field<Child>(object, 0x6c)) != 0;
}
}

std::uint32_t __fastcall transfer_group_descriptor_004133c0(void* object, void* edx, ::Archive* archive) {
    if (transfer_transform_base_00413350(object, edx, archive) != 1 || !transfer_version_one(archive))
        return 0;
    if (archive->transferBytes(archive_field(object, 0x3c), 4) == 0 ||
        !transfer_child_array_storage(object, archive, 0x3c, 0x40))
        return 0;
    return field<Children>(object, 0x40) == nullptr ||
        transfer_scene_children(object, archive, 0x3c, 0x40);
}

std::uint32_t __fastcall transfer_lod_switch_descriptor_00413480(void* object, void* edx, ::Archive* archive) {
    if (transfer_transform_base_00413350(object, edx, archive) != 1) return 0;
    std::int32_t version = 2;
    if (archive->transferBytes(&version, 4) == 0 || (!archive_writes(archive) && version > 2))
        return 0;
    if (archive->transferBytes(archive_field(object, 0x3c), 4) == 0 ||
        !transfer_scene_doubles(object, archive, 0x48, 0x60))
        return 0;
    if (version > 1 && archive->transferBytes(archive_field(object, 0x60), 1) == 0) return 0;

    // 00424846 transfers distance data before the child pointer array.
    if (archive->transferPointer(archive_field<void*>(object, 0x40),
            8u * field<std::uint32_t>(object, 0x3c)) == 0 ||
        !transfer_child_array_storage(object, archive, 0x3c, 0x44))
        return 0;
    return field<Children>(object, 0x44) == nullptr ||
        transfer_scene_children(object, archive, 0x3c, 0x44);
}

std::uint32_t __fastcall transfer_state_switch_descriptor_004135d0(void* object, void* edx, ::Archive* archive) {
    if (transfer_transform_base_00413350(object, edx, archive) != 1) return 0;
    std::int32_t version = 2;
    if (archive->transferBytes(&version, 4) == 0 || (!archive_writes(archive) && version < 1))
        return 0;
    // 00424840: Archive::transferString owns the label transfer.
    if (archive->transferString(archive_field<char*>(object, 0x3d)) == 0) return 0;
    if ((archive_writes(archive) || version >= 2) &&
        archive->transferBytes(archive_field(object, 0x3c), 1) == 0)
        return 0;
    if (!archive_writes(archive)) {
        // Read-time names at 00432e4c, 00432e54 and 00432e5c.
        if (compare_names_0042ded0(field<char*>(object, 0x3d), "weather") == 0 ||
            compare_names_0042ded0(field<char*>(object, 0x3d), "weekend") == 0 ||
            compare_names_0042ded0(field<char*>(object, 0x3d), "day_night") == 0)
            field<std::uint8_t>(object, 0x3c) = 1;
    }
    if (archive->transferBytes(archive_field(object, 0x41), 4) == 0 ||
        archive->transferBytes(archive_field(object, 0x45), 8) == 0 ||
        archive->transferPointer(archive_field<void*>(object, 0x4d),
            8u * field<std::uint32_t>(object, 0x41) + 8u) == 0 ||
        !transfer_child_array_storage(object, archive, 0x41, 0x51))
        return 0;

    if (field<Children>(object, 0x51) != nullptr) {
        const std::uint8_t saved = field<std::uint8_t>(archive, 0x0a);
        if (field<std::uint8_t>(object, 0x3c) != 0) field<std::uint8_t>(archive, 0x0a) = 0;
        // 00413751 exits on failure without restoring the archive byte.
        if (!transfer_scene_children(object, archive, 0x41, 0x51)) return 0;
        if (field<std::uint8_t>(object, 0x3c) != 0) field<std::uint8_t>(archive, 0x0a) = saved;
    }
    return 1;
}

std::uint32_t __fastcall transfer_transform_descriptor_00413780(void* object, void* edx, ::Archive* archive) {
    return transfer_transform_child(object, edx, archive);
}

std::uint32_t __fastcall transfer_animated_transform_descriptor_00413870(void* object, void* edx, ::Archive* archive) {
    if (transfer_transform_descriptor_00413780(object, edx, archive) != 1 || !transfer_version_one(archive))
        return 0;
    if (archive->transferString(archive_field<char*>(object, 0x70)) == 0 ||
        archive->transferBytes(archive_field(object, 0x74), 4) == 0)
        return 0;
    return archive->transferPointer(archive_field<void*>(object, 0x78),
        0x20u * field<std::uint32_t>(object, 0x74)) != 0;
}

std::uint32_t __fastcall transfer_billboard_descriptor_00413910(void* object, void* edx, ::Archive* archive) {
    return transfer_transform_child(object, edx, archive);
}

std::uint32_t __fastcall transfer_self_lighting_descriptor_00413a00(void* object, void* edx, ::Archive* archive) {
    if (transfer_transform_base_00413350(object, edx, archive) != 1 || !transfer_version_one(archive))
        return 0;
    for (std::size_t offset = 0x3c; offset < 0x3f; ++offset) {
        if (archive->transferBytes(archive_field(object, offset), 1) == 0) return 0;
    }
    return transfer_scene_doubles(object, archive, 0x3f, 0x87) &&
        archive->transferPersistentObject(archive_field<Child>(object, 0x87)) != 0;
}

void __fastcall destroy_group_descriptor_0040be30(void* object) {
    field<const SceneTable*>(object, 0) = &group_descriptor_vtable_0042f4d0;
    release_children(object, 0x3c, 0x40);
    destroy_transform_base_0040bd50(object);
}

void __fastcall destroy_lod_switch_descriptor_0040bfd0(void* object) {
    field<const SceneTable*>(object, 0) = &lod_switch_descriptor_vtable_0042f4e8;
    free_if_present(field<double*>(object, 0x40));
    field<double*>(object, 0x40) = nullptr;
    release_children(object, 0x3c, 0x44);
    destroy_transform_base_0040bd50(object);
}

void __fastcall destroy_state_switch_descriptor_0040c400(void* object) {
    field<const SceneTable*>(object, 0) = &state_switch_descriptor_vtable_0042f500;
    free_if_present(field<char*>(object, 0x3d));
    field<char*>(object, 0x3d) = nullptr;
    free_if_present(field<void*>(object, 0x4d));
    field<void*>(object, 0x4d) = nullptr;
    release_children(object, 0x41, 0x51);
    destroy_transform_base_0040bd50(object);
}

void __fastcall destroy_transform_descriptor_0040c590(void* object) {
    field<const SceneTable*>(object, 0) = &transform_descriptor_vtable_0042f518.common;
    ::PersistentObject::release(field<Child>(object, 0x6c));
    field<Child>(object, 0x6c) = nullptr;
    destroy_transform_base_0040bd50(object);
}

void __fastcall destroy_animated_transform_descriptor_0040c7f0(void* object) {
    field<const SceneTable*>(object, 0) = &animated_transform_descriptor_vtable_0042f534.common;
    free_if_present(field<char*>(object, 0x70));
    free_if_present(field<void*>(object, 0x78));
    field<void*>(object, 0x78) = nullptr;
    field<char*>(object, 0x70) = nullptr;
    field<std::uint32_t>(object, 0x74) = 0;
    destroy_transform_descriptor_0040c590(object);
}

void __fastcall destroy_billboard_descriptor_0040cae0(void* object) {
    field<const SceneTable*>(object, 0) = &billboard_descriptor_vtable_0042f550;
    ::PersistentObject::release(field<Child>(object, 0x6c));
    field<Child>(object, 0x6c) = nullptr;
    destroy_transform_base_0040bd50(object);
}

void __fastcall destroy_self_lighting_descriptor_0040cd20(void* object) {
    field<const SceneTable*>(object, 0) = &self_lighting_descriptor_vtable_0042f568;
    ::PersistentObject::release(field<Child>(object, 0x87));
    field<Child>(object, 0x87) = nullptr;
    destroy_transform_base_0040bd50(object);
}

const char* __fastcall name_child_node_00416ab0(void*) { return child_node_name_00432e84; }
const char* __fastcall name_grouping_node_00416af0(void*) { return grouping_node_name_00432e98; }
const char* __fastcall name_group_descriptor_00416b30(void*) { return group_name_00432eb0; }
const char* __fastcall name_lod_switch_descriptor_00416b70(void*) { return lod_switch_name_00432ec0; }
const char* __fastcall name_state_switch_descriptor_00416bb0(void*) { return state_switch_name_00432ed4; }
const char* __fastcall name_transform_descriptor_00416bf0(void*) { return transform_name_00432eec; }
const char* __fastcall name_animated_transform_descriptor_00416c30(void*) { return animated_transform_name_00432f00; }
const char* __fastcall name_billboard_descriptor_00416c70(void*) { return billboard_name_00432f1c; }
const char* __fastcall name_self_lighting_descriptor_00416cb0(void*) { return self_lighting_name_00432f30; }

namespace {
template<void (__fastcall* Destroy)(void*)>
void* delete_descriptor(void* object, std::uint32_t flags) {
    Destroy(object);
    if ((flags & 1) != 0) free_if_present(object);
    return object;
}
}

void* __fastcall delete_child_node_00416ac0(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_scene_base_0040bd20>(object, flags);
}
void* __fastcall delete_grouping_node_00416b00(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_transform_base_0040bd50>(object, flags);
}
void* __fastcall delete_group_descriptor_00416b40(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_group_descriptor_0040be30>(object, flags);
}
void* __fastcall delete_lod_switch_descriptor_00416b80(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_lod_switch_descriptor_0040bfd0>(object, flags);
}
void* __fastcall delete_state_switch_descriptor_00416bc0(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_state_switch_descriptor_0040c400>(object, flags);
}
void* __fastcall delete_transform_descriptor_00416c00(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_transform_descriptor_0040c590>(object, flags);
}
void* __fastcall delete_animated_transform_descriptor_00416c40(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_animated_transform_descriptor_0040c7f0>(object, flags);
}
void* __fastcall delete_billboard_descriptor_00416c80(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_billboard_descriptor_0040cae0>(object, flags);
}
void* __fastcall delete_self_lighting_descriptor_00416cc0(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_self_lighting_descriptor_0040cd20>(object, flags);
}

void __fastcall describe_group_descriptor_0040be90(void* object, void* edx, void* context) {
    void* description;
    begin_clone_description_0040bb20(&description, edx, context, object);
    describe_children(object, context, 0x3c, 0x40);
    end_clone_description_0040bb70(&description);
}

void __fastcall describe_lod_switch_descriptor_0040c120(void* object, void* edx, void* context) {
    void* description;
    begin_clone_description_0040bb20(&description, edx, context, object);
    const auto* const indent = static_cast<char*>(context) + 4;
    print_config_0042519b("%sx, y, z = %f, %f, %f\n", indent,
        field<double>(object, 0x48).value, field<double>(object, 0x50).value, field<double>(object, 0x58).value);
    for (std::int32_t i = 0; i < field<std::int32_t>(object, 0x3c); ++i) {
        print_config_0042519b("%sdist = %f\n", indent, field<double*>(object, 0x40)[i]);
        auto* const child = field<Children>(object, 0x44)[i];
        method<Describe, 3>(child)(child, nullptr, context);
    }
    end_clone_description_0040bb70(&description);
}

void __fastcall describe_state_switch_descriptor_0040c480(void* object, void* edx, void* context) {
    void* description;
    begin_clone_description_0040bb20(&description, edx, context, object);
    describe_children(object, context, 0x41, 0x51);
    end_clone_description_0040bb70(&description);
}

void __fastcall describe_transform_descriptor_0040c6c0(void* object, void* edx, void* context) {
    void* description;
    begin_clone_description_0040bb20(&description, edx, context, object);
    const auto* const indent = static_cast<char*>(context) + 4;
    print_config_0042519b("%sx, y, z = %f, %f, %f\n", indent,
        field<double>(object, 0x3c).value, field<double>(object, 0x44).value, field<double>(object, 0x4c).value);
    print_config_0042519b("%spitch, yaw, roll = %f, %f, %f\n", indent,
        field<double>(object, 0x5c).value, field<double>(object, 0x54).value, field<double>(object, 0x64).value);
    describe_child(field<Child>(object, 0x6c), context);
    end_clone_description_0040bb70(&description);
}

void __fastcall describe_animated_transform_descriptor_0040c9f0(void* object, void* edx, void* context) {
    void* description;
    begin_clone_description_0040bb20(&description, edx, context, object);
    describe_child(field<Child>(object, 0x6c), context);
    end_clone_description_0040bb70(&description);
}

void __fastcall describe_billboard_descriptor_0040cba0(void* object, void* edx, void* context) {
    void* description;
    begin_clone_description_0040bb20(&description, edx, context, object);
    const auto* const indent = static_cast<char*>(context) + 4;
    print_config_0042519b("%stranslate x, y, z = %f, %f, %f\n", indent,
        field<double>(object, 0x3c).value, field<double>(object, 0x44).value, field<double>(object, 0x4c).value);
    print_config_0042519b("%saxis x, y, z = %f, %f, %f\n", indent,
        field<double>(object, 0x54).value, field<double>(object, 0x5c).value, field<double>(object, 0x64).value);
    describe_child(field<Child>(object, 0x6c), context);
    end_clone_description_0040bb70(&description);
}

void __fastcall describe_self_lighting_descriptor_0040ce20(void* object, void* edx, void* context) {
    void* description;
    begin_clone_description_0040bb20(&description, edx, context, object);
    const auto* const indent = static_cast<char*>(context) + 4;
    print_config_0042519b("%sdiffuse light set, r, g, b = %s, %f, %f, %f\n", indent,
        field<std::uint8_t>(object, 0x3c) ? "true" : "false",
        field<double>(object, 0x3f).value, field<double>(object, 0x47).value, field<double>(object, 0x4f).value);
    print_config_0042519b("%sspecular light set, r, g, b = %s, %f, %f, %f\n", indent,
        field<std::uint8_t>(object, 0x3d) ? "true" : "false",
        field<double>(object, 0x57).value, field<double>(object, 0x5f).value, field<double>(object, 0x67).value);
    print_config_0042519b("%sambient light set, r, g, b = %s, %f, %f, %f\n", indent,
        field<std::uint8_t>(object, 0x3e) ? "true" : "false",
        field<double>(object, 0x6f).value, field<double>(object, 0x77).value, field<double>(object, 0x7f).value);
    describe_child(field<Child>(object, 0x87), context);
    end_clone_description_0040bb70(&description);
}

void* __fastcall visit_group_descriptor_0040bed0(void* object, void* edx, void* context) {
    return visit_children(object, edx, context, 0x3c, 0x40);
}
void* __fastcall visit_lod_switch_descriptor_0040c1b0(void* object, void* edx, void* context) {
    return visit_children(object, edx, context, 0x3c, 0x44);
}
void* __fastcall visit_state_switch_descriptor_0040c4c0(void* object, void* edx, void* context) {
    return visit_children(object, edx, context, 0x41, 0x51);
}
void* __fastcall visit_transform_descriptor_0040c750(void* object, void* edx, void* context) {
    return visit_child(object, edx, context, 0x6c);
}
void* __fastcall visit_animated_transform_descriptor_0040ca20(void* object, void* edx, void* context) {
    return visit_child(object, edx, context, 0x6c);
}
void* __fastcall visit_billboard_descriptor_0040cc30(void* object, void* edx, void* context) {
    return visit_child(object, edx, context, 0x6c);
}
void* __fastcall visit_self_lighting_descriptor_0040cf10(void* object, void* edx, void* context) {
    return visit_child(object, edx, context, 0x87);
}

bool __fastcall copy_group_descriptor_0040bdb0(void* object, void* edx, void* destination, void* context) {
    if (!copy_transform_base_0040bd60(object, edx, destination, context)) return false;
    field<std::int32_t>(destination, 0x3c) = field<std::int32_t>(object, 0x3c);
    auto* const children = allocate_bytes<Child>(4u * field<std::uint32_t>(object, 0x3c));
    field<Children>(destination, 0x40) = children;
    if (children == nullptr) return false;
    for (std::int32_t i = 0; i < field<std::int32_t>(object, 0x3c); ++i) {
        if (!clone_array_element(object, destination, context, 0x40, i)) return false;
    }
    return true;
}

bool __fastcall copy_lod_switch_descriptor_0040c040(void* object, void* edx, void* destination, void* context) {
    if (!copy_transform_base_0040bd60(object, edx, destination, context)) return false;
    field<std::int32_t>(destination, 0x3c) = field<std::int32_t>(object, 0x3c);
    copy_words<0x48>(object, destination, std::make_index_sequence<6>{});
    field<std::uint8_t>(destination, 0x60) = field<std::uint8_t>(object, 0x60);
    auto* const distances = allocate_bytes<double>(8u * field<std::uint32_t>(object, 0x3c));
    field<double*>(destination, 0x40) = distances;
    auto* const children = allocate_bytes<Child>(4u * field<std::uint32_t>(object, 0x3c));
    field<Children>(destination, 0x44) = children;
    if (distances == nullptr || children == nullptr) return false;
    for (std::int32_t i = 0; i < field<std::int32_t>(object, 0x3c); ++i) {
        std::memcpy(&field<double*>(destination, 0x40)[i],
                    &field<double*>(object, 0x40)[i], sizeof(double));
        if (!clone_array_element(object, destination, context, 0x44, i)) return false;
    }
    return true;
}

struct StateSwitchRecord { std::uint32_t words[2]; };
NR_ASSERT_LAYOUT_32((sizeof(StateSwitchRecord) == 8), "");

bool __fastcall copy_state_switch_descriptor_0040c270(void* object, void* edx, void* destination, void* context) {
    if (!copy_transform_base_0040bd60(object, edx, destination, context)) return false;
    field<std::uint8_t>(destination, 0x3c) = field<std::uint8_t>(object, 0x3c);
    copy_words<0x41>(object, destination, std::make_index_sequence<3>{});
    const auto bytes = static_cast<std::uint32_t>(std::strlen(field<char*>(object, 0x3d)) + 1);
    auto* const label = allocate_bytes<char>(bytes);
    field<char*>(destination, 0x3d) = label;
    auto* const records = allocate_bytes<StateSwitchRecord>(8u * field<std::uint32_t>(object, 0x41));
    field<StateSwitchRecord*>(destination, 0x4d) = records;
    auto* const children = allocate_bytes<Child>(4u * field<std::uint32_t>(object, 0x41));
    field<Children>(destination, 0x51) = children;
    if (label == nullptr || records == nullptr || children == nullptr) return false;
    copy_c_string(label, field<char*>(object, 0x3d));
    for (std::int32_t i = 0; i < field<std::int32_t>(object, 0x41); ++i) {
        field<StateSwitchRecord*>(destination, 0x4d)[i] = field<StateSwitchRecord*>(object, 0x4d)[i];
        if (!clone_array_element(object, destination, context, 0x51, i)) return false;
    }
    return true;
}

bool __fastcall copy_transform_descriptor_0040c630(void* object, void* edx, void* destination, void* context) {
    if (!copy_transform_base_0040bd60(object, edx, destination, context)) return false;
    copy_words<0x3c>(object, destination, std::make_index_sequence<12>{});
    return clone_child(object, destination, context, 0x6c);
}

namespace {
bool copy_animation(void* object, void* destination) {
    field<std::uint32_t>(destination, 0x74) = field<std::uint32_t>(object, 0x74);
    const auto bytes = static_cast<std::uint32_t>(std::strlen(field<char*>(object, 0x70)) + 1);
    auto* const name = allocate_bytes<char>(bytes);
    field<char*>(destination, 0x70) = name;
    if (name == nullptr) return false;
    copy_c_string(name, field<char*>(object, 0x70));
    auto* const keys = allocate_bytes<unsigned char>(0x20u * field<std::uint32_t>(object, 0x74));
    field<unsigned char*>(destination, 0x78) = keys;
    if (keys == nullptr) return false;
    const auto key_bytes = 0x20u * field<std::uint32_t>(object, 0x74);
    if (key_bytes != 0) std::memcpy(keys, field<unsigned char*>(object, 0x78), key_bytes);
    return true;
}
}

bool __fastcall copy_animated_transform_descriptor_0040c940(void* object, void* edx, void* destination, void* context) {
    return copy_transform_descriptor_0040c630(object, edx, destination, context) &&
        copy_animation(object, destination);
}

bool __fastcall copy_billboard_descriptor_0040cb10(void* object, void* edx, void* destination, void* context) {
    if (!copy_transform_base_0040bd60(object, edx, destination, context)) return false;
    copy_words<0x3c>(object, destination, std::make_index_sequence<12>{});
    return clone_child(object, destination, context, 0x6c);
}

bool __fastcall copy_self_lighting_descriptor_0040cd50(void* object, void* edx, void* destination, void* context) {
    if (!copy_transform_base_0040bd60(object, edx, destination, context)) return false;
    field<std::uint8_t>(destination, 0x3c) = field<std::uint8_t>(object, 0x3c);
    field<std::uint8_t>(destination, 0x3d) = field<std::uint8_t>(object, 0x3d);
    field<std::uint8_t>(destination, 0x3e) = field<std::uint8_t>(object, 0x3e);
    copy_words<0x3f>(object, destination, std::make_index_sequence<18>{});
    return clone_child(object, destination, context, 0x87);
}

namespace {
template<::PersistentObject* (__cdecl* Create)(), bool (__fastcall* Copy)(void*, void*, void*, void*)>
::PersistentObject* clone_descriptor(void* object, void* edx, void* context) {
    if (auto* existing = method<Clone, 3>(context)(context, edx, object)) return existing;
    auto* const copy = Create();
    if (copy == nullptr) return nullptr;
    if (!Copy(object, nullptr, copy, context)) {
        ::PersistentObject::release(copy);
        return nullptr;
    }
    const auto* const table = dispatch(context);
    table_slot<Publish, 2>(table)(context, table, object, copy);
    return copy;
}

void share_transform_child(void* object, void* destination) {
    const Child child = field<Child>(object, 0x6c);
    field<Child>(destination, 0x6c) = child;
    if (child != nullptr) field<std::uint32_t>(child, 4) = field<std::uint32_t>(child, 4) + 1;
}
}

::PersistentObject* __fastcall clone_group_descriptor_0040bf10(void* object, void* edx, void* context) {
    return clone_descriptor<create_GroupDescriptor_0040adc0, copy_group_descriptor_0040bdb0>(object, edx, context);
}
::PersistentObject* __fastcall clone_lod_switch_descriptor_0040c1f0(void* object, void* edx, void* context) {
    return clone_descriptor<create_LodSwitchDescriptor_0040ae30, copy_lod_switch_descriptor_0040c040>(object, edx, context);
}
::PersistentObject* __fastcall clone_state_switch_descriptor_0040c500(void* object, void* edx, void* context) {
    return clone_descriptor<create_StateSwitchDescriptor_0040aea0, copy_state_switch_descriptor_0040c270>(object, edx, context);
}
::PersistentObject* __fastcall clone_transform_descriptor_0040c780(void* object, void* edx, void* context) {
    return clone_descriptor<create_TransformDescriptor_0040af80, copy_transform_descriptor_0040c630>(object, edx, context);
}
::PersistentObject* __fastcall clone_animated_transform_descriptor_0040ca50(void* object, void* edx, void* context) {
    return clone_descriptor<create_AnimatedTransformDescriptor_0040af10, copy_animated_transform_descriptor_0040c940>(object, edx, context);
}
::PersistentObject* __fastcall clone_billboard_descriptor_0040cc60(void* object, void* edx, void* context) {
    return clone_descriptor<create_BillboardDescriptor_0040aff0, copy_billboard_descriptor_0040cb10>(object, edx, context);
}
::PersistentObject* __fastcall clone_self_lighting_descriptor_0040cf40(void* object, void* edx, void* context) {
    return clone_descriptor<create_SelfLightingDescriptor_0040b060, copy_self_lighting_descriptor_0040cd50>(object, edx, context);
}

::PersistentObject* __fastcall copy_transform_direct_0040c5c0(void* object) {
    auto* const copy = create_TransformDescriptor_0040af80();
    // Native direct copies require that the factory succeeds.
    copy_words<0x3c>(object, copy, std::make_index_sequence<12>{});
    share_transform_child(object, copy);
    return copy;
}

::PersistentObject* __fastcall copy_animated_transform_direct_0040c840(void* object) {
    auto* const copy = create_AnimatedTransformDescriptor_0040af10();
    copy_words<0x3c>(object, copy, std::make_index_sequence<12>{});
    // The direct copy still shares the child if the animation allocation fails.
    copy_animation(object, copy);
    share_transform_child(object, copy);
    return copy;
}

const SceneBaseTable child_node_table_0042f4a0 = {{
    transfer_scene_base_004132f0, name_child_node_00416ab0, delete_child_node_00416ac0,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70}, pure_call_004249fe};
const SceneBaseTable grouping_node_table_0042f4b8 = {{
    transfer_transform_base_00413350, name_grouping_node_00416af0, delete_grouping_node_00416b00,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70}, pure_call_004249fe};
const SceneTable group_descriptor_vtable_0042f4d0 = {{
    transfer_group_descriptor_004133c0, name_group_descriptor_00416b30, delete_group_descriptor_00416b40,
    describe_group_descriptor_0040be90, visit_group_descriptor_0040bed0}, clone_group_descriptor_0040bf10};
const SceneTable lod_switch_descriptor_vtable_0042f4e8 = {{
    transfer_lod_switch_descriptor_00413480, name_lod_switch_descriptor_00416b70, delete_lod_switch_descriptor_00416b80,
    describe_lod_switch_descriptor_0040c120, visit_lod_switch_descriptor_0040c1b0}, clone_lod_switch_descriptor_0040c1f0};
const SceneTable state_switch_descriptor_vtable_0042f500 = {{
    transfer_state_switch_descriptor_004135d0, name_state_switch_descriptor_00416bb0, delete_state_switch_descriptor_00416bc0,
    describe_state_switch_descriptor_0040c480, visit_state_switch_descriptor_0040c4c0}, clone_state_switch_descriptor_0040c500};
const TransformTable transform_descriptor_vtable_0042f518 = {{{
    transfer_transform_descriptor_00413780, name_transform_descriptor_00416bf0, delete_transform_descriptor_00416c00,
    describe_transform_descriptor_0040c6c0, visit_transform_descriptor_0040c750}, clone_transform_descriptor_0040c780},
    copy_transform_direct_0040c5c0};
const TransformTable animated_transform_descriptor_vtable_0042f534 = {{{
    transfer_animated_transform_descriptor_00413870, name_animated_transform_descriptor_00416c30, delete_animated_transform_descriptor_00416c40,
    describe_animated_transform_descriptor_0040c9f0, visit_animated_transform_descriptor_0040ca20}, clone_animated_transform_descriptor_0040ca50},
    copy_animated_transform_direct_0040c840};
const SceneTable billboard_descriptor_vtable_0042f550 = {{
    transfer_billboard_descriptor_00413910, name_billboard_descriptor_00416c70, delete_billboard_descriptor_00416c80,
    describe_billboard_descriptor_0040cba0, visit_billboard_descriptor_0040cc30}, clone_billboard_descriptor_0040cc60};
const SceneTable self_lighting_descriptor_vtable_0042f568 = {{
    transfer_self_lighting_descriptor_00413a00, name_self_lighting_descriptor_00416cb0, delete_self_lighting_descriptor_00416cc0,
    describe_self_lighting_descriptor_0040ce20, visit_self_lighting_descriptor_0040cf10}, clone_self_lighting_descriptor_0040cf40};
}
