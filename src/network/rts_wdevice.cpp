#include "rts_pdevice.h"
#include "../physics/rts_directory_find.h"
#include <windows.h>
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::network {
using nr::physics::RtsFindHandle;

// rts.dll 10014C00, 14 bytes. Reuse the actual WHandle constructor and sentinel rules.
RtsDeviceHandle* RtsDeviceHandle::construct_10014c00() {
    reinterpret_cast<RtsFindHandle*>(this)->construct_handle_10014de0(reinterpret_cast<void*>(UINT32_MAX));
    return this;
}

// rts.dll 10014C10..10014C52. Publish the OS result in the original flags home.
__declspec(noinline) std::uint32_t RtsDeviceHandle::open_10014c10(
    const char* filename_arg, std::uint32_t access_arg, void* security_arg, std::uint32_t flags_arg) {
    using Word = std::uint32_t;
#ifdef _WIN32
    (void)filename_arg; (void)access_arg; (void)security_arg; (void)flags_arg;
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word flags = home[3];
    const Word access = home[1];
    const Word security = home[2];
    const Word filename = home[0];
    const auto opened = ::CreateFileA(reinterpret_cast<const char*>(filename), access, 0,
        reinterpret_cast<LPSECURITY_ATTRIBUTES>(security), 3, flags, nullptr);
    home[3] = reinterpret_cast<Word>(opened);
    auto* captured = reinterpret_cast<RtsFindHandle*>(this);
    captured->assign_10014d70(reinterpret_cast<void* const*>(const_cast<Word*>(home + 3)));
    return static_cast<Word>(captured->valid_10014d90());
#else
    HANDLE opened = ::CreateFileA(filename_arg, access_arg, 0,
        reinterpret_cast<LPSECURITY_ATTRIBUTES>(security_arg), 3, flags_arg, nullptr);
    auto* captured = reinterpret_cast<RtsFindHandle*>(this);
    void* slot = opened;
    captured->assign_10014d70(&slot);
    return static_cast<Word>(captured->valid_10014d90());
#endif
}

// rts.dll 10014C60..10014C91. Capture all seven words before the late handle query.
__declspec(noinline) std::uint32_t RtsDeviceHandle::control_10014c60(
    std::uint32_t code_arg, void* input_arg, std::uint32_t input_bytes_arg,
    void* output_arg, std::uint32_t output_bytes_arg, std::uint32_t* returned_arg, void* overlapped_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    const auto selected = reinterpret_cast<RtsFindHandle*>(this)->get_10014d80();
    return static_cast<Word>(::DeviceIoControl(selected, code_arg, input_arg, input_bytes_arg,
        output_arg, output_bytes_arg, reinterpret_cast<LPDWORD>(returned_arg),
        reinterpret_cast<LPOVERLAPPED>(overlapped_arg)));
#else
    (void)code_arg; (void)input_arg; (void)input_bytes_arg;
    (void)output_arg; (void)output_bytes_arg; (void)returned_arg; (void)overlapped_arg;
    auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word overlapped = home[6];
    const Word returned = home[5];
    const Word output_bytes = home[4];
    const Word output = home[3];
    const Word input_bytes = home[2];
    const Word input = home[1];
    const Word code = home[0];
    const auto selected = reinterpret_cast<RtsFindHandle*>(this)->get_10014d80();
    return static_cast<Word>(::DeviceIoControl(selected, code, reinterpret_cast<void*>(input), input_bytes,
        reinterpret_cast<void*>(output), output_bytes, reinterpret_cast<LPDWORD>(returned),
        reinterpret_cast<LPOVERLAPPED>(overlapped)));
#endif
}

// rts.dll 10014E00, 28 bytes. Invalidate after CloseHandle, including failure.
std::uint32_t RtsDeviceHandle::close_10014e00() {
    auto* captured = reinterpret_cast<RtsFindHandle*>(this);
    const auto result = static_cast<std::uint32_t>(::CloseHandle(captured->get_10014d80()));
    captured->invalidate_10014dd0();
    return result;
}
}
#pragma runtime_checks("", restore)

