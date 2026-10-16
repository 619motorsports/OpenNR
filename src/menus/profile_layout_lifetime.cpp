#include "profile_layout.h"
#include "../core/task_state_exchange.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00613770..0061377E.
__declspec(noinline) std::uint8_t __fastcall bind_cached_view_00613770(void* view, void*, void* resource) {
    return bind_view_identity_00613780(view, nullptr, resource, nullptr);
}

// NR2003.exe 006137F0..006137F6.
__declspec(noinline) std::uint32_t* __fastcall cached_view_rectangle_006137f0(void* view, void*) {
    return reinterpret_cast<std::uint32_t*>(field<std::uint32_t>(view, 4) + 8u);
}

// NR2003.exe 005FB8E0..005FB9F0.
__declspec(noinline) std::uint8_t __fastcall activate_cached_view_005fb8e0(void* view, void*) {
    struct Capture { void* view; void* resource; void* callback; void** records; std::uint32_t left, top, right, bottom; std::uint8_t result; }; volatile Capture saved;
    saved.view = view;
    auto resource = field<void*>(saved.view, 0xA);
    if (resource && bind_cached_view_00613770(saved.view, nullptr, resource)) {
        auto* rectangle = cached_view_rectangle_006137f0(saved.view, nullptr);
        saved.resource = field<void*>(saved.view, 0xA);
        saved.left = field<std::uint32_t>(rectangle, 0);
        saved.top = field<std::uint32_t>(rectangle, 4);
        saved.right = field<std::uint32_t>(rectangle, 8);
        saved.bottom = field<std::uint32_t>(rectangle, 12);
        invoke<void>(saved.resource, 0x1C, 0u, 0u);
        invoke<void>(saved.resource, 0x24, saved.right - saved.left + 1u, saved.bottom - saved.top + 1u);
    }
    if (field<std::uint8_t>(saved.view, 0x23)) return 1;
    saved.result = 0;
    if (activate_view_object_00613620(saved.view, nullptr)) {
        auto* filename = field<const char*>(saved.view, 0x25);
        saved.records = reinterpret_cast<void**>(static_cast<std::uint8_t*>(saved.view) + 0x29);
        bool loaded = false;
        if (filename) {
            saved.result = load_view_layout_0060de10(saved.view, filename, nullptr, saved.records);
            loaded = true;
        } else {
            auto* records = *reinterpret_cast<void* volatile*>(saved.records);
            if (records) {
                saved.result = instantiate_layout_0060dcf0(saved.view, records, nullptr);
                loaded = true;
            }
        }
        if (loaded) {
            field<std::uint8_t>(saved.view, 0x23) = 1;
            if (saved.result) {
                saved.callback = field<void*>(saved.view, 0x31);
                if (saved.callback) {
                    if (get_application_view_005fb040()) field<void*>(get_application_view_005fb040(), 0x20) = saved.view;
                    saved.result = reinterpret_cast<std::uint32_t(__cdecl*)()>(saved.callback)() == 1;
                    field<std::uint8_t>(saved.view, 0x24) = saved.result;
                }
                if (saved.result) {
                    auto* bindings = field<void*>(saved.view, 0x2D);
                    auto* records = *reinterpret_cast<void* volatile*>(saved.records);
                    bind_layout_events_0060e1c0(records, bindings);
                }
            }
        }
    }
    if (get_view_registry_00610890()) clear_registry_flag_00611080(get_view_registry_00610890(), nullptr);
    leave_foreground_view_006199e0(core::game_foreground_view_00f75168, nullptr);
    return saved.result;
}

