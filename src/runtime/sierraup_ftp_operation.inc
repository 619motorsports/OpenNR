enum class FtpControlState : DWORD {
    greeting, user, password, directory, type, passive, restart, retrieve,
};

struct FTPGetOp {
    SocketAsyncPrefix async;
    TrackedTransportOwner tracker;
    TransportNativeSocket *control, *data;
    CountedString host, remotePath, destination, user, password, directory, filename;
    ResourceByteBuffer* result;
    int reply;
    Ref progress;
    DWORD progressInterval;
    TransportSocketAddress dataEndpoint;
    BYTE binary, resume;
    DWORD restartOffset;
    FtpControlState state;
};
static_assert(sizeof(FTPGetOp) == 0x144 && offsetof(FTPGetOp, async) == 0 &&
    offsetof(FTPGetOp, tracker) == 0x44 && offsetof(FTPGetOp, control) == 0x88 &&
    offsetof(FTPGetOp, data) == 0x8c && offsetof(FTPGetOp, host) == 0x90 &&
    offsetof(FTPGetOp, remotePath) == 0xa0 && offsetof(FTPGetOp, destination) == 0xb0 &&
    offsetof(FTPGetOp, user) == 0xc0 && offsetof(FTPGetOp, password) == 0xd0 &&
    offsetof(FTPGetOp, directory) == 0xe0 && offsetof(FTPGetOp, filename) == 0xf0 &&
    offsetof(FTPGetOp, result) == 0x100 && offsetof(FTPGetOp, reply) == 0x104 &&
    offsetof(FTPGetOp, progress) == 0x108 && offsetof(FTPGetOp, progressInterval) == 0x10c &&
    offsetof(FTPGetOp, dataEndpoint) == 0x110 && offsetof(FTPGetOp, binary) == 0x138 &&
    offsetof(FTPGetOp, resume) == 0x139 && offsetof(FTPGetOp, restartOffset) == 0x13c &&
    offsetof(FTPGetOp, state) == 0x140);

