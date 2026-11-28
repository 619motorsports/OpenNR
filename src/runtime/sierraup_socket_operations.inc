// SierraUp's TCP socket operations use the same AsyncOp queue and readiness
// scheduler as the other transport operations. The socket's FIFO is separate.
namespace {

struct SocketAsyncPrefix {
    NativeMethod const* methods;
    LONG references;
    CRITICAL_SECTION lock;
    Ref completion;
    void* queue;
    DWORD started, timeout, mode, status;
    BYTE completing, killed, startImmediately;
    TransportTimerTree* timer;
    TransportTimerNode* timerEntry;
};
static_assert(sizeof(SocketAsyncPrefix) == 0x44 && offsetof(SocketAsyncPrefix, completion) == 0x20 &&
              offsetof(SocketAsyncPrefix, status) == 0x34 && offsetof(SocketAsyncPrefix, timer) == 0x3c);

struct SocketChildPrefix {
    SocketAsyncPrefix async;
    BYTE scheduled;
    TransportInterestFields readiness;
};
static_assert(sizeof(SocketChildPrefix) == 0x5c && offsetof(SocketChildPrefix, readiness) == 0x48);

struct SocketConnectChild {
    SocketChildPrefix op;
    TransportSocketAddress endpoint;
};
struct SocketSendChild {
    SocketChildPrefix op;
    DWORD sent;
    const BYTE* bytes;
    DWORD length;
    ResourceByteBuffer* packet;
};
struct SocketReceiveBuffer {
    NativeMethod const* methods;
    BYTE prefixSize, includePrefix;
    DWORD capacity, length;
    BYTE* bytes;
};
struct SocketLineChild {
    SocketChildPrefix op;
    SocketReceiveBuffer input;
    ResourceByteBuffer* result;
};
struct SocketBytesChild {
    SocketChildPrefix op;
    SocketReceiveBuffer input;
    ResourceByteBuffer* result;
    DWORD target, received;
    CrtStream* stream;
    CountedString destination;
    BYTE append, ownsStream;
    DWORD modificationTime;
    Ref progress;
    DWORD progressInterval, progressBytes;
};
static_assert(sizeof(SocketConnectChild) == 0x84 && offsetof(SocketConnectChild, endpoint) == 0x5c &&
              sizeof(SocketSendChild) == 0x6c && offsetof(SocketSendChild, sent) == 0x5c &&
              offsetof(SocketSendChild, packet) == 0x68 &&
              sizeof(SocketReceiveBuffer) == 0x14 && offsetof(SocketReceiveBuffer, bytes) == 0x10 &&
              sizeof(SocketLineChild) == 0x74 && offsetof(SocketLineChild, result) == 0x70 &&
              sizeof(SocketBytesChild) == 0xa4 && offsetof(SocketBytesChild, result) == 0x70 &&
              offsetof(SocketBytesChild, target) == 0x74 && offsetof(SocketBytesChild, received) == 0x78 &&
              offsetof(SocketBytesChild, stream) == 0x7c && offsetof(SocketBytesChild, destination) == 0x80 &&
              offsetof(SocketBytesChild, append) == 0x90 && offsetof(SocketBytesChild, modificationTime) == 0x94 &&
              offsetof(SocketBytesChild, progress) == 0x98 && offsetof(SocketBytesChild, progressBytes) == 0xa0);

void* __fastcall delete_socket_async_prefix_0043c670(SocketAsyncPrefix*, void*, unsigned);
NativeMethod const socket_async_prefix_vtable_004a92c0[]{
    reinterpret_cast<NativeMethod>(delete_socket_async_prefix_0043c670),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
};

// 0043C620 / 0043C690: only the completion is an owning reference in this prefix.
void initialize_socket_async_prefix(SocketAsyncPrefix& op) {
    op.references = 0;
    op.methods = ref_base_vtable_004a7548;
    InitializeCriticalSection(&op.lock);
    op.completion = nullptr;
    op.methods = socket_async_prefix_vtable_004a92c0;
    op.queue = nullptr;
    op.started = 0;
    op.timeout = INFINITE;
    op.mode = 1;
    op.status = 0x186a4;
    op.completing = op.killed = op.startImmediately = 0;
    op.timer = nullptr;
}

void destroy_socket_async_prefix(SocketAsyncPrefix& op) {
    op.methods = socket_async_prefix_vtable_004a92c0;
    release(op.completion);
    DeleteCriticalSection(&op.lock);
    op.methods = ref_base_vtable_004a7548;
}

void* __fastcall delete_socket_async_prefix_0043c670(SocketAsyncPrefix* op, void*, unsigned flags) {
    destroy_socket_async_prefix(*op);
    if (flags & 1) crt_free_0048f17d(op);
    return op;
}

// 00448EC0 copies the socket-operation inline-start flag (004C8E69, initially zero).
BYTE socket_child_inline_start_004c8e69;

void initialize_socket_child_00448ec0(SocketChildPrefix& child, TransportNativeSocket* socket) {
    initialize_socket_async_prefix(child.async);
    child.async.startImmediately = socket_child_inline_start_004c8e69;
    child.scheduled = 0;
    child.readiness = {{-1, -1, -1}, retain(socket), {0, 0, 0}};
}

void destroy_socket_child(SocketChildPrefix& child) {
    release(child.readiness.socket);
    destroy_socket_async_prefix(child.async);
}

// In async mode each readiness callback makes a nonblocking attempt. In
// blocking mode select gets the time left in the original operation budget.
DWORD socket_child_timeout_0043cc70(const SocketAsyncPrefix& op) {
    if (op.mode == 1) return 0;
    const DWORD elapsed = GetTickCount() - op.started;
    return elapsed >= op.timeout ? 0 : op.timeout - elapsed;
}

void wait_socket_child_ready(TransportNativeSocket& socket, DWORD milliseconds, bool writing) {
    if (!milliseconds) return;
    fd_set ready;
    {
        EnterCriticalSection(&socket.lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket.lock); }};
        if (socket.handle == INVALID_SOCKET) return;
        ready.fd_count = 1;
        ready.fd_array[0] = socket.handle;
    }
    const timeval timeout{static_cast<LONG>(milliseconds / 1000), static_cast<LONG>(milliseconds % 1000 * 1000)};
    select(0x40, writing ? nullptr : &ready, writing ? &ready : nullptr, nullptr, &timeout);
}

