// The worker starts install AsyncOp completions before queueing each operation.
void __fastcall start_dns_worker_004541b0(void* workers);
void __fastcall start_motd_worker_004546b0(void* workers);
void __fastcall start_directory_worker_00455090(void* workers);
void __fastcall start_updater_version_worker_00455920(void* workers);
void __fastcall start_product_version_worker_00455f30(void* workers);
void __fastcall complete_dns_worker_00454030(void* workers, void*, Ref operation);

namespace {

using UpdateControlListener = void (__thiscall*)(void*, UpdateControlRequest*);
using UpdateControlWorkerStart = void (__fastcall*)(void*);

void dispatch_update_control_listeners(UpdateControlRequest& request) {
    const auto& list = request.listeners.list;
    for (auto* node = list.head->next; node != list.head; node = node->next) {
        if (const auto callback = node->callback)
            method<UpdateControlListener, 0>(callback)(callback, &request);
    }
}

// 00454340 receives an owned reference from the AsyncOp scheduler.
struct UpdateWorkerCompletion {
    NativeMethod const* table;
    LONG references;
    void (__fastcall* invoke)(void*, void*, Ref);
};
static_assert(sizeof(UpdateWorkerCompletion) == 0xc);

void __fastcall forward_update_worker_completion_00454340(UpdateWorkerCompletion* completion, void*, Ref operation) {
    const ScopedText owner{operation};
    if (const auto workers = update_control_workers_004c8f10)
        completion->invoke(workers, nullptr, operation);
}

NativeMethod const update_worker_completion_vtable_004a9620[]{
    reinterpret_cast<NativeMethod>(delete_ref_base_00401f00),
    reinterpret_cast<NativeMethod>(forward_update_worker_completion_00454340),
};

void set_update_worker_completion(Ref operation, void (__fastcall* invoke)(void*, void*, Ref)) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(UpdateWorkerCompletion));
    auto* const completion = storage ? ::new (storage)
        UpdateWorkerCompletion{update_worker_completion_vtable_004a9620, 0, invoke} : nullptr;
    assign_reference(field<Ref, 0x20>(operation), reinterpret_cast<Ref>(completion));
}

// 0043CB30 publishes a pending operation before running or queueing it.
DWORD run_update_transport_operation_0043cb30(Ref operation, DWORD mode, DWORD timeout) {
    auto& lock = field<CRITICAL_SECTION, 8>(operation);
    auto& status = field<DWORD, 0x34>(operation);
    {
        EnterCriticalSection(&lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&lock); }};
        if (status == transport_pending) return status;
        if (field<BYTE, 0x38>(operation)) return 0x186a5;
        status = transport_pending;
        field<BYTE, 0x39>(operation) = 0;
    }
    field<DWORD, 0x28>(operation) = GetTickCount();
    field<DWORD, 0x2c>(operation) = timeout;
    field<DWORD, 0x30>(operation) = mode;
    if (mode != 1) {
        method<Method, 4>(operation)(operation);
        finish_transport_operation_0043c9d0(operation);
    } else if (field<BYTE, 0x3a>(operation)) {
        start_transport_operation_0043caf0(operation);
    } else if (const auto queue = field<void*, 0x24>(operation)) {
        queue_socket_operation_0043cf10(queue, nullptr, operation);
    } else {
        queue_default_socket_operation_00438f60(operation);
    }
    return status;
}

struct UpdateDnsOperation {
    NativeMethod const* table;
    LONG references;
    CRITICAL_SECTION lock;
    Ref completion;
    void* queue;
    DWORD started, timeout, mode, status;
    BYTE completing, killed, startImmediately;
    void* timer;
    void* timerEntry;
    CountedString host;
    TransportSocketAddress endpoint;
};
static_assert(sizeof(UpdateDnsOperation) == 0x7c && offsetof(UpdateDnsOperation, host) == 0x44 &&
    offsetof(UpdateDnsOperation, endpoint) == 0x54);

void* __fastcall delete_update_dns_00482a30(UpdateDnsOperation* operation, void*, unsigned flags) {
    release_string(operation->endpoint.host);
    release_string(operation->host);
    release(operation->completion);
    DeleteCriticalSection(&operation->lock);
    operation->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(operation);
    return operation;
}

