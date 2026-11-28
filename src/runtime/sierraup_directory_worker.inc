namespace {

void construct_server_request_0044a3e0(Ref operation, Ref settings);
void destroy_server_request_0044a3e0(Ref operation);
void __fastcall run_server_request_0044b340(Ref operation);
void __fastcall cleanup_server_request_0044b450(Ref operation);
BYTE __fastcall complete_server_request_child_0044aac0(Ref operation, void*, Ref child, DWORD stage);

// 00449B90 clears both views of the endpoint set under the ServerContext lock.
void clear_server_context_addresses_00449b90(ServerContext& settings) {
    EnterCriticalSection(&settings.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&settings.lock); }};
    auto& tree = settings.tree;
    free_server_context_branch(tree, tree.header->parent);
    tree.header->parent = tree.nil;
    tree.header->left = tree.header->right = tree.header;
    tree.count = 0;
    clear_updater_list(settings.list, [](ServerContextListNode& node) { release_string(node.text); });
    settings.field08 = 1;
    settings.field09 = 0;
}

void balance_server_context_insert(ServerContextTree& tree, ServerContextTreeNode* node) {
    while (node != tree.header->parent && !node->parent->black) {
        auto* parent = node->parent;
        auto* const grandparent = parent->parent;
        const bool right = parent == grandparent->right;
        auto* const uncle = grandparent->child(!right);
        if (!uncle->black) {
            parent->black = uncle->black = 1;
            grandparent->black = 0;
            node = grandparent;
            continue;
        }
        if (node == parent->child(!right)) {
            node = parent;
            rotate_index_node(tree, node, right);
            parent = node->parent;
        }
        parent->black = 1;
        grandparent->black = 0;
        rotate_index_node(tree, grandparent, !right);
    }
    tree.header->parent->black = 1;
}

// 00449CE0 keeps insertion order in the list, with one tree entry per wire address.
bool add_server_context_address_00449ce0(ServerContext& settings, const TransportSocketAddress& address) {
    if (!address.valid) return false;
    EnterCriticalSection(&settings.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&settings.lock); }};
    auto& tree = settings.tree;
    auto* const head = tree.header;
    auto* parent = head;
    bool right = false;
    for (auto* node = head->parent; node != tree.nil; node = node->child(right)) {
        // 0044F3F0 compares the network-order port and IPv4 address as six bytes.
        const auto& key = field<TransportSocketAddress, 0xc>(node);
        const int order = std::memcmp(&address.address.sin_port, &key.address.sin_port, 6);
        if (!order) return false;
        parent = node;
        right = order > 0;
    }

    auto* const entry = ::new (cpp_allocate_0048c65e(sizeof(ServerContextTreeNode))) ServerContextTreeNode{};
    UpdaterCleanup entryOwner{[&] { release_string(entry->text); crt_free_0048f17d(entry); }};
    auto* const row = ::new (cpp_allocate_0048c65e(sizeof(ServerContextListNode))) ServerContextListNode{};
    UpdaterCleanup rowOwner{[&] { release_string(row->text); crt_free_0048f17d(row); }};
    const auto copy = [&](auto& destination) {
        destination.keepHostName = address.keepHostName;
        assign_string_00404580(destination.host, address.host, 0, 0xffffffffu);
        destination.address = address.address;
        destination.valid = address.valid;
    };
    copy(field<TransportSocketAddress, 0xc>(entry));
    copy(field<TransportSocketAddress, 8>(row));
    field<ServerContextListNode*, 0x34>(entry) = row;

    auto* const end = settings.list.head;
    row->next = end;
    row->previous = end->previous;
    row->previous->next = row;
    end->previous = row;
    ++settings.list.count;
    entry->left = entry->right = tree.nil;
    entry->parent = parent;
    if (parent == head) {
        head->parent = head->left = head->right = entry;
    } else {
        parent->child(right) = entry;
        if (right && parent == head->right) head->right = entry;
        if (!right && parent == head->left) head->left = entry;
    }
    ++tree.count;
    balance_server_context_insert(tree, entry);
    entryOwner.dismiss();
    rowOwner.dismiss();
    return true;
}