DWORD wait_socket_child_connect_0044dbd0(TransportNativeSocket& socket, DWORD milliseconds) {
    SOCKET handle;
    {
        EnterCriticalSection(&socket.lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket.lock); }};
        handle = socket.handle;
        if (handle == INVALID_SOCKET) return native_socket_not_open;
    }
    fd_set writable, failed;
    writable.fd_count = failed.fd_count = 1;
    writable.fd_array[0] = failed.fd_array[0] = handle;
    const timeval timeout{static_cast<LONG>(milliseconds / 1000), static_cast<LONG>(milliseconds % 1000 * 1000)};
    const int ready = select(0x40, nullptr, &writable, &failed, &timeout);
    if (FD_ISSET(handle, &failed)) {
        int error = 0, size = sizeof(error);
        getsockopt(socket.handle, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&error), &size);
        return error ? static_cast<DWORD>(error) : 0x186b4;
    }
    return ready == 1 ? 0 : transport_timed_out;
}

void* __fastcall delete_socket_connect_child_0044a7a0(SocketConnectChild* child, void*, unsigned flags) {
    release_string(child->endpoint.host);
    destroy_socket_child(child->op);
    if (flags & 1) crt_free_0048f17d(child);
    return child;
}

DWORD __fastcall start_socket_connect_child_0044ea40(SocketConnectChild* child) {
    return connect_native_socket_0044da90(*child->op.readiness.socket, child->endpoint);
}

DWORD __fastcall poll_socket_connect_child_0044ea50(SocketConnectChild* child) {
    return wait_socket_child_connect_0044dbd0(*child->op.readiness.socket, socket_child_timeout_0043cc70(child->op.async));
}

Ref __fastcall no_socket_child_clone_00401ec0(Ref) { return nullptr; }

NativeMethod const socket_connect_child_vtable_004a94cc[]{
    reinterpret_cast<NativeMethod>(delete_socket_connect_child_0044a7a0),
    reinterpret_cast<NativeMethod>(start_socket_operation_00450ec0),
    reinterpret_cast<NativeMethod>(cleanup_socket_operation_00450f10),
    reinterpret_cast<NativeMethod>(start_socket_connect_child_0044ea40),
    reinterpret_cast<NativeMethod>(poll_socket_connect_child_0044ea50),
    reinterpret_cast<NativeMethod>(no_socket_child_clone_00401ec0),
};

Ref make_transport_connect_child(TransportNativeSocket* socket, const TransportSocketAddress& endpoint) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(SocketConnectChild));
    if (!storage) return nullptr;
    auto* const child = ::new (storage) SocketConnectChild;
    initialize_socket_child_00448ec0(child->op, socket);
    child->endpoint.host = {endpoint.host.allocator, nullptr, 0, 0};
    UpdaterCleanup owner{[&] { delete_socket_connect_child_0044a7a0(child, nullptr, 1); }};
    child->endpoint.keepHostName = endpoint.keepHostName;
    assign_string_00404580(child->endpoint.host, endpoint.host, 0, 0xffffffffu);
    child->endpoint.address = endpoint.address;
    child->endpoint.valid = endpoint.valid;
    child->op.async.methods = socket_connect_child_vtable_004a94cc;
    child->op.readiness.interests[1] = child->op.readiness.interests[2] = 1;
    owner.dismiss();
    return reinterpret_cast<Ref>(child);
}

void* __fastcall delete_socket_send_child_00449a00(SocketSendChild* child, void*, unsigned flags) {
    release(child->packet);
    destroy_socket_child(child->op);
    if (flags & 1) crt_free_0048f17d(child);
    return child;
}

DWORD __fastcall poll_socket_send_child_00450d50(SocketSendChild* child) {
    auto& socket = *child->op.readiness.socket;
    while (child->sent < child->length) {
        wait_socket_child_ready(socket, socket_child_timeout_0043cc70(child->op.async), true);
        int transferred = 0;
        const auto status = send_native_socket_0044de60(socket,
            reinterpret_cast<const char*>(child->bytes + child->sent),
            static_cast<int>(child->length - child->sent), &transferred);
        if (transferred > 0) child->sent += transferred;
        if (status != transport_timed_out || !socket_child_timeout_0043cc70(child->op.async)) return status;
    }
    return 0;
}

