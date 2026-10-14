#include "platform_input.h"
#include "application.h"
#include "profile_series.h"

extern "C" __declspec(dllimport) HRESULT __stdcall DirectInputCreateA(HINSTANCE, DWORD, void**, void*);

namespace nr2003::core {

// NR2003.exe 005D1BA0, 325 bytes. Retain the original partial requests and success-flag writes.
void __cdecl platform_option_005d1ba0(std::uint8_t direct) {
    input_direct_mode_00f5e844 = direct;
    if (direct == 0) {
        file_change_directory_005cfd14(file_home_directory_005cfd1a());
        if (windows_version_005cfeb2() == 1) {
            if (!input_device_00f5d500.open_006c38de("\\\\.\\vjoy.vxd")) {
                input_initialized_00f5e845 = 1;
                return;
            }
            input_nt_driver_00f5e846 = 0;
        } else {
            if (!input_device_00f5d500.open_006c38de("\\\\.\\PAPYJOY")) {
                input_initialized_00f5e845 = 1;
                return;
            }
            input_nt_driver_00f5e846 = 1;
        }
        std::uint32_t centers[16];
        input_query_axes_005d1ff0(centers, 1);
        if (centers[0] == 0xffffffffu) {
            std::uint32_t bytes;
            if (input_nt_driver_00f5e846 != 0) {
                std::uint32_t output;
                std::uint32_t input = 0x209;
                input_device_00f5d500.ioctl_006c38d8(0x8000200c, &input, 4, &output, 4, &bytes);
            } else {
                std::uint32_t request[27];
                request[4] = 3;
                request[5] = 0x209;
                input_device_00f5d500.ioctl_006c38d8(1, request, 0x6c, request, 0x6c, &bytes);
            }
        }
    } else {
        if (DirectInputCreateA(application_instance_005f50c0(), 0x700,
                const_cast<void**>(&input_direct_interface_00f5e848), nullptr) != 0) {
            input_initialized_00f5e845 = 1;
            return;
        }
        auto* const interface = input_direct_interface_00f5e848;
        auto* const table = *static_cast<void***>(interface);
        using Enumerate = HRESULT (__stdcall*)(void*, DWORD, BOOL (__stdcall*)(const void*, void*), void*, DWORD);
        if (reinterpret_cast<Enumerate>(table[4])(interface, 4, input_enumeration_005d1cf0, nullptr, 1) == 0) {
            input_context_00f5d508.prepare_005d24a0();
            input_initialized_00f5e845 = 1;
            return;
        }
    }
    input_initialized_00f5e845 = 1;
}

// NR2003.exe 005D1FA0, 69 bytes.
void __cdecl platform_shutdown_005d1fa0() {
    if (input_direct_mode_00f5e844 == 0) input_device_00f5d500.close_006c38e4();
    else {
        input_context_00f5d508.release_005d2520();
        auto* const interface = input_direct_interface_00f5e848;
        if (interface) {
            auto* const table = *static_cast<void***>(interface);
            using Release = ULONG (__stdcall*)(void*);
            reinterpret_cast<Release>(table[2])(interface);
            input_direct_interface_00f5e848 = nullptr;
            input_initialized_00f5e845 = 0;
            return;
        }
    }
    input_initialized_00f5e845 = 0;
}

}
