#include "../platform/ptr32.h"
#include "lap_time_class.h"
#include <cstring>

namespace nr2003::menus {

namespace {

using VCallVoidFn = std::uint32_t(__thiscall*)(void*);
using VCallU32Fn = std::uint32_t(__thiscall*)(void*, std::uint32_t);
using InitGridFn = void*(__thiscall*)(void*, void*, void*, void*, std::int32_t, std::int32_t);

template <typename T>
inline T& field_at(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

inline const std::uintptr_t* vtable_of(void* obj) {
    return *reinterpret_cast<const std::uintptr_t* const*>(obj);
}

} // namespace

// Main 0048C900.
std::uint32_t __fastcall lap_class_detach_looked_up_controls_0048c900(void* receiver, void*) {
    auto* state = static_cast<std::uint8_t*>(receiver);
    *reinterpret_cast<volatile std::uint32_t*>(state + 0x15) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(state + 0x11) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(state + 0xd) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(state + 0x4) = 0;
    return 0;
}

// Main 004E2370, 1 byte.
std::uint32_t __fastcall lap_class_original_empty_virtual_hook_004e2370(void*, void*) {
    return 0;
}

// Main 004E2F70, 92 bytes.
std::uint32_t __fastcall lap_class_show_heading_and_group_publish_visibility_004e2f70(void* receiver, void*) {
    if (void* heading = field_at<void*>(receiver, 0x04)) {
        const auto heading_id = field_at<std::int32_t>(receiver, 0x08);
        if (heading_id < 0) {
            reinterpret_cast<VCallVoidFn>(vtable_of(heading)[0x4C / 4])(heading);
        } else {
            void** inner_slot = field_at<void**>(heading, 0x1AE);
            if (void* inner = *inner_slot) {
                reinterpret_cast<VCallU32Fn>(vtable_of(inner)[0x70 / 4])(inner, static_cast<std::uint32_t>(heading_id));
            }
            reinterpret_cast<VCallVoidFn>(vtable_of(heading)[0x50 / 4])(heading);
        }
    }
    if (void* group = field_at<void*>(receiver, 0x11)) {
        reinterpret_cast<VCallVoidFn>(vtable_of(group)[0x50 / 4])(group);
    }
    if (field_at<std::uint8_t>(receiver, 0x0C) == 0) {
        field_at<std::uint8_t>(receiver, 0x1021) = 1u;
        field_at<std::uint8_t>(receiver, 0x0C) = 1u;
    } else {
        field_at<std::uint8_t>(receiver, 0x0C) = 1u;
    }
    return 1u;
}

// Main 004E23F0, 76 bytes.
std::uint32_t __fastcall lap_class_set_heading_resource_and_update_visible_heading_004e23f0(
    void* receiver, void*, std::uint32_t heading_id) {
    field_at<std::uint32_t>(receiver, 0x08) = heading_id;
    const auto visible = reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x20 / 4])(receiver);
    if (static_cast<std::uint8_t>(visible) == 0) return visible;

    void* heading = field_at<void*>(receiver, 0x04);
    if (!heading) return 0;

    const auto id = field_at<std::int32_t>(receiver, 0x08);
    if (id < 0) {
        return reinterpret_cast<VCallVoidFn>(vtable_of(heading)[0x4C / 4])(heading);
    }
    void** inner_slot = field_at<void**>(heading, 0x1AE);
    if (void* inner = *inner_slot) {
        reinterpret_cast<VCallU32Fn>(vtable_of(inner)[0x70 / 4])(inner, static_cast<std::uint32_t>(id));
    }
    return reinterpret_cast<VCallVoidFn>(vtable_of(heading)[0x50 / 4])(heading);
}

// Main 004E2440, 4 bytes.
std::uint32_t __fastcall lap_class_read_visibility_byte_intoal_004e2440(void* receiver, void*) {
    return field_at<std::uint8_t>(receiver, 0x0C);
}