DWORD __fastcall start_socket_send_child_00450d30(Ref child) {
    field<SocketSendChild, 0>(child).sent = 0;
    return method<DWORD (__thiscall*)(Ref), 0x10>(child)(child);
}

NativeMethod const socket_send_child_vtable_004a949c[]{
    reinterpret_cast<NativeMethod>(delete_socket_send_child_00449a00),
    reinterpret_cast<NativeMethod>(start_socket_operation_00450ec0),
    reinterpret_cast<NativeMethod>(cleanup_socket_operation_00450f10),
    reinterpret_cast<NativeMethod>(start_socket_send_child_00450d30),
    reinterpret_cast<NativeMethod>(poll_socket_send_child_00450d50),
    reinterpret_cast<NativeMethod>(no_socket_child_clone_00401ec0),
};

Ref make_transport_send_child(TransportNativeSocket* socket, ResourceByteBuffer* packet) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(SocketSendChild));
    if (!storage) return nullptr;
    auto* const child = ::new (storage) SocketSendChild;
    initialize_socket_child_00448ec0(child->op, socket);
    child->sent = 0;
    child->bytes = packet ? packet->bytes : nullptr;
    child->length = packet ? packet->size : 0;
    child->packet = retain(packet);
    child->op.async.methods = socket_send_child_vtable_004a949c;
    child->op.readiness.interests[1] = 1;
    return reinterpret_cast<Ref>(child);
}

void* __fastcall delete_socket_receive_buffer_00440990(SocketReceiveBuffer*, void*, unsigned);
NativeMethod const socket_receive_buffer_vtable_004a936c[]{
    reinterpret_cast<NativeMethod>(delete_socket_receive_buffer_00440990),
};

void reset_socket_receive_buffer_00440920(SocketReceiveBuffer& input) {
    crt_free_0048f17d(input.bytes);
    input.bytes = nullptr;
    input.capacity = input.length = 0;
}

void* __fastcall delete_socket_receive_buffer_00440990(SocketReceiveBuffer* input, void*, unsigned flags) {
    input->methods = socket_receive_buffer_vtable_004a936c;
    crt_free_0048f17d(input->bytes);
    if (flags & 1) crt_free_0048f17d(input);
    return input;
}

void reserve_socket_receive_buffer_00440a00(SocketReceiveBuffer& input, DWORD capacity) {
    if (capacity <= input.capacity) return;
    auto* const bytes = static_cast<BYTE*>(cpp_allocate_0048c65e(capacity));
    if (input.length) std::memcpy(bytes, input.bytes, input.length);
    crt_free_0048f17d(input.bytes);
    input.bytes = bytes;
    input.capacity = capacity;
}

void append_socket_receive_buffer_00440a90(SocketReceiveBuffer& input, const void* source, DWORD count) {
    const DWORD required = input.length + count;
    if (required > input.capacity) {
        DWORD capacity = (std::max)(input.capacity, 32ul);
        while (capacity < required) capacity *= 2;
        reserve_socket_receive_buffer_00440a00(input, capacity);
    }
    std::memcpy(input.bytes + input.length, source, count);
    input.length = required;
}

// The HTTP receive builders use no size prefix. Transfer the allocation to
// the ByteBuffer without copying the payload.
void detach_socket_receive_buffer_00440c90(SocketReceiveBuffer& input, ResourceByteBuffer*& result) {
    auto* const bytes = input.bytes;
    const DWORD length = input.length;
    input.bytes = nullptr;
    input.length = input.capacity = 0;
    auto* const storage = cpp_allocate_0048c65e(sizeof(ResourceByteBuffer));
    auto* const packet = storage ? ::new (storage)
        ResourceByteBuffer{resource_byte_buffer_vtable_004a9330, 1, bytes, length} : nullptr;
    const ScopedText owner{reinterpret_cast<Ref>(packet)};
    assign_reference(result, packet);
}

void* __fastcall delete_socket_line_child_0044e980(SocketLineChild* child, void*, unsigned flags) {
    release(child->result);
    delete_socket_receive_buffer_00440990(&child->input, nullptr, 0);
    destroy_socket_child(child->op);
    if (flags & 1) crt_free_0048f17d(child);
    return child;
}

DWORD __fastcall poll_socket_line_child_00450900(SocketLineChild* child) {
    auto& socket = *child->op.readiness.socket;
    auto& input = child->input;
    for (;;) {
        wait_socket_child_ready(socket, socket_child_timeout_0043cc70(child->op.async), false);
        char byte;
        const auto status = receive_native_socket_0044df80(socket, &byte, 1, nullptr);
        if (status) {
            if (status != transport_timed_out || !socket_child_timeout_0043cc70(child->op.async)) return status;
            continue;
        }
        append_socket_receive_buffer_00440a90(input, &byte, 1);
        if (byte == '\n' && input.length >= 2 && input.bytes[input.length - 2] == '\r') {
            input.bytes[input.length - 2] = 0;
            --input.length;
            detach_socket_receive_buffer_00440c90(input, child->result);
            return 0;
        }
    }
}

DWORD __fastcall start_socket_line_child_004508c0(Ref child) {
    auto& line = field<SocketLineChild, 0>(child);
    reset_socket_receive_buffer_00440920(line.input);
    assign_reference(line.result, static_cast<ResourceByteBuffer*>(nullptr));
    return method<DWORD (__thiscall*)(Ref), 0x10>(child)(child);
}

