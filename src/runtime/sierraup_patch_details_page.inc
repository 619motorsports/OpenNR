// Native transport providers. Both return unretained AsyncOps in caller storage.
struct HTTPGetOp;
struct FTPGetOp;
HTTPGetOp* __fastcall construct_http_get_op_0047f2c0(void* storage, void*, const CountedString& url);
FTPGetOp* __fastcall construct_ftp_get_op_0047c210(void* storage, void*, const CountedString& url, BYTE mode);

namespace {

struct PatchDetailsPage {
    alignas(4) std::byte container[0x94];
    Ref text, help, back, next;
    BYTE started, finished, cached, canceled;
    Ref ftp, http;
    CountedString file, url;
};
static_assert(sizeof(PatchDetailsPage) == 0xd0 && offsetof(PatchDetailsPage, text) == 0x94 &&
              offsetof(PatchDetailsPage, next) == 0xa0 && offsetof(PatchDetailsPage, started) == 0xa4 &&
              offsetof(PatchDetailsPage, ftp) == 0xa8 && offsetof(PatchDetailsPage, http) == 0xac &&
              offsetof(PatchDetailsPage, file) == 0xb0 && offsetof(PatchDetailsPage, url) == 0xc0);
Ref patch_details_page_004c8f70;
extern NativeMethod const patch_details_page_vtable_004a9984[47];

const char* patch_details_bytes(const CountedString& text) {
    return text.bytes ? text.bytes : "";
}

void destroy_patch_details_page_0045fbf0(Ref page) {
    auto& details = field<PatchDetailsPage, 0>(page);
    field<NativeMethod const*, 0>(page) = patch_details_page_vtable_004a9984;
    patch_details_page_004c8f70 = nullptr;
    if (details.file.length) DeleteFileA(patch_details_bytes(details.file));
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText text{details.text}, help{details.help}, back{details.back}, next{details.next},
        ftp{details.ftp}, http{details.http};
    release_string(details.url);
    release_string(details.file);
}

void* __fastcall delete_patch_details_page_0045fbd0(Ref page, void*, unsigned flags) {
    destroy_patch_details_page_0045fbf0(page);
    if (flags & 1u) crt_free_0048f17d(page);
    return page;
}

void __fastcall press_patch_details_back_0045fbb0(Ref page, void*) {
    const auto back = field<PatchDetailsPage, 0>(page).back;
    method<Method, 0x90>(back)(back);
}

void __fastcall patch_details_page_event_004618a0(Ref page, void*, ComponentEvent* event) {
    const auto& details = field<PatchDetailsPage, 0>(page);
    if (event->source == details.help && handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event)))
        return;
    if (event->source == details.back && back_on_press_00461860(page, *event)) return;
    if (event->source == details.next && event->code == 0xf) {
        advance_update_control_00443050(field<Ref, 8>(page));
        return;
    }
    component_event_00405ea0(page, nullptr, event);
}

void __fastcall build_patch_details_page_0045fd90(Ref page, void*) {
    auto& details = field<PatchDetailsPage, 0>(page);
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

    resolve_view_context_00406190(page, nullptr);
    ScopedText backdropImage{nullptr};
    get_dialog_image_0042eb60(reader, &backdropImage.object, 0x1325);
    const ScopedText backdrop{imageView(backdropImage.object)};
    place(backdrop.object, 3, page);
    makeButton(details.help, 0x1263);
    place(details.help, 0x9000, page, 10, -10);
    makeButton(details.next, 0x1265);
    place(details.next, 0xa000, page, -10, -10);
    makeButton(details.back, 0x1264);
    place(details.back, 0x8800, details.next, -10);

    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, details.next, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);

    ScopedText sideImage{nullptr};
    get_page_side_image_0042edf0(reader, &sideImage.object, 0x1326);
    const ScopedText side{imageView(sideImage.object)};
    const ScopedText sidePoint{retain(allocate_view(0x3c, construct_about_layout_point))};
    const auto sideWidth = field<LONG, 0x18>(side.object);
    set_view_extent_004057f0(sidePoint.object, sideWidth ? sideWidth + 20 : 10, 0, true);
    place(sidePoint.object, 0x5000, page);
    if (reader.flags10c) place(sidePoint.object, 0x40000, separator.object);
    else set_view_extent_004057f0(sidePoint.object, field<LONG, 0x18>(sidePoint.object),
                                  field<LONG, 0x1c>(side.object) + 19, true);
    register_about_point_004066b0(page, sidePoint.object);
    const ScopedText center{retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
        return construct_center_layout(storage, sidePoint.object, side.object, true);
    }))};
    register_center_layout_00406750(page, center.object);

    assign_reference(details.text, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, details.text, 0x1327);
    set_scroll_insets_00412970(details.text, 3, 1, 2, 0);
    const ScopedText scroller{retain(allocate_view(0xb4, [&](void* storage) {
        return construct_ms_scroll_container_0040d4c0(static_cast<Ref>(storage), nullptr, details.text);
    }))};
    set_scroller_rules_00412d90(scroller.object, 0, 2);
    set_ms_scroll_container_frame_0040d860(scroller.object, 1);
    set_view_extent_004057f0(scroller.object, 10, 10, true);
    place(scroller.object, 0x4000, page, 0, 10);
    place(scroller.object, 0x400, sidePoint.object);
    place(scroller.object, 0x10000, details.next);
    place(scroller.object, 0x40000, separator.object, 0, 0, 0, -10);
    for (const auto view : {backdrop.object, side.object, scroller.object, separator.object,
                            details.help, details.back, details.next}) {
        select_root_handler_00406e40(root, nullptr, view);
    }
    set_component_visible_00405ee0(details.help, page_help_callback(HelpPage::patchDetails) != nullptr);
}

