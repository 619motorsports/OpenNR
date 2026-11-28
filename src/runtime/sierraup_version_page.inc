namespace {

struct VersionCheckPage {
    alignas(4) std::byte container[0x94];
    Ref text, result, loading, help, back, next;
    DWORD lastBlink;
    BYTE waiting, canContinue;
};
static_assert(sizeof(VersionCheckPage) == 0xb4 && offsetof(VersionCheckPage, text) == 0x94 &&
              offsetof(VersionCheckPage, result) == 0x98 && offsetof(VersionCheckPage, loading) == 0x9c &&
              offsetof(VersionCheckPage, help) == 0xa0 && offsetof(VersionCheckPage, back) == 0xa4 &&
              offsetof(VersionCheckPage, next) == 0xa8 && offsetof(VersionCheckPage, lastBlink) == 0xac &&
              offsetof(VersionCheckPage, waiting) == 0xb0 && offsetof(VersionCheckPage, canContinue) == 0xb1);

Ref version_check_page_004c8f74;
extern NativeMethod const version_check_page_vtable_004a9b18[47];

void destroy_version_check_page_00462900(Ref page) {
    auto& children = field<VersionCheckPage, 0>(page);
    field<NativeMethod const*, 0>(page) = version_check_page_vtable_004a9b18;
    version_check_page_004c8f74 = nullptr;
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText text{children.text}, result{children.result}, loading{children.loading},
        help{children.help}, back{children.back}, next{children.next};
}

void* __fastcall delete_version_check_page_004628e0(Ref page, void*, unsigned flags) {
    destroy_version_check_page_00462900(page);
    if (flags & 1u) crt_free_0048f17d(page);
    return page;
}

void __fastcall build_version_check_page_00462a50(Ref page, void*) {
    auto& children = field<VersionCheckPage, 0>(page);
    auto& reader = *context_reader(context_004345e0());
    auto* const root = reinterpret_cast<RootView*>(page);
    const auto place = [&](Ref view, DWORD mode, Ref relative, LONG x = 0, LONG y = 0, LONG w = 0, LONG h = 0) {
        insert_root_handler_004066d0(root, nullptr, view, mode, reinterpret_cast<RootView*>(relative), x, y, w, h);
    };
    const auto makeImage = [](Ref image) {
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
        assign_reference(owner, allocate_view(0x78, [](void* storage) {
            return construct_ms_label_0040cf70(static_cast<Ref>(storage), nullptr);
        }));
        set_motd_button_text(reader, owner, id);
        measure_about_control(owner);
        field<BYTE, 0x68>(owner) = 1;
        field<BYTE, 0x2d>(field<void*, 0x60>(owner)) = 1; // 0042AFC0
        field<BYTE, 0x74>(owner) = 1; // 0040C2A0
        set_view_flags_00405eb0(owner, 0x100, true);
    };

    resolve_view_context_00406190(page, nullptr);
    ScopedText backgroundImage{nullptr};
    get_dialog_image_0042eb60(reader, &backgroundImage.object, 0x1451);
    const ScopedText background{makeImage(backgroundImage.object)};
    place(background.object, 3, page);
    makeButton(children.help, 0x138f);
    place(children.help, 0x9000, page, 10, -10);
    makeButton(children.next, 0x1390);
    place(children.next, 0xa000, page, -10, -10);
    makeButton(children.back, 0x1391);
    place(children.back, 0x8800, children.next, -10);

    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, children.next, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);
    ScopedText sideImage{nullptr};
    get_page_side_image_0042edf0(reader, &sideImage.object, 0x1452);
    const ScopedText side{makeImage(sideImage.object)};
    const ScopedText sidePoint{retain(allocate_view(0x3c, construct_about_layout_point))};
    const auto sideWidth = field<LONG, 0x18>(side.object);
    set_view_extent_004057f0(sidePoint.object, sideWidth ? sideWidth + 20 : 10,
                             field<LONG, 0x1c>(sidePoint.object), true);
    place(sidePoint.object, 0x5000, page);
    if (reader.flags10c) place(sidePoint.object, 0x40000, separator.object);
    else set_view_extent_004057f0(sidePoint.object, field<LONG, 0x18>(sidePoint.object),
                                  field<LONG, 0x1c>(side.object) + 19, true);
    register_about_point_004066b0(page, sidePoint.object);
    const ScopedText center{retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
        return construct_center_layout(storage, sidePoint.object, side.object, true);
    }))};
    register_center_layout_00406750(page, center.object);

    makeLabel(children.loading, 0x1392);
    place(children.loading, 0x100, separator.object, 0, -10);
    place(children.loading, 0x400, sidePoint.object);
    place(children.loading, 0x10000, children.next);
    makeLabel(children.result, 0x1393);
    place(children.result, 0x100, children.loading, 0, -10);
    place(children.result, 0x400, sidePoint.object);
    place(children.result, 0x10000, children.next);

    assign_reference(children.text, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, children.text, 0x1453);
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
    place(scroller.object, 0x40000, children.result, 0, 0, 0, -10);
    for (const auto view : {background.object, side.object, scroller.object, children.result, children.loading,
                            separator.object, children.help, children.back, children.next}) {
        select_root_handler_00406e40(root, nullptr, view);
    }
    set_component_visible_00405ee0(children.help, page_help_callback(HelpPage::versionCheck) != nullptr);
}

