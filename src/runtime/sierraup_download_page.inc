// The Download page uses the native validation and apply routines above.

namespace {

struct DownloadPage {
    alignas(4) std::byte container[0x94];
    Ref text, heading, info, progress, received, remaining, help, back, next, badge;
    DWORD elapsed;
    BYTE started, canContinue, downloaded, badgeFinished, flagC4, canceled, confirming, warned, applying, autoContinue;
    Ref ftp, http, badgeFtp, badgeHttp;
    DWORD resumed;
    CountedString badgePath;
};
static_assert(sizeof(DownloadPage) == 0xf0 && offsetof(DownloadPage, info) == 0x9c &&
              offsetof(DownloadPage, progress) == 0xa0 && offsetof(DownloadPage, next) == 0xb4 &&
              offsetof(DownloadPage, elapsed) == 0xbc && offsetof(DownloadPage, confirming) == 0xc6 &&
              offsetof(DownloadPage, ftp) == 0xcc && offsetof(DownloadPage, resumed) == 0xdc &&
              offsetof(DownloadPage, badgePath) == 0xe0);

struct DownloadProgress {
    alignas(4) std::byte component[0x3c];
    LONG low, high, position;
    DWORD fillColor, backgroundColor;
    Ref fillImage, backgroundImage;
};
static_assert(sizeof(DownloadProgress) == 0x58 && offsetof(DownloadProgress, position) == 0x44 &&
              offsetof(DownloadProgress, fillImage) == 0x50);

Ref download_page_004c8f40;
extern const std::array<NativeMethod, 47> download_page_vtable_004a9714;

DownloadPage& download_page(Ref page) { return field<DownloadPage, 0>(page); }
DownloadProgress& download_progress(Ref progress) { return field<DownloadProgress, 0>(progress); }
Window* download_window(Ref page) { return reinterpret_cast<Window*>(resolve_view_context_00406190(page, nullptr)); }
ProductPatch* download_patch() { return static_cast<ProductPatch*>(context_004345e0()->selectedPatch); }

void* __fastcall delete_download_progress_0045b020(Ref view, void*, unsigned flags) {
    auto& progress = download_progress(view);
    {
        const ScopedText fill{progress.fillImage}, background{progress.backgroundImage};
    }
    destroy_root_handler_base_004056c0(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

void __fastcall paint_download_progress_00483fb0(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto& progress = download_progress(view);
    const auto width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    const LONG filled = progress.low < progress.position ? static_cast<LONG>(
        (static_cast<std::int64_t>(progress.position) - progress.low) * width /
        (static_cast<std::int64_t>(progress.high) - progress.low)) : 0;
    const auto draw = [&](Ref image, DWORD color, LONG extent, LONG solidExtent) {
        if (image) {
            method<ImageBlit, 4>(image)(image, graphics->display, graphics->x, graphics->y, 0, 0, extent, height);
        } else {
            set_button_paint_color(graphics, color);
            fill_scroll_rect(graphics, 0, 0, solidExtent, height);
        }
    };
    draw(progress.backgroundImage, progress.backgroundColor, width, filled);
    draw(progress.fillImage, progress.fillColor, filled, filled);
}

Ref construct_download_progress(void* storage) {
    // 004A97D4 is exactly the Component table with its own deleting and paint slots.
    static const auto slots = [] {
        std::array<NativeMethod, 36> table;
        std::copy_n(root_handler_base_vtable_004a76c4, table.size(), table.begin());
        table[0] = reinterpret_cast<NativeMethod>(delete_download_progress_0045b020);
        table[6] = reinterpret_cast<NativeMethod>(paint_download_progress_00483fb0);
        return table;
    }();
    const auto view = initialize_root_handler(static_cast<Ref>(storage));
    auto& progress = download_progress(view);
    progress.low = progress.high = progress.position = 0;
    progress.fillColor = scroll_widget_colors(view).colors[7];
    progress.backgroundColor = 0;
    progress.fillImage = progress.backgroundImage = nullptr;
    field<NativeMethod const*, 0>(view) = slots.data();
    return view;
}

// The Download page constructs frame style 3 (0040DC30 / 0040DC80).
void __fastcall paint_download_frame_0040dc80(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto& scheme = scroll_widget_colors(view);
    const LONG width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    const LONG right = width - 1, bottom = height - 1;
    set_button_paint_color(graphics, scheme.colors[0]);
    draw_button_rectangle<0x14>(graphics, width, height);
    set_button_paint_color(graphics, scheme.colors[2]);
    draw_button_edge(graphics, right, 0, right, bottom);
    draw_button_edge(graphics, 0, bottom, right, bottom);
    set_button_paint_color(graphics, scheme.colors[3]);
    draw_button_edge(graphics, 1, 1, right - 1, 1);
    draw_button_edge(graphics, 1, 1, 1, bottom - 1);
    set_button_paint_color(graphics, scheme.colors[1]);
    draw_button_edge(graphics, right - 1, 1, right - 1, bottom - 1);
    draw_button_edge(graphics, 1, bottom - 1, right - 1, bottom - 1);
}

Ref construct_download_frame(void* storage) {
    static const auto slots = [] {
        std::array<NativeMethod, 36> table;
        std::copy_n(root_handler_base_vtable_004a76c4, table.size(), table.begin());
        table[0] = reinterpret_cast<NativeMethod>(delete_root_handler_0040dc60);
        table[6] = reinterpret_cast<NativeMethod>(paint_download_frame_0040dc80);
        return table;
    }();
    const auto view = initialize_root_handler(static_cast<Ref>(storage));
    field<NativeMethod const*, 0>(view) = slots.data();
    field<BYTE, 0x3c>(view) = 0;
    field<DWORD, 0x40>(view) = 3;
    set_view_flags_00405eb0(view, 0x800, true);
    return view;
}

void* __fastcall delete_download_badge_00408110(Ref view, void*, unsigned flags) {
    {
        const ScopedText normal{field<Ref, 0x60>(view)}, selected{field<Ref, 0x64>(view)},
            pressed{field<Ref, 0x68>(view)}, disabled{field<Ref, 0x6c>(view)}, hover{field<Ref, 0x70>(view)};
    }
    destroy_button_00404fb0(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

void __fastcall paint_download_badge_00408190(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    Ref image;
    if (field<DWORD, 0x20>(view) & 0x80) image = field<Ref, 0x6c>(view);
    else {
        const auto flags = field<DWORD, 0x3c>(view);
        image = (flags & 4) ? field<Ref, 0x70>(view) : nullptr;
        if (!image) {
            if (flags & 0x20) image = field<Ref, 0x68>(view);
            else if (flags & 0x10) image = field<Ref, 0x64>(view);
        }
    }
    if (!image) image = field<Ref, 0x60>(view);
    if (image) blit_image_to_graphics(graphics, image);
}

Ref construct_download_badge_00408090(void* storage) {
    // 004A78D8 uses the base button table with a different destructor and paint.
    static const auto slots = [] {
        std::array<NativeMethod, 37> table;
        std::copy_n(button_vtable_004a762c, table.size(), table.begin());
        table[0] = reinterpret_cast<NativeMethod>(delete_download_badge_00408110);
        table[6] = reinterpret_cast<NativeMethod>(paint_download_badge_00408190);
        return table;
    }();
    auto* const view = construct_button_00404f60(static_cast<Ref>(storage));
    for (auto& image : field<Ref[5], 0x60>(view)) image = nullptr;
    field<NativeMethod const*, 0>(view) = slots.data();
    set_button_flags_00405050(view, 1, true);
    set_view_flags_00405eb0(view, 8, true);
    return view;
}

void __fastcall build_download_page_0045a200(Ref page, void*) {
    auto& controls = download_page(page);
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
    const auto makeButton = [&](Ref& owner, DWORD id, bool measure) {
        ScopedText caption{nullptr};
        reader.get_resource_text_0042f210(&caption.object, id);
        assign_reference(owner, allocate_view(0x7c, [&](void* storage) {
            return construct_ms_button_0040c600(static_cast<Ref>(storage), nullptr, &caption.object);
        }));
        if (measure) measure_about_control(owner);
    };
    const auto makeLabel = [&](Ref& owner, DWORD id, bool opaque) {
        assign_reference(owner, allocate_view(0x78, [](void* storage) {
            return construct_ms_label_0040cf70(static_cast<Ref>(storage), nullptr);
        }));
        set_motd_button_text(reader, owner, id);
        measure_about_control(owner);
        if (opaque) set_view_flags_00405eb0(owner, 0x100, true);
        field<BYTE, 0x74>(owner) = 1; // 0040C2A0
    };

    resolve_view_context_00406190(page, nullptr);
    ScopedText backgroundImage{nullptr};
    get_dialog_image_0042eb60(reader, &backgroundImage.object, 0x899);
    const ScopedText background{imageView(backgroundImage.object)};
    place(background.object, 3, page);
    makeButton(controls.help, 0x7db, true);
    place(controls.help, 0x9000, page, 10, -10);
    makeButton(controls.next, 0x7ff, true);
    place(controls.next, 0xa000, page, -10, -10);
    makeButton(controls.back, 0x7dc, true);
    place(controls.back, 0x8800, controls.next, -10);

    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, controls.next, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);
    ScopedText sideImage{nullptr};
    get_page_side_image_0042edf0(reader, &sideImage.object, 0x89a);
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
    const ScopedText center{retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
        return construct_center_layout(storage, sidePoint.object, side.object, true);
    }))};
    register_center_layout_00406750(page, center.object);

    makeLabel(controls.heading, 0x7d7, false);
    place(controls.heading, 0x4400, sidePoint.object, 0, 10);
    makeButton(controls.info, 0x7dd, false);
    set_view_extent_004057f0(controls.info, 0x134, 0x28, true);
    place(controls.info, 0x400, sidePoint.object);
    place(controls.info, 0x200, controls.heading, 0, 4);
    assign_reference(controls.badge, allocate_view(0x74, construct_download_badge_00408090));
    place(controls.badge, 0x5003, controls.info);
    assign_reference(field<Ref, 0x34>(controls.badge), guarded_reference_004c8960);

    makeLabel(controls.remaining, 0x7da, true);
    place(controls.remaining, 0x400, sidePoint.object);
    place(controls.remaining, 0x10000, controls.next);
    place(controls.remaining, 0x100, separator.object, 0, -10);
    makeLabel(controls.received, 0x7da, true);
    place(controls.received, 0x400, sidePoint.object);
    place(controls.received, 0x10000, controls.next);
    place(controls.received, 0x100, controls.remaining, 0, -4);

    const ScopedText frame{retain(allocate_view(0x44, construct_download_frame))};
    set_view_extent_004057f0(frame.object, field<LONG, 0x18>(frame.object), field<LONG, 0x1c>(controls.next), true);
    place(frame.object, 0x400, sidePoint.object);
    place(frame.object, 0x100, controls.received, 0, -4);
    place(frame.object, 0x10000, controls.next);
    assign_reference(controls.progress, allocate_view(sizeof(DownloadProgress), construct_download_progress));
    const LONG inset = scroll_widget_visible(frame.object) ? 3 : 0;
    place(controls.progress, 0x5003, frame.object, inset, inset, -2 * inset, -2 * inset);
    set_view_flags_00405eb0(controls.progress, 0x100, true);

    ScopedText progressLabel{nullptr};
    makeLabel(progressLabel.object, 0x7d8, true);
    place(progressLabel.object, 0x400, sidePoint.object);
    place(progressLabel.object, 0x100, frame.object, 0, -4);
    assign_reference(controls.text, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, controls.text, 0x89b);
    set_scroll_insets_00412970(controls.text, 3, 1, 2, 0);
    const ScopedText scroller{retain(allocate_view(0xb4, [&](void* storage) {
        return construct_ms_scroll_container_0040d4c0(static_cast<Ref>(storage), nullptr, controls.text);
    }))};
    set_scroller_rules_00412d90(scroller.object, 0, 2);
    set_ms_scroll_container_frame_0040d860(scroller.object, 1);
    set_view_extent_004057f0(scroller.object, 10, 10, true);
    place(scroller.object, 0x4000, controls.info, 0, field<LONG, 0x1c>(controls.info) + 10);
    place(scroller.object, 0x400, sidePoint.object);
    place(scroller.object, 0x10000, controls.next);
    place(scroller.object, 0x40000, progressLabel.object, 0, 0, 0, -10);
    for (const auto view : {background.object, side.object, controls.heading, controls.info, controls.badge,
                            scroller.object, progressLabel.object, frame.object, controls.progress,
                            controls.received, controls.remaining, separator.object, controls.help, controls.back,
                            controls.next}) select_root_handler_00406e40(root, nullptr, view);
    set_component_visible_00405ee0(controls.help, page_help_callback(HelpPage::download) != nullptr);
}

int show_download_message(Ref page, DWORD messageId, DWORD captionId, DWORD buttons) {
    auto& reader = *context_reader(context_004345e0());
    ScopedText caption{nullptr}, message{nullptr};
    reader.get_resource_text_0042f210(&caption.object, captionId);
    reader.get_resource_text_0042f210(&message.object, messageId);
    return show_startup_message_00439110(download_window(page), &message.object, &caption.object, buttons);
}

void set_download_next_0045b0e0(Ref page) {
    const auto& controls = download_page(page);
    set_scroll_component_enabled_00405f30(controls.next, controls.canContinue);
    if (controls.canContinue) request_component_focus_00406100(controls.next);
    if (controls.autoContinue && scroll_widget_visible(page)) method<Method, 0xb4>(page)(page);
}

template<std::size_t N>
void replace_download_progress_text(Ref& text, const wchar_t (&token)[N], const Ref& value) {
    // The replacer retains and clones the key before folding its case.
    WideText key{text_vtable_004a8d2c, 1, const_cast<wchar_t*>(token), N - 1, N - 1};
    const auto reference = reinterpret_cast<Ref>(&key);
    replace_resource_text_0043ac70(&text, &reference, &value);
}

void update_download_progress_0045b2e0(Ref page, LONG received, LONG total) {
    auto& controls = download_page(page);
    if (received > 0) update_button_timer_00406080(page, false);
    if (controls.canceled) return;
    auto& progress = download_progress(controls.progress);
    const auto clamp = [&] {
        if (progress.position > progress.high) progress.position = progress.high;
        if (progress.position < progress.low) progress.position = progress.low;
        method<Method, 0x60>(controls.progress)(controls.progress);
    };
    progress.low = 0;
    progress.high = total;
    clamp();
    progress.position = received;
    clamp();
    if (!total) total = received;
    const auto percent = received ? static_cast<int>(std::int64_t{100} * received / total) : 0;
    const auto elapsed = static_cast<double>(controls.elapsed);
    const auto remaining = percent ? 1 - static_cast<int>((elapsed * 100 / percent - elapsed) * -0.001) : 0;
    auto& reader = *context_reader(context_004345e0());
    const auto replaceDecimal = [](Ref& text, const auto& token, int number) {
        char bytes[32];
        wsprintfA(bytes, "%d", number);
        const ScopedText value{make_resource_text(bytes)};
        replace_download_progress_text(text, token, value.object);
    };
    ScopedText text{nullptr};
    if (received == total) text.object = make_resource_text(reader_tag_text_004c8950);
    else if (!remaining || remaining > 0x1517f) reader.get_resource_text_0042f210(&text.object, 0x7da);
    else {
        const auto hours = remaining / 3600, minutes = (remaining / 60) % 60;
        const DWORD id = hours >= 2 ? 0x7f9 : hours == 1 ? 0x7fa : minutes >= 2 ? 0x7fb : minutes == 1 ? 0x7fc : 0x7fd;
        reader.get_resource_text_0042f210(&text.object, id);
        replaceDecimal(text.object, L"%HOURS%", hours);
        replaceDecimal(text.object, L"%MINUTES%", minutes);
        replaceDecimal(text.object, L"%SECONDS%", remaining % 60);
    }
    set_about_label_text(controls.remaining, &text.object);
    method<Method, 0x60>(controls.remaining)(controls.remaining);
    ScopedText count{nullptr}, receivedText{nullptr}, totalText{nullptr};
    reader.get_resource_text_0042f210(&count.object, 0x7df);
    replaceDecimal(count.object, L"%PERCENT_DONE%", percent);
    format_resource_number_0043a610(&receivedText.object, received);
    replace_download_progress_text(count.object, L"%RECEIVED%", receivedText.object);
    format_resource_number_0043a610(&totalText.object, total);
    replace_download_progress_text(count.object, L"%TOTAL_SIZE%", totalText.object);
    set_about_label_text(controls.received, &count.object);
    method<Method, 0x60>(controls.received)(controls.received);
}

BYTE validate_and_apply_download_0045bd90(Ref page) {
    auto& controls = download_page(page);
    if (controls.confirming || controls.applying) return 0;
    controls.applying = 1;
    controls.autoContinue = 0;
    const auto control = get_update_control_00442230();
    auto& result = field<int, 0xc8>(control);
    result = validate_downloaded_patch_00457930(download_window(page));
    if (result == 2) {
        result = apply_downloaded_patch_00457370(&field<UpdateControlWorkers, 0xcc>(control), nullptr, download_window(page));
        if (result == 4 || result == 5 || result == 6) controls.autoContinue = 1;
    }
    controls.applying = 0;
    if (!controls.autoContinue) method<Method, 0xb0>(page)(page);
    return controls.autoContinue;
}

bool confirm_download_back_0045b130(Ref page) {
    auto& controls = download_page(page);
    if (controls.canContinue) return true;
    if (controls.applying || controls.confirming) return false;
    controls.confirming = 1;
    const auto answer = show_download_message(page, 0x7ef, 0x7ee, 3);
    controls.confirming = 0;
    if (answer == 4 && controls.downloaded) {
        validate_and_apply_download_0045bd90(page);
        set_download_next_0045b0e0(page);
    } else if (answer == 3) {
        ++download_patch()->field80;
    }
    return answer == 3;
}

void __fastcall download_back_00459ff0(Ref page, void*) { fire_button(download_page(page).back); }
void __fastcall download_next_00465010(Ref page, void*) { fire_button(download_page(page).next); }

void __fastcall download_page_event_0045d7d0(Ref page, void*, ComponentEvent* event) {
    const auto& controls = download_page(page);
    if (event->source == controls.help && handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event))) return;
    if (event->code == 0xf) {
        if (event->source == controls.back) {
            if (confirm_download_back_0045b130(page)) retreat_update_control_00443140(field<Ref, 8>(page));
            return;
        }
        if (event->source == controls.next) {
            advance_update_control_00443050(field<Ref, 8>(page));
            return;
        }
        if (event->source == controls.info || event->source == controls.badge) {
            if (const auto* patch = download_patch()) {
                if (patch->url.length) sierra_pt::browseFromSierraUp({patch->url.bytes, patch->url.length});
                else show_download_message(page, 0x801, 0x237c, 1);
            }
            return;
        }
    }
    component_event_00405ea0(page, nullptr, event);
}