NativeMethod const patch_details_page_vtable_004a9984[47]{
    SIERRAUP_SCROLL_SLOTS(delete_patch_details_page_0045fbd0, container_resize_004067e0,
        container_paint_004068e0, container_button_down_00406c80, container_drag_00406c10,
        container_forward_wheel_00406bb0, container_set_cursor_00407690, patch_details_page_event_004618a0,
        container_child_visibility_004077f0, container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(press_patch_details_back_0045fbb0),
    reinterpret_cast<NativeMethod>(activate_page_button_a0_0045fbc0),
    reinterpret_cast<NativeMethod>(build_patch_details_page_0045fd90),
};

void set_patch_details_text(Ref area, const Ref* text) {
    clear_text_area_00415040(area, 0);
    append_text_area_00416c00(area, text, 0);
    set_scroll_horizontal_004128c0(area, 0);
    method<Method, 0x60>(area)(area);
}

// 00460860 leaves the existing text alone when the file cannot be read or is empty.
void load_patch_details_file_00460860(Ref page) {
    auto& details = field<PatchDetailsPage, 0>(page);
    auto* const file = open_stream_0048dac3(patch_details_bytes(details.file), "rt+");
    if (!file) return;
    UpdaterCleanup close{[&] { close_stream_0048d885(file); }};
    char bytes[100000];
    const auto read = read_stream_0048db04(bytes, 1, sizeof(bytes) - 1, file);
    if (!read) return;
    bytes[read] = '\0';
    if (read == sizeof(bytes) - 1) {
        auto& reader = *context_reader(context_004345e0());
        ScopedText message{nullptr}, caption{nullptr};
        reader.get_resource_text_0042f210(&message.object, 0x1266);
        reader.get_resource_text_0042f210(&caption.object, 0x1267);
        auto* const window = reinterpret_cast<Window*>(resolve_view_context_00406190(page, nullptr));
        show_startup_message_00439110(window, &message.object, &caption.object, 1);
    }
    const ScopedText text{make_resource_text(bytes)};
    set_patch_details_text(details.text, &text.object);
}

void update_patch_details_next_004604f0(PatchDetailsPage& details) {
    set_scroll_component_enabled_00405f30(details.next, 1);
    if (details.cached) request_component_focus_00406100(details.next);
}

void show_patch_details_error(Ref page, Ref operation, bool ftp, int status) {
    unsigned id;
    int protocolStatus = 0;
    bool replace = false;
    bool numeric = false;
    switch (status) {
    case 0x274d: id = 0x7e6; break;
    default:
        if (ftp) {
            switch (status) {
            case 0x186f8: id = 0x7f3; break;
            case 0x186fa: id = 0x7f4; break;
            case 0x186f9:
                protocolStatus = field<int, 0x104>(operation);
                switch (protocolStatus) {
                case 500: id = 0x7f7; break;
                case 530: id = 0x7f8; break;
                case 550: id = 0x7f6; break;
                default: id = 0x7f2; replace = numeric = true; break;
                }
                break;
            default: id = 0x7f1; replace = true; break;
            }
        } else {
            switch (status) {
            case 0x186fb: id = 0x7e7; break;
            case 0x186fd: id = 0x7e8; break;
            case 0x186fe: id = 0x7e9; break;
            case 0x186fc:
                protocolStatus = field<int, 0x114>(operation);
                switch (protocolStatus) {
                case 404: id = 0x7ed; break;
                case 421: id = 0x7fe; break;
                default: id = 0x7ec; replace = numeric = true; break;
                }
                break;
            default: id = 0x7eb; replace = true; break;
            }
        }
        break;
    }
    auto& reader = *context_reader(context_004345e0());
    ScopedText caption{nullptr}, message{nullptr};
    reader.get_resource_text_0042f210(&caption.object, 0x7ea);
    reader.get_resource_text_0042f210(&message.object, id);
    if (replace) {
        char number[16];
        if (numeric) wsprintfA(number, "%d", protocolStatus);
        const ScopedText token{make_resource_text("%ERROR%")};
        const ScopedText error{make_resource_text(numeric ? number : transport_status_name_00482d80(status))};
        replace_resource_text_0043ac70(&message.object, &token.object, &error.object);
    }
    auto* const window = reinterpret_cast<Window*>(resolve_view_context_00406190(page, nullptr));
    show_startup_message_00439110(window, &message.object, &caption.object, 1);
}

// 00461420 / 00461460 reject killed operations before entering either page handler.
void complete_patch_details(Ref page, Ref operation, bool ftp) {
    if (field<BYTE, 0x39>(operation)) return;
    auto& details = field<PatchDetailsPage, 0>(page);
    const auto status = field<int, 0x34>(operation);
    if (!status) {
        if (!details.canceled) load_patch_details_file_00460860(page);
        details.cached = 1;
    } else if (!details.canceled) {
        show_patch_details_error(page, operation, ftp, status);
    }
    details.finished = 1;
    update_patch_details_next_004604f0(details);
}

void __fastcall complete_http_patch_details_00461420(void* page, void*, Ref operation) {
    complete_patch_details(static_cast<Ref>(page), operation, false);
}

void __fastcall complete_ftp_patch_details_00461460(void* page, void*, Ref operation) {
    complete_patch_details(static_cast<Ref>(page), operation, true);
}

void __fastcall dispatch_patch_details_completion_004617f0(UpdateWorkerCompletion* completion, void*, Ref operation) {
    const ScopedText owner{operation};
    if (const auto page = patch_details_page_004c8f70)
        completion->invoke(page, nullptr, operation);
}

NativeMethod const patch_details_completion_vtable_004a9a44[]{
    reinterpret_cast<NativeMethod>(delete_ref_base_00401f00),
    reinterpret_cast<NativeMethod>(dispatch_patch_details_completion_004617f0),
};

// 00439EA0 / 00439F60 recognize drive roots and recurse by the last backslash.
bool patch_details_directory_exists(DWORD length, const char* path) {
    if (length == 2 && path[1] == ':' && path[0] != ':') {
        if (GetDriveTypeA(path)) return true;
    } else if (length) {
        const auto attributes = GetFileAttributesA(path);
        if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY)) return true;
    }
    return false;
}

