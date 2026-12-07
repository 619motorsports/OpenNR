#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "layout_column_cells.h"
#include "layout_text_methods.h"
#include "view_tables.h"
#include <intrin.h>
#include "layout_column_internal.h"
#include "layout_button_shared.h"
#include "layout_column_hover.h"
#include "layout_column_row_selection.h"
#include "layout_column_selection.h"
#include "layout_control_state.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_slider.h"
#include "view_object_initialize.h"
#include "window_dialog_commands.h"
#include "../core/crt_startup.h"
#include "bff_tree.h"
#include "layout_controls.h"
#include "resource_manager.h"

// === src/menus/layout_column_cells.cpp ===
namespace nr2003::menus {
namespace {
template<class T> volatile T& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(object) + offset);
}
}
// Main 00608E50..00608E74. Forward to update_column_cell_00607a10 with default style 4.
std::uint32_t __fastcall set_column_cell_default_00608e50(
    void* control, void*, std::int32_t row, std::int32_t column, const std::uint16_t* text) {
    auto* const slot = *reinterpret_cast<void* const volatile*>(static_cast<std::uint8_t*>(control) + 0x1B6u);
    auto* const child = *static_cast<void* const volatile*>(slot);
    if (!child) return nr::platform::ptr_to_u32(slot);
    return update_column_cell_00607a10(child, nullptr, row, column, text, 4);
}
// Main 00608E80..00608E93. Forward to update_column_cell_00607a10 if child is present.
std::uint32_t __fastcall set_column_cell_00608e80(
    void* control, void*, std::int32_t row, std::int32_t column, const std::uint16_t* text, std::int32_t style) {
    auto* const slot = *reinterpret_cast<void* const volatile*>(static_cast<std::uint8_t*>(control) + 0x1B6u);
    auto* const child = *static_cast<void* const volatile*>(slot);
    if (!child) return nr::platform::ptr_to_u32(slot);
    return update_column_cell_00607a10(child, nullptr, row, column, text, style);
}
// Main 00607A10..00607AB0, 161 bytes. The column home also receives the lookup output.
__declspec(noinline) std::uint32_t __fastcall update_column_cell_00607a10(void* control, void*, std::int32_t, std::int32_t, const std::uint16_t*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word size = *reinterpret_cast<const volatile Word*>(self + 0x47u);
    Word node;
    if (size) {
        const Word column = homes[1];
        const Word root = *reinterpret_cast<const volatile Word*>(self + 0x53u);
        const Word payload = *reinterpret_cast<const volatile Word*>(root + 0x14u);
        const Word key[2] = {column, payload};
        void** returned = find_column_node_00609510(reinterpret_cast<void*>(self + 0x47u), nullptr,
            reinterpret_cast<void**>(const_cast<Word*>(homes + 1)), reinterpret_cast<const std::int32_t*>(key));
        node = *reinterpret_cast<const volatile Word*>(returned);
    } else {
        node = self + 0x4Bu;
    }
    if (node == self + 0x4Bu) return self + 0x4Bu;
    const Word row = homes[0];
    const Word payload = *reinterpret_cast<const volatile Word*>(node + 0x14u);
    const Word cell = nr::platform::ptr_to_u32(find_column_cell_006074c0(
        reinterpret_cast<void*>(payload), nullptr, static_cast<std::int32_t>(row)));
    if (cell) {
        const Word old_text = *reinterpret_cast<const volatile Word*>(cell);
        const Word text = homes[2];
        const Word equal = equal_layout_text_005faa90(reinterpret_cast<const std::uint16_t*>(text),
            reinterpret_cast<const std::uint16_t*>(old_text));
        if ((equal & 0xFFu) != 0) {
            const Word style = homes[3];
            const Word old_style = *reinterpret_cast<const volatile Word*>(cell + 4u);
            if (style == old_style) return old_style;
        }
    }
    const Word first_table = *reinterpret_cast<const volatile Word*>(self);
    const Word first_method = *reinterpret_cast<const volatile Word*>(first_table + 8u);
    using Invalidate = Word (__fastcall*)(void*, void*);
    reinterpret_cast<Invalidate>(first_method)(control, reinterpret_cast<void*>(first_table));
    const Word style = homes[3];
    const Word text = homes[2];
    const Word requested = homes[0];
    const Word current_payload = *reinterpret_cast<const volatile Word*>(node + 0x14u);
    replace_column_cell_006073e0(reinterpret_cast<void*>(current_payload), nullptr,
        static_cast<std::int32_t>(requested), reinterpret_cast<const std::uint16_t*>(text), static_cast<std::int32_t>(style));
    const Word last_table = *reinterpret_cast<const volatile Word*>(self);
    const Word last_method = *reinterpret_cast<const volatile Word*>(last_table + 8u);
    return reinterpret_cast<Invalidate>(last_method)(control, nullptr);
}
void* __fastcall find_column_cell_006074c0(void* column, void*, std::int32_t row) {
    auto selected = static_cast<std::uint32_t>(row);
    if (row < 0 || row >= field<std::int32_t>(column, 0x0C))
        selected = field<std::uint32_t>(column, 0x0C);
    const auto first = field<std::uint32_t>(column, 0x18) + selected * 4u;
    const auto count = field<std::uint32_t>(column, 0x0C);
    const auto end = field<std::uint32_t>(column, 0x18) + count * 4u;
    if (first == end) return nullptr;
    auto* cell = *reinterpret_cast<void* volatile*>(first);
    return cell ? cell : nullptr;
}
// Main 006073E0..006074B4, 213 bytes. Both allocations publish through the original row home.
__declspec(noinline) void __fastcall replace_column_cell_006073e0(void* column, void*, std::int32_t, const std::uint16_t*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(column);
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word selected = homes[0];
    if (static_cast<std::int32_t>(selected) < 0) {
        selected = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    } else {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
        if (static_cast<std::int32_t>(selected) >= static_cast<std::int32_t>(count))
            selected = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    }
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x18u);
    const Word slot = begin + selected * 4u;
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    if (slot == begin + count * 4u) return;
    const Word old = *reinterpret_cast<const volatile Word*>(slot);
    if (old) {
        const Word old_text = *reinterpret_cast<const volatile Word*>(old);
        if (old_text) mem_free_005cfccc(reinterpret_cast<void*>(old_text));
        mem_free_005cfccc(reinterpret_cast<void*>(old));
    }
    const Word text = homes[1];
    *reinterpret_cast<volatile Word*>(slot) = 0;
    if (text == 0 || *reinterpret_cast<const volatile std::uint16_t*>(text) == 0) return;
    const Word object_status = static_cast<Word>(mem_allocate_005cfce4(
        reinterpret_cast<void**>(const_cast<Word*>(homes)), 8));
    const Word object_output = homes[0];
    const Word object = object_status ? object_output : 0u;
    *reinterpret_cast<volatile Word*>(slot) = object;
    if (object == 0) return;
    const Word length = layout_text_length_005fa9d0(reinterpret_cast<const std::uint16_t*>(text));
    const Word text_status = static_cast<Word>(mem_allocate_005cfce4(
        reinterpret_cast<void**>(const_cast<Word*>(homes)), length * 2u + 2u));
    const Word text_output = homes[0];
    const Word copied = text_status ? text_output : 0u;
    *reinterpret_cast<volatile Word*>(object) = copied;
    if (copied) copy_layout_text_005fa9f0(reinterpret_cast<std::uint16_t*>(copied), reinterpret_cast<const std::uint16_t*>(text));
    const Word style = homes[2];
    *reinterpret_cast<volatile Word*>(object + 4u) =
        static_cast<std::int32_t>(style) >= 0 && static_cast<std::int32_t>(style) < 4 ? style : 4u;
}
void** __fastcall find_column_node_00609510(void* tree, void*, void** output, const std::int32_t* key) {
    auto* node = field<void*>(tree, 0x0C);
    void* candidate = nullptr;
    if (node) {
        const auto wanted = *static_cast<const volatile std::int32_t*>(key);
        do {
            if (field<std::int32_t>(node, 0x10) < wanted) node = field<void*>(node, 0x0C);
            else {
                candidate = node;
                node = field<void*>(node, 0x08);
            }
        } while (node);
        if (candidate && field<std::int32_t>(candidate, 0x10) <= wanted) {
            *static_cast<void* volatile*>(output) = candidate;
            return output;
        }
    }
    *static_cast<void* volatile*>(output) = static_cast<std::uint8_t*>(tree) + 4;
    return output;
}
}

