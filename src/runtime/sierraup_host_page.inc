// WON report list provider. The 0xb8 MSListCtrl contains a MultiListArea at +0x94
// and an MSListHeader at +0xb4. These are not text area or Win32 list-view objects.
struct HostReportList;
struct HostReportArea;
struct HostReportHeader;
struct HostPatchRow {
    NativeMethod const* methods;
    LONG references;
    BYTE selected, visible;
    DWORD rowY, rowWidth, rowHeight;
    BYTE cellsAllocator;
    Ref *cells, *end, *capacity;
    ProductPatch* patch; // Borrowed from the updater's patch list.
};
static_assert(sizeof(HostPatchRow) == 0x2c && offsetof(HostPatchRow, cells) == 0x1c &&
              offsetof(HostPatchRow, patch) == 0x28);
HostReportList* __fastcall construct_ms_report_list_0040de30(void* storage);
void __fastcall clear_report_rows_0040a680(HostReportArea* area);
void __fastcall begin_report_update_0040a640(HostReportArea* area);
void __fastcall end_report_update_0040a650(HostReportArea* area);
void __fastcall select_report_row_0040afa0(HostReportArea* area, void*, int index, BYTE notify);
void __fastcall set_report_columns_00410ec0(HostReportArea* area, void*, unsigned count);
void __fastcall set_report_column_width_004110f0(HostReportArea* area, void*, unsigned column, int width);
Ref __fastcall set_report_cell_text_00411720(HostReportArea* area, void*, unsigned row, unsigned column,
                                           const Ref* text, Ref image);
HostPatchRow* __fastcall insert_report_row_00411680(HostReportArea* area, void*, HostPatchRow* row, int index);
void __fastcall set_report_column_caption_0040dd60(HostReportHeader* header, void*, unsigned column, const Ref* text);
extern NativeMethod const report_multi_list_item_vtable_004a8760[14];
extern NativeMethod const list_item_clicked_event_vtable_004a7b08[2];

