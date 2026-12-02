#include "track_model_animated_transform.h"
#include "rts_persistent_fields.h"
#include "graphics/renderer_clone_methods.h"
#include <intrin.h>
#include "track_model_morph_vertices.h"
#include "rts_memory_allocate_internal.h"

// === src/physics/track_model_animated_transform.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
namespace {
template<class T> T method(void* object, std::uint32_t slot) {
    return reinterpret_cast<T>(word(pointer(word(object)), slot));
}
std::uint32_t terminated_bytes(const char* text) {
    std::uint32_t remaining = UINT32_MAX;
    while (remaining) { --remaining; if (!*reinterpret_cast<const volatile std::uint8_t*>(text++)) break; }
    return ~remaining;
}
void copy_string(char* output, const char* input) {
    for (;;) {
        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(input++);
        *reinterpret_cast<volatile std::uint8_t*>(output++) = byte;
        if (!byte) break;
    }
}
void copy_words(void* output, const void* input, std::uint32_t bytes) {
    const auto count = bytes >> 2;
    for (std::uint32_t i = 0; i != count; ++i) word(output, i * 4u) = word(input, i * 4u);
}
}
void* __cdecl create_animated_transform_005d7f80() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x7c)) == 0 || !allocation) return nullptr;
    auto* object = construct_animated_transform_005d9840(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_animated_transform_005d9840(void* object) {
    auto* original = object;
    construct_model_transform_005d95c0(original);
    word(original) = address(animated_transform_table_006f86a0);
    word(original, 0x70) = 0;
    word(original, 0x74) = 0;
    word(original, 0x78) = 0;
    return original;
}
void __fastcall dispose_animated_transform_005d9860(void* object) {
    auto* original = object;
    const auto name = word(original, 0x70);
    word(original) = address(animated_transform_table_006f86a0);
    if (name) ::_memFree(pointer(name));
    const auto data = word(original, 0x78);
    if (data) ::_memFree(pointer(data));
    word(original, 0x78) = 0;
    word(original, 0x70) = 0;
    word(original, 0x74) = 0;
    dispose_model_transform_005d9600(original);
}
void* __fastcall share_animated_transform_005d98b0(void* object) {
    auto* source = object;
    auto* destination = create_animated_transform_005d7f80();
    for (std::uint32_t offset = 0x3c; offset != 0x6c; offset += 4)
        word(destination, offset) = word(source, offset);
    word(destination, 0x74) = word(source, 0x74);
    void* allocation;
    const auto bytes = terminated_bytes(static_cast<const char*>(pointer(word(source, 0x70))));
    const auto name_status = ::_memAlloc(&allocation, bytes);
    auto* name = static_cast<int>(name_status) != 0 ? static_cast<char*>(allocation) : nullptr;
    word(destination, 0x70) = address(name);
    if (name) {
        copy_string(name, static_cast<const char*>(pointer(word(source, 0x70))));
        const auto data_status = ::_memAlloc(&allocation, word(source, 0x74) * 32u);
        auto* data = static_cast<int>(data_status) != 0 ? allocation : nullptr;
        word(destination, 0x78) = address(data);
        if (data) copy_words(data, pointer(word(source, 0x78)), word(source, 0x74) * 32u);
    }
    word(destination, 0x6c) = word(source, 0x6c);
    auto* child = pointer(word(source, 0x6c));
    if (child) word(child, 4) = word(child, 4) + 1u;
    return destination;
}
__declspec(noinline) std::uint32_t __fastcall copy_animated_transform_005d99b0(void* object, void*, void*, void*) {
    auto* source = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* destination = pointer(incoming[0]);
    auto raw = copy_model_transform_005d96a0(source, nullptr, destination, pointer(incoming[1]));
    const auto copied = static_cast<std::uint8_t>(raw);
    if (copied) {
        word(destination, 0x74) = word(source, 0x74);
        const auto bytes = terminated_bytes(static_cast<const char*>(pointer(word(source, 0x70))));
        // Both native allocator outputs reuse the actual public context word.
        const auto name_status = ::_memAlloc(reinterpret_cast<void**>(const_cast<std::uint32_t*>(incoming + 1)), bytes);
        raw = static_cast<int>(name_status) != 0 ? incoming[1] : 0u;
        word(destination, 0x70) = raw;
        if (!raw) return 0;
        copy_string(static_cast<char*>(pointer(raw)), static_cast<const char*>(pointer(word(source, 0x70))));
        const auto data_status = ::_memAlloc(reinterpret_cast<void**>(const_cast<std::uint32_t*>(incoming + 1)), word(source, 0x74) * 32u);
        raw = static_cast<int>(data_status) != 0 ? incoming[1] : 0u;
        word(destination, 0x78) = raw;
        if (!raw) return 0;
        copy_words(pointer(raw), pointer(word(source, 0x78)), word(source, 0x74) * 32u);
    }
    return (raw & 0xffffff00u) | copied;
}
__declspec(noinline) void __fastcall describe_animated_transform_005d9a60(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    auto* scope = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    nr2003::menus::begin_renderer_description_005d8b90(const_cast<std::uint32_t*>(scope), nullptr, context, original);
    auto* child = pointer(word(original, 0x6c));
    if (child) {
        using Describe = void(__thiscall*)(void*, void*);
        method<Describe>(child, 0xc)(child, context);
    }
    nr2003::menus::end_renderer_description_005d8be0(const_cast<std::uint32_t*>(scope));
}
std::uint32_t __fastcall query_animated_transform_005d9a90(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Query = std::uint32_t(__thiscall*)(void*, void*);
    auto result = method<Query>(context, 8)(context, original);
    if (!result) {
        auto* child = pointer(word(original, 0x6c));
        if (child) result = method<Query>(child, 0x10)(child, context);
    }
    return result;
}
void* __fastcall clone_animated_transform_005d9ac0(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Lookup = void*(__thiscall*)(void*, void*);
    if (auto* existing = method<Lookup>(context, 0xc)(context, original)) return existing;
    auto* clone = create_animated_transform_005d7f80();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_animated_transform_005d99b0(original, nullptr, clone, context))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Register = void(__thiscall*)(void*, void*, void*);
    method<Register>(context, 8)(context, original, clone);
    return clone;
}
const char* __fastcall animated_transform_class_005e3cb0(void*) { return animated_transform_class_00754f40; }
__declspec(noinline) void* __fastcall delete_animated_transform_005e3cc0(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_animated_transform_005d9860(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_morph_vertices_copy.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;
namespace {
U low(U raw, U byte) { return (raw & 0xffffff00u) | (byte & 0xffu); }
}

// Main 00470CA0.
U __cdecl allocate_morph_array_00470ca0(U bytes, U, const char*, const char*, U) {
    void* allocation = nullptr;
    return static_cast<int>(::_memAlloc(&allocation, bytes)) != 0 ? address(allocation) : 0u;
}

// Main 005E48E0.
U __cdecl copy_morph_rows_005e48e0(void** destination, void* source, U rows, U vertices) {
    void* alloc = nullptr;
    U raw = static_cast<int>(::_memAlloc(&alloc, rows * 4u)) != 0 ? address(alloc) : 0u;
    word(destination) = raw;
    if (!raw) return low(raw, 0);
    if (static_cast<std::int32_t>(rows) <= 0) return low(raw, 1);
    for (U row = 0; static_cast<std::int32_t>(row) < static_cast<std::int32_t>(rows); ++row) {
        void* row_alloc = nullptr;
        raw = static_cast<int>(::_memAlloc(&row_alloc, vertices * 8u)) != 0 ? address(row_alloc) : 0u;
        word(pointer(word(destination)), row * 4u) = raw;
        if (!word(pointer(word(destination)), row * 4u)) return low(raw, 0);
        for (U vertex = 0; static_cast<std::int32_t>(vertex) < static_cast<std::int32_t>(vertices); ++vertex) {
            auto* source_row = pointer(word(source, row * 4u));
            auto* target_row = pointer(word(pointer(word(destination)), row * 4u));
            word(target_row, vertex * 8u) = word(source_row, vertex * 8u);
            word(target_row, vertex * 8u + 4u) = word(source_row, vertex * 8u + 4u);
        }
    }
    return low(rows, 1);
}

// Main 005DBB10.
U __fastcall copy_model_morph_vertices_005dbb10(void* original, void*, void* target, void* context) {
    auto raw = static_cast<U>(nr2003::menus::copy_renderer_object_data_005d8cf0(original, nullptr, target, context));
    if (!static_cast<std::uint8_t>(raw)) return raw;
    word(target, 0xc) = word(original, 0xc);
    word(target, 0x10) = word(original, 0x10);
    for (U offset = 0x14; offset != 0x90; offset += 4) {
        const auto column = word(original, offset);
        if (column && static_cast<std::uint8_t>(raw)) {
            raw = copy_morph_rows_005e48e0(
                reinterpret_cast<void**>(add(target, offset)),
                pointer(column),
                word(original, 0x10),
                word(original, 0x0c));
        }
    }
    return raw;
}
U __cdecl lower_morph_array_home(volatile U* home) {
    return allocate_morph_array_00470ca0(home[0], 0, nullptr, nullptr, 0);
}
U __cdecl lower_morph_rows_home(volatile U* home, volatile U*) {
    return copy_morph_rows_005e48e0(
        reinterpret_cast<void**>(pointer(home[0])),
        pointer(home[1]),
        home[2],
        home[3]);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)
