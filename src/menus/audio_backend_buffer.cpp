#include "audio_backend_dispatch.h"

namespace nr2003::menus {

void* __fastcall create_backend_two_buffer_004f3db0(AudioBackend*, void*, std::uint32_t arg0,
    std::uint32_t arg1, std::uint32_t arg2, std::uint32_t arg3, std::uint32_t arg4, std::uint32_t arg5) {
    auto* storage = allocate_backend_two_buffer_004f42b0(0x4F);
    if (!storage) return nullptr;
    auto* buffer = initialize_backend_two_buffer_004f4270(storage, nullptr,
        backend_two_sound_00acc9a8, arg0, arg1, arg2, arg3, arg4, arg5);
    if (!buffer) return nullptr;
    const auto native_buffer = *reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<std::uint8_t*>(buffer) + 0x27);
    if (native_buffer) return buffer;
    using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
    auto** table = *static_cast<void***>(buffer);
    reinterpret_cast<Destroy>(table[0])(buffer, nullptr, 1);
    return nullptr;
}

}
