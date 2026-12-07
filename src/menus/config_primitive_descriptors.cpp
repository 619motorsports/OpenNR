#include "../platform/msvc_alias.h"
#include "../runtime/rts.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::menus::config {
extern const std::uintptr_t clone_node_base_table_0042f6b8[];
extern const std::uintptr_t clone_node_table_0042f70c[];
extern const std::uintptr_t clone_object_table_0042f744[];
void* __fastcall construct_clone_node_base_00411150(void*);
void __fastcall destroy_clone_base_0040bbb0(void*);
bool __fastcall copy_clone_base_0040bc80(void*, void*, void*, void*);
std::uint32_t __fastcall transfer_clone_base_00413290(void*, void*, Archive*);
void* __fastcall begin_clone_description_0040bb20(void*, void*, void*, void*);
void __fastcall end_clone_description_0040bb70(void*);
void __cdecl pure_call_004249fe();
void __fastcall write_config_descriptor_0040bc50(void*, void*, void*);
void* __fastcall dispatch_descriptor_cleanup_0040bc70(void*, void*, void*);
std::int32_t __cdecl print_config_0042519b(const char*, ...);
PersistentObject* __cdecl create_TriStripDescriptor_0040b450();
PersistentObject* __cdecl create_TriFanDescriptor_0040b4c0();
PersistentObject* __cdecl create_clone_node_0040b530();
PersistentObject* __cdecl create_BiCubicPatchDescriptor_0040b5a0();
PersistentObject* __cdecl create_clone_object_0040b620();

using Transfer = std::uint32_t (__fastcall*)(void*, void*, Archive*);
using Name = const char* (__fastcall*)(void*);
using Delete = void* (__fastcall*)(void*, void*, std::uint32_t);
using Describe = void (__fastcall*)(void*, void*, void*);
using Notify = void* (__fastcall*)(void*, void*, void*);
using Clone = PersistentObject* (__fastcall*)(void*, void*, void*);
using VisitTriangles = void (__fastcall*)(void*, void*, void*);
struct PrimitiveTable {
    Transfer transfer;
    Name name;
    Delete dispose;
    Describe describe;
    Notify notify;
    Clone clone;
    VisitTriangles triangles;
};
NR_ASSERT_LAYOUT_32((sizeof(PrimitiveTable) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(PrimitiveTable, triangles) == 0x18), "");

namespace {

void* at(void* object, std::size_t offset) {
    return static_cast<std::uint8_t*>(object) + offset;
}
template<class T> T volatile& field(void* object, std::size_t offset) {
    return *static_cast<T*>(at(object, offset));
}
const std::uintptr_t* dispatch_table(void* object) {
    return field<const std::uintptr_t*>(object, 0);
}

#pragma pack(push, 1)
struct ArchiveModeView {
    std::uint8_t prefix[5];
    std::uint32_t mode;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(ArchiveModeView, mode) == 5), "");

bool transfer_version_one(Archive* archive) {
    std::uint32_t version = 1;
    return archive->transferBytes(&version, 4) != 0 &&
        (reinterpret_cast<const volatile ArchiveModeView*>(archive)->mode != 0 || version == 1);
}

char primitive_base_name_00433084[] = "PrimitiveGeometryDescriptor";
char tri_strip_name_004330a0[] = "TriStripDescriptor";
char tri_fan_name_004330b4[] = "TriFanDescriptor";
char tri_list_name_004330c8[] = "TriListDescriptor";
char geometry_name_004330f4[] = "GeometryDescriptor";
char bicubic_patch_name_004330dc[] = "BiCubicPatchDescriptor";
char tri_strip_count_format_00432b08[] = "%snum_vertices = %d\n";
char tri_fan_count_format_00432b20[] = "%snum_vertices = %d\n";
char tri_list_count_format_00432b38[] = "%snum_vertices = %d\n";
}

extern const PrimitiveTable tri_strip_descriptor_vtable_0042f6d4;
extern const PrimitiveTable tri_fan_descriptor_vtable_0042f6f0;
extern const PrimitiveTable bicubic_patch_descriptor_vtable_0042f728;