// 00434030 resolves the configured DirectoryServer values in list order.
Ref refresh_directory_server_context_00434030(UpdaterContext& context) {
    auto& settings = field<ServerContext, 0>(context.settings);
    clear_server_context_addresses_00449b90(settings);
    const auto* const end = context.serverList->head;
    for (auto* server = end->next; server != end; server = server->next) {
        const auto& text = server->address;
        if (!text.length) continue;
        const auto* const separator = static_cast<const char*>(std::memchr(text.bytes, ':', text.length));
        if (!separator) continue;
        const ScopedCountedString host([&](CountedString& result) {
            result = {};
            assign_string_00404580(result, text, 0, static_cast<DWORD>(separator - text.bytes));
        });
        const char* const name = host.value.bytes ? host.value.bytes : "";
        auto ipv4 = inet_addr(name);
        if (ipv4 == INADDR_NONE) {
            const auto* const resolved = gethostbyname(name);
            if (!resolved) continue;
            std::memcpy(&ipv4, resolved->h_addr_list[0], sizeof(ipv4));
        }
        TransportSocketAddress address{};
        address.address.sin_family = AF_INET;
        address.address.sin_port = htons(static_cast<u_short>(std::atoi(separator + 1)));
        address.address.sin_addr.s_addr = ipv4;
        address.valid = 1;
        add_server_context_address_00449ce0(settings, address);
    }
    return retain(context.settings);
}

// 004563C0 converts the product name with the ANSI code page, then adds both slashes.
WideStartupString make_product_patch_directory_004563c0(const UpdaterContext& context) {
    constexpr wchar_t suffix[] = L"/Patch";
    const auto& product = context.configuration[0];
    WideStartupString path{};
    const auto length = product.length ? MultiByteToWideChar(CP_ACP, 0, product.bytes,
        static_cast<int>(product.length), nullptr, 0) : 0;
    grow_counted_string(path, static_cast<DWORD>(length) + _countof(suffix));
    path.bytes[0] = L'/';
    if (length) MultiByteToWideChar(CP_ACP, 0, product.bytes,
        static_cast<int>(product.length), path.bytes + 1, length);
    const auto* const zero = std::wmemchr(path.bytes + 1, 0, length);
    const auto productUnits = zero ? zero - (path.bytes + 1) : length;
    std::memcpy(path.bytes + 1 + productUnits, suffix, sizeof(suffix));
    path.length = static_cast<DWORD>(productUnits) + _countof(suffix);
    return path;
}

struct DirectoryEntity {
    WideStartupString displayName;
    TransportSocketAddress endpoint;
};
struct DirectoryEntityNode {
    DirectoryEntityNode *next, *previous;
    DirectoryEntity value;
};
struct DirectoryDataTypeNode {
    DirectoryDataTypeNode *left, *parent, *right;
    CountedString key;
    BYTE black, nil;
    DirectoryDataTypeNode*& child(bool right) { return right ? this->right : left; }
};
using DirectoryDataTypes = IndexTree<DirectoryDataTypeNode>;
static_assert(sizeof(DirectoryDataTypeNode) == 0x20 && sizeof(DirectoryDataTypes) == 0x14);
struct DirectoryRoot {
    DWORD flags;
    WideStartupString path;
    UpdaterList<DirectoryEntityNode> entities;
    int status;
};
struct DirectoryRootNode {
    DirectoryRootNode *next, *previous;
    DirectoryRoot* root;
};
static_assert(sizeof(DirectoryRootNode) == 0xc);
struct MultiDirectoryOperation {
    alignas(4) std::byte serverRequest[0x100];
    UpdaterList<DirectoryRootNode> roots;
    DirectoryRootNode* current;
    DWORD flags;
    DirectoryDataTypes dataTypes;
    DWORD failedRoots;
};
static_assert(sizeof(MultiDirectoryOperation) == 0x12c && offsetof(MultiDirectoryOperation, roots) == 0x100 &&
    offsetof(MultiDirectoryOperation, current) == 0x10c && offsetof(MultiDirectoryOperation, flags) == 0x110 &&
    offsetof(MultiDirectoryOperation, dataTypes) == 0x114 && offsetof(MultiDirectoryOperation, failedRoots) == 0x128);

