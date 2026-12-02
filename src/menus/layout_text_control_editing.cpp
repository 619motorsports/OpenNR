#include "layout_text_control_internal.h"

#include "core/crt_memory.h"
#include "core/task_thread.h"
#include "layout_multiline_events.h"
#include "layout_text_methods.h"
#include "view_manager_pump.h"

namespace nr2003::menus {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;
using Wide = std::uint16_t;
using pump_detail::field;
using pump_detail::invoke;

constexpr std::size_t focus = 0x09, event_view = 0x0a, enabled = 0x8f;
constexpr std::size_t limit = 0x1ae, length = 0x1b2, caret = 0x1b6;
constexpr std::size_t saved_text = 0x1ba, live_text = 0x1be;
constexpr std::size_t edit_active = 0x1c6, locked = 0x1ca;
constexpr std::size_t flag_ce = 0x1ce, flag_cf = 0x1cf, enter_escape_mode = 0x1d0;
constexpr std::size_t blink_remaining = 0x1d4, blink_visible = 0x1d8, predicate = 0x1d9;
constexpr std::size_t sprite_home = 0x27d;
constexpr std::size_t first_keys = 0x291, second_keys = 0x2a1;
constexpr Word pass = 0xf00e, handled = 0xf00d;
constexpr Word entered = 0x0aaa0001, left = 0x0aaa0002;

using Action = void (__cdecl*)(void*);
using Predicate = Byte (__cdecl*)(Index, Word);
using NoArg = Word (__thiscall*)(void*);
using Insert = Word (__thiscall*)(void*, Word);
using Erase = Word (__thiscall*)(void*, Index);

template<class F> inline F slot(void* receiver, std::size_t offset) {
    return reinterpret_cast<F>(field<const volatile std::uintptr_t*>(receiver, 0)[offset / 4]);
}

inline void* sprite(void* control) {
    return *field<void* volatile*>(control, sprite_home);
}

inline Word invalidate(void* control) {
    return slot<NoArg>(control, 0x70)(control);
}

inline const char* copy_nul(volatile char* dest, const volatile char* source) {
    char value;
    do {
        value = *source++;
        *dest++ = value;
    } while (value != 0);
    return const_cast<const char*>(source);
}

inline Index byte_length(const volatile char* text) {
    const auto* end = text;
    while (*end != 0) ++end;
    return static_cast<Index>(end - text);
}

inline Word finish_text_set(void* control, const volatile char* text, bool trim) {
    const Index count = byte_length(text);
    const Byte focused = field<Byte>(control, focus);
    field<Index>(control, caret) = count;
    field<Index>(control, length) = count;
    if (focused) set_layout_text_sprite_cursor_00600020(sprite(control), nullptr, count);
    if (trim) trim_layout_text_sprite_005ffc90(sprite(control), nullptr);
    return invalidate(control);
}

inline Index wide_length(const Wide* text) {
    return static_cast<Index>(layout_text_length_005fa9d0(text));
}

inline void notify_change(void* control) {
    if (auto* view = field<void*>(control, event_view)) {
        reinterpret_cast<void(__thiscall*)(void*, void*, Word, Word)>(
            field<void**>(view, 0)[0x40 / 4])(view, control, 0x0aaa0004u, 0);
    }
}

inline std::uintptr_t observer_start(void* control, std::size_t count_offset) {
    return reinterpret_cast<std::uintptr_t>(field<void*>(control, count_offset + 0xc));
}

inline std::uintptr_t observer_end(std::uintptr_t start, Word count) {
    return start + count * 4u;
}

inline void notify_observers(std::uintptr_t current, std::uintptr_t end) {
    for (; current != end; current += 4u) {
        invoke(*reinterpret_cast<void* volatile*>(current), 0x04);
    }
}

// Focus-list callers carry EAX from the array base through every observer, then return it if no view is bound.
inline Word notify_focus_observers(void* control, std::size_t count_offset) {
    auto current = observer_start(control, count_offset);
    const auto end = observer_end(current, field<Word>(control, count_offset));
    Word result = current;
    for (; current != end; current += 4u) {
        void* const observer = *reinterpret_cast<void* volatile*>(current);
        result = slot<NoArg>(observer, 0x04)(observer);
    }
    return result;
}

inline Word send_focus_event(void* view, void* control, Word code) {
    return reinterpret_cast<Word(__thiscall*)(void*, void*, Word, Word)>(
        field<void**>(view, 0)[0x40 / 4])(view, control, code, 0);
}

inline Index step(Index index, Word delta) {
    return static_cast<Index>(static_cast<Word>(index) + delta);
}

inline void* key_vector(void* control, std::size_t offset) {
    return static_cast<Byte*>(control) + offset;
}

// EAX is tested against null, not against storage+count. Preserve the non-null
// miss result used by the first and last phases of both stock movements.
inline bool key_address_nonzero(void* vector, Byte key) {
    const auto count = field<Index>(vector, 0);
    const auto base = reinterpret_cast<std::uintptr_t>(field<Byte*>(vector, 0xc));
    const auto* bytes = reinterpret_cast<const volatile Byte*>(base);
    for (Index index = 0; index < count; ++index) {
        if (bytes[index] == key) return base + static_cast<Word>(index) != 0;
    }
    return base + static_cast<Word>(count) != 0;
}

inline bool key_boundary(void* first, void* second, Byte key) {
    Byte* found;
    if (*find_layout_text_control_key_00602d70(first, nullptr, &found, &key)) return true;
    const auto count = field<Index>(second, 0);
    if (count > 0) {
        const volatile Byte* base = field<Byte*>(second, 0xc);
        for (Index index = 0; index < count; ++index) {
            if (base[index] == key) return reinterpret_cast<std::uintptr_t>(base) + static_cast<Word>(index) != 0;
        }
    }
    layout_text_control_byte_vector_end_00602e60(second, nullptr, &found);
    return found != nullptr;
}
} // namespace

