namespace WONAPI {

// ThrowInfo 004B4F10 names a sibling of FileReaderException.
class FileWriterException : public ::exception {
public:
    explicit FileWriterException(const CountedString& source)
        : detail_{source.allocator, nullptr, 0, 0} {
        copy_exception_detail(detail_, source);
    }

    FileWriterException(const FileWriterException& source)
        : exception(source), detail_{source.detail_.allocator, nullptr, 0, 0} {
        copy_exception_detail(detail_, source.detail_);
    }

    ~FileWriterException() noexcept override { release_string(detail_); }

private:
    CountedString detail_;
};
static_assert(sizeof(FileWriterException) == 0x1c);

} // namespace WONAPI

namespace nr2003::runtime::sierraup {
namespace {

[[noreturn]] void throw_wrs_write_error(const char* text, DWORD argument) {
    const ScopedCountedString message([&](CountedString& value) {
        value = {static_cast<BYTE>(argument), nullptr, 0, 0};
        fill_counted_text(value, text);
    });
    throw WONAPI::FileWriterException(message.value);
}

// 0048E755/0048E784, specialized for the one-byte elements used by 0043EDD0.
DWORD write_wrs_bytes(CrtStream& stream, const void* data, DWORD size) {
    if (!size) return 0;
    const auto index = stream_lock_index(&stream);
    lock_stream(index, &stream);
    const UpdaterCleanup unlock{[&] { unlock_stream(index, &stream); }};
    auto* next = static_cast<const char*>(data);
    DWORD remaining = size;
    auto block = static_cast<DWORD>(stream.flags & streamAnyBuffer ? stream.size : defaultStreamBufferSize);
    while (remaining) {
        DWORD written;
        if ((stream.flags & streamLargeBuffer) && stream.count != 0) {
            const auto available = static_cast<DWORD>(stream.count);
            written = remaining < available ? remaining : available;
            std::memmove(stream.cursor, next, written);
            stream.cursor += written;
            stream.count -= static_cast<int>(written);
        } else if (remaining >= block) {
            if ((stream.flags & streamLargeBuffer) && flush_stream_buffer_0049178c(stream) != 0) break;
            const auto requested = block ? remaining - remaining % block : remaining;
            const auto result = write_descriptor_00494eb0(static_cast<unsigned>(stream.descriptor), next, requested);
            if (result == -1 || static_cast<DWORD>(result) < requested) {
                stream.flags |= streamError;
                if (result != -1) remaining -= static_cast<DWORD>(result);
                break;
            }
            written = static_cast<DWORD>(result);
        } else {
            if (fill_output_byte_00491971(stream, *next) == -1) break;
            written = 1;
            block = stream.size < 1 ? 1u : static_cast<DWORD>(stream.size);
        }
        remaining -= written;
        next += written;
    }
    return size - remaining;
}

// 0043E930/0043E940: exactly one owned file row. The save layer opens it.
struct WrsOutputStream {
    CrtStream* file = nullptr;

    WrsOutputStream() = default;
    explicit WrsOutputStream(CrtStream* ownedFile) : file(ownedFile) {}
    WrsOutputStream(const WrsOutputStream&) = delete;
    WrsOutputStream& operator=(const WrsOutputStream&) = delete;
    ~WrsOutputStream() { close_0043eb20(); }

    void close_0043eb20() {
        if (file) {
            close_stream_0048d885(file);
            file = nullptr;
        }
    }

    DWORD tell_0043eb40() const {
        return file ? static_cast<DWORD>(tell_stream_0048e519(file)) : 0;
    }

    void seek_0043eb60(DWORD offset) {
        if (file && seek_stream_0048e69c(file, static_cast<LONG>(offset), FILE_BEGIN) != 0) {
            throw_wrs_write_error("Attempt to setpos past end of file.", offset);
        }
    }

    void write_0043edd0(const void* bytes, DWORD size) {
        if (!file) throw_wrs_write_error("NULL File.", size);
        if (write_wrs_bytes(*file, bytes, size) != size) {
            throw_wrs_write_error("fwrite failed (disk full)", size);
        }
    }