// === src/menus/layout_column_tables.cpp ===
namespace nr2003::menus {
// Main [006086E0, 006087BC). Initialize column control, observer buffer, and column child.
void* __fastcall initialize_layout_control_006086e0(void* control, void*, LayoutCursor* cursor) {
    initialize_multiline_base_cursor_005fdbb0(control, nullptr, cursor);
    auto* const base = static_cast<std::uint8_t*>(control);
    *reinterpret_cast<void* volatile*>(base + 0x1B6u) = base + 0x12u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1DBu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1DFu) = 4u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1E3u) = 4u;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(base + 0x1E7u), 0x10u)) {
        *reinterpret_cast<void* volatile*>(base + 0x1E7u) = nullptr;
    }

    const void* const record =
        *reinterpret_cast<const void* const volatile*>(reinterpret_cast<const std::uint8_t*>(cursor) + 4u);
    *reinterpret_cast<const void* volatile*>(base) = layout_column_control_table_006f9988;

    void* child_mem = nullptr;
    void* child = nullptr;
    if (mem_allocate_005cfce4(&child_mem, 0xABu) && child_mem != nullptr) {
        child = initialize_layout_column_child_00607580(child_mem, nullptr, record);
    }
    auto* const link = *reinterpret_cast<void* volatile* const volatile*>(base + 0x1B6u);
    *link = child;

    const auto mode =
        *reinterpret_cast<const volatile std::uint32_t*>(static_cast<const std::uint8_t*>(record) + 0x445u);
    set_column_control_mode_00608c80(control, nullptr, mode);

    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1B2u) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1C3u) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1C7u) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1BBu) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1BFu) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1CFu) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1D3u) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile std::uint8_t*>(base + 0x1BAu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1CBu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1D7u) = 9u;
    return control;
}

