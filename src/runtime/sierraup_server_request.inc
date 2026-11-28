namespace {

struct ServerRequestOp {
    SocketAsyncPrefix async;
    TrackedTransportOwner tracked;
    TransportNativeSocket* socket;
    Ref authContext;
    DWORD authMode;
    BYTE frameWidth;
    DWORD connectTimeout, sendTimeout, receiveTimeout;
    UpdaterList<ServerContextListNode> servers;
    ServerContextListNode* next;
    Ref authSession;
    BYTE cachedSession, retainPosition;
    TransportSocketAddress server;
    BYTE autoAuthenticate;
    DWORD authStatus;
    BYTE sameFailure;
    DWORD lastFailure;
    Ref settings;
    ResourceByteBuffer *outgoing, *incoming;
};
static_assert(sizeof(ServerRequestOp) == 0x100 && offsetof(ServerRequestOp, tracked) == 0x44 &&
              offsetof(ServerRequestOp, socket) == 0x88 && offsetof(ServerRequestOp, frameWidth) == 0x94 &&
              offsetof(ServerRequestOp, servers) == 0xa4 && offsetof(ServerRequestOp, server) == 0xbc &&
              offsetof(ServerRequestOp, settings) == 0xf4 && offsetof(ServerRequestOp, incoming) == 0xfc);

constexpr DWORD retry_server = 0x186d8, send_server_request = 0x186d9, receive_server_reply = 0x186da;
constexpr DWORD wait_server_reply = 0x186db, retry_cached_server = 0x186dc;
std::uint64_t framed_output_count_004c8eb0, framed_input_count_004c8eb8;

Ref server_request_ref(ServerRequestOp& request) { return reinterpret_cast<Ref>(&request); }

void record_server_request_failure_0044a560(Ref operation, DWORD status) {
    auto& request = field<ServerRequestOp, 0>(operation);
    if (request.lastFailure == 0x186a4) request.sameFailure = 1;
    else if (status != request.lastFailure) request.sameFailure = 0;
    request.lastFailure = status;
}

DWORD __fastcall invalid_server_reply_0044a5a0(Ref operation) {
    record_server_request_failure_0044a560(operation, 0x186de);
    return retry_server;
}

void link_server_context_row(ServerContextListNode* row, ServerContextListNode* after) {
    row->next = after;
    row->previous = after->previous;
    after->previous->next = row;
    after->previous = row;
}

void detach_server_context_row(ServerContextListNode* row) {
    row->previous->next = row->next;
    row->next->previous = row->previous;
}

void copy_server_context_address(TransportSocketAddress& address, const TransportSocketAddress& source) {
    address.keepHostName = source.keepHostName;
    assign_string_00404580(address.host, source.host, 0, MAXDWORD);
    address.address = source.address;
    address.valid = source.valid;
}

// 00449E40 shuffles a new server list once, then deep-copies it into the operation.
void copy_server_context_list_00449e40(ServerContext& source, UpdaterList<ServerContextListNode>& target) {
    EnterCriticalSection(&source.lock);
    const UpdaterCleanup unlock{[&] { LeaveCriticalSection(&source.lock); }};
    auto* const end = source.list.head;
    if (source.field08 && !source.field09) {
        if (const auto count = source.list.count) {
            auto** const rows = static_cast<ServerContextListNode**>(cpp_allocate_0048c65e(count * sizeof(void*)));
            const UpdaterCleanup releaseRows{[&] { crt_free_0048f17d(rows); }};
            auto** next = rows;
            for (auto* row = end->next; row != end; row = row->next) *next++ = row;
            std::srand(static_cast<unsigned>(_time32(nullptr)));
            for (DWORD i = 1; i < count; ++i) std::swap(rows[i], rows[std::rand() % (i + 1)]);
            end->next = end->previous = end;
            for (DWORD i = 0; i < count; ++i) link_server_context_row(rows[i], end);
        }
        source.field09 = 1;
    }
    clear_updater_list(target, [](ServerContextListNode& row) { release_string(row.text); });
    for (auto* row = end->next; row != end; row = row->next) {
        auto* const copy = ::new (cpp_allocate_0048c65e(sizeof(ServerContextListNode))) ServerContextListNode{};
        UpdaterCleanup lifetime{[&] { release_string(copy->text); crt_free_0048f17d(copy); }};
        copy_server_context_address(field<TransportSocketAddress, 8>(copy), field<TransportSocketAddress, 8>(row));
        link_server_context_row(copy, target.head);
        ++target.count;
        lifetime.dismiss();
    }
}

void demote_failed_server_0044a0a0(ServerContext& settings, const TransportSocketAddress& endpoint) {
    EnterCriticalSection(&settings.lock);
    const UpdaterCleanup unlock{[&] { LeaveCriticalSection(&settings.lock); }};
    const auto& tree = settings.tree;
    for (auto* node = tree.header->parent; node != tree.nil;) {
        const auto& address = field<TransportSocketAddress, 0xc>(node);
        const int order = std::memcmp(&endpoint.address.sin_port, &address.address.sin_port, 6);
        if (!order) {
            auto* const row = field<ServerContextListNode*, 0x34>(node);
            detach_server_context_row(row);
            link_server_context_row(row, settings.list.head);
            return;
        }
        node = node->child(order > 0);
    }
}

struct FramedServerReceive {
    SocketBytesChild receive;
    ResourceByteBuffer* result;
    DWORD stage;
};
static_assert(sizeof(FramedServerReceive) == 0xac && offsetof(FramedServerReceive, result) == 0xa4);

DWORD apply_socket_frame_filters_0044d490(TransportNativeSocket& socket, ResourceByteBuffer*& packet, bool outgoing) {
    EnterCriticalSection(&socket.lock);
    const UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket.lock); }};
    const auto* const sentinel = socket.queue.head;
    using Filter = DWORD (__thiscall*)(Ref, ResourceByteBuffer**);
    if (outgoing) {
        for (auto* node = sentinel->next; node != sentinel; node = node->next) {
            if (const auto status = method<Filter, 4>(node->operation)(node->operation, &packet)) return status;
        }
    } else {
        for (auto* node = sentinel->previous; node != sentinel; node = node->previous) {
            if (const auto status = method<Filter, 8>(node->operation)(node->operation, &packet)) return status;
        }
    }
    return 0;
}