void update_version_result_00463400(VersionCheckPage& children, const UpdateControlWorkers& workers) {
    children.canContinue = 0;
    children.waiting = 1;
    const auto& [dns, motd, directory, updaterVersion, productVersion] = workers.requests;
    const auto finished = [](Ref operation) { return operation && !field<BYTE, 0x38>(operation); };
    if (!permits_next_update_request(dns.operation.object) ||
        !permits_next_update_request(directory.operation.object) || !finished(updaterVersion.operation.object)) return;

    auto& reader = *context_reader(context_004345e0());
    if (workers.firstSelection) {
        children.canContinue = workers.firstSelection == 1;
        set_motd_button_text(reader, children.result, children.canContinue ? 0x1395 : 0x1394);
    } else {
        if (!finished(productVersion.operation.object)) return;
        const auto selection = workers.secondSelection;
        children.canContinue = selection == 0 || selection == 1 || selection == 3;
        set_motd_button_text(reader, children.result,
                             selection == 0 ? 0x139b : children.canContinue ? 0x1395 : 0x1394);
        if (!selection) {
            invalidate_button(children.result);
            set_motd_button_text(reader, children.next, 0x139c);
            invalidate_button(children.next);
            children.waiting = 0;
            return;
        }
    }
    invalidate_button(children.result);
    children.waiting = 0;
}

void __fastcall version_check_next_0045dc90(Ref page, void*) {
    fire_button(field<VersionCheckPage, 0>(page).next);
}

void apply_version_result_00463720(Ref page) {
    auto& children = field<VersionCheckPage, 0>(page);
    const auto& workers = field<UpdateControlWorkers, 0xcc>(get_update_control_00442230());
    update_version_result_00463400(children, workers);
    set_component_visible_00405ee0(children.loading, children.waiting);
    if (!children.waiting) {
        update_button_timer_00406080(page, false);
        set_component_visible_00405ee0(children.result, 1);
    }
    set_scroll_component_enabled_00405f30(children.next, children.canContinue);
    if (children.canContinue) {
        request_component_focus_00406100(children.next);
        if (context_004345e0()->restarterFlags[0] && !(field<DWORD, 0x20>(page) & 1u)) {
            method<Method, 0xb4>(page)(page);
        }
    }
}

void rebuild_version_status_text_004637b0(Ref page) {
    auto& reader = *context_reader(context_004345e0());
    const auto& workers = field<UpdateControlWorkers, 0xcc>(get_update_control_00442230());
    const ScopedText indent{make_resource_text("  ")}, gap{make_resource_text("\n\n")};
    ScopedText message{nullptr};
    get_page_text_00430080(reader, &message.object, 0x1389);
    for (DWORD index = 0; index < std::size(workers.requests); ++index) {
        const auto& request = workers.requests[index];
        if (!request.operation.object) continue;
        append_about_version_00401cc0(message.object, gap.object);
        ScopedText title{nullptr};
        reader.get_resource_text_0042f210(&title.object, 0x1396 + index);
        append_about_version_00401cc0(message.object, title.object);
        append_about_version_00401cc0(message.object, indent.object);
        append_about_version_00401cc0(message.object, request.text.object);
    }
    const auto text = field<VersionCheckPage, 0>(page).text;
    clear_text_area_00415040(text, 0);
    append_text_area_00416c00(text, &message.object, 0);
}

void refresh_version_check_00463c20(Ref page) {
    rebuild_version_status_text_004637b0(page);
    apply_version_result_00463720(page);
}

struct VersionCheckListener {
    NativeMethod const* table;
    void (__fastcall* invoke)(Ref, void*, UpdateControlRequest*);
};
static_assert(sizeof(VersionCheckListener) == 8);

void __fastcall notify_version_check_00462a40(Ref page, void*, UpdateControlRequest*) {
    refresh_version_check_00463c20(page);
}

void __fastcall forward_version_check_listener_004628c0(VersionCheckListener* listener, void*,
                                                       UpdateControlRequest* request) {
    if (const auto page = version_check_page_004c8f74) listener->invoke(page, nullptr, request);
}

NativeMethod const version_check_listener_vtable_004a9b10[]{
    reinterpret_cast<NativeMethod>(forward_version_check_listener_004628c0),
};
// The request lists borrow these callbacks. All five registrations use the same stateless record.
VersionCheckListener versionCheckListener{version_check_listener_vtable_004a9b10, notify_version_check_00462a40};

void __fastcall version_check_event_00463c80(Ref page, void*, ComponentEvent* event) {
    const auto& children = field<VersionCheckPage, 0>(page);
    if (event->source == children.help && handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event)))
        return;
    if (event->source == children.back && back_on_press_00461860(page, *event)) return;
    if (event->source == children.next && event->code == 0xf) {
        if (const auto control = field<Ref, 8>(page)) advance_update_control_00443050(control);
        return;
    }
    component_event_00405ea0(page, nullptr, event);
}