bool ensure_patch_details_directory(DWORD length, const char* path, char* scratch = nullptr) {
    if (patch_details_directory_exists(length, path)) return true;
    for (auto end = length; end; --end) {
        if (path[end - 1] != '\\') continue;
        if (!scratch) {
            ScopedCountedString copy([](CountedString& value) { value = {}; });
            reserve_counted_string(copy.value, length);
            std::memcpy(copy.value.bytes, path, length + 1);
            copy.value.length = length;
            scratch = copy.value.bytes;
            scratch[end - 1] = '\0';
            return ensure_patch_details_directory(end - 1, scratch, scratch) && CreateDirectoryA(path, nullptr);
        }
        scratch[end - 1] = '\0';
        const auto parentExists = ensure_patch_details_directory(end - 1, scratch, scratch);
        scratch[end - 1] = '\\';
        return parentExists && CreateDirectoryA(path, nullptr);
    }
    return false;
}

// 0043A430 compares the first six lowercase text units against both FTP prefixes.
bool is_patch_details_ftp(const CountedString& url) {
    if (url.length < 6) return false;
    const char* const bytes = url.bytes;
    return (bytes[0] == 'f' || bytes[0] == 'F') && (bytes[1] == 't' || bytes[1] == 'T') &&
        (bytes[2] == 'p' || bytes[2] == 'P') && bytes[3] == ':' &&
        ((bytes[4] == '/' && bytes[5] == '/') || (bytes[4] == '\\' && bytes[5] == '\\'));
}

