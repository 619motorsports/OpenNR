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

// rts.dll 10006E80, 318 bytes. Retain the original flag priority, including the masked append branch.
std::uint32_t RtsRawFileOpaque::open_10006e80(const char*, std::uint32_t flags, std::uint32_t force) {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    const auto forced = *reinterpret_cast<volatile std::uint8_t*>(&force);
    char mode[8];
    mode[0] = 0;
    if (forced != 0) {
        copy_mode(mode, rts_file_mode_1002b2dc);
    } else {
        copy_mode(mode, rts_file_mode_1002b2e0);
        const auto bits = *reinterpret_cast<volatile std::uint32_t*>(&flags);
        if ((bits & 0x201u) == 0x201u) copy_mode(mode, rts_file_mode_1002b2e4);
        else if ((bits & 0x202u) == 0x202u) copy_mode(mode, rts_file_mode_1002b2e8);
        else if ((bits & 2u) == 2u) copy_mode(mode, rts_file_mode_1002b2ec);
        else if ((bits & 10u) == 10u) copy_mode(mode, rts_file_mode_1002b2f0);
        else if ((bits & 8u) == 8u) copy_mode(mode, rts_file_mode_1002b2f4);
        if ((bits & 0x4000u) == 0x4000u) {
            auto* binary = rts_strchr(mode, 'b');
            if (binary != nullptr) *reinterpret_cast<volatile char*>(binary) = 't';
        }
    }
    const char* filename;
    // The native filename load follows mode selection and the optional character callback.
    __asm {
        mov eax, dword ptr [ebp + 0x08]
        mov filename, eax
    }
    auto* stream = rts_open_stream_100172b5(filename, mode);
    const auto result = static_cast<std::uint32_t>(stream != nullptr);
    field<RtsFile*>(this, 0x108) = stream;
    return result;
}

// rts.dll 10007110, 107 bytes. Read the stream flag BYTE before the late output-slot reload.
std::uint32_t RtsRawFileOpaque::read_10007110(std::uint32_t* output_count, void* output, std::uint32_t bytes) {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    auto* stream = field<RtsFile*>(this, 0x108);
    auto* buffer = *reinterpret_cast<void* volatile*>(&output);
    const auto read = rts_read_stream_1001748d(buffer, 1, count, stream);
    if (read != 0) {
        auto* slot = *reinterpret_cast<std::uint32_t* volatile*>(&output_count);
        *reinterpret_cast<volatile std::uint32_t*>(slot) = read;
        return 1;
    }
    const auto result = static_cast<std::uint32_t>((field<std::uint8_t>(stream, 12) & 0x20u) == 0);
    auto* slot = *reinterpret_cast<std::uint32_t* volatile*>(&output_count);
    *reinterpret_cast<volatile std::uint32_t*>(slot) = 0;
    return result;
}

// rts.dll 100078A0, 128 bytes. The input argument is also the actual read-count output word.
std::uint32_t RtsRawFileOpaque::prepare_100078a0(std::uint32_t force) {
    const auto consumed = field<std::uint32_t>(this, 0x111);
    const auto end = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(this)) + consumed + 0x11du;
    const auto limit = field<std::uint32_t>(this, 0x119);
    if (limit > end && *reinterpret_cast<volatile std::uint8_t*>(&force) != 1) return 1;
    auto* buffer = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(this) + 0x11du);
    const auto result = read_10007110(&force, buffer, 0x800);
    if (result == 1) {
        const auto count = *reinterpret_cast<volatile std::uint32_t*>(&force);
        field<void*>(this, 0x115) = buffer;
        const auto next = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(this)) + count + 0x11du;
        field<std::uint32_t>(this, 0x111) = 0;
        field<std::uint32_t>(this, 0x119) = next;
        field<std::uint8_t>(this, 0x921) = static_cast<std::uint8_t>(count == 0);
    } else {
        field<std::uint8_t>(this, 0x921) = 1;
    }
    return result;
}

}
