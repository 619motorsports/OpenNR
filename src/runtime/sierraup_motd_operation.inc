namespace {

struct GetMOTDOp {
    SocketAsyncPrefix async;
    TrackedTransportOwner children;
    int mode;
    CountedString product, language;
    BYTE available[2], fallback[2];
    DWORD status[2], httpStatus[2];
    CountedString file[2];
};
static_assert(sizeof(GetMOTDOp) == 0xe0 && offsetof(GetMOTDOp, mode) == 0x88 &&
              offsetof(GetMOTDOp, available) == 0xac && offsetof(GetMOTDOp, file) == 0xc0);

Ref motd_ref(GetMOTDOp& op) { return reinterpret_cast<Ref>(&op); }

void finish_motd_0047e2e0(GetMOTDOp& op) {
    const auto status = op.status[0] ? system_motd_not_found : op.status[1] ? product_motd_not_found : 0;
    set_transport_operation_status_0043c880(motd_ref(op), nullptr, status);
}

void queue_motd_http_0047e430(GetMOTDOp& op, DWORD index, bool fallback);

void consume_motd_http_0047e320(GetMOTDOp& op, const HTTPGetOp& http, DWORD index) {
    if (!op.fallback[index] && (http.async.status == 0x186fd || http.httpStatus == 404)) {
        queue_motd_http_0047e430(op, index, true);
        return;
    }
    op.status[index] = http.async.status;
    op.httpStatus[index] = http.httpStatus;
    if (op.status[index]) return;
    op.available[index] = http.display;
    if (op.mode != 0) return;
    if (auto* const stream = open_stream_0048dac3(patch_path_bytes(op.file[index]), "r")) {
        BYTE marker;
        const auto count = read_stream_0048db04(&marker, 1, 1, stream);
        if (!count) op.available[index] = 0;
        else if (marker != '1') op.available[index] = 1;
        close_stream_0048d885(stream);
    }
}

void queue_motd_http_0047e430(GetMOTDOp& op, DWORD index, bool fallback) {
    const auto append = [](CountedString& out, const char* text) {
        append_download_path(out, text, static_cast<DWORD>(std::strlen(text)));
    };
    const auto appendLower = [](CountedString& out, const CountedString& text) {
        const auto start = out.length;
        append_download_path(out, patch_path_bytes(text), text.length);
        for (DWORD i = start; i < out.length; ++i) {
            out.bytes[i] = static_cast<char>(lower_float_character(static_cast<signed char>(out.bytes[i])));
        }
    };
    ScopedCountedString path([&](CountedString& value) {
        copy_resource_context_string(value, message_path_004c9198);
        if (index == 0) append(value, "sys/");
        else {
            appendLower(value, op.product);
            append(value, "/");
        }
        if (fallback || !op.language.length) {
            op.fallback[index] = 1;
            if (op.mode == 0) append(value, "motd.txt");
            if (op.mode == 1) append(value, "tou.txt");
        } else if (op.mode == 0 || op.mode == 1) {
            append(value, op.mode ? "tou_" : "motd_");
            appendLower(value, op.language);
            append(value, ".txt");
        }
    });
    const ScopedText child{retain(allocate_view(sizeof(HTTPGetOp), [&](void* storage) {
        return reinterpret_cast<Ref>(construct_http_get_op_0047ef30(storage, nullptr, message_host_004c9178, path.value));
    }))};
    auto& http = field<HTTPGetOp, 0>(child.object);
    assign_string_00404580(http.filename, op.file[index], 0, MAXDWORD);
    if (op.async.mode == 1) {
        track_transport_child_0043d6a0(motd_ref(op), nullptr, child.object, index);
        run_update_transport_operation_0043cb30(child.object, 1, INFINITE);
    } else {
        run_update_transport_operation_0043cb30(child.object, 2, socket_child_timeout_0043cc70(op.async));
        consume_motd_http_0047e320(op, http, index);
    }
}

void __fastcall start_motd_operation_0047e890(GetMOTDOp* op) {
    for (auto i = 0u; i < 2; ++i) {
        op->available[i] = op->fallback[i] = 0;
        op->status[i] = 0x186a4;
        op->httpStatus[i] = 0;
    }
    for (auto i = 0u; i < 2; ++i) queue_motd_http_0047e430(*op, i, false);
    if (op->async.mode != 1) finish_motd_0047e2e0(*op);
}

BYTE __fastcall complete_motd_child_0047e400(GetMOTDOp* op, void*, Ref child, DWORD index) {
    consume_motd_http_0047e320(*op, field<HTTPGetOp, 0>(child), index);
    if (!op->children.maps.byIndex.count) finish_motd_0047e2e0(*op);
    return 1;
}

void* __fastcall delete_motd_operation_00454850(GetMOTDOp* op, void*, unsigned flags) {
    release_string(op->file[1]);
    release_string(op->file[0]);
    release_string(op->language);
    release_string(op->product);
    destroy_tracked_transport_owner_00478660(&op->children.maps);
    DeleteCriticalSection(&op->children.lock);
    destroy_socket_async_prefix(op->async);
    if (flags & 1) crt_free_0048f17d(op);
    return op;
}

NativeMethod const motd_operation_vtable_004a962c[]{
    reinterpret_cast<NativeMethod>(delete_motd_operation_00454850),
    reinterpret_cast<NativeMethod>(start_motd_operation_0047e890),
    reinterpret_cast<NativeMethod>(cancel_tracked_transport_children_0043d830),
    reinterpret_cast<NativeMethod>(complete_motd_child_0047e400),
};

Ref construct_motd_operation_0047df20(void* storage, const CountedString& product, const CountedString& language) {
    auto& op = *::new (storage) GetMOTDOp{};
    initialize_socket_async_prefix(op.async);
    UpdaterCleanup async{[&] { destroy_socket_async_prefix(op.async); }};
    construct_tracked_transport_owner_0047bdb0(&op.children);
    async.dismiss();
    op.async.methods = motd_operation_vtable_004a962c;
    UpdaterCleanup cleanup{[&] { delete_motd_operation_00454850(&op, nullptr, 0); }};
    assign_string_00404580(op.product, product, 0, MAXDWORD);
    build_motd_cache_paths_0047e070(0, op.product, op.file[0], op.file[1]);
    assign_string_00404580(op.language, language, 0, MAXDWORD);
    cleanup.dismiss();
    return motd_ref(op);
}

} // namespace

void __fastcall start_motd_worker_004546b0(void* storage) {
    auto& operation = static_cast<UpdateControlWorkers*>(storage)->requests[1].operation.object;
    auto* const context = context_004345e0();
    startup_log_00439070("Starting MotD Download...\n");
    assign_reference(operation, allocate_view(sizeof(GetMOTDOp), [&](void* raw) {
        return construct_motd_operation_0047df20(raw, context->configuration[0], context->configuration[1]);
    }));
    set_update_worker_completion(operation, complete_motd_worker_00454410);
    run_update_transport_operation_0043cb30(operation, 1, context->timeouts[0]);
}
