namespace {

void construct_server_request_0044a3e0(Ref operation, Ref settings);
void destroy_server_request_0044a3e0(Ref operation);
void __fastcall run_server_request_0044b340(Ref operation);
void __fastcall cleanup_server_request_0044b450(Ref operation);
BYTE __fastcall complete_server_request_child_0044aac0(Ref operation, void*, Ref child, DWORD stage);
DWORD __fastcall invalid_server_reply_0044a5a0(Ref operation);

struct VersionPatchTypeNode {
    VersionPatchTypeNode *next, *previous;
    CountedString text;
};

struct VersionData {
    NativeMethod const* table;
    LONG references;
    CountedString language, version, field28;
    DWORD field38;
    UpdaterList<VersionPatchTypeNode> patchTypes;
};
static_assert(sizeof(VersionPatchTypeNode) == 0x18 && sizeof(VersionData) == 0x48 &&
              offsetof(VersionData, patchTypes) == 0x3c);

struct CheckValidVersionOp {
    alignas(void*) BYTE serverRequest[0x100];
    WORD requestMessage, replyMessage, requestSequence;
    SHORT replySequence;
    ResourceByteBuffer* requestPayload;
    SocketReceiveBuffer replyFragments;
    ResourceByteBuffer* replyPayload;
    CountedString replyText, product;
    VersionData* versionData;
    UpdaterList<UpdaterPatchNode> offers;
    BYTE includePatchList;
    CountedString targetVersion, patchPath;
    WORD sequence;
};
static_assert(sizeof(CheckValidVersionOp) == 0x17c && offsetof(CheckValidVersionOp, requestPayload) == 0x108 &&
              offsetof(CheckValidVersionOp, replyFragments) == 0x10c &&
              offsetof(CheckValidVersionOp, replyPayload) == 0x120 &&
              offsetof(CheckValidVersionOp, product) == 0x134 && offsetof(CheckValidVersionOp, versionData) == 0x144 &&
              offsetof(CheckValidVersionOp, offers) == 0x148 && offsetof(CheckValidVersionOp, includePatchList) == 0x154 &&
              offsetof(CheckValidVersionOp, targetVersion) == 0x158 && offsetof(CheckValidVersionOp, patchPath) == 0x168 &&
              offsetof(CheckValidVersionOp, sequence) == 0x178);

void* __fastcall delete_version_data_00482720(VersionData* data, void*, unsigned flags) {
    clear_updater_list(data->patchTypes, [](VersionPatchTypeNode& node) { release_string(node.text); });
    free_updater_list_head(data->patchTypes);
    release_string(data->field28);
    release_string(data->version);
    release_string(data->language);
    data->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(data);
    return data;
}

NativeMethod const version_data_vtable_004a9f7c[]{
    reinterpret_cast<NativeMethod>(delete_version_data_00482720),
};

// 004824D0 initializes the request defaults once, not on server failover.
void __fastcall reset_version_operation_004824d0(Ref operation) {
    auto& op = field<CheckValidVersionOp, 0>(operation);
    method<Method, 0x18>(operation)(operation);
    field<BYTE, 0x94>(operation) = 4;
    assign_reference(op.versionData, allocate_view(sizeof(VersionData), [](void* storage) {
        auto& data = *::new (storage) VersionData{};
        data.table = version_data_vtable_004a9f7c;
        construct_updater_list(data.patchTypes, 0);
        UpdaterCleanup cleanup{[&] { delete_version_data_00482720(&data, nullptr, 0); }};
        assign_initial_updater_tag(data.language);
        assign_initial_updater_tag(data.version);
        assign_initial_updater_tag(data.field28);
        cleanup.dismiss();
        return &data;
    }));
    op.versionData->field38 = 3;
    assign_initial_updater_tag(op.targetVersion);
    assign_initial_updater_tag(op.patchPath);
    op.includePatchList = 1;
}

void* __fastcall delete_check_valid_version_op_00481db0(Ref operation, void*, unsigned flags) {
    auto& op = field<CheckValidVersionOp, 0>(operation);
    release_string(op.patchPath);
    release_string(op.targetVersion);
    clear_updater_list(op.offers, [](UpdaterPatchNode& node) { release(node.patch); });
    free_updater_list_head(op.offers);
    release(op.versionData);
    release_string(op.product);
    release_string(op.replyText);
    release(op.replyPayload);
    delete_socket_receive_buffer_00440990(&op.replyFragments, nullptr, 0);
    release(op.requestPayload);
    destroy_server_request_0044a3e0(operation);
    if (flags & 1u) crt_free_0048f17d(operation);
    return operation;
}

constexpr int version_receive_next = 0x186da;

// 00440C90 transfers ownership of the packet storage to the ByteBuffer.
template<class Pack>
ResourceByteBuffer* make_version_packet(DWORD size, Pack pack) {
    auto* const bytes = static_cast<BYTE*>(cpp_allocate_0048c65e(size));
    UpdaterCleanup owner{[&] { crt_free_0048f17d(bytes); }};
    pack(bytes);
    auto* const buffer = static_cast<ResourceByteBuffer*>(cpp_allocate_0048c65e(sizeof(ResourceByteBuffer)));
    if (!buffer) return nullptr;
    owner.dismiss();
    return ::new (buffer) ResourceByteBuffer{resource_byte_buffer_vtable_004a9330, 0, bytes, size};
}

template<class T>
void write_version_field(BYTE*& cursor, T value) {
    std::memcpy(cursor, &value, sizeof(value));
    cursor += sizeof(value);
}

void write_version_string(BYTE*& cursor, const CountedString& text) {
    write_version_field(cursor, static_cast<WORD>(text.length));
    if (text.length) {
        std::memcpy(cursor, text.bytes, text.length);
        cursor += text.length;
    }
}

// 00482360 builds the payload before handing the operation to ServerRequestOp.
void __fastcall write_version_request_00482360(Ref operation) {
    auto& op = field<CheckValidVersionOp, 0>(operation);
    op.requestMessage = 0x3ec;
    op.requestSequence = op.sequence;
    const auto& data = *op.versionData;
    const auto& types = data.patchTypes;
    const auto* const end = types.head;
    DWORD size = 8 + op.product.length + data.language.length + data.version.length;
    if (types.count) {
        for (auto* node = end->next; node != end; node = node->next)
            size += 2 + node->text.length;
    }
    assign_reference(op.requestPayload, make_version_packet(size, [&](BYTE* cursor) {
        write_version_string(cursor, op.product);
        write_version_string(cursor, data.language);
        write_version_string(cursor, data.version);
        // The count and string lengths truncate to their wire widths. The bytes do not.
        write_version_field(cursor, static_cast<BYTE>(types.count));
        if (types.count) {
            for (auto* node = end->next; node != end; node = node->next)
                write_version_string(cursor, node->text);
        }
        write_version_field(cursor, static_cast<BYTE>(op.includePatchList != 0));
    }));
    run_server_request_0044b340(operation);
}

// 0048BD30 is the inherited DBProxyOp sender. The length includes its own prefix.
int __fastcall pack_version_request_0048bd30(Ref operation) {
    const auto& op = field<CheckValidVersionOp, 0>(operation);
    const auto width = field<BYTE, 0x94>(operation);
    const auto* const payload = op.requestPayload;
    const DWORD size = width + 7 + (payload ? payload->size : 0);
    assign_reference(field<ResourceByteBuffer*, 0xf8>(operation), make_version_packet(size, [&](BYTE* cursor) {
        if (width == 1 || width == 2 || width == 4) std::memcpy(cursor, &size, width);
        cursor += width;
        write_version_field(cursor, BYTE{5});
        write_version_field(cursor, WORD{0xe});
        write_version_field(cursor, op.requestMessage);
        write_version_field(cursor, op.requestSequence);
        if (payload && payload->size) std::memcpy(cursor, payload->bytes, payload->size);
    }));
    return version_receive_next;
}

// 0048BE60 reads a header on every fragment, then joins the remaining bytes.
// ReadBufferException propagates to ServerRequestOp, which records unpack failure.
int __fastcall read_version_result_0048be60(Ref operation) {
    auto& op = field<CheckValidVersionOp, 0>(operation);
    const auto* const input = field<ResourceByteBuffer*, 0xfc>(operation);
    VersionReplyReader reply{input ? input->bytes : nullptr, input ? input->size : 0};
    const auto family = reply.read<BYTE>();
    const auto service = reply.read<WORD>();
    op.replyMessage = reply.read<WORD>();
    op.replySequence = reply.read<SHORT>();
    const int status = reply.read<SHORT>();
    const auto textSize = reply.read<WORD>();
    auto& text = op.replyText;
    if (text.length) reserve_counted_string(text, 0);
    const auto* const textBytes = reply.take(textSize);
    if (textSize && reserve_counted_string(text, textSize)) {
        std::memcpy(text.bytes, textBytes, textSize);
        text.length = textSize;
        text.bytes[textSize] = '\0';
    }
    const auto flags = reply.read<BYTE>();
    if (family != 5 || service != 0xe) return invalid_server_reply_0044a5a0(operation);
    if (reply.remaining) append_socket_receive_buffer_00440a90(op.replyFragments, reply.bytes, reply.remaining);
    if (!(flags & 0x80)) return version_receive_next;
    detach_socket_receive_buffer_00440c90(op.replyFragments, op.replyPayload);
    return status;
}

int __fastcall receive_version_reply_00481f90(Ref operation) {
    const int status = read_version_result_0048be60(operation);
    if (status != 0 && (status < -2816 || status > -2814)) return status;
    const auto& op = field<CheckValidVersionOp, 0>(operation);
    if (op.replySequence != op.sequence + 1) return invalid_server_reply_0044a5a0(operation);
    const auto* const payload = op.replyPayload;
    read_version_offers_00481f90(operation, {payload ? payload->bytes : nullptr, payload ? payload->size : 0});
    return status;
}

// 004AF868 is the CheckValidVersionOp locator. 004A9F80 holds the next locator.
NativeMethod const check_valid_version_vtable_004a9f5c[]{
    reinterpret_cast<NativeMethod>(delete_check_valid_version_op_00481db0),
    reinterpret_cast<NativeMethod>(write_version_request_00482360),
    reinterpret_cast<NativeMethod>(cleanup_server_request_0044b450),
    reinterpret_cast<NativeMethod>(complete_server_request_child_0044aac0),
    reinterpret_cast<NativeMethod>(pack_version_request_0048bd30),
    reinterpret_cast<NativeMethod>(receive_version_reply_00481f90),
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),
};

