#include "rts_pdevice.h"
#include "../physics/rts_directory_find.h"
#include "../physics/rts_profile.h"
#include <windows.h>
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::network {
using nr::physics::RtsFindHandle;
using nr::physics::rts_memory_allocate_1000c530;
using nr::physics::rts_memory_free_1000c5b0;

// rts.dll 1000CF60..1000CF93. The private allocation word initially holds the receiver.
__declspec(noinline) RtsPDevice* RtsPDevice::construct_1000cf60() {
    void* allocated = this;
    RtsDeviceHandle* selected = nullptr;
    const auto status = rts_memory_allocate_1000c530(&allocated, sizeof(RtsDeviceHandle));
    if (status != 0 && allocated != nullptr) {
        selected = static_cast<RtsDeviceHandle*>(allocated)->construct_10014c00();
    }
    *reinterpret_cast<RtsDeviceHandle* volatile*>(this) = selected;
    return this;
}

// rts.dll 1000CFA0..1000CFB8. Release the captured implementation without clearing the field.
__declspec(noinline) void RtsPDevice::destroy_1000cfa0() {
    const auto selected = *reinterpret_cast<RtsDeviceHandle* const volatile*>(this);
    if (selected != nullptr) {
        reinterpret_cast<RtsFindHandle*>(selected)->destroy_access_10014d60();
        rts_memory_free_1000c5b0(selected);
    }
}

// rts.dll 1000CFC0..1000CFCC. Normalize only AL, retaining all upper result bits.
__declspec(noinline) std::uint32_t RtsPDevice::close_1000cfc0() {
    const auto selected = *reinterpret_cast<RtsDeviceHandle* const volatile*>(this);
    const auto result = selected->close_10014e00();
    return (result & 0xffffff00u) | static_cast<std::uint32_t>(result != 0);
}

// rts.dll 1000CFD0..1000D02D. Each path retains the last call's upper EAX bits.
__declspec(noinline) std::uint32_t RtsPDevice::open_1000cfd0(const char* name_arg) {
    using Word = std::uint32_t;
    char filename[264];
#ifndef _WIN32
    auto* destination = reinterpret_cast<volatile std::uint8_t*>(filename);
    const auto* source = reinterpret_cast<const std::uint8_t*>(name_arg);
    std::uint8_t character;
    do {
        character = *source++;
        *destination++ = character;
    } while (character != 0);
#else
    (void)name_arg;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word source = home[0];
    auto* destination = reinterpret_cast<volatile std::uint8_t*>(filename);
    std::uint8_t character;
    do {
        character = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *destination = character;
        ++source;
        ++destination;
    } while (character != 0);
#endif
    const auto selected = *reinterpret_cast<RtsDeviceHandle* const volatile*>(this);
    const Word opened = selected->open_10014c10(filename, 0xc0000000u, nullptr, 0x04000080u);
    Word last = opened;
    if (opened == 0) {
        last = ::GetLastError();
        if (last == 50u) last = static_cast<Word>(::DeleteFileA(filename));
    }
    return (last & 0xffffff00u) | static_cast<Word>(opened != 0);
}

// rts.dll 1000D030..1000D05E. Capture the implementation between the fifth and fourth homes.
__declspec(noinline) std::uint32_t RtsPDevice::control_1000d030(
    std::uint32_t code_arg, void* input_arg, std::uint32_t input_bytes_arg,
    void* output_arg, std::uint32_t output_bytes_arg, std::uint32_t* returned_arg) {
    using Word = std::uint32_t;
    const auto selected = *reinterpret_cast<RtsDeviceHandle* const volatile*>(this);
#ifndef _WIN32
    const Word result = selected->control_10014c60(code_arg, input_arg, input_bytes_arg,
        output_arg, output_bytes_arg, returned_arg, nullptr);
    return (result & 0xffffff00u) | static_cast<Word>(result != 0);
#else
    (void)code_arg; (void)input_arg; (void)input_bytes_arg;
    (void)output_arg; (void)output_bytes_arg; (void)returned_arg;
    auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word returned = home[5];
    const Word output_bytes = home[4];
    const Word output = home[3];
    const Word input_bytes = home[2];
    const Word input = home[1];
    const Word code = home[0];
    const Word result = selected->control_10014c60(code, reinterpret_cast<void*>(input), input_bytes,
        reinterpret_cast<void*>(output), output_bytes, reinterpret_cast<Word*>(returned), nullptr);
    return (result & 0xffffff00u) | static_cast<Word>(result != 0);
#endif
}

}
#pragma runtime_checks("", restore)