DWORD finish_framed_server_receive_00450c00(FramedServerReceive& frame) {
    add_native_socket_stat(framed_input_count_004c8eb8, 1);
    assign_reference(frame.result, frame.receive.result);
    return apply_socket_frame_filters_0044d490(*frame.receive.op.readiness.socket, frame.result, false);
}

DWORD read_server_frame_size_00450aa0(FramedServerReceive& frame) {
    frame.stage = 2;
    const auto width = frame.receive.target;
    const auto* const length = frame.receive.result->bytes;
    DWORD total = 0;
    for (DWORD i = 0; i < width; ++i) total |= DWORD{length[i]} << (8 * i);
    if (total <= width || total >= 0x3e800) return 0x186b7;
    frame.receive.target = total - width;
    const auto status = start_socket_bytes_child_004503a0(&frame.receive);
    return status ? status : finish_framed_server_receive_00450c00(frame);
}

DWORD __fastcall start_framed_server_receive_00450a50(FramedServerReceive* frame) {
    frame->stage = 1;
    const auto width = frame->receive.op.readiness.socket->mode;
    if (width != 1 && width != 2 && width != 4) return 0x186b6;
    frame->receive.target = width;
    const auto status = start_socket_bytes_child_004503a0(&frame->receive);
    return status ? status : read_server_frame_size_00450aa0(*frame);
}

DWORD __fastcall poll_framed_server_receive_00450d00(FramedServerReceive* frame) {
    const auto status = poll_socket_bytes_child_00450430(&frame->receive);
    if (status) return status;
    return frame->stage == 1 ? read_server_frame_size_00450aa0(*frame) : finish_framed_server_receive_00450c00(*frame);
}