    void write_word_0043ef70(WORD value) { write_0043edd0(&value, sizeof(value)); }
    void write_dword_0043ef80(DWORD value) { write_0043edd0(&value, sizeof(value)); }
};
static_assert(sizeof(WrsOutputStream) == 4);
// This TU targets x86 Windows: WORD and DWORD object representations are little-endian.

void copy_wrs_payload_004293a0(WrsOutputStream& output, ReaderStream& reader, const WONAPI::ResourceEntry& entry) {
    BYTE buffer[0x8000];
    reader.seek_0043e1c0(entry.dataOffset);
    for (LONG remaining = static_cast<LONG>(entry.dataSize); remaining > 0;) {
        const DWORD count = remaining > 0x8000 ? 0x8000u : static_cast<DWORD>(remaining);
        reader.read_0043e370(buffer, count);
        output.write_0043edd0(buffer, count);
        remaining -= static_cast<LONG>(count);
    }
}

void write_owned_wrs_payload_00429440(WrsOutputStream& output, const WONAPI::ResourceEntry& entry) {
    if (entry.field20) {
        output.write_0043edd0(field<const void*, 8>(entry.field20), field<DWORD, 0xc>(entry.field20));
        return;
    }

    const ScopedCountedString path([&](CountedString& value) { copy_text_bytes_0041c0d0(entry.text, &value); });
    if (!path.value.length) return;
    auto* file = open_stream_0048dac3(path.value.bytes, "rb");
    if (!file) return;
    const UpdaterCleanup close{[&] { close_stream_0048d885(file); }};
    BYTE buffer[0x8000];
    while (!(file->flags & streamEof)) {
        const auto count = read_stream_0048db04(buffer, 1, sizeof(buffer), file);
        if (!count) break;
        output.write_0043edd0(buffer, static_cast<DWORD>(count));
    }
}

void write_wrs_name_004295d0(WrsOutputStream& output, Ref name) {
    const ScopedCountedString narrow([&](CountedString& value) { copy_text_bytes_0041c0d0(name, &value); });
    output.write_word_0043ef70(static_cast<WORD>(narrow.value.length));
    output.write_0043edd0(narrow.value.bytes ? narrow.value.bytes : "", narrow.value.length);
}

void write_wrs_text_004296d0(WrsOutputStream& output, Ref text) {
    const auto& wide = *reinterpret_cast<const WideText*>(text);
    output.write_word_0043ef70(wide.length);
    for (unsigned i = 0; i < wide.length; ++i) {
        output.write_word_0043ef70(static_cast<WORD>(wide.units[i]));
    }
}

template <class Visit>
void visit_wrs_entries(const IdIndexTree& byId, Visit visit) {
    auto* const end = byId.header;
    for (auto* node = end->left; node != end;) {
        if (node->entry->field2c != 2) visit(*node->entry);
        if (!node->right->nil) {
            node = node->right;
            while (!node->left->nil) node = node->left;
        } else {
            auto* parent = node->parent;
            while (parent != end && node == parent->right) {
                node = parent;
                parent = parent->parent;
            }
            node = parent;
        }
    }
}

void write_wrs_index_00429800(WrsOutputStream& output, const IdIndexTree& byId, DWORD count) {
    const auto start = output.tell_0043eb40();
    output.seek_0043eb60(7);
    output.write_dword_0043ef80(start);
    output.seek_0043eb60(start);
    output.write_dword_0043ef80(count);
    visit_wrs_entries(byId, [&](const WONAPI::ResourceEntry& entry) {
        output.write_dword_0043ef80(entry.id);
        output.write_word_0043ef70(static_cast<WORD>(entry.type));
        output.write_dword_0043ef80(entry.dataOffset);
        write_wrs_name_004295d0(output, entry.name);
        write_wrs_text_004296d0(output, entry.text);
    });
}

[[maybe_unused]] void write_wrs_00429720(WrsOutputStream& output, ReaderStream& reader, const IdIndexTree& byId) {
    output.write_0043edd0("WRS", 3);
    output.write_dword_0043ef80(1);
    output.write_dword_0043ef80(0);
    DWORD count = 0;
    visit_wrs_entries(byId, [&](WONAPI::ResourceEntry& entry) {
        ++count;
        const auto offset = output.tell_0043eb40();
        if (!entry.field2c) {
            copy_wrs_payload_004293a0(output, reader, entry);
        } else if (entry.type != 0xffffffffu && entry.type != 1 && entry.type != 3) {
            write_owned_wrs_payload_00429440(output, entry);
        }
        entry.dataOffset = offset;
    });
    write_wrs_index_00429800(output, byId, count);
}

} // namespace
} // namespace nr2003::runtime::sierraup
