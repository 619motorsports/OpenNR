#include "track_model_descriptor_startup.h"
#include "track_model_group.h"
#include "track_model_lod.h"
#include "track_model_resources.h"
#include "rts_persistent_fields.h"
#include "../runtime/rts_startup.h"
#include "../graphics/renderer_clone_methods.h"

#if !defined(NR2003_SERVER_FOREGROUND)

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
void* __cdecl create_background_car_005bef60();
}

namespace nr2003::menus {
void* __cdecl create_plain_vertices_005d81c0();
void* __cdecl create_triangle_strip_005d84c0();
void* __cdecl create_triangle_fan_005d8530();
void* __cdecl create_renderer_clone_node_005d85a0();
void* __cdecl create_renderer_clone_005d8690();
void* __cdecl create_texture_descriptor_005d8700();
void* __cdecl create_appearance_005d8770();
void* __cdecl create_shape_descriptor_005d87f0();
}

namespace nr::physics {

void** __cdecl main_loading_info_head_005cfcea() {
    return reinterpret_cast<void**>(nr2003::core::LoadingHeadAccess::getHead());
}

namespace {
void** register_descriptor(ModelDescriptorRegistration& entry, const char* name, RtsPersistentFactory factory) {
    entry.name = name;
    entry.factory = factory;
    auto* const head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    entry.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&entry);
    return head;
}
}

void** __cdecl initialize_group_registration_005d7e70() {
    return register_descriptor(group_registration_00f6e320, group_registration_name_00754688, create_model_group_005d7e30);
}

void** __cdecl initialize_lod_registration_005d7ee0() {
    return register_descriptor(lod_registration_00f5e8d4, lod_registration_name_00754698, create_model_lod_005d7ea0);
}

// Main 005D7E60 and 005D7ED0: 5 bytes each. Return the genuine registration result.
void** __cdecl start_group_registration_005d7e60() {
    return initialize_group_registration_005d7e70();
}
void** __cdecl start_lod_registration_005d7ed0() {
    return initialize_lod_registration_005d7ee0();
}

// Each Main startup slot publishes its own 12-byte record.
#define REGISTER_DESCRIPTOR(entry, address, class_name, factory) \
    void** __cdecl entry() { \
        auto* const storage = nr2003::core::main_zero_state_00761000 + ((address) - 0x00761000); \
        return register_descriptor(*reinterpret_cast<ModelDescriptorRegistration*>(storage), class_name, factory); \
    }
REGISTER_DESCRIPTOR(register_svcar_005befa0, 0x00ee1090, "SVCarDescriptor", nr2003::core::create_background_car_005bef60)
REGISTER_DESCRIPTOR(register_plain_vertices_005d8200, 0x00f6e38c, "PlainVertexListDescriptor", nr2003::menus::create_plain_vertices_005d81c0)
REGISTER_DESCRIPTOR(register_triangle_strip_005d84f0, 0x00f6e32c, "TriStripDescriptor", nr2003::menus::create_triangle_strip_005d84c0)
REGISTER_DESCRIPTOR(register_triangle_fan_005d8560, 0x00f5e8e0, "TriFanDescriptor", nr2003::menus::create_triangle_fan_005d8530)
REGISTER_DESCRIPTOR(register_triangle_list_005d85d0, 0x00f6e3b0, "TriListDescriptor", nr2003::menus::create_renderer_clone_node_005d85a0)
REGISTER_DESCRIPTOR(register_geometry_005d86c0, 0x00f6e380, "GeometryDescriptor", nr2003::menus::create_renderer_clone_005d8690)
REGISTER_DESCRIPTOR(register_texture_005d8730, 0x00f6e314, "TextureDescriptor", nr2003::menus::create_texture_descriptor_005d8700)
REGISTER_DESCRIPTOR(register_appearance_005d87b0, 0x00f5e8c8, "AppearanceDescriptor", nr2003::menus::create_appearance_005d8770)
REGISTER_DESCRIPTOR(register_shape_005d8820, 0x00f6e368, "ShapeDescriptor", nr2003::menus::create_shape_descriptor_005d87f0)
#undef REGISTER_DESCRIPTOR
}
#else
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif

namespace {
namespace persistent_detail = nr::physics::persistent_detail;
using persistent_detail::add;
using persistent_detail::word;

using Word = std::uint32_t;
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto archive_raceline_base = archive_renderer_object_005dfe10;
constexpr auto copy_raceline_base = copy_renderer_object_data_005d8800;
constexpr auto describe_raceline_base = describe_renderer_object_005d87d0;
constexpr auto dispose_raceline_base = dispose_renderer_object_005d8730;
constexpr auto initialize_raceline_base = initialize_renderer_object_005d8710;
constexpr auto query_raceline_base = query_renderer_object_005d87f0;
#else
constexpr auto archive_raceline_base = nr2003::menus::archive_renderer_object_005e0300;
constexpr auto copy_raceline_base = nr2003::menus::copy_renderer_object_data_005d8cf0;
constexpr auto describe_raceline_base = nr2003::menus::describe_renderer_object_005d8cc0;
constexpr auto dispose_raceline_base = nr2003::menus::dispose_renderer_object_005d8c20;
constexpr auto initialize_raceline_base = nr2003::menus::initialize_renderer_object_005d8c00;
constexpr auto query_raceline_base = nr2003::menus::query_renderer_object_005d8ce0;
#endif

// Server keeps separate name cells at 0075433C (registry) and 007543F4 (method).
const char raceline_registration_name[] = "TrackRaceLineDescriptor";
const char raceline_method_name[] = "TrackRaceLineDescriptor";
extern void* const raceline_methods[6];
using GraphLookup = void* (__fastcall*)(void*, void*, void*);
using RegisterCopy = void (__fastcall*)(void*, void*, void*, void*);

void* const volatile* methods(const void* object) {
    return *static_cast<void* const volatile* const volatile*>(object);
}

// Main 005E87C0 / Server 005E82D0. Release the texture before either column.
void dispose_raceline(void* object) {
    auto* texture = reinterpret_cast<PersistentObject*>(word(object, 0x10));
    word(object) = persistent_detail::address(raceline_methods);
    if (texture) PersistentObject::release(texture);
    for (Word offset = 0x1c; offset != 0x24; offset += 4) {
        if (auto* column = persistent_detail::pointer(word(object, offset))) {
            _memFree(column);
            word(object, offset) = 0;
        }
    }
    dispose_raceline_base(object);
}

// Main 005E9050 / Server 005E8B60.
void* __fastcall destroy_raceline(void* object, void*, volatile Word flags) {
    dispose_raceline(object);
    if ((flags & 1u) && object) _memFree(object);
    return object;
}

// Main 005E9040 / Server 005E8B50.
const char* __fastcall raceline_name(void*) { return raceline_method_name; }

// Main 005E8810 / Server 005E8320. Both column allocations use the same output home.
bool copy_raceline(void* source, void* edx, void* destination, void* graph) {
    if (!copy_raceline_base(source, edx, destination, graph)) return false;
    word(destination, 0xc) = word(source, 0xc);
    word(destination, 0x14) = word(source, 0x14);
    word(destination, 0x18) = word(source, 0x18);
    word(destination, 0x24) = word(source, 0x24);
    word(destination, 0x28) = word(source, 0x28);
    Word texture_edx = word(source, 0x2c);
    word(destination, 0x2c) = texture_edx;
    word(destination, 0x30) = word(source, 0x30);

    bool copied = true;
    void* allocation;
    for (Word offset = 0x1c; offset != 0x24; offset += 4) {
        if (!word(source, offset)) continue;
        const auto result = _memAlloc(&allocation, 8u * word(source, 0xc));
        auto* const column = result ? allocation : nullptr;
        word(destination, offset) = persistent_detail::address(column);
        if (!column) {
            copied = false;
            continue;
        }
        const Word bytes = 8u * word(source, 0xc);
        const auto dwords = bytes >> 2;
        // The texture slot inherits the first allocation output or the second byte count.
        texture_edx = offset == 0x1c ? persistent_detail::address(column) : bytes;
        auto* const input = persistent_detail::pointer(word(source, offset));
        for (Word i = 0; i != dwords; ++i) word(column, 4u * i) = word(input, 4u * i);
    }
    auto* texture = persistent_detail::pointer(word(source, 0x10));
    if (!copied || !texture) return copied;
    auto* copy = reinterpret_cast<GraphLookup>(methods(texture)[5])(
        texture, reinterpret_cast<void*>(texture_edx), graph);
    word(destination, 0x10) = persistent_detail::address(copy);
    return copy != nullptr;
}

// Main 005E8930 / Server 005E8440. The derived format is version zero in read mode.
Word __fastcall archive_raceline(void* object, void* edx, Archive* archive) {
    if (archive_raceline_base(object, edx, archive) != 1) return 0;
    Word version = 0;
    if (!archive->transferBytes(&version, sizeof version) || (!word(archive, 5) && version)) return 0;
    if (!archive->transferBytes(add(object, 0xc), 4)) return 0;
    auto* texture = reinterpret_cast<PersistentObject*>(word(object, 0x10));
    if (!archive->transferPersistentObject(&texture)) return 0;
    word(object, 0x10) = persistent_detail::address(texture);
    if (!archive->transferBytes(add(object, 0x14), 8) ||
        !archive->transferBytes(add(object, 0x24), 8) ||
        !archive->transferBytes(add(object, 0x2c), 8)) return 0;
    return archive->transferPointer(static_cast<void**>(add(object, 0x1c)), 8u * word(object, 0xc)) &&
           archive->transferPointer(static_cast<void**>(add(object, 0x20)), 8u * word(object, 0xc));
}
} // namespace