constexpr int directory_receive_next = 0x186da;
constexpr int directory_wrong_header = 0x186de;
constexpr int directory_all_failed = -1224;
constexpr int directory_partly_failed = -1223;

void clear_directory_entities(DirectoryRoot& root) {
    clear_updater_list(root.entities, [](DirectoryEntityNode& node) { release_string(node.value.displayName); });
}

void destroy_directory_root(DirectoryRootNode& node) {
    auto& root = *node.root;
    clear_directory_entities(root);
    free_updater_list_head(root.entities);
    release_string(root.path);
    crt_free_0048f17d(&root);
}

// 0046EE00 / 0046ED20: append a root in request order and give the operation ownership.
void append_directory_root_0046ee00(MultiDirectoryOperation& operation, WideStartupString& path) {
    auto* const root = ::new (cpp_allocate_0048c65e(sizeof(DirectoryRoot))) DirectoryRoot{};
    UpdaterCleanup owner{[&] { crt_free_0048f17d(root); }};
    construct_updater_list(root->entities, 0);
    UpdaterCleanup entities{[&] { free_updater_list_head(root->entities); }};
    auto* const end = operation.roots.head;
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(DirectoryRootNode)))
        DirectoryRootNode{end, end->previous, root};
    root->flags = operation.flags;
    root->path = std::exchange(path, WideStartupString{});
    node->previous->next = node;
    end->previous = node;
    ++operation.roots.count;
    entities.dismiss();
    owner.dismiss();
}

void __fastcall reset_directory_results_0046ecf0(Ref operation) {
    const auto& roots = field<MultiDirectoryOperation, 0>(operation).roots;
    for (auto* node = roots.head->next; node != roots.head; node = node->next)
        clear_directory_entities(*node->root);
}

// 0046EF50 writes the four-byte length including itself. Each 0046E870 entry
// contains flags, the 0x44 directory selector, a UTF-16 path and a data-type set.
int __fastcall pack_directory_request_0046ef50(Ref operation) {
    auto& request = field<MultiDirectoryOperation, 0>(operation);
    const auto& types = request.dataTypes;
    DWORD typeBytes = 0;
    for (auto* type = types.header->left; type != types.header; type = next_index_node(type))
        typeBytes += 1 + type->key.length;
    DWORD size = 12;
    const auto* end = request.roots.head;
    for (auto* node = end->next; node != end; node = node->next)
        size += 9 + node->root->path.length * sizeof(wchar_t) + typeBytes;

    auto* const bytes = static_cast<BYTE*>(cpp_allocate_0048c65e(size));
    UpdaterCleanup owner{[&] { crt_free_0048f17d(bytes); }};
    auto* write = bytes;
    const auto append = [&](auto value) {
        std::memcpy(write, &value, sizeof(value));
        write += sizeof(value);
    };
    const auto copy = [&](const void* source, DWORD count) {
        if (count) { std::memcpy(write, source, count); write += count; }
    };
    append(size);
    append(BYTE{5});
    append(WORD{2});
    append(WORD{0x71});
    append(WORD{0});
    append(static_cast<BYTE>(request.roots.count));
    for (auto* node = end->next; node != end; node = node->next) {
        const auto* const root = node->root;
        auto flags = root->flags;
        if ((flags & 2u) && (flags & 5u)) flags |= 0x10u;
        append(flags);
        append(BYTE{0x44});
        append(static_cast<WORD>(root->path.length));
        copy(root->path.bytes, root->path.length * sizeof(wchar_t));
        append(static_cast<WORD>(types.count));
        for (auto* type = types.header->left; type != types.header; type = next_index_node(type)) {
            append(static_cast<BYTE>(type->key.length));
            copy(type->key.bytes, type->key.length);
        }
    }

    auto* const buffer = ::new (cpp_allocate_0048c65e(sizeof(ResourceByteBuffer))) ResourceByteBuffer{
        resource_byte_buffer_vtable_004a9330, 0, bytes, size};
    owner.dismiss();
    assign_reference(field<Ref, 0xf8>(operation), reinterpret_cast<Ref>(buffer));
    request.current = request.roots.head->next;
    return directory_receive_next;
}

