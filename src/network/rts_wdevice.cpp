#include "rts_pdevice.h"
#include "../physics/rts_directory_find.h"
#include <Windows.h>

#pragma runtime_checks("", off)
namespace nr2003::network {
using nr::physics::RtsFindHandle;

// rts.dll 10014C00, 14 bytes. Reuse the actual WHandle constructor and sentinel rules.
RtsDeviceHandle* RtsDeviceHandle::construct_10014c00() {
    reinterpret_cast<RtsFindHandle*>(this)->construct_handle_10014de0(reinterpret_cast<void*>(UINT32_MAX));
    return this;
}

// rts.dll 10014C10, 67 bytes. CreateFile replaces the original flags argument before assignment.
__declspec(naked) std::uint32_t RtsDeviceHandle::open_10014c10(const char*, std::uint32_t, void*, std::uint32_t) {
    __asm {
        mov eax, [esp+10h]
        mov edx, [esp+8]
        push esi
        mov esi, ecx
        mov ecx, [esp+10h]
        push 0
        push eax
        mov eax, [esp+10h]
        push 3
        push ecx
        push 0
        push edx
        push eax
        call dword ptr [CreateFileA]
        lea ecx, [esp+14h]
        mov [esp+14h], eax
        push ecx
        mov ecx, esi
        call RtsFindHandle::assign_10014d70
        mov ecx, esi
        call RtsFindHandle::valid_10014d90
        and eax, 0ffh
        pop esi
        ret 10h
    }
}

// rts.dll 10014C60, 50 bytes. Read the handle after all seven pending argument stores.
__declspec(naked) std::uint32_t RtsDeviceHandle::control_10014c60(std::uint32_t, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t*, void*) {
    __asm {
        mov eax, [esp+1ch]
        mov edx, [esp+18h]
        push eax
        mov eax, [esp+18h]
        push edx
        mov edx, [esp+18h]
        push eax
        mov eax, [esp+18h]
        push edx
        mov edx, [esp+18h]
        push eax
        mov eax, [esp+18h]
        push edx
        push eax
        call RtsFindHandle::get_10014d80
        push eax
        call dword ptr [DeviceIoControl]
        ret 1ch
    }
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