DWORD __fastcall scan_download_owners_0045d870(Ref page, void*, Ref request) {
    container_scan_owners_004075b0(page, nullptr, request);
    auto& controls = download_page(page);
    controls.elapsed += static_cast<DWORD>(reinterpret_cast<std::uintptr_t>(request));
    if (!controls.warned && context_004345e0()->timeouts[2] < controls.elapsed) {
        controls.warned = 1;
        show_download_message(page, 0x7f5, 0x236f, 1);
    }
    return 1;
}

void cancel_download_0045cc50(DownloadPage& controls) {
    if (!controls.started) return;
    if (!controls.canContinue) {
        controls.canceled = 1;
        if (controls.http) kill_transport_operation_0043c840(controls.http, nullptr, 1);
        if (controls.ftp) kill_transport_operation_0043c840(controls.ftp, nullptr, 1);
    }
    if (!controls.badgeFinished) {
        if (controls.badgeHttp) kill_transport_operation_0043c840(controls.badgeHttp, nullptr, 1);
        if (controls.badgeFtp) kill_transport_operation_0043c840(controls.badgeFtp, nullptr, 1);
    }
}

void destroy_download_page_0045a020(Ref page) {
    auto& controls = download_page(page);
    field<NativeMethod const*, 0>(page) = download_page_vtable_004a9714.data();
    download_page_004c8f40 = nullptr;
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText text{controls.text}, heading{controls.heading}, info{controls.info}, progress{controls.progress},
        received{controls.received}, remaining{controls.remaining}, help{controls.help}, back{controls.back},
        next{controls.next}, badge{controls.badge}, ftp{controls.ftp}, http{controls.http},
        badgeFtp{controls.badgeFtp}, badgeHttp{controls.badgeHttp};
    release_string(controls.badgePath);
}