// 00482B70 owns the operation through the detached DNS worker.
struct UpdateDnsThread {
    alignas(4) std::byte worker[0x18];
    Ref operation;
};
static_assert(sizeof(UpdateDnsThread) == 0x1c);

void __fastcall resolve_update_dns_00482b70(UpdateDnsThread* thread) {
    const auto operation = thread->operation;
    auto& dns = field<UpdateDnsOperation, 0>(operation);
    auto& endpoint = dns.endpoint;
    endpoint.address = {};
    endpoint.valid = 0;
    const char* const name = dns.host.bytes ? dns.host.bytes : "";
    auto address = inet_addr(name);
    if (address == INADDR_NONE) {
        const auto* const host = gethostbyname(name);
        if (!host) {
            set_transport_operation_status_0043c880(operation, nullptr, 0x186ae);
            return;
        }
        std::memcpy(&address, host->h_addr_list[0], sizeof(address));
    }
    if (endpoint.keepHostName) assign_string_00404580(endpoint.host, dns.host, 0, 0xffffffffu);
    else erase_counted_string(endpoint.host, 0, endpoint.host.length);
    endpoint.address.sin_family = AF_INET;
    endpoint.address.sin_addr.s_addr = address;
    endpoint.valid = 1;
    set_transport_operation_status_0043c880(operation, nullptr, 0);
}

extern NativeMethod const update_dns_thread_vtable_004a9f94[6];

void* __fastcall delete_update_dns_thread_00482bb0(UpdateDnsThread* thread, void*, unsigned flags) {
    field<NativeMethod const*, 0>(thread) = update_dns_thread_vtable_004a9f94;
    {
        UpdaterCleanup base{[&] { destroy_worker_base_00440010(thread); }};
        release(thread->operation);
    }
    if (flags & 1u) crt_free_0048f17d(thread);
    return thread;
}

NativeMethod const update_dns_thread_vtable_004a9f94[6]{
    reinterpret_cast<NativeMethod>(launch_primary_worker_00404340),
    reinterpret_cast<NativeMethod>(join_primary_worker_00404390),
    reinterpret_cast<NativeMethod>(is_primary_worker_thread_004043a0),
    reinterpret_cast<NativeMethod>(resolve_update_dns_00482b70),
    reinterpret_cast<NativeMethod>(delete_update_dns_thread_00482bb0),
    reinterpret_cast<NativeMethod>(worker_signal_00440080),
};

void __fastcall launch_update_dns_00482ad0(Ref operation) {
    auto* const thread = ::new (cpp_allocate_0048c65e(sizeof(UpdateDnsThread))) UpdateDnsThread;
    construct_worker_base_0043ff90(thread);
    thread->operation = retain(operation);
    field<NativeMethod const*, 0>(thread) = update_dns_thread_vtable_004a9f94;
    field<BYTE, 6>(thread) = 1;
    start_worker(thread);
}

NativeMethod const update_dns_vtable_004a9f84[]{
    reinterpret_cast<NativeMethod>(delete_update_dns_00482a30),
    reinterpret_cast<NativeMethod>(launch_update_dns_00482ad0),
    reinterpret_cast<NativeMethod>(worker_noop_00402370), // Inherited AsyncOp completion hook.
};

Ref construct_update_dns_00482890(void* storage, const CountedString& host) {
    auto& operation = *::new (storage) UpdateDnsOperation{};
    InitializeCriticalSection(&operation.lock);
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&operation.lock); }};
    operation.host.allocator = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&host));
    operation.table = update_dns_vtable_004a9f84;
    operation.timeout = INFINITE;
    operation.mode = 1;
    operation.status = 0x186a4;
    assign_string_00404580(operation.host, host, 0, 0xffffffffu);
    lock.dismiss();
    return static_cast<Ref>(storage);
}

void append_update_control_listener(UpdateControlListeners& owner, void* callback) {
    auto& list = owner.list;
    auto* const end = list.head;
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(UpdateControlListenerNode)))
        UpdateControlListenerNode{end, end->previous, callback};
    node->previous->next = node;
    end->previous = node;
    ++list.count;
}