// 006008B0. Set both byte buffers; measure the persisted text.
__declspec(noinline) void __fastcall set_layout_text_control_006008b0(void* control, void*, const char* source) {
    invalidate(control);
    auto* const stored = field<char*>(control, saved_text);
    volatile char* const bytes = stored;
    if (source) {
        const Index cap = field<Index>(control, limit);
        core::copy_n_006c4b00(stored, source, static_cast<Word>(cap));
        auto* live = field<char*>(control, live_text);
        bytes[cap] = 0;
        copy_nul(live, stored);
    } else {
        auto* live = field<char*>(control, live_text);
        *bytes = 0;
        *static_cast<volatile char*>(live) = 0;
    }
    finish_text_set(control, stored, false);
}

// 00600940. Positive source length gates the first limits read; length is recomputed after every byte.
__declspec(noinline) void __fastcall set_layout_text_control_wide_00600940(void* control, void*, const Wide* source) {
    invalidate(control);
    volatile char* stored;
    if (source) {
        Index index = 0;
        if (wide_length(source) > 0) {
            const Index cap = field<Index>(control, limit);
            while (index < cap) {
                const Wide unit = static_cast<const volatile Wide*>(source)[index];
                volatile char* live = field<char*>(control, live_text);
                if (unit > 0xff) {
                    *static_cast<volatile char*>(field<char*>(control, saved_text)) = 0;
                    *live = 0;
                    break;
                }
                const char byte = *reinterpret_cast<const volatile char*>(source + index);
                stored = field<char*>(control, saved_text);
                live[index] = byte;
                stored[index] = byte;
                if (++index >= wide_length(source)) break;
            }
        }
        volatile char* live = field<char*>(control, live_text);
        stored = field<char*>(control, saved_text);
        live[index] = 0;
        stored[index] = 0;
    } else {
        volatile char* live = field<char*>(control, live_text);
        stored = field<char*>(control, saved_text);
        *live = 0;
        *stored = 0;
    }
    finish_text_set(control, stored, false);
}