void* __fastcall delete_download_page_0045a000(Ref page, void*, unsigned flags) {
    destroy_download_page_0045a020(page);
    if (flags & 1u) crt_free_0048f17d(page);
    return page;
}

const std::array<NativeMethod, 47> download_page_vtable_004a9714 = [] {
    std::array<NativeMethod, 47> table{
        SIERRAUP_SCROLL_SLOTS(delete_download_page_0045a000, container_resize_004067e0, container_paint_004068e0,
            container_button_down_00406c80, container_drag_00406c10, container_forward_wheel_00406bb0,
            container_set_cursor_00407690, download_page_event_0045d7d0, container_child_visibility_004077f0,
            container_invalidate_behind_00406cc0),
        reinterpret_cast<NativeMethod>(download_back_00459ff0),
        reinterpret_cast<NativeMethod>(download_next_00465010),
        reinterpret_cast<NativeMethod>(build_download_page_0045a200),
    };
    table[0x40 / sizeof(NativeMethod)] = reinterpret_cast<NativeMethod>(scan_download_owners_0045d870);
    return table;
}();

const char* download_bytes(const CountedString& value) { return patch_path_bytes(value); }

void save_download_host_00434180(UpdaterContext* context, const CountedString& host) {
    const ScopedCountedString profile([&](CountedString& value) { copy_download_profile_path(value, context); });
    WritePrivateProfileStringA("PatchList", "DefaultHost", download_bytes(host), download_bytes(profile.value));
}

