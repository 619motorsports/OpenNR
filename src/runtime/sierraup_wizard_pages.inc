// 00482D80 returns literals for known codes and reuses one buffer for other codes.
const char* __cdecl transport_status_name_00482d80(int status) {
    switch (status) {
    case -2816: return "WS_DBProxyServ_ValidNotLatest";
    case -2815: return "WS_DBProxyServ_OutOfDateNoUpdate";
    case -2814: return "WS_DBProxyServ_OutOfDate";
    case -2813: return "WS_DBProxyServ_ItemHasDependencies";
    }
    if (const auto* const name = find_won_status_name(status)) return name;
    static char unknown[48]; // 004C91D8
    wsprintfA(unknown, status >= -2999 && status <= -2900 ? "DBProxyServ_GameSpecificError%d" : "%d", status);
    return unknown;
}

namespace {

// 004424E0 either returns through the controller callback or closes its window.
void finish_update_control_004424e0(Ref control, int result) {
    using Finish = void (__cdecl*)(int);
    if (const auto callback = field<Finish, 0xc0>(control)) {
        callback(result);
    } else {
        activate_window_view_0041e080(resolve_view_context_00406190(control, nullptr), nullptr);
    }
}

// 00443050, in controller page order.
void advance_update_control_00443050(Ref control) {
    const auto* const context = context_004345e0();
    DWORD next;
    switch (field<DWORD, 0x94>(control)) {
    case 1: next = 3; break;
    case 2: next = field<DWORD, 0x98>(control); break;
    case 3: next = 4; break;
    case 4:
        if (!field<void*, 0x134>(control)) {
            finish_update_control_004424e0(control, 0);
            return;
        }
        next = context->selectedPatchFlags[1] ? 5 : 7;
        break;
    case 5: case 6: next = 7; break;
    case 7: {
        const auto patch = context->selectedPatch;
        next = patch && field<BYTE, 0x70>(patch) ? 9 : 8;
        break;
    }
    case 8: {
        const auto result = field<int, 0xc8>(control);
        if (result != 6) {
            finish_update_control_004424e0(control, result);
            return;
        }
        next = 3;
        break;
    }
    case 9: finish_update_control_004424e0(control, -6); return;
    default: return;
    }
    select_update_control_page_00442f80(control, next);
}

// 00443140 dispatches on the controller's current page, not on the event source.
void retreat_update_control_00443140(Ref control) {
    DWORD previous;
    switch (field<DWORD, 0x94>(control)) {
    case 1: finish_update_control_004424e0(control, -2); return;
    case 2: previous = field<DWORD, 0x98>(control); break;
    case 3: previous = 1; break;
    case 4: case 5: previous = 3; break;
    case 6: previous = 5; break;
    case 7: previous = context_004345e0()->selectedPatchFlags[1] ? 5 : 4; break;
    case 8: case 9: previous = 7; break;
    default: return;
    }
    select_update_control_page_00442f80(control, previous);
}

bool back_on_press_00461860(Ref page, const ComponentEvent& event) {
    if (event.code != 0xf) return false;
    retreat_update_control_00443140(field<Ref, 8>(page));
    return true;
}

struct WelcomePage {
    alignas(4) std::byte container[0x94];
    Ref text, proxy, help, cancel, next;
};
static_assert(sizeof(WelcomePage) == 0xa8 && offsetof(WelcomePage, text) == 0x94 &&
              offsetof(WelcomePage, help) == 0x9c && offsetof(WelcomePage, next) == 0xa4);

void destroy_welcome_page_00466790(Ref page) {
    auto& children = field<WelcomePage, 0>(page);
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText text{children.text}, proxy{children.proxy}, help{children.help},
        cancel{children.cancel}, next{children.next};
}

void* __fastcall delete_welcome_page_00466770(Ref page, void*, unsigned flags) {
    destroy_welcome_page_00466790(page);
    if (flags & 1u) crt_free_0048f17d(page);
    return page;
}

void __fastcall welcome_page_event_00467420(Ref page, void*, ComponentEvent* event) {
    const auto& children = field<WelcomePage, 0>(page);
    if (event->code == 0xf) {
        if (event->source == children.help && handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event)))
            return;
        if (event->source == children.cancel) {
            activate_window_view_0041e080(resolve_view_context_00406190(page, nullptr), nullptr);
            return;
        }
        if (event->source == children.next) {
            if (const auto control = field<Ref, 8>(page)) advance_update_control_00443050(control);
            return;
        }
        if (event->source == children.proxy) {
            if (const auto control = field<Ref, 8>(page)) select_update_control_page_00442f80(control, 2);
            return;
        }
    }
    component_event_00405ea0(page, nullptr, event);
}

void __fastcall activate_page_button_a0_0045fbc0(Ref page, void*) {
    const auto button = field<Ref, 0xa0>(page);
    method<Method, 0x90>(button)(button);
}

void __fastcall activate_page_button_a4_004619c0(Ref page, void*) {
    const auto button = field<Ref, 0xa4>(page);
    method<Method, 0x90>(button)(button);
}