void* __cdecl allocate_primitive_indices_00411170(std::uint32_t count) {
    void* storage;
    return ::_memAlloc(&storage, count << 2) != 0 ? storage : nullptr;
}

void __fastcall destroy_primitive_base_004111a0(void* object) {
    auto* const child = field<PersistentObject*>(object, 0xc);
    field<const std::uintptr_t*>(object, 0) = clone_node_base_table_0042f6b8;
    PersistentObject::release(child);
    field<PersistentObject*>(object, 0xc) = nullptr;
    destroy_clone_base_0040bbb0(object);
}

bool __fastcall copy_primitive_base_004111d0(void* object, void* edx, void* dest, void* context) {
    if (!copy_clone_base_0040bc80(object, edx, dest, context)) return false;
    auto* const child = field<PersistentObject*>(object, 0xc);
    if (!child) return true;
    const auto* const table = dispatch_table(child);
    auto* const copy = reinterpret_cast<Clone>(table[5])(child, nullptr, context);
    field<PersistentObject*>(dest, 0xc) = copy;
    return copy != nullptr;
}

std::uint32_t __fastcall transfer_primitive_base_00415580(void* object, void* edx, Archive* archive) {
    if (transfer_clone_base_00413290(object, edx, archive) != 1 || !transfer_version_one(archive)) return 0;
    return archive->transferPersistentObject(static_cast<PersistentObject**>(at(object, 0xc))) != 0;
}

// The base and patch have no triangle callback.
void __fastcall visit_empty_primitive_00417010(void*, void*, void*) {}

namespace {
void* construct_indexed(void* object, const PrimitiveTable& table) {
    construct_clone_node_base_00411150(object);
    field<const PrimitiveTable*>(object, 0) = &table;
    field<std::uint32_t>(object, 0x10) = 0;
    field<void*>(object, 0x14) = nullptr;
    return object;
}

void destroy_indexed(void* object, const void* table) {
    auto* const indices = field<void*>(object, 0x14);
    field<const void*>(object, 0) = table;
    if (indices) ::_memFree(indices);
    field<void*>(object, 0x14) = nullptr;
    field<std::uint32_t>(object, 0x10) = 0;
    destroy_primitive_base_004111a0(object);
}

void* delete_storage(void* object, std::uint32_t flags) {
    if ((flags & 1u) != 0 && object) ::_memFree(object);
    return object;
}

void copy_words(void* dest, const void* source, std::uint32_t words) {
    auto* output = static_cast<volatile std::uint32_t*>(dest);
    auto* input = static_cast<const volatile std::uint32_t*>(source);
    while (words != 0) {
        *output++ = *input++;
        --words;
    }
}

bool copy_indexed(void* object, void* edx, void* dest, void* context) {
    if (!copy_primitive_base_004111d0(object, edx, dest, context)) return false;
    field<std::uint32_t>(dest, 0x10) = field<std::uint32_t>(object, 0x10);
    if (!field<void*>(object, 0x14)) return true;
    auto* const indices = allocate_primitive_indices_00411170(field<std::uint32_t>(object, 0x10));
    field<void*>(dest, 0x14) = indices;
    if (!indices) return false;
    const auto count = field<std::uint32_t>(object, 0x10);
    copy_words(indices, field<void*>(object, 0x14), (count << 2) >> 2);
    return true;
}

void describe_indexed(void* object, void* edx, void* context, const char* format) {
    begin_clone_description_0040bb20(&context, edx, context, object);
    print_config_0042519b(format, static_cast<char*>(at(context, 4)), field<std::int32_t>(object, 0x10));
    end_clone_description_0040bb70(&context);
}

std::uint32_t transfer_indexed(void* object, void* edx, Archive* archive) {
    if (transfer_primitive_base_00415580(object, edx, archive) != 1 ||
        !transfer_version_one(archive) || archive->transferBytes(at(object, 0x10), 4) == 0) return 0;
    const auto count = field<std::int32_t>(object, 0x10);
    if (count > 0x4098) return 0;
    return archive->transferPointer(static_cast<void**>(at(object, 0x14)),
        static_cast<std::uint32_t>(count) << 2) != 0;
}

using Publish = void (__fastcall*)(void*, const std::uintptr_t*, void*, PersistentObject*);
template<auto Create, auto Copy>
PersistentObject* clone_primitive(void* object, void* edx, void* context) {
    const auto* table = dispatch_table(context);
    if (auto* copy = reinterpret_cast<Clone>(table[3])(context, edx, object)) return copy;
    auto* const copy = Create();
    if (!copy) return nullptr;
    if (!Copy(object, nullptr, copy, context)) {
        PersistentObject::release(copy);
        return nullptr;
    }
    table = dispatch_table(context);
    reinterpret_cast<Publish>(table[2])(context, table, object, copy);
    return copy;
}

using TriangleCallback = void (__fastcall*)(void*, void*, const volatile std::uint32_t*);
void emit_triangle(void* visitor, std::uint32_t (&triangle)[3]) {
    const auto* const table = dispatch_table(visitor);
    reinterpret_cast<TriangleCallback>(table[0])(visitor, const_cast<std::uintptr_t*>(table), triangle);
}
}