int update_control_operation_status(Ref operation) {
    return field<int, 0x34>(operation);
}

// 004543C0, 00454C60, 00455280, 00455AD0 and 00456270 share this replay gate.
void start_or_replay_update_request(UpdateControlWorkers& workers, UpdateControlRequest& request,
                                   UpdateControlWorkerStart start) {
    if (workers.stopping) return;
    if (const auto operation = request.operation.object) {
        if (update_control_operation_status(operation) == 0) {
            dispatch_update_control_listeners(request);
            return;
        }
        if (field<BYTE, 0x38>(operation)) return;
    }
    start(&workers);
}

bool permits_next_update_request(Ref operation) {
    if (!operation) return false;
    switch (update_control_operation_status(operation)) {
    case 0: case -0xb00: case -0xafe: case -0xaff: return true;
    default: return false;
    }
}

// 004562C0 processes one outstanding stage per call.
void start_update_control_workers_004562c0(UpdateControlWorkers& workers) {
    if (workers.stopping) return;
    auto& [dns, motd, directory, updaterVersion, productVersion] = workers.requests;
    if (!permits_next_update_request(dns.operation.object))
        start_or_replay_update_request(workers, dns, start_dns_worker_004541b0);
    else if (!motd.operation.object || field<BYTE, 0x38>(motd.operation.object))
        start_or_replay_update_request(workers, motd, start_motd_worker_004546b0);
    else if (!permits_next_update_request(directory.operation.object))
        start_or_replay_update_request(workers, directory, start_directory_worker_00455090);
    else if (!permits_next_update_request(updaterVersion.operation.object))
        start_or_replay_update_request(workers, updaterVersion, start_updater_version_worker_00455920);
    else if (!workers.firstSelection && !permits_next_update_request(productVersion.operation.object))
        start_or_replay_update_request(workers, productVersion, start_product_version_worker_00455f30);
}

void set_update_request_text(UpdateControlRequest& request, DWORD id) {
    ScopedText text{nullptr};
    context_reader(context_004345e0())->get_resource_text_0042f210(&text.object, id);
    assign_reference(request.text.object, text.object);
}

struct MotdPage {
    alignas(4) std::byte container[0x94];
    Ref text, help, back, next;
};
static_assert(sizeof(MotdPage) == 0xa4 && offsetof(MotdPage, text) == 0x94 &&
              offsetof(MotdPage, back) == 0x9c && offsetof(MotdPage, next) == 0xa0);
Ref motd_page_004c8f78;
constexpr int system_motd_not_found = 0x186ff;
constexpr int product_motd_not_found = 0x18700;

void set_motd_button_text(ResourceReader& reader, Ref button, DWORD id) {
    ScopedText caption{nullptr};
    reader.get_resource_text_0042f210(&caption.object, id);
    set_about_label_text(button, &caption.object);
}

// 00464600 / 00464640 read the file selected by GetMOTDOp's availability flags.
// 0047E8F0 opens in text mode and skips the control byte in MOTD mode.
ResourceByteBuffer* read_motd_file_0047e8f0(Ref operation, const CountedString& path) {
    auto* const stream = open_stream_0048dac3(path.bytes ? path.bytes : "", "r");
    if (!stream) return nullptr;
    UpdaterCleanup close{[&] { close_stream_0048d885(stream); }};
    BYTE* bytes = nullptr;
    UpdaterCleanup buffer{[&] { crt_free_0048f17d(bytes); }};
    std::uint32_t used = 0, capacity = 0;
    if (field<int, 0x88>(operation) == 0) {
        BYTE marker;
        read_stream_0048db04(&marker, 1, 1, stream);
    }
    for (;;) {
        if (used == capacity) {
            if (capacity == max_string_length) throw_string_length_0048c05b();
            capacity = !capacity ? 0x400u : capacity > max_string_length / 2
                ? max_string_length : 2u * capacity;
            auto* const grown = static_cast<BYTE*>(crt_reallocate_004902b1(bytes, capacity + 1));
            if (!grown) throw std::bad_alloc();
            bytes = grown;
        }
        const auto chunk = (std::min)(capacity - used, std::uint32_t{0x400});
        const auto count = read_stream_0048db04(bytes + used, 1, chunk, stream);
        used += static_cast<std::uint32_t>(count);
        if (count != chunk) break;
    }
    bytes[used] = 0;
    close.dismiss();
    close_stream_0048d885(stream);
    auto* const storage = cpp_allocate_0048c65e(sizeof(ResourceByteBuffer));
    if (!storage) return nullptr;
    buffer.dismiss();
    return retain(::new (storage) ResourceByteBuffer{resource_byte_buffer_vtable_004a9330, 0, bytes, used + 1u});
}

