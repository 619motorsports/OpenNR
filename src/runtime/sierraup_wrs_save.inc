namespace nr2003::runtime::sierraup {
namespace {

const char* wrs_c_str(const CountedString& text) { return text.bytes ? text.bytes : ""; }

std::string_view wrs_view(const CountedString& text) { return {wrs_c_str(text), text.length}; }

CountedString wrs_counted(BYTE allocator, std::string_view first, std::string_view second = {},
                          std::string_view third = {}, std::string_view fourth = {}) {
    CountedString result{allocator, nullptr, 0, 0};
    const auto size = first.size() + second.size() + third.size() + fourth.size();
    if (!reserve_counted_string(result, size)) return result;
    auto* next = result.bytes;
    for (const auto part : {first, second, third, fourth}) {
        if (!part.empty()) {
            std::memcpy(next, part.data(), part.size());
            next += part.size();
        }
    }
    *next = '\0';
    result.length = size;
    return result;
}

// 004400C0 / 004402C0: normalize every counted backslash, without resolving the path.
template <class Use>
auto with_normalized_wrs_path(std::string_view path, BYTE allocator, Use use) {
    if (path.find('\\') == path.npos) return use(path);
    const ScopedCountedString normalized([&](CountedString& result) {
        result = wrs_counted(allocator, path);
        std::replace(result.bytes, result.bytes + result.length, '\\', '/');
    });
    return use(wrs_view(normalized.value));
}

bool wrs_path_has_any(const char* path, const char* delimiters) {
    if (!crt_multibyte_enabled_004ca23c) return std::strpbrk(path, delimiters) != nullptr;
    crt_lock_0048f5fe(0x19);
    const UpdaterCleanup unlock{[] { crt_unlock_0048f65f(0x19); }};
    for (; *path; ++path) {
        if (std::strchr(delimiters, static_cast<unsigned char>(*path))) return true;
        if (crt_multibyte_flags_004ca341[static_cast<unsigned char>(*path)] & 4) {
            if (!*++path) break;
        }
    }
    return false;
}

bool wrs_is_unc_root(std::string_view path) {
    constexpr std::string_view separators = "\\/";
    if (path.size() < 5 || path.find_first_not_of(separators, 0) < 2) return false;
    const auto serverEnd = path.find_first_of(separators, 3);
    if (serverEnd >= path.size() - 1) return false;
    const auto shareEnd = path.find_first_of(separators, serverEnd + 1);
    return shareEnd == path.npos || shareEnd == path.size() - 1;
}

struct WrsFileStat {
    DWORD size;
    bool readOnly;
};

// 00440440 / 00440900 use only CRT stat's low size and write-permission bit.
WrsFileStat stat_wrs_file(const char* path) {
    if (wrs_path_has_any(path, "?*") || (*path && path[1] == ':' && !path[2])) {
        set_io_errors(2, 2);
        return {};
    }
    WIN32_FIND_DATAA data;
    const auto file = FindFirstFileA(path, &data);
    if (file == INVALID_HANDLE_VALUE) {
        // 00499A31's absolute drive/UNC-root case is writable and has size zero.
        if (wrs_path_has_any(path, "./\\")) {
            char absolute[MAX_PATH];
            char* filePart;
            const auto length = GetFullPathNameA(path, MAX_PATH, absolute, &filePart);
            if (length && length < MAX_PATH &&
                (length == 3 || wrs_is_unc_root({absolute, length})) && GetDriveTypeA(absolute) >= 2) return {};
        }
        set_io_errors(2, 2);
        return {};
    }
    const UpdaterCleanup close{[&] { FindClose(file); }};
    const auto valid_time = [](const FILETIME& time) {
        FILETIME local;
        SYSTEMTIME calendar;
        return FileTimeToLocalFileTime(&time, &local) && FileTimeToSystemTime(&local, &calendar);
    };
    const auto valid_optional_time = [&](const FILETIME& time) {
        return !(time.dwLowDateTime | time.dwHighDateTime) || valid_time(time);
    };
    if (!valid_time(data.ftLastWriteTime) || !valid_optional_time(data.ftLastAccessTime) ||
        !valid_optional_time(data.ftCreationTime)) {
        map_io_error_0049042e(GetLastError());
        return {};
    }
    return {data.nFileSizeLow, (data.dwFileAttributes & FILE_ATTRIBUTE_READONLY) != 0};
}

// 00440410 -> 0049993A with mode 0x80: chmod the complete target, not its parent.
void make_wrs_path_writable(const char* path) {
    const auto attributes = GetFileAttributesA(path);
    if (attributes != INVALID_FILE_ATTRIBUTES && SetFileAttributesA(path, attributes & ~FILE_ATTRIBUTE_READONLY)) return;
    map_io_error_0049042e(GetLastError());
}

// 004403C0(true). Both callers ignore the result and proceed even if deletion fails.
void remove_prepared_wrs_path(const CountedString& path) {
    with_normalized_wrs_path(wrs_view(path), path.allocator, [](std::string_view normalized) {
        if (stat_wrs_file(normalized.data()).readOnly) make_wrs_path_writable(normalized.data());
        if (!DeleteFileA(normalized.data())) {
            const auto error = GetLastError();
            if (error) map_io_error_0049042e(error);
        }
    });
}

// Shared open/retry sequence in 0043E950 and 004298C0. Retry the original spelling.
CrtStream* open_wrs_with_writable_retry(const char* path, const char* mode) {
    if (auto* file = open_stream_0048dac3(path, mode)) return file;
    with_normalized_wrs_path(path, static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(path)),
                             [](std::string_view normalized) { make_wrs_path_writable(normalized.data()); });
    return open_stream_0048dac3(path, mode);
}

bool open_wrs_output_0043e950(WrsOutputStream& output, const char* path) {
    output.close_0043eb20();
    if (!*path) return false;
    output.file = open_wrs_with_writable_retry(path, "wb");
    return output.file != nullptr;
}

// 00440890 excludes the separator from the directory; 004408F0 strips the last
// dot only from the final component. 0042E0A0 adds '/' even with no directory.
template <class Use>
auto with_wrs_header_names(Ref path, Use use) {
    const ScopedCountedString narrow([&](CountedString& result) { copy_text_bytes_0041c0d0(path, &result); });
    return with_normalized_wrs_path(wrs_view(narrow.value), narrow.value.allocator, [&](std::string_view normalized) {
        const auto slash = normalized.rfind('/');
        const auto directory = slash == normalized.npos ? std::string_view{} : normalized.substr(0, slash);
        const auto filename = normalized.substr(slash + 1);
        const auto stem = filename.substr(0, filename.rfind('.'));
        return use(narrow.value.allocator, directory, stem);
    });
}

void set_wrs_error(Ref& error, const CountedString& detail) {
    const ScopedText text{retain(allocate_text([&](void* storage) {
        return construct_counted_text_0041bac0(storage, detail);
    }))};
    assign_reference(error, text.object);
}

void set_wrs_open_error(Ref& error, const CountedString& path) {
    const ScopedCountedString detail([&](CountedString& result) {
        result = wrs_counted(static_cast<BYTE>('C'), "Couldn't open file: ", wrs_view(path));
    });
    set_wrs_error(error, detail.value);
}

// The 0048DC1B calls use only literal, %s and signed %d output. The private CRT
// carries out the text-mode newline conversion and each call's write is ignored.
template <class... Parts>
void write_wrs_header_line(CrtStream& file, Parts... parts) {
    const auto index = stream_lock_index(&file);
    lock_stream(index, &file);
    const UpdaterCleanup unlock{[&] { unlock_stream(index, &file); }};
    const auto write = [&](const char* text) {
        for (; *text; ++text) {
            if (--file.count >= 0) *file.cursor++ = *text;
            else if (fill_output_byte_00491971(file, *text) == -1) return false;
        }
        return true;
    };
    static_cast<void>((write(parts) && ...));
}

void write_wrs_header_004298c0(Ref path, const IdIndexTree& byId, Ref& error) {
    with_wrs_header_names(path, [&](BYTE allocator, std::string_view directory, std::string_view stem) {
        const ScopedCountedString guard([&](CountedString& result) { result = wrs_counted(allocator, stem, "WRS"); });
        const ScopedCountedString header([&](CountedString& result) {
            result = wrs_counted(allocator, directory, "/", wrs_view(guard.value), ".h");
        });
        auto* file = open_wrs_with_writable_retry(wrs_c_str(header.value), "w");
        if (!file) {
            set_wrs_open_error(error, header.value);
            return;
        }

        const auto* symbol = wrs_c_str(guard.value);
        write_wrs_header_line(*file, "#ifndef __", symbol, "_H__\n");
        write_wrs_header_line(*file, "#define __", symbol, "_H__\n");
        write_wrs_header_line(*file, "\n\n");
        write_wrs_header_line(*file, "enum\n");
        write_wrs_header_line(*file, "{\n");
        visit_wrs_entries(byId, [&](const ResourceEntry& entry) {
            const ScopedCountedString name([&](CountedString& result) { copy_text_bytes_0041c0d0(entry.name, &result); });
            const ScopedCountedString text([&](CountedString& result) { copy_text_bytes_0041c0d0(entry.text, &result); });
            char id[12];
            std::snprintf(id, sizeof id, "%d", static_cast<int>(entry.id));
            write_wrs_header_line(*file, "\t", wrs_c_str(name.value), " = ", id, ",\n");
        });
        write_wrs_header_line(*file, "};\n");
        write_wrs_header_line(*file, "\n\n");
        write_wrs_header_line(*file, "#endif\n");
        // The native EH map owns the counted strings, not this local CRT row.
        close_stream_0048d885(file);
    });
}

IdIndexNode* wrs_lower_id(const IdIndexTree& tree, DWORD id) {
    auto* match = tree.header;
    for (auto* node = match->parent; node != tree.nil;) {
        const bool less = resource_key_less(node->key, id);
        if (!less) match = node;
        node = node->child(less);
    }
    return match;
}

// 00429E90: only a type-1 writer with +68 enabled interprets escapes. Unknown
// pairs (including a trailing backslash paired with the terminator) are dropped.
void unescape_wrs_string_00429e90(ResourceEntry& entry) {
    const auto first = find_wide_character(entry.text, L'\\');
    if (first < 0) return;
    const auto& original = *reinterpret_cast<const WideText*>(entry.text);
    const ScopedText expanded{retain(allocate_text([&](void* storage) {
        return construct_resource_text(storage, original.length);
    }))};
    auto& text = *reinterpret_cast<WideText*>(expanded.object);
    const auto begin = original.units;
    std::memcpy(text.units, begin, first * sizeof(wchar_t));
    auto* destination = text.units + first;
    for (unsigned i = static_cast<unsigned>(first); i < original.length; ++i) {
        const auto unit = begin[i];
        if (unit != L'\\') {
            *destination++ = unit;
        } else {
            switch (begin[++i]) {
            case L'\\': *destination++ = L'\\'; break;
            case L'n': *destination++ = L'\n'; break;
            case L't': *destination++ = L'\t'; break;
            }
        }
    }
    *destination = 0;
    text.length = static_cast<WORD>(destination - text.units);
    assign_reference(entry.text, expanded.object);
}

// At offset zero in 00428AA0, with native construction/destruction order.
struct WrsReaderOwner {
    ResourceCollection collection;
    WrsReaderOwner() { collection.construct_004272a0(); }
    ~WrsReaderOwner() noexcept(false) { collection.destroy_00427570(); }
};

struct ResourceCollectionWriter {
    WrsReaderOwner base;
    DWORD nextId;
    ScopedText error;
    WrsOutputStream output;
    ScopedResourceEntry conflicting;
    BYTE changed64, changed65, idChanged, added, unescapeStrings;

    ResourceCollectionWriter(); // 00428AA0
    ResourceCollectionWriter(const ResourceCollectionWriter&) = delete;
    ResourceCollectionWriter& operator=(const ResourceCollectionWriter&) = delete;
    ~ResourceCollectionWriter() noexcept(false); // 00428B40
    signed char prepare_00428bf0(const Ref* path);
    void close_00428d70();
    void save_00428da0() { save_00428db0(&path_ref()); }
    void save_00428db0(const Ref* path);
    Ref header_path_004291a0(); // returns an owned reference
    ResourceEntry* add_0042a0f0(DWORD type, const Ref* name, const Ref* text, Ref payload);
    bool set_id_0042a3f0(ResourceEntry* entry, DWORD id);

    Ref& path_ref() { return field<Ref, 0x44>(&base.collection); }
    IdIndexTree& ids() { return field<IdIndexTree, 8>(&base.collection); }
    bool header_changed_00429110() const { return changed65 || changed64 || idChanged || added; }
    bool changed_00429140() {
        if (header_changed_00429110()) return true;
        const auto* end = ids().header;
        for (auto* node = end->left; node != end; node = next_index_node(node)) {
            if (node->entry->field2c != 0) return true;
        }
        return false;
    }
};
static_assert(sizeof(ResourceCollectionWriter) == 0x6c && offsetof(ResourceCollectionWriter, base) == 0 &&
              offsetof(ResourceCollectionWriter, nextId) == 0x54 && offsetof(ResourceCollectionWriter, error) == 0x58 &&
              offsetof(ResourceCollectionWriter, output) == 0x5c && offsetof(ResourceCollectionWriter, conflicting) == 0x60 &&
              offsetof(ResourceCollectionWriter, changed64) == 0x64 && offsetof(ResourceCollectionWriter, unescapeStrings) == 0x68);

void* __fastcall delete_wrs_writer_00428b20(ResourceCollectionWriter* writer, void*, unsigned flags) {
    writer->~ResourceCollectionWriter();
    if (flags & 1u) crt_free_0048f17d(writer);
    return writer;
}

signed char __fastcall open_wrs_writer_00428d60(ResourceCollectionWriter* writer, void*, const Ref* path) {
    open_resource_file_00427880(&writer->base.collection, nullptr, path);
    return 1; // Missing or invalid input does not prevent writing to the path.
}

void __fastcall close_wrs_writer_00428d70(ResourceCollectionWriter* writer, void*) { writer->close_00428d70(); }

NativeMethod const wrs_writer_vtable_004a8f98[]{
    reinterpret_cast<NativeMethod>(delete_wrs_writer_00428b20),
    reinterpret_cast<NativeMethod>(open_wrs_writer_00428d60),
    reinterpret_cast<NativeMethod>(close_wrs_writer_00428d70),
    reinterpret_cast<NativeMethod>(read_resource_image_00428620),
    reinterpret_cast<NativeMethod>(read_resource_text_00428900),
    reinterpret_cast<NativeMethod>(read_resource_color_004289e0),
};

ResourceCollectionWriter::ResourceCollectionWriter() : error{retain(get_command_seed())}, conflicting{nullptr}, unescapeStrings(0) {
    field<NativeMethod const*, 0>(&base.collection) = wrs_writer_vtable_004a8f98;
    field<BYTE, 4>(&base.collection) = 1;
    // The initial derived close during open establishes +54 and +64..+67.
}

ResourceCollectionWriter::~ResourceCollectionWriter() noexcept(false) {
    field<NativeMethod const*, 0>(&base.collection) = wrs_writer_vtable_004a8f98;
    close_00428d70();
}

using WrsOpenMethod = signed char (__fastcall*)(ResourceCollectionWriter*, void*, const Ref*);

[[maybe_unused]] signed char ResourceCollectionWriter::prepare_00428bf0(const Ref* path) {
    const ScopedCountedString narrow([&](CountedString& result) { copy_text_bytes_0041c0d0(*path, &result); });
    remove_prepared_wrs_path(narrow.value);
    return method<WrsOpenMethod, 4>(this)(this, nullptr, path);
}

void ResourceCollectionWriter::close_00428d70() {
    close_resources_004279d0(&base.collection);
    output.close_0043eb20();
    nextId = 0;
    changed65 = changed64 = idChanged = added = 0;
}

[[maybe_unused]] Ref ResourceCollectionWriter::header_path_004291a0() {
    return with_wrs_header_names(path_ref(), [](BYTE allocator, std::string_view directory, std::string_view stem) {
        const ScopedCountedString path([&](CountedString& result) {
            result = wrs_counted(allocator, directory, "/", stem, "WRS.h");
        });
        return retain(allocate_text([&](void* storage) { return construct_counted_text_0041bac0(storage, path.value); }));
    });
}

// 0043FED0: equality is a counted, signed-byte case fold, not path identity.
bool same_wrs_path_0043fed0(const CountedString& left, const CountedString& right) {
    for (DWORD i = 0; left.bytes && right.bytes && i < left.length && i < right.length; ++i) {
        const int a = upper_narrow_0048d4fd(static_cast<signed char>(left.bytes[i]));
        const int b = upper_narrow_0048d4fd(static_cast<signed char>(right.bytes[i]));
        if (a != b) return false;
    }
    return left.length == right.length;
}

void ResourceCollectionWriter::save_00428db0(const Ref* path) {
    try {
        const ScopedCountedString previous([&](CountedString& result) { copy_text_bytes_0041c0d0(path_ref(), &result); });
        const ScopedCountedString requested([&](CountedString& result) { copy_text_bytes_0041c0d0(*path, &result); });
        assign_reference(path_ref(), *path);
        auto& reader = field<ReaderStream, 0x30>(&base.collection);
        const bool sameFile = (reader.file || reader.buffer) && same_wrs_path_0043fed0(previous.value, requested.value);
        if (sameFile && !changed_00429140()) return;
        const bool writeHeader = !sameFile || header_changed_00429110();
        const ScopedCountedString temporary([&](CountedString& result) {
            result = sameFile ? wrs_counted(requested.value.allocator, wrs_view(requested.value), ".new")
                              : CountedString{requested.value.allocator, nullptr, 0, 0};
        });
        const auto& destination = sameFile ? temporary.value : requested.value;
        if (!open_wrs_output_0043e950(output, wrs_c_str(destination))) {
            set_wrs_open_error(error.object, destination);
            return;
        }
        write_wrs_00429720(output, reader, ids());
        if (writeHeader) write_wrs_header_004298c0(path_ref(), ids(), error.object);
        method<Method, 8>(this)(this);
        if (sameFile) {
            remove_prepared_wrs_path(previous.value);
            if (!MoveFileA(wrs_c_str(destination), wrs_c_str(previous.value))) {
                const auto code = GetLastError();
                if (code) map_io_error_0049042e(code);
            }
        }
    } catch (WONAPI::FileWriterException& failure) {
        // 00429073: FileWriterException carries the counted detail at +0x0c.
        set_wrs_error(error.object, field<CountedString, 0xc>(&failure));
    }
    // 004290E4: also reached after the typed catch, not after an open failure or no-change return.
    method<Method, 8>(this)(this);
    method<WrsOpenMethod, 4>(this)(this, nullptr, &path_ref());
}

[[maybe_unused]] ResourceEntry* ResourceCollectionWriter::add_0042a0f0(DWORD type, const Ref* name, const Ref* text, Ref payload) {
    const ScopedResourceEntry newEntry{allocate_resource_entry()};
    auto* const entry = newEntry.object;
    auto& names = field<NameIndexTree, 0x1c>(&base.collection);
    const auto* inserted = insert_index_entry(names, *name, [](Ref a, Ref b) { return resource_key_less(a, b); },
        [&](NameIndexNode& node, Ref key) {
            node.key = retain(key);
            node.entry = retain(entry);
        });
    if (inserted->entry != entry) {
        assign_reference(conflicting.object, inserted->entry);
        return nullptr;
    }
    added = 1;
    entry->type = type;
    assign_reference(entry->name, *name);
    assign_reference(entry->text, *text);
    assign_reference(entry->field20, payload);

    auto& byId = ids();
    auto* node = wrs_lower_id(byId, ++nextId); // 00429DF0 skips a consecutive run of occupied IDs.
    while (node != byId.header && node->key == nextId) {
        ++nextId;
        node = next_index_node(node);
    }
    entry->id = nextId;
    assign_reference(field<ResourceIdIndex, 8>(&base.collection).slot_0042b5e0(&entry->id), entry);
    if (type == 1 && unescapeStrings) unescape_wrs_string_00429e90(*entry);

    entry->field2c = 1; // 0042A580
    assign_reference(entry->field1c, static_cast<Ref>(nullptr));
    if (type != 1) {
        const ScopedCountedString narrow([&](CountedString& result) { copy_text_bytes_0041c0d0(entry->text, &result); });
        entry->dataSize = with_normalized_wrs_path(wrs_view(narrow.value), narrow.value.allocator,
            [](std::string_view normalized) { return stat_wrs_file(normalized.data()).size; });
    }
    return entry;
}

[[maybe_unused]] bool ResourceCollectionWriter::set_id_0042a3f0(ResourceEntry* entry, DWORD id) {
    if (static_cast<LONG>(id) < 1) return false;
    auto& byId = ids();
    const auto* match = wrs_lower_id(byId, id);
    if (match != byId.header && match->key == id) return false;
    if (static_cast<LONG>(nextId) <= static_cast<LONG>(id)) ++nextId;
    const auto previous = entry->id;
    entry->id = id;
    assign_reference(field<ResourceIdIndex, 8>(&base.collection).slot_0042b5e0(&id), entry);
    for (auto* node = wrs_lower_id(byId, previous); node != byId.header && node->key == previous;) {
        auto* const erased = node;
        node = unlink_index_node(byId, erased);
        release_startup_payload(erased->key, erased->entry);
        crt_free_0048f17d(erased);
        --byId.count;
    }
    idChanged = 1;
    return true;
}

} // namespace
} // namespace nr2003::runtime::sierraup
