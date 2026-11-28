// Native InputBox providers used by the 0xe0 MSInputBox (004A8EA0).
Ref __fastcall construct_input_box_00408200(Ref, void*);
extern NativeMethod const ms_input_box_vtable_004a8ea0[36];

namespace {

struct ProxyPage {
    alignas(4) std::byte container[0x94];
    Ref text, useProxy, hostLabel, host, portLabel, port, help, cancel, ok;
};
static_assert(sizeof(ProxyPage) == 0xb8 && offsetof(ProxyPage, useProxy) == 0x98 &&
              offsetof(ProxyPage, host) == 0xa0 && offsetof(ProxyPage, port) == 0xa8 &&
              offsetof(ProxyPage, cancel) == 0xb0 && offsetof(ProxyPage, ok) == 0xb4);

CRITICAL_SECTION proxy_lock_004c9160;
BYTE proxy_read_attempted_004c91d3;

CRITICAL_SECTION& get_proxy_lock_0047edb0() {
    if (!(counted_guard_004c91d0 & 2)) {
        counted_guard_004c91d0 |= 2;
        InitializeCriticalSection(&proxy_lock_004c9160);
        crt_register_exit_0048c6ea([] { DeleteCriticalSection(&proxy_lock_004c9160); });
    }
    return proxy_lock_004c9160;
}

const char* proxy_file_path() {
    return proxy_file_name_004c91a8.bytes ? proxy_file_name_004c91a8.bytes : "";
}

// As in SierraPt, the file is one line of proxy text. A failed open retains the cache.
void read_proxy_file_0047ec00(bool force) {
    auto& lock = get_proxy_lock_0047edb0();
    EnterCriticalSection(&lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&lock); }};
    if (proxy_read_attempted_004c91d3 && !force) return;
    proxy_read_attempted_004c91d3 = 1;
    const auto file = open_stream_0048dac3(proxy_file_path(), "r");
    if (!file) return;
    char line[500];
    unsigned length = 0;
    const auto index = stream_lock_index(file);
    lock_stream(index, file);
    while (length < sizeof(line) - 1) {
        const int byte = --file->count >= 0 ? static_cast<BYTE>(*file->cursor++) : refill_stream_00491895(*file);
        if (byte == -1 || byte == '\n') break;
        line[length++] = static_cast<char>(byte);
    }
    unlock_stream(index, file);
    close_stream_0048d885(file);
    line[length] = '\0';
    const CountedString source{0, line, static_cast<DWORD>(std::strlen(line)), 0};
    assign_string_00404580(startup_text_004c9188, source, 0, 0xffffffffu);
}

const CountedString& get_proxy_address_0047ef20() {
    read_proxy_file_0047ec00(false);
    return startup_text_004c9188;
}

bool write_proxy_file_0047ee00(const CountedString& address) {
    auto& lock = get_proxy_lock_0047edb0();
    EnterCriticalSection(&lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&lock); }};
    assign_string_00404580(startup_text_004c9188, address, 0, 0xffffffffu);
    if (!address.length) {
        if (DeleteFileA(proxy_file_path())) return true;
        map_io_error_0049042e(GetLastError());
        return false;
    }
    const auto file = open_stream_0048dac3(proxy_file_path(), "w");
    if (!file) return false;
    const auto index = stream_lock_index(file);
    lock_stream(index, file);
    const auto put = [&](char ch) {
        if (--file->count < 0) return fill_output_byte_00491971(*file, ch);
        *file->cursor++ = ch;
        return static_cast<int>(static_cast<BYTE>(ch));
    };
    const char* next = address.bytes;
    while (*next && put(*next) != -1) ++next;
    if (!*next) put('\n');
    unlock_stream(index, file);
    close_stream_0048d885(file);
    return true;
}

bool proxy_selected(const ProxyPage& page) {
    return (button_flags(page.useProxy) & ButtonSelected) != 0;
}

void update_proxy_fields_004664e0(Ref page) {
    const auto& children = field<ProxyPage, 0>(page);
    const auto enabled = proxy_selected(children);
    for (const auto view : {children.hostLabel, children.host, children.portLabel, children.port})
        set_scroll_component_enabled_00405f30(view, enabled);
}