void __fastcall show_motd_dns_error_00463ff0(Ref page, void*, UpdateControlRequest* request) {
    if (!update_control_operation_status(request->operation.object) ||
        (field<BYTE, 0x20>(page) & 1u)) return;
    auto& reader = *context_reader(context_004345e0());
    ScopedText caption{nullptr}, message{nullptr};
    reader.get_resource_text_0042f210(&caption.object, 0x2389);
    reader.get_resource_text_0042f210(&message.object, 0x2388);
    auto* const window = reinterpret_cast<Window*>(resolve_view_context_00406190(page, nullptr));
    show_startup_message_00439110(window, &message.object, &caption.object, 1);
}

void __fastcall show_downloaded_motd_00464100(Ref page, void*, UpdateControlRequest* request) {
    const auto operation = request->operation.object;
    startup_log_00439070("Retrieved MotD.\n");
    auto& reader = *context_reader(context_004345e0());
    auto& children = field<MotdPage, 0>(page);
    auto* const product = field<BYTE, 0xad>(operation)
        ? read_motd_file_0047e8f0(operation, field<CountedString, 0xd0>(operation)) : nullptr;
    const ScopedText productOwner{reinterpret_cast<Ref>(product)};
    auto* const system = field<BYTE, 0xac>(operation)
        ? read_motd_file_0047e8f0(operation, field<CountedString, 0xc0>(operation)) : nullptr;
    const ScopedText systemOwner{reinterpret_cast<Ref>(system)};
    ScopedText message{system ? make_resource_text(reinterpret_cast<const char*>(system->bytes))
                              : retain(get_command_seed())};
    const auto hasText = [&] { return field<WORD, 0xc>(message.object) != 0; };
    const auto appendParagraph = [&](Ref paragraph) {
        if (hasText()) {
            const ScopedText gap{make_resource_text("\n\n")};
            append_about_version_00401cc0(message.object, gap.object);
        }
        append_about_version_00401cc0(message.object, paragraph);
    };
    if (product) {
        const ScopedText paragraph{make_resource_text(reinterpret_cast<const char*>(product->bytes))};
        appendParagraph(paragraph.object);
    }
    const int status = update_control_operation_status(operation);
    if (status == system_motd_not_found || status == product_motd_not_found) {
        ScopedText notFound{nullptr};
        reader.get_resource_text_0042f210(&notFound.object, status == system_motd_not_found ? 0x238c : 0x238d);
        appendParagraph(notFound.object);
    }
    if (!hasText()) {
        release(std::exchange(message.object, nullptr));
        reader.get_resource_text_0042f210(&message.object, 0x238f);
    }
    if (hasText()) {
        clear_text_area_00415040(children.text, 0);
        append_text_area_00416c00(children.text, &message.object, 0);
        set_scroll_horizontal_004128c0(children.text, 0);
    }
    set_motd_button_text(reader, children.next, 0xee2);
    method<Method, 0x60>(children.next)(children.next);
}

using MotdListenerFunction = void (__fastcall*)(Ref, void*, UpdateControlRequest*);
struct MotdListener {
    NativeMethod const* table;
    MotdListenerFunction invoke;
};
static_assert(sizeof(MotdListener) == 8);

void __fastcall forward_motd_listener_00463ec0(MotdListener* listener, void*, UpdateControlRequest* request) {
    if (const auto page = motd_page_004c8f78) listener->invoke(page, nullptr, request);
}