__declspec(noinline) void* __fastcall construct_TriStripDescriptor_00411220(void* object) {
    return construct_indexed(object, tri_strip_descriptor_vtable_0042f6d4);
}
__declspec(noinline) void* __fastcall construct_TriFanDescriptor_004113f0(void* object) {
    return construct_indexed(object, tri_fan_descriptor_vtable_0042f6f0);
}
__declspec(noinline) void* __fastcall construct_BiCubicPatchDescriptor_004117b0(void* object) {
    construct_clone_node_base_00411150(object);
    field<const PrimitiveTable*>(object, 0) = &bicubic_patch_descriptor_vtable_0042f728;
    return object;
}

void __fastcall destroy_tri_strip_00411240(void* object) {
    destroy_indexed(object, &tri_strip_descriptor_vtable_0042f6d4);
}
void __fastcall destroy_tri_fan_00411410(void* object) {
    destroy_indexed(object, &tri_fan_descriptor_vtable_0042f6f0);
}
void __fastcall destroy_bicubic_patch_004117d0(void* object) {
    field<const PrimitiveTable*>(object, 0) = &bicubic_patch_descriptor_vtable_0042f728;
    destroy_primitive_base_004111a0(object);
}

void __fastcall visit_tri_strip_00411270(void* object, void*, void* visitor) {
    auto remaining = static_cast<std::int32_t>(field<std::uint32_t>(object, 0x10) - 2u);
    const auto* indices = field<const std::uint32_t*>(object, 0x14);
    unsigned second = 2;
    for (; remaining > 0; --remaining, ++indices) {
        const auto a = indices[0];
        const auto c = indices[3 - second];
        if (a != c) {
            const auto b = indices[second];
            if (a != b && b != c) {
                std::uint32_t triangle[] = {a, b, c};
                emit_triangle(visitor, triangle);
            }
        }
        second = 3 - second;
    }
}

void __fastcall visit_tri_fan_00411440(void* object, void*, void* visitor) {
    auto remaining = static_cast<std::int32_t>(field<std::uint32_t>(object, 0x10) - 2u);
    const auto* indices = field<const std::uint32_t*>(object, 0x14);
    if (remaining <= 0) return;
    ++indices;
    for (; remaining > 0; --remaining, ++indices) {
        std::uint32_t triangle[] = {field<const std::uint32_t*>(object, 0x14)[0], indices[0], indices[1]};
        emit_triangle(visitor, triangle);
    }
}

bool __fastcall copy_tri_strip_004112f0(void* object, void* edx, void* dest, void* context) {
    return copy_indexed(object, edx, dest, context);
}
bool __fastcall copy_tri_fan_00411490(void* object, void* edx, void* dest, void* context) {
    return copy_indexed(object, edx, dest, context);
}
bool __fastcall copy_bicubic_patch_004117e0(void* object, void* edx, void* dest, void* context) {
    if (!copy_primitive_base_004111d0(object, edx, dest, context)) return false;
    copy_words(at(dest, 0x10), at(object, 0x10), 16);
    for (std::size_t offset = 0x50; offset < 0x80; offset += 4)
        field<std::uint32_t>(dest, offset) = field<std::uint32_t>(object, offset);
    return true;
}