// 00409C50 updates the visible text (and the clear text for password inputs).
void set_proxy_input_text_00409c20(Ref editor, Ref text) {
    auto& display = field<Ref, 0x3c>(editor);
    if (const BYTE mask = field<BYTE, 0x44>(editor)) {
        assign_reference(field<Ref, 0x40>(editor), text);
        const auto length = field<WORD, 0xc>(text);
        detach_shared_text(display);
        auto& masked = field<WideText, 0>(display);
        reserve_wide_text(masked, length);
        masked.length = length;
        std::fill_n(masked.units, length, static_cast<wchar_t>(mask));
        masked.units[length] = 0;
    } else {
        assign_reference(display, text);
    }
    dispatch_view_event_00405d20(editor, nullptr, 0x15, 0);
    field<DWORD, 0x70>(editor) = field<DWORD, 0x6c>(editor) = 0;

    // 00408C20 brings the new caret into the horizontal viewport.
    const auto font = field<Ref, 0x90>(editor);
    using Measure = LONG (__thiscall*)(Ref, Ref*, DWORD, DWORD);
    using GlyphWidth = LONG (__thiscall*)(Ref, DWORD);
    const auto caret = method<Measure, 0xc>(font)(font, &display, 0, 0);
    const auto glyph = method<GlyphWidth, 0x10>(font)(font, 'M');
    auto& offset = field<LONG, 0x74>(editor);
    if (caret < offset) offset = (std::max)(0L, caret - glyph * 10);
    const auto width = field<LONG, 0xb0>(editor);
    if (width && caret != offset && width <= caret - offset) offset = caret + glyph - width;
    method<Method, 0x60>(editor)(editor);
}

void load_proxy_fields_004651d0(const ProxyPage& page) {
    read_proxy_file_0047ec00(true);
    const ScopedCountedString address{[&](CountedString& value) {
        copy_resource_context_string(value, get_proxy_address_0047ef20());
    }};
    const auto setText = [](Ref editor, const char* bytes, DWORD length) {
        const CountedString source{0, const_cast<char*>(bytes), length, 0};
        const ScopedText text{retain(allocate_view(0x10, [&](void* storage) {
            return construct_counted_text_0041bac0(storage, source);
        }))};
        set_proxy_input_text_00409c20(editor, text.object);
    };
    select_button_004051d0(page.useProxy, address.value.length != 0);
    if (!address.value.length) {
        setText(page.host, "", 0);
        setText(page.port, "", 0);
        return;
    }
    const auto* const bytes = address.value.bytes;
    DWORD index = address.value.length;
    while (index && bytes[index - 1] != ':') --index;
    // The native split narrows the last-colon index to a signed byte before testing it.
    const int split = index ? static_cast<signed char>(index - 1) : -1;
    if (split == -1) {
        setText(page.host, bytes, address.value.length);
        setText(page.port, "80", 2);
        return;
    }
    const auto offset = static_cast<DWORD>(split);
    if (offset > address.value.length) throw_string_position_0048c119();
    setText(page.host, bytes, offset);
    setText(page.port, bytes + offset + 1, address.value.length - offset - 1);
}

Ref proxy_input_text_00409c10(Ref input) {
    return field<BYTE, 0x44>(input) ? field<Ref, 0x40>(input) : field<Ref, 0x3c>(input);
}

void save_proxy_fields_00465570(const ProxyPage& page) {
    const bool enabled = proxy_selected(page);
    const ScopedCountedString host{[&](CountedString& value) {
        value = {};
        if (enabled) copy_text_bytes_0041c0d0(proxy_input_text_00409c10(page.host), &value);
    }};
    const ScopedCountedString port{[&](CountedString& value) {
        value = {};
        if (enabled) copy_text_bytes_0041c0d0(proxy_input_text_00409c10(page.port), &value);
    }};
    if (!port.value.length) {
        write_proxy_file_0047ee00(host.value);
        return;
    }
    const ScopedCountedString address{[&](CountedString& value) {
        value = {};
        const auto length = host.value.length + 1 + port.value.length;
        grow_counted_string(value, length);
        if (host.value.length) std::memcpy(value.bytes, host.value.bytes, host.value.length);
        value.bytes[host.value.length] = ':';
        std::memcpy(value.bytes + host.value.length + 1, port.value.bytes, port.value.length);
        value.bytes[length] = '\0';
        value.length = length;
    }};
    write_proxy_file_0047ee00(address.value);
}