Ref __fastcall clone_socket_line_child_0044e8a0(SocketLineChild* child);
NativeMethod const socket_line_child_vtable_004a9544[]{
    reinterpret_cast<NativeMethod>(delete_socket_line_child_0044e980),
    reinterpret_cast<NativeMethod>(start_socket_operation_00450ec0),
    reinterpret_cast<NativeMethod>(cleanup_socket_operation_00450f10),
    reinterpret_cast<NativeMethod>(start_socket_line_child_004508c0),
    reinterpret_cast<NativeMethod>(poll_socket_line_child_00450900),
    reinterpret_cast<NativeMethod>(clone_socket_line_child_0044e8a0),
};

Ref make_transport_line_child(TransportNativeSocket* socket) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(SocketLineChild));
    if (!storage) return nullptr;
    auto* const child = ::new (storage) SocketLineChild;
    initialize_socket_child_00448ec0(child->op, socket);
    child->input = {socket_receive_buffer_vtable_004a936c, 0, 1, 0, 0, nullptr};
    child->result = nullptr;
    child->op.async.methods = socket_line_child_vtable_004a9544;
    child->op.readiness.interests[0] = 1;
    return reinterpret_cast<Ref>(child);
}

Ref __fastcall clone_socket_line_child_0044e8a0(SocketLineChild* child) {
    return make_transport_line_child(child->op.readiness.socket);
}

// 0048E755 locks the CRT stream. 0048E784 copies into the active buffer or
// writes whole blocks using the CRT descriptor; this caller uses size one.
DWORD write_socket_receive_file_0048e755(CrtStream* stream, const char* source, DWORD total) {
    const auto index = stream_lock_index(stream);
    lock_stream(index, stream);
    UpdaterCleanup unlock{[&] { unlock_stream(index, stream); }};
    DWORD left = total, block = stream->flags & streamAnyBuffer ? stream->size : defaultStreamBufferSize;
    while (left) {
        const bool buffered = (stream->flags & streamLargeBuffer) != 0;
        DWORD consumed;
        if (buffered && stream->count) {
            consumed = (std::min)(left, static_cast<DWORD>(stream->count));
            std::memcpy(stream->cursor, source, consumed);
            stream->cursor += consumed;
            stream->count -= static_cast<int>(consumed);
        } else if (left >= block) {
            if (buffered && flush_stream_buffer_0049178c(*stream)) break;
            const DWORD size = block ? left - left % block : left;
            const int written = write_descriptor_00494eb0(stream->descriptor, source, size);
            if (written < 0 || static_cast<DWORD>(written) < size) {
                if (written >= 0) left -= written;
                stream->flags |= streamError;
                break;
            }
            consumed = static_cast<DWORD>(written);
        } else {
            if (fill_output_byte_00491971(*stream, *source) == -1) break;
            block = stream->size > 0 ? stream->size : 1;
            consumed = 1;
        }
        source += consumed;
        left -= consumed;
    }
    return total - left;
}

// 00499D5C writes the same supplied time to last access and last write.
void set_socket_receive_file_time_00499d5c(const char* path, DWORD seconds) {
    const auto descriptor = open_descriptor_004973f4(path, _O_BINARY | _O_RDWR, _SH_DENYNO, 0);
    if (descriptor < 0) return;
    const auto time = static_cast<__time32_t>(seconds);
    std::tm localTime;
    bool updated = false;
    if (_localtime32_s(&localTime, &time) == 0) {
        const SYSTEMTIME local{static_cast<WORD>(localTime.tm_year + 1900),
            static_cast<WORD>(localTime.tm_mon + 1), 0, static_cast<WORD>(localTime.tm_mday),
            static_cast<WORD>(localTime.tm_hour), static_cast<WORD>(localTime.tm_min),
            static_cast<WORD>(localTime.tm_sec), 0};
        FILETIME wall, utc;
        updated = SystemTimeToFileTime(&local, &wall) && LocalFileTimeToFileTime(&wall, &utc) &&
            SetFileTime(io_slot(descriptor).handle, nullptr, &utc, &utc);
    }
    if (!updated) current_thread()->errorNumber = 22;
    close_descriptor_00491653(descriptor);
}

constexpr DWORD socket_receive_open_error = 0x186a7, socket_receive_write_error = 0x186a8;

const char* socket_receive_path(const SocketBytesChild& child) {
    return child.destination.bytes ? child.destination.bytes : "";
}

DWORD close_socket_receive_file_00450740(SocketBytesChild& child, DWORD status) {
    if (!child.stream) return status;
    if (child.ownsStream && close_stream_0048d885(child.stream)) status = socket_receive_write_error;
    if (child.modificationTime)
        set_socket_receive_file_time_00499d5c(socket_receive_path(child), child.modificationTime);
    child.stream = nullptr;
    return status;
}

DWORD finish_socket_receive_bytes_004507c0(SocketBytesChild& child, DWORD status) {
    if (child.stream) return close_socket_receive_file_00450740(child, status);
    detach_socket_receive_buffer_00440c90(child.input, child.result);
    return status;
}