// Main [006F9920, 006F9988), 26 words. Installed by 00607580 and 00607840.
void* const layout_column_child_table_006f9920[26] = {
    /*00*/ reinterpret_cast<void*>(view_resource_ready_005fc800),
    /*04*/ reinterpret_cast<void*>(destroy_layout_column_child_00609280),
    /*08*/ reinterpret_cast<void*>(invalidate_view_resource_006150b0),
    /*0C*/ reinterpret_cast<void*>(set_view_resource_order_006151b0),
    /*10*/ reinterpret_cast<void*>(view_resource_order_005fc7d0),
    /*14*/ reinterpret_cast<void*>(hide_view_resource_006151e0),
    /*18*/ reinterpret_cast<void*>(show_view_resource_00615200),
    /*1C*/ reinterpret_cast<void*>(move_view_resource_006150d0),
    /*20*/ reinterpret_cast<void*>(view_resource_notify_005fc7e0),
    /*24*/ reinterpret_cast<void*>(resize_view_resource_00615140),
    /*28*/ reinterpret_cast<void*>(column_child_live_00609270),
    /*2C*/ reinterpret_cast<void*>(view_resource_entry_11_005fc820),
    /*30*/ reinterpret_cast<void*>(view_resource_entry_12_005fc810),
    /*34*/ reinterpret_cast<void*>(view_resource_entry_13_005fc830),
    /*38*/ reinterpret_cast<void*>(view_resource_entry_14_005fc850),
    /*3C*/ reinterpret_cast<void*>(view_resource_entry_15_005fc840),
    /*40*/ reinterpret_cast<void*>(view_resource_entry_16_005fc860),
    /*44*/ reinterpret_cast<void*>(view_resource_entry_17_005fc870),
    /*48*/ reinterpret_cast<void*>(view_resource_entry_18_005fc880),
    /*4C*/ reinterpret_cast<void*>(view_resource_entry_19_005fc890),
    /*50*/ reinterpret_cast<void*>(view_resource_entry_20_005fc8a0),
    /*54*/ reinterpret_cast<void*>(draw_layout_column_child_00608110),
    /*58*/ reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    /*5C*/ reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    /*60*/ reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    /*64*/ reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};
NR_ASSERT_LAYOUT_32((sizeof(layout_column_child_table_006f9920) == 0x68), "");

// Main [006F9988, 006F9A30), 42 words. Installed by 006086E0 and 006087C0.
void* const layout_column_control_table_006f9988[42] = {
    /*00*/ reinterpret_cast<void*>(layout_control_ready_005fdab0),
    /*04*/ reinterpret_cast<void*>(destroy_layout_column_control_00609350),
    /*08*/ reinterpret_cast<void*>(dispatch_column_control_event_00608a60),
    /*0C*/ reinterpret_cast<void*>(update_column_hover_00608980),
    /*10*/ reinterpret_cast<void*>(clear_column_hover_00608a10),
    /*14*/ reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    /*18*/ reinterpret_cast<void*>(release_layout_focus_00609ce0),
    /*1C*/ reinterpret_cast<void*>(layout_control_false_005fd980),
    /*20*/ reinterpret_cast<void*>(layout_control_false_005fd990),
    /*24*/ reinterpret_cast<void*>(bind_column_control_event_view_00608e30),
    /*28*/ reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    /*2C*/ reinterpret_cast<void*>(forward_multiline_selection_005fdac0),
    /*30*/ reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    /*34*/ reinterpret_cast<void*>(read_multiline_selection_005fdad0),
    /*38*/ reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    /*3C*/ reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    /*40*/ reinterpret_cast<void*>(layout_selection_005fd9d0),
    /*44*/ reinterpret_cast<void*>(enable_multiline_control_005fd9e0),
    /*48*/ reinterpret_cast<void*>(column_control_disable_hook_00608970),
    /*4C*/ reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    /*50*/ reinterpret_cast<void*>(set_layout_control_state_00609e40),
    /*54*/ reinterpret_cast<void*>(multiline_state_005fda00),
    /*58*/ reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    /*5C*/ reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    /*60*/ reinterpret_cast<void*>(multiline_focus_event_005fda30),
    /*64*/ reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    /*68*/ reinterpret_cast<void*>(layout_child_bounds_00609f30),
    /*6C*/ reinterpret_cast<void*>(offset_multiline_control_005fda40),
    /*70*/ reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    /*74*/ reinterpret_cast<void*>(set_column_control_first_row_006088e0),
    /*78*/ reinterpret_cast<void*>(step_column_control_first_row_00608910),
    /*7C*/ reinterpret_cast<void*>(column_control_range_hook_00608920),
    /*80*/ reinterpret_cast<void*>(column_control_first_row_00608930),
    /*84*/ reinterpret_cast<void*>(column_control_scroll_range_00608940),
    /*88*/ reinterpret_cast<void*>(fix_multiline_selection_005fdaf0),
    /*8C*/ reinterpret_cast<void*>(reject_column_control_query_00608830),
    /*90*/ reinterpret_cast<void*>(page_column_control_backward_006092f0),
    /*94*/ reinterpret_cast<void*>(page_column_control_forward_00609310),
    /*98*/ reinterpret_cast<void*>(select_and_reveal_column_control_00609330),
    /*9C*/ reinterpret_cast<void*>(column_control_selection_00608b70),
    /*A0*/ reinterpret_cast<void*>(append_column_control_observer_006090e0),
    /*A4*/ reinterpret_cast<void*>(remove_column_control_observer_006091c0),
};
NR_ASSERT_LAYOUT_32((sizeof(layout_column_control_table_006f9988) == 0xA8), "");
} // namespace nr2003::menus