void* __fastcall delete_framed_server_receive_00449780(FramedServerReceive* frame, void*, unsigned flags) {
    release(frame->result);
    return delete_socket_bytes_child_00450310(&frame->receive, nullptr, flags);
}

Ref make_framed_server_receive_00449700(TransportNativeSocket* socket);
Ref __fastcall clone_framed_server_receive_00449700(FramedServerReceive* frame) {
    return make_framed_server_receive_00449700(frame->receive.op.readiness.socket);
}
NativeMethod const framed_server_receive_vtable_004a9464[]{
    reinterpret_cast<NativeMethod>(delete_framed_server_receive_00449780),
    reinterpret_cast<NativeMethod>(start_socket_operation_00450ec0),
    reinterpret_cast<NativeMethod>(cleanup_socket_bytes_child_004508a0),
    reinterpret_cast<NativeMethod>(start_framed_server_receive_00450a50),
    reinterpret_cast<NativeMethod>(poll_framed_server_receive_00450d00),
    reinterpret_cast<NativeMethod>(clone_framed_server_receive_00449700),
};

Ref make_framed_server_receive_00449700(TransportNativeSocket* socket) {
    auto* const frame = ::new (cpp_allocate_0048c65e(sizeof(FramedServerReceive))) FramedServerReceive{};
    auto& child = frame->receive;
    initialize_socket_child_00448ec0(child.op, socket);
    child.input = {socket_receive_buffer_vtable_004a936c, 0, 1, 0, 0, nullptr};
    child.op.async.methods = framed_server_receive_vtable_004a9464;
    child.op.readiness.interests[0] = 1;
    return reinterpret_cast<Ref>(frame);
}

DWORD server_request_budget(const ServerRequestOp& request, DWORD stage) {
    return request.async.mode == 1 ? stage : (std::min)(stage, socket_child_timeout_0043cc70(request.async));
}

void queue_server_request_child_0044aa90(ServerRequestOp& request, Ref child, DWORD timeout) {
    track_transport_child_0043d6a0(server_request_ref(request), nullptr, child, 1);
    queue_transport_socket_child_0044fca0(*request.socket, child, timeout);
}

void receive_server_frame_0044e630(ServerRequestOp& request) {
    queue_server_request_child_0044aa90(request, make_framed_server_receive_00449700(nullptr), request.receiveTimeout);
}

DWORD write_server_request_0044b000(ServerRequestOp& request) {
    const auto op = server_request_ref(request);
    auto write = method<DWORD (__thiscall*)(Ref), 0x10>(op);
    DWORD action;
    do {
        action = write(op);
        if (action != send_server_request && action != receive_server_reply) return action;
        auto* packet = retain(request.outgoing);
        const UpdaterCleanup owner{[&] { release(packet); }};
        if (const auto status = apply_socket_frame_filters_0044d490(*request.socket, packet, true)) {
            record_server_request_failure_0044a560(op, status);
            return retry_server;
        }
        const ScopedText send{retain(make_transport_send_child(request.socket, packet))};
        if (request.async.mode == 1) queue_server_request_child_0044aa90(request, send.object, request.sendTimeout);
        else {
            const auto status = run_update_transport_operation_0043cb30(send.object, 2,
                server_request_budget(request, request.sendTimeout));
            if (status) {
                record_server_request_failure_0044a560(op, status);
                return retry_server;
            }
            add_native_socket_stat(framed_output_count_004c8eb0, 1);
        }
    } while (action != receive_server_reply);
    if (request.async.mode == 1) receive_server_frame_0044e630(request);
    return action;
}

void close_server_request_socket(ServerRequestOp& request) {
    if (auto* const socket = request.socket) {
        close_native_socket_0044e1f0(*socket);
        assign_reference(request.socket, static_cast<TransportNativeSocket*>(nullptr));
    }
}