void __fastcall paint_proxy_checkbox_0040cd40(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto* const scheme = button_color_scheme(view);
    const auto color = [&](unsigned index) { set_button_paint_color(graphics, scheme->colors[index]); };
    const auto edge = [&](LONG x1, LONG y1, LONG x2, LONG y2) {
        draw_button_edge(graphics, x1, y1, x2, y2);
    };
    color(1);
    const auto height = field<LONG, 0x1c>(view);
    if (!field<BYTE, 0x74>(view)) draw_button_rectangle<0x1c>(graphics, field<LONG, 0x18>(view), height);
    const auto top = field<BYTE, 0x6b>(view);
    const auto space = height - top - field<BYTE, 0x6c>(view) - 13;
    const auto alignment = field<BYTE, 0x69>(view);
    const auto shift = top + (alignment == 1 ? space / 2 : alignment == 2 ? space : 0);
    graphics->y = add_text_width(graphics->y, shift);
    color(button_flags(view) & ButtonPressed ? 1 : 13);
    draw_button_rectangle<0x1c>(graphics, 13, 13);
    color(3); edge(0, 0, 12, 0); edge(0, 0, 0, 12);
    color(2); edge(12, 0, 12, 12); edge(0, 12, 12, 12);
    color(0); edge(1, 1, 11, 1); edge(1, 1, 1, 11);
    color(1); edge(11, 1, 11, 11); edge(1, 11, 11, 11);
    if (button_flags(view) & ButtonSelected) {
        color(14);
        for (LONG x = 3; x < 6; ++x) edge(x, x + 2, x, x + 4);
        for (LONG x = 6; x < 10; ++x) edge(x, 12 - x, x, 14 - x);
    }
    graphics->y = subtract_text_width(graphics->y, shift);
    paint_ms_button_text_0040c430(view, nullptr, graphics, 0, 0, scheme);
}

extern NativeMethod const proxy_checkbox_vtable_004a7dcc[38];

Ref __fastcall delete_proxy_checkbox_0040cd10(Ref view, void*, unsigned flags) {
    field<NativeMethod const*, 0>(view) = proxy_checkbox_vtable_004a7dcc;
    return delete_ms_button_base_0040c280(view, nullptr, flags);
}

NativeMethod const proxy_checkbox_vtable_004a7dcc[38]{
    reinterpret_cast<NativeMethod>(delete_proxy_checkbox_0040cd10),
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),
    reinterpret_cast<NativeMethod>(resize_ms_button_base_0040c400),
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0),
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00),
    reinterpret_cast<NativeMethod>(component_restore_snapshot_00405a50),
    reinterpret_cast<NativeMethod>(paint_proxy_checkbox_0040cd40),
    reinterpret_cast<NativeMethod>(component_accept_point_00405aa0),
    reinterpret_cast<NativeMethod>(button_enter_00405270),
    reinterpret_cast<NativeMethod>(button_leave_004052e0),
    reinterpret_cast<NativeMethod>(button_down_004052a0),
    reinterpret_cast<NativeMethod>(button_up_004052c0),
    reinterpret_cast<NativeMethod>(component_ignore_two_00401e70),
    reinterpret_cast<NativeMethod>(button_drag_00405410),
    reinterpret_cast<NativeMethod>(component_reject_three_00401e80),
    reinterpret_cast<NativeMethod>(tick_button_tooltip_004055b0),
    reinterpret_cast<NativeMethod>(repeat_button_00405580),
    reinterpret_cast<NativeMethod>(button_gain_focus_00405470),
    reinterpret_cast<NativeMethod>(button_lose_focus_00405490),
    reinterpret_cast<NativeMethod>(component_reject_one_00401ea0),
    reinterpret_cast<NativeMethod>(button_key_down_004054c0),
    reinterpret_cast<NativeMethod>(button_key_up_00405560),
    reinterpret_cast<NativeMethod>(component_approve_00401eb0),
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30),
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60),
    reinterpret_cast<NativeMethod>(component_mark_dirty_00405c80),
    reinterpret_cast<NativeMethod>(attach_button_004050a0),
    reinterpret_cast<NativeMethod>(component_drop_snapshot_00405c60),
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0),
    reinterpret_cast<NativeMethod>(component_forward_cursor_004058b0),
    reinterpret_cast<NativeMethod>(component_event_00405ea0),
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),
    reinterpret_cast<NativeMethod>(activate_button_00405110),
    reinterpret_cast<NativeMethod>(measure_ms_button_base_0040c2b0),
};