// === src/menus/layout_column_lifetime.cpp ===
namespace nr2003::menus {
using core::register_exit_006c4f40;

// Main 00609860..00609860. RET-only callback registered by the column
// allocator, distinct from the resource and BFF callbacks.
void __cdecl cleanup_column_node_allocator_00609860() {}

// Main 00609830..00609858. Set bit zero before registration. The allocator
// receiver is pool+18h; the shared guard is pool+19h.
void* __cdecl column_node_allocator_00609830() {
    volatile auto& guard = layout_column_pool_state_00fae7a0[0x19u];
    if ((guard & 1u) == 0u) {
        guard = static_cast<std::uint8_t>(guard | 1u);
        register_exit_006c4f40(cleanup_column_node_allocator_00609860);
    }
    return layout_column_pool_state_00fae7a0;
}

// Main 006092B0..006092C4. Two dword reads and stores in stock order, including
// on overlap.
void* __fastcall copy_column_row_record_006092b0(void* dst, void*, const void* src) {
    auto* const d = static_cast<volatile std::uint32_t*>(dst);
    const auto* const s = static_cast<const volatile std::uint32_t*>(src);
    d[0] = s[0];
    d[1] = s[1];
    return dst;
}

// Main 00609560..00609793. Red-black tree insertion for {signed key, payload};
// equal keys go right. Publishes count, output node, then root color.
void** __fastcall insert_column_node_00609560(void* tree, void*, void** output, const void* entry) {
    auto* const pool = static_cast<std::uint8_t*>(column_node_allocator_00609830());
    auto* const allocator = reinterpret_cast<ResourceNodeAllocator*>(pool + 0x18u);
    auto* const node = static_cast<ResourceNodeBase*>(
        allocator->allocate_0045baa0(0x18u, 1, node_allocation_name_0073473c));
    auto* const tree_bytes = static_cast<std::uint8_t*>(tree);
    auto* const sentinel = reinterpret_cast<ResourceNodeBase*>(tree_bytes + 4u);
    if (!node) {
        *output = sentinel;
        return output;
    }

    initialize_node_base_0045b1f0(node);
    const auto* const kv = static_cast<const volatile std::uint32_t*>(entry);
    const auto key = static_cast<std::int32_t>(kv[0]);
    *reinterpret_cast<volatile std::int32_t*>(reinterpret_cast<std::uint8_t*>(node) + 0x10u) = key;
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uint8_t*>(node) + 0x14u) = kv[1];

    ResourceNodeBase* parent = sentinel;
    bool go_left = true;
    ResourceNodeBase* cur = sentinel->left;
    while (cur != nullptr) {
        const auto cur_key = *reinterpret_cast<const volatile std::int32_t*>(
            reinterpret_cast<std::uint8_t*>(cur) + 0x10u);
        parent = cur;
        if (key < cur_key) {
            cur = cur->left;
            go_left = true;
        } else {
            cur = cur->right;
            go_left = false;
        }
    }

    node->parent = parent;
    if (go_left) {
        parent->left = node;
    } else {
        parent->right = node;
    }
    node->color = 1u;

