#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "layout_column_internal.h"

#include "layout_bitmap_observer.h"
#include "layout_column_hover.h"
#include "layout_column_row_selection.h"
#include "layout_column_selection.h"
#include "layout_multiline_events.h"
#include "layout_slider.h"
#include "view_object_initialize.h"
#include "view_tables.h"
#include "network/communication.h"

namespace nr2003::menus {

namespace {
using Word = std::uint32_t;
using Signed = std::int32_t;
NR_ASSERT_LAYOUT_32((sizeof(void*) == sizeof(Word)), "");

Word address(const void* p) { return nr::platform::ptr_to_u32(p); }
void* pointer(Word p) { return reinterpret_cast<void*>(p); }
volatile Word& word(Word p) { return *reinterpret_cast<volatile Word*>(p); }
volatile std::uint8_t& byte(Word p) { return *reinterpret_cast<volatile std::uint8_t*>(p); }
Signed signed_word(Word value) { return static_cast<Signed>(value); }
void* linked_column(Word self) { return pointer(word(word(self + 0x1B6u))); }

using ViewNotify = Word (__fastcall*)(void*, void*, void*, Word, Word);
using Observe = Word (__thiscall*)(void*);
}  // namespace

// Main 006087C0..0060881C. Restore this table before entering the child
// deleting destructor. Clear the cached cell, not a reloaded link; the base
// disposer owns the tail and sees the original receiver.
void __fastcall dispose_layout_column_control_006087c0(void* control, void*) {
    const Word self = address(control);
    const Word slot = word(self + 0x1B6u);
    word(self) = address(layout_column_control_table_006f9988);
    const Word child = word(slot);
    if (child != 0u) {
        using Delete = void (__thiscall*)(void*, Word);
        reinterpret_cast<Delete>(word(word(child) + 4u))(pointer(child), 1u);
        word(slot) = 0u;
    }
    const Word observers = word(self + 0x1E7u);
    if (observers != 0u) {
        mem_free_005cfccc(pointer(observers));
        word(self + 0x1E7u) = 0u;
        word(self + 0x1DBu) = 0u;
        word(self + 0x1DFu) = 0u;
    }
    dispose_multiline_base_005fdbe0(control, nullptr);
}

// Outer +04h; Main 00609350..00609371. The flag is read AFTER disposal.
void* __fastcall destroy_layout_column_control_00609350(void* control, void*, Word flags) {
    dispose_layout_column_control_006087c0(control, nullptr);
    if ((flags & 1u) != 0u && control != nullptr) {
        mem_free_005cfccc(control);
    }
    return control;
}

// Main 00608C80..00608C98. Constructor passes record+445h; returns child or null.
void* __fastcall set_column_control_mode_00608c80(void* control, void*, Word mode) {
    void* const child = linked_column(address(control));
    if (child != nullptr) {
        word(address(child) + 0x8Bu) = mode;
    }
    return child;
}

// Outer +24h; Main 00608E30..00608E47. Binding precedes view registration.
Word __fastcall bind_column_control_event_view_00608e30(void* control, void*, Word view) {
    bind_layout_event_view_00609d10(control, nullptr, view);
    return register_layout_allocation_00609e60(control, nullptr);
}

// Outer +48h/+7Ch/+8Ch and Child +28h; Main 00608970, 00608920, 00608830, 00609270.
void __fastcall column_control_disable_hook_00608970(void*, void*) {}
void __fastcall column_control_range_hook_00608920(void*, void*, Word, Word) {}
bool __fastcall reject_column_control_query_00608830(void*, void*, Word) { return false; }
bool __fastcall column_child_live_00609270(void*, void*) { return true; }

// Main 00607900..00607911. Advance the first row by delta and clamp via set_column_first_row_00607920.
Word __fastcall step_column_first_row_00607900(void* column, void*, Signed delta) {
    const Signed first = signed_word(word(address(column) + 0x7Bu));
    return set_column_first_row_00607920(column, nullptr, first + delta);
}

// Outer +78h; Main 00608910..0060891C. Forward directly to the linked column child.
Word __fastcall step_column_control_first_row_00608910(void* control, void*, Signed delta) {
    return step_column_first_row_00607900(linked_column(address(control)), nullptr, delta);
}

// Outer +90h/+94h; Main 006092F0..0060932F. Capture the vptr before the visible-count query.
Word __fastcall page_column_control_backward_006092f0(void* control, void*) {
    const Word table = word(address(control));
    const Signed visible = column_control_visible_count_006090c0(control, nullptr);
    using Step = Word (__thiscall*)(void*, Signed);
    return reinterpret_cast<Step>(word(table + 0x78u))(control, -visible);
}
Word __fastcall page_column_control_forward_00609310(void* control, void*) {
    const Word table = word(address(control));
    const Signed visible = column_control_visible_count_006090c0(control, nullptr);
    using Step = Word (__thiscall*)(void*, Signed);
    return reinterpret_cast<Step>(word(table + 0x78u))(control, visible);
}

// Outer +98h; Main 00609330..00609349. Select (row, column) with reveal set.
Word __fastcall select_and_reveal_column_control_00609330(void* control, void*, Signed row, Signed column) {
    return set_column_control_selection_00608ba0(control, nullptr, row, column, 1u);
}

// Main 00609380..00609395; both parent notifications carry this row value.
static Word __fastcall column_event_selection_00609380(void* control, void*) {
    return column_selection_enabled_00608c60(control, nullptr) != 0
        ? word(address(control) + 0x1C3u) : 0xFFFFFFFFu;
}

// Main 00608CF0..00608D38. The parent is re-read after retrieving the selection;
// capture the observer span only after the parent callback has returned.
static void __fastcall notify_column_activation_00608cf0(void* control, void*) {
    const Word self = address(control);
    if (word(self + 0x0Au) != 0) {
        const Word row = column_event_selection_00609380(control, nullptr);
        const Word parent = word(self + 0x0Au);
        const auto notify = reinterpret_cast<ViewNotify>(word(word(parent) + 0x40u));
        notify(pointer(parent), control, control, 0x0AAA4000u, row);
    }
    const Word begin = word(self + 0x1E7u);
    const Word end = begin + 4u * word(self + 0x1DBu);
    for (Word cursor = begin; cursor != end; cursor += 4u) {
        const Word observer = word(cursor);
        const auto notify = reinterpret_cast<Observe>(word(word(observer) + 4u));
        notify(pointer(observer));
    }
}

// Main 00608D40..00608D66. This notification captures the parent before
// fetching the row and deliberately does not iterate the observer span.
static void __fastcall notify_column_repeat_00608d40(void* control, void*) {
    const Word parent = word(address(control) + 0x0Au);
    if (parent != 0) {
        const Word row = column_event_selection_00609380(control, nullptr);
        const auto notify = reinterpret_cast<ViewNotify>(word(word(parent) + 0x40u));
        notify(pointer(parent), control, control, 0x0AAA4001u, row);
    }
}

// Main 00608D90..00608E2B. The step return's low byte survives selection calls;
// only a changed first row triggers the final scroll/range notification.
static void __fastcall tick_column_drag_scroll_00608d90(void* control, void*) {
    const Word self = address(control);
    if (byte(self + 0x1BAu) == 0) word(self + 0x1B2u) = 0;
    const Word direction = word(self + 0x1B2u);
    if (direction != 1 && direction != 2) return;

    void* const child = linked_column(self);
    const Word result = step_column_first_row_00607900(child, nullptr, direction == 1 ? -1 : 1);
    if (direction == 1) {
        const Word row = word(address(child) + 0x7Bu);
        const Word column = word(self + 0x1C7u);
        set_column_control_selection_00608ba0(control, nullptr, signed_word(row), signed_word(column), 1);
    } else {
        const Word visible = word(address(child) + 0x83u);
        if (signed_word(visible) < column_row_count_00607ac0(child, nullptr)) {
            const Word column = word(self + 0x1C7u);
            const Word first = word(address(child) + 0x7Bu);
            const Word row = first + word(address(child) + 0x83u) - 1u;
            set_column_control_selection_00608ba0(control, nullptr, signed_word(row), signed_word(column), 1);
        }
    }
    if ((result & 0xFFu) != 0) notify_column_row_scroll_00608ca0(control, nullptr);
}

// Outer +08h. The entry below lends the hit test the original event
// argument's stack home and the column home initialized with the receiver.
static __declspec(noinline) Word __fastcall dispatch_column_event_body(
    void* control, void*, Word* row_home, Word* column_home) {
    if (!column_selection_enabled_00608c60(control, nullptr)) return 0xF00Eu;

    const Word self = address(control);
    const auto* const row_result = static_cast<const volatile Word*>(row_home);
    const Word event = *row_result;
    const Word code = word(event);
    if (code != 0x0B0Cu) {
        if (code == 0x0B0Eu && byte(self + 9u) != 0)
            tick_column_drag_scroll_00608d90(control, nullptr);
        return 0xF00Eu;
    }

    if (byte(event + 0x10u) & 2u) byte(self + 0x1BAu) = 1;
    if (byte(self + 0x1BAu) == 0) return 0xF00Du;

    const Word y = word(event + 8u);
    const Word x = word(event + 4u);
    const Word hit = query_column_hit_selection_00608580(linked_column(self), pointer(x),
        signed_word(x), signed_word(y), row_home, column_home);
    if (hit & 0xFFu) {
        const Word sample = static_cast<Word>(network::background_count_005f7cb0());
        const Word elapsed = sample - word(self + 0x1CBu);
        const Word last_row = word(self + 0x1CFu);
        word(self + 0x1CBu) = sample;
        const Word row = *row_result;
        const Word col = *static_cast<const volatile Word*>(column_home);
        if (row == last_row && col == word(self + 0x1D3u) && elapsed < word(self + 0x1D7u)) {
            notify_column_repeat_00608d40(control, nullptr);
        } else {
            word(self + 0x1CFu) = row;
            word(self + 0x1D3u) = col;
            set_column_control_selection_00608ba0(control, pointer(col), signed_word(row), signed_word(col), 1);
            notify_column_row_scroll_00608ca0(control, nullptr);
            notify_column_activation_00608cf0(control, nullptr);
        }
    }
    byte(self + 0x1BAu) = 0;
    return 0xF00Du;
}

// Main 00608A60..00608B65.
Word __fastcall dispatch_column_control_event_00608a60(void* control, void*, const void* event) {
    Word row_home = address(event);
    Word column_home = address(control);
    return dispatch_column_event_body(control, nullptr, &row_home, &column_home);
}

// Outer +A0h; Main 006090E0..006091B1. Grow the observer array if needed and append observer.
Word __fastcall append_column_control_observer_006090e0(void* control, void*, void* observer) {
    const Word self = address(control);
    const Signed count = signed_word(word(self + 0x1DBu));
    const Signed capacity = signed_word(word(self + 0x1DFu));
    Word slot = 0u;
    bool grew_ok = true;
    if (count >= capacity) {
        const Signed growth = signed_word(word(self + 0x1E3u));
        const Signed next_capacity = growth + capacity;
        void* new_span = nullptr;
        if (!mem_allocate_005cfce4(&new_span, static_cast<Word>(next_capacity) * 4u)) {
            grew_ok = false;
            slot = word(self + 0x1E7u) + static_cast<Word>(count) * 4u;
        } else {
            word(self + 0x1DFu) = static_cast<Word>(next_capacity);
            for (Signed i = 0; i < count; ++i) {
                const Word dst = address(new_span) + static_cast<Word>(i) * 4u;
                if (dst != 0u) {
                    word(dst) = word(word(self + 0x1E7u) + static_cast<Word>(i) * 4u);
                }
            }
            const Word old_span = word(self + 0x1E7u);
            if (old_span != 0u) {
                mem_free_005cfccc(pointer(old_span));
            }
            word(self + 0x1E7u) = address(new_span);
        }
    }
    if (grew_ok) {
        const Word span = word(self + 0x1E7u);
        const Word dst = span + static_cast<Word>(count) * 4u;
        if (dst != 0u) {
            word(dst) = address(observer);
        }
        const Word next_count = static_cast<Word>(count) + 1u;
        word(self + 0x1DBu) = next_count;
        slot = span + next_count * 4u - 4u;
    }
    const Word end = word(self + 0x1E7u) + word(self + 0x1DBu) * 4u;
    return (slot & 0xFFFFFF00u) | (slot != end ? 1u : 0u);
}

// Outer +A4h; Main 006091C0..00609236. Remove the first match and leave the old tail untouched.
Word __fastcall remove_column_control_observer_006091c0(void* control, void*, void* observer) {
    const Word self = address(control);
    const Signed count = signed_word(word(self + 0x1DBu));
    Word cursor = 0u;
    bool found = false;
    if (count > 0) {
        const Word base = word(self + 0x1E7u);
        for (Signed i = 0; i < count; ++i) {
            if (word(base + static_cast<Word>(i) * 4u) == address(observer)) {
                cursor = base + static_cast<Word>(i) * 4u;
                found = true;
                break;
            }
        }
    }
    if (!found) {
        cursor = word(self + 0x1E7u) + static_cast<Word>(count) * 4u;
    }
    const Word live_count = word(self + 0x1DBu);
    const Word live_base = word(self + 0x1E7u);
    if (cursor == live_base + live_count * 4u) return live_base;
    const Word shift_count = word(self + 0x1DBu);
    if (shift_count == 0u) return live_base;
    const Word shift_end = live_base + shift_count * 4u;
    Word src = cursor + 4u;
    if (src != shift_end) {
        const Word delta = cursor - src;
        for (; src != shift_end; src += 4u) {
            word(delta + src) = word(src);
        }
    }
    word(self + 0x1DBu) = shift_count - 1u;
    return src;
}

}  // namespace nr2003::menus