namespace {

struct HostSelectionPage {
    alignas(4) std::byte container[0x94];
    Ref status, report, proxy, browse, help, back, next;
    BYTE mixedPatchTypes;
    Ref localPath;
};
static_assert(sizeof(HostSelectionPage) == 0xb8 && offsetof(HostSelectionPage, status) == 0x94 &&
              offsetof(HostSelectionPage, report) == 0x98 && offsetof(HostSelectionPage, proxy) == 0x9c &&
              offsetof(HostSelectionPage, browse) == 0xa0 && offsetof(HostSelectionPage, help) == 0xa4 &&
              offsetof(HostSelectionPage, back) == 0xa8 && offsetof(HostSelectionPage, next) == 0xac &&
              offsetof(HostSelectionPage, mixedPatchTypes) == 0xb0 && offsetof(HostSelectionPage, localPath) == 0xb4);
Ref host_selection_page_004c8f58;
extern NativeMethod const host_selection_page_vtable_004a9888[47];

HostReportArea* host_report_area(const HostSelectionPage& page) {
    return field<HostReportArea*, 0x94>(page.report);
}

HostPatchRow* selected_host_row(const HostSelectionPage& page) {
    return field<HostPatchRow*, 0x154>(host_report_area(page));
}

// 0045F0C0 releases the owned cells; the patch pointer is not owned by the row.
void* __fastcall delete_host_patch_row_0045f070(HostPatchRow* row, void*, unsigned flags) {
    for (auto* cell = row->cells; cell != row->end; ++cell) release(*cell);
    crt_free_0048f17d(row->cells);
    row->cells = row->end = row->capacity = nullptr;
    row->methods = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(row);
    return row;
}

HostPatchRow* allocate_host_patch_row_0045f090() {
    // 004A9948 inherits all MultiListItem slots except the deleting destructor.
    static const auto methods = [] {
        std::array<NativeMethod, 14> table;
        std::copy_n(report_multi_list_item_vtable_004a8760, table.size(), table.begin());
        table[0] = reinterpret_cast<NativeMethod>(delete_host_patch_row_0045f070);
        return table;
    }();
    auto* const storage = cpp_allocate_0048c65e(sizeof(HostPatchRow));
    if (!storage) throw std::bad_alloc();
    auto* const row = ::new (storage) HostPatchRow{};
    row->methods = methods.data();
    row->visible = 1;
    return row;
}

void __fastcall press_host_selection_back_0045dc90(Ref page, void*) {
    const auto back = field<HostSelectionPage, 0>(page).back;
    method<Method, 0x90>(back)(back);
}

void __fastcall press_host_selection_next_0045dca0(Ref page, void*) {
    const auto next = field<HostSelectionPage, 0>(page).next;
    method<Method, 0x90>(next)(next);
}

void destroy_host_selection_page_0045dcd0(Ref page) {
    auto& children = field<HostSelectionPage, 0>(page);
    field<NativeMethod const*, 0>(page) = host_selection_page_vtable_004a9888;
    host_selection_page_004c8f58 = nullptr;
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText status{children.status}, report{children.report}, proxy{children.proxy}, browse{children.browse},
        help{children.help}, back{children.back}, next{children.next}, localPath{children.localPath};
}

void* __fastcall delete_host_selection_page_0045dcb0(Ref page, void*, unsigned flags) {
    destroy_host_selection_page_0045dcd0(page);
    if (flags & 1u) crt_free_0048f17d(page);
    return page;
}

Ref make_host_counted_text(const CountedString& source) {
    return retain(allocate_text([&](void* storage) { return construct_counted_text_0041bac0(storage, source); }));
}

// 00430E30 selects the ListArea resource defaults rather than the TextArea defaults.
void set_host_report_background_00430e30(ResourceReader& reader, Ref area) {
    ScopedText image{nullptr};
    lookup_resource_image_0042e980(reader, &image.object, 0x644);
    if (!image.object) lookup_resource_image_0042e980(reader, &image.object, 0x519);
    DWORD fill = 0xffffffffu;
    if (!image.object) {
        ScopedText color{nullptr};
        reader.get_resource_text_0042f210(&color.object, 0x4c0);
        if (has_palette_components_0043b7b0(color.object)) fill = pack_palette_components_0043b9e0(color.object);
        else set_view_flags_00405eb0(area, 0x100, true);
    }
    auto& background = field<ScrollBackground, 0xf4>(area);
    assign_reference(background.image, image.object);
    background.fill = fill;
    background.border = 0xffffffffu;
    background.scroll = 1;
    assign_reference(background.overlay, static_cast<Ref>(nullptr));
}

void __fastcall build_host_selection_page_0045de60(Ref page, void*) {
    auto& children = field<HostSelectionPage, 0>(page);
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
    const auto point = [] { return retain(allocate_view(0x3c, construct_about_layout_point)); };
    const auto center = [&](Ref owner, Ref child) {
        return retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
            return construct_center_layout(storage, owner, child, true);
        }));
    };

    resolve_view_context_00406190(page, nullptr);
    ScopedText backdropImage{nullptr};
    get_dialog_image_0042eb60(reader, &backdropImage.object, 0x641);
    const ScopedText backdrop{imageView(backdropImage.object)};
    place(backdrop.object, 3, page);
    makeButton(children.help, 0x581);
    place(children.help, 0x9000, page, 10, -10);
    makeButton(children.next, 0x582);
    place(children.next, 0xa000, page, -10, -10);
    makeButton(children.back, 0x586);
    place(children.back, 0x8800, children.next, -10);
    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, children.next, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);

    ScopedText sideImage{nullptr};
    get_page_side_image_0042edf0(reader, &sideImage.object, 0x642);
    const ScopedText side{imageView(sideImage.object)}, sidePoint{point()};
    const auto sideWidth = field<LONG, 0x18>(side.object);
    set_view_extent_004057f0(sidePoint.object, sideWidth ? sideWidth + 20 : 10, 0, true);
    place(sidePoint.object, 0x5000, page);
    if (reader.flags10c) place(sidePoint.object, 0x40000, separator.object);
    else set_view_extent_004057f0(sidePoint.object, field<LONG, 0x18>(sidePoint.object),
                                  field<LONG, 0x1c>(side.object) + 19, true);
    register_about_point_004066b0(page, sidePoint.object);
    const ScopedText sideCenter{center(sidePoint.object, side.object)};
    register_center_layout_00406750(page, sideCenter.object);

    makeButton(children.proxy, 0x580);
    makeButton(children.browse, 0x583);
    const ScopedText buttonsPoint{point()};
    set_view_extent_004057f0(buttonsPoint.object, 0, field<LONG, 0x1c>(children.proxy), true);
    place(buttonsPoint.object, 0x100, separator.object, 0, -10);
    place(buttonsPoint.object, 0x400, sidePoint.object);
    place(buttonsPoint.object, 0x10000, children.next);
    register_about_point_004066b0(page, buttonsPoint.object);
    const ScopedText buttonsCenter{center(buttonsPoint.object, children.proxy)};
    set_view_position_004057b0(children.browse, field<LONG, 0x18>(children.proxy) + 10,
                              field<LONG, 0x14>(children.browse), true);
    append_layout_child(field<CenterLayout, 0>(buttonsCenter.object).children, children.browse);
    register_center_layout_00406750(page, buttonsCenter.object);

    assign_reference(children.status, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, children.status, 0x643);
    set_scroll_insets_00412970(children.status, 3, 1, 2, 0);
    const ScopedText statusScroller{retain(allocate_view(0xb4, [&](void* storage) {
        return construct_ms_scroll_container_0040d4c0(static_cast<Ref>(storage), nullptr, children.status);
    }))};
    set_scroller_rules_00412d90(statusScroller.object, 0, 2);
    set_ms_scroll_container_frame_0040d860(statusScroller.object, 1);
    set_view_extent_004057f0(statusScroller.object, 10, 10, true);
    place(statusScroller.object, 0x4000, page, 0, 10);
    place(statusScroller.object, 0x400, sidePoint.object);
    place(statusScroller.object, 0x10000, children.next);
    set_view_extent_004057f0(statusScroller.object, field<LONG, 0x18>(statusScroller.object), 0x61, true);

    assign_reference(children.report, allocate_view(0xb8, [](void* storage) {
        return reinterpret_cast<Ref>(construct_ms_report_list_0040de30(storage));
    }));
    set_view_flags_00405eb0(children.report, 0x100, true);
    set_ms_scroll_container_frame_0040d860(children.report, 1);
    set_scroller_rules_00412d90(children.report, 0, 2);
    place(children.report, 0x200, statusScroller.object, 0, 10);
    place(children.report, 0x400, sidePoint.object);
    place(children.report, 0x10000, children.next);
    place(children.report, 0x40000, buttonsPoint.object, 0, 0, 0, -10);
    const auto area = host_report_area(children);
    set_report_columns_00410ec0(area, nullptr, 2);
    set_report_column_width_004110f0(area, nullptr, 0, 200);
    set_report_column_width_004110f0(area, nullptr, 1, 105);
    field<DWORD, 0x144>(area) = scroll_widget_colors(page).colors[14]; // 004061B0, palette +0x38
    set_host_report_background_00430e30(reader, reinterpret_cast<Ref>(area));
    const auto header = field<HostReportHeader*, 0xb4>(children.report);
    field<DWORD, 0xb8>(header) = 1;
    for (unsigned column = 0; column < 2; ++column) {
        ScopedText caption{nullptr};
        reader.get_resource_text_0042f210(&caption.object, 0x588 + column);
        set_report_column_caption_0040dd60(header, nullptr, column, &caption.object);
    }
    const ScopedText empty{make_resource_text(reader_tag_text_004c8950)};
    set_report_column_caption_0040dd60(header, nullptr, 2, &empty.object);

    for (const auto view : {backdrop.object, side.object, statusScroller.object, children.report, children.proxy,
                            children.browse, separator.object, children.help, children.back, children.next}) {
        select_root_handler_00406e40(root, nullptr, view);
    }
    set_component_visible_00405ee0(children.help, page_help_callback(HelpPage::select) != nullptr);
}