void complete_download(Ref page, Ref operation, bool ftp) {
    if (field<BYTE, 0x39>(operation)) return;
    auto& controls = download_page(page);
    update_button_timer_00406080(page, false);
    auto* const context = context_004345e0();
    auto* const patch = static_cast<ProductPatch*>(context->selectedPatch);
    const auto status = field<int, 0x34>(operation);
    if (!status) {
        if (patch) save_download_host_00434180(context, patch->host);
        controls.downloaded = 1;
        if (!controls.canceled) {
            const auto total = download_progress(controls.progress).high;
            update_download_progress_0045b2e0(page, total, total);
            validate_and_apply_download_0045bd90(page);
        }
    } else if (!controls.canceled) {
        release_string(context->readerTag);
        if (patch) ++patch->field7c;
        if (!ftp && status == 0x273f) show_download_message(page, 0x800, 0x7ea, 1);
        else show_patch_details_error(page, operation, ftp, status);
        method<Method, 0xb0>(page)(page);
    }
    controls.canContinue = 1;
    set_download_next_0045b0e0(page);
}

void __fastcall complete_download_http_0045cad0(void* page, void*, Ref operation) {
    complete_download(static_cast<Ref>(page), operation, false);
}
void __fastcall complete_download_ftp_0045cb10(void* page, void*, Ref operation) {
    complete_download(static_cast<Ref>(page), operation, true);
}