// Main 004E2310, 26 bytes.
std::uint32_t __fastcall lap_class_base_constructor_004e2310(void* receiver, void*, std::uint32_t heading_id) {
    field_at<std::uint32_t>(receiver, 0x04) = 0;
    field_at<std::uint32_t>(receiver, 0x08) = heading_id;
    field_at<std::uint8_t>(receiver, 0x0C) = 0;
    field_at<void*>(receiver, 0x00) = lap_class_data_006f34cc;
    return nr::platform::ptr_to_u32(receiver);
}

// Main 004E2D40, 502 bytes.
std::uint32_t __fastcall lap_class_aggregate_constructor_with_five_embedded_lap_time_objec_004e2d40(
    void* receiver, void*) {
    auto* base = static_cast<std::uint8_t*>(receiver);
    field_at<std::uint32_t>(receiver, 0x04) = 0x49A3u;
    field_at<std::uint32_t>(receiver, 0x08) = 0;
    field_at<std::uint32_t>(receiver, 0x0C) = 0;
    field_at<std::uint8_t>(receiver, 0x10) = 0;
    field_at<void*>(receiver, 0x00) = lap_class_data_006f34f0;
    std::memset(base + 0x11, 0, 10u * sizeof(std::uint32_t));

    static constexpr struct { std::uintptr_t offset; std::uint32_t heading_id; } kChildren[5] = {
        { 0x0039, 0x49AAu },
        { 0x20D1, 0x49A6u },
        { 0x4169, 0x49A8u },
        { 0x6201, 0x49A7u },
        { 0x8299, 0x49A9u },
    };

    for (const auto& entry : kChildren) {
        void* child = base + entry.offset;
        lap_class_base_constructor_004e2310(child, nullptr, entry.heading_id);
        lap_class_embedded_recorded_grid_constructor_adapter_004e32d0(
            static_cast<std::uint8_t*>(child) + 0x1022, nullptr);
        field_at<void*>(child, 0x00) = lap_class_data_006f364c;
        field_at<std::uint8_t>(child, 0x2076) = 0;
        lap_class_replicate512_negative_one_double_sentinels_004e3010(child, nullptr);
        field_at<std::uint8_t>(child, 0x2097) = 0;
    }

    field_at<void*>(receiver, 0x00) = lap_class_data_006f35f8;
    lap_class_data_008c5f30[0] = 0;
    std::memset(base + 0xA331, 0, 8u * sizeof(std::uint32_t));
    field_at<std::int32_t>(receiver, 0xA351) = -1;
    field_at<std::int32_t>(receiver, 0xA355) = -1;
    return nr::platform::ptr_to_u32(receiver);
}

// Main 004E3010, 31 bytes.
std::uint32_t __fastcall lap_class_replicate512_negative_one_double_sentinels_004e3010(void* receiver, void*) {
    auto* values = reinterpret_cast<double*>(static_cast<std::uint8_t*>(receiver) + 0x21);
    for (int i = 0; i < 512; ++i) {
        values[i] = -1.0;
    }
    return 0;
}

// Main 004E32D0, 39 bytes.
std::uint32_t __fastcall lap_class_embedded_recorded_grid_constructor_adapter_004e32d0(void* receiver, void*) {
    auto* grid = static_cast<std::uint8_t*>(receiver);
    reinterpret_cast<InitGridFn>(&lap_class_provider_005433c0)(
        grid, grid + 0x44, grid + 0x844, grid + 0x854, 1, 512);
    return nr::platform::ptr_to_u32(receiver);
}

// Main 004E2480.
std::uint32_t __fastcall lap_class_aggregate_child_count_004e2480(void* receiver, void*) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 8);
}

// Main 004E2490, 37 bytes.
std::uint32_t __fastcall lap_class_append_nonnull_child_within_ten_cell_bound_004e2490(
    void* receiver, void*, std::uint32_t child_addr) {
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    if (count >= 10 || child_addr == 0) return 0;
    auto* children = reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 0x11);
    children[count] = child_addr;
    field_at<std::int32_t>(receiver, 0x08) = count + 1;
    return 1u;
}