// 00600A10. A focused control keeps its non-null-source live buffer unchanged.
__declspec(noinline) void __fastcall replace_layout_text_control_00600a10(void* control, void*, const char* source) {
    invalidate(control);
    if (source) {
        auto* stored = field<char*>(control, saved_text);
        const Index cap = field<Index>(control, limit);
        core::copy_n_006c4b00(stored, source, static_cast<Word>(cap));
        const Byte focused = field<Byte>(control, focus);
        static_cast<volatile char*>(stored)[cap] = 0;
        if (!focused) copy_nul(field<char*>(control, live_text), stored);
    } else {
        volatile char* stored = field<char*>(control, saved_text);
        volatile char* live = field<char*>(control, live_text);
        *stored = 0;
        *live = 0;
    }
    finish_text_set(control, field<char*>(control, live_text), true);
}

// 00600AC0. The focused path still terminates the live buffer at index.
__declspec(noinline) void __fastcall replace_layout_text_control_wide_00600ac0(void* control, void*, const Wide* source) {
    invalidate(control);
    volatile char* live;
    if (source) {
        Index index = 0;
        if (wide_length(source) > 0) {
            while (index < field<Index>(control, limit)) {
                const Wide unit = static_cast<const volatile Wide*>(source)[index];
                volatile char* stored = field<char*>(control, saved_text);
                if (unit > 0xff) {
                    live = field<char*>(control, live_text);
                    *stored = 0;
                    *live = 0;
                    break;
                }
                const char byte = *reinterpret_cast<const volatile char*>(source + index);
                stored[index] = byte;
                if (!field<Byte>(control, focus)) {
                    static_cast<volatile char*>(field<char*>(control, live_text))[index] = byte;
                    invalidate(control);
                }
                if (++index >= wide_length(source)) break;
            }
        }
        live = field<char*>(control, live_text);
        volatile char* stored = field<char*>(control, saved_text);
        live[index] = 0;
        stored[index] = 0;
    } else {
        live = field<char*>(control, live_text);
        volatile char* stored = field<char*>(control, saved_text);
        *live = 0;
        *stored = 0;
    }
    finish_text_set(control, live, true);
}

// 00600BA0/00600BC0 tail into the distinct child storage-control leaves, not child +08 directly.
__declspec(noinline) void __fastcall show_layout_text_control_caret_00600ba0(void* control, void*) {
    auto* text_sprite = sprite(control);
    set_layout_text_sprite_cursor_00600020(text_sprite, nullptr, field<Index>(control, caret));
    enable_layout_text_control_sprite_cursor_006000e0(text_sprite, nullptr);
}

__declspec(noinline) void __fastcall hide_layout_text_control_caret_00600bc0(void* control, void*) {
    disable_layout_text_control_sprite_cursor_006000f0(sprite(control), nullptr);
}

// 00600BD0. The third stack word is the persisted pointer value, not its address.
__declspec(noinline) void __fastcall notify_layout_text_control_00600bd0(void* control, void*) {
    if (auto* view = field<void*>(control, event_view)) {
        reinterpret_cast<void(__thiscall*)(void*, void*, Word, char*)>(
            field<void**>(view, 0)[0x40 / 4])(view, control, 0x0aaa0000u, field<char*>(control, saved_text));
    }
}

Byte __fastcall handle_layout_text_control_key_00600f90(void*, void*, Index, Word, Byte*);

// 00600C00.
__declspec(noinline) Word __fastcall dispatch_layout_text_control_00600c00(void* control, void*, void* packet) {
    if (field<Word>(control, locked)) return pass;
    switch (field<Word>(packet, 0)) {
    case 0x0b0e: {
        if (!field<Byte>(control, focus)) return pass;
        const Word remaining = field<Word>(control, blink_remaining) - 1u;
        field<Word>(control, blink_remaining) = remaining;
        if (remaining == 0) {
            field<Word>(control, blink_remaining) = 5;
            const bool visible = !field<Byte>(control, blink_visible);
            field<Byte>(control, blink_visible) = visible;
            if (visible) show_layout_text_control_caret_00600ba0(control, nullptr);
            else hide_layout_text_control_caret_00600bc0(control, nullptr);
        }
        return pass;
    }
    case 0x0b0c: {
        if (!field<Byte>(control, focus) || !(field<Byte>(packet, 0x10) & 2u)) return pass;
        const Index count = field<Index>(control, length);
        const Index x = field<Index>(packet, 4);
        field<Index>(control, caret) = hit_layout_text_sprite_006000a0(sprite(control), nullptr, x, count);
        field<Word>(control, edit_active) = 1;
        return handled;
    }
    case 0x0b0b: {
        if (!field<Byte>(control, focus)) return pass;
        const Word modifiers = field<Word>(packet, 8);
        const Index key = field<Index>(packet, 4);
        Byte propagation = 0;
        if (handle_layout_text_control_key_00600f90(control, nullptr, key, modifiers, &propagation)) {
            switch (field<Word>(control, enter_escape_mode)) {
            case 0: field<Byte>(control, flag_ce) = 1; return pass;
            case 1: field<Byte>(control, flag_cf) = 1; return handled;
            case 2: return handled;
            }
        }
        return propagation ? handled : pass;
    }
    default:
        return pass;
    }
}