struct DirectoryReplyReader {
    const BYTE* cursor;
    DWORD remaining;

    const BYTE* take(DWORD size) {
        if (size > remaining) {
            char message[] = "Attempt to read past end of buffer.";
            throw WONAPI::ReadBufferException({static_cast<BYTE>(size), message, sizeof(message) - 1, 0});
        }
        const auto* const data = cursor;
        if (size) cursor += size;
        remaining -= size;
        return data;
    }
    template<class T> T read() {
        T value;
        std::memcpy(&value, take(sizeof(T)), sizeof(T));
        return value;
    }
    void wide(WideStartupString* output = nullptr) {
        const auto units = read<WORD>();
        const auto bytes = units * sizeof(wchar_t);
        const auto* const from = take(bytes);
        if (!output || !units) return;
        grow_counted_string(*output, units);
        std::memcpy(output->bytes, from, bytes);
        output->bytes[units] = 0;
        output->length = units;
    }
};

// 0046DDE0 decodes each reply in flag order. Only display names and addresses
// leave the directory operation; consume the other wire fields without copying them.
int read_directory_reply_0046dde0(DirectoryReplyReader reply, DirectoryRoot* root) {
    const auto family = reply.read<BYTE>();
    const auto service = reply.read<WORD>();
    const auto message = reply.read<WORD>();
    if (family != 5 || service != 2 || message != 3) return directory_wrong_header;
    const auto status = reply.read<SHORT>();
    if (status < 0) return status;
    const auto sequence = reply.read<BYTE>();
    const auto flags = reply.read<DWORD>();
    for (auto count = reply.read<WORD>(); count; --count) {
        DirectoryEntity entity{};
        UpdaterCleanup display{[&] { release_string(entity.displayName); }};
        const auto kind = flags & 0x10u ? reply.read<BYTE>() : 0;
        if (kind == 'S' || !(flags & 5u)) {
            if (flags & 0x01000000u) reply.wide();
            if (flags & 0x02000000u) reply.wide();
            if (flags & 0x04000000u) {
                const auto length = reply.read<BYTE>();
                const auto* const address = reply.take(length);
                if (length >= 6) {
                    entity.endpoint.address.sin_family = AF_INET;
                    std::memcpy(&entity.endpoint.address.sin_port, address, 6);
                    entity.endpoint.valid = 1;
                }
            }
        } else if (kind == 'D' || !(flags & 2u)) {
            if (flags & 0x10000u) reply.wide();
            if (flags & 0x20000u) reply.wide();
            if (flags & 0x40000u) reply.take(1);
        }
        if (flags & 0x20u) reply.wide(root ? &entity.displayName : nullptr);
        for (const DWORD fieldFlag : {0x100u, 0x40u, 0x80u, 0x2000u})
            if (flags & fieldFlag) reply.take(4);
        if (flags & 0x8000u) reply.take(8);
        if (flags & 0x4000u) reply.take(8);
        if (flags & 0x800u) {
            for (auto objects = reply.read<WORD>(); objects; --objects) {
                if (flags & 0x200u) reply.take(reply.read<BYTE>());
                if (flags & 0x400u) reply.take(reply.read<WORD>());
            }
        }
        if (flags & 0x1000u) {
            for (auto groups = reply.read<WORD>(); groups; --groups) {
                reply.take(1);
                reply.take(10u * reply.read<WORD>());
            }
        }
        if (!root) continue;
        auto* const end = root->entities.head;
        auto* const node = ::new (cpp_allocate_0048c65e(sizeof(DirectoryEntityNode)))
            DirectoryEntityNode{end, end->previous, entity};
        end->previous->next = node;
        end->previous = node;
        ++root->entities.count;
        display.dismiss();
    }
    return sequence & 0x80u ? 0 : directory_receive_next;
}