void update_host_next_0045f130(const HostSelectionPage& page) {
    set_scroll_component_enabled_00405f30(page.next, selected_host_row(page) != nullptr);
}

void update_host_status_0045f170(const HostSelectionPage& page) {
    auto* const context = context_004345e0();
    auto& reader = *context_reader(context);
    ScopedText message{nullptr};
    get_page_text_00430080(reader, &message.object, context->patchList.count ? 0x579 : 0x58a);
    if (context->patchList.count && page.mixedPatchTypes) {
        const ScopedText newline{make_resource_text("\n\n")};
        ScopedText note{nullptr};
        reader.get_resource_text_0042f210(&note.object, 0x585);
        append_about_version_00401cc0(message.object, newline.object);
        append_about_version_00401cc0(message.object, note.object);
    }
    clear_text_area_00415040(page.status, 0);
    append_text_area_00416c00(page.status, &message.object, 0);
    set_scroll_horizontal_004128c0(page.status, 0);
}

// 004342B0 appends PatchSettings.cfg to configuration +0x24 and reads [PatchList] DefaultHost.
Ref read_default_host_004342b0(const UpdaterContext& context) {
    const ScopedCountedString filename([&](CountedString& value) {
        copy_download_profile_path(value, &context);
    });
    char host[MAX_PATH];
    GetPrivateProfileStringA("PatchList", "DefaultHost", reader_tag_text_004c8950, host, MAX_PATH,
                             filename.value.bytes ? filename.value.bytes : "");
    return make_resource_text(host);
}