void __fastcall describe_tri_strip_00411360(void* object, void* edx, void* context) {
    describe_indexed(object, edx, context, tri_strip_count_format_00432b08);
}
void __fastcall describe_tri_fan_00411500(void* object, void* edx, void* context) {
    describe_indexed(object, edx, context, tri_fan_count_format_00432b20);
}

PersistentObject* __fastcall clone_tri_strip_004113a0(void* object, void* edx, void* context) {
    return clone_primitive<create_TriStripDescriptor_0040b450, copy_tri_strip_004112f0>(object, edx, context);
}
PersistentObject* __fastcall clone_tri_fan_00411540(void* object, void* edx, void* context) {
    return clone_primitive<create_TriFanDescriptor_0040b4c0, copy_tri_fan_00411490>(object, edx, context);
}
PersistentObject* __fastcall clone_bicubic_patch_00411860(void* object, void* edx, void* context) {
    return clone_primitive<create_BiCubicPatchDescriptor_0040b5a0, copy_bicubic_patch_004117e0>(object, edx, context);
}

std::uint32_t __fastcall transfer_tri_strip_004155f0(void* object, void* edx, Archive* archive) {
    return transfer_indexed(object, edx, archive);
}
std::uint32_t __fastcall transfer_tri_fan_00415690(void* object, void* edx, Archive* archive) {
    return transfer_indexed(object, edx, archive);
}
std::uint32_t __fastcall transfer_patch_words_004157d0(void* object, void*, Archive* archive, std::uint32_t*) {
    return archive->transferBytes(at(object, 0x10), 0x40) != 0;
}
std::uint32_t __fastcall transfer_patch_pairs_004157f0(void* object, void*, Archive* archive, std::uint32_t*) {
    return archive->transferBytes(at(object, 0x50), 8) != 0 &&
        archive->transferBytes(at(object, 0x58), 8) != 0;
}
std::uint32_t __fastcall transfer_patch_quads_00415830(void* object, void*, Archive* archive, std::uint32_t*) {
    return archive->transferBytes(at(object, 0x60), 0x10) != 0 &&
        archive->transferBytes(at(object, 0x70), 0x10) != 0;
}
std::uint32_t __fastcall transfer_bicubic_patch_00415870(void* object, void* edx, Archive* archive) {
    if (!transfer_primitive_base_00415580(object, edx, archive)) return 0;
    std::uint32_t version = 1;
    if (archive->transferBytes(&version, 4) == 0 ||
        (reinterpret_cast<const volatile ArchiveModeView*>(archive)->mode == 0 && version != 1)) return 0;
    return transfer_patch_words_004157d0(object, nullptr, archive, &version) != 0 &&
        transfer_patch_pairs_004157f0(object, nullptr, archive, &version) != 0 &&
        transfer_patch_quads_00415830(object, nullptr, archive, &version) != 0;
}

// Config 004115B0. Free the index array before releasing the base.
void __fastcall destroy_tri_list_004115b0(void* object) {
    destroy_indexed(object, clone_node_table_0042f70c);
}

// Config 004115E0. A list emits complete triples, including repeated indices.
void __fastcall visit_tri_list_004115e0(void* object, void*, void* visitor) {
    auto triangles = field<std::int32_t>(object, 0x10) / 3;
    auto* indices = field<const volatile std::uint32_t*>(object, 0x14);
    for (; triangles > 0; --triangles, indices += 3) {
        std::uint32_t triangle[]{indices[0], indices[1], indices[2]};
        emit_triangle(visitor, triangle);
    }
}

bool __fastcall copy_tri_list_004116b0(void* object, void* edx, void* dest, void* context) {
    return copy_indexed(object, edx, dest, context);
}
void __fastcall describe_tri_list_00411720(void* object, void* edx, void* context) {
    describe_indexed(object, edx, context, tri_list_count_format_00432b38);
}
PersistentObject* __fastcall clone_tri_list_00411760(void* object, void* edx, void* context) {
    return clone_primitive<create_clone_node_0040b530, copy_tri_list_004116b0>(object, edx, context);
}
std::uint32_t __fastcall transfer_tri_list_00415730(void* object, void* edx, Archive* archive) {
    return transfer_indexed(object, edx, archive);
}
const char* __fastcall name_tri_list_004170e0(void*) {
    return tri_list_name_004330c8;
}
void* __fastcall delete_tri_list_004170f0(void* object, void*, std::uint32_t flags) {
    destroy_tri_list_004115b0(object);
    return delete_storage(object, flags);
}

