struct HTTPGetOp {
    SocketAsyncPrefix async;
    TrackedTransportOwner tracker;
    TransportNativeSocket* socket;
    CountedString host, path, filename;
    DWORD unusedBc;
    CountedString proxy, redirectHost, redirectPath;
    DWORD modified, savedModified, savedLength;
    CountedString contentType;
    DWORD contentLength;
    ResourceByteBuffer* result;
    int httpStatus;
    BYTE display;
    Ref progress;
    DWORD progressInterval;
    int redirectCount;
};
static_assert(sizeof(HTTPGetOp) == 0x128 && offsetof(HTTPGetOp, async) == 0 &&
    offsetof(HTTPGetOp, tracker) == 0x44 && offsetof(HTTPGetOp, socket) == 0x88 &&
    offsetof(HTTPGetOp, host) == 0x8c && offsetof(HTTPGetOp, path) == 0x9c &&
    offsetof(HTTPGetOp, filename) == 0xac && offsetof(HTTPGetOp, proxy) == 0xc0 &&
    offsetof(HTTPGetOp, redirectHost) == 0xd0 && offsetof(HTTPGetOp, redirectPath) == 0xe0 &&
    offsetof(HTTPGetOp, modified) == 0xf0 && offsetof(HTTPGetOp, savedLength) == 0xf8 &&
    offsetof(HTTPGetOp, contentType) == 0xfc && offsetof(HTTPGetOp, contentLength) == 0x10c &&
    offsetof(HTTPGetOp, result) == 0x110 && offsetof(HTTPGetOp, httpStatus) == 0x114 &&
    offsetof(HTTPGetOp, display) == 0x118 && offsetof(HTTPGetOp, progress) == 0x11c &&
    offsetof(HTTPGetOp, progressInterval) == 0x120 && offsetof(HTTPGetOp, redirectCount) == 0x124);

HTTPGetOp* __fastcall construct_http_get_op_0047ef30(void*, void*, const CountedString&, const CountedString&);