DWORD __fastcall version_check_tick_00463ce0(Ref page, void*, Ref request) {
    container_scan_owners_004075b0(page, nullptr, request);
    const DWORD now = GetTickCount();
    auto& children = field<VersionCheckPage, 0>(page);
    if (!(field<DWORD, 0x20>(page) & 1u) && static_cast<LONG>(now - children.lastBlink) > 350) {
        set_component_visible_00405ee0(children.result, field<BYTE, 0x20>(children.result) & 1u);
        invalidate_button(children.result);
        children.lastBlink = now;
    }
    return 1;
}

NativeMethod const version_check_page_vtable_004a9b18[47]{
    reinterpret_cast<NativeMethod>(delete_version_check_page_004628e0), // 00
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),
    reinterpret_cast<NativeMethod>(container_resize_004067e0),
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0),
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00), // 10
    reinterpret_cast<NativeMethod>(container_restore_00406810),
    reinterpret_cast<NativeMethod>(container_paint_004068e0),
    reinterpret_cast<NativeMethod>(container_accept_point_00406980),
    reinterpret_cast<NativeMethod>(container_pointer_enter_00406af0), // 20
    reinterpret_cast<NativeMethod>(container_pointer_leave_00406b20),
    reinterpret_cast<NativeMethod>(container_button_down_00406c80),
    reinterpret_cast<NativeMethod>(container_button_up_00406c40),
    reinterpret_cast<NativeMethod>(container_pointer_move_00406b70), // 30
    reinterpret_cast<NativeMethod>(container_drag_00406c10),
    reinterpret_cast<NativeMethod>(container_forward_wheel_00406bb0),
    reinterpret_cast<NativeMethod>(container_forward_pointer_notice_00406bf0),
    reinterpret_cast<NativeMethod>(version_check_tick_00463ce0), // 40
    reinterpret_cast<NativeMethod>(container_gain_focus_00407730),
    reinterpret_cast<NativeMethod>(container_lose_focus_00407750),
    reinterpret_cast<NativeMethod>(container_forward_key_char_00407a50),
    reinterpret_cast<NativeMethod>(container_key_down_004079e0), // 50
    reinterpret_cast<NativeMethod>(container_forward_key_up_00407a30),
    reinterpret_cast<NativeMethod>(container_approve_children_00407a70),
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30),
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60), // 60: 00406D70 jumps here
    reinterpret_cast<NativeMethod>(container_mark_dirty_00406d40),
    reinterpret_cast<NativeMethod>(container_attach_00406d80),
    reinterpret_cast<NativeMethod>(container_drop_snapshots_00406da0),
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), // 70
    reinterpret_cast<NativeMethod>(container_set_cursor_00407690),
    reinterpret_cast<NativeMethod>(version_check_event_00463c80),
    reinterpret_cast<NativeMethod>(container_hovered_00401100),
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), // 80
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),
    reinterpret_cast<NativeMethod>(container_hit_test_004069c0), // 90
    reinterpret_cast<NativeMethod>(container_forward_hit_004010e0),
    reinterpret_cast<NativeMethod>(container_focus_child_00407770),
    reinterpret_cast<NativeMethod>(container_track_owner_004074f0),
    reinterpret_cast<NativeMethod>(container_child_visibility_004077f0), // A0
    reinterpret_cast<NativeMethod>(container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(container_remove_child_00407070),
    reinterpret_cast<NativeMethod>(container_find_tag_00407aa0),
    reinterpret_cast<NativeMethod>(activate_page_button_a4_004619c0), // B0
    reinterpret_cast<NativeMethod>(version_check_next_0045dc90),
    reinterpret_cast<NativeMethod>(build_version_check_page_00462a50),
};

} // namespace

Ref __fastcall construct_version_check_page_004626c0(void* storage, void*) {
    auto& children = *::new (storage) VersionCheckPage;
    construct_root_view_00406210(storage); // 00483EF0 adds a base table that this constructor replaces.
    const auto page = static_cast<Ref>(storage);
    children.text = children.result = children.loading = children.help = children.back = children.next = nullptr;
    children.lastBlink = 0;
    children.waiting = 1;
    field<NativeMethod const*, 0>(page) = version_check_page_vtable_004a9b18;
    UpdaterCleanup cleanup{[&] { destroy_version_check_page_00462900(page); }};
    version_check_page_004c8f74 = page;
    auto& workers = field<UpdateControlWorkers, 0xcc>(get_update_control_00442230());
    for (auto& request : workers.requests) append_update_control_listener(request.listeners, &versionCheckListener);
    build_version_check_page_00462a50(page, nullptr);
    update_button_timer_00406080(page, true);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_version_check_page_00463c40(Ref page, void*, BYTE active) {
    if (active) {
        request_component_focus_00406100(field<VersionCheckPage, 0>(page).back);
        // MOTD activation and worker completions drive 004562C0. This page only observes those requests.
        refresh_version_check_00463c20(page);
        apply_version_result_00463720(page);
    }
    set_component_visible_00405ee0(page, active);
}