extern const std::uintptr_t clone_node_table_0042f70c[] = {
    reinterpret_cast<std::uintptr_t>(&transfer_tri_list_00415730),
    reinterpret_cast<std::uintptr_t>(&name_tri_list_004170e0),
    reinterpret_cast<std::uintptr_t>(&delete_tri_list_004170f0),
    reinterpret_cast<std::uintptr_t>(&describe_tri_list_00411720),
    reinterpret_cast<std::uintptr_t>(&dispatch_descriptor_cleanup_0040bc70),
    reinterpret_cast<std::uintptr_t>(&clone_tri_list_00411760),
    reinterpret_cast<std::uintptr_t>(&visit_tri_list_004115e0),
};
NR_ASSERT_LAYOUT_32((sizeof(clone_node_table_0042f70c) == 0x1c), "");

// Config 004118D0. Read the second child after releasing the first.
void __fastcall destroy_geometry_004118d0(void* object) {
    auto* first = field<PersistentObject*>(object, 0x0c);
    field<const std::uintptr_t*>(object, 0) = clone_object_table_0042f744;
    PersistentObject::release(first);
    PersistentObject::release(field<PersistentObject*>(object, 0x10));
    field<PersistentObject*>(object, 0x0c) = nullptr;
    field<PersistentObject*>(object, 0x10) = nullptr;
    destroy_clone_base_0040bbb0(object);
}

bool __fastcall copy_geometry_00411900(void* object, void* edx, void* dest, void* context) {
    if (!copy_clone_base_0040bc80(object, edx, dest, context))
        return false;
    bool ok = true;
    for (std::size_t offset = 0x0c; offset <= 0x10; offset += 4) {
        auto* child = field<void*>(object, offset);
        if (child != nullptr && ok) {
            const auto* table = dispatch_table(child);
            auto* copy = reinterpret_cast<Clone>(table[5])(child, nullptr, context);
            field<PersistentObject*>(dest, offset) = copy;
            ok = copy != nullptr;
        }
    }
    return ok;
}

void __fastcall describe_geometry_00411960(void* object, void* edx, void* context) {
    begin_clone_description_0040bb20(&context, edx, context, object);
    const auto describe = [context](void* child) {
        const auto* table = dispatch_table(child);
        reinterpret_cast<Describe>(table[3])(child, nullptr, context);
    };
    if (auto* vertices = field<void*>(object, 0x0c))
        describe(vertices);
    for (auto* item = field<void*>(object, 0x10); item != nullptr; item = field<void*>(item, 0x0c))
        describe(item);
    end_clone_description_0040bb70(&context);
}

void* __fastcall visit_geometry_004119b0(void* object, void*, void* context) {
    auto* result = reinterpret_cast<Notify>(dispatch_table(context)[2])(context, nullptr, object);
    if (result != nullptr)
        return result;
    const auto visit = [context](void* child) {
        return reinterpret_cast<Notify>(dispatch_table(child)[4])(child, nullptr, context);
    };
    if (auto* vertices = field<void*>(object, 0x0c)) {
        result = visit(vertices);
        if (result != nullptr)
            return result;
    }
    for (auto* item = field<void*>(object, 0x10); item != nullptr && result == nullptr;
         item = field<void*>(item, 0x0c))
        result = visit(item);
    return result;
}

PersistentObject* __fastcall clone_geometry_00411a00(void* object, void* edx, void* context) {
    return clone_primitive<create_clone_object_0040b620, copy_geometry_00411900>(object, edx, context);
}
std::uint32_t __fastcall transfer_geometry_004158f0(void* object, void* edx, Archive* archive) {
    if (transfer_clone_base_00413290(object, edx, archive) != 1 || !transfer_version_one(archive))
        return 0;
    return archive->transferPersistentObject(static_cast<PersistentObject**>(at(object, 0x0c))) != 0 &&
           archive->transferPersistentObject(static_cast<PersistentObject**>(at(object, 0x10))) != 0;
}
const char* __fastcall name_geometry_00417160(void*) { return geometry_name_004330f4; }
void* __fastcall delete_geometry_00417170(void* object, void*, std::uint32_t flags) {
    destroy_geometry_004118d0(object);
    return delete_storage(object, flags);
}