Ref make_host_row_status(ResourceReader& reader, const ProductPatch& patch) {
    if (!patch.field7c && !patch.field80) return make_resource_text(reader_tag_text_004c8950);
    const bool failed = patch.field7c != 0;
    ScopedText message{nullptr};
    reader.get_resource_text_0042f210(&message.object, failed ? 0x233c : 0x233d);
    const ScopedText token{make_resource_text(failed ? "%NUM_FAILURES%" : "%NUM_ABORTS%")};
    char number[16];
    wsprintfA(number, "%d", static_cast<int>(failed ? patch.field7c : patch.field80));
    const ScopedText replacement{make_resource_text(number)};
    replace_resource_text_0043ac70(&message.object, &token.object, &replacement.object);
    return retain(message.object);
}

void refresh_host_report_0045eb40(HostSelectionPage& page) {
    auto* const context = context_004345e0();
    auto& reader = *context_reader(context);
    const auto area = host_report_area(page);
    clear_report_rows_0040a680(area);
    begin_report_update_0040a640(area);
    UpdaterCleanup batch{[&] { end_report_update_0040a650(area); }};
    const ScopedText defaultHost{read_default_host_004342b0(*context)};
    lowercase_resource_text(defaultHost.object);
    const auto& preferred = field<WideText, 0>(defaultHost.object);
    const auto head = context->patchList.head;
    bool browserOffer = false, downloadOffer = false;
    for (auto* node = head->next; node != head; node = node->next) {
        if (const auto* patch = static_cast<const ProductPatch*>(node->patch)) {
            if (patch->opensBrowser) browserOffer = true;
            else downloadOffer = true;
        }
    }
    page.mixedPatchTypes = browserOffer && downloadOffer;

    int index = 0, selected = -1;
    for (auto* node = head->next; node != head; node = node->next) {
        auto* const patch = static_cast<ProductPatch*>(node->patch);
        if (!patch) continue;
        const ScopedText label{make_host_counted_text(patch->name)};
        if (patch->opensBrowser && page.mixedPatchTypes) {
            const ScopedText suffix{make_resource_text(" *")};
            // The counted text here is unique; the suffix is never inserted into the patch record.
            insert_resource_text(label.object, field<WORD, 0xc>(label.object), suffix.object);
        }
        const ScopedText status{make_host_row_status(reader, *patch)};
        const auto row = insert_report_row_00411680(area, nullptr, allocate_host_patch_row_0045f090(), -1);
        set_report_cell_text_00411720(area, nullptr, index, 0, &label.object, nullptr);
        set_report_cell_text_00411720(area, nullptr, index, 1, &status.object, nullptr);
        row->patch = patch;
        const ScopedText host{make_host_counted_text(patch->host)};
        lowercase_resource_text(host.object);
        const auto& candidate = field<WideText, 0>(host.object);
        if (preferred.length == candidate.length && (!preferred.length ||
            std::memcmp(preferred.units, candidate.units, preferred.length * sizeof(wchar_t)) == 0)) {
            selected = index;
        }
        ++index;
    }
    if (selected == -1 && index > 0) {
        std::srand(GetTickCount()); // Native 0048EA7A, then rand() modulo the number of rows.
        selected = std::rand() % index;
    }
    if (selected != -1) select_report_row_0040afa0(area, nullptr, selected, 1);
    end_report_update_0040a650(area);
    batch.dismiss();
    update_host_status_0045f170(page);
    update_host_next_0045f130(page);
}

struct HostSelectionListener {
    NativeMethod const* table;
    void (__fastcall* invoke)(Ref, void*, UpdateControlRequest*);
};
static_assert(sizeof(HostSelectionListener) == 8);