namespace {

enum class FtpChild : DWORD { send, connectControl, reply, connectData, receiveData };

Ref ftp_ref(FTPGetOp& ftp) { return reinterpret_cast<Ref>(&ftp); }

std::string_view ftp_text(const CountedString& text) {
    return {text.bytes ? text.bytes : "", text.length};
}

void assign_ftp_text(CountedString& text, std::string_view bytes) {
    const CountedString view{0, const_cast<char*>(bytes.data()), static_cast<DWORD>(bytes.size()), 0};
    assign_string_00404580(text, view, 0, MAXDWORD);
}

void destroy_ftp_get_0047c040(FTPGetOp& ftp) {
    release_string(ftp.dataEndpoint.host);
    release(ftp.progress);
    release(ftp.result);
    release_string(ftp.filename);
    release_string(ftp.directory);
    release_string(ftp.password);
    release_string(ftp.user);
    release_string(ftp.destination);
    release_string(ftp.remotePath);
    release_string(ftp.host);
    release(ftp.data);
    release(ftp.control);
    destroy_tracked_transport_owner_00478660(&ftp.tracker.maps);
    DeleteCriticalSection(&ftp.tracker.lock);
    destroy_socket_async_prefix(ftp.async);
}

void* __fastcall delete_ftp_get_0047c020(FTPGetOp* ftp, void*, unsigned flags) {
    destroy_ftp_get_0047c040(*ftp);
    if (flags & 1) crt_free_0048f17d(ftp);
    return ftp;
}

bool check_ftp_status_0047c990(FTPGetOp& ftp, DWORD status) {
    if (!status) return true;
    set_transport_operation_status_0043c880(ftp_ref(ftp), nullptr, status);
    return false;
}

bool read_ftp_reply_0047c9b0(FTPGetOp& ftp, const char* line) {
    if (!line || sscanf_s(line, "%d", &ftp.reply) != 1) return check_ftp_status_0047c990(ftp, 0x186f8);
    if ((ftp.reply >= 200 && ftp.reply <= 299) || ftp.reply == 125 || ftp.reply == 150 ||
        ftp.reply == 331 || ftp.reply == 350 || ftp.reply == 504) return true;
    return check_ftp_status_0047c990(ftp, 0x186f9);
}

bool read_ftp_passive_endpoint_0047d0e0(FTPGetOp& ftp, const char* line) {
    const auto* const tuple = std::strchr(line, '(');
    int a, b, c, d, high, low;
    if (!tuple || sscanf_s(tuple, "(%d,%d,%d,%d,%d,%d)", &a, &b, &c, &d, &high, &low) != 6)
        return check_ftp_status_0047c990(ftp, 0x186fa);

    // 0044F210 stores the supplied IPv4 address and port without a hostname.
    const auto address = (((static_cast<DWORD>(a) << 8 | static_cast<DWORD>(b)) << 8 |
        static_cast<DWORD>(c)) << 8) | static_cast<DWORD>(d);
    const auto port = static_cast<USHORT>((static_cast<BYTE>(high) << 8) | static_cast<unsigned>(low));
    auto& endpoint = ftp.dataEndpoint;
    endpoint.address = {};
    endpoint.address.sin_family = AF_INET;
    endpoint.address.sin_addr.s_addr = htonl(address);
    endpoint.address.sin_port = htons(port);
    erase_counted_string(endpoint.host, 0, endpoint.host.length);
    endpoint.valid = 1;
    return true;
}

void queue_ftp_child(FTPGetOp& ftp, TransportNativeSocket& socket, Ref child, FtpChild index) {
    queue_transport_socket_child_0044fca0(socket,
        track_transport_child_0043d6a0(ftp_ref(ftp), nullptr, child, static_cast<DWORD>(index)), INFINITE);
}

bool connect_ftp_socket(FTPGetOp& ftp, TransportNativeSocket& socket,
                        const TransportSocketAddress& endpoint, FtpChild index) {
    if (ftp.async.mode == 1) {
        queue_ftp_child(ftp, socket, make_transport_connect_child(nullptr, endpoint), index);
        return false;
    }
    const ScopedText child{retain(make_transport_connect_child(&socket, endpoint))};
    return check_ftp_status_0047c990(ftp,
        run_update_transport_operation_0043cb30(child.object, 2, socket_child_timeout_0043cc70(ftp.async)));
}

// 0047CA30 resolves the control host with port 21. 0047D3C0 connects to the PASV address.
bool connect_ftp_control_0047ca30(FTPGetOp& ftp) {
    TransportSocketAddress endpoint{};
    UpdaterCleanup host{[&] { release_string(endpoint.host); }};
    resolve_native_socket_endpoint_0044f320(endpoint, ftp.host, 21);
    return connect_ftp_socket(ftp, *ftp.control, endpoint, FtpChild::connectControl);
}

void queue_ftp_reply_0047cbd0(FTPGetOp& ftp) {
    queue_ftp_child(ftp, *ftp.control, make_transport_line_child(nullptr), FtpChild::reply);
}

ResourceByteBuffer* make_ftp_command(const FTPGetOp& ftp) {
    std::string_view command, argument;
    char offset[sizeof("-2147483648")];
    switch (ftp.state) {
    case FtpControlState::greeting: break;
    case FtpControlState::user: command = "USER "; argument = ftp_text(ftp.user); break;
    case FtpControlState::password: command = "PASS "; argument = ftp_text(ftp.password); break;
    case FtpControlState::directory: command = "CWD "; argument = ftp_text(ftp.directory); break;
    case FtpControlState::type: command = ftp.binary ? "TYPE I" : "TYPE A"; break;
    case FtpControlState::passive: command = "PASV"; break;
    case FtpControlState::restart:
        command = "REST ";
        argument = {offset, static_cast<std::size_t>(std::snprintf(offset, sizeof(offset), "%d",
            static_cast<int>(ftp.restartOffset)))};
        break;
    case FtpControlState::retrieve: command = "RETR "; argument = ftp_text(ftp.filename); break;
    }
    if (argument.size() > max_string_length - command.size() - 2) throw_string_length_0048c05b();
    const auto size = static_cast<DWORD>(command.size() + argument.size() + 2);
    auto* const bytes = static_cast<BYTE*>(cpp_allocate_0048c65e(size));
    UpdaterCleanup packet{[&] { crt_free_0048f17d(bytes); }};
    if (!command.empty()) std::memcpy(bytes, command.data(), command.size());
    if (!argument.empty()) std::memcpy(bytes + command.size(), argument.data(), argument.size());
    std::memcpy(bytes + size - 2, "\r\n", 2);
    auto* const storage = cpp_allocate_0048c65e(sizeof(ResourceByteBuffer));
    if (!storage) return nullptr;
    packet.dismiss();
    return ::new (storage) ResourceByteBuffer{resource_byte_buffer_vtable_004a9330, 0, bytes, size};
}

bool send_ftp_command_0047cca0(FTPGetOp& ftp) {
    auto* const packet = retain(make_ftp_command(ftp));
    UpdaterCleanup bytes{[&] { release(packet); }};
    if (ftp.async.mode == 1) {
        queue_ftp_child(ftp, *ftp.control, make_transport_send_child(nullptr, packet), FtpChild::send);
        queue_ftp_reply_0047cbd0(ftp);
        return false;
    }
    const ScopedText send{retain(make_transport_send_child(ftp.control, packet))};
    // The blocking path reports the next receive result, not the send status.
    run_update_transport_operation_0043cb30(send.object, 2, socket_child_timeout_0043cc70(ftp.async));
    return true;
}

void receive_ftp_data_0047d520(FTPGetOp& ftp) {
    // A zero length makes the provider read to EOF. FTP does not wait for a final control reply.
    const ScopedText child{retain(make_transport_receive_bytes_child(ftp.data, 0))};
    auto& receive = field<SocketBytesChild, 0>(child.object);
    if (ftp.progress) set_transport_receive_progress_00450330(child.object, ftp.progress, ftp.progressInterval);
    if (ftp.destination.length) {
        assign_string_00404580(receive.destination, ftp.destination, 0, MAXDWORD);
        receive.append = ftp.resume;
    }
    if (ftp.async.mode == 1) {
        track_transport_child_0043d6a0(ftp_ref(ftp), nullptr, child.object, static_cast<DWORD>(FtpChild::receiveData));
        run_update_transport_operation_0043cb30(child.object, 1, INFINITE);
        return;
    }
    const auto status = run_update_transport_operation_0043cb30(child.object, 2, socket_child_timeout_0043cc70(ftp.async));
    if (!status && !ftp.destination.length) assign_reference(ftp.result, receive.result);
    set_transport_operation_status_0043c880(ftp_ref(ftp), nullptr, receive.op.async.status);
}

// 0047D1A0 returns true while the blocking caller needs another control line.
bool advance_ftp_reply_0047d1a0(FTPGetOp& ftp, const SocketLineChild& child) {
    if (!check_ftp_status_0047c990(ftp, child.op.async.status)) return false;
    const auto* const line = child.result ? reinterpret_cast<const char*>(child.result->bytes) : nullptr;
    // Stock skips every line with '-' in column four, with no reply-code comparison.
    if (line && child.result->size > 3 && line[3] == '-') {
        if (ftp.async.mode == 1) queue_ftp_reply_0047cbd0(ftp);
        return true;
    }
    if (!read_ftp_reply_0047c9b0(ftp, line)) return false;
    switch (ftp.state) {
    case FtpControlState::greeting:
        ftp.state = FtpControlState::user;
        break;
    case FtpControlState::user:
        if (ftp.reply == 331) {
            ftp.state = FtpControlState::password;
            break;
        }
        [[fallthrough]];
    case FtpControlState::password:
        ftp.state = ftp.directory.length ? FtpControlState::directory : FtpControlState::type;
        break;
    case FtpControlState::directory:
        ftp.state = FtpControlState::type;
        break;
    case FtpControlState::type:
        ftp.state = FtpControlState::passive;
        break;
    case FtpControlState::passive:
        if (!read_ftp_passive_endpoint_0047d0e0(ftp, line)) return false;
        ftp.state = ftp.resume ? FtpControlState::restart : FtpControlState::retrieve;
        // This operation only connects out to a PASV data socket. It never sends PORT or listens.
        if (!connect_ftp_socket(ftp, *ftp.data, ftp.dataEndpoint, FtpChild::connectData)) return false;
        break;
    case FtpControlState::restart:
        if (ftp.reply == 504) ftp.resume = 0;
        ftp.state = FtpControlState::retrieve;
        break;
    case FtpControlState::retrieve:
        receive_ftp_data_0047d520(ftp);
        return false;
    }
    return send_ftp_command_0047cca0(ftp);
}

BYTE __fastcall complete_ftp_child_0047d6d0(Ref parent, void*, Ref child, DWORD index) {
    auto& ftp = field<FTPGetOp, 0>(parent);
    const auto& completed = field<SocketAsyncPrefix, 0>(child);
    if (completed.killed) {
        kill_transport_operation_0043c840(parent, nullptr, 1);
        return 1;
    }
    if (!check_ftp_status_0047c990(ftp, completed.status)) return 1;
    switch (static_cast<FtpChild>(index)) {
    case FtpChild::send: return 0;
    case FtpChild::connectControl: queue_ftp_reply_0047cbd0(ftp); break;
    case FtpChild::reply: advance_ftp_reply_0047d1a0(ftp, field<SocketLineChild, 0>(child)); break;
    case FtpChild::connectData: send_ftp_command_0047cca0(ftp); break;
    case FtpChild::receiveData:
        if (!ftp.destination.length) assign_reference(ftp.result, field<SocketBytesChild, 0>(child).result);
        set_transport_operation_status_0043c880(parent, nullptr, completed.status);
        break;
    default: return 0;
    }
    return 1;
}

TransportNativeSocket* make_ftp_stream_socket() {
    auto* const storage = cpp_allocate_0048c65e(sizeof(HttpTransportSocket));
    if (!storage) return nullptr;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    auto* const socket = construct_http_socket(storage, 0);
    allocation.dismiss();
    return socket;
}

void __fastcall start_ftp_get_0047d820(FTPGetOp* ftp) {
    assign_reference(ftp->result, static_cast<ResourceByteBuffer*>(nullptr));
    ftp->reply = 0;
    if (ftp->resume) {
        // Both operations use CRT stat (00499A31). FTP only uses the low size word.
        DWORD unusedModified;
        if (!read_http_resume_file(ftp_text(ftp->destination).data(), ftp->restartOffset, unusedModified))
            ftp->resume = 0;
    }
    assign_reference(ftp->control, make_ftp_stream_socket());
    assign_reference(ftp->data, make_ftp_stream_socket());
    ftp->state = FtpControlState::greeting;
    if (!connect_ftp_control_0047ca30(*ftp)) return;

    do {
        const ScopedText line{retain(make_transport_line_child(ftp->control))};
        run_update_transport_operation_0043cb30(line.object, 2, socket_child_timeout_0043cc70(ftp->async));
        if (!advance_ftp_reply_0047d1a0(*ftp, field<SocketLineChild, 0>(line.object))) return;
    } while (true);
}

void __fastcall complete_ftp_get_0047da60(FTPGetOp* ftp) {
    clear_tracked_transport_owner_0043d520(&ftp->tracker);
    const auto close = [](TransportNativeSocket*& socket) {
        if (!socket) return;
        close_native_socket_0044e1f0(*socket);
        assign_reference(socket, static_cast<TransportNativeSocket*>(nullptr));
    };
    close(ftp->control);
    close(ftp->data);
}

NativeMethod const ftp_get_vtable_004a9f18[]{
    reinterpret_cast<NativeMethod>(delete_ftp_get_0047c020),
    reinterpret_cast<NativeMethod>(start_ftp_get_0047d820),
    reinterpret_cast<NativeMethod>(complete_ftp_get_0047da60),
    reinterpret_cast<NativeMethod>(complete_ftp_child_0047d6d0),
};

} // namespace