// 0041DDA0 / 0041F3E0 / 004269D0 open a short-lived file reader for the window's decoder.
Ref load_download_badge_file_0041dda0(Window* window, const char* path) {
    if (!window->display) return nullptr;
    auto* const decoder = window->manager->decoder;
    set_image_decoder_filename_00426820(decoder, nullptr, path);
    ReaderStream stream{};
    UpdaterCleanup close{[&] { destroy_resource_stream(stream); }};
    stream.open_binary_0043e0b0(path);
    Ref image = nullptr;
    decode_image_reader_00426260(decoder, &image, reinterpret_cast<ImageDisplay*>(window->display), stream);
    return image;
}

void show_download_badge_0045bc30(Ref page, const CountedString& file) {
    auto& controls = download_page(page);
    const ScopedText image{load_download_badge_file_0041dda0(download_window(page), download_bytes(file))};
    if (!image.object) return;
    const auto width = field<WORD, 8>(image.object), height = field<WORD, 0xa>(image.object);
    if (!width || width > 308 || !height || height > 40) return;
    assign_reference(field<Ref, 0x60>(controls.badge), image.object);
    set_component_visible_00405ee0(controls.info, 0);
    set_component_visible_00405ee0(controls.badge, 1);
    method<Method, 0x60>(page)(page);
}

