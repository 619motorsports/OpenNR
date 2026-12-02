#include "rts_concrete_file.h"

namespace nr::physics {
namespace {

template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void copy_mode(char* output, const char* input) {
    std::uint32_t offset = 0;
    std::uint8_t value;
    do {
        value = *reinterpret_cast<const volatile std::uint8_t*>(input + offset);
        *reinterpret_cast<volatile std::uint8_t*>(output + offset) = value;
        ++offset;
    } while (value != 0);
}

}

// rts.dll 10006E80, 318 bytes.
std::uint32_t RtsRawFileOpaque::open_10006e80(const char* filename, std::uint32_t flags, std::uint32_t create_mode) {
    const auto mode_type = field<std::uint32_t>(this, 0x10c);
    if (mode_type != 0 && mode_type != 1 && mode_type != 2) return 0;
    char mode[8];
    mode[0] = '\0';
    if (static_cast<std::uint8_t>(create_mode) != 0) {
        copy_mode(mode, rts_file_mode_1002b2dc);
    } else {
        copy_mode(mode, rts_file_mode_1002b2e0);
        if ((flags & 0x201u) == 0x201u) {
            copy_mode(mode, rts_file_mode_1002b2e4);
        } else if ((flags & 0x202u) == 0x202u) {
            copy_mode(mode, rts_file_mode_1002b2e8);
        } else if ((flags & 0x02u) == 0x02u) {
            copy_mode(mode, rts_file_mode_1002b2ec);
        } else if ((flags & 0x0au) == 0x0au) {
            copy_mode(mode, rts_file_mode_1002b2f0);
        } else if ((flags & 0x08u) == 0x08u) {
            copy_mode(mode, rts_file_mode_1002b2f4);
        }
        if ((flags & 0x4000u) == 0x4000u) {
            if (auto* binary_flag = rts_strchr(mode, 'b')) {
                *binary_flag = 't';
            }
        }
    }
    auto* stream = rts_open_stream_100172b5(filename, mode);
    field<RtsFile*>(this, 0x108) = stream;
    return stream != nullptr ? 1u : 0u;
}

// rts.dll 10007110, 107 bytes.
std::uint32_t RtsRawFileOpaque::read_10007110(std::uint32_t* output_count, void* output, std::uint32_t bytes) {
    const auto mode_type = field<std::uint32_t>(this, 0x10c);
    if (mode_type != 0 && mode_type != 1 && mode_type != 2) return 0;
    auto* stream = field<RtsFile*>(this, 0x108);
    const auto read_bytes = rts_read_stream_1001748d(output, 1, bytes, stream);
    if (read_bytes != 0) {
        *reinterpret_cast<volatile std::uint32_t*>(output_count) = read_bytes;
        return 1;
    }
    const std::uint32_t result = (field<std::uint8_t>(stream, 0x0c) & 0x20u) == 0 ? 1u : 0u;
    *reinterpret_cast<volatile std::uint32_t*>(output_count) = 0;
    return result;
}

// rts.dll 100078A0, 128 bytes.
std::uint32_t RtsRawFileOpaque::prepare_100078a0(std::uint32_t force) {
    const auto offset = field<std::uint32_t>(this, 0x111);
    const auto current_end = reinterpret_cast<std::uintptr_t>(this) + offset + 0x11d;
    const auto buffer_end = field<std::uintptr_t>(this, 0x119);
    if (buffer_end > current_end && static_cast<std::uint8_t>(force) != 1) return 1;
    auto* buffer = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(this) + 0x11d);
    std::uint32_t bytes_read = force;
    const auto status = read_10007110(&bytes_read, buffer, 0x800);
    if (status == 1) {
        field<void*>(this, 0x115) = buffer;
        field<std::uint32_t>(this, 0x111) = 0;
        field<std::uintptr_t>(this, 0x119) = reinterpret_cast<std::uintptr_t>(buffer) + bytes_read;
        field<std::uint8_t>(this, 0x921) = bytes_read == 0 ? 1 : 0;
        return status;
    }
    field<std::uint8_t>(this, 0x921) = 1;
    return status;
}

}