bool advance_server_request_0044ad30(ServerRequestOp& request) {
    const auto op = server_request_ref(request);
    while (request.async.status == transport_pending) {
        clear_tracked_transport_owner_0043d520(&request.tracked);
        method<Method, 0x18>(op)(op);
        close_server_request_socket(request);
        if (request.next != request.servers.head && !request.retainPosition && request.settings)
            demote_failed_server_0044a0a0(field<ServerContext, 0>(request.settings), request.server);
        if (request.next == request.servers.head) {
            set_transport_operation_status_0043c880(op, nullptr, request.sameFailure ? request.lastFailure : 0x186d5);
            return false;
        }
        auto* const storage = cpp_allocate_0048c65e(sizeof(HttpTransportSocket));
        UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
        assign_reference(request.socket, construct_http_socket(storage, 0));
        allocation.dismiss();
        request.socket->mode = request.frameWidth;
        copy_server_context_address(request.server, field<TransportSocketAddress, 8>(request.next));
        request.cachedSession = request.retainPosition = 0;
        request.next = request.next->next;

        const ScopedText connect{retain(make_transport_connect_child(request.socket, request.server))};
        if (request.async.mode == 1) {
            queue_server_request_child_0044aa90(request, connect.object, request.connectTimeout);
            if (write_server_request_0044b000(request) != retry_server) return true;
        } else {
            const auto status = run_update_transport_operation_0043cb30(connect.object, 2,
                server_request_budget(request, request.connectTimeout));
            if (!status) return true;
            record_server_request_failure_0044a560(op, status);
        }
        if (!socket_child_timeout_0043cc70(request.async) && request.async.mode != 1) {
            set_transport_operation_status_0043c880(op, nullptr, transport_timed_out);
            return false;
        }
    }
    return false;
}

DWORD parse_server_reply(Ref operation, ResourceByteBuffer* packet) {
    assign_reference(field<ServerRequestOp, 0>(operation).incoming, packet);
    try {
        return method<DWORD (__thiscall*)(Ref), 0x14>(operation)(operation);
    } catch (const WONAPI::ReadBufferException&) {
        record_server_request_failure_0044a560(operation, 0x186df);
        return retry_server;
    }
}

DWORD read_blocking_server_reply_0044b280(ServerRequestOp& request) {
    const auto op = server_request_ref(request);
    for (;;) {
        const ScopedText receive{retain(make_framed_server_receive_00449700(request.socket))};
        const auto status = run_update_transport_operation_0043cb30(receive.object, 2,
            server_request_budget(request, request.receiveTimeout));
        if (status) {
            record_server_request_failure_0044a560(op, status);
            return retry_server;
        }
        const auto action = parse_server_reply(op, field<FramedServerReceive, 0>(receive.object).result);
        if (action != receive_server_reply) return action;
    }
}

void __fastcall run_server_request_0044b340(Ref operation) {
    auto& request = field<ServerRequestOp, 0>(operation);
    request.authStatus = request.lastFailure = 0x186a4;
    request.sameFailure = 0;
    if (request.settings) copy_server_context_list_00449e40(field<ServerContext, 0>(request.settings), request.servers);
    if (!request.servers.count) {
        set_transport_operation_status_0043c880(operation, nullptr, 0x186d6);
        return;
    }
    request.next = request.servers.head->next;
    request.cachedSession = request.retainPosition = 0;
    // SierraUp's directory and version operations use only the mode-zero request exchange.
    if (request.authMode) {
        set_transport_operation_status_0043c880(operation, nullptr, 0x186d7);
        return;
    }
    while (advance_server_request_0044ad30(request)) {
        if (request.async.mode == 1) return;
        for (;;) {
            auto action = write_server_request_0044b000(request);
            if (action == receive_server_reply) action = read_blocking_server_reply_0044b280(request);
            if (action == retry_server || action == retry_cached_server) break;
            if (action == send_server_request) continue;
            set_transport_operation_status_0043c880(operation, nullptr, action);
            return;
        }
        if (!socket_child_timeout_0043cc70(request.async)) {
            set_transport_operation_status_0043c880(operation, nullptr, transport_timed_out);
            return;
        }
    }
}

