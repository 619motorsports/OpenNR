#include "window_dialogs.h"
#include "profile_workflow.h"
#include "view_object_initialize.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060EA40..0060EA5A keeps the second manager lookup.
void __cdecl attach_dialog_session_0060ea40(void* session) {
    if (get_view_manager_0060ebc0())
        prepare_dialog_session_0060fc20(get_view_manager_0060ebc0(), nullptr, session);
}

// Main 0060FC20..0060FC46 tests the current resource after the callback.
void __fastcall prepare_dialog_session_0060fc20(ViewManager* manager, void*, void* session) {
    profile_detail::invoke<void>(session, 0x1C);
    if (session == field<void*>(manager, 4))
        activate_view_resource_0060f7f0(manager, nullptr, next_dialog_session_0060f870(manager, nullptr, session));
}

// Main 0060F870..0060F901 scans after the current resource, then from the head.
void* __fastcall next_dialog_session_0060f870(ViewManager* manager, void*, void* session) {
    auto next = [manager](void* node) -> void* {
        if (!node) return nullptr;
        auto* following = field<void*>(node, 4);
        auto* value = field<void*>(node, 0);
        field<void*>(manager, 0x2E) = following;
        return value;
    };
    auto* value = next(field<void*>(manager, 0x2A));
    while (value) {
        if (value == session) {
            value = next(field<void*>(manager, 0x2E));
            if (value) goto find_ready;
            break;
        }
        value = next(field<void*>(manager, 0x2E));
    }
    value = next(field<void*>(manager, 0x2A));
find_ready:
    while (value) {
        if (field<std::uint8_t>(field<void*>(value, 4), 0x18)) return value;
        value = next(field<void*>(manager, 0x2E));
    }
    return next(field<void*>(manager, 0x2A));
}

// Main 00601EC0..00601F91 retains allocation failure and modular pointer arithmetic.
std::uint8_t __fastcall append_dialog_listener_00601ec0(void* input, void*, void* listener) {
    const auto count = field<std::uint32_t>(input, 0x1FD);
    auto capacity = field<std::uint32_t>(input, 0x201);
    std::uint32_t position;
    if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
        void* allocation = nullptr;
        capacity += field<std::uint32_t>(input, 0x205);
        if (!mem_allocate_005cfce4(&allocation, capacity * 4u)) {
            position = field<std::uint32_t>(input, 0x209) + count * 4u;
            goto result;
        }
        field<std::uint32_t>(input, 0x201) = capacity;
        for (std::uint32_t index = 0; static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count); ++index) {
            auto destination = reinterpret_cast<std::uintptr_t>(allocation) + index * 4u;
            if (destination) *reinterpret_cast<volatile std::uint32_t*>(destination) =
                *reinterpret_cast<volatile std::uint32_t*>(field<std::uint32_t>(input, 0x209) + index * 4u);
        }
        if (auto* previous = field<void*>(input, 0x209)) mem_free_005cfccc(previous);
        field<void*>(input, 0x209) = allocation;
    }
    {
        const auto buffer = field<std::uint32_t>(input, 0x209);
        position = buffer + count * 4u;
        if (position) *reinterpret_cast<void* volatile*>(position) = listener;
        field<std::uint32_t>(input, 0x1FD) = count + 1u;
        position = buffer + (count + 1u) * 4u - 4u;
    }
result:
    const auto current_count = field<std::uint32_t>(input, 0x1FD);
    const auto current_buffer = field<std::uint32_t>(input, 0x209);
    return position != current_buffer + current_count * 4u;
}
}