// NR2003.exe 00600D40.
__declspec(noinline) void __fastcall update_disabled_layout_text_control_color_00600d40(void* control, void*) {
    field<Byte>(control, enabled) = 0;
    auto* child = sprite(control);
    const auto color = field<Word>(control, 0x28D);
    reinterpret_cast<void(__thiscall*)(void*, Word)>(field<void**>(child, 0)[0x78 / 4])(child, color);
}

// NR2003.exe 00600D80.
__declspec(noinline) void __fastcall update_layout_text_control_color_00600d80(void* control, void*) {
    field<Byte>(control, enabled) = 1;
    auto* child = sprite(control);
    const std::size_t color_offset = field<Byte>(child, 0x6B) ? 0x285 : 0x281;
    const auto color = field<Word>(control, color_offset);
    reinterpret_cast<void(__thiscall*)(void*, Word)>(field<void**>(child, 0)[0x78 / 4])(child, color);
}

const char* __fastcall commit_layout_text_control_00601810(void*, void*);

// NR2003.exe 00600DF0.
__declspec(noinline) Word __fastcall focus_layout_text_control_00600df0(void* control, void*) {
    acquire_layout_focus_00609cb0(control, nullptr);
    Word result = field<Word>(control, locked);
    if (result) {
        if (auto* view = field<void*>(control, event_view)) {
            result = reinterpret_cast<Word(__thiscall*)(void*, void*, Word, Word)>(
                field<void**>(view, 0)[0x40 / 4])(view, control, 0x0aaa0003u, 0x0aaa0003u);
        }
        field<Byte>(control, flag_ce) = 1;
        field<Byte>(control, flag_cf) = 1;
        return (result & 0xffffff00u) | 1u;
    }
    field<Byte>(control, flag_ce) = 0;
    field<Byte>(control, flag_cf) = 0;
    auto* child = sprite(control);
    reinterpret_cast<void(__thiscall*)(void*, Word)>(field<void**>(child, 0)[0x78 / 4])(
        child, field<Word>(control, 0x285));
    show_layout_text_control_caret_00600ba0(control, nullptr);
    auto* const text_sprite = sprite(control);
    const auto action = field<Action>(control, 0x1f5);
    field<Byte>(text_sprite, 0x6b) = 1;
    if (action) action(control);
    result = notify_focus_observers(control, 0x25d);
    if (auto* view = field<void*>(control, event_view)) return send_focus_event(view, control, entered);
    return result;
}

// NR2003.exe 00600EE0.
__declspec(noinline) void __fastcall unfocus_layout_text_control_00600ee0(void* control, void*, void* argument) {
    commit_layout_text_control_00601810(control, nullptr);
    release_layout_focus_00609ce0(control, nullptr, argument);
    auto* child = sprite(control);
    reinterpret_cast<void(__thiscall*)(void*, Word)>(field<void**>(child, 0)[0x78 / 4])(
        child, field<Word>(control, 0x281));
    hide_layout_text_control_caret_00600bc0(control, nullptr);
    auto* const text_sprite = sprite(control);
    const auto action = field<Action>(control, 0x1f9);
    field<Byte>(text_sprite, 0x6b) = 0;
    if (action) action(control);
    notify_focus_observers(control, 0x26d);
    if (auto* view = field<void*>(control, event_view)) send_focus_event(view, control, left);
}

