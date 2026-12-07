#include "../platform/msvc_alias.h"
#include "../runtime/rts.h"

#include <cstddef>
#include <cstdint>

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr2003::menus::config {
extern const std::uintptr_t clone_base_table_0042f488[];
extern void* const empty_descriptor_vtable_0042f470[];
extern const std::uintptr_t descriptor_dispatch_0042f2d0[];

PersistentObject* __cdecl create_EmptyDescriptor_0040ba20();
void __cdecl crt_fatal_error_00424f8a(std::uint32_t);
std::int32_t __cdecl print_config_0042519b(const char*, ...);

namespace {
template<class T> T volatile& field(void* object, std::size_t offset) {
    return *reinterpret_cast<T volatile*>(static_cast<std::uint8_t*>(object) + offset);
}

using DescriptorName = const char* (__fastcall*)(void*);
using CloneLookup = PersistentObject* (__fastcall*)(void*, void*, void*);
using ClonePublish = void (__fastcall*)(void*, const std::uintptr_t*, void*, PersistentObject*);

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

char clone_base_name_004325b0[] = "NodeDescriptor";
char empty_descriptor_name_00432e74[] = "EmptyDescriptor";
}

void __fastcall increase_clone_indent_0041c310(void* context) {
    auto& count = field<std::uint32_t>(context, 0x104);
    const auto previous = count;
    if (previous >= 255) return;
    field<char>(context, 4 + previous) = '\t';
    const auto current = count + 1;
    count = current;
    field<char>(context, 4 + current) = '\0';
}

void __fastcall decrease_clone_indent_0041c340(void* context) {
    auto& count = field<std::uint32_t>(context, 0x104);
    const auto previous = count;
    if (previous == 0) return;
    const auto current = previous - 1;
    count = current;
    field<char>(context, 4 + current) = '\0';
}

void* __fastcall begin_clone_description_0040bb20(void* state, void*, void* context, void* object) {
    field<void*>(state, 0) = context;
    const auto* const table = dispatch_table(object);
    const auto* const label = field<char*>(object, 8);
    const auto* const type = reinterpret_cast<DescriptorName>(table[1])(object);
    print_config_0042519b("%s%s<%s>\n", static_cast<char*>(context) + 4, label, type);
    print_config_0042519b("%s{\n", static_cast<char*>(field<void*>(state, 0)) + 4);
    increase_clone_indent_0041c310(field<void*>(state, 0));
    return state;
}

void __fastcall end_clone_description_0040bb70(void* state) {
    decrease_clone_indent_0041c340(field<void*>(state, 0));
    print_config_0042519b("%s}\n", static_cast<char*>(field<void*>(state, 0)) + 4);
}

void __fastcall write_config_descriptor_0040bc50(void* object, void* edx, void* context) {
    begin_clone_description_0040bb20(&context, edx, context, object);
    end_clone_description_0040bb70(&context);
}

void* __fastcall dispatch_descriptor_cleanup_0040bc70(void* object, void*, void* context) {
    const auto* const table = dispatch_table(context);
#if defined(__clang__)
    [[clang::musttail]]
#endif
    return reinterpret_cast<void* (__fastcall*)(void*, void*, void*)>(table[2])(
        context, const_cast<std::uintptr_t*>(table), object);
}

void __fastcall destroy_clone_base_0040bbb0(void* object) {
    auto* const label = field<char*>(object, 8);
    field<const std::uintptr_t*>(object, 0) = clone_base_table_0042f488;
    if (label != nullptr) ::_memFree(label);
    field<char*>(object, 8) = nullptr;
    field<const std::uintptr_t*>(object, 0) = descriptor_dispatch_0042f2d0;
}

bool __fastcall copy_clone_base_0040bc80(void* object, void*, void* destination, void*) {
    const auto* label = field<char*>(object, 8);
    if (label == nullptr) return true;

    const auto* terminator = label;
    while (*terminator != '\0') ++terminator;
    const auto bytes = static_cast<unsigned long>(terminator - label) + 1;
    void* storage = object;
    const auto allocated = ::_memAlloc(&storage, bytes);
    auto* copy = allocated != 0 ? static_cast<char*>(storage) : nullptr;
    field<char*>(destination, 8) = copy;
    if (copy == nullptr) return false;

    label = field<char*>(object, 8);
    char byte;
    do {
        byte = *label++;
        *copy++ = byte;
    } while (byte != '\0');
    return true;
}

std::uint32_t __fastcall transfer_clone_base_00413290(void* object, void*, Archive* archive) {
    std::uint32_t version = 1;
    if (archive->transferBytes(&version, sizeof(version)) == 0) return 0;
    const auto mode = reinterpret_cast<const volatile ArchiveModeView*>(archive)->mode;
    if (mode == 0 && version != 1) return 0;
    return archive->transferString(&const_cast<char*&>(field<char*>(object, 8))) != 0;
}

// The context owns lookup and publication; release only a newly created failed copy.
PersistentObject* __fastcall clone_empty_descriptor_00413240(void* object, void* edx, void* context) {
    const auto* table = dispatch_table(context);
    auto* copy = reinterpret_cast<CloneLookup>(table[3])(context, edx, object);
    if (copy != nullptr) return copy;

    copy = create_EmptyDescriptor_0040ba20();
    if (copy == nullptr) return nullptr;
    if (!copy_clone_base_0040bc80(object, nullptr, copy, context)) {
        PersistentObject::release(copy);
        return nullptr;
    }
    table = dispatch_table(context);
    reinterpret_cast<ClonePublish>(table[2])(context, table, object, copy);
    return copy;
}

std::uint32_t __fastcall transfer_empty_descriptor_00416570(void* object, void* edx, Archive* archive) {
    return transfer_clone_base_00413290(object, edx, archive) == 1;
}

const char* __fastcall name_empty_descriptor_00416a40(void*) {
    return empty_descriptor_name_00432e74;
}

const char* __fastcall name_clone_base_0040aba0(void*) {
    return clone_base_name_004325b0;
}

void* __fastcall delete_empty_descriptor_00416a50(void* object, void*, std::uint32_t flags) {
    field<void* const*>(object, 0) = empty_descriptor_vtable_0042f470;
    destroy_clone_base_0040bbb0(object);
    if ((flags & 1) != 0) ::_memFree(object);
    return object;
}

void* __fastcall delete_clone_base_00416a80(void* object, void*, std::uint32_t flags) {
    destroy_clone_base_0040bbb0(object);
    if ((flags & 1) != 0 && object != nullptr) ::_memFree(object);
    return object;
}

void* __fastcall delete_persistent_object_004010a0(void* object, void*, std::uint32_t flags) {
    field<const std::uintptr_t*>(object, 0) = descriptor_dispatch_0042f2d0;
    if ((flags & 1) != 0) ::_memFree(object);
    return object;
}

void __cdecl pure_call_004249fe() {
    crt_fatal_error_00424f8a(0x19);
}

extern const std::uintptr_t descriptor_dispatch_0042f2d0[] = {
    reinterpret_cast<std::uintptr_t>(&pure_call_004249fe),
    reinterpret_cast<std::uintptr_t>(&pure_call_004249fe),
    reinterpret_cast<std::uintptr_t>(&delete_persistent_object_004010a0),
};

extern void* const empty_descriptor_vtable_0042f470[] = {
    reinterpret_cast<void*>(&transfer_empty_descriptor_00416570),
    reinterpret_cast<void*>(&name_empty_descriptor_00416a40),
    reinterpret_cast<void*>(&delete_empty_descriptor_00416a50),
    reinterpret_cast<void*>(&write_config_descriptor_0040bc50),
    reinterpret_cast<void*>(&dispatch_descriptor_cleanup_0040bc70),
    reinterpret_cast<void*>(&clone_empty_descriptor_00413240),
};

extern const std::uintptr_t clone_base_table_0042f488[] = {
    reinterpret_cast<std::uintptr_t>(&transfer_clone_base_00413290),
    reinterpret_cast<std::uintptr_t>(&name_clone_base_0040aba0),
    reinterpret_cast<std::uintptr_t>(&delete_clone_base_00416a80),
    reinterpret_cast<std::uintptr_t>(&write_config_descriptor_0040bc50),
    reinterpret_cast<std::uintptr_t>(&dispatch_descriptor_cleanup_0040bc70),
    reinterpret_cast<std::uintptr_t>(&pure_call_004249fe),
};
}