// 0046F0A0 assigns complete and fragmented replies to roots in send order.
int __fastcall receive_directory_reply_0046f0a0(Ref operation) {
    auto& request = field<MultiDirectoryOperation, 0>(operation);
    const auto* const buffer = reinterpret_cast<const ResourceByteBuffer*>(field<Ref, 0xfc>(operation));
    auto* const end = request.roots.head;
    auto* const node = request.current;
    const int status = read_directory_reply_0046dde0(
        {buffer ? buffer->bytes : nullptr, buffer ? buffer->size : 0}, node == end ? nullptr : node->root);
    if (node == end) return status;
    node->root->status = status;
    if (status != directory_receive_next) {
        request.failedRoots += status != 0;
        request.current = node->next;
    }
    if (request.current != end) return directory_receive_next;
    if (!request.failedRoots) return 0;
    return request.failedRoots == request.roots.count ? directory_all_failed : directory_partly_failed;
}

void free_directory_data_type_branch(DirectoryDataTypeNode* node, const DirectoryDataTypeNode* nil) {
    while (node != nil) {
        free_directory_data_type_branch(node->right, nil);
        auto* const left = node->left;
        release_string(node->key);
        crt_free_0048f17d(node);
        node = left;
    }
}

void* __fastcall delete_multi_directory_operation_0046eb50(Ref operation, void*, unsigned flags) {
    auto& request = field<MultiDirectoryOperation, 0>(operation);
    free_directory_data_type_branch(request.dataTypes.header->parent, request.dataTypes.nil);
    crt_free_0048f17d(request.dataTypes.header);
    crt_free_0048f17d(request.dataTypes.nil);
    clear_updater_list(request.roots, destroy_directory_root);
    free_updater_list_head(request.roots);
    destroy_server_request_0044a3e0(operation);
    if (flags & 1u) crt_free_0048f17d(operation);
    return operation;
}

NativeMethod const multi_directory_vtable_004a9e40[]{
    reinterpret_cast<NativeMethod>(delete_multi_directory_operation_0046eb50),
    reinterpret_cast<NativeMethod>(run_server_request_0044b340),
    reinterpret_cast<NativeMethod>(cleanup_server_request_0044b450),
    reinterpret_cast<NativeMethod>(complete_server_request_child_0044aac0),
    reinterpret_cast<NativeMethod>(pack_directory_request_0046ef50),
    reinterpret_cast<NativeMethod>(receive_directory_reply_0046f0a0),
    reinterpret_cast<NativeMethod>(reset_directory_results_0046ecf0),
};

Ref construct_multi_directory_operation_0046ea60(void* storage, Ref settings) {
    auto& request = *::new (storage) MultiDirectoryOperation{};
    const auto operation = static_cast<Ref>(storage);
    construct_server_request_0044a3e0(operation, settings);
    UpdaterCleanup base{[&] { destroy_server_request_0044a3e0(operation); }};
    construct_updater_list(request.roots, 0);
    UpdaterCleanup roots{[&] { free_updater_list_head(request.roots); }};
    construct_index_sentinels(request.dataTypes);
    field<NativeMethod const*, 0>(storage) = multi_directory_vtable_004a9e40;
    field<BYTE, 0x94>(storage) = 4;
    base.dismiss();
    roots.dismiss();
    return operation;
}