Word __fastcall layout_text_control_motion_key_00601290(void*, void*, Index);
Word __fastcall layout_text_control_byte_key_006012d0(void*, void*, Index);
Word __fastcall move_layout_text_control_006016e0(void*, void*, Index, Word);
char* __fastcall clear_layout_text_control_live_006017c0(void*, void*);

// 00600F90. The return and caller-home output are two independent byte lanes.
__declspec(noinline) Byte __fastcall handle_layout_text_control_key_00600f90(void* control, void*, Index key,
                                                                            Word modifiers, Byte* propagation) {
    const Word active = field<Word>(control, edit_active);
    *static_cast<volatile Byte*>(propagation) = 0;
    if (!active) {
        if (!layout_text_control_motion_key_00601290(control, nullptr, key) && key != 0x0d) {
            clear_layout_text_control_live_006017c0(control, nullptr);
        }
        field<Word>(control, edit_active) = 1;
        auto* child = sprite(control);
        reinterpret_cast<void(__thiscall*)(void*, Word)>(field<void**>(child, 0)[0x78 / 4])(
            child, field<Word>(control, 0x281));
        invalidate(control);
        return 0;
    }

    if (key == 0x0d || key == 0x1b) {
        if (key == 0x0d) {
            const auto* live = field<char*>(control, live_text);
            copy_nul(field<char*>(control, saved_text), live);
            invoke(control, 0x8c);
        }
        const bool accept = (key == 0x0d);
        if (auto action = field<Action>(control, accept ? 0x1dd : 0x1e1)) {
            action(control);
        } else {
            const std::size_t offset = accept ? 0x1fd : 0x20d;
            const Index count = field<Index>(control, offset);
            if (count <= 0) return 1;
            const auto start = observer_start(control, offset);
            notify_observers(start, observer_end(start, static_cast<Word>(count)));
        }
        *static_cast<volatile Byte*>(propagation) = 1;
        return 0;
    }

    if (key == 9 || key == 0xbf00) {
        const bool tab = (key == 9);
        if (auto action = field<Action>(control, tab ? 0x1e5 : 0x1e9)) {
            action(control);
            *static_cast<volatile Byte*>(propagation) = 1;
        }
        const std::size_t offset = tab ? 0x21d : 0x22d;
        const Index count = field<Index>(control, offset);
        if (count > 0) {
            const auto start = observer_start(control, offset);
            notify_observers(start, observer_end(start, static_cast<Word>(count)));
            *static_cast<volatile Byte*>(propagation) = 1;
        }
        return 0;
    }

    const bool movement = layout_text_control_motion_key_00601290(control, nullptr, key) != 0;
    Word updated;
    if (movement) {
        updated = move_layout_text_control_006016e0(control, nullptr, key, modifiers);
    } else {
        if (!layout_text_control_byte_key_006012d0(control, nullptr, key)) return 0;
        updated = slot<Insert>(control, 0x90)(control, static_cast<Word>(key));
    }
    if (auto action = field<Action>(control, movement ? 0x1f1 : 0x1ed)) action(control);
    const std::size_t offset = movement ? 0x24d : 0x23d;
    const auto start = observer_start(control, offset);
    notify_observers(start, observer_end(start, field<Word>(control, offset)));
    *static_cast<volatile Byte*>(propagation) = 1;
    if (updated) invalidate(control);
    return 0;
}

// 00601290/006012D0. Both classify a signed stack dword and return a full EAX boolean.
__declspec(noinline) Word __fastcall layout_text_control_motion_key_00601290(void*, void*, Index key) {
    switch (key) {
    case 8: case 0x2300: case 0x2400: case 0x2500: case 0x2700: case 0x2e00:
        return 1;
    default:
        return 0;
    }
}
__declspec(noinline) Word __fastcall layout_text_control_byte_key_006012d0(void*, void*, Index key) {
    return key >= 0x20 && key < 0x100;
}