NativeMethod const motd_listener_vtable_004a9bd8[]{
    reinterpret_cast<NativeMethod>(forward_motd_listener_00463ec0),
};
// Stock allocates one 8-byte object per registration. The list borrows the object,
// and the thunk resolves the current singleton page rather than storing a page pointer.
// Reuse the two stateless records; each controller still gets its own list nodes.
MotdListener motdDnsListener{motd_listener_vtable_004a9bd8, show_motd_dns_error_00463ff0};
MotdListener motdDownloadListener{motd_listener_vtable_004a9bd8, show_downloaded_motd_00464100};

void __fastcall motd_page_event_00464ef0(Ref page, void*, ComponentEvent* event) {
    const auto& children = field<MotdPage, 0>(page);
    if (event->code == 0xf) {
        if (event->source == children.help && handle_page_help_press_00459b20(page, nullptr, reinterpret_cast<Ref>(event)))
            return;
        if (event->source == children.back) {
            if (const auto control = field<Ref, 8>(page)) select_update_control_page_00442f80(control, 1);
            return;
        }
        if (event->source == children.next) {
            if (const auto control = field<Ref, 8>(page)) advance_update_control_00443050(control);
            return;
        }
    }
    component_event_00405ea0(page, nullptr, event);
}

void __fastcall activate_motd_back_0045fbb0(Ref page, void*) {
    const auto button = field<MotdPage, 0>(page).back;
    method<Method, 0x90>(button)(button);
}

void __fastcall activate_motd_next_0045fbc0(Ref page, void*) {
    const auto button = field<MotdPage, 0>(page).next;
    method<Method, 0x90>(button)(button);
}

void* __fastcall delete_motd_page_00463ee0(Ref page, void*, unsigned flags);
NativeMethod const motd_page_vtable_004a9be0[46]{
    SIERRAUP_SCROLL_SLOTS(delete_motd_page_00463ee0, container_resize_004067e0, container_paint_004068e0,
        container_button_down_00406c80, container_drag_00406c10, container_forward_wheel_00406bb0,
        container_set_cursor_00407690, motd_page_event_00464ef0,
        container_child_visibility_004077f0, container_invalidate_behind_00406cc0),
    reinterpret_cast<NativeMethod>(activate_motd_back_0045fbb0),
    reinterpret_cast<NativeMethod>(activate_motd_next_0045fbc0),
};

void destroy_motd_page_00463f00(Ref page) {
    auto& children = field<MotdPage, 0>(page);
    field<NativeMethod const*, 0>(page) = motd_page_vtable_004a9be0;
    motd_page_004c8f78 = nullptr;
    UpdaterCleanup base{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(page)); }};
    const ScopedText text{children.text}, help{children.help}, back{children.back}, next{children.next};
}

void* __fastcall delete_motd_page_00463ee0(Ref page, void*, unsigned flags) {
    destroy_motd_page_00463f00(page);
    if (flags & 1u) crt_free_0048f17d(page);
    return page;
}

void build_motd_page_004646c0(Ref page) {
    auto& children = field<MotdPage, 0>(page);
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

    resolve_view_context_00406190(page, nullptr);
    ScopedText backgroundImage{nullptr};
    get_dialog_image_0042eb60(reader, &backgroundImage.object, 0xfa1);
    const ScopedText background{makeImage(backgroundImage.object)};
    place(background.object, 3, page);
    makeButton(children.help, 0xee0);
    place(children.help, 0x9000, page, 10, -10);
    makeButton(children.next, 0xee2);
    const LONG normalWidth = field<LONG, 0x18>(children.next);
    set_motd_button_text(reader, children.next, 0xee3);
    measure_about_control(children.next);
    if (field<LONG, 0x18>(children.next) < normalWidth)
        set_view_extent_004057f0(children.next, normalWidth, field<LONG, 0x1c>(children.next), true);
    place(children.next, 0xa000, page, -10, -10);
    makeButton(children.back, 0xee1);
    place(children.back, 0x8800, children.next, -10);

    const ScopedText separator{retain(allocate_view(0x3c, [](void* storage) {
        return construct_page_separator_0040db60(storage, 2);
    }))};
    place(separator.object, 0x100, children.next, 0, -6);
    place(separator.object, 0x11000, page, 6, 0, -6);

    ScopedText sideImage{nullptr};
    get_page_side_image_0042edf0(reader, &sideImage.object, 0xfa2);
    const ScopedText side{makeImage(sideImage.object)};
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

    assign_reference(children.text, allocate_view(0x1a4, construct_text_area_004149c0));
    set_text_area_background_00430e10(reader, children.text, 0xfa3);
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
    place(scroller.object, 0x40000, separator.object, 0, 0, 0, -10);
    for (const auto view : {background.object, side.object, scroller.object, separator.object,
                            children.help, children.back, children.next}) {
        select_root_handler_00406e40(root, nullptr, view);
    }
    ScopedText caption{nullptr};
    get_page_text_00430080(reader, &caption.object, 0xeda);
    append_text_area_00416c00(children.text, &caption.object, 0);
    set_scroll_horizontal_004128c0(children.text, 0);
    set_component_visible_00405ee0(children.help, page_help_callback(HelpPage::motd) != nullptr);
}

} // namespace

