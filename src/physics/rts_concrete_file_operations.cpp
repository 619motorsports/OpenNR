#include "rts_native_stream_operations.h"

namespace nr::physics {
namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rts.dll 10006FC0, 48 bytes. Only the complete tell result minus one maps to zero.
std::uint32_t RtsRawFileOpaque::position_10006fc0() {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    const auto result = static_cast<std::uint32_t>(rts_tell_stream_1001730a(field<RtsFile*>(this, 0x108)));
    return (0u - static_cast<std::uint32_t>(result + 1u != 0)) & result;
}

// rts.dll 10007180, 73 bytes. Capture the requested count across the actual read callback.
std::uint32_t RtsRawFileOpaque::read_exact_10007180(void* output, std::uint32_t bytes) {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    auto* file = field<RtsFile*>(this, 0x108);
    auto* buffer = *reinterpret_cast<void* volatile*>(&output);
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    return static_cast<std::uint32_t>(rts_read_stream_1001748d(buffer, 1, count, file) == count);
}

// rts.dll 100071D0, 55 bytes.
std::uint32_t RtsRawFileOpaque::seek_current_100071d0(std::uint32_t distance) {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    const auto offset = *reinterpret_cast<volatile std::uint32_t*>(&distance);
    auto* file = field<RtsFile*>(this, 0x108);
    return static_cast<std::uint32_t>(rts_seek_stream_100175a4(file, static_cast<std::int32_t>(offset), 1) == 0);
}

// rts.dll 10007210, 57 bytes. Negate the offset with native DWORD wrapping.
std::uint32_t RtsRawFileOpaque::seek_end_10007210(std::uint32_t distance) {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    const auto offset = *reinterpret_cast<volatile std::uint32_t*>(&distance);
    auto* file = field<RtsFile*>(this, 0x108);
    return static_cast<std::uint32_t>(rts_seek_stream_100175a4(file, static_cast<std::int32_t>(0u - offset), 2) == 0);
}

// rts.dll 10007250, 55 bytes.
std::uint32_t RtsRawFileOpaque::seek_start_10007250(std::uint32_t distance) {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    const auto offset = *reinterpret_cast<volatile std::uint32_t*>(&distance);
    auto* file = field<RtsFile*>(this, 0x108);
    return static_cast<std::uint32_t>(rts_seek_stream_100175a4(file, static_cast<std::int32_t>(offset), 0) == 0);
}

// rts.dll 10007290, 110 bytes. Retain every failure boundary and the captured stream pointer.
std::uint32_t RtsRawFileOpaque::size_10007290() {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    auto* file = field<RtsFile*>(this, 0x108);
    const auto initial = rts_tell_stream_1001730a(file);
    if (initial == -1) return 0;
    if (rts_seek_stream_100175a4(file, 0, 2) != 0) return 0;
    const auto end = rts_tell_stream_1001730a(file);
    if (end == -1) return 0;
    if (rts_seek_stream_100175a4(file, initial, 0) != 0) return 0;
    return static_cast<std::uint32_t>(end);
}

// rts.dll 10007300, 73 bytes.
std::uint32_t RtsRawFileOpaque::write_exact_10007300(const void* input, std::uint32_t bytes) {
    const auto kind = field<std::uint32_t>(this, 0x10c);
    if (kind != 0 && kind != 1 && kind != 2) return 0;
    auto* file = field<RtsFile*>(this, 0x108);
    const auto* buffer = *reinterpret_cast<const void* volatile*>(&input);
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    return static_cast<std::uint32_t>(rts_write_stream_1001765d(buffer, 1, count, file) == count);
}

// rts.dll 10007AA0, 4 bytes.
const char* RtsRawFileOpaque::name_10007aa0() { return reinterpret_cast<const char*>(this) + 4; }

// rts.dll 10007AB0, 39 bytes. Read the actual prefix word after the bounded copy.
void RtsRawFileOpaque::set_name_10007ab0(const char* name, std::uint32_t prefix) {
    const auto* text = *reinterpret_cast<const char* volatile*>(&name);
    rts_strncpy(reinterpret_cast<char*>(this) + 4, text, 255);
    field<std::uint32_t>(this, 0x104) = *reinterpret_cast<volatile std::uint32_t*>(&prefix);
}

// rts.dll 10007AE0, 11 bytes.
const char* RtsRawFileOpaque::suffix_10007ae0() {
    const auto prefix = field<std::uint32_t>(this, 0x104);
    return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(this) + prefix + 4u);
}

}