Ref construct_check_valid_version_op_00481cc0(void* storage, const CountedString& product, Ref settings) {
    auto& op = *::new (storage) CheckValidVersionOp{};
    const auto operation = static_cast<Ref>(storage);
    construct_server_request_0044a3e0(operation, settings);
    UpdaterCleanup base{[&] { destroy_server_request_0044a3e0(operation); }};
    construct_updater_list(op.offers, 0);
    base.dismiss();
    op.replyFragments.methods = socket_receive_buffer_vtable_004a936c;
    op.replyFragments.includePrefix = 1;
    op.sequence = 1;
    field<NativeMethod const*, 0>(operation) = check_valid_version_vtable_004a9f5c;
    UpdaterCleanup cleanup{[&] { delete_check_valid_version_op_00481db0(operation, nullptr, 0); }};
    assign_initial_updater_tag(op.replyText);
    copy_resource_context_string(op.product, product);
    reset_version_operation_004824d0(operation);
    cleanup.dismiss();
    return operation;
}

// 0048CE19 casts AsyncOp (004C15A8) to CheckValidVersionOp (004C21A8).
// This runtime uses explicit tables. The native base has no pointer adjustment.
CheckValidVersionOp* cast_check_valid_version_op_0048ce19(Ref operation) {
    if (!operation || field<NativeMethod const*, 0>(operation) != check_valid_version_vtable_004a9f5c)
        return nullptr;
    return reinterpret_cast<CheckValidVersionOp*>(operation);
}