    ResourceNodeBase* x = node;
    while (x->parent != sentinel && x->parent->color == 1u) {
        ResourceNodeBase* const p = x->parent;
        ResourceNodeBase* const gp = p->parent;
        if (p == gp->left) {
            ResourceNodeBase* const uncle = gp->right;
            if (uncle != nullptr && uncle->color == 1u) {
                p->color = 0u;
                uncle->color = 0u;
                gp->color = 1u;
                x = gp;
            } else {
                if (x == p->right) {
                    x = p;
                    ResourceNodeBase* const y = x->right;
                    x->right = y->left;
                    if (y->left != nullptr) y->left->parent = x;
                    y->parent = x->parent;
                    if (x == x->parent->left) {
                        x->parent->left = y;
                    } else {
                        x->parent->right = y;
                    }
                    y->left = x;
                    x->parent = y;
                }
                x->parent->color = 0u;
                ResourceNodeBase* const g = x->parent->parent;
                g->color = 1u;
                ResourceNodeBase* const y = g->left;
                g->left = y->right;
                if (y->right != nullptr) y->right->parent = g;
                y->parent = g->parent;
                if (g == g->parent->left) {
                    g->parent->left = y;
                } else {
                    g->parent->right = y;
                }
                y->right = g;
                g->parent = y;
            }
        } else {
            ResourceNodeBase* const uncle = gp->left;
            if (uncle != nullptr && uncle->color == 1u) {
                p->color = 0u;
                uncle->color = 0u;
                gp->color = 1u;
                x = gp;
            } else {
                if (x == p->left) {
                    x = p;
                    ResourceNodeBase* const y = x->left;
                    x->left = y->right;
                    if (y->right != nullptr) y->right->parent = x;
                    y->parent = x->parent;
                    if (x == x->parent->left) {
                        x->parent->left = y;
                    } else {
                        x->parent->right = y;
                    }
                    y->right = x;
                    x->parent = y;
                }
                x->parent->color = 0u;
                ResourceNodeBase* const g = x->parent->parent;
                g->color = 1u;
                ResourceNodeBase* const y = g->right;
                g->right = y->left;
                if (y->left != nullptr) y->left->parent = g;
                y->parent = g->parent;
                if (g == g->parent->left) {
                    g->parent->left = y;
                } else {
                    g->parent->right = y;
                }
                y->left = g;
                g->parent = y;
            }
        }
    }

    auto* const count = reinterpret_cast<volatile std::uint32_t*>(tree_bytes);
    *count = *count + 1u;
    *output = node;
    sentinel->left->color = 0u;
    return output;
}

// Main 00607E60..00607F85. The tree key is the pre-insertion count, not the
// caller's signed definition value. Returns 1 even if row-vector growth fails.
std::uint32_t __fastcall insert_column_definition_00607e60(
    void* child, void*, std::int32_t width, std::int32_t x_offset, std::int32_t align) {
    void* def_mem = nullptr;
    if (!mem_allocate_005cfce4(&def_mem, 0x1Cu) || def_mem == nullptr) {
        return 0u;
    }

    auto* const def = static_cast<std::uint8_t*>(def_mem);
    *reinterpret_cast<volatile std::uint32_t*>(def + 0x0Cu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(def + 0x10u) = 4u;
    *reinterpret_cast<volatile std::uint32_t*>(def + 0x14u) = 4u;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(def + 0x18u), 0x10u)) {
        *reinterpret_cast<void* volatile*>(def + 0x18u) = nullptr;
    }

    *reinterpret_cast<volatile std::int32_t*>(def + 0x00u) = width;
    *reinterpret_cast<volatile std::int32_t*>(def + 0x04u) = x_offset;
    *reinterpret_cast<volatile std::int32_t*>(def + 0x08u) = align;

    auto* const base = static_cast<std::uint8_t*>(child);
    const std::uint32_t entry[2] = {
        *reinterpret_cast<const volatile std::uint32_t*>(base + 0x47u),
        nr::platform::ptr_to_u32(def),
    };
    void* node_out = nullptr;
    insert_column_node_00609560(base + 0x47u, nullptr, &node_out, entry);

    const auto row_count = *reinterpret_cast<const volatile std::int32_t*>(base + 0x6Bu);
    const auto row_capacity = *reinterpret_cast<const volatile std::int32_t*>(base + 0x6Fu);
    if (row_count >= row_capacity) {
        const auto growth = *reinterpret_cast<const volatile std::int32_t*>(base + 0x73u);
        const auto next_capacity = growth + row_capacity;
        void* new_rows = nullptr;
        if (!mem_allocate_005cfce4(&new_rows, static_cast<std::uint32_t>(next_capacity) * 8u)) {
            return 1u;
        }
        *reinterpret_cast<volatile std::int32_t*>(base + 0x6Fu) = next_capacity;
        for (std::int32_t i = 0; i < row_count; ++i) {
            auto* const dst = static_cast<std::uint8_t*>(new_rows) + i * 8;
            if (dst != nullptr) {
                const auto* const src =
                    *reinterpret_cast<const std::uint8_t* const volatile*>(base + 0x77u) + i * 8;
                copy_column_row_record_006092b0(dst, nullptr, src);
            }
        }
        auto* const old_rows = *reinterpret_cast<void* const volatile*>(base + 0x77u);
        if (old_rows != nullptr) {
            mem_free_005cfccc(old_rows);
        }
        *reinterpret_cast<void* volatile*>(base + 0x77u) = new_rows;
    }

    auto* const rows = *reinterpret_cast<std::uint8_t* const volatile*>(base + 0x77u);
    auto* const slot = rows + row_count * 8;
    if (slot != nullptr) {
        *reinterpret_cast<volatile std::uint32_t*>(slot) = 0xFFFFFFFFu;
        *reinterpret_cast<volatile std::uint32_t*>(slot + 4u) = 0u;
    }
    *reinterpret_cast<volatile std::int32_t*>(base + 0x6Bu) = row_count + 1;
    return 1u;
}