// NR2003.exe 005FBA20..005FBACF.
__declspec(noinline) void __fastcall deactivate_cached_view_005fba20(void* view, void*) {
    struct Capture { void* view; void* records; void* list; void* child; }; volatile Capture saved;
    saved.view = view;
    enter_foreground_view_006199a0(core::game_foreground_view_00f75168, nullptr);
    auto* identity = field<void*>(saved.view, 0xA);
    if (identity) unbind_view_identity_bridge_006137a0(saved.view, nullptr, identity);
    deactivate_view_object_00613630(saved.view, nullptr);
    if (field<std::uint8_t>(saved.view, 0x23)) {
        saved.records = field<void*>(saved.view, 0x29);
        if (saved.records) {
            auto* callback = field<void*>(saved.view, 0x35);
            field<std::uint8_t>(saved.view, 0x23) = 0;
            if (callback && field<std::uint8_t>(saved.view, 0x24)) reinterpret_cast<void(__cdecl*)()>(callback)();
            if (field<void*>(saved.view, 0x25)) {
                free_view_layout_0060dfc0(saved.view, saved.records);
                field<void*>(saved.view, 0x29) = nullptr;
            } else {
                release_layout_resources_0060df60(saved.view, saved.records);
            }
        }
    }
    saved.list = field<void*>(saved.view, 0x39);
    if (!saved.list) return;
    while (field<std::int32_t>(saved.list, 0) > 0) {
        auto begin = field<std::uint32_t>(saved.list, 0xC);
        auto count = field<std::uint32_t>(saved.list, 0);
        saved.child = *reinterpret_cast<void* volatile*>(begin);
        if (count) {
            auto end = begin + count * 4u;
            auto cursor = begin + 4u;
            if (cursor != end) {
                auto displacement = begin - cursor;
                do {
                    auto next = *reinterpret_cast<volatile std::uint32_t*>(cursor);
                    *reinterpret_cast<volatile std::uint32_t*>(displacement + cursor) = next;
                    cursor += 4u;
                } while (cursor != end);
            }
            field<std::uint32_t>(saved.list, 0) = count - 1u;
        }
        if (saved.child) invoke<void>(saved.child, 4, 1u);
    }
}

// NR2003.exe 005FB830..005FB882.
__declspec(noinline) void __fastcall dispose_cached_view_005fb830(void* view, void*) {
    struct Capture { void* view; void* list; }; volatile Capture saved;
    saved.view = view;
    auto active = field<std::uint8_t>(saved.view, 0x23);
    field<void* const*>(saved.view, 0) = cached_view_table_006f8e40;
    if (active) deactivate_cached_view_005fba20(saved.view, nullptr);
    saved.list = field<void*>(saved.view, 0x39);
    if (saved.list) {
        auto* buffer = field<void*>(saved.list, 0xC);
        if (buffer) {
            mem_free_005cfccc(buffer);
            field<void*>(saved.list, 0xC) = nullptr;
            field<std::uint32_t>(saved.list, 0) = 0;
            field<std::uint32_t>(saved.list, 4) = 0;
        }
        mem_free_005cfccc(saved.list);
    }
    dispose_view_object_006135c0(saved.view, nullptr);
}

// NR2003.exe 00619DC0..00619DCA.
__declspec(noinline) void __fastcall dispose_profile_session_00619dc0(void* view, void*) {
    field<void* const*>(view, 0) = session_view_table_006fa8b0;
    dispose_cached_view_005fb830(view, nullptr);
}

// NR2003.exe 005FC7A0..005FC7C1.
__declspec(noinline) void* __fastcall destroy_cached_view_005fc7a0(void* view, void*, std::uint32_t) {
    struct Capture { void* view; std::uint32_t flags; }; volatile Capture saved;
    saved.view = view;
    dispose_cached_view_005fb830(saved.view, nullptr);
    __asm {
        mov al, byte ptr [ebp+8]
        movzx eax, al
        mov saved.flags, eax
    }
    if ((saved.flags & 1) && saved.view) mem_free_005cfccc(saved.view);
    return saved.view;
}

// NR2003.exe 0061A5A0..0061A5C1.
__declspec(noinline) void* __fastcall destroy_profile_session_0061a5a0(void* view, void*, std::uint32_t) {
    struct Capture { void* view; std::uint32_t flags; }; volatile Capture saved;
    saved.view = view;
    dispose_profile_session_00619dc0(saved.view, nullptr);
    __asm {
        mov al, byte ptr [ebp+8]
        movzx eax, al
        mov saved.flags, eax
    }
    if ((saved.flags & 1) && saved.view) mem_free_005cfccc(saved.view);
    return saved.view;
}
}