void cancel_patch_details_004614a0(PatchDetailsPage& details) {
    if (!details.started || details.finished) return;
    details.canceled = 1;
    if (details.http) kill_transport_operation_0043c840(details.http, nullptr, 1);
    if (details.ftp) kill_transport_operation_0043c840(details.ftp, nullptr, 1);
}

void start_patch_details_004614f0(PatchDetailsPage& details, UpdaterContext* context) {
    if (!details.url.length) return;
    const ScopedCountedString folder([&](CountedString& value) { copy_patch_folder_00433f00(context, nullptr, &value); });
    ensure_patch_details_directory(folder.value.length, patch_details_bytes(folder.value));
    constexpr char filename[] = "PatchDetails.txt";
    constexpr DWORD length = sizeof(filename) - 1;
    if (length > max_string_length - folder.value.length) throw_string_length_0048c05b();
    const auto end = folder.value.length + length;
    erase_counted_string(details.file, 0, details.file.length);
    reserve_counted_string(details.file, end);
    if (folder.value.length) std::memcpy(details.file.bytes, folder.value.bytes, folder.value.length);
    std::memcpy(details.file.bytes + folder.value.length, filename, sizeof(filename));
    details.file.length = end;
    DeleteFileA(details.file.bytes);

    const auto ftp = is_patch_details_ftp(details.url);
    Ref& owner = ftp ? details.ftp : details.http;
    if (ftp) {
        assign_reference(owner, allocate_view(0x144, [&](void* storage) {
            return reinterpret_cast<Ref>(construct_ftp_get_op_0047c210(storage, nullptr, details.url, 1));
        }));
        assign_string_00404580(field<CountedString, 0xb0>(owner), details.file, 0, 0xffffffffu);
    } else {
        assign_reference(owner, allocate_view(0x128, [&](void* storage) {
            return reinterpret_cast<Ref>(construct_http_get_op_0047f2c0(storage, nullptr, details.url));
        }));
        assign_string_00404580(field<CountedString, 0xac>(owner), details.file, 0, 0xffffffffu);
    }
    auto* const storage = cpp_allocate_0048c65e(sizeof(UpdateWorkerCompletion));
    auto* const completion = storage ? ::new (storage) UpdateWorkerCompletion{
        patch_details_completion_vtable_004a9a44, 0,
        ftp ? complete_ftp_patch_details_00461460 : complete_http_patch_details_00461420} : nullptr;
    assign_reference(field<Ref, 0x20>(owner), reinterpret_cast<Ref>(completion));
    run_update_transport_operation_0043cb30(owner, 1, INFINITE);
    details.started = 1;
}

} // namespace

Ref __fastcall construct_patch_details_page_0045faf0(void* storage, void*) {
    ::new (storage) PatchDetailsPage{};
    construct_root_view_00406210(storage);
    const auto page = static_cast<Ref>(storage);
    field<NativeMethod const*, 0>(page) = patch_details_page_vtable_004a9984;
    patch_details_page_004c8f70 = page;
    UpdaterCleanup cleanup{[&] { destroy_patch_details_page_0045fbf0(page); }};
    build_patch_details_page_0045fd90(page, nullptr);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_patch_details_page_00460520(Ref page, void*, BYTE active) {
    set_component_visible_00405ee0(page, active);
    auto& details = field<PatchDetailsPage, 0>(page);
    if (!active) {
        cancel_patch_details_004614a0(details);
        return;
    }
    auto* const context = context_004345e0();
    // 00460720 copies the exact counted URL from CheckValidVersionOp's context result.
    const auto& url = context->workPath;
    if (details.cached && details.url.length == url.length &&
        (!url.length || std::memcmp(details.url.bytes, url.bytes, url.length) == 0)) {
        load_patch_details_file_00460860(page);
        request_component_focus_00406100(details.next);
        return;
    }
    ScopedText caption{nullptr};
    get_page_text_00430080(*context_reader(context), &caption.object, 0x125d);
    set_patch_details_text(details.text, &caption.object);
    details.started = details.finished = details.cached = details.canceled = 0;
    assign_string_00404580(details.url, url, 0, 0xffffffffu);
    update_patch_details_next_004604f0(details);
    request_component_focus_00406100(details.back);
    start_patch_details_004614f0(details, context);
}