// Main 005E4E50/005E8780 / Server 005E4960/005E8290.
#if defined(NR2003_SERVER_FOREGROUND)
void* __cdecl create_track_raceline_descriptor_005e4960() {
#else
void* __cdecl create_track_raceline_descriptor_005e4e50() {
#endif
    void* object;
    if (!_memAlloc(&object, 0x34) || !object) return nullptr;
    initialize_raceline_base(object);
    word(object) = persistent_detail::address(raceline_methods);
    for (Word offset = 0xc; offset != 0x34; offset += 4) word(object, offset) = 0;
    word(object, 4) = word(object, 4) + 1u;
    return object;
}

namespace {
// Main 005E8A20 / Server 005E8530. A graph hit returns without making another object.
void* __fastcall clone_raceline(void* object, void* edx, void* graph) {
    if (auto* copy = reinterpret_cast<GraphLookup>(methods(graph)[3])(graph, edx, object)) return copy;
#if defined(NR2003_SERVER_FOREGROUND)
    auto* copy = create_track_raceline_descriptor_005e4960();
#else
    auto* copy = create_track_raceline_descriptor_005e4e50();
#endif
    if (!copy) return nullptr;
    if (!copy_raceline(object, edx, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    auto* table = methods(graph);
    reinterpret_cast<RegisterCopy>(table[2])(graph, const_cast<void**>(table), object, copy);
    return copy;
}

// Main 006F8AE0 / Server 006F7AE0. Each image owns all six slots.
void* const raceline_methods[6]{
    reinterpret_cast<void*>(archive_raceline),
    reinterpret_cast<void*>(raceline_name),
    reinterpret_cast<void*>(destroy_raceline),
    reinterpret_cast<void*>(describe_raceline_base),
    reinterpret_cast<void*>(query_raceline_base),
    reinterpret_cast<void*>(clone_raceline),
};
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E49A0, called by CRT slot 3465 via 005E4990.
void __cdecl register_track_raceline_005e49a0() {
    auto* record = reinterpret_cast<nr::physics::ModelDescriptorRegistration*>(
        server_zero_state_00760000 + (0x00f6d4bc - 0x00760000));
    record->name = raceline_registration_name;
    record->factory = create_track_raceline_descriptor_005e4960;
    auto* head = nr2003::core::LoadingHeadAccess::getHead();
    record->next = persistent_detail::pointer(word(head));
    word(head) = persistent_detail::address(record);
}

void __cdecl cpp_initializer_005e4990() { register_track_raceline_005e49a0(); }
}
#else
// Main 005E4E90.
void register_track_raceline_005e4e90() {
    auto* const storage = nr2003::core::main_zero_state_00761000 + (0x00f6e44c - 0x00761000);
    register_descriptor(*reinterpret_cast<ModelDescriptorRegistration*>(storage),
                        raceline_registration_name, create_track_raceline_descriptor_005e4e50);
}
}

namespace nr2003::core {
// Main 005E4E80, CRT slot 3465.
void __cdecl cpp_initializer_005e4e80() {
    nr::physics::register_track_raceline_005e4e90();
}
}
#endif

// The layouts and leaf algorithms match, but each image owns its method table,
// class-name cells, registration record, and renderer base bindings.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::address;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;
using Word = std::uint32_t;
using GraphLookup = void* (__fastcall*)(void*, void*, void*);
using RegisterCopy = void (__fastcall*)(void*, void*, void*, void*);

constexpr Word count_offset = 0x0c;
constexpr Word texture_offset = 0x10;
constexpr Word scalar_offset = 0x14;
constexpr Word first_column = 0x1c;
constexpr Word last_column = 0x2c;
constexpr Word object_size = 0x30;

const char groove_registration_name[] = "TrackGrooveDescriptor";
const char groove_method_name[] = "TrackGrooveDescriptor";
extern void* const groove_methods[6];

void* const volatile* groove_dispatch(const void* object) {
    return *static_cast<void* const volatile* const volatile*>(object);
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto initialize_groove_base = initialize_renderer_object_005d8710;
constexpr auto dispose_groove_base = dispose_renderer_object_005d8730;
constexpr auto describe_groove_base = describe_renderer_object_005d87d0;

constexpr auto query_groove_base = query_renderer_object_005d87f0;

constexpr auto copy_groove_base = copy_renderer_object_data_005d8800;

constexpr auto archive_groove_base = archive_renderer_object_005dfe10;
#else
constexpr auto initialize_groove_base = nr2003::menus::initialize_renderer_object_005d8c00;
constexpr auto dispose_groove_base = nr2003::menus::dispose_renderer_object_005d8c20;
constexpr auto describe_groove_base = nr2003::menus::describe_renderer_object_005d8cc0;
constexpr auto query_groove_base = nr2003::menus::query_renderer_object_005d8ce0;
constexpr auto copy_groove_base = nr2003::menus::copy_renderer_object_data_005d8cf0;
constexpr auto archive_groove_base = nr2003::menus::archive_renderer_object_005e0300;
#endif

// Constructors Main 005E8370 / Server 005E7E80.
void* create_groove() {
    void* object;
    if (!_memAlloc(&object, object_size) || !object) return nullptr;
    initialize_groove_base(object);
    word(object) = address(groove_methods);
    for (Word offset = count_offset; offset != object_size; offset += 4) word(object, offset) = 0;
    word(object, 4) = word(object, 4) + 1u;
    return object;
}

// Destruction Main 005E83A0/005E9010 / Server 005E7EB0/005E8B20.
void* __fastcall destroy_groove(void* object, void*, Word flags) {
    auto* texture = reinterpret_cast<PersistentObject*>(word(object, texture_offset));
    word(object) = address(groove_methods);
    if (texture) PersistentObject::release(texture);
    for (Word offset = first_column; offset <= last_column; offset += 4) {
        if (auto* column = pointer(word(object, offset))) {
            _memFree(column);
            word(object, offset) = 0;
        }
    }
    dispose_groove_base(object);
    if ((flags & 1u) && object) _memFree(object);
    return object;
}

const char* __fastcall groove_name(void*) { return groove_method_name; }

// Copy Main 005E8430 / Server 005E7F40.
bool copy_groove(void* source, void* edx, void* destination, void* graph) {
    if (!copy_groove_base(source, edx, destination, graph)) return false;
    word(destination, count_offset) = word(source, count_offset);
    Word texture_edx = word(source, scalar_offset);
    word(destination, scalar_offset) = texture_edx;
    word(destination, scalar_offset + 4) = word(source, scalar_offset + 4);

    bool copied = true;
    void* allocation;
    for (Word offset = first_column; offset <= last_column; offset += 4) {
        if (!word(source, offset)) continue;
        auto* column = _memAlloc(&allocation, 8u * word(source, count_offset)) ? allocation : nullptr;
        word(destination, offset) = address(column);
        if (!column) {
            copied = false;
            continue;
        }
        // Stock allocates the fifth column, but writes its contents into column four.
        if (offset == last_column) column = pointer(word(destination, last_column - 4));
        texture_edx = 8u * word(source, count_offset);
        auto* input = pointer(word(source, offset));
        for (Word i = 0; i != texture_edx; i += 4) word(column, i) = word(input, i);
    }
    auto* texture = pointer(word(source, texture_offset));
    if (!copied || !texture) return copied;
    auto* texture_copy = reinterpret_cast<GraphLookup>(groove_dispatch(texture)[5])(
        texture, pointer(texture_edx), graph);
    word(destination, texture_offset) = address(texture_copy);
    return texture_copy != nullptr;
}

// Archive Main 005E8620 / Server 005E8130.
Word __fastcall archive_groove(void* object, void* edx, Archive* archive) {
    if (archive_groove_base(object, edx, archive) != 1) return 0;
    Word version = 0;
    if (!archive->transferBytes(&version, sizeof version) || (!word(archive, 5) && version)) return 0;
    if (!archive->transferBytes(add(object, count_offset), 4)) return 0;
    auto* texture = reinterpret_cast<PersistentObject*>(word(object, texture_offset));
    if (!archive->transferPersistentObject(&texture)) return 0;
    word(object, texture_offset) = address(texture);
    if (!archive->transferBytes(add(object, scalar_offset), 8)) return 0;
    for (Word offset = first_column; offset <= last_column; offset += 4) {
        if (!archive->transferPointer(static_cast<void**>(add(object, offset)),
                                      8u * word(object, count_offset))) return 0;
    }
    return 1;
}

// Clone Main 005E8730 / Server 005E8240.
void* __fastcall clone_groove(void* object, void* edx, void* graph) {
    if (auto* cached = reinterpret_cast<GraphLookup>(groove_dispatch(graph)[3])(graph, edx, object))
        return cached;
#if defined(NR2003_SERVER_FOREGROUND)
    auto* copy = create_track_groove_descriptor_005e48f0();
#else
    auto* copy = create_track_groove_descriptor_005e4de0();
#endif
    if (!copy) return nullptr;
    if (!copy_groove(object, edx, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    auto* table = groove_dispatch(graph);
    reinterpret_cast<RegisterCopy>(table[2])(graph, const_cast<void**>(table), object, copy);
    return copy;
}

// Main 006F8AC8 / Server 006F7AC8. The preceding word is the prior class's
// clone slot, not RTTI.
void* const groove_methods[6]{
    reinterpret_cast<void*>(archive_groove),
    reinterpret_cast<void*>(groove_name),
    reinterpret_cast<void*>(destroy_groove),
    reinterpret_cast<void*>(describe_groove_base),
    reinterpret_cast<void*>(query_groove_base),
    reinterpret_cast<void*>(clone_groove),
};
}

#if defined(NR2003_SERVER_FOREGROUND)
void* __cdecl create_track_groove_descriptor_005e48f0() { return create_groove(); }

// Server 005E4930, called by CRT slot 3464 via 005E4920.
void __cdecl register_track_groove_005e4930() {
    auto* record = reinterpret_cast<nr::physics::ModelDescriptorRegistration*>(
        server_zero_state_00760000 + (0x00f6d468 - 0x00760000));
    record->name = groove_registration_name;
    record->factory = create_track_groove_descriptor_005e48f0;
    auto* head = nr2003::core::LoadingHeadAccess::getHead();
    record->next = pointer(word(head));
    word(head) = address(record);
}

void __cdecl cpp_initializer_005e4920() { register_track_groove_005e4930(); }
}
#else
void* __cdecl create_track_groove_descriptor_005e4de0() { return create_groove(); }

// Main 005E4E20.
void __cdecl register_track_groove_005e4e20() {
    auto* record = reinterpret_cast<ModelDescriptorRegistration*>(
        nr2003::core::main_zero_state_00761000 + (0x00f6e3f8 - 0x00761000));
    register_descriptor(*record, groove_registration_name, create_track_groove_descriptor_005e4de0);
}
}

namespace nr2003::core {
// Main CRT slot 3464.
void __cdecl cpp_initializer_005e4e10() { nr::physics::register_track_groove_005e4e20(); }
}
#endif
