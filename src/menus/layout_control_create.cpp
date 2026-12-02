#include "application_profile.h"
#include "button_audio_input.h"
#include "layout_button_shared.h"
#include "layout_control_lifetime.h"
#include "layout_control_state.h"
#include "layout_controls.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "view_tables.h"
#include "window_dialog_commands.h"
#include <intrin.h>

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00613BB0..00613C52.
void* __fastcall initialize_layout_control_00613bb0(void* control, void*, LayoutCursor* cursor) {
    initialize_layout_base_00609880(control, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
    field<std::uint8_t>(control, 0x1AD) = 0;
    field<void*>(control, 0x1AE) = static_cast<std::uint8_t*>(control) + 0x12;
    field<void* const*>(control, 0) = layout_text_control_table_006fa130;
    void* resource = nullptr;
    if (mem_allocate_005cfce4(&resource, 0x6B) && resource) {
        const auto* font = static_cast<const char*>(record) + 0x305;
        const auto text = field<std::uint32_t>(record, 0x327);
        const auto mode = field<std::uint32_t>(record, 0x431);
        const auto height = field<std::uint32_t>(record, 0x110);
        const auto width = field<std::uint32_t>(record, 0x10C);
        const auto y = field<std::uint32_t>(record, 0x108);
        const auto x = field<std::uint32_t>(record, 0x104);
        resource = initialize_layout_text_sprite_00615260(resource, nullptr, x, y, width, height, mode, text, font);
    } else {
        resource = nullptr;
    }
    field<void*>(control, 0x12) = resource;
    if (resource) {
        const auto style = field<std::uint32_t>(record, 0x43D);
        invoke<void>(resource, 0x84, style);
    }
    apply_layout_text_color_00613d00(control, nullptr);
    return control;
}

// NR2003.exe 00613E10..00613E9E.
void* __fastcall initialize_layout_control_00613e10(void* control, void*, LayoutCursor* cursor) {
    initialize_layout_base_00609880(control, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
    field<void* const*>(control, 0) = layout_rectangle_control_table_006fa230;
    void* resource = nullptr;
    if (mem_allocate_005cfce4(&resource, 0x4B) && resource) {
        const auto low = field<std::uint8_t>(record, 0x2F9);
        const auto second = field<std::uint8_t>(record, 0x2FA);
        const auto third = field<std::uint8_t>(record, 0x2FB);
        const auto fourth = field<std::uint8_t>(record, 0x2FC);
        const std::uint32_t color = low | (static_cast<std::uint32_t>(second) << 8)
            | (static_cast<std::uint32_t>(third) << 16) | (static_cast<std::uint32_t>(fourth) << 24);
        const auto height = field<std::uint32_t>(record, 0x110);
        const auto width = field<std::uint32_t>(record, 0x10C);
        const auto y = field<std::uint32_t>(record, 0x108);
        const auto x = field<std::uint32_t>(record, 0x104);
        resource = initialize_layout_rectangle_sprite_00615640(resource, nullptr, x, y, width, height, color);
    } else {
        resource = nullptr;
    }
    field<void*>(control, 0x12) = resource;
    return control;
}

// NR2003.exe 006143C0..00614428.
void* __fastcall initialize_layout_control_006143c0(void* control, void*, LayoutCursor* cursor) {
    initialize_layout_base_00609880(control, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
    field<void* const*>(control, 0) = layout_empty_control_table_006fa340;
    void* resource = nullptr;
    if (mem_allocate_005cfce4(&resource, 0x4F) && resource) {
        const auto height = field<std::uint32_t>(record, 0x110);
        const auto width = field<std::uint32_t>(record, 0x10C);
        const auto y = field<std::uint32_t>(record, 0x108);
        const auto x = field<std::uint32_t>(record, 0x104);
        resource = initialize_layout_empty_sprite_00613980(resource, nullptr, x, y, width, height);
    } else {
        resource = nullptr;
    }
    field<void*>(control, 0x12) = resource;
    return control;
}

// NR2003.exe 00613F50..00614074.
void* __fastcall initialize_layout_control_00613f50(void* control, void*, LayoutCursor* cursor, std::uint32_t) {
    initialize_layout_base_00609880(control, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
    field<void* const*>(control, 0) = layout_bitmap_control_table_006fa2b0;
    field<std::uint32_t>(control, 0x1B5) = 0;
    const auto present = field<std::uint8_t>(record, 0x32F);
    const auto* name = static_cast<const char*>(record) + 0x32F;
    field<void*>(control, 0x1B1) = nullptr;
    field<void*>(control, 0x1AD) = nullptr;
    if (!present) return control;

    auto* bitmap = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, name);
    field<void*>(control, 0x1B1) = bitmap;
    if (!bitmap) return control;

    const auto scaled = field<std::uint8_t>(record, 0x181);
    void* resource = nullptr;
    if (scaled) {
        if (mem_allocate_005cfce4(&resource, 0xF0) && resource) {
            const auto height = field<std::uint32_t>(record, 0x110);
            auto* pixels = field<void*>(bitmap, 0xC);
            const auto width = field<std::uint32_t>(record, 0x10C);
            const auto x = field<std::uint32_t>(record, 0x104);
            const auto y = field<std::uint32_t>(record, 0x108);
            resource = initialize_layout_scaled_bitmap_sprite_00615940(resource, nullptr, x, y, 0, 0, pixels, width, height);
        } else {
            resource = nullptr;
        }
    } else {
        if (mem_allocate_005cfce4(&resource, 0xF0) && resource) {
            auto* pixels = field<void*>(bitmap, 0xC);
            const auto y = field<std::uint32_t>(record, 0x108);
            const auto x = field<std::uint32_t>(record, 0x104);
            resource = initialize_layout_bitmap_sprite_00615880(resource, nullptr, x, y, 0, 0, pixels);
        } else {
            resource = nullptr;
        }
    }

    field<void*>(control, 0x12) = resource;
    if (resource) {
        const auto enabled = field<std::uint8_t>(record, 0x180);
        field<void*>(control, 0x1AD) = bitmap;
        if (enabled) enable_layout_identity_00609c90(control, nullptr, 1);
    } else {
        resource_manager_00611db0()->release_00612950(bitmap);
        field<void*>(control, 0x1B1) = nullptr;
    }
    return control;
}

// NR2003.exe 00609C90..00609CA6.
void __fastcall enable_layout_identity_00609c90(void* control, void*, std::uint32_t enabled) {
    if (auto* child = field<void*>(control, 0x12)) {
        invoke<void>(child, 0x50, enabled);
    }
}

// NR2003.exe 00613D00..00613D31.
void __fastcall apply_layout_text_color_00613d00(void* control, void*) {
    auto* record = field<void*>(control, 0xE);
    const auto* color = static_cast<const char*>(record) + 0x1CC;
    if (!*color) return;
    auto* slot = field<void*>(control, 0x1AE);
    auto* resource = field<void*>(slot, 0);
    if (!resource) return;
    std::uint32_t parsed = 0;
    parse_layout_color_005fa970(&parsed, color);
    invoke<void>(resource, 0x78, parsed);
}

namespace {
extern void* const layout_sprite_control_table_006fa1b0[31];

// NR2003.exe 00613C60..00613CB0. Keep the holder, not its pointee, across the pair-out call.
std::uint32_t __fastcall offset_layout_text_control_00613c60(
    void* control, void*, std::uint32_t dx, std::uint32_t dy) {
    auto* holder = field<void*>(control, 0x1AE);
    std::uint32_t x = 0;
    std::uint32_t y = 0;
    auto* sprite = field<void*>(holder, 0);
    invoke<std::uint32_t>(sprite, 0x7C, &x, &y);
    x += dx;
    y += dy;
    sprite = field<void*>(holder, 0);
    return invoke<std::uint32_t>(sprite, 0x20, x, y);
}

// NR2003.exe 00613CC0..00613CEB.
void __fastcall dispose_layout_text_control_00613cc0(void* control, void*) {
    auto* sprite = field<void*>(control, 0x12);
    field<void* const*>(control, 0) = layout_text_control_table_006fa130;
    if (sprite) invoke<void*>(sprite, 4, std::uint32_t{1});
    field<void*>(control, 0x12) = nullptr;
    field<void* const*>(control, 0) = layout_sprite_control_table_006fa1b0;
    dispose_layout_control_base_00609c30(control, nullptr);
}

// NR2003.exe 00613CF0..00613CFF.
void __fastcall configure_layout_text_control_00613cf0(void* control, void*) {
    apply_control_child_configuration_00609d40(control, nullptr);
    apply_layout_text_color_00613d00(control, nullptr);
}

// NR2003.exe 00613D80..00613DB1.
void __fastcall apply_layout_text_alternate_color_00613d80(void* control, void*) {
    auto* record = field<void*>(control, 0xE);
    const auto* color = static_cast<const char*>(record) + 0x22F;
    if (!*color) return;
    auto* slot = field<void*>(control, 0x1AE);
    auto* resource = field<void*>(slot, 0);
    if (!resource) return;
    std::uint32_t parsed = 0;
    parse_layout_color_005fa970(&parsed, color);
    invoke<void>(resource, 0x78, parsed);
}

// NR2003.exe 00613E00..00613E0C.
std::uint32_t __fastcall forward_layout_text_control_00613e00(void* control, void*, std::uint32_t text_id) {
    auto* slot = field<void*>(control, 0x1AE);
    auto* sprite = field<void*>(slot, 0);
    return invoke<std::uint32_t>(sprite, 0x70, text_id);
}

// Main 00613F20..00613F4B.
__declspec(noinline) void __fastcall dispose_layout_rectangle_control_00613f20(void* control, void*) {
    auto* sprite = field<void*>(control, 0x12);
    field<void* const*>(control, 0) = layout_rectangle_control_table_006fa230;
    if (sprite) invoke<void*>(sprite, 4, std::uint32_t{1});
    field<void*>(control, 0x12) = nullptr;
    field<void* const*>(control, 0) = layout_sprite_control_table_006fa1b0;
    [[clang::musttail]] return dispose_layout_control_base_00609c30(control, nullptr);
}

// Main 00614150..006141B5. Sample each owner at its native point in disposal.
__declspec(noinline) void __fastcall dispose_layout_bitmap_control_00614150(void* control, void*) {
    auto* sprite = field<void*>(control, 0x12);
    field<void* const*>(control, 0) = layout_bitmap_control_table_006fa2b0;
    if (sprite) invoke<void*>(sprite, 4, std::uint32_t{1});
    auto* resource = field<void*>(control, 0x1B1);
    field<void*>(control, 0x12) = nullptr;
    if (resource) resource_manager_00611db0()->release_00612950(resource);
    auto* owned_bitmap = field<void*>(control, 0x1B5);
    field<void*>(control, 0x1B1) = nullptr;
    if (owned_bitmap) invoke<void>(owned_bitmap, 4);
    field<void*>(control, 0x1B5) = nullptr;
    field<void* const*>(control, 0) = layout_sprite_control_table_006fa1b0;
    [[clang::musttail]] return dispose_layout_control_base_00609c30(control, nullptr);
}

__forceinline void release_layout_bitmap_override(void* control) {
    auto* owned_bitmap = field<void*>(control, 0x1B5);
    if (owned_bitmap) invoke<void>(owned_bitmap, 4);
}

__forceinline void change_layout_bitmap_sprite(void* sprite, void* bitmap) {
    invoke<void>(sprite, 8);
    // Keep the vptr across both dimension calls, but read the resize slot afterward.
    auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
    field<void*>(sprite, 0x47) = bitmap;
    const auto height = bitmap_height_0061a8d0(bitmap);
    const auto width = bitmap_width_0061a8c0(bitmap);
    reinterpret_cast<void(__thiscall*)(void*, std::int32_t, std::int32_t)>(table[0x24 / 4])(
        sprite, static_cast<std::int32_t>(width), static_cast<std::int32_t>(height));
    invoke<void>(sprite, 8);
}

// Main 006141C0..00614224.
__declspec(noinline) void __fastcall set_layout_bitmap_resource_006141c0(void* control, void*, void*) {
    release_layout_bitmap_override(control);
    auto* resource = *(static_cast<void* const volatile*>(_AddressOfReturnAddress()) + 1);
    field<void*>(control, 0x1B5) = nullptr;
    field<void*>(control, 0x1AD) = resource;
    auto* sprite = field<void*>(control, 0x12);
    auto* bitmap = field<void*>(resource, 0xC);
    if (field<void*>(sprite, 0x47) != bitmap) change_layout_bitmap_sprite(sprite, bitmap);
}

// Main 00614230..006142AE.
__declspec(noinline) void __fastcall select_layout_bitmap_resource_00614230(void* control, void*, void*) {
    release_layout_bitmap_override(control);
    auto* resource = *(static_cast<void* const volatile*>(_AddressOfReturnAddress()) + 1);
    field<void*>(control, 0x1B5) = nullptr;
    if (!resource) resource = field<void*>(control, 0x1B1);
    field<void*>(control, 0x1AD) = resource;
    resource = field<void*>(control, 0x1AD);
    auto* sprite = field<void*>(control, 0x12);
    auto* bitmap = field<void*>(resource, 0xC);
    if (field<void*>(sprite, 0x47) != bitmap) change_layout_bitmap_sprite(sprite, bitmap);
}

template<bool Acquire>
__forceinline void set_layout_native_bitmap(void* control, void* const volatile* argument) {
    release_layout_bitmap_override(control);
    auto* bitmap = *argument;
    auto* resource = field<void*>(control, 0x1B1);
    field<void*>(control, 0x1B5) = nullptr;
    field<void*>(control, 0x1AD) = resource;
    if (!bitmap) {
        bitmap = field<void*>(resource, 0xC);
    } else if constexpr (Acquire) {
        auto* table = field<const volatile std::uintptr_t*>(bitmap, 0);
        field<void*>(control, 0x1B5) = bitmap;
        reinterpret_cast<void(__thiscall*)(void*)>(table[0])(bitmap);
    }

    auto* sprite = field<void*>(control, 0x12);
    invoke<void>(sprite, 8);
    if (field<void*>(sprite, 0x47) != bitmap) change_layout_bitmap_sprite(sprite, bitmap);
    invoke<void>(sprite, 8);
}

// Main 006142B0..0061433A and 00614340..006143BC.
__declspec(noinline) void __fastcall set_layout_bitmap_native_acquired_006142b0(void* control, void*, void*) {
    set_layout_native_bitmap<true>(control, static_cast<void* const volatile*>(_AddressOfReturnAddress()) + 1);
}

__declspec(noinline) void __fastcall set_layout_bitmap_native_borrowed_00614340(void* control, void*, void*) {
    set_layout_native_bitmap<false>(control, static_cast<void* const volatile*>(_AddressOfReturnAddress()) + 1);
}

// Main 00614430..0061445B.
__declspec(noinline) void __fastcall dispose_layout_empty_control_00614430(void* control, void*) {
    auto* sprite = field<void*>(control, 0x12);
    field<void* const*>(control, 0) = layout_empty_control_table_006fa340;
    if (sprite) invoke<void*>(sprite, 4, std::uint32_t{1});
    field<void*>(control, 0x12) = nullptr;
    field<void* const*>(control, 0) = layout_sprite_control_table_006fa1b0;
    [[clang::musttail]] return dispose_layout_control_base_00609c30(control, nullptr);
}

__declspec(noinline) std::uint32_t __fastcall layout_sprite_control_code_006144f0(void*, void*, std::uint32_t) {
    return 0xF00E;
}

__declspec(noinline) void __fastcall layout_sprite_control_noop_00614500() {}
__declspec(noinline) void __fastcall layout_sprite_control_noop_00614510() {}

// NR2003.exe 00614520.
std::uint32_t __fastcall forward_layout_sprite_control_00614520(void* control, void*) {
    return invoke<std::uint32_t>(control, 0x70);
}

// NR2003.exe 00614530..00614534 and 00614540..00614544.
void __fastcall disable_layout_text_control_00614530(void* control, void*) {
    apply_layout_text_alternate_color_00613d80(control, nullptr);
}

void __fastcall enable_layout_text_control_00614540(void* control, void*) {
    apply_layout_text_color_00613d00(control, nullptr);
}

// Main 00614550..00614571. Disposal can change the caller's low flag byte.
__declspec(noinline) void* __fastcall destroy_layout_text_control_00614550(void* control, void*, std::uint32_t) {
    dispose_layout_text_control_00613cc0(control, nullptr);
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(void*);
    if (*flag & 1u) {
        if (auto* object = static_cast<void* volatile&>(control)) mem_free_005cfccc(object);
    }
    return control;
}

// Main 00614580..006145A3. The intermediate table is installed even on direct deletion.
__declspec(noinline) void* __fastcall destroy_layout_sprite_control_00614580(void* control, void*, std::uint32_t) {
    field<void* const*>(control, 0) = layout_sprite_control_table_006fa1b0;
    dispose_layout_control_base_00609c30(control, nullptr);
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(void*);
    if (*flag & 1u) mem_free_005cfccc(control);
    return control;
}

// Main 006145B0..006145D1 and 00614620..00614641 test the receiver only after the caller's flag.
__declspec(noinline) void* __fastcall destroy_layout_rectangle_control_006145b0(void* control, void*, std::uint32_t) {
    dispose_layout_rectangle_control_00613f20(control, nullptr);
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(void*);
    if (*flag & 1u) {
        if (auto* object = static_cast<void* volatile&>(control)) mem_free_005cfccc(object);
    }
    return control;
}

// Main 006145E0..006145E6 and 006145F0..00614611.
__declspec(noinline) void* __fastcall layout_bitmap_control_resource_006145e0(void* control, void*) {
    return field<void*>(control, 0x1AD);
}

__declspec(noinline) void* __fastcall destroy_layout_bitmap_control_006145f0(void* control, void*, std::uint32_t) {
    dispose_layout_bitmap_control_00614150(control, nullptr);
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(void*);
    if (*flag & 1u) {
        if (auto* object = static_cast<void* volatile&>(control)) mem_free_005cfccc(object);
    }
    return control;
}

__declspec(noinline) void* __fastcall destroy_layout_empty_control_00614620(void* control, void*, std::uint32_t) {
    dispose_layout_empty_control_00614430(control, nullptr);
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(void*);
    if (*flag & 1u) {
        if (auto* object = static_cast<void* volatile&>(control)) mem_free_005cfccc(object);
    }
    return control;
}

#define LAYOUT_SPRITE_CONTROL_SLOTS(destroy, configure, enable, disable, offset) \
    reinterpret_cast<void*>(layout_control_ready_005fdab0), \
    reinterpret_cast<void*>(destroy), \
    reinterpret_cast<void*>(layout_sprite_control_code_006144f0), \
    reinterpret_cast<void*>(enter_layout_group_005fd960), \
    reinterpret_cast<void*>(leave_layout_group_005fd970), \
    reinterpret_cast<void*>(layout_sprite_control_noop_00614500), \
    reinterpret_cast<void*>(release_layout_focus_00609ce0), \
    reinterpret_cast<void*>(layout_control_false_005fd980), \
    reinterpret_cast<void*>(layout_control_false_005fd990), \
    reinterpret_cast<void*>(bind_layout_event_view_00609d10), \
    reinterpret_cast<void*>(configure), \
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80), \
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0), \
    reinterpret_cast<void*>(clear_button_payload_00602a90), \
    reinterpret_cast<void*>(default_layout_selection_005fd9b0), \
    reinterpret_cast<void*>(set_layout_selection_005fd9c0), \
    reinterpret_cast<void*>(layout_selection_005fd9d0), \
    reinterpret_cast<void*>(enable), \
    reinterpret_cast<void*>(disable), \
    reinterpret_cast<void*>(clear_layout_control_state_00609e20), \
    reinterpret_cast<void*>(set_layout_control_state_00609e40), \
    reinterpret_cast<void*>(multiline_state_005fda00), \
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10), \
    reinterpret_cast<void*>(multiline_has_focus_children_005fda20), \
    reinterpret_cast<void*>(multiline_focus_event_005fda30), \
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0), \
    reinterpret_cast<void*>(layout_child_bounds_00609f30), \
    reinterpret_cast<void*>(offset), \
    reinterpret_cast<void*>(invalidate_layout_child_00609e70), \
    reinterpret_cast<void*>(layout_sprite_control_noop_00614510), \
    reinterpret_cast<void*>(forward_layout_sprite_control_00614520)

