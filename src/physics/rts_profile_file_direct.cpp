#include "rts_profile_file_operations.h"

namespace nr::physics {
namespace {

void* method(void* file, std::uint32_t offset) {
    auto* table = *reinterpret_cast<void* volatile*>(file);
    return *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(table) + offset);
}

}

// rts.dll 10005640, 32 bytes. Only the exact native result one permits the delete call.
std::uint32_t __cdecl rts_profile_close_direct_10005640(void* file) {
    using Close = std::uint32_t (__thiscall*)(void*);
    using Delete = void (__thiscall*)(void*, std::uint32_t);
    auto* input = *reinterpret_cast<void* volatile*>(&file);
    const auto result = reinterpret_cast<Close>(method(input, 4))(input);
    if (result == 1) reinterpret_cast<Delete>(method(input, 0))(input, result);
    return result;
}

// rts.dll 10005AB0, 20 bytes. The size, file, and output argument slots load in native order.
std::uint32_t __cdecl rts_profile_read_direct_10005ab0(void* file, void* output, std::uint32_t bytes) {
    using Read = std::uint32_t (__thiscall*)(void*, void*, std::uint32_t);
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    auto* input = *reinterpret_cast<void* volatile*>(&file);
    auto* buffer = *reinterpret_cast<void* volatile*>(&output);
    return reinterpret_cast<Read>(method(input, 8))(input, buffer, count);
}

// rts.dll 10005B20, 9 bytes. The actual size callback occupies virtual slot 0x24.
std::uint32_t __cdecl rts_profile_size_direct_10005b20(void* file) {
    using Size = std::uint32_t (__thiscall*)(void*);
    auto* input = *reinterpret_cast<void* volatile*>(&file);
    return reinterpret_cast<Size>(method(input, 36))(input);
}

}