void __fastcall cleanup_server_request_0044b450(Ref operation) {
    auto& request = field<ServerRequestOp, 0>(operation);
    clear_tracked_transport_owner_0043d520(&request.tracked);
    if (request.async.status == transport_timed_out && request.settings)
        demote_failed_server_0044a0a0(field<ServerContext, 0>(request.settings), request.server);
    close_server_request_socket(request);
    assign_reference(request.authSession, static_cast<Ref>(nullptr));
}

BYTE __fastcall complete_server_request_child_0044aac0(Ref operation, void*, Ref child, DWORD stage) {
    auto& request = field<ServerRequestOp, 0>(operation);
    const auto& finished = field<SocketAsyncPrefix, 0>(child);
    if (finished.killed) {
        kill_transport_operation_0043c840(operation, nullptr, 1);
        return 1;
    }
    if (finished.status) {
        record_server_request_failure_0044a560(operation, finished.status);
        advance_server_request_0044ad30(request);
        return 1;
    }
    if (stage != 1) return 0;
    if (finished.methods != framed_server_receive_vtable_004a9464) return 1;
    const auto action = parse_server_reply(operation, field<FramedServerReceive, 0>(child).result);
    switch (action) {
    case retry_server: advance_server_request_0044ad30(request); break;
    case send_server_request: write_server_request_0044b000(request); break;
    case receive_server_reply: receive_server_frame_0044e630(request); break;
    case wait_server_reply: break;
    default: set_transport_operation_status_0043c880(operation, nullptr, action); break;
    }
    return 1;
}

void destroy_server_request_0044a3e0(Ref operation) {
    auto& request = field<ServerRequestOp, 0>(operation);
    release(request.incoming);
    release(request.outgoing);
    release(request.settings);
    release_string(request.server.host);
    release(request.authSession);
    clear_updater_list(request.servers, [](ServerContextListNode& row) { release_string(row.text); });
    free_updater_list_head(request.servers);
    release(request.authContext);
    release(request.socket);
    destroy_tracked_transport_owner_00478660(&request.tracked.maps);
    DeleteCriticalSection(&request.tracked.lock);
    destroy_socket_async_prefix(request.async);
}

void* __fastcall delete_server_request_004491a0(Ref operation, void*, unsigned flags) {
    destroy_server_request_0044a3e0(operation);
    if (flags & 1) crt_free_0048f17d(operation);
    return operation;
}

DWORD __fastcall build_empty_server_request_00449190(Ref) { return receive_server_reply; }
DWORD __fastcall accept_server_reply_00401ec0(Ref) { return 0; }
NativeMethod const server_request_vtable_004a9444[]{
    reinterpret_cast<NativeMethod>(delete_server_request_004491a0),
    reinterpret_cast<NativeMethod>(run_server_request_0044b340),
    reinterpret_cast<NativeMethod>(cleanup_server_request_0044b450),
    reinterpret_cast<NativeMethod>(complete_server_request_child_0044aac0),
    reinterpret_cast<NativeMethod>(build_empty_server_request_00449190),
    reinterpret_cast<NativeMethod>(accept_server_reply_00401ec0),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
};

void construct_server_request_0044a3e0(Ref operation, Ref settings) {
    auto& request = *::new (operation) ServerRequestOp{};
    initialize_socket_async_prefix(request.async);
    UpdaterCleanup base{[&] { destroy_socket_async_prefix(request.async); }};
    construct_tracked_transport_owner_0047bdb0(&request.tracked);
    UpdaterCleanup tracking{[&] {
        destroy_tracked_transport_owner_00478660(&request.tracked.maps);
        DeleteCriticalSection(&request.tracked.lock);
    }};
    construct_updater_list(request.servers, static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(settings)));
    request.async.methods = server_request_vtable_004a9444;
    request.connectTimeout = request.sendTimeout = request.receiveTimeout = 20000;
    request.frameWidth = 4;
    request.authStatus = request.lastFailure = 0x186a4;
    request.autoAuthenticate = 1;
    request.settings = retain(settings);
    tracking.dismiss();
    base.dismiss();
}

} // namespace