struct SocketReceiveProgressOp {
    SocketAsyncPrefix async;
    Ref receive;
};
static_assert(sizeof(SocketReceiveProgressOp) == 0x48 && offsetof(SocketReceiveProgressOp, receive) == 0x44);

void* __fastcall delete_socket_receive_progress_004506b0(SocketReceiveProgressOp* op, void*, unsigned flags) {
    release(op->receive);
    destroy_socket_async_prefix(op->async);
    if (flags & 1) crt_free_0048f17d(op);
    return op;
}

void __fastcall start_socket_receive_progress_004506a0(Ref op) {
    set_transport_operation_status_0043c880(op, nullptr, 0);
}

NativeMethod const socket_receive_progress_vtable_004a95b0[]{
    reinterpret_cast<NativeMethod>(delete_socket_receive_progress_004506b0),
    reinterpret_cast<NativeMethod>(start_socket_receive_progress_004506a0),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
};

void post_socket_receive_progress(SocketBytesChild& child) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(SocketReceiveProgressOp));
    auto* const event = ::new (storage) SocketReceiveProgressOp;
    initialize_socket_async_prefix(event->async);
    event->receive = retain(reinterpret_cast<Ref>(&child));
    event->async.methods = socket_receive_progress_vtable_004a95b0;
    const ScopedText owner{retain(reinterpret_cast<Ref>(event))};
    assign_reference(event->async.completion, child.progress);
    run_update_transport_operation_0043cb30(owner.object, child.op.async.mode, 0);
}

DWORD __fastcall poll_socket_bytes_child_00450430(SocketBytesChild* child) {
    auto& input = child->input;
    auto& socket = *child->op.readiness.socket;
    for (;;) {
        wait_socket_child_ready(socket, socket_child_timeout_0043cc70(child->op.async), false);
        int transferred = 0;
        DWORD status;
        if (child->target && !child->stream) {
            status = receive_native_socket_0044df80(socket, reinterpret_cast<char*>(input.bytes + input.length),
                static_cast<int>(input.capacity - input.length), &transferred);
            if (transferred > 0) input.length += transferred;
        } else {
            char chunk[0x400];
            status = receive_native_socket_0044df80(socket, chunk, sizeof(chunk), &transferred);
            if (transferred > 0) {
                if (!child->stream) append_socket_receive_buffer_00440a90(input, chunk, transferred);
                else if (write_socket_receive_file_0048e755(child->stream, chunk, transferred) !=
                         static_cast<DWORD>(transferred))
                    return finish_socket_receive_bytes_004507c0(*child, socket_receive_write_error);
            }
        }
        child->received += transferred;
        if (transferred > 0 && child->progress) {
            child->progressBytes += transferred;
            if (child->progressBytes > child->progressInterval) {
                post_socket_receive_progress(*child);
                child->progressBytes %= child->progressInterval;
            }
        }
        if (child->target ? child->received == child->target : status == native_socket_receive_closed)
            return finish_socket_receive_bytes_004507c0(*child, 0);
        if (status && (status != transport_timed_out || !socket_child_timeout_0043cc70(child->op.async))) return status;
    }
}

// 00450280 and 00450290 jump to 004503A0 and 00450430 respectively.
DWORD __fastcall start_socket_bytes_child_004503a0(SocketBytesChild* child) {
    child->received = child->progressBytes = 0;
    child->ownsStream = 0;
    if (!child->stream && child->destination.length) {
        child->stream = open_stream_0048dac3(socket_receive_path(*child), child->append ? "a+b" : "wb");
        if (!child->stream) return socket_receive_open_error;
        child->ownsStream = 1;
    }
    if (child->target && !child->stream) reserve_socket_receive_buffer_00440a00(child->input, child->target);
    return poll_socket_bytes_child_00450430(child);
}

void __fastcall cleanup_socket_bytes_child_004508a0(Ref child) {
    cleanup_socket_operation_00450f10(child);
    auto& bytes = field<SocketBytesChild, 0>(child);
    close_socket_receive_file_00450740(bytes, bytes.op.async.status);
}

void* __fastcall delete_socket_bytes_child_00450310(SocketBytesChild* child, void*, unsigned flags) {
    release(child->progress);
    release_string(child->destination);
    release(child->result);
    delete_socket_receive_buffer_00440990(&child->input, nullptr, 0);
    destroy_socket_child(child->op);
    if (flags & 1) crt_free_0048f17d(child);
    return child;
}

Ref __fastcall clone_socket_bytes_child_004502a0(SocketBytesChild* child);
NativeMethod const socket_bytes_child_vtable_004a9594[]{
    reinterpret_cast<NativeMethod>(delete_socket_bytes_child_00450310),
    reinterpret_cast<NativeMethod>(start_socket_operation_00450ec0),
    reinterpret_cast<NativeMethod>(cleanup_socket_bytes_child_004508a0),
    reinterpret_cast<NativeMethod>(start_socket_bytes_child_004503a0),
    reinterpret_cast<NativeMethod>(poll_socket_bytes_child_00450430),
    reinterpret_cast<NativeMethod>(clone_socket_bytes_child_004502a0),
};