// Main 006088D0..006088DC. Forward to the linked column child.
std::uint32_t __fastcall insert_column_control_definition_006088d0(
    void* control, void*, std::int32_t width, std::int32_t x_offset, std::int32_t align) {
    auto* const slot = *reinterpret_cast<void* const volatile*>(static_cast<std::uint8_t*>(control) + 0x1B6u);
    auto* const child = *static_cast<void* const volatile*>(slot);
    return insert_column_definition_00607e60(child, nullptr, width, x_offset, align);
}

// Main 00607580..0060771F. The signed triplets start at record+32Fh, stride
// five, with first key zero meaning absent; -1 terminates and the limit is 51.
// Font failure bypasses the definitions and text-reference writes.
void* __fastcall initialize_layout_column_child_00607580(void* child, void*, const void* record) {
    auto* const base = static_cast<std::uint8_t*>(child);
    const auto* const rec = static_cast<const std::uint8_t*>(record);
    initialize_view_resource_base_00614fd0(
        child,
        nullptr,
        *reinterpret_cast<const volatile std::uint32_t*>(rec + 0x104u),
        *reinterpret_cast<const volatile std::uint32_t*>(rec + 0x108u),
        *reinterpret_cast<const volatile std::uint32_t*>(rec + 0x10Cu),
        *reinterpret_cast<const volatile std::uint32_t*>(rec + 0x110u),
        0u,
        0u);

    *reinterpret_cast<volatile std::uint32_t*>(base + 0x47u) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x4Bu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x4Fu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x53u) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x57u) = 0u;
    *reinterpret_cast<void* volatile*>(base + 0x4Fu) = base + 0x4Bu;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x5Bu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x5Fu) = 4u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x63u) = 4u;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(base + 0x67u), 0x20u)) {
        *reinterpret_cast<void* volatile*>(base + 0x67u) = nullptr;
    }

    *reinterpret_cast<volatile std::uint32_t*>(base + 0x6Bu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x6Fu) = 4u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x73u) = 4u;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(base + 0x77u), 0x20u)) {
        *reinterpret_cast<void* volatile*>(base + 0x77u) = nullptr;
    }

    *reinterpret_cast<const void* volatile*>(base) = layout_column_child_table_006f9920;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x7Bu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x7Fu) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x97u) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x83u) = 0u;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x8Fu) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x93u) = 0xFFFFFFFFu;

    void* const font = load_layout_font_00612040(
        resource_manager_00611db0(), nullptr, reinterpret_cast<const char*>(rec + 0x305u));
    *reinterpret_cast<void* volatile*>(base + 0x97u) = font;
    if (font == nullptr) return child;

    const auto* const font_bytes = static_cast<const std::uint8_t*>(font);
    const auto line_spacing = *reinterpret_cast<const volatile std::int32_t*>(rec + 0x43Du);
    const auto row_step =
        *reinterpret_cast<const volatile std::int32_t*>(font_bytes + 0x10u) +
        *reinterpret_cast<const volatile std::int32_t*>(font_bytes + 0x0Cu) +
        line_spacing + 1;
    const auto avail_height = *reinterpret_cast<const volatile std::int32_t*>(rec + 0x110u) - 3;
    const auto calc_visible = avail_height / row_step;
    const auto requested_visible = *reinterpret_cast<const volatile std::int32_t*>(rec + 0x439u);
    *reinterpret_cast<volatile std::int32_t*>(base + 0x87u) = row_step;

    if (requested_visible != 0 && requested_visible < calc_visible) {
        *reinterpret_cast<volatile std::int32_t*>(base + 0x83u) = requested_visible;
        const auto new_height =
            requested_visible * row_step -
            *reinterpret_cast<const volatile std::int32_t*>(rec + 0x43Du) + 3;
        const auto new_width =
            *reinterpret_cast<const volatile std::int32_t*>(base + 0x10u) -
            *reinterpret_cast<const volatile std::int32_t*>(base + 0x08u) + 1;
        resize_view_resource_00615140(
            child, nullptr, static_cast<std::uint32_t>(new_width), static_cast<std::uint32_t>(new_height));
    } else {
        *reinterpret_cast<volatile std::int32_t*>(base + 0x83u) = calc_visible;
    }

    const auto* def_ptr = rec + 0x32Fu;
    if (*reinterpret_cast<const volatile std::int16_t*>(def_ptr) != 0) {
        for (std::int32_t i = 0; i < 0x33; ++i, def_ptr += 5) {
            const auto w = *reinterpret_cast<const volatile std::int16_t*>(def_ptr);
            if (w == -1) break;
            const auto align = *reinterpret_cast<const volatile std::int8_t*>(def_ptr + 2);
            const auto x_off = *reinterpret_cast<const volatile std::int16_t*>(def_ptr + 3);
            insert_column_definition_00607e60(child, nullptr, w, x_off, align);
        }
    }

    *reinterpret_cast<const void* volatile*>(base + 0x9Bu) = rec + 0x1CCu;
    *reinterpret_cast<const void* volatile*>(base + 0x9Fu) = rec + 0x1EDu;
    *reinterpret_cast<const void* volatile*>(base + 0xA3u) = rec + 0x20Eu;
    *reinterpret_cast<const void* volatile*>(base + 0xA7u) = rec + 0x22Fu;
    return child;
}