Ref construct_proxy_checkbox_0040ccc0(void* storage) {
    const auto view = static_cast<Ref>(storage);
    construct_ms_button_base_0040c0f0(view);
    UpdaterCleanup base{[&] { destroy_ms_button_base_0040c300(view); }};
    field<NativeMethod const*, 0>(view) = proxy_checkbox_vtable_004a7dcc;
    field<BYTE, 0x68>(view) = 0;
    field<DWORD, 0x64>(view) = button_color_scheme(view)->colors[14];
    field<BYTE, 0x6a>(view) = 2;
    field<BYTE, 0x6d>(view) = 17;
    set_view_flags_00405eb0(view, 8, true);
    base.dismiss();
    return view;
}

struct ProxyLabelLayout {
    NativeMethod const* table;
    LONG references;
    Ref host;
    LONG gap;
    UpdaterList<CenterLayoutNode> labels;
};
static_assert(sizeof(ProxyLabelLayout) == 0x1c && offsetof(ProxyLabelLayout, labels) == 0x10);

void* __fastcall delete_proxy_label_layout_00466440(ProxyLabelLayout* rule, void*, unsigned flags) {
    clear_updater_list(rule->labels, [](CenterLayoutNode&) {});
    free_updater_list_head(rule->labels);
    rule->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(rule);
    return rule;
}

void __fastcall apply_proxy_label_layout_00424310(ProxyLabelLayout* rule, void*, Ref) {
    LONG right = 0;
    const auto* const head = rule->labels.head;
    for (auto* node = head->next; node != head; node = node->next) {
        const auto& bounds = field<RECT, 0x10>(node->child);
        right = (std::max)(right, add_text_width(bounds.left, bounds.right));
    }
    set_view_position_004057b0(rule->host, add_text_width(right, rule->gap), field<LONG, 0x14>(rule->host), true);
}

NativeMethod const proxy_label_layout_vtable_004a9d60[]{
    reinterpret_cast<NativeMethod>(delete_proxy_label_layout_00466440),
    reinterpret_cast<NativeMethod>(apply_proxy_label_layout_00424310),
    reinterpret_cast<NativeMethod>(component_reject_one_00401ea0),
};

void __fastcall proxy_page_event_00466650(Ref page, void*, ComponentEvent* event) {
    const auto& children = field<ProxyPage, 0>(page);
    if (event->source == children.useProxy && event->code == 0xf) { // 00466600
        update_proxy_fields_004664e0(page);
        return;
    }
    if (event->source == children.help &&
        handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event))) return;
    if (event->source == children.cancel && back_on_press_00461860(page, *event)) return;
    if (event->source == children.ok && event->code == 0xf) { // 00466620
        save_proxy_fields_00465570(children);
        retreat_update_control_00443140(field<Ref, 8>(page));
        return;
    }
    component_event_00405ea0(page, nullptr, event);
}

void __fastcall activate_proxy_cancel_00459ff0(Ref page, void*) { fire_button(field<ProxyPage, 0>(page).cancel); }
void __fastcall activate_proxy_ok_00465010(Ref page, void*) { fire_button(field<ProxyPage, 0>(page).ok); }
void* __fastcall delete_proxy_page_00465020(Ref page, void*, unsigned flags);
void __fastcall build_proxy_page_004657b0(Ref page);