// 00450190. A zero target means read until the peer closes its send side.
Ref make_transport_receive_bytes_child(TransportNativeSocket* socket, DWORD total) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(SocketBytesChild));
    if (!storage) return nullptr;
    auto* const child = ::new (storage) SocketBytesChild;
    initialize_socket_child_00448ec0(child->op, socket);
    child->input = {socket_receive_buffer_vtable_004a936c, 0, 1, 0, 0, nullptr};
    child->result = nullptr;
    child->target = total;
    child->stream = nullptr;
    child->destination = {static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(socket)), nullptr, 0, 0};
    child->append = 0;
    child->modificationTime = 0;
    child->progress = nullptr;
    child->op.async.methods = socket_bytes_child_vtable_004a9594;
    child->op.readiness.interests[0] = 1;
    return reinterpret_cast<Ref>(child);
}

Ref __fastcall clone_socket_bytes_child_004502a0(SocketBytesChild* child) {
    return make_transport_receive_bytes_child(child->op.readiness.socket, child->target);
}

void set_transport_receive_progress_00450330(Ref operation, Ref completion, DWORD interval) {
    auto& child = field<SocketBytesChild, 0>(operation);
    assign_reference(child.progress, completion);
    child.progressInterval = interval;
}

struct HttpTransportSocket {
    TransportNativeSocket base;
    Ref defaultCompletion, activeCompletion, readCompletion, closeCompletion;
    Ref read, active, auxiliary;
    UpdaterList<TransportWorkNode> pending;
    BYTE suppressKilledRead;
};
static_assert(sizeof(HttpTransportSocket) == 0x9c && offsetof(HttpTransportSocket, defaultCompletion) == 0x70 &&
              offsetof(HttpTransportSocket, read) == 0x80 && offsetof(HttpTransportSocket, active) == 0x84 &&
              offsetof(HttpTransportSocket, pending) == 0x8c && offsetof(HttpTransportSocket, suppressKilledRead) == 0x98);

void __fastcall prepare_http_socket_open_0044ffc0(HttpTransportSocket* socket) {
    socket->suppressKilledRead = 0;
}

void __fastcall cancel_http_socket_operations_0044ffd0(HttpTransportSocket* socket) {
    socket->suppressKilledRead = 0;
    const auto cancel = [](Ref& operation, Ref originalCompletion) {
        if (!operation) return;
        assign_reference(field<Ref, 0x20>(operation), originalCompletion);
        kill_transport_operation_0043c840(operation, nullptr, 1);
        assign_reference(operation, Ref{});
    };
    cancel(socket->read, socket->readCompletion);
    if (socket->active) {
        cancel(socket->active, socket->activeCompletion);
        assign_reference(socket->activeCompletion, Ref{});
    }
    auto& pending = socket->pending;
    for (auto* node = pending.head->next; node != pending.head; node = node->next)
        kill_transport_operation_0043c840(node->operation, nullptr, 1);
    if (socket->auxiliary) {
        kill_transport_operation_0043c840(socket->auxiliary, nullptr, 1);
        assign_reference(socket->auxiliary, Ref{});
    }
    clear_updater_list(pending, [](TransportWorkNode& node) { release(node.operation); });
}

void __fastcall clear_http_socket_completions_004500f0(HttpTransportSocket* socket) {
    assign_reference(socket->defaultCompletion, Ref{});
    assign_reference(socket->activeCompletion, Ref{});
    assign_reference(socket->readCompletion, Ref{});
    assign_reference(socket->closeCompletion, Ref{});
}

void* __fastcall delete_http_socket_0044e310(HttpTransportSocket* socket, void*, unsigned flags) {
    clear_updater_list(socket->pending, [](TransportWorkNode& node) { release(node.operation); });
    free_updater_list_head(socket->pending);
    release(socket->auxiliary);
    release(socket->active);
    release(socket->read);
    release(socket->closeCompletion);
    release(socket->readCompletion);
    release(socket->activeCompletion);
    release(socket->defaultCompletion);
    delete_native_socket_0044d260(&socket->base, nullptr, flags);
    return socket;
}

TransportNativeSocket* __fastcall allocate_same_http_socket_00449520(const TransportNativeSocket* socket);
NativeMethod const http_socket_vtable_004a952c[]{
    reinterpret_cast<NativeMethod>(delete_http_socket_0044e310),
    reinterpret_cast<NativeMethod>(prepare_http_socket_open_0044ffc0),
    reinterpret_cast<NativeMethod>(cancel_http_socket_operations_0044ffd0),
    reinterpret_cast<NativeMethod>(clear_http_socket_completions_004500f0),
    reinterpret_cast<NativeMethod>(allocate_same_http_socket_00449520),
};

// 0044E2F0 calls the 0044F470 stream-socket constructor. 0044D280 is the
// destructor of the raw base, paired with the constructor at 0044D120.
TransportNativeSocket* construct_http_socket(void* storage, int kind) {
    auto* const socket = ::new (storage) HttpTransportSocket;
    construct_native_socket_0044d120(&socket->base, nullptr, kind);
    UpdaterCleanup base{[&] { delete_native_socket_0044d260(&socket->base, nullptr, 0); }};
    socket->defaultCompletion = socket->activeCompletion = socket->readCompletion = socket->closeCompletion = nullptr;
    socket->read = socket->active = socket->auxiliary = nullptr;
    construct_updater_list(socket->pending, static_cast<BYTE>(kind));
    socket->base.methods = http_socket_vtable_004a952c;
    socket->suppressKilledRead = 0;
    base.dismiss();
    return &socket->base;
}

