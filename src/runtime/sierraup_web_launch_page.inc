namespace {

struct WebLaunchPage {
    alignas(4) std::byte container[0x94];
    Ref text, help, back, visit;
};
static_assert(sizeof(WebLaunchPage) == 0xa4 && offsetof(WebLaunchPage, text) == 0x94 &&
              offsetof(WebLaunchPage, help) == 0x98 && offsetof(WebLaunchPage, back) == 0x9c &&
              offsetof(WebLaunchPage, visit) == 0xa0);

void* __fastcall delete_web_launch_page_004591e0(Ref page, void*, unsigned flags);

// 00459B40 ignores the browser launch result, even when no patch is selected.
bool visit_host_on_press_00459b40(Ref page, const ComponentEvent& event) {
    if (event.code != 0xf) return false;
    if (const auto patch = context_004345e0()->selectedPatch) {
        const auto& url = field<CountedString, 0x40>(patch);
        sierra_pt::browseFromSierraUp(url.bytes ? std::string_view{url.bytes, url.length} : std::string_view{});
    }
    advance_update_control_00443050(field<Ref, 8>(page)); // Page 9 completes with -6.
    return true;
}


void __fastcall web_launch_page_event_00459b80(Ref page, void*, ComponentEvent* event) {
    const auto& children = field<WebLaunchPage, 0>(page);
    if (event->source == children.help &&
        handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event))) return;
    if (event->source == children.back && back_on_press_00461860(page, *event)) return;
    if (event->source == children.visit && visit_host_on_press_00459b40(page, *event)) return;
    component_event_00405ea0(page, nullptr, event);
}

void __fastcall activate_web_launch_back_0045fbb0(Ref page, void*) {
    const auto button = field<WebLaunchPage, 0>(page).back;
    method<Method, 0x90>(button)(button);
}

// Slot +0x60 is 00406D70, a direct jump to the shared 00405B60 implementation.
NativeMethod const web_launch_page_vtable_004a9654[46]{
    SIERRAUP_SCROLL_SLOTS(delete_web_launch_page_004591e0, container_resize_004067e0, container_paint_004068e0,
        container_button_down_00406c80, container_drag_00406c10, container_forward_wheel_00406bb0,
        container_set_cursor_00407690, web_launch_page_event_00459b80,
        container_child_visibility_004077f0, container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(activate_web_launch_back_0045fbb0),
    reinterpret_cast<NativeMethod>(activate_page_button_a0_0045fbc0),
};

void destroy_web_launch_page_00459200(Ref page) {
    const auto& children = field<WebLaunchPage, 0>(page);
    field<NativeMethod const*, 0>(page) = web_launch_page_vtable_004a9654;
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText text{children.text}, help{children.help}, back{children.back}, visit{children.visit};
}

void* __fastcall delete_web_launch_page_004591e0(Ref page, void*, unsigned flags) {
    destroy_web_launch_page_00459200(page);
    if (flags & 1u) crt_free_0048f17d(page); // Through 0048C050 in the stock binary.
    return page;
}

void build_web_launch_page_004592f0(Ref page) {
    auto& children = field<WebLaunchPage, 0>(page);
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
        {
            ScopedText caption{nullptr};
            reader.get_resource_text_0042f210(&caption.object, id);
            assign_reference(owner, allocate_view(0x7c, [&](void* storage) {
                return construct_ms_button_0040c600(static_cast<Ref>(storage), nullptr, &caption.object);
            }));
        }
        measure_about_control(owner);
    };

    ScopedText backgroundImage{nullptr};
    get_dialog_image_0042eb60(reader, &backgroundImage.object, 0x10cd);
    const ScopedText background{imageView(backgroundImage.object)};
    place(background.object, 3, page);
    makeButton(children.help, 0x100b);
    place(children.help, 0x9000, page, 10, -10);
    makeButton(children.visit, 0x100d);
    place(children.visit, 0xa000, page, -10, -10);
    makeButton(children.back, 0x100c);
    place(children.back, 0x8800, children.visit, -10);

    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, children.visit, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);

    ScopedText sideImage{nullptr};
    get_page_side_image_0042edf0(reader, &sideImage.object, 0x10cd);
    const ScopedText side{imageView(sideImage.object)};
    const ScopedText sidePoint{retain(allocate_view(0x3c, construct_about_layout_point))};
    const auto sideWidth = field<LONG, 0x18>(side.object);
    set_view_extent_004057f0(sidePoint.object, sideWidth ? sideWidth + 20 : 10,
                            field<LONG, 0x1c>(sidePoint.object), true);
    place(sidePoint.object, 0x5000, page);
    if (reader.flags10c) place(sidePoint.object, 0x40000, separator.object);
    else set_view_extent_004057f0(sidePoint.object, field<LONG, 0x18>(sidePoint.object),
                                 field<LONG, 0x1c>(side.object) + 19, true);
    register_about_point_004066b0(page, sidePoint.object);
    const ScopedText rule{retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
        return construct_center_layout(storage, sidePoint.object, side.object, true);
    }))};
    register_center_layout_00406750(page, rule.object);

    assign_reference(children.text, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, children.text, 0x10cf);
    set_scroll_insets_00412970(children.text, 3, 1, 2, 0);
    const ScopedText scroller{retain(allocate_view(0xb4, [&](void* storage) {
        return construct_ms_scroll_container_0040d4c0(static_cast<Ref>(storage), nullptr, children.text);
    }))};
    set_scroller_rules_00412d90(scroller.object, 0, 2);
    set_ms_scroll_container_frame_0040d860(scroller.object, 1);
    set_view_extent_004057f0(scroller.object, 10, 10, true);
    place(scroller.object, 0x4000, page, 0, 10);
    place(scroller.object, 0x400, sidePoint.object);
    place(scroller.object, 0x10000, children.visit);
    place(scroller.object, 0x40000, separator.object, 0, 0, 0, -10);
    for (const auto view : {background.object, side.object, scroller.object, separator.object,
                            children.help, children.back, children.visit}) {
        select_root_handler_00406e40(root, nullptr, view);
    }
    set_component_visible_00405ee0(children.help, page_help_callback(HelpPage::visitHost) != nullptr);
}

} // namespace

Ref __fastcall construct_web_launch_page_00459170(void* storage, void*) {
    auto& children = *::new (storage) WebLaunchPage;
    construct_root_view_00406210(storage); // 00483EF0 is the root plus an interim base table.
    const auto page = static_cast<Ref>(storage);
    children.text = children.help = children.back = children.visit = nullptr;
    field<NativeMethod const*, 0>(page) = web_launch_page_vtable_004a9654;
    UpdaterCleanup cleanup{[&] { destroy_web_launch_page_00459200(page); }};
    build_web_launch_page_004592f0(page);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_web_launch_page_00459a50(Ref page, void*, BYTE active) {
    set_component_visible_00405ee0(page, active);
    if (!active) return;
    auto& reader = *context_reader(context_004345e0());
    const auto& children = field<WebLaunchPage, 0>(page);
    ScopedText caption{nullptr};
    get_page_text_00430080(reader, &caption.object, 0x1005);
    clear_text_area_00415040(children.text, 0);
    append_text_area_00416c00(children.text, &caption.object, 0);
    set_scroll_horizontal_004128c0(children.text, 0);
    request_component_focus_00406100(children.visit);
}