namespace {

Ref http_ref(HTTPGetOp& http) { return reinterpret_cast<Ref>(&http); }

std::string_view http_string_view(const CountedString& text) {
    return {text.bytes ? text.bytes : "", text.length};
}

void assign_http_text(CountedString& text, std::string_view bytes) {
    const CountedString view{0, const_cast<char*>(bytes.data()), static_cast<DWORD>(bytes.size()), 0};
    assign_string_00404580(text, view, 0, MAXDWORD);
}

void destroy_http_get_0047f100(HTTPGetOp& http) {
    release(http.progress);
    release(http.result);
    release_string(http.contentType);
    release_string(http.redirectPath);
    release_string(http.redirectHost);
    release_string(http.proxy);
    release_string(http.filename);
    release_string(http.path);
    release_string(http.host);
    release(http.socket);
    destroy_tracked_transport_owner_00478660(&http.tracker.maps);
    DeleteCriticalSection(&http.tracker.lock);
    destroy_socket_async_prefix(http.async);
}

void* __fastcall delete_http_get_0047f0e0(HTTPGetOp* http, void*, unsigned flags) {
    destroy_http_get_0047f100(*http);
    if (flags & 1) crt_free_0048f17d(http);
    return http;
}

bool check_http_status(HTTPGetOp& http, DWORD status) {
    if (!status) return true;
    set_transport_operation_status_0043c880(http_ref(http), nullptr, status);
    return false;
}

bool read_http_status_0047f770(HTTPGetOp& http, const char* line) {
    // The first field is skipped; the stock scanner does not validate the HTTP version.
    if (!line || sscanf_s(line, "%*s%d", &http.httpStatus) != 1) return check_http_status(http, 0x186fb);
    if (http.httpStatus >= 200 && http.httpStatus <= 302) return true;
    return check_http_status(http, 0x186fc);
}

constexpr std::string_view http_months[]{"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
constexpr std::string_view http_upper_months[]{"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};

bool http_date_digit(char byte) { return byte >= '0' && byte <= '9'; }

// 0048ED40 adds the standard bias before checking the 32-bit local timestamp.
DWORD http_modified_seconds(const std::tm& date) {
    constexpr int monthEnd[]{-1, 30, 58, 89, 119, 150, 180, 211, 242, 272, 303, 333};
    static const DWORD bias = [] {
        _tzset();
        long seconds = 0;
        _get_timezone(&seconds);
        return static_cast<DWORD>(seconds);
    }();
    const int year = date.tm_year;
    if (year < 69 || year > 139) return MAXDWORD - bias;
    const auto month = date.tm_mon;
    const int monthDay = monthEnd[month] + (year % 4 == 0 && month > 1);
    const auto days = static_cast<std::int64_t>(date.tm_mday) +
        year * 365 - 25567 + (year - 1) / 4 + monthDay;
    const auto seconds = ((days * 24 + date.tm_hour) * 60 + date.tm_min) * 60 + date.tm_sec;
    if (seconds < INT32_MIN || seconds > INT32_MAX) return MAXDWORD - bias;
    const auto local = static_cast<DWORD>(seconds) + bias;
    return static_cast<LONG>(local) < 0 ? MAXDWORD - bias : static_cast<DWORD>(seconds);
}

// 0047FB50 accepts both day-first and month-first dates, with the year before or after the time.
DWORD read_http_modified_0047fb50(std::string_view text) {
    const auto skip = [&](std::string_view delimiters) {
        const auto first = text.find_first_not_of(delimiters);
        text.remove_prefix((std::min)(first, text.size()));
    };
    const auto readNumber = [&](std::string_view delimiters) {
        DWORD number = 0;
        const auto end = text.find_first_of(delimiters);
        const auto length = (std::min)(end, text.size());
        for (char byte : text.substr(0, length)) number = number * 10u + static_cast<signed char>(byte) - '0';
        text.remove_prefix(length);
        return static_cast<int>(number);
    };
    skip(" ");
    const auto weekday = text.find(' ');
    if (weekday == text.npos) return 0;
    text.remove_prefix(weekday);
    skip(" ");
    const bool dayFirst = !text.empty() && http_date_digit(text.front());
    int day = 0;
    if (dayFirst) {
        day = readNumber(" -");
        skip(" -");
    }
    const auto month = text.substr(0, 3);
    int monthIndex = 0;
    while (monthIndex != 12 && month != http_months[monthIndex] && month != http_upper_months[monthIndex]) ++monthIndex;
    if (monthIndex == 12) return 0;
    text.remove_prefix(3);
    skip(" -");
    if (!dayFirst) {
        day = readNumber(" -");
        skip(" -");
    }
    if (text.size() < 3) return 0;
    const bool yearFirst = text[2] != ':';
    int year = 0;
    if (yearFirst) year = readNumber(" ");
    skip(" ");
    if (text.size() < 8 || text[2] != ':' || text[5] != ':') return 0;
    for (const auto index : {0, 1, 3, 4, 6, 7}) if (!http_date_digit(text[index])) return 0;
    const auto pair = [&](unsigned offset) { return (text[offset] - '0') * 10 + text[offset + 1] - '0'; };
    std::tm date{};
    date.tm_sec = pair(6);
    date.tm_min = pair(3);
    date.tm_hour = pair(0);
    date.tm_mday = day;
    date.tm_mon = monthIndex;
    if (!yearFirst) {
        text.remove_prefix(8);
        skip(" ");
        year = readNumber(" ");
        if (text.empty() && !year) return 0;
    }
    date.tm_year = year < 100 ? year : year - 1900;
    return http_modified_seconds(date);
}

bool read_http_redirect_0047f7f0(HTTPGetOp& http, const char* value) {
    const auto* const scheme = std::strstr(value, "://");
    const auto* const host = scheme ? scheme + 3 : nullptr;
    const auto* const path = host ? std::strchr(host, '/') : nullptr;
    if (!path) return check_http_status(http, 0x186fd);
    assign_http_text(http.redirectHost, {host, static_cast<std::size_t>(path - host)});
    assign_http_text(http.redirectPath, path);
    return true;
}

bool read_http_header_0047f990(HTTPGetOp& http, const char* line) {
    const auto* const colon = std::strchr(line, ':');
    if (!colon) return true;
    constexpr const char* names[]{"Content-Length", "Content-Type", "Last-Modified", "Location"};
    unsigned index = 0;
    for (const auto* name : names) {
        const auto* byte = line;
        while (byte != colon && *name && upper_narrow_0048d4fd(static_cast<signed char>(*byte)) ==
            upper_narrow_0048d4fd(static_cast<signed char>(*name))) {
            ++byte;
            ++name;
        }
        if (byte == colon) break;
        ++index;
    }
    const char* value = colon + 1;
    while (*value == ' ') ++value;
    switch (index) {
    case 0: http.contentLength = parse_resource_decimal_0048dce2(value); break;
    case 1: assign_http_text(http.contentType, value); break;
    case 2: http.modified = read_http_modified_0047fb50(colon + 1); break;
    case 3: return read_http_redirect_0047f7f0(http, value);
    }
    return true;
}

bool is_http_stat_root(const char* path, DWORD length) {
    if (length == 3) return true;
    const auto slash = [](char byte) { return byte == '/' || byte == '\\'; };
    if (length < 5 || !slash(path[0]) || !slash(path[1])) return false;
    const char* end = path + 3;
    while (*end && !slash(*end)) ++end;
    if (!*end || !*++end) return false;
    while (*end && !slash(*end)) ++end;
    return !*end || !end[1];
}

DWORD http_file_seconds(const SYSTEMTIME& local) {
    if (local.wYear < 1970 || local.wYear > 2038) return MAXDWORD;
    std::tm date{};
    date.tm_year = local.wYear - 1900;
    date.tm_mon = local.wMonth - 1;
    date.tm_mday = local.wDay;
    date.tm_hour = local.wHour;
    date.tm_min = local.wMinute;
    date.tm_sec = local.wSecond;
    date.tm_isdst = -1;
    return static_cast<DWORD>(_mktime32(&date));
}

// 00499A31: the request consumes only the low size word and the last-write time.
bool read_http_resume_file(const char* path, DWORD& length, DWORD& modified) {
    if (!std::strpbrk(path, "?*") && !(path[0] && path[1] == ':' && !path[2])) {
        WIN32_FIND_DATAA data;
        if (const HANDLE find = FindFirstFileA(path, &data); find != INVALID_HANDLE_VALUE) {
            UpdaterCleanup close{[&] { FindClose(find); }};
            const auto convert = [](const FILETIME& timestamp, SYSTEMTIME& calendar) {
                FILETIME local;
                return FileTimeToLocalFileTime(&timestamp, &local) && FileTimeToSystemTime(&local, &calendar);
            };
            const auto present = [](const FILETIME& time) { return time.dwLowDateTime || time.dwHighDateTime; };
            SYSTEMTIME write, ignored;
            if (!convert(data.ftLastWriteTime, write) ||
                (present(data.ftLastAccessTime) && !convert(data.ftLastAccessTime, ignored)) ||
                (present(data.ftCreationTime) && !convert(data.ftCreationTime, ignored))) {
                map_io_error_0049042e(GetLastError());
                return false;
            }
            modified = http_file_seconds(write);
            length = data.nFileSizeLow;
            return true;
        }
        if (std::strpbrk(path, "./\\")) {
            char full[MAX_PATH];
            const DWORD size = GetFullPathNameA(path, MAX_PATH, full, nullptr);
            if (size && size < MAX_PATH && is_http_stat_root(full, size) && GetDriveTypeA(full) > DRIVE_NO_ROOT_DIR) {
                length = 0;
                modified = http_file_seconds(SYSTEMTIME{1980, 1, 0, 1, 0, 0, 0, 0});
                return true;
            }
        }
    }
    set_io_errors(2, 2);
    return false;
}

ResourceByteBuffer* build_http_request_00480130(HTTPGetOp& http) {
    constexpr std::string_view weekdays[]{"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    char dateHeader[sizeof("If-Range: Sun, 00 Jan 0000 00:00:00 GMT\r\nRange: bytes=-2147483648-\r\n")];
    std::size_t rangeSize = 0;
    if (http.filename.length && read_http_resume_file(http.filename.bytes, http.savedLength, http.savedModified)) {
        const auto stamp = static_cast<LONG>(http.savedModified);
        if (stamp >= 0) {
            const auto ticks = (11644473600ull + static_cast<DWORD>(stamp)) * 10000000ull;
            const FILETIME utc{static_cast<DWORD>(ticks), static_cast<DWORD>(ticks >> 32)};
            SYSTEMTIME date;
            if (FileTimeToSystemTime(&utc, &date)) {
                rangeSize = std::snprintf(dateHeader, sizeof(dateHeader),
                    "If-Range: %.3s, %02d %.3s %04d %02d:%02d:%02d GMT\r\nRange: bytes=%d-\r\n",
                    weekdays[date.wDayOfWeek].data(), date.wDay, http_months[date.wMonth - 1].data(),
                    date.wYear, date.wHour, date.wMinute, date.wSecond, static_cast<int>(http.savedLength));
            }
        }
    }
    const auto host = http_string_view(http.host);
    const auto path = http_string_view(http.path);
    const std::string_view spans[]{"GET ", http.proxy.length ? "http://" : "",
        http.proxy.length ? host : std::string_view{}, path, " HTTP/1.1\r\nHost: ", host,
        "\r\nConnection: close\r\n", {dateHeader, rangeSize}, "\r\n"};
    DWORD size = 0;
    for (const auto part : spans) {
        if (part.size() > max_string_length - size) throw_string_length_0048c05b();
        size += static_cast<DWORD>(part.size());
    }
    auto* const data = static_cast<BYTE*>(cpp_allocate_0048c65e(size));
    UpdaterCleanup bytes{[&] { crt_free_0048f17d(data); }};
    auto* next = data;
    for (const auto part : spans) {
        if (part.empty()) continue;
        std::memcpy(next, part.data(), part.size());
        next += part.size();
    }
    auto* const storage = cpp_allocate_0048c65e(sizeof(ResourceByteBuffer));
    if (!storage) return nullptr;
    bytes.dismiss();
    return ::new (storage) ResourceByteBuffer{resource_byte_buffer_vtable_004a9330, 0, data, size};
}

void queue_http_child(HTTPGetOp& http, Ref child, DWORD index) {
    queue_transport_socket_child_0044fca0(*http.socket,
        track_transport_child_0043d6a0(http_ref(http), nullptr, child, index), INFINITE);
}

bool connect_http_0047ff80(HTTPGetOp& http) {
    TransportSocketAddress endpoint{};
    UpdaterCleanup releaseHost{[&] { release_string(endpoint.host); }};
    resolve_native_socket_endpoint_0044f320(endpoint, http.proxy.length ? http.proxy : http.host, 80);
    if (http.async.mode == 1) {
        queue_http_child(http, make_transport_connect_child(nullptr, endpoint), 1);
        return false;
    }
    const ScopedText child{retain(make_transport_connect_child(http.socket, endpoint))};
    return check_http_status(http,
        run_update_transport_operation_0043cb30(child.object, 2, socket_child_timeout_0043cc70(http.async)));
}

void queue_http_line_00480da0(HTTPGetOp& http, DWORD index) {
    queue_http_child(http, make_transport_line_child(nullptr), index);
}

bool send_http_request_00480130(HTTPGetOp& http) {
    auto* const request = retain(build_http_request_00480130(http));
    UpdaterCleanup packet{[&] { release(request); }};
    if (http.async.mode == 1) {
        queue_http_child(http, make_transport_send_child(nullptr, request), 0);
        queue_http_line_00480da0(http, 2);
        return false;
    }
    const ScopedText child{retain(make_transport_send_child(http.socket, request))};
    // In blocking mode the native request path does not publish the send status.
    run_update_transport_operation_0043cb30(child.object, 2, socket_child_timeout_0043cc70(http.async));
    return true;
}

const char* http_line_bytes(const ResourceByteBuffer* line) {
    return line ? reinterpret_cast<const char*>(line->bytes) : nullptr;
}

DWORD receive_http_line(HTTPGetOp& http, ResourceByteBuffer*& output) {
    const ScopedText child{retain(make_transport_line_child(http.socket))};
    const auto status = run_update_transport_operation_0043cb30(child.object, 2, socket_child_timeout_0043cc70(http.async));
    if (!status) assign_reference(output, field<SocketLineChild, 0>(child.object).result);
    return status;
}

void receive_http_body_00480e70(HTTPGetOp& http) {
    const ScopedText child{retain(make_transport_receive_bytes_child(http.socket, http.contentLength))};
    auto& receive = field<SocketBytesChild, 0>(child.object);
    if (http.progress) set_transport_receive_progress_00450330(child.object, http.progress, http.progressInterval);
    if (http.filename.length) {
        const bool append = http.httpStatus == 206;
        const DWORD difference = http.savedModified - http.modified;
        const DWORD magnitude = static_cast<LONG>(difference) < 0 ? 0u - difference : difference;
        if (!append && http.savedLength == http.contentLength && static_cast<LONG>(magnitude) < 2) {
            set_transport_operation_status_0043c880(http_ref(http), nullptr, 0);
            http.display = 0;
            return;
        }
        assign_string_00404580(receive.destination, http.filename, 0, MAXDWORD);
        receive.append = append;
        receive.modificationTime = http.modified;
    }
    if (http.async.mode == 1) {
        track_transport_child_0043d6a0(http_ref(http), nullptr, child.object, 4);
        run_update_transport_operation_0043cb30(child.object, 1, INFINITE);
        return;
    }
    const auto status = run_update_transport_operation_0043cb30(child.object, 2, socket_child_timeout_0043cc70(http.async));
    if (!status && !http.filename.length) assign_reference(http.result, receive.result);
    set_transport_operation_status_0043c880(http_ref(http), nullptr, receive.op.async.status);
}

void copy_http_redirect_result_00481380(HTTPGetOp& http, const HTTPGetOp& child) {
    http.modified = child.modified;
    assign_string_00404580(http.contentType, child.contentType, 0, MAXDWORD);
    http.contentLength = child.contentLength;
    assign_reference(http.result, child.result);
    http.httpStatus = child.httpStatus;
    http.display = child.display;
    http.redirectCount = child.redirectCount;
    set_transport_operation_status_0043c880(http_ref(http), nullptr, child.async.status);
}

void follow_http_redirect_004814f0(HTTPGetOp& http) {
    clear_tracked_transport_owner_0043d520(&http.tracker);
    if (http.socket) {
        reset_native_socket_0044e270(*http.socket);
        assign_reference(http.socket, static_cast<TransportNativeSocket*>(nullptr));
    }
    if (http.redirectCount > 5) {
        set_transport_operation_status_0043c880(http_ref(http), nullptr, 0x186fe);
        return;
    }
    auto* const storage = cpp_allocate_0048c65e(sizeof(HTTPGetOp));
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    auto& child = *construct_http_get_op_0047ef30(storage, nullptr, http.redirectHost, http.redirectPath);
    const ScopedText retained{retain(http_ref(child))};
    allocation.dismiss();
    assign_string_00404580(child.filename, http.filename, 0, MAXDWORD);
    child.redirectCount = http.redirectCount + 1;
    if (http.progress) {
        assign_reference(child.progress, http.progress);
        child.progressInterval = http.progressInterval;
    }
    if (http.async.mode == 1) {
        track_transport_child_0043d6a0(http_ref(http), nullptr, retained.object, 5);
        run_update_transport_operation_0043cb30(retained.object, 1, INFINITE);
    } else {
        run_update_transport_operation_0043cb30(retained.object, 2, socket_child_timeout_0043cc70(http.async));
        copy_http_redirect_result_00481380(http, child);
    }
}

void finish_http_headers_00481680(HTTPGetOp& http) {
    if (http.httpStatus == 301 || http.httpStatus == 302) follow_http_redirect_004814f0(http);
    else receive_http_body_00480e70(http);
}

BYTE __fastcall complete_http_child_004810c0(Ref parent, void*, Ref child, DWORD index) {
    auto& http = field<HTTPGetOp, 0>(parent);
    const auto& completed = field<SocketAsyncPrefix, 0>(child);
    if (completed.killed) {
        kill_transport_operation_0043c840(parent, nullptr, 1);
        return 1;
    }
    if (!check_http_status(http, completed.status)) return 1;
    switch (index) {
    case 1: send_http_request_00480130(http); break;
    case 2:
    case 3: {
        auto* const received = retain(field<SocketLineChild, 0>(child).result);
        UpdaterCleanup packet{[&] { release(received); }};
        if (index == 2) {
            if (read_http_status_0047f770(http, http_line_bytes(received))) queue_http_line_00480da0(http, 3);
        } else if (received && received->size == 1) {
            finish_http_headers_00481680(http);
        } else if (read_http_header_0047f990(http, http_line_bytes(received))) {
            queue_http_line_00480da0(http, 3);
        }
        break;
    }
    case 4:
        if (!http.filename.length) assign_reference(http.result, field<SocketBytesChild, 0>(child).result);
        set_transport_operation_status_0043c880(parent, nullptr, completed.status);
        break;
    case 5: copy_http_redirect_result_00481380(http, field<HTTPGetOp, 0>(child)); break;
    default: return 0;
    }
    return 1;
}

void __fastcall start_http_get_004816a0(HTTPGetOp* http) {
    if (startup_text_004c9188.length) assign_string_00404580(http->proxy, startup_text_004c9188, 0, MAXDWORD);
    http->modified = 0;
    erase_counted_string(http->contentType, 0, http->contentType.length);
    http->contentLength = 0;
    assign_reference(http->result, static_cast<ResourceByteBuffer*>(nullptr));
    http->httpStatus = 0;
    http->savedModified = 0;
    http->redirectCount = 0;
    http->display = 1;
    auto* const storage = cpp_allocate_0048c65e(0x9c);
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    auto* const socket = storage ? construct_http_socket(storage, 0) : nullptr;
    allocation.dismiss();
    assign_reference(http->socket, socket);
    release_string(http->redirectHost);
    release_string(http->redirectPath);
    if (!connect_http_0047ff80(*http) || !send_http_request_00480130(*http)) return;

    ResourceByteBuffer* received = nullptr;
    UpdaterCleanup packet{[&] { release(received); }};
    const auto read = [&] { return check_http_status(*http, receive_http_line(*http, received)); };
    if (!read() || !read_http_status_0047f770(*http, http_line_bytes(received))) return;
    while (read()) {
        if (received && received->size == 1) {
            finish_http_headers_00481680(*http);
            return;
        }
        if (!read_http_header_0047f990(*http, http_line_bytes(received))) return;
    }
}

void __fastcall complete_http_get_00481940(HTTPGetOp* http) {
    clear_tracked_transport_owner_0043d520(&http->tracker);
    if (!http->socket) return;
    close_native_socket_0044e1f0(*http->socket);
    assign_reference(http->socket, static_cast<TransportNativeSocket*>(nullptr));
}

NativeMethod const http_get_vtable_004a9f40[]{
    reinterpret_cast<NativeMethod>(delete_http_get_0047f0e0),
    reinterpret_cast<NativeMethod>(start_http_get_004816a0),
    reinterpret_cast<NativeMethod>(complete_http_get_00481940),
    reinterpret_cast<NativeMethod>(complete_http_child_004810c0),
};

HTTPGetOp& init_http_get(void* storage, BYTE marker, BYTE hostMarker, BYTE pathMarker) {
    auto& http = *::new (storage) HTTPGetOp;
    initialize_socket_async_prefix(http.async);
    UpdaterCleanup lifetime{[&] { destroy_socket_async_prefix(http.async); }};
    construct_tracked_transport_owner_0047bdb0(&http.tracker);
    lifetime.dismiss();
    http.async.methods = http_get_vtable_004a9f40;
    http.socket = nullptr;
    // The native constructor leaves this word untouched until stat succeeds.
    // Use an unknown length rather than read an indeterminate C++ value.
    http.savedLength = MAXDWORD;
    http.host = {hostMarker, nullptr, 0, 0};
    http.path = {pathMarker, nullptr, 0, 0};
    http.filename = http.proxy = http.redirectHost = http.redirectPath = http.contentType = {marker, nullptr, 0, 0};
    http.result = nullptr;
    http.progress = nullptr;
    http.redirectCount = 0;
    return http;
}

void prepare_http_proxy() {
    const auto& directory = transport_version_path_00438ea0();
    if (directory.length) {
        ScopedCountedString path{[&](CountedString& value) { value = {directory.allocator, nullptr, 0, 0}; }};
        const auto filenameLength = proxy_file_name_004c91a8.length;
        if (filenameLength > max_string_length - directory.length) throw_string_length_0048c05b();
        const auto length = directory.length + filenameLength;
        if (reserve_counted_string(path.value, length)) {
            std::memcpy(path.value.bytes, directory.bytes, directory.length);
            if (filenameLength) std::memcpy(path.value.bytes + directory.length, proxy_file_name_004c91a8.bytes, filenameLength);
            path.value.length = length;
            path.value.bytes[length] = '\0';
        }
        assign_string_00404580(proxy_file_name_004c91a8, path.value, 0, MAXDWORD);
    }
    read_proxy_file_0047ec00(false);
}

} // namespace

HTTPGetOp* __fastcall construct_http_get_op_0047ef30(void* storage, void*, const CountedString& host, const CountedString& path) {
    const auto marker = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&host));
    auto& http = init_http_get(storage, marker, host.allocator, path.allocator);
    UpdaterCleanup lifetime{[&] { destroy_http_get_0047f100(http); }};
    assign_string_00404580(http.host, host, 0, MAXDWORD);
    assign_string_00404580(http.path, path, 0, MAXDWORD);
    prepare_http_proxy();
    lifetime.dismiss();
    return &http;
}

HTTPGetOp* __fastcall construct_http_get_op_0047f2c0(void* storage, void*, const CountedString& url) {
    const auto marker = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&url));
    auto& http = init_http_get(storage, marker, marker, marker);
    UpdaterCleanup lifetime{[&] { destroy_http_get_0047f100(http); }};
    prepare_http_proxy();
    auto address = http_string_view(url);
    if (const auto scheme = address.find("://"); scheme != address.npos) address.remove_prefix(scheme + 3);
    const auto slash = address.find('/');
    assign_http_text(http.host, address.substr(0, slash));
    if (slash == address.npos) assign_http_text(http.path, "/");
    else assign_http_text(http.path, address.substr(slash));
    lifetime.dismiss();
    return &http;
}