extern const std::uintptr_t clone_object_table_0042f744[] = {
    reinterpret_cast<std::uintptr_t>(&transfer_geometry_004158f0),
    reinterpret_cast<std::uintptr_t>(&name_geometry_00417160),
    reinterpret_cast<std::uintptr_t>(&delete_geometry_00417170),
    reinterpret_cast<std::uintptr_t>(&describe_geometry_00411960),
    reinterpret_cast<std::uintptr_t>(&visit_geometry_004119b0),
    reinterpret_cast<std::uintptr_t>(&clone_geometry_00411a00),
};
NR_ASSERT_LAYOUT_32((sizeof(clone_object_table_0042f744) == 0x18), "");

const char* __fastcall name_primitive_base_00417020(void*) { return primitive_base_name_00433084; }
const char* __fastcall name_tri_strip_00417060(void*) { return tri_strip_name_004330a0; }
const char* __fastcall name_tri_fan_004170a0(void*) { return tri_fan_name_004330b4; }
const char* __fastcall name_bicubic_patch_00417120(void*) { return bicubic_patch_name_004330dc; }

void* __fastcall delete_tri_strip_00417070(void* object, void*, std::uint32_t flags) {
    destroy_tri_strip_00411240(object);
    return delete_storage(object, flags);
}
void* __fastcall delete_tri_fan_004170b0(void* object, void*, std::uint32_t flags) {
    destroy_tri_fan_00411410(object);
    return delete_storage(object, flags);
}
void* __fastcall delete_bicubic_patch_00417130(void* object, void*, std::uint32_t flags) {
    destroy_bicubic_patch_004117d0(object);
    return delete_storage(object, flags);
}

void* __fastcall delete_primitive_base_00417030(void* object, void*, std::uint32_t flags) {
    destroy_primitive_base_004111a0(object);
    return delete_storage(object, flags);
}

extern const std::uintptr_t clone_node_base_table_0042f6b8[] = {
    reinterpret_cast<std::uintptr_t>(&transfer_primitive_base_00415580),
    reinterpret_cast<std::uintptr_t>(&name_primitive_base_00417020),
    reinterpret_cast<std::uintptr_t>(&delete_primitive_base_00417030),
    reinterpret_cast<std::uintptr_t>(&write_config_descriptor_0040bc50),
    reinterpret_cast<std::uintptr_t>(&dispatch_descriptor_cleanup_0040bc70),
    reinterpret_cast<std::uintptr_t>(&pure_call_004249fe),
    reinterpret_cast<std::uintptr_t>(&visit_empty_primitive_00417010),
};
NR_ASSERT_LAYOUT_32((sizeof(clone_node_base_table_0042f6b8) == 0x1c), "");

const PrimitiveTable tri_strip_descriptor_vtable_0042f6d4 = {
    transfer_tri_strip_004155f0, name_tri_strip_00417060, delete_tri_strip_00417070,
    describe_tri_strip_00411360, dispatch_descriptor_cleanup_0040bc70,
    clone_tri_strip_004113a0, visit_tri_strip_00411270,
};
const PrimitiveTable tri_fan_descriptor_vtable_0042f6f0 = {
    transfer_tri_fan_00415690, name_tri_fan_004170a0, delete_tri_fan_004170b0,
    describe_tri_fan_00411500, dispatch_descriptor_cleanup_0040bc70,
    clone_tri_fan_00411540, visit_tri_fan_00411440,
};
const PrimitiveTable bicubic_patch_descriptor_vtable_0042f728 = {
    transfer_bicubic_patch_00415870, name_bicubic_patch_00417120, delete_bicubic_patch_00417130,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70,
    clone_bicubic_patch_00411860, visit_empty_primitive_00417010,
};
}