void __fastcall complete_download_badge_0045caa0(void* page, void*, Ref operation) {
    if (field<BYTE, 0x39>(operation)) return;
    const auto view = static_cast<Ref>(page);
    auto& controls = download_page(view);
    if (!field<int, 0x34>(operation)) show_download_badge_0045bc30(view, controls.badgePath);
    controls.badgeFinished = 1;
}

void __fastcall report_download_progress_0045cbd0(void* page, void*, Ref operation) {
    // Only the HTTPGet/FTPGet chunk callbacks dispatch 0045CBD0, with a RecvChunkOp.
    const auto socket = field<Ref, 0x44>(operation);
    if (!socket) return;
    const auto view = static_cast<Ref>(page);
    const auto& controls = download_page(view);
    const auto total = controls.ftp ? download_patch()->size - controls.resumed : field<DWORD, 0x74>(socket);
    update_download_progress_0045b2e0(view, field<LONG, 0x78>(socket), static_cast<LONG>(total));
}

void __fastcall dispatch_download_completion_0045d610(UpdateWorkerCompletion* completion, void*, Ref operation) {
    const ScopedText owner{operation};
    if (const auto page = download_page_004c8f40) completion->invoke(page, nullptr, operation);
}

NativeMethod const download_completion_vtable_004a9874[]{
    reinterpret_cast<NativeMethod>(delete_ref_base_00401f00), // 00401F20 is the same base deleting destructor.
    reinterpret_cast<NativeMethod>(dispatch_download_completion_0045d610),
};