void __fastcall notify_host_selection_0045f160(Ref page, void*, UpdateControlRequest*) {
    refresh_host_report_0045eb40(field<HostSelectionPage, 0>(page));
}

void __fastcall dispatch_host_selection_0045dc70(HostSelectionListener* listener, void*, UpdateControlRequest* request) {
    if (const auto page = host_selection_page_004c8f58) listener->invoke(page, nullptr, request);
}

NativeMethod const host_selection_listener_vtable_004a9880[]{
    reinterpret_cast<NativeMethod>(dispatch_host_selection_0045dc70),
};
HostSelectionListener hostSelectionListener{host_selection_listener_vtable_004a9880, notify_host_selection_0045f160};

void reset_host_local_path(Ref& localPath) {
    const ScopedText empty{make_resource_text(reader_tag_text_004c8950)};
    assign_reference(localPath, empty.object);
}

void reset_context_local_patch_path(UpdaterContext& context) {
    const ScopedCountedString empty([&](CountedString& value) {
        initialize_updater_string(value);
        fill_startup_text(value, reader_tag_text_004c8950);
    });
    assign_string_00404580(context.readerTag, empty.value, 0, 0xffffffffu); // 00458030
}

// 00457E30 selects the first offer with the same file size, not a name or CRC match.
// If no offer matches, message 0x2387 asks whether to use the file anyway.
bool accept_local_patch_00457e30(UpdaterContext& context, Window* window, const CountedString& path) {
    context.selectedPatch = nullptr;
    const auto size = get_download_file_size_00439d20(path);
    const auto head = context.patchList.head;
    for (auto* node = head->next; node != head; node = node->next) {
        if (auto* patch = static_cast<ProductPatch*>(node->patch); patch && patch->size == size) {
            context.selectedPatch = patch;
            break;
        }
    }
    if (!context.selectedPatch) {
        auto& reader = *context_reader(&context);
        ScopedText message{nullptr}, caption{nullptr};
        reader.get_resource_text_0042f210(&message.object, 0x2387);
        reader.get_resource_text_0042f210(&caption.object, 0x236f);
        if (show_startup_message_00439110(window, &message.object, &caption.object, 3) != 3) {
            reset_context_local_patch_path(context);
            return false;
        }
    }
    assign_string_00404580(context.readerTag, path, 0, 0xffffffffu);
    return true;
}

bool browse_host_local_patch_0045f480(Ref page, const ComponentEvent& event) {
    if (event.code != 0xf) return false;
    auto& context = *context_004345e0();
    auto& reader = *context_reader(&context);
    auto* const window = reinterpret_cast<Window*>(resolve_view_context_00406190(page, nullptr));
    ScopedText filterCaption{nullptr}, title{nullptr};
    reader.get_resource_text_0042f210(&filterCaption.object, 0x584);
    reader.get_resource_text_0042f210(&title.object, 0x587);
    const ScopedCountedString filterName([&](CountedString& value) { copy_text_bytes_0041c0d0(filterCaption.object, &value); });
    const ScopedCountedString titleBytes([&](CountedString& value) { copy_text_bytes_0041c0d0(title.object, &value); });
    const ScopedCountedString folder([&](CountedString& value) { copy_patch_folder_00433f00(&context, nullptr, &value); });
    // 0040F1D0 builds a single filter pair in this mode and appends two final NUL bytes.
    constexpr char fileSpec[] = "*.exe\0\0";
    const ScopedCountedString filter([&](CountedString& value) {
        value = {};
        const auto offset = filterName.value.length + 1;
        if (reserve_counted_string(value, offset + sizeof(fileSpec))) {
            if (filterName.value.length) std::memcpy(value.bytes, filterName.value.bytes, filterName.value.length);
            value.bytes[offset - 1] = '\0';
            std::memcpy(value.bytes + offset, fileSpec, sizeof(fileSpec));
            value.length = offset + sizeof(fileSpec) - 1;
        }
    });
    char path[0x2000];
    path[0] = '\0';
    OPENFILENAMEA request{};
    request.lStructSize = OPENFILENAME_SIZE_VERSION_400A;
    request.hwndOwner = field<HWND, 0xc4>(window);
    request.lpstrFilter = filter.value.bytes;
    request.lpstrInitialDir = folder.value.length ? folder.value.bytes : nullptr;
    request.lpstrTitle = titleBytes.value.bytes ? titleBytes.value.bytes : "";
    request.lpstrFile = path;
    request.nMaxFile = 0x1fff;
    request.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameA(&request)) return true;

    auto& localPath = field<HostSelectionPage, 0>(page).localPath;
    const ScopedText chosen{make_resource_text(path)};
    assign_reference(localPath, chosen.object);
    const ScopedCountedString bytes([&](CountedString& value) { copy_text_bytes_0041c0d0(localPath, &value); });
    if (accept_local_patch_00457e30(context, window, bytes.value)) method<Method, 0xb4>(page)(page);
    else reset_host_local_path(localPath);
    return true;
}