TransportNativeSocket* __fastcall allocate_same_http_socket_00449520(const TransportNativeSocket* socket) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(HttpTransportSocket));
    if (!storage) return nullptr;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    auto* const clone = construct_http_socket(storage, socket->kind);
    allocation.dismiss();
    return clone;
}

// Reset adds the +0C virtual call before the same raw handle closure as 0044E1F0.
void reset_native_socket_0044e270(TransportNativeSocket& socket) {
    if (socket.closeCallback) socket.closeCallback(&socket);
    EnterCriticalSection(&socket.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket.lock); }};
    method<Method, 8>(&socket)(&socket);
    method<Method, 0xc>(&socket)(&socket);
    if (socket.handle != INVALID_SOCKET) {
        shutdown(socket.handle, SD_SEND);
        if (closesocket(socket.handle) != 0 && native_socket_error_0044d5f0() == transport_timed_out) {
            const linger abortive{1, 0};
            setsockopt(socket.handle, SOL_SOCKET, SO_LINGER,
                reinterpret_cast<const char*>(&abortive), sizeof(abortive));
            closesocket(socket.handle);
        }
        socket.handle = INVALID_SOCKET;
        add_native_socket_stat(native_socket_handle_count_004c8e9c, -1);
    }
    socket.connectStarted = socket.opened = 0;
}

void resolve_native_socket_host_0044ecc0(TransportSocketAddress& endpoint, const CountedString& host, USHORT port) {
    endpoint.address = {};
    endpoint.valid = 0;
    const char* const name = host.bytes ? host.bytes : "";
    auto address = inet_addr(name);
    if (address == INADDR_NONE) {
        const auto* const entry = gethostbyname(name);
        if (!entry) return;
        std::memcpy(&address, entry->h_addr_list[0], sizeof(address));
    }
    if (endpoint.keepHostName) assign_string_00404580(endpoint.host, host, 0, 0xffffffffu);
    else erase_counted_string(endpoint.host, 0, endpoint.host.length);
    endpoint.address.sin_family = AF_INET;
    endpoint.address.sin_addr.s_addr = address;
    endpoint.address.sin_port = htons(port);
    endpoint.valid = 1;
}

// An explicit port overrides the supplied default, even when it parses to zero.
void resolve_native_socket_endpoint_0044f320(TransportSocketAddress& endpoint, const CountedString& host, USHORT port) {
    const auto* const colon = host.length ? static_cast<const char*>(std::memchr(host.bytes, ':', host.length)) : nullptr;
    if (!colon) {
        resolve_native_socket_host_0044ecc0(endpoint, host, port);
        return;
    }
    const auto prefix = static_cast<DWORD>(colon - host.bytes);
    const ScopedCountedString name([&](CountedString& value) {
        value = {host.allocator, nullptr, 0, 0};
        assign_string_00404580(value, host, 0, prefix);
    });
    resolve_native_socket_host_0044ecc0(endpoint, name.value, static_cast<USHORT>(parse_resource_decimal_0048dce2(colon + 1)));
}

void promote_http_socket_queue_0044fe10(HttpTransportSocket& socket);
void start_http_socket_read_0044fb10(HttpTransportSocket& socket);

DWORD __fastcall close_http_socket_child_0044fa70(SocketChildPrefix* child) {
    close_native_socket_0044e1f0(*child->readiness.socket);
    return 0;
}

DWORD __fastcall start_http_socket_close_child_00448eb0(Ref child) {
    return method<DWORD (__thiscall*)(Ref), 0x10>(child)(child);
}

void* __fastcall delete_http_socket_close_child_0044fa80(SocketChildPrefix* child, void*, unsigned flags) {
    destroy_socket_child(*child);
    if (flags & 1) crt_free_0048f17d(child);
    return child;
}

NativeMethod const http_socket_close_child_vtable_004a9578[]{
    reinterpret_cast<NativeMethod>(delete_http_socket_close_child_0044fa80),
    reinterpret_cast<NativeMethod>(start_socket_operation_00450ec0),
    reinterpret_cast<NativeMethod>(cleanup_socket_operation_00450f10),
    reinterpret_cast<NativeMethod>(start_http_socket_close_child_00448eb0),
    reinterpret_cast<NativeMethod>(close_http_socket_child_0044fa70),
    reinterpret_cast<NativeMethod>(no_socket_child_clone_00401ec0),
};

void notify_http_socket_closed(HttpTransportSocket& socket, Ref completion, DWORD status) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(SocketChildPrefix));
    auto* const child = ::new (storage) SocketChildPrefix;
    initialize_socket_child_00448ec0(*child, &socket.base);
    child->async.methods = http_socket_close_child_vtable_004a9578;
    const ScopedText notification{retain(reinterpret_cast<Ref>(child))};
    assign_reference(child->async.completion, completion);
    // 0043C920 publishes a completion without running the I/O entry point.
    child->async.status = transport_pending;
    set_transport_operation_status_0043c880(notification.object, nullptr, status);
}