Ref make_download_completion(void (__fastcall* invoke)(void*, void*, Ref)) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(UpdateWorkerCompletion));
    return reinterpret_cast<Ref>(storage ? ::new (storage) UpdateWorkerCompletion{
        download_completion_vtable_004a9874, 0, invoke} : nullptr);
}

void prepare_download_badge_path(CountedString& output) {
    char folder[MAX_PATH]{}, file[MAX_PATH]{};
    GetTempPathA(MAX_PATH, folder);
    GetTempFileNameA(folder, "FS", 0, file);
    DeleteFileA(file);
    const auto dot = std::strrchr(file, '.');
    const auto length = static_cast<DWORD>(dot ? dot - file : std::strlen(file));
    erase_counted_string(output, 0, output.length);
    append_download_path(output, file, length);
    append_download_path(output, ".bmp", 4);
}

// 0045CCD0 queues the badge first and installs both callbacks before starting the patch transfer.
void start_download_0045ccd0(Ref page) {
    auto* const patch = download_patch();
    if (!patch) return;
    auto& controls = download_page(page);
    auto* const context = context_004345e0();
    prepare_download_badge_path(controls.badgePath);
    ScopedCountedString path([&](CountedString& value) {
        copy_patch_folder_00433f00(context, nullptr, &value);
    });
    ensure_patch_details_directory(path.value.length, download_bytes(path.value));
    const auto& url = patch->newVersion; // +0x50 is the transfer URL in this page.
    const char* const bytes = download_bytes(url);
    auto* slash = std::strrchr(bytes, '/');
    if (!slash) slash = std::strrchr(bytes, '\\');
    const auto filename = slash ? slash + 1 : "Update.exe";
    append_download_path(path.value, filename, static_cast<DWORD>(std::strlen(filename)));
    assign_string_00404580(context->readerTag, path.value, 0, 0xffffffffu);

    const auto makeOperation = [&](Ref& owner, bool ftp, const CountedString& source, const CountedString& target) {
        if (ftp) {
            assign_reference(owner, allocate_view(0x144, [&](void* storage) {
                return reinterpret_cast<Ref>(construct_ftp_get_op_0047c210(storage, nullptr, source, 1));
            }));
            assign_string_00404580(field<CountedString, 0xb0>(owner), target, 0, 0xffffffffu);
        } else {
            assign_reference(owner, allocate_view(0x128, [&](void* storage) {
                return reinterpret_cast<Ref>(construct_http_get_op_0047f2c0(storage, nullptr, source));
            }));
            assign_string_00404580(field<CountedString, 0xac>(owner), target, 0, 0xffffffffu);
        }
    };
    const bool badgeFtp = is_patch_details_ftp(patch->destination);
    if (badgeFtp) DeleteFileA(download_bytes(controls.badgePath));
    auto& badge = badgeFtp ? controls.badgeFtp : controls.badgeHttp;
    makeOperation(badge, badgeFtp, patch->destination, controls.badgePath);
    assign_reference(field<Ref, 0x20>(badge), make_download_completion(complete_download_badge_0045caa0));
    run_update_transport_operation_0043cb30(badge, 1, INFINITE);

    controls.resumed = 0;
    const bool ftp = is_patch_details_ftp(url);
    if (ftp) {
        const ScopedCountedString profile([&](CountedString& value) { copy_download_profile_path(value, context); });
        char expected[MAX_PATH], saved[MAX_PATH];
        wsprintfA(expected, "%s - %d - %d", download_bytes(field<CountedString, 0x64>(context)), patch->size, patch->checksum);
        GetPrivateProfileStringA("FtpPatchInto", download_bytes(path.value), reader_tag_text_004c8950,
                                 saved, MAX_PATH, download_bytes(profile.value));
        if (lstrcmpA(saved, expected) == 0) controls.resumed = get_download_file_size_00439d20(path.value);
        else DeleteFileA(download_bytes(path.value));
        WritePrivateProfileStringA("FtpPatchInto", download_bytes(path.value), expected, download_bytes(profile.value));
    }
    auto& operation = ftp ? controls.ftp : controls.http;
    makeOperation(operation, ftp, url, path.value);
    if (ftp) field<BYTE, 0x139>(operation) = 1;
    auto& progress = ftp ? field<Ref, 0x108>(operation) : field<Ref, 0x11c>(operation);
    assign_reference(progress, make_download_completion(report_download_progress_0045cbd0));
    if (ftp) field<DWORD, 0x10c>(operation) = 10000;
    else field<DWORD, 0x120>(operation) = 10000;
    assign_reference(field<Ref, 0x20>(operation), make_download_completion(ftp ? complete_download_ftp_0045cb10 : complete_download_http_0045cad0));
    run_update_transport_operation_0043cb30(operation, 1, INFINITE);
    controls.started = 1;
}

} // namespace