#define LAYOUT_STANDARD_SPRITE_CONTROL_SLOTS(destroy) \
    LAYOUT_SPRITE_CONTROL_SLOTS(destroy, apply_control_child_configuration_00609d40, \
        enable_multiline_control_005fd9e0, disable_multiline_control_005fd9f0, offset_multiline_control_005fda40)

// The plain sprite, rectangle, and empty control tables each end before one alignment word.
void* const layout_sprite_control_table_006fa1b0[31] = {
    LAYOUT_STANDARD_SPRITE_CONTROL_SLOTS(destroy_layout_sprite_control_00614580)
};
}

// Main [006FA130, 006FA1B0); the word at 006FA1B0 starts the plain sprite table.
void* const layout_text_control_table_006fa130[32] = {
    LAYOUT_SPRITE_CONTROL_SLOTS(destroy_layout_text_control_00614550, configure_layout_text_control_00613cf0,
        enable_layout_text_control_00614540, disable_layout_text_control_00614530, offset_layout_text_control_00613c60),
    reinterpret_cast<void*>(forward_layout_text_control_00613e00)
};

void* const layout_rectangle_control_table_006fa230[31] = {
    LAYOUT_STANDARD_SPRITE_CONTROL_SLOTS(destroy_layout_rectangle_control_006145b0)
};

// Main [006FA2B0, 006FA340); the word at 006FA340 starts the empty control table.
void* const layout_bitmap_control_table_006fa2b0[36] = {
    LAYOUT_STANDARD_SPRITE_CONTROL_SLOTS(destroy_layout_bitmap_control_006145f0),
    reinterpret_cast<void*>(set_layout_bitmap_resource_006141c0),
    reinterpret_cast<void*>(select_layout_bitmap_resource_00614230),
    reinterpret_cast<void*>(set_layout_bitmap_native_borrowed_00614340),
    reinterpret_cast<void*>(set_layout_bitmap_native_acquired_006142b0),
    reinterpret_cast<void*>(layout_bitmap_control_resource_006145e0)
};

void* const layout_empty_control_table_006fa340[31] = {
    LAYOUT_STANDARD_SPRITE_CONTROL_SLOTS(destroy_layout_empty_control_00614620)
};
#undef LAYOUT_STANDARD_SPRITE_CONTROL_SLOTS
#undef LAYOUT_SPRITE_CONTROL_SLOTS
}