// 0044F7B0 retires the FIFO entry before calling the saved completion. On a
// stream error it delivers that result before closing and cancelling the queue.
void __cdecl complete_http_socket_child_0044f720(Ref child, TransportNativeSocket* base) {
    UpdaterCleanup owner{[&] { release(base); }};
    const ScopedText argument{child};
    auto& socket = *reinterpret_cast<HttpTransportSocket*>(base);
    ScopedText saved{nullptr}, onClose{nullptr};
    bool close;
    {
        EnterCriticalSection(&base->lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&base->lock); }};
        const auto status = field<DWORD, 0x34>(child);
        close = (status && base->kind != 1) || base->handle == INVALID_SOCKET;
        if (child == socket.active) {
            assign_reference(saved.object, socket.activeCompletion);
            assign_reference(socket.activeCompletion, Ref{});
            assign_reference(socket.active, Ref{});
            if (!close) promote_http_socket_queue_0044fe10(socket);
        } else if (child == socket.read) {
            assign_reference(saved.object, socket.readCompletion);
            if (close) {
                if (socket.suppressKilledRead && field<BYTE, 0x39>(child)) {
                    close = false;
                    assign_reference(saved.object, Ref{});
                }
                assign_reference(socket.read, Ref{});
            } else {
                assign_reference(socket.read, method<Ref (__thiscall*)(Ref), 0x14>(child)(child));
                start_http_socket_read_0044fb10(socket);
            }
        }
        if (close) assign_reference(onClose.object, socket.closeCompletion);
    }
    if (saved.object) method<void (__thiscall*)(Ref, Ref), 4>(saved.object)(saved.object, retain(child));
    if (close) {
        close_native_socket_0044e1f0(*base);
        if (onClose.object) notify_http_socket_closed(socket, onClose.object, field<DWORD, 0x34>(child));
    }
}

struct HttpSocketCompletion {
    NativeMethod const* methods;
    LONG references;
    void (__cdecl* invoke)(Ref, TransportNativeSocket*);
    TransportNativeSocket* socket;
};
static_assert(sizeof(HttpSocketCompletion) == 0x10 && offsetof(HttpSocketCompletion, socket) == 0xc);

void* __fastcall delete_http_socket_completion_0044ba40(HttpSocketCompletion* completion, void*, unsigned flags) {
    release(completion->socket);
    completion->methods = ref_base_vtable_004a7548;
    if (flags & 1) crt_free_0048f17d(completion);
    return completion;
}

void __fastcall call_http_socket_completion_0044b7c0(HttpSocketCompletion* completion, void*, Ref child) {
    const ScopedText argument{child};
    auto* const socket = retain(completion->socket);
    completion->invoke(retain(child), socket);
}

NativeMethod const http_socket_completion_vtable_004a9508[]{
    reinterpret_cast<NativeMethod>(delete_http_socket_completion_0044ba40),
    reinterpret_cast<NativeMethod>(call_http_socket_completion_0044b7c0),
};

Ref make_http_socket_completion_0044b760(TransportNativeSocket* socket) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(HttpSocketCompletion));
    return storage ? reinterpret_cast<Ref>(::new (storage) HttpSocketCompletion{
        http_socket_completion_vtable_004a9508, 0, complete_http_socket_child_0044f720, retain(socket)}) : nullptr;
}

void start_http_socket_read_0044fb10(HttpTransportSocket& socket) {
    EnterCriticalSection(&socket.base.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket.base.lock); }};
    const auto read = socket.read;
    if (!read || field<DWORD, 0x34>(read) == transport_pending) return;
    assign_reference(field<Ref, 0x20>(read), make_http_socket_completion_0044b760(&socket.base));
    assign_reference(field<TransportNativeSocket*, 0x54>(read), &socket.base);
    run_update_transport_operation_0043cb30(read, 1, INFINITE);
}

void promote_http_socket_queue_0044fe10(HttpTransportSocket& socket) {
    EnterCriticalSection(&socket.base.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket.base.lock); }};
    if (socket.active || !socket.pending.count) return;
    auto* const node = socket.pending.head->next;
    assign_reference(socket.active, node->operation);
    node->previous->next = node->next;
    node->next->previous = node->previous;
    release(node->operation);
    crt_free_0048f17d(node);
    --socket.pending.count;
    const auto active = socket.active;
    auto& completion = field<Ref, 0x20>(active);
    assign_reference(socket.activeCompletion, completion);
    assign_reference(completion, make_http_socket_completion_0044b760(&socket.base));
    assign_reference(field<TransportNativeSocket*, 0x54>(active), &socket.base);
    run_update_transport_operation_0043cb30(active, 1, field<DWORD, 0x2c>(active));
}

void queue_transport_socket_child_0044fca0(TransportNativeSocket& base, Ref child, DWORD timeout) {
    auto& socket = *reinterpret_cast<HttpTransportSocket*>(&base);
    EnterCriticalSection(&base.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&base.lock); }};
    assign_reference(field<TransportNativeSocket*, 0x54>(child), &base);
    if (field<DWORD, 0x34>(child) != transport_pending) field<DWORD, 0x2c>(child) = timeout;
    auto& completion = field<Ref, 0x20>(child);
    if (!completion) assign_reference(completion, socket.defaultCompletion);
    {
        const ScopedText argument{retain(child)};
        auto* const head = socket.pending.head;
        auto* const node = ::new (cpp_allocate_0048c65e(sizeof(TransportWorkNode)))
            TransportWorkNode{head, head->previous, retain(child)};
        node->previous->next = node;
        head->previous = node;
        ++socket.pending.count;
    }
    promote_http_socket_queue_0044fe10(socket);
}

} // namespace