void set_selected_host_patch(const HostSelectionPage& page) {
    const auto row = selected_host_row(page);
    context_004345e0()->selectedPatch = row ? row->patch : nullptr;
}

void __fastcall host_selection_event_0045f8b0(Ref page, void*, ComponentEvent* event) {
    const auto& children = field<HostSelectionPage, 0>(page);
    if (event->source == children.help && handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event)))
        return;
    if (event->source == children.back && back_on_press_00461860(page, *event)) return;
    const auto control = field<Ref, 8>(page);
    if (event->source == children.next && event->code == 0xf) { // 0045F7D0
        set_selected_host_patch(children);
        advance_update_control_00443050(control);
        return;
    }
    if (event->source == children.proxy && event->code == 0xf) { // 0045F7B0
        select_update_control_page_00442f80(control, 2);
        return;
    }
    if (event->source == children.browse && browse_host_local_patch_0045f480(page, *event)) return;
    if (event->source == reinterpret_cast<Ref>(host_report_area(children))) { // 0045F820
        if (event->code == 0x16) {
            set_selected_host_patch(children);
            update_host_status_0045f170(children);
            update_host_next_0045f130(children);
            return;
        }
        // The native RTTI check at 0048CE19 targets ListItemClickedEvent (004BF970).
        if (event->code == 0x17 && field<NativeMethod const*, 0>(event) == list_item_clicked_event_vtable_004a7b08 &&
            field<BYTE, 0x24>(event)) {
            method<Method, 0xb4>(page)(page);
            return;
        }
    }
    component_event_00405ea0(page, nullptr, event);
}

NativeMethod const host_selection_page_vtable_004a9888[47]{
    SIERRAUP_SCROLL_SLOTS(delete_host_selection_page_0045dcb0, container_resize_004067e0,
        container_paint_004068e0, container_button_down_00406c80, container_drag_00406c10,
        container_forward_wheel_00406bb0, container_set_cursor_00407690, host_selection_event_0045f8b0,
        container_child_visibility_004077f0, container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(press_host_selection_back_0045dc90),
    reinterpret_cast<NativeMethod>(press_host_selection_next_0045dca0),
    reinterpret_cast<NativeMethod>(build_host_selection_page_0045de60),
};

} // namespace

Ref __fastcall construct_host_selection_page_0045db10(void* storage, void*) {
    auto& children = *::new (storage) HostSelectionPage{};
    construct_root_view_00406210(storage); // 00483EF0 also sets the table replaced here.
    const auto page = static_cast<Ref>(storage);
    children.localPath = retain(get_command_seed());
    field<NativeMethod const*, 0>(page) = host_selection_page_vtable_004a9888;
    host_selection_page_004c8f58 = page;
    UpdaterCleanup cleanup{[&] { destroy_host_selection_page_0045dcd0(page); }};
    auto& workers = field<UpdateControlWorkers, 0xcc>(get_update_control_00442230());
    append_update_control_listener(workers.requests[3].listeners, &hostSelectionListener); // Controller +0x108
    append_update_control_listener(workers.requests[4].listeners, &hostSelectionListener); // Controller +0x11c
    build_host_selection_page_0045de60(page, nullptr);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_host_selection_page_0045f320(Ref page, void*, BYTE active) {
    set_component_visible_00405ee0(page, active);
    if (!active) return;
    auto& children = field<HostSelectionPage, 0>(page);
    reset_host_local_path(children.localPath);
    reset_context_local_patch_path(*context_004345e0());
    update_host_status_0045f170(children);
    refresh_host_report_0045eb40(children);
    update_host_next_0045f130(children);
    request_component_focus_00406100(selected_host_row(children) ? children.next : children.report);
}
