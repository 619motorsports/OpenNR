#include "../platform/ptr32.h"
#include "profile_layout.h"
#include "../core/series_selection.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 0060E070..0060E0AC.
__declspec(noinline) void* __cdecl find_layout_record_0060e070(void* records, const char* name) {
    struct Capture { std::uint32_t cursor; const char* name; }; volatile Capture saved;
    saved.cursor = nr::platform::ptr_to_u32(records);
    if (!field<std::uint8_t>(records, 0)) return nullptr;
    auto initial = field<std::uint8_t>(records, 0);
    saved.name = name;
    bool compare = initial != 0;
    do {
        if (compare && !core::compare_strings_006c6530(reinterpret_cast<const char*>(saved.cursor), saved.name)) return reinterpret_cast<void*>(saved.cursor);
        auto next = field<std::uint8_t>(reinterpret_cast<void*>(saved.cursor), 0x471);
        saved.cursor += 0x471u;
        if (!next) return nullptr;
        compare = true;
    } while (true);
}

// NR2003.exe 0060E1F0..0060E240.
__declspec(noinline) void* __cdecl insert_layout_event_0060e1f0(void* root, void* node) {
    struct Capture { void* root; void* node; }; volatile Capture saved;
    saved.node = node;
    saved.root = root;
    if (!saved.root) return saved.node;
    auto key = field<std::int32_t>(saved.node, 0);
    auto old = field<std::int32_t>(saved.root, 0);
    if (key < old) {
        auto* result = insert_layout_event_0060e1f0(field<void*>(saved.root, 0x10), saved.node);
        field<void*>(saved.root, 0x10) = result;
        return saved.root;
    }
    if (key == old) {
        auto* left = field<void*>(saved.root, 0x10);
        field<void*>(saved.node, 0x14) = saved.root;
        field<void*>(saved.root, 0x10) = nullptr;
        field<void*>(saved.node, 0x10) = left;
        return saved.node;
    }
    auto* result = insert_layout_event_0060e1f0(field<void*>(saved.root, 0x14), saved.node);
    field<void*>(saved.root, 0x14) = result;
    return saved.root;
}

// NR2003.exe 0060E250..0060E272.
__declspec(noinline) void* __cdecl find_layout_event_0060e250(void* node, std::int32_t key) {
    struct Capture { void* node; std::int32_t key; }; volatile Capture saved;
    saved.node = node;
    if (!saved.node) return nullptr;
    saved.key = key;
    do {
        auto current = field<std::int32_t>(saved.node, 0);
        if (saved.key < current) saved.node = field<void*>(saved.node, 0x10);
        else if (saved.key > current) saved.node = field<void*>(saved.node, 0x14);
        else return saved.node;
    } while (saved.node);
    return nullptr;
}

// NR2003.exe 0060E0B0..0060E136.
__declspec(noinline) void __cdecl bind_layout_event_0060e0b0(void* records, void* binding) {
    auto* record = find_layout_record_0060e070(records, field<const char*>(binding, 0));
    if (!record) return;
    void* node = nullptr;
    if (!mem_allocate_005cfce4(&node, 24) || !node) return;
    auto key = field<std::uint32_t>(binding, 4);
    field<void*>(node, 0x10) = nullptr;
    field<std::uint32_t>(node, 0) = key;
    auto mode = field<std::uint32_t>(binding, 8);
    field<void*>(node, 0x14) = nullptr;
    field<std::uint32_t>(node, 8) = mode;
    if (!mode) field<void*>(node, 0xC) = field<void*>(binding, 0xC);
    else field<void*>(node, 0xC) = field<void*>(binding, 0x10);
    auto user = field<std::uint32_t>(binding, 0x14);
    auto* resource = field<void*>(record, 0x46D);
    field<std::uint32_t>(node, 4) = user;
    auto* root = field<void*>(resource, 0x1A9);
    auto* result = insert_layout_event_0060e1f0(root, node);
    field<void*>(resource, 0x1A9) = result;
}

// NR2003.exe 0060E1C0..0060E1E9.
__declspec(noinline) void __cdecl bind_layout_events_0060e1c0(void* records, void* bindings) {
    auto cursor = nr::platform::ptr_to_u32(bindings);
    if (!cursor || !field<std::uint32_t>(bindings, 0)) return;
    do {
        bind_layout_event_0060e0b0(records, reinterpret_cast<void*>(cursor));
        auto next = field<std::uint32_t>(reinterpret_cast<void*>(cursor), 24);
        cursor += 24u;
        if (!next) return;
    } while (true);
}

// NR2003.exe 005FADC0..005FAE3C.
__declspec(noinline) void __fastcall invoke_layout_handler_005fadc0(void* receiver, void*, void* callback, std::uint32_t mode, void* resource, std::uint32_t user, std::uint32_t* event) {
    if (mode == 2) reinterpret_cast<void(__thiscall*)(void*)>(callback)(receiver);
    else if (mode == 3) reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(callback)(receiver, user);
    else if (mode == 4) reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(callback)(receiver, *event);
    else if (mode == 5) reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(callback)(receiver, user, *event);
    else if (mode == 6) reinterpret_cast<void(__thiscall*)(void*, void*, std::uint32_t)>(callback)(receiver, resource, user);
    else if (mode == 1) reinterpret_cast<void(__thiscall*)(void*, void*, std::uint32_t, std::uint32_t*)>(callback)(receiver, resource, user, event);
}

// NR2003.exe 0060DFF0..0060E063.
__declspec(noinline) void __cdecl dispatch_layout_event_0060dff0(void* view, void* resource, std::int32_t key, std::uint32_t event_word) {
    if (!view || !resource) return;
    auto* root = field<void*>(resource, 0x1A9);
    auto* receiver = field<void*>(view, 0x3D);
    auto* node = find_layout_event_0060e250(root, key);
    while (node) {
        if (key != field<std::int32_t>(node, 0)) return;
        auto mode = field<std::uint32_t>(node, 8);
        auto user = field<std::uint32_t>(node, 4);
        if (!mode) {
            reinterpret_cast<void(__cdecl*)(void*, void*, std::uint32_t, std::uint32_t)>(field<void*>(node, 0xC))(view, resource, user, event_word);
        } else {
            auto* callback = field<void*>(node, 0xC);
            invoke_layout_handler_005fadc0(receiver, nullptr, callback, mode, resource, user, &event_word);
        }
        node = field<void*>(node, 0x14);
    }
}
}