// Main 004E24C0, 59 bytes.
std::uint32_t __fastcall lap_class_navigate_active_child_004e24c0(void* receiver, void*) {
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    if (count == 0) return 0;

    const auto active = field_at<std::int32_t>(receiver, 0x0C);
    if (active == count - 1) {
        if (active != 0) {
            reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x34 / 4])(receiver);
        } else {
            reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x28 / 4])(receiver);
        }
    }
    const auto next_count = field_at<std::int32_t>(receiver, 0x08) - 1;
    field_at<std::int32_t>(receiver, 0x08) = next_count;
    auto* children = reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 0x11);
    children[next_count] = 0;
    return 1u;
}

// Main 004E2500.
std::uint32_t __fastcall lap_class_read_active_index_004e2500(void* receiver, void*) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
}

// Main 004E2510, 19 bytes.
std::uint32_t __fastcall lap_class_can_select_next_004e2510(void* receiver, void*) {
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    const auto active = field_at<std::int32_t>(receiver, 0x0C);
    return (active < count - 1) ? 1u : 0u;
}

// Main 004E2530, 11 bytes.
std::uint32_t __fastcall lap_class_can_select_previous_004e2530(void* receiver, void*) {
    return (field_at<std::int32_t>(receiver, 0x0C) > 0) ? 1u : 0u;
}

// Main 004E2540, 117 bytes.
std::uint32_t __fastcall lap_class_initialize_generic_children_and_detach_prior_initialize_004e2540(
    void* receiver, void*, std::uint32_t arg) {
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    for (std::int32_t i = 0; i < count; ++i) {
        if (void* child = children[i]) {
            if (reinterpret_cast<VCallU32Fn>(vtable_of(child)[0])(child, arg) == 0) {
                for (std::int32_t j = i; j >= 0; --j) {
                    if (void* prior = children[j]) {
                        reinterpret_cast<VCallVoidFn>(vtable_of(prior)[0x04 / 4])(prior);
                    }
                }
                return 0;
            }
            reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x10 / 4])(child);
        }
    }
    return 1u;
}

// Main 004E25C0, 34 bytes.
std::uint32_t __fastcall lap_class_detach_all_children_004e25c0(void* receiver, void*) {
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    for (std::int32_t i = 0; i < count; ++i) {
        if (void* child = children[i]) {
            reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x04 / 4])(child);
        }
    }
    return 0;
}

// Main 004E25F0, 34 bytes.
std::uint32_t __fastcall lap_class_reset_all_children_004e25f0(void* receiver, void*) {
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    for (std::int32_t i = 0; i < count; ++i) {
        if (void* child = children[i]) {
            reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x08 / 4])(child);
        }
    }
    return 0;
}

// Main 004E2620, 33 bytes.
std::uint32_t __fastcall lap_class_tail_show_current_child_004e2620(void* receiver, void*) {
    if (field_at<std::int32_t>(receiver, 0x08) <= 0) return 0;
    const auto active = field_at<std::int32_t>(receiver, 0x0C);
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    void* child = children[active];
    if (!child || field_at<std::uint8_t>(receiver, 0x10) != 0) return 0;
    return reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x14 / 4])(child);
}

// Main 004E2650, 24 bytes.
std::uint32_t __fastcall lap_class_tail_hide_current_child_004e2650(void* receiver, void*) {
    if (field_at<std::int32_t>(receiver, 0x08) <= 0) return 0;
    const auto active = field_at<std::int32_t>(receiver, 0x0C);
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    void* child = children[active];
    if (!child) return 0;
    return reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x10 / 4])(child);
}

// Main 004E2670, 50 bytes.
std::uint32_t __fastcall lap_class_test_active_child_visibility_004e2670(void* receiver, void*) {
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    for (std::int32_t i = 0; i < count; ++i) {
        if (void* child = children[i]) {
            const auto visible = reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x20 / 4])(child);
            if (static_cast<std::uint8_t>(visible) != 0) return 1u;
        }
    }
    return 0;
}