// 006012F0/00601320/00601350/00601370. The cursor is independent of length.
__declspec(noinline) Word __fastcall move_layout_text_control_to_start_006012f0(void* control, void*) {
    if (field<Index>(control, caret) == 0) return 0;
    field<Index>(control, caret) = 0;
    show_layout_text_control_caret_00600ba0(control, nullptr);
    return 1;
}
__declspec(noinline) Word __fastcall move_layout_text_control_to_end_00601320(void* control, void*) {
    const Index end = field<Index>(control, length);
    if (field<Index>(control, caret) == end) return 0;
    field<Index>(control, caret) = end;
    show_layout_text_control_caret_00600ba0(control, nullptr);
    return 1;
}
__declspec(noinline) Word __fastcall move_layout_text_control_left_00601350(void* control, void*) {
    const Index index = field<Index>(control, caret);
    if (index == 0) return 0;
    field<Index>(control, caret) = step(index, 0xFFFFFFFFu);
    show_layout_text_control_caret_00600ba0(control, nullptr);
    return 1;
}
__declspec(noinline) Word __fastcall move_layout_text_control_right_00601370(void* control, void*) {
    const Index index = field<Index>(control, caret);
    if (index == field<Index>(control, length)) return 0;
    field<Index>(control, caret) = step(index, 1);
    show_layout_text_control_caret_00600ba0(control, nullptr);
    return 1;
}

// 006013A0. Modifier-left: scan second vector, test both via the middle path,
// then scan the first. Sprite cursor updates even though return is always zero.
__declspec(noinline) Word __fastcall move_layout_text_control_modified_left_006013a0(void* control, void*) {
    Index index = field<Index>(control, caret);
    if (index == 0) return 0;
    auto* const first = key_vector(control, first_keys);
    auto* const second = key_vector(control, second_keys);
    if (index > 0) {
        const volatile Byte* live = field<Byte*>(control, live_text);
        do {
            if (!key_address_nonzero(second, live[index - 1])) break;
            field<Index>(control, caret) = --index;
        } while (index > 0);
    }
    while ((index = field<Index>(control, caret)) > 0) {
        const Byte key = static_cast<const volatile Byte*>(field<Byte*>(control, live_text))[index - 1];
        if (key_boundary(first, second, key)) break;
        field<Index>(control, caret) = step(field<Index>(control, caret), 0xFFFFFFFFu);
    }
    index = field<Index>(control, caret);
    if (index > 0) {
        const volatile Byte* live = field<Byte*>(control, live_text);
        do {
            if (!key_address_nonzero(first, live[index - 1])) break;
            field<Index>(control, caret) = --index;
        } while (index > 0);
    }
    show_layout_text_control_caret_00600ba0(control, nullptr);
    return 0;
}

// 00601530. Modifier-right has the same zero result and reverses the outer scans.
__declspec(noinline) Word __fastcall move_layout_text_control_modified_right_00601530(void* control, void*) {
    Index index = field<Index>(control, caret);
    const Index end = field<Index>(control, length);
    if (index == end) return 0;
    auto* const first = key_vector(control, first_keys);
    auto* const second = key_vector(control, second_keys);
    if (index < end) {
        const volatile Byte* live = field<Byte*>(control, live_text);
        do {
            if (!key_address_nonzero(first, live[index])) break;
            const Index current_end = field<Index>(control, length);
            index = step(index, 1);
            field<Index>(control, caret) = index;
            if (index >= current_end) break;
        } while (true);
    }
    for (;;) {
        const Index current_end = field<Index>(control, length);
        index = field<Index>(control, caret);
        if (index >= current_end) break;
        const Byte key = static_cast<const volatile Byte*>(field<Byte*>(control, live_text))[index];
        if (key_boundary(first, second, key)) break;
        index = step(field<Index>(control, caret), 1);
        const Index updated_end = field<Index>(control, length);
        field<Index>(control, caret) = index;
        if (index >= updated_end) break;
    }
    const volatile Byte* live = field<Byte*>(control, live_text);
    index = field<Index>(control, caret);
    // 00601650 reads the byte even after reaching the terminator.
    if (key_address_nonzero(second, live[index]) && index < field<Index>(control, length)) {
        for (;;) {
            const Index current_end = field<Index>(control, length);
            index = step(index, 1);
            field<Index>(control, caret) = index;
            if (index >= current_end || !key_address_nonzero(second, live[index])) break;
        }
    }
    show_layout_text_control_caret_00600ba0(control, nullptr);
    return 0;
}