bool same_directory_text(const WideStartupString& left, const WideStartupString& right) {
    return left.length == right.length && (!left.length ||
        std::memcmp(left.bytes, right.bytes, left.length * sizeof(wchar_t)) == 0);
}

} // namespace

void __fastcall complete_directory_worker_00454cb0(void* storage, void*, Ref operation) {
    if (field<BYTE, 0x39>(operation)) return;
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& request = workers.requests[2];
    auto productPath = make_product_patch_directory_004563c0(*context_004345e0());
    UpdaterCleanup pathOwner{[&] { release_string(productPath); }};
    switch (const int status = update_control_operation_status(operation)) {
    case directory_partly_failed:
        set_update_request_text(request, 0x2392);
        break;
    case 0: {
        set_update_request_text(request, 0x238a);
        auto& updater = field<ServerContext, 0>(workers.firstSettings.object);
        auto& product = field<ServerContext, 0>(workers.secondSettings.object);
        clear_server_context_addresses_00449b90(updater);
        clear_server_context_addresses_00449b90(product);
        const auto& roots = field<MultiDirectoryOperation, 0>(operation).roots;
        for (auto* row = roots.head->next; row != roots.head; row = row->next) {
            const auto& root = *row->root;
            if (root.status) continue;
            auto* const settings = same_directory_text(root.path, patch_server_path_004c8f00) ? &updater :
                same_directory_text(root.path, productPath) ? &product : nullptr;
            if (!settings) continue;
            const auto* const end = root.entities.head;
            for (auto* node = end->next; node != end; node = node->next) {
                const auto& entity = node->value;
                if (same_directory_text(entity.displayName, patch_server_name_004c8ef0))
                    add_server_context_address_00449ce0(*settings, entity.endpoint);
            }
        }
        break;
    }
    default: {
        set_update_request_text(request, 0x2393);
        const ScopedText error{make_resource_text(transport_status_name_00482d80(status))};
        const ScopedText token{make_resource_text("%ERROR%")};
        replace_resource_text_0043ac70(&request.text.object, &token.object, &error.object);
        break;
    }
    }
    dispatch_update_control_listeners(request);
    if (!update_control_operation_status(operation)) start_update_control_workers_004562c0(workers);
}

void __fastcall start_directory_worker_00455090(void* storage) {
    startup_log_00439070("Starting Server Lookup Operation...\n");
    auto& workers = *static_cast<UpdateControlWorkers*>(storage);
    auto& context = *context_004345e0();
    auto& operation = workers.requests[2].operation.object;
    assign_reference(operation, allocate_view(sizeof(MultiDirectoryOperation), [&](void* buffer) {
        const ScopedText settings{refresh_directory_server_context_00434030(context)};
        return construct_multi_directory_operation_0046ea60(buffer, settings.object);
    }));
    set_update_worker_completion(operation, complete_directory_worker_00454cb0);
    auto& request = field<MultiDirectoryOperation, 0>(operation);
    request.flags = 0x05000033;
    WideStartupString updaterPath{};
    UpdaterCleanup updaterOwner{[&] { release_string(updaterPath); }};
    grow_counted_string(updaterPath, patch_server_path_004c8f00.length);
    updaterPath.length = patch_server_path_004c8f00.length;
    std::memcpy(updaterPath.bytes, patch_server_path_004c8f00.bytes, (updaterPath.length + 1u) * sizeof(wchar_t));
    append_directory_root_0046ee00(request, updaterPath);
    auto productPath = make_product_patch_directory_004563c0(context);
    UpdaterCleanup productOwner{[&] { release_string(productPath); }};
    append_directory_root_0046ee00(request, productPath);
    run_update_transport_operation_0043cb30(operation, 1, context.timeouts[1]);
}