FTPGetOp* __fastcall construct_ftp_get_op_0047c210(void* storage, void*, const CountedString& url, BYTE mode) {
    auto& ftp = *::new (storage) FTPGetOp;
    initialize_socket_async_prefix(ftp.async);
    {
        UpdaterCleanup lifetime{[&] { destroy_socket_async_prefix(ftp.async); }};
        construct_tracked_transport_owner_0047bdb0(&ftp.tracker);
        lifetime.dismiss();
    }
    ftp.async.methods = ftp_get_vtable_004a9f18;
    ftp.control = ftp.data = nullptr;
    ftp.host = ftp.remotePath = ftp.destination = ftp.user = ftp.password = ftp.directory = ftp.filename =
        {mode, nullptr, 0, 0};
    ftp.result = nullptr;
    ftp.reply = 0;
    ftp.progress = nullptr;
    ftp.progressInterval = 0;
    ftp.dataEndpoint = {};
    ftp.dataEndpoint.host.allocator = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&ftp.dataEndpoint) >> 24);
    ftp.binary = 1;
    ftp.resume = 0;
    ftp.restartOffset = 0;
    ftp.state = FtpControlState::greeting;
    UpdaterCleanup lifetime{[&] { destroy_ftp_get_0047c040(ftp); }};

    // 0047BEC0 sets the defaults. 0047C4A0 splits credentials only when requested.
    assign_ftp_text(ftp.user, "anonymous");
    assign_ftp_text(ftp.password, "anonymous");
    auto address = ftp_text(url);
    if (const auto scheme = address.find("://"); scheme != address.npos) address.remove_prefix(scheme + 3);
    if (mode) {
        if (const auto colon = address.find(':'); colon != address.npos) {
            assign_ftp_text(ftp.user, address.substr(0, colon));
            address.remove_prefix(colon + 1);
        }
        if (const auto at = address.rfind('@', address.find('/')); at != address.npos) {
            assign_ftp_text(ftp.password, address.substr(0, at));
            address.remove_prefix(at + 1);
        }
    }
    const auto slash = address.find('/');
    assign_ftp_text(ftp.host, address.substr(0, slash));
    if (slash != address.npos) {
        // 0047C6F0 splits at the last slash. The first slash after the host is not part of the path.
        const auto path = address.substr(slash + 1);
        assign_ftp_text(ftp.remotePath, path);
        const auto last = path.rfind('/');
        if (last == path.npos) {
            assign_ftp_text(ftp.directory, reader_tag_text_004c8950);
            assign_ftp_text(ftp.filename, path);
        } else {
            assign_ftp_text(ftp.directory, path.substr(0, last));
            assign_ftp_text(ftp.filename, path.substr(last + 1));
        }
    }
    lifetime.dismiss();
    return &ftp;
}