NativeMethod const welcome_page_vtable_004a9d70[46]{
    SIERRAUP_SCROLL_SLOTS(delete_welcome_page_00466770, container_resize_004067e0, container_paint_004068e0,
        container_button_down_00406c80, container_drag_00406c10, container_forward_wheel_00406bb0,
        container_set_cursor_00407690, welcome_page_event_00467420,
        container_child_visibility_004077f0, container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(activate_page_button_a0_0045fbc0),
    reinterpret_cast<NativeMethod>(activate_page_button_a4_004619c0),
};

// 004668A0. Layout rules borrow the views; the child and point lists own them.
void build_welcome_page_004668a0(Ref page) {
    auto& children = field<WelcomePage, 0>(page);
    auto& reader = *context_reader(context_004345e0());
    auto* const root = reinterpret_cast<RootView*>(page);
    const auto place = [&](Ref view, DWORD mode, Ref relative, LONG x = 0, LONG y = 0, LONG w = 0, LONG h = 0) {
        insert_root_handler_004066d0(root, nullptr, view, mode, reinterpret_cast<RootView*>(relative), x, y, w, h);
    };
    const auto imageView = [](Ref image, BYTE tiled) {
        return retain(allocate_view(0x44, [&](void* storage) {
            return construct_tiled_image_view_00413aa0(static_cast<Ref>(storage), image, tiled);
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
    const auto center = [&](Ref point, Ref view) {
        register_about_point_004066b0(page, point);
        const ScopedText rule{retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
            return construct_center_layout(storage, point, view, true);
        }))};
        register_center_layout_00406750(page, rule.object);
    };

    ScopedText image{nullptr};
    get_dialog_image_0042eb60(reader, &image.object, 0xd49);
    const ScopedText background{imageView(image.object, 1)};
    place(background.object, 3, page);
    makeButton(children.help, 0xc83);
    place(children.help, 0x9000, page, 10, -10);
    makeButton(children.next, 0xc80);
    place(children.next, 0xa000, page, -10, -10);
    makeButton(children.cancel, 0xc81);
    place(children.cancel, 0x8800, children.next, -10);
    makeButton(children.proxy, 0xc82);
    place(children.proxy, 0x8800, children.cancel, -10);

    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, children.next, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);

    release(std::exchange(image.object, nullptr));
    get_page_side_image_0042edf0(reader, &image.object, 0xd4b);
    const ScopedText side{imageView(image.object, 1)};
    const ScopedText sidePoint{retain(allocate_view(0x3c, construct_about_layout_point))};
    const auto sideWidth = field<LONG, 0x18>(side.object);
    set_view_extent_004057f0(sidePoint.object, sideWidth ? sideWidth + 20 : 10, 0, true);
    place(sidePoint.object, 0x5000, page);
    if (reader.flags10c) place(sidePoint.object, 0x40000, separator.object);
    else set_view_extent_004057f0(sidePoint.object, field<LONG, 0x18>(sidePoint.object),
                                  field<LONG, 0x1c>(side.object) + 19, true);
    center(sidePoint.object, side.object);

    release(std::exchange(image.object, nullptr));
    get_about_logo_0042f040(reader, &image.object);
    const ScopedText logo{imageView(image.object, 0)};
    const ScopedText logoPoint{retain(allocate_view(0x3c, construct_about_layout_point))};
    const auto logoHeight = field<LONG, 0x1c>(logo.object);
    set_view_extent_004057f0(logoPoint.object, 0, logoHeight ? logoHeight + 20 : 10, true);
    place(logoPoint.object, 0x4000, page);
    place(logoPoint.object, 0x400, sidePoint.object);
    place(logoPoint.object, 0x10000, children.next);
    center(logoPoint.object, logo.object);

    assign_reference(children.text, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, children.text, 0xd4c);
    set_scroll_insets_00412970(children.text, 3, 1, 2, 0);
    const ScopedText scroller{retain(allocate_view(0xb4, [&](void* storage) {
        return construct_ms_scroll_container_0040d4c0(static_cast<Ref>(storage), nullptr, children.text);
    }))};
    set_scroller_rules_00412d90(scroller.object, 0, 2);
    set_ms_scroll_container_frame_0040d860(scroller.object, 1);
    set_view_extent_004057f0(scroller.object, 10, 10, true);
    place(scroller.object, 0x200, logoPoint.object);
    place(scroller.object, 0x400, sidePoint.object);
    place(scroller.object, 0x10000, children.next);
    place(scroller.object, 0x40000, separator.object, 0, 0, 0, -10);
    for (const auto view : {background.object, side.object, logo.object, scroller.object, separator.object,
                            children.help, children.proxy, children.cancel, children.next}) {
        select_root_handler_00406e40(root, nullptr, view);
    }
    set_component_visible_00405ee0(children.help, page_help_callback(HelpPage::welcome) != nullptr);
}

} // namespace

Ref __fastcall construct_welcome_page_00466700(void* storage, void*) {
    auto& children = *::new (storage) WelcomePage;
    construct_root_view_00406210(storage);
    const auto page = static_cast<Ref>(storage);
    children.text = children.proxy = children.help = children.cancel = children.next = nullptr;
    field<NativeMethod const*, 0>(page) = welcome_page_vtable_004a9d70;
    UpdaterCleanup cleanup{[&] { destroy_welcome_page_00466790(page); }};
    build_welcome_page_004668a0(page);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_welcome_page_004672e0(Ref page, void*, BYTE active) {
    set_component_visible_00405ee0(page, active);
    if (!active) return;
    auto& reader = *context_reader(context_004345e0());
    const auto& children = field<WelcomePage, 0>(page);
    ScopedText caption{nullptr};
    get_page_text_00430080(reader, &caption.object, 0xc85);
    clear_text_area_00415040(children.text, 0);
    append_text_area_00416c00(children.text, &caption.object, 0);
    set_scroll_horizontal_004128c0(children.text, 0);
    request_component_focus_00406100(children.next);
}
