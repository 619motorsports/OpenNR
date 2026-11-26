namespace {

struct OptionalPatchPage {
    alignas(4) std::byte container[0x94];
    Ref text, details, help, back, next;
};
static_assert(sizeof(OptionalPatchPage) == 0xa8 && offsetof(OptionalPatchPage, text) == 0x94 &&
              offsetof(OptionalPatchPage, details) == 0x98 && offsetof(OptionalPatchPage, help) == 0x9c &&
              offsetof(OptionalPatchPage, back) == 0xa0 && offsetof(OptionalPatchPage, next) == 0xa4);

void destroy_optional_patch_page_004619f0(Ref page) {
    const auto& children = field<OptionalPatchPage, 0>(page);
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText text{children.text}, details{children.details}, help{children.help},
        back{children.back}, next{children.next};
}

void* __fastcall delete_optional_patch_page_004619d0(Ref page, void*, unsigned flags) {
    destroy_optional_patch_page_004619f0(page);
    if (flags & 1u) crt_free_0048f17d(page);
    return page;
}

void __fastcall optional_patch_page_event_00462610(Ref page, void*, ComponentEvent* event) {
    const auto& children = field<OptionalPatchPage, 0>(page);
    if (event->code == 0xf) {
        if (event->source == children.help && handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event)))
            return;
        const auto control = field<Ref, 8>(page);
        if (event->source == children.back) { // 00461860 -> 00443140, page 5 goes back to page 3.
            if (control) select_update_control_page_00442f80(control, 3);
            return;
        }
        if (event->source == children.next) { // 00461880
            if (control) advance_update_control_00443050(control);
            return;
        }
        if (event->source == children.details) { // 004625F0
            if (control) select_update_control_page_00442f80(control, 6);
            return;
        }
    }
    component_event_00405ea0(page, nullptr, event);
}

void __fastcall activate_optional_patch_back_0045fbc0(Ref page, void*) {
    const auto button = field<OptionalPatchPage, 0>(page).back;
    method<Method, 0x90>(button)(button);
}

void __fastcall activate_optional_patch_next_004619c0(Ref page, void*) {
    const auto button = field<OptionalPatchPage, 0>(page).next;
    method<Method, 0x90>(button)(button);
}

NativeMethod const optional_patch_page_vtable_004a9a50[46]{
    SIERRAUP_SCROLL_SLOTS(delete_optional_patch_page_004619d0, container_resize_004067e0,
        container_paint_004068e0, container_button_down_00406c80, container_drag_00406c10,
        container_forward_wheel_00406bb0, container_set_cursor_00407690, optional_patch_page_event_00462610,
        container_child_visibility_004077f0, container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(activate_optional_patch_back_0045fbc0),
    reinterpret_cast<NativeMethod>(activate_optional_patch_next_004619c0),
};

void build_optional_patch_page_00461b00(Ref page) {
    auto& children = field<OptionalPatchPage, 0>(page);
    auto& reader = *context_reader(context_004345e0());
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
    const auto center = [&](Ref point, Ref view) {
        register_about_point_004066b0(page, point);
        const ScopedText rule{retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
            return construct_center_layout(storage, point, view, true);
        }))};
        register_center_layout_00406750(page, rule.object);
    };

    resolve_view_context_00406190(page, nullptr);
    ScopedText backdropImage{nullptr};
    get_dialog_image_0042eb60(reader, &backdropImage.object, 0x11f9);
    const ScopedText backdrop{imageView(backdropImage.object)};
    place(backdrop.object, 3, page);
    makeButton(children.help, 0x1138);
    place(children.help, 0x9000, page, 10, -10);
    makeButton(children.next, 0x1139);
    place(children.next, 0xa000, page, -10, -10);
    makeButton(children.back, 0x113f);
    place(children.back, 0x8800, children.next, -10);

    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, children.next, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);

    ScopedText sideImage{nullptr};
    get_page_side_image_0042edf0(reader, &sideImage.object, 0x11fa);
    const ScopedText side{imageView(sideImage.object)};
    const ScopedText sidePoint{retain(allocate_view(0x3c, construct_about_layout_point))};
    const auto sideWidth = field<LONG, 0x18>(side.object);
    set_view_extent_004057f0(sidePoint.object, sideWidth ? sideWidth + 20 : 10, 0, true);
    place(sidePoint.object, 0x5000, page);
    if (reader.flags10c) place(sidePoint.object, 0x40000, separator.object);
    else set_view_extent_004057f0(sidePoint.object, field<LONG, 0x18>(sidePoint.object),
                                  field<LONG, 0x1c>(side.object) + 19, true);
    center(sidePoint.object, side.object);

    makeButton(children.details, 0x1137);
    const ScopedText detailsPoint{retain(allocate_view(0x3c, construct_about_layout_point))};
    set_view_extent_004057f0(detailsPoint.object, 0, field<LONG, 0x1c>(children.details), true);
    place(detailsPoint.object, 0x100, separator.object, 0, -10);
    place(detailsPoint.object, 0x400, sidePoint.object);
    place(detailsPoint.object, 0x10000, children.next);
    center(detailsPoint.object, children.details);

    assign_reference(children.text, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, children.text, 0x11fb);
    set_scroll_insets_00412970(children.text, 3, 1, 2, 0);
    const ScopedText scroller{retain(allocate_view(0xb4, [&](void* storage) {
        return construct_ms_scroll_container_0040d4c0(static_cast<Ref>(storage), nullptr, children.text);
    }))};
    set_scroller_rules_00412d90(scroller.object, 0, 2);
    set_ms_scroll_container_frame_0040d860(scroller.object, 1);
    set_view_extent_004057f0(scroller.object, 10, 10, true);
    place(scroller.object, 0x4000, page, 0, 10);
    place(scroller.object, 0x400, sidePoint.object);
    place(scroller.object, 0x10000, children.next);
    place(scroller.object, 0x40000, detailsPoint.object, 0, 0, 0, -10);
    for (const auto view : {backdrop.object, side.object, scroller.object, children.details, separator.object,
                            children.help, children.back, children.next}) {
        select_root_handler_00406e40(root, nullptr, view);
    }
    set_component_visible_00405ee0(children.help, page_help_callback(HelpPage::optionalPatch) != nullptr);
}

} // namespace

Ref __fastcall construct_optional_patch_page_00461950(void* storage, void*) {
    auto& children = *::new (storage) OptionalPatchPage;
    construct_root_view_00406210(storage);
    const auto page = static_cast<Ref>(storage);
    children.text = children.details = children.help = children.back = children.next = nullptr;
    field<NativeMethod const*, 0>(page) = optional_patch_page_vtable_004a9a50;
    UpdaterCleanup cleanup{[&] { destroy_optional_patch_page_004619f0(page); }};
    build_optional_patch_page_00461b00(page);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_optional_patch_page_00462480(Ref page, void*, BYTE active) {
    set_component_visible_00405ee0(page, active);
    if (!active) return;
    auto* const context = context_004345e0();
    const auto& children = field<OptionalPatchPage, 0>(page);
    ScopedText caption{nullptr};
    get_page_text_00430080(*context_reader(context), &caption.object, 0x1131);
    clear_text_area_00415040(children.text, 0);
    append_text_area_00416c00(children.text, &caption.object, 0);
    set_scroll_horizontal_004128c0(children.text, 0);
    request_component_focus_00406100(children.next);
    // 00460720 copies the whole counted path; 0046251D compares it to the empty string at 004C8950.
    set_scroll_component_enabled_00405f30(children.details, context->workPath.length != 0);
}