// Main 006093A0..006093D2. Shift the pointer vector and decrement its captured count.
void __fastcall remove_column_pointer_slot_006093a0(void* vector, void*, void** slot) {
    auto* const vec = static_cast<std::uint8_t*>(vector);
    const auto count = *reinterpret_cast<const volatile std::uint32_t*>(vec);
    if (count == 0u) return;
    auto* const begin = *reinterpret_cast<void* volatile* const volatile*>(vec + 0x0Cu);
    auto* const end = begin + count;
    auto* dst = reinterpret_cast<void* volatile*>(slot);
    for (auto* src = dst + 1; src != end; ++src, ++dst) {
        *dst = *src;
    }
    *reinterpret_cast<volatile std::uint32_t*>(vec) = count - 1u;
}

// Main 006094C0..006094C2. Element destruction is trivial; caller owns releasing the vector.
void __fastcall dispose_column_pointer_slots_006094c0(void*, void*, void**, std::uint32_t) {}

// Main 006097A0..0060982A. Postorder subtree disposal.
void __fastcall clear_column_tree_branch_006097a0(void* tree, void*, ResourceNodeBase* node) {
    if (node == nullptr) return;
    if (node->left != nullptr) {
        clear_column_tree_branch_006097a0(tree, nullptr, node->left);
    }
    ResourceNodeBase* const right = node->right;
    node->left = nullptr;
    if (right != nullptr) {
        clear_column_tree_branch_006097a0(tree, nullptr, right);
    }
    node->right = nullptr;
    volatile auto& guard = layout_column_pool_state_00fae7a0[0x19u];
    if ((guard & 1u) == 0u) {
        guard = static_cast<std::uint8_t>(guard | 1u);
        register_exit_006c4f40(cleanup_column_node_allocator_00609860);
        if ((guard & 1u) == 0u) {
            guard = static_cast<std::uint8_t>(guard | 1u);
            register_exit_006c4f40(cleanup_column_node_allocator_00609860);
        }
    }
    mem_free_005cfccc(node);
    auto* const count = static_cast<volatile std::uint32_t*>(tree);
    *count = *count - 1u;
}

// Main 00607720..00607833. Clear the definition payload and its cells before
// unlinking the node, then invalidate the child.
std::uint32_t __fastcall clear_column_definitions_00607720(void* child, void*) {
    auto* const base = static_cast<std::uint8_t*>(child);
    while (*reinterpret_cast<const volatile std::int32_t*>(base + 0x47u) > 0) {
        auto* const root = *reinterpret_cast<ResourceNodeBase* const volatile*>(base + 0x53u);
        ResourceNodeBase* const node =
            root ? bff_minimum_0045b2b0(root) : reinterpret_cast<ResourceNodeBase*>(base + 0x4Bu);
        auto* const payload = *reinterpret_cast<std::uint8_t* const volatile*>(
            reinterpret_cast<std::uint8_t*>(node) + 0x14u);
        if (payload != nullptr) {
            auto* const vec = payload + 0x0Cu;
            while (*reinterpret_cast<const volatile std::int32_t*>(vec) > 0) {
                auto* const live_payload = *reinterpret_cast<std::uint8_t* const volatile*>(
                    reinterpret_cast<std::uint8_t*>(node) + 0x14u);
                auto* const front_slot = *reinterpret_cast<void** const volatile*>(live_payload + 0x18u);
                auto* const cell = *static_cast<void* const volatile*>(front_slot);
                if (cell != nullptr) {
                    auto* const text = *static_cast<void* const volatile*>(cell);
                    if (text != nullptr) mem_free_005cfccc(text);
                    mem_free_005cfccc(cell);
                }
                remove_column_pointer_slot_006093a0(vec, nullptr, front_slot);
            }
            auto* const cells = *reinterpret_cast<void** const volatile*>(vec + 0x0Cu);
            if (cells != nullptr) {
                const auto count = *reinterpret_cast<const volatile std::uint32_t*>(vec);
                dispose_column_pointer_slots_006094c0(vec, nullptr, cells, count);
                mem_free_005cfccc(*reinterpret_cast<void* const volatile*>(vec + 0x0Cu));
                *reinterpret_cast<void* volatile*>(vec + 0x0Cu) = nullptr;
                *reinterpret_cast<volatile std::uint32_t*>(vec) = 0u;
                *reinterpret_cast<volatile std::uint32_t*>(vec + 4u) = 0u;
            }
            mem_free_005cfccc(*reinterpret_cast<void* const volatile*>(
                reinterpret_cast<std::uint8_t*>(node) + 0x14u));
        }

        if (*reinterpret_cast<const volatile std::uint32_t*>(base + 0x47u) == 0u) break;
        bff_successor_0045b280(node);
        auto* const count = reinterpret_cast<volatile std::uint32_t*>(base + 0x47u);
        *count = *count - 1u;
        reinterpret_cast<ResourceNodeBase*>(base + 0x4Bu)->remove_10012af0(node);
        node->left = nullptr;
        node->right = nullptr;
        node->parent = nullptr;
        column_node_allocator_00609830();
        volatile auto& guard = layout_column_pool_state_00fae7a0[0x19u];
        if ((guard & 1u) == 0u) {
            guard = static_cast<std::uint8_t>(guard | 1u);
            register_exit_006c4f40(cleanup_column_node_allocator_00609860);
        }
        mem_free_005cfccc(node);
    }

    auto* const table = *reinterpret_cast<void* const volatile* const volatile*>(base);
    using Invalidate = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Invalidate>(table[2])(child);
}