Ref __fastcall construct_download_page_00459ee0(void* storage, void*) {
    auto& controls = *::new (storage) DownloadPage{};
    construct_root_view_00406210(storage);
    initialize_updater_string(controls.badgePath);
    const auto page = static_cast<Ref>(storage);
    field<NativeMethod const*, 0>(page) = download_page_vtable_004a9714.data();
    download_page_004c8f40 = page;
    UpdaterCleanup cleanup{[&] { destroy_download_page_0045a020(page); }};
    build_download_page_0045a200(page, nullptr);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_download_page_0045b990(Ref page, void*, BYTE active) {
    auto& controls = download_page(page);
    set_component_visible_00405ee0(page, active);
    if (!active) {
        update_button_timer_00406080(page, false);
        cancel_download_0045cc50(controls);
        return;
    }
    controls.autoContinue = controls.warned = 0;
    field<int, 0xc8>(get_update_control_00442230()) = -1;
    auto* const context = context_004345e0();
    auto& reader = *context_reader(context);
    ScopedText caption{nullptr};
    get_page_text_00430080(reader, &caption.object, 0x7d1);
    clear_text_area_00415040(controls.text, 0);
    append_text_area_00416c00(controls.text, &caption.object, 0);
    set_scroll_horizontal_004128c0(controls.text, 0);
    set_motd_button_text(reader, controls.heading, 0x7d7);
    measure_about_control(controls.heading);
    set_motd_button_text(reader, controls.info, 0x7dd);
    const auto* const patch = download_patch();
    update_download_progress_0045b2e0(page, 0, patch ? static_cast<LONG>(patch->size) : 0);
    request_component_focus_00406100(controls.next);
    controls.elapsed = 0;
    controls.started = controls.canContinue = controls.downloaded = controls.badgeFinished = controls.flagC4 = controls.canceled = 0;
    update_button_timer_00406080(page, true);
    set_component_visible_00405ee0(controls.info, 1);
    set_component_visible_00405ee0(controls.badge, 0);
    set_download_next_0045b0e0(page);
    const auto blankLength = std::strlen(reader_tag_text_004c8950);
    if (context->readerTag.length == blankLength &&
        std::memcmp(download_bytes(context->readerTag), reader_tag_text_004c8950, blankLength) == 0) {
        start_download_0045ccd0(page);
    } else {
        controls.canContinue = 1;
        const auto total = download_progress(controls.progress).high;
        update_download_progress_0045b2e0(page, total, total);
        validate_and_apply_download_0045bd90(page);
        set_download_next_0045b0e0(page);
    }
}