// Main 004E26C0, 57 bytes.
std::uint32_t __fastcall lap_class_navigate_previous_child_with_hide_show_callbacks_004e26c0(void* receiver, void*) {
    if (field_at<std::int32_t>(receiver, 0x0C) <= 0) return 0;
    const auto was_visible = static_cast<std::uint8_t>(
        reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x2C / 4])(receiver));
    reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x28 / 4])(receiver);
    const auto next_index = field_at<std::int32_t>(receiver, 0x0C) - 1;
    field_at<std::int32_t>(receiver, 0x0C) = next_index;
    reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x30 / 4])(receiver, static_cast<std::uint32_t>(next_index));
    if (was_visible != 0) {
        return reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x24 / 4])(receiver);
    }
    return 0;
}

// Main 004E2700, 63 bytes.
std::uint32_t __fastcall lap_class_navigate_next_child_with_hide_show_callbacks_004e2700(void* receiver, void*) {
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    const auto active = field_at<std::int32_t>(receiver, 0x0C);
    if (active >= count - 1) return 0;

    const auto was_visible = static_cast<std::uint8_t>(
        reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x2C / 4])(receiver));
    reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x28 / 4])(receiver);
    const auto next_index = field_at<std::int32_t>(receiver, 0x0C) + 1;
    field_at<std::int32_t>(receiver, 0x0C) = next_index;
    reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x30 / 4])(receiver, static_cast<std::uint32_t>(next_index));
    if (was_visible != 0) {
        return reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x24 / 4])(receiver);
    }
    return 0;
}

// Main 004E2740, 117 bytes.
std::uint32_t __fastcall lap_class_activate_specific_child_and_refresh_004e2740(
    void* receiver, void*, std::uint32_t index_word) {
    const auto target = static_cast<std::int32_t>(index_word);
    if (target < 0 || target >= field_at<std::int32_t>(receiver, 0x08)) return 0;

    const auto was_visible = static_cast<std::uint8_t>(
        reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x2C / 4])(receiver));
    const auto count = field_at<std::int32_t>(receiver, 0x08);
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    for (std::int32_t i = 0; i < count; ++i) {
        if (i != target) {
            if (void* child = children[i]) {
                reinterpret_cast<VCallVoidFn>(vtable_of(child)[0x10 / 4])(child);
            }
        } else if (was_visible != 0 && children[i] != nullptr && field_at<std::uint8_t>(receiver, 0x10) == 0) {
            reinterpret_cast<VCallVoidFn>(vtable_of(children[i])[0x14 / 4])(children[i]);
        }
    }
    field_at<std::int32_t>(receiver, 0x0C) = target;
    return reinterpret_cast<VCallU32Fn>(vtable_of(receiver)[0x30 / 4])(receiver, index_word);
}

// Main 004E27C0, 28 bytes.
std::uint32_t __fastcall lap_class_tail_export_current_child_004e27c0(
    void* receiver, void*, std::uint32_t file_addr) {
    if (field_at<std::int32_t>(receiver, 0x08) <= 0) return 0;
    const auto active = field_at<std::int32_t>(receiver, 0x0C);
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    void* child = children[active];
    if (!child) return 0;
    return reinterpret_cast<VCallU32Fn>(vtable_of(child)[0x18 / 4])(child, file_addr);
}

// Main 004E27E0, 45 bytes.
std::uint32_t __fastcall lap_class_iterate_report_children_004e27e0(
    void* receiver, void*, std::uint32_t file_addr) {
    auto* children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(receiver) + 0x11);
    std::uint32_t result = 0;
    for (std::uint32_t i = 0; i < 10u; ++i) {
        if (void* child = children[i]) {
            result = reinterpret_cast<VCallU32Fn>(vtable_of(child)[0x18 / 4])(child, file_addr);
            if (result == 0) return 0;
        }
    }
    return result;
}

} // namespace nr2003::menus