// 006016E0. Forward delete uses the complete virtual return; backspace discards it.
__declspec(noinline) Word __fastcall move_layout_text_control_006016e0(void* control, void*, Index key, Word modifiers) {
    switch (key) {
    case 0x2400: return move_layout_text_control_to_start_006012f0(control, nullptr);
    case 0x2300: return move_layout_text_control_to_end_00601320(control, nullptr);
    case 0x2500:
        return modifiers & 0x0c0000u ? move_layout_text_control_modified_left_006013a0(control, nullptr)
                                     : move_layout_text_control_left_00601350(control, nullptr);
    case 0x2700:
        return modifiers & 0x0c0000u ? move_layout_text_control_modified_right_00601530(control, nullptr)
                                     : move_layout_text_control_right_00601370(control, nullptr);
    case 8: {
        const Index index = field<Index>(control, caret);
        if (index <= 0) return 0;
        slot<Erase>(control, 0x94)(control, index - 1);
        move_layout_text_control_left_00601350(control, nullptr);
        return 1;
    }
    case 0x2e00: {
        const Index index = field<Index>(control, caret);
        if (field<Index>(control, length) <= index) return 0;
        return slot<Erase>(control, 0x94)(control, index);
    }
    default:
        return 0;
    }
}

// 006017C0. Callback/invalidation at the caret update precedes the live-buffer writes.
__declspec(noinline) char* __fastcall clear_layout_text_control_live_006017c0(void* control, void*) {
    field<Index>(control, caret) = 0;
    show_layout_text_control_caret_00600ba0(control, nullptr);
    auto* live = field<char*>(control, live_text);
    const Index index = field<Index>(control, caret);
    field<Index>(control, length) = 0;
    static_cast<volatile char*>(live)[index] = 0;
    return live;
}

// 00601810. The physical EAX is one past the live string's NUL.
__declspec(noinline) const char* __fastcall commit_layout_text_control_00601810(void* control, void*) {
    const auto* live = field<char*>(control, live_text);
    return copy_nul(field<char*>(control, saved_text), live);
}

// 00601830. Predicate sees the original whole dword and current caret; insertion then re-reads the caret.
__declspec(noinline) Word __fastcall insert_layout_text_control_byte_00601830(void* control, void*, Word word) {
    const Index old_length = field<Index>(control, length);
    if (old_length >= field<Index>(control, limit)) return 0;
    if (auto accept = field<Predicate>(control, predicate)) {
        if (!accept(field<Index>(control, caret), word)) return 0;
    }
    const Index index = field<Index>(control, caret);
    if (index < old_length) {
        auto* position = field<char*>(control, live_text) + index;
        core::crt_move_006c5390(position + 1, position, static_cast<Word>(old_length) - static_cast<Word>(index));
    }
    volatile char* live = field<char*>(control, live_text);
    const Index new_length = step(old_length, 1);
    const Index new_index = step(index, 1);
    field<Index>(control, length) = new_length;
    live[new_length] = 0;
    live[index] = static_cast<char>(word);
    field<Index>(control, caret) = new_index;
    if (new_index == new_length) live[new_index] = 0;
    show_layout_text_control_caret_00600ba0(control, nullptr);
    notify_change(control);
    return 1;
}

// NR2003.exe 006018F0. Leave the caret alone even past the end.
__declspec(noinline) Word __fastcall erase_layout_text_control_byte_006018f0(void* control, void*, Index index) {
    auto count = field<Index>(control, length);
    if (count <= 0) return 0;
    if (index < count) {
        auto* live = field<char*>(control, live_text);
        const auto shift = static_cast<std::size_t>(count - index);
        for (std::size_t i = 0; i < shift; ++i) {
            live[index + i] = live[index + i + 1];
        }
    }
    auto* live = field<char*>(control, live_text);
    --count;
    field<Index>(control, length) = count;
    live[count + 1] = '\0';
    notify_change(control);
    return 1;
}
} // namespace nr2003::menus