NativeMethod const proxy_page_vtable_004a9ca0[47]{
    SIERRAUP_SCROLL_SLOTS(delete_proxy_page_00465020, container_resize_004067e0, container_paint_004068e0,
        container_button_down_00406c80, container_drag_00406c10, container_forward_wheel_00406bb0,
        container_set_cursor_00407690, proxy_page_event_00466650, container_child_visibility_004077f0,
        container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(activate_proxy_cancel_00459ff0),
    reinterpret_cast<NativeMethod>(activate_proxy_ok_00465010),
    reinterpret_cast<NativeMethod>(build_proxy_page_004657b0),
};

void destroy_proxy_page_00465040(Ref page) {
    field<NativeMethod const*, 0>(page) = proxy_page_vtable_004a9ca0;
    const auto& children = field<ProxyPage, 0>(page);
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText text{children.text}, useProxy{children.useProxy}, hostLabel{children.hostLabel},
        host{children.host}, portLabel{children.portLabel}, port{children.port}, help{children.help},
        cancel{children.cancel}, ok{children.ok};
}

void* __fastcall delete_proxy_page_00465020(Ref page, void*, unsigned flags) {
    destroy_proxy_page_00465040(page);
    if (flags & 1u) crt_free_0048f17d(page);
    return page;
}

void __fastcall build_proxy_page_004657b0(Ref page) {
    auto& children = field<ProxyPage, 0>(page);
    auto& reader = *context_reader(context_004345e0());
    resolve_view_context_00406190(page, nullptr);
    auto* const root = reinterpret_cast<RootView*>(page);
    const auto place = [&](Ref view, DWORD mode, Ref relative, LONG x = 0, LONG y = 0, LONG w = 0, LONG h = 0) {
        insert_root_handler_004066d0(root, nullptr, view, mode, reinterpret_cast<RootView*>(relative), x, y, w, h);
    };
    const auto imageView = [](Ref image) {
        return retain(allocate_view(0x44, [&](void* storage) {
            return construct_tiled_image_view_00413aa0(static_cast<Ref>(storage), image, 1);
        }));
    };
    const auto makeButton = [&](Ref& owner, DWORD id) {
        ScopedText caption{nullptr};
        reader.get_resource_text_0042f210(&caption.object, id);
        assign_reference(owner, allocate_view(0x7c, [&](void* storage) {
            return construct_ms_button_0040c600(static_cast<Ref>(storage), nullptr, &caption.object);
        }));
        measure_about_control(owner);
    };
    const auto makeLabel = [&](Ref& owner, DWORD id) {
        assign_reference(owner, allocate_view(0x78, [&](void* storage) {
            return construct_ms_label_0040cf70(static_cast<Ref>(storage), nullptr);
        }));
        set_motd_button_text(reader, owner, id);
        measure_about_control(owner);
        field<BYTE, 0x74>(owner) = 1;
        set_view_flags_00405eb0(owner, 0x100, true);
    };
    const auto makeInput = [&](Ref& owner) {
        assign_reference(owner, allocate_view(0xe0, [](void* storage) {
            const auto view = construct_input_box_00408200(static_cast<Ref>(storage), nullptr);
            field<NativeMethod const*, 0>(view) = ms_input_box_vtable_004a8ea0;
            return view;
        }));
    };

    ScopedText backdropImage{nullptr};
    get_dialog_image_0042eb60(reader, &backdropImage.object, 0x76d);
    const ScopedText backdrop{imageView(backdropImage.object)};
    place(backdrop.object, 3, page);
    makeButton(children.help, 0x6ae);
    place(children.help, 0x9000, page, 10, -10);
    makeButton(children.ok, 0x44e);
    place(children.ok, 0xa000, page, -10, -10);
    makeButton(children.cancel, 0x44f);
    place(children.cancel, 0x8800, children.ok, -10);

    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, children.ok, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);

    ScopedText sideImage{nullptr};
    get_page_side_image_0042edf0(reader, &sideImage.object, 0x76e);
    const ScopedText side{imageView(sideImage.object)};
    const ScopedText sidePoint{retain(allocate_view(0x3c, construct_about_layout_point))};
    const auto width = field<LONG, 0x18>(side.object);
    set_view_extent_004057f0(sidePoint.object, width ? width + 20 : 10, 0, true);
    place(sidePoint.object, 0x5000, page);
    if (reader.flags10c) place(sidePoint.object, 0x40000, separator.object);
    else set_view_extent_004057f0(sidePoint.object, field<LONG, 0x18>(sidePoint.object),
                                  field<LONG, 0x1c>(side.object) + 19, true);
    register_about_point_004066b0(page, sidePoint.object);
    const ScopedText center{retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
        return construct_center_layout(storage, sidePoint.object, side.object, true);
    }))};
    register_center_layout_00406750(page, center.object);

    makeLabel(children.portLabel, 0x6ad);
    place(children.portLabel, 0x400, sidePoint.object, 10);
    makeLabel(children.hostLabel, 0x6ac);
    place(children.hostLabel, 0x400, sidePoint.object, 10);
    makeInput(children.port);
    place(children.port, 2, children.hostLabel, 0, 0, 0, 8);
    place(children.port, 0x100, separator.object, 0, -10);
    place(children.port, 0x10000, children.ok, 0, 0, -10);
    makeInput(children.host);
    place(children.host, 2, children.port);
    place(children.host, 0x100, children.port, 0, -4);
    place(children.host, 0x10000, children.port);

    const ScopedText labels{retain(allocate_view(sizeof(ProxyLabelLayout), [&](void* storage) {
        auto& rule = *::new (storage) ProxyLabelLayout{proxy_label_layout_vtable_004a9d60, 0, children.host, 6, {}};
        construct_updater_list(rule.labels, 0);
        return static_cast<Ref>(storage);
    }))};
    auto& list = field<ProxyLabelLayout, 0>(labels.object).labels;
    append_layout_child(list, children.hostLabel);
    append_layout_child(list, children.portLabel);
    register_center_layout_00406750(page, labels.object);
    place(children.port, 0x1000, children.host);
    place(children.hostLabel, 0x4000, children.host, 0, 3);
    place(children.portLabel, 0x4000, children.port, 0, 3);

    assign_reference(children.useProxy, allocate_view(0x78, construct_proxy_checkbox_0040ccc0));
    ++field<BYTE, 0x6d>(children.useProxy);
    set_motd_button_text(reader, children.useProxy, 0x6ab);
    measure_about_control(children.useProxy);
    set_view_flags_00405eb0(children.useProxy, 0x100, true);
    field<BYTE, 0x74>(children.useProxy) = 1;
    place(children.useProxy, 0x100, children.host, 0, -4);
    place(children.useProxy, 0x400, sidePoint.object);

    assign_reference(children.text, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, children.text, 0x76f);
    set_scroll_insets_00412970(children.text, 3, 1, 2, 0);
    const ScopedText scroller{retain(allocate_view(0xb4, [&](void* storage) {
        return construct_ms_scroll_container_0040d4c0(static_cast<Ref>(storage), nullptr, children.text);
    }))};
    set_scroller_rules_00412d90(scroller.object, 0, 2);
    set_ms_scroll_container_frame_0040d860(scroller.object, 1);
    set_view_extent_004057f0(scroller.object, 10, 10, true);
    place(scroller.object, 0x4000, page, 0, 10);
    place(scroller.object, 0x400, sidePoint.object);
    place(scroller.object, 0x10000, children.ok);
    place(scroller.object, 0x40000, children.useProxy, 0, 0, 0, -10);
    for (const auto view : {backdrop.object, side.object, scroller.object, children.useProxy, children.hostLabel,
                            children.host, children.portLabel, children.port, separator.object, children.help,
                            children.cancel, children.ok})
        select_root_handler_00406e40(root, nullptr, view);
    load_proxy_fields_004651d0(children);
    set_component_visible_00405ee0(children.help, page_help_callback(HelpPage::proxy) != nullptr);
    update_proxy_fields_004664e0(page);
}

} // namespace

Ref __fastcall construct_proxy_page_00464f80(void* storage, void*) {
    ::new (storage) ProxyPage{};
    construct_root_view_00406210(storage);
    const auto page = static_cast<Ref>(storage);
    field<NativeMethod const*, 0>(page) = proxy_page_vtable_004a9ca0;
    UpdaterCleanup cleanup{[&] { destroy_proxy_page_00465040(page); }};
    build_proxy_page_004657b0(page);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_proxy_page_00466530(Ref page, void*, BYTE active) {
    set_component_visible_00405ee0(page, active);
    if (!active) return;
    const auto& children = field<ProxyPage, 0>(page);
    ScopedText caption{nullptr};
    get_page_text_00430080(*context_reader(context_004345e0()), &caption.object, 0x6a5);
    clear_text_area_00415040(children.text, 0);
    append_text_area_00416c00(children.text, &caption.object, 0);
    set_scroll_horizontal_004128c0(children.text, 0);
    request_component_focus_00406100(children.ok);
}
