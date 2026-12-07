#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "physics/track_model_descriptor_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern unsigned char server_zero_state_00760000[0x84f000];
}
#else
#include "runtime/main_loading_head.h"

namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::core {

#endif
#if defined(NR2003_SERVER_FOREGROUND)
void* __cdecl create_empty_descriptor_005d85a0();
#else
void* __cdecl create_empty_descriptor_005d8a90();
#endif

namespace {
using nr::physics::ModelDescriptorRegistration;
using nr::physics::RtsPersistentFactory;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto initialize_empty_base = initialize_renderer_object_005d8710;
constexpr auto dispose_empty_base = dispose_renderer_object_005d8730;
constexpr auto archive_empty_base = archive_renderer_object_005dfe10;
constexpr auto describe_empty_base = describe_renderer_object_005d87d0;
constexpr auto query_empty_base = query_renderer_object_005d87f0;
constexpr auto copy_empty_base = copy_renderer_object_data_005d8800;
constexpr auto empty_cell_offset = 0x00f5d95cu - 0x00760000u;
char empty_registration_name[] = "EmptyDescriptor"; // Server 00753980
char empty_method_name[] = "EmptyDescriptor";       // Server 00753F0C
#else
constexpr auto initialize_empty_base = menus::initialize_renderer_object_005d8c00;
constexpr auto dispose_empty_base = menus::dispose_renderer_object_005d8c20;
constexpr auto archive_empty_base = menus::archive_renderer_object_005e0300;
constexpr auto describe_empty_base = menus::describe_renderer_object_005d8cc0;
constexpr auto query_empty_base = menus::query_renderer_object_005d8ce0;
constexpr auto copy_empty_base = menus::copy_renderer_object_data_005d8cf0;
constexpr auto empty_cell_offset = 0x00f5e8ecu - 0x00761000u;
char empty_registration_name[] = "EmptyDescriptor"; // Main 00754918
char empty_method_name[] = "EmptyDescriptor";       // Main 00754EA4
#endif

// Keep the stock data homes inside their canonical image arenas, not separate records.
void** register_class(unsigned char* storage, const char* name, RtsPersistentFactory factory) {
    auto& record = *reinterpret_cast<ModelDescriptorRegistration*>(storage);
    record.name = name;
    record.factory = factory;
#if defined(NR2003_SERVER_FOREGROUND)
    auto** const head = reinterpret_cast<void**>(core::LoadingHeadAccess::getHead());
#else
    auto** const head = loading_info_head_005cfcea();
#endif
    auto* const head_cell = static_cast<void* volatile*>(head);
    record.next = *head_cell;
    *head_cell = &record;
    return head;
}

using GraphLookup = void* (__fastcall*)(void*, void*, void*);
using GraphInsert = void (__fastcall*)(void*, void*, void*, void*);
struct EmptyMethods {
    std::uint32_t (__fastcall* archive)(void*, void*, Archive*);
    const char* (__fastcall* name)(void*, void*);
    void* (__fastcall* destroy)(void*, void*, std::uint32_t);
    void (__fastcall* describe)(void*, void*, void*);
    std::uint32_t (__fastcall* query)(void*, void*, void*);
    GraphLookup clone;
};
struct EmptyDescriptor {
    const EmptyMethods* volatile methods;
    volatile std::uint32_t references;
    char* name;
};
NR_ASSERT_LAYOUT_32((sizeof(EmptyMethods) == 0x18 && sizeof(EmptyDescriptor) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(EmptyDescriptor, references) == 4), "");
extern const EmptyMethods empty_methods;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto create_empty = create_empty_descriptor_005d85a0;
#else
constexpr auto create_empty = create_empty_descriptor_005d8a90;
#endif

// Main 005E35E0 / Server 005E30F0. Only the return value 1 is success.
std::uint32_t __fastcall archive_empty(void* self, void* edx, Archive* archive) {
    return archive_empty_base(self, edx, archive) == 1;
}

// Main 005E3AB0 / Server 005E35C0.
const char* __fastcall name_empty(void*, void*) { return empty_method_name; }

// Main 005E3AC0 / Server 005E35D0.
void* __fastcall destroy_empty(void* self, void*, std::uint32_t flags) {
    static_cast<EmptyDescriptor*>(self)->methods = &empty_methods;
    dispose_empty_base(self);
    if (flags & 1u) _memFree(self);
    return self;
}

// Main 005E02B0 / Server 005DFDC0.
void* __fastcall clone_empty(void* self, void* edx, void* graph) {
    using GraphTable = void* const volatile*;
    auto* const lookup = *static_cast<GraphTable volatile*>(graph);
    if (auto* const existing = reinterpret_cast<GraphLookup>(lookup[3])(graph, edx, self))
        return existing;
    auto* const copy = create_empty();
    if (!copy) return nullptr;
    if (!copy_empty_base(self, edx, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    auto* const table = *static_cast<GraphTable volatile*>(graph);
    reinterpret_cast<GraphInsert>(table[2])(graph, const_cast<void**>(table), self, copy);
    return copy;
}

// Main 006F85DC / Server 006F75DC.
const EmptyMethods empty_methods{
    archive_empty, name_empty, destroy_empty, describe_empty_base, query_empty_base, clone_empty,
};
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
void* __cdecl create_empty_descriptor_005d85a0() {
#else
void* __cdecl create_empty_descriptor_005d8a90() {
#endif
    void* allocation;
    if (!_memAlloc(&allocation, sizeof(EmptyDescriptor)) || !allocation) return nullptr;
    initialize_empty_base(allocation);
    auto* const object = static_cast<EmptyDescriptor*>(allocation);
    object->methods = &empty_methods;
    object->references = object->references + 1u;
    return object;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server CRT slot 3453: 005D85E0 -> 005D85F0.
void** __cdecl cpp_initializer_005d85e0() {
    return register_class(server_zero_state_00760000 + empty_cell_offset,
                          empty_registration_name, create_empty);
}
#else
// Main CRT slot 3453: 005D8AD0 -> 005D8AE0.
void** __cdecl cpp_initializer_005d8ad0() {
    return register_class(main_zero_state_00761000 + empty_cell_offset,
                          empty_registration_name, create_empty);
}
#endif
}
