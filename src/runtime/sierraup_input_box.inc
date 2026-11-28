// SierraUp WONAPI::InputBox and MSInputBox.
namespace {

void set_proxy_input_text_00409c20(Ref editor, Ref text);
extern NativeMethod const input_box_vtable_004a7970[36];

using InputBoxFilter = BYTE (__cdecl*)(Ref, Ref*);

struct InputBoxHistory {
    BYTE allocator;
    Ref** blocks;
    DWORD blockCount, first, count;
};

struct InputBoxState {
    Ref display, clearText;                              // 3C, 40
    BYTE mask;
    InputBoxFilter filter;
    InputBoxHistory history;                             // 4C
    LONG historyPosition, historyLimit;
    BYTE browsingHistory, caretAtStart;
    LONG selectionStart, selectionEnd, scrollX;           // 6C, 70, 74
    BYTE dragging;
    LONG blinkTime, visibleTime, hiddenTime;
    BYTE caretVisible, underlineCaret, canSelect, selectOnFocus;
    LONG maxLength;
    Ref font;                                            // 90
    DWORD textColor, disabledTextColor;
    DWORD selectionBackground, selectionForeground, selectionColorMode;
    LONG insetX, insetY, innerWidth, innerHeight;         // A8
    ScrollBackground background, disabledBackground;    // B8, CC
};
static_assert(sizeof(InputBoxHistory) == 0x14 && offsetof(InputBoxHistory, blocks) == 4 &&
              sizeof(InputBoxState) + 0x3c == 0xe0 &&
              offsetof(InputBoxState, filter) + 0x3c == 0x48 &&
              offsetof(InputBoxState, historyPosition) + 0x3c == 0x60 &&
              offsetof(InputBoxState, selectionStart) + 0x3c == 0x6c &&
              offsetof(InputBoxState, caretVisible) + 0x3c == 0x88 &&
              offsetof(InputBoxState, font) + 0x3c == 0x90 &&
              offsetof(InputBoxState, innerWidth) + 0x3c == 0xb0 &&
              offsetof(InputBoxState, disabledBackground) + 0x3c == 0xcc);

InputBoxState& input_box_state(Ref view) { return field<InputBoxState, 0x3c>(view); }

WideText& input_box_text(Ref text) { return field<WideText, 0>(text); }
Ref& input_box_value_00409c10(InputBoxState& box) { return box.mask ? box.clearText : box.display; }
LONG input_box_caret(const InputBoxState& box) { return box.caretAtStart ? box.selectionStart : box.selectionEnd; }
void invalidate_input_box(Ref view) { method<Method, 0x60>(view)(view); }

using InputBoxMeasure = LONG (__thiscall*)(Ref, const WideText* const*, WORD, WORD);
using InputBoxGlyphWidth = LONG (__thiscall*)(Ref, UINT);

LONG input_box_measure(const InputBoxState& box, const WideText& text, LONG first, LONG count) {
    const auto* source = &text;
    return method<InputBoxMeasure, 0xc>(box.font)(box.font, &source,
        static_cast<WORD>(first), static_cast<WORD>(count));
}

LONG input_box_prefix(const InputBoxState& box, LONG count) {
    return input_box_measure(box, input_box_text(box.display), 0, count);
}

LONG input_box_glyph_width(const InputBoxState& box, wchar_t glyph) {
    return method<InputBoxGlyphWidth, 0x10>(box.font)(box.font, glyph);
}

void scroll_input_box_to_caret_00408c20(InputBoxState& box) {
    const LONG caret = input_box_prefix(box, input_box_caret(box));
    const LONG glyph = input_box_glyph_width(box, L'M');
    if (caret < box.scrollX) box.scrollX = (std::max)(0L, caret - glyph * 10);
    if (box.innerWidth && caret != box.scrollX && box.innerWidth <= caret - box.scrollX)
        box.scrollX = caret + glyph - box.innerWidth;
}

void select_input_box_range_00408ca0(Ref view, LONG first, LONG last) {
    auto& box = input_box_state(view);
    const LONG length = input_box_text(box.display).length;
    first = (std::clamp)(first, 0L, length);
    last = last < 0 ? length : (std::min)(last, length);
    box.caretAtStart = last < first;
    if (box.caretAtStart) std::swap(first, last);
    box.selectionStart = first;
    box.selectionEnd = last;
    scroll_input_box_to_caret_00408c20(box);
    invalidate_input_box(view);
}

// 00409470 and 004095A0 use a circular deque with 1024 entries per block.
constexpr DWORD inputBoxHistoryBlockSize = 0x400;

Ref*& input_history_block(InputBoxHistory& history, DWORD index) {
    DWORD block = index / inputBoxHistoryBlockSize;
    if (block >= history.blockCount) block -= history.blockCount;
    return history.blocks[block];
}

Ref& input_history_entry(InputBoxHistory& history, DWORD position) {
    const DWORD index = history.first + position;
    return input_history_block(history, index)[index % inputBoxHistoryBlockSize];
}

void append_input_history_00416d70(InputBoxHistory& history, Ref text) {
    const auto end = history.first + history.count;
    if (end % inputBoxHistoryBlockSize == 0 &&
        (history.count + inputBoxHistoryBlockSize) / inputBoxHistoryBlockSize >= history.blockCount) {
        constexpr DWORD maxBlocks = 0xfffff;
        if (history.blockCount == maxBlocks) throw std::length_error("deque<T> too long");
        const auto suggested = (std::max)(DWORD{8}, history.blockCount / 2);
        const DWORD extra = suggested <= maxBlocks - history.blockCount ? suggested : 1;
        const auto count = history.blockCount + extra;
        auto** const blocks = static_cast<Ref**>(cpp_allocate_0048c65e(count * sizeof(*history.blocks)));
        const auto first = history.first / inputBoxHistoryBlockSize;
        const auto tail = history.blockCount - first;
        const auto wrapped = (std::min)(first, extra);
        const auto head = first - wrapped;
        if (tail) std::memcpy(blocks + first, history.blocks + first, tail * sizeof(*blocks));
        if (wrapped) std::memcpy(blocks + history.blockCount, history.blocks, wrapped * sizeof(*blocks));
        if (head) std::memcpy(blocks, history.blocks + wrapped, head * sizeof(*blocks));
        if (wrapped) std::fill_n(blocks + head, wrapped, nullptr);
        if (extra > wrapped) std::fill_n(blocks + history.blockCount + wrapped, extra - wrapped, nullptr);
        crt_free_0048f17d(history.blocks);
        history.blocks = blocks;
        history.blockCount = count;
    }
    auto& block = input_history_block(history, end);
    if (!block) block = static_cast<Ref*>(cpp_allocate_0048c65e(inputBoxHistoryBlockSize * sizeof(Ref)));
    block[end % inputBoxHistoryBlockSize] = retain(text);
    ++history.count;
}

bool equal_input_history_0041c340(Ref left, Ref right) {
    const auto& a = input_box_text(left);
    const auto& b = input_box_text(right);
    return a.length == b.length && (!a.length || !std::wmemcmp(a.units, b.units, a.length));
}

void save_input_history_004095a0(InputBoxState& box, Ref text) {
    if (!input_box_text(text).length) return;
    auto& history = box.history;
    const LONG position = box.historyPosition;
    if (position >= 0 && static_cast<DWORD>(position) < history.count) {
        assign_reference(input_history_entry(history, position), text);
        return;
    }
    if (box.historyLimit <= 0) return;
    while (history.count >= static_cast<DWORD>(box.historyLimit)) {
        release(input_history_entry(history, 0));
        --history.count;
        if (!history.count || ++history.first == history.blockCount * inputBoxHistoryBlockSize)
            history.first = 0;
    }
    if (!history.count || !equal_input_history_0041c340(input_history_entry(history, history.count - 1), text))
        append_input_history_00416d70(history, text);
    // 004095A0 restores the position after saving outside the current list.
}

void navigate_input_history_004096e0(Ref view, bool previous) {
    auto& box = input_box_state(view);
    const LONG available = (std::min)(box.historyLimit, static_cast<LONG>(box.history.count));
    if (available <= 0) return;
    if (box.browsingHistory || static_cast<DWORD>(box.historyPosition) >= box.history.count) {
        box.browsingHistory = 1;
        save_input_history_004095a0(box, input_box_value_00409c10(box));
        box.historyPosition += previous ? -1 : 1;
    } else {
        box.browsingHistory = 1;
    }
    box.historyPosition = (std::max)(0L, box.historyPosition);
    if (box.historyPosition < available) {
        set_proxy_input_text_00409c20(view, input_history_entry(box.history, box.historyPosition));
        select_input_box_range_00408ca0(view, input_box_text(input_box_value_00409c10(box)).length, -1);
    } else {
        set_proxy_input_text_00409c20(view, get_command_seed());
        box.historyPosition = static_cast<LONG>(box.history.count);
    }
}

void destroy_input_box_00408600(Ref view) {
    auto& box = input_box_state(view);
    UpdaterCleanup component{[&] { destroy_root_handler_base_004056c0(view); }};
    const ScopedText display{box.display}, clearText{box.clearText};
    UpdaterCleanup history{[&] {
        while (box.history.count) release(input_history_entry(box.history, --box.history.count));
        for (DWORD i = box.history.blockCount; i; --i) crt_free_0048f17d(box.history.blocks[i - 1]);
        crt_free_0048f17d(box.history.blocks);
    }};
    const ScopedText font{box.font}, normal{box.background.image}, normalOverlay{box.background.overlay},
        disabled{box.disabledBackground.image}, disabledOverlay{box.disabledBackground.overlay};
}

Ref __fastcall delete_input_box_00408560(Ref view, void*, unsigned flags) {
    destroy_input_box_00408600(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

// 00425F90 releases the same members in the same order as 00408600.
Ref __fastcall delete_ms_input_box_00425f70(Ref view, void*, unsigned flags) {
    destroy_input_box_00408600(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

void __fastcall resize_input_box_00408790(Ref view, void*) {
    component_extent_changed_004059d0(view, nullptr);
    auto& box = input_box_state(view);
    box.insetX = 4;
    box.insetY = 3;
    box.innerWidth = subtract_text_width(field<LONG, 0x18>(view), 8);
    box.innerHeight = subtract_text_width(field<LONG, 0x1c>(view), 6);
}

void __fastcall focus_input_box_004087d0(Ref view, void*) {
    component_gain_focus_00406140(view, nullptr);
    auto& box = input_box_state(view);
    box.blinkTime = 0;
    box.caretVisible = 1;
    update_button_timer_00406080(view, true);
    if (box.selectOnFocus) select_input_box_range_00408ca0(view, 0, -1);
    invalidate_input_box(view);
}

void __fastcall unfocus_input_box_00408810(Ref view, void*) {
    component_lose_focus_00406150(view, nullptr);
    input_box_state(view).caretVisible = 0;
    update_button_timer_00406080(view, false);
    invalidate_input_box(view);
}

void sort_input_box_selection(InputBoxState& box) {
    if (box.selectionStart > box.selectionEnd) {
        std::swap(box.selectionStart, box.selectionEnd);
        box.caretAtStart = !box.caretAtStart;
    }
}

void select_input_box_at_00408840(Ref view, LONG x, bool collapse) {
    auto& box = input_box_state(view);
    if (!box.canSelect) return;
    const LONG clamped = x < 0 ? 0 : (std::min)(x, field<LONG, 0x18>(view));
    const LONG target = add_text_width(clamped, subtract_text_width(box.scrollX, box.insetX));
    const auto& display = input_box_text(box.display);
    LONG at = input_box_caret(box);
    LONG px = input_box_prefix(box, at);
    if (px < target) {
        while (at < display.length && px < target)
            px = add_text_width(px, input_box_glyph_width(box, display.units[at++]));
    } else {
        while (at > 0 && px >= target) {
            px = subtract_text_width(px, input_box_glyph_width(box, display.units[at - 1]));
            if (px >= target) --at;
        }
    }
    at = (std::clamp)(at, 0L, static_cast<LONG>(display.length));
    if (collapse) {
        box.selectionStart = box.selectionEnd = at;
        box.caretAtStart = 0;
    } else {
        (box.caretAtStart ? box.selectionStart : box.selectionEnd) = at;
        sort_input_box_selection(box);
    }
    invalidate_input_box(view);
}

void __fastcall input_box_mouse_down_00408990(Ref view, void*, LONG x, LONG, DWORD button) {
    if (button) return;
    const auto window = resolve_view_context_00406190(view, nullptr);
    select_input_box_at_00408840(view, x, !(field<DWORD, 0x18>(window) & 1u));
    auto& box = input_box_state(view);
    if (box.canSelect) box.dragging = 1;
    request_component_focus_00406100(view);
}

void __fastcall input_box_mouse_up_004089d0(Ref view, void*, LONG, LONG, DWORD button) {
    if (!button) input_box_state(view).dragging = 0;
}

void __fastcall input_box_mouse_leave_004089e0(Ref view, void*) { input_box_state(view).dragging = 0; }

void __fastcall input_box_mouse_drag_004089f0(Ref view, void*, LONG x, LONG) {
    select_input_box_at_00408840(view, x, false);
}

BYTE __fastcall tick_input_box_00408a10(Ref view, void*, LONG elapsed) {
    auto& box = input_box_state(view);
    box.blinkTime = add_text_width(box.blinkTime, elapsed);
    const LONG interval = box.caretVisible ? box.visibleTime : box.hiddenTime;
    if (box.blinkTime > interval) {
        box.blinkTime %= interval;
        box.caretVisible = !box.caretVisible;
        invalidate_input_box(view);
    }
    if (!box.dragging) return 1;
    const auto* window = reinterpret_cast<const Window*>(resolve_view_context_00406190(view, nullptr));
    const auto origin = component_screen_origin(view);
    const LONG x = subtract_text_width(static_cast<LONG>(window->pointerX), origin.x);
    const LONG y = subtract_text_width(static_cast<LONG>(window->pointerY), origin.y);
    const auto width = field<LONG, 0x18>(view);
    if (x >= 0 && x <= width && y >= 0 && y <= field<LONG, 0x1c>(view)) return 1;

    auto caret = input_box_caret(box);
    const LONG length = input_box_text(box.display).length;
    if (x > width && caret != length)
        box.scrollX = (std::max)(0L, add_text_width(box.scrollX, subtract_text_width(x, width)));
    else if (x < 0 && caret)
        box.scrollX = add_text_width(box.scrollX, x);
    select_input_box_at_00408840(view, x, false);
    caret = input_box_caret(box);
    if (caret == length) {
        const LONG end = input_box_prefix(box, length);
        if (add_text_width(box.scrollX, end) > box.innerWidth) {
            static wchar_t letter[] = L"M";
            static const WideText text{text_vtable_004a8d2c, 0, letter, 1, 2};
            box.scrollX = end + input_box_measure(box, text, 0, 1) - box.innerWidth;
        }
    }
    box.scrollX = caret ? (std::max)(0L, box.scrollX) : 0;
    return 1;
}

std::wstring_view input_box_units(const WideText& text) { return {text.units, text.length}; }

Ref make_input_box_text(std::wstring_view prefix, std::wstring_view inserted, std::wstring_view suffix) {
    return allocate_text([&](void* storage) {
        auto& result = begin_wide_text(storage);
        const auto length = static_cast<WORD>(prefix.size() + inserted.size() + suffix.size());
        reserve_new_wide_text(result, length);
        auto* out = result.units;
        for (const auto part : {prefix, inserted, suffix}) {
            if (!part.empty()) std::memcpy(out, part.data(), part.size() * sizeof(wchar_t));
            out += part.size();
        }
        *out = 0;
        result.length = length;
        return reinterpret_cast<Ref>(&result);
    });
}

// 004350A0 publishes the visible slice, so copying a masked input does not expose its clear text.
void copy_input_box_selection_00408d00(Ref view) {
    const auto& box = input_box_state(view);
    const auto selection = input_box_units(input_box_text(box.display)).substr(
        box.selectionStart, box.selectionEnd - box.selectionStart);
    // An owner window is required by Win32 after EmptyClipboard.
    if (!OpenClipboard(GetActiveWindow())) return;
    UpdaterCleanup close{[] { CloseClipboard(); }};
    if (!EmptyClipboard()) return;
    const auto publish = [&](UINT format) {
        const bool wide = format == CF_UNICODETEXT;
        auto* const handle = GlobalAlloc(GMEM_MOVEABLE, (selection.size() + 1) * (wide ? sizeof(wchar_t) : 1));
        if (!handle) return false;
        UpdaterCleanup free{[&] { GlobalFree(handle); }};
        auto* const output = GlobalLock(handle);
        if (!output) return false;
        if (wide) {
            if (!selection.empty()) std::memcpy(output, selection.data(), selection.size() * sizeof(wchar_t));
            static_cast<wchar_t*>(output)[selection.size()] = 0;
        } else {
            auto* const bytes = static_cast<char*>(output);
            for (std::size_t i = 0; i < selection.size(); ++i)
                bytes[i] = selection[i] < 0x100 ? static_cast<char>(selection[i]) : '?';
            bytes[selection.size()] = 0;
        }
        GlobalUnlock(handle);
        if (!SetClipboardData(format, handle)) return false;
        free.dismiss();
        return true;
    };
    if (!publish(CF_UNICODETEXT)) publish(CF_TEXT);
}

Ref read_input_box_clipboard_00434f10() {
    if (OpenClipboard(nullptr)) {
        UpdaterCleanup close{[] { CloseClipboard(); }};
        if (const auto data = GetClipboardData(CF_UNICODETEXT)) {
            if (const auto* units = static_cast<const wchar_t*>(GlobalLock(data))) {
                UpdaterCleanup unlock{[&] { GlobalUnlock(data); }};
                const auto limit = (std::min<std::size_t>)(GlobalSize(data) / sizeof(wchar_t), 0xffff);
                const auto* end = std::wmemchr(units, 0, limit);
                return make_input_box_text({}, {units, end ? static_cast<std::size_t>(end - units) : limit}, {});
            }
        }
        if (const auto data = GetClipboardData(CF_TEXT)) {
            if (const auto* bytes = static_cast<const char*>(GlobalLock(data))) {
                UpdaterCleanup unlock{[&] { GlobalUnlock(data); }};
                const auto limit = (std::min<std::size_t>)(GlobalSize(data), 0xffff);
                const auto* end = static_cast<const char*>(std::memchr(bytes, 0, limit));
                const CountedString input{0, const_cast<char*>(bytes),
                    static_cast<DWORD>(end ? static_cast<std::size_t>(end - bytes) : limit), 0};
                return allocate_text([&](void* storage) { return construct_counted_text_0041bac0(storage, input); });
            }
        }
    }
    return get_command_seed();
}

void change_input_box_text_00409c50(Ref view, Ref text) {
    auto& box = input_box_state(view);
    assign_reference(input_box_value_00409c10(box), text);
    if (box.mask) {
        const auto length = input_box_text(text).length;
        detach_shared_text(box.display);
        auto& masked = input_box_text(box.display);
        reserve_wide_text(masked, length);
        std::fill_n(masked.units, length, static_cast<wchar_t>(box.mask));
        masked.units[length] = 0;
        masked.length = length;
    }
    dispatch_view_event_00405d20(view, nullptr, 0x15, 0);
}

void refresh_input_box_caret(Ref view) {
    auto& box = input_box_state(view);
    box.blinkTime = 0;
    box.caretVisible = 1;
    scroll_input_box_to_caret_00408c20(box);
    invalidate_input_box(view);
}

void insert_input_box_text_00409000(Ref view, Ref text) {
    auto& box = input_box_state(view);
    ScopedText inserted{retain(text)};
    auto& object = inserted.object;
    const auto candidate = input_box_units(input_box_text(object));
    const auto stop = std::find_if(candidate.begin(), candidate.end(), [](wchar_t ch) { return ch < 0x20; });
    if (stop != candidate.end()) {
        const auto length = static_cast<WORD>(stop - candidate.begin());
        detach_shared_text(object);
        auto& truncated = input_box_text(object);
        truncated.length = length;
        truncated.units[length] = 0;
    }
    if (box.filter && !box.filter(view, &object)) return;
    const auto old = input_box_units(input_box_text(input_box_value_00409c10(box)));
    const LONG retained = static_cast<LONG>(old.size()) - (box.selectionEnd - box.selectionStart);
    const LONG limit = box.maxLength > 0 ? (std::min)(box.maxLength, 0xffffL) : 0xffffL;
    const auto count = (std::min)(static_cast<LONG>(input_box_text(object).length), (std::max)(0L, limit - retained));
    if (count || box.selectionStart != box.selectionEnd) {
        const auto first = box.selectionStart, last = box.selectionEnd;
        box.selectionStart = box.selectionEnd = first + count;
        const ScopedText replacement{retain(make_input_box_text(old.substr(0, first),
            input_box_units(input_box_text(object)).substr(0, count), old.substr(last)))};
        change_input_box_text_00409c50(view, replacement.object);
    }
    refresh_input_box_caret(view);
}

BYTE __fastcall input_box_character_00408e20(Ref view, void*, LONG character) {
    switch (character) {
    case 3: // Ctrl+C
        copy_input_box_selection_00408d00(view);
        break;
    case 0x18: // Ctrl+X
        copy_input_box_selection_00408d00(view);
        insert_input_box_text_00409000(view, get_command_seed());
        break;
    case 0x16: // Ctrl+V
        insert_input_box_text_00409000(view, read_input_box_clipboard_00434f10());
        break;
    default:
        if (character >= 0x20) {
            const auto unit = static_cast<wchar_t>(character);
            insert_input_box_text_00409000(view, make_input_box_text({}, {&unit, 1}, {}));
        }
        break;
    }
    return 1;
}

LONG step_input_box_caret_004093f0(const WideText& text, LONG caret, bool left, bool word) {
    const LONG delta = left ? -1 : 1;
    LONG index = caret + delta;
    if (word) {
        while (index >= 0 && index < text.length && text.units[index] != L' ') index += delta;
        while (index >= 0 && index < text.length && text.units[index] == L' ') index += delta;
        if (left) ++index;
    }
    return (std::clamp)(index, 0L, static_cast<LONG>(text.length));
}

void delete_input_box_selection(Ref view, bool backward) {
    auto& box = input_box_state(view);
    const auto old = input_box_units(input_box_text(input_box_value_00409c10(box)));
    auto first = box.selectionStart, last = box.selectionEnd;
    if (first == last) {
        if (backward && first > 0) --first;
        if (!backward && last < static_cast<LONG>(old.size())) ++last;
    }
    box.selectionStart = box.selectionEnd = first;
    const ScopedText replacement{retain(make_input_box_text(old.substr(0, first), {}, old.substr(last)))};
    change_input_box_text_00409c50(view, replacement.object);
}

BYTE __fastcall input_box_key_down_00409660(Ref view, void*, DWORD key) {
    auto& box = input_box_state(view);
    const auto window = resolve_view_context_00406190(view, nullptr);
    const auto modifiers = field<DWORD, 0x18>(window);
    const bool extend = box.canSelect && (modifiers & 1u);
    const LONG length = input_box_text(input_box_value_00409c10(box)).length;
    switch (key) {
    case VK_RETURN:
        if (length) dispatch_view_event_00405d20(view, nullptr, 0x14, 0);
        return 1;
    case VK_UP:
    case VK_DOWN:
        navigate_input_history_004096e0(view, key == VK_UP);
        break;
    case VK_BACK:
    case VK_DELETE:
        delete_input_box_selection(view, key == VK_BACK);
        break;
    case VK_HOME:
        if (!extend) box.selectionEnd = 0;
        else if (!box.caretAtStart) box.selectionEnd = box.selectionStart;
        box.selectionStart = 0;
        box.caretAtStart = box.selectionEnd != 0;
        break;
    case VK_END:
        if (!extend) box.selectionStart = length;
        else if (box.caretAtStart) box.selectionStart = box.selectionEnd;
        box.selectionEnd = length;
        box.caretAtStart = 0;
        break;
    case VK_LEFT:
    case VK_RIGHT:
        if (!extend && box.selectionStart != box.selectionEnd) {
            if (key == VK_LEFT) box.selectionEnd = box.selectionStart;
            else box.selectionStart = box.selectionEnd;
        } else {
            const LONG caret = step_input_box_caret_004093f0(input_box_text(box.display), input_box_caret(box),
                                                            key == VK_LEFT, (modifiers & 4u) != 0);
            if (!extend) box.selectionStart = box.selectionEnd = caret;
            else (box.caretAtStart ? box.selectionStart : box.selectionEnd) = caret;
        }
        sort_input_box_selection(box);
        if (box.selectionStart == box.selectionEnd) box.caretAtStart = 0;
        break;
    default:
        return 0;
    }
    refresh_input_box_caret(view);
    return 1;
}

void __fastcall paint_input_box_00409d30(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto& box = input_box_state(view);
    const auto flags = field<DWORD, 0x20>(view);
    const bool disabled = (flags & 0x80u) != 0;
    const auto color = disabled ? box.disabledTextColor : box.textColor;
    paint_scroll_background_00423270(disabled ? box.disabledBackground : box.background, graphics, 0, 0,
        field<LONG, 0x18>(view), field<LONG, 0x1c>(view), box.scrollX, 0);

    const auto originalX = graphics->x, originalY = graphics->y;
    UpdaterCleanup origin{[&] { graphics->x = originalX; graphics->y = originalY; }};
    translate_container_graphics(graphics, box.insetX, box.insetY);
    push_container_clip(graphics, 0, 0, box.innerWidth, box.innerHeight);
    UpdaterCleanup clip{[&] { pop_container_clip(graphics); }};
    graphics->x = subtract_text_width(graphics->x, box.scrollX);
    if (graphics->font != box.font) {
        assign_reference(graphics->font, box.font);
        method<void (__thiscall*)(Ref, ImageDisplay*), 4>(box.font)(box.font, graphics->display);
    }
    const auto* display = &input_box_text(box.display);
    const auto draw = [&] {
        using Draw = void (__thiscall*)(Ref, ImageDisplay*, const WideText* const*, WORD, WORD, LONG, LONG);
        method<Draw, 8>(box.font)(box.font, graphics->display, &display, 0, display->length, graphics->x, graphics->y);
    };
    set_button_paint_color(graphics, color);
    draw();
    const LONG height = method<LONG (__thiscall*)(Ref), 0x14>(box.font)(box.font);
    if (!(flags & 0x10u) || (box.selectionStart == box.selectionEnd && !box.caretVisible)) return;

    const LONG x = input_box_prefix(box, box.selectionStart);
    if (box.selectionStart != box.selectionEnd) {
        const LONG width = input_box_measure(box, *display, box.selectionStart, box.selectionEnd - box.selectionStart);
        set_button_paint_color(graphics, box.selectionBackground);
        fill_scroll_rect(graphics, x, 0, width, height);
        const DWORD selectedColor = box.selectionColorMode == 0 ? color : box.selectionColorMode == 1 ? color ^ 0xffffffu :
                                     box.selectionColorMode == 2 ? box.selectionForeground : 0xffffffu;
        set_button_paint_color(graphics, selectedColor);
        {
            push_container_clip(graphics, x, 0, width, height);
            UpdaterCleanup selectionClip{[&] { pop_container_clip(graphics); }};
            draw();
        }
        if (box.caretVisible && !box.underlineCaret) {
            const LONG caret = box.caretAtStart ? x : x + width - 1;
            draw_button_edge(graphics, caret, 0, caret, height);
        }
    } else {
        if (box.underlineCaret) {
            const auto ch = box.selectionStart < display->length ? display->units[box.selectionStart] : L'M';
            draw_button_edge(graphics, x, height - 1, x + input_box_glyph_width(box, ch) - 1, height - 1);
        } else {
            draw_button_edge(graphics, x, 0, x, height);
        }
    }
}

// 0040C000 adds the two-layer recessed MS frame after the base editor paint.
void __fastcall paint_ms_input_box_0040d480(Ref view, void*, ImageGraphics* graphics) {
    const auto& scheme = scroll_widget_colors(view);
    paint_input_box_00409d30(view, nullptr, graphics);
    const auto width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    const LONG right = width - 1, bottom = height - 1;
    const LONG innerRight = width - 2, innerBottom = height - 2;
    set_button_paint_color(graphics, scheme.colors[0]);
    draw_button_rectangle<0x14>(graphics, width, height);
    set_button_paint_color(graphics, scheme.colors[2]);
    draw_button_edge(graphics, right, 0, right, bottom);
    draw_button_edge(graphics, 0, bottom, right, bottom);
    set_button_paint_color(graphics, scheme.colors[3]);
    draw_button_edge(graphics, 1, 1, innerRight, 1);
    draw_button_edge(graphics, 1, 1, 1, innerBottom);
    set_button_paint_color(graphics, scheme.colors[1]);
    draw_button_edge(graphics, innerRight, 1, innerRight, innerBottom);
    draw_button_edge(graphics, 1, innerBottom, innerRight, innerBottom);
}

// 004A8EA0 overrides only destruction and paint in 004A7970.
#define SIERRAUP_INPUT_BOX_SLOT(fn) reinterpret_cast<NativeMethod>(fn)
#define SIERRAUP_INPUT_BOX_SLOTS(deleter, paint) \
    SIERRAUP_INPUT_BOX_SLOT(deleter), \
    SIERRAUP_INPUT_BOX_SLOT(component_position_changed_004036a0), \
    SIERRAUP_INPUT_BOX_SLOT(resize_input_box_00408790), \
    SIERRAUP_INPUT_BOX_SLOT(component_apply_layout_004059f0), \
    SIERRAUP_INPUT_BOX_SLOT(component_needs_paint_00405a00), \
    SIERRAUP_INPUT_BOX_SLOT(component_restore_snapshot_00405a50), \
    SIERRAUP_INPUT_BOX_SLOT(paint), \
    SIERRAUP_INPUT_BOX_SLOT(component_accept_point_00405aa0), \
    SIERRAUP_INPUT_BOX_SLOT(component_enter_pointer_00405930), \
    SIERRAUP_INPUT_BOX_SLOT(input_box_mouse_leave_004089e0), \
    SIERRAUP_INPUT_BOX_SLOT(input_box_mouse_down_00408990), \
    SIERRAUP_INPUT_BOX_SLOT(input_box_mouse_up_004089d0), \
    SIERRAUP_INPUT_BOX_SLOT(component_ignore_two_00401e70), \
    SIERRAUP_INPUT_BOX_SLOT(input_box_mouse_drag_004089f0), \
    SIERRAUP_INPUT_BOX_SLOT(component_reject_three_00401e80), \
    SIERRAUP_INPUT_BOX_SLOT(base_manager_bounds_00401ee0), \
    SIERRAUP_INPUT_BOX_SLOT(tick_input_box_00408a10), \
    SIERRAUP_INPUT_BOX_SLOT(focus_input_box_004087d0), \
    SIERRAUP_INPUT_BOX_SLOT(unfocus_input_box_00408810), \
    SIERRAUP_INPUT_BOX_SLOT(input_box_character_00408e20), \
    SIERRAUP_INPUT_BOX_SLOT(input_box_key_down_00409660), \
    SIERRAUP_INPUT_BOX_SLOT(component_reject_one_00401ea0), \
    SIERRAUP_INPUT_BOX_SLOT(component_approve_00401eb0), \
    SIERRAUP_INPUT_BOX_SLOT(component_forward_bounds_00405b30), \
    SIERRAUP_INPUT_BOX_SLOT(component_invalidate_00405b60), \
    SIERRAUP_INPUT_BOX_SLOT(component_mark_dirty_00405c80), \
    SIERRAUP_INPUT_BOX_SLOT(component_attach_00405c10), \
    SIERRAUP_INPUT_BOX_SLOT(component_drop_snapshot_00405c60), \
    SIERRAUP_INPUT_BOX_SLOT(base_manager_bounds_00401ee0), \
    SIERRAUP_INPUT_BOX_SLOT(component_forward_cursor_004058b0), \
    SIERRAUP_INPUT_BOX_SLOT(component_event_00405ea0), \
    SIERRAUP_INPUT_BOX_SLOT(component_default_zero_00401ec0), \
    SIERRAUP_INPUT_BOX_SLOT(component_default_zero_00401ec0), \
    SIERRAUP_INPUT_BOX_SLOT(component_default_zero_00401ec0), \
    SIERRAUP_INPUT_BOX_SLOT(component_default_ffff_004010d0), \
    SIERRAUP_INPUT_BOX_SLOT(component_default_ffff_004010d0)

NativeMethod const input_box_vtable_004a7970[36]{
    SIERRAUP_INPUT_BOX_SLOTS(delete_input_box_00408560, paint_input_box_00409d30)
};

} // namespace

extern NativeMethod const ms_input_box_vtable_004a8ea0[36]{
    SIERRAUP_INPUT_BOX_SLOTS(delete_ms_input_box_00425f70, paint_ms_input_box_0040d480)
};
#undef SIERRAUP_INPUT_BOX_SLOTS
#undef SIERRAUP_INPUT_BOX_SLOT

Ref __fastcall construct_input_box_00408200(Ref view, void*) {
    initialize_root_handler(view);
    auto& box = *::new (&field<InputBoxState, 0x3c>(view)) InputBoxState{};
    field<NativeMethod const*, 0>(view) = input_box_vtable_004a7970;
    UpdaterCleanup cleanup{[&] { destroy_input_box_00408600(view); }};
    box.display = retain(get_command_seed());
    box.clearText = retain(get_command_seed());
    box.visibleTime = box.hiddenTime = 500;
    const ScopedCountedString name{[](CountedString& value) {
        value = {};
        fill_counted_text(value, "InputBox");
    }};
    box.font = retain(lookup_component_font_004061f0(view, nullptr, &name.value));
    set_view_flags_00405eb0(view, 8, true);
    const auto* colors = scroll_widget_colors(view).colors;
    box.background = {nullptr, colors[13], 0xffffffffu, 1, 0, nullptr};
    box.disabledBackground = {nullptr, colors[1], 0xffffffffu, 1, 0, nullptr};
    box.textColor = colors[14];
    box.disabledTextColor = colors[6];
    box.selectionBackground = colors[7];
    box.selectionForeground = colors[8];
    box.selectionColorMode = 2;
    box.canSelect = 1;
    box.historyLimit = 100;
    assign_reference(field<Ref, 0x34>(view), guarded_reference_004c8970);
    cleanup.dismiss();
    return view;
}