void __fastcall start_dns_worker_004541b0(void* storage) {
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& operation = workers.requests[0].operation.object;
    startup_log_00439070("Starting DNS Test...\n");
    assign_reference(operation, allocate_view(sizeof(UpdateDnsOperation), [](void* raw) {
        const ScopedCountedString host{[](CountedString& value) {
            value = {};
            fill_counted_text(value, "www.sierra.com");
        }};
        return construct_update_dns_00482890(raw, host.value);
    }));
    set_update_worker_completion(operation, complete_dns_worker_00454030);
    run_update_transport_operation_0043cb30(operation, 1, INFINITE);
}

void __fastcall complete_dns_worker_00454030(void* storage, void*, Ref operation) {
    if (field<BYTE, 0x39>(operation)) return;
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& request = workers.requests[0];
    const int status = update_control_operation_status(operation);
    set_update_request_text(request, status == 0 ? 0x238a : 0x2388);
    dispatch_update_control_listeners(request);
    if (!update_control_operation_status(operation)) start_update_control_workers_004562c0(workers);
}

void __fastcall complete_motd_worker_00454410(void* storage, void*, Ref operation) {
    if (field<BYTE, 0x39>(operation)) return;
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& request = workers.requests[1];
    switch (const int status = update_control_operation_status(operation)) {
    case 0: set_update_request_text(request, 0x238a); break;
    case system_motd_not_found: set_update_request_text(request, 0x238c); break;
    case product_motd_not_found: set_update_request_text(request, 0x238d); break;
    default: {
        set_update_request_text(request, 0x238e);
        const ScopedText key{make_resource_text("%ERROR%")};
        const ScopedText error{make_resource_text(transport_status_name_00482d80(status))};
        replace_resource_text_0043ac70(&request.text.object, &key.object, &error.object);
        break;
    }
    }
    if (update_control_operation_status(operation)) workers.flag74 = 1;
    dispatch_update_control_listeners(request);
    start_update_control_workers_004562c0(workers);
}

Ref __fastcall construct_motd_page_00463d70(void* storage, void*) {
    auto& children = *::new (storage) MotdPage;
    construct_root_view_00406210(storage);
    const auto page = static_cast<Ref>(storage);
    children.text = children.help = children.back = children.next = nullptr;
    field<NativeMethod const*, 0>(page) = motd_page_vtable_004a9be0;
    UpdaterCleanup cleanup{[&] { destroy_motd_page_00463f00(page); }};
    motd_page_004c8f78 = page;
    auto& workers = field<UpdateControlWorkers, 0xcc>(get_update_control_00442230());
    append_update_control_listener(workers.requests[0].listeners, &motdDnsListener);
    append_update_control_listener(workers.requests[1].listeners, &motdDownloadListener);
    build_motd_page_004646c0(page);
    cleanup.dismiss();
    return page;
}

void __fastcall activate_motd_page_00464680(Ref page, void*, BYTE active) {
    set_component_visible_00405ee0(page, active);
    if (!active) return;
    request_component_focus_00406100(field<MotdPage, 0>(page).next);
    start_update_control_workers_004562c0(field<UpdateControlWorkers, 0xcc>(get_update_control_00442230()));
}