// Main 00607840..006078F6. Restore the child table, release its font and
// vectors, and clear residual tree nodes through the same allocator state.
void __fastcall dispose_layout_column_child_00607840(void* child, void*) {
    auto* const base = static_cast<std::uint8_t*>(child);
    auto* const font = *reinterpret_cast<void* const volatile*>(base + 0x97u);
    *reinterpret_cast<const void* volatile*>(base) = layout_column_child_table_006f9920;
    if (font != nullptr) {
        resource_manager_00611db0()->release_00612950(font);
    }
    clear_column_definitions_00607720(child, nullptr);

    auto* const col_styles = *reinterpret_cast<void* const volatile*>(base + 0x77u);
    if (col_styles != nullptr) {
        mem_free_005cfccc(col_styles);
        *reinterpret_cast<void* volatile*>(base + 0x77u) = nullptr;
        *reinterpret_cast<volatile std::uint32_t*>(base + 0x6Bu) = 0u;
        *reinterpret_cast<volatile std::uint32_t*>(base + 0x6Fu) = 0u;
    }

    auto* const row_styles = *reinterpret_cast<void* const volatile*>(base + 0x67u);
    if (row_styles != nullptr) {
        mem_free_005cfccc(row_styles);
        *reinterpret_cast<void* volatile*>(base + 0x67u) = nullptr;
        *reinterpret_cast<volatile std::uint32_t*>(base + 0x5Bu) = 0u;
        *reinterpret_cast<volatile std::uint32_t*>(base + 0x5Fu) = 0u;
    }

    auto* const tree = base + 0x47u;
    auto* const root = *reinterpret_cast<ResourceNodeBase* const volatile*>(base + 0x53u);
    if (root != nullptr) {
        if (root->left != nullptr) {
            clear_column_tree_branch_006097a0(tree, nullptr, root->left);
        }
        ResourceNodeBase* const right = root->right;
        root->left = nullptr;
        if (right != nullptr) {
            clear_column_tree_branch_006097a0(tree, nullptr, right);
        }
        root->right = nullptr;
        column_node_allocator_00609830();
        column_node_allocator_00609830();
        mem_free_005cfccc(root);
        auto* const count = reinterpret_cast<volatile std::uint32_t*>(tree);
        *count = *count - 1u;
        *reinterpret_cast<void* volatile*>(tree + 0x0Cu) = nullptr;
    }

    *reinterpret_cast<void* volatile*>(tree + 0x0Cu) = nullptr;
    *reinterpret_cast<volatile std::uint32_t*>(tree) = 0u;
    dispose_view_resource_base_00615080(child, nullptr);
}

// Main 00609280..006092A1. Scalar deleting wrapper for table slot +4.
void* __fastcall destroy_layout_column_child_00609280(void* child, void*, std::uint32_t flags) {
    dispose_layout_column_child_00607840(child, nullptr);
    if ((flags & 1u) != 0u && child != nullptr) {
        mem_free_005cfccc(child);
    }
    return child;
}

// Main 00609080..00609091. Skip null child, otherwise clear column definitions.
std::uint32_t __fastcall clear_column_control_child_00609080(void* control, void*) {
    auto* const slot = *reinterpret_cast<void* const volatile*>(static_cast<std::uint8_t*>(control) + 0x1B6u);
    auto* const child = *static_cast<void* const volatile*>(slot);
    if (!child) return nr::platform::ptr_to_u32(slot);
    return clear_column_definitions_00607720(child, nullptr);
}

} // namespace nr2003::menus