// 00456520 drops empty comma-separated entries before 004567A0 adds each type.
void add_version_patch_types_00456520(VersionData& data, const CountedString& typeList) {
    if (!typeList.length) return;
    auto& types = data.patchTypes;
    auto* const head = types.head;
    const auto* const end = typeList.bytes + typeList.length;
    for (const char* first = typeList.bytes; first != end;) {
        const auto* const separator = static_cast<const char*>(std::memchr(first, ',', end - first));
        const auto* const last = separator ? separator : end;
        if (first != last) {
            auto* const node = ::new (cpp_allocate_0048c65e(sizeof(VersionPatchTypeNode)))
                VersionPatchTypeNode{head, head->previous, {}};
            UpdaterCleanup owner{[&] { crt_free_0048f17d(node); }};
            node->text.allocator = typeList.allocator;
            assign_string_00404580(node->text, typeList,
                static_cast<DWORD>(first - typeList.bytes), static_cast<DWORD>(last - first));
            node->previous->next = node;
            head->previous = node;
            ++types.count;
            owner.dismiss();
        }
        first = separator ? separator + 1 : end;
    }
}

} // namespace

void __fastcall start_updater_version_worker_00455920(void* storage) {
    startup_log_00439070("Starting SierraUp (Self) Version Check ...\n");
    auto& context = *context_004345e0();
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& operation = workers.requests[3].operation.object;
    assign_reference(operation, allocate_view(sizeof(CheckValidVersionOp), [&](void* raw) {
        return construct_check_valid_version_op_00481cc0(raw, updater_name_004c8ed0, workers.firstSettings.object);
    }));
    auto* const request = cast_check_valid_version_op_0048ce19(operation);
    set_update_worker_completion(reinterpret_cast<Ref>(request), complete_updater_version_worker_00455560);
    assign_string_00404580(request->versionData->language, language_code_004c8ee0, 0, MAXDWORD);
    assign_string_00404580(request->versionData->version, context.configuration[8], 0, MAXDWORD); // 00403DB0
    run_update_transport_operation_0043cb30(operation, 1, context.timeouts[1]);
}

void __fastcall start_product_version_worker_00455f30(void* storage) {
    startup_log_00439070("Starting SierraUp (Game) Version Check ...\n");
    auto& context = *context_004345e0();
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& operation = workers.requests[4].operation.object;
    assign_reference(operation, allocate_view(sizeof(CheckValidVersionOp), [&](void* raw) {
        return construct_check_valid_version_op_00481cc0(raw, context.configuration[0], workers.secondSettings.object); // 00448A10
    }));
    auto* const request = cast_check_valid_version_op_0048ce19(operation);
    set_update_worker_completion(reinterpret_cast<Ref>(request), complete_product_version_worker_00455b20);
    auto& data = *request->versionData;
    assign_string_00404580(data.language, context.configuration[1], 0, MAXDWORD); // 00454B10
    assign_string_00404580(data.version, context.configuration[5], 0, MAXDWORD); // 0042FC20
    add_version_patch_types_00456520(data, context.configuration[3]); // 00456120
    run_update_transport_operation_0043cb30(operation, 1, context.timeouts[1]);
}
