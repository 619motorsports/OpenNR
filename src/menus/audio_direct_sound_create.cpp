#include "../platform/msvc_alias.h"
#include "audio_backend_dispatch.h"

namespace nr2003::menus {

void __cdecl initialize_audio_com_0061bb20() {
    ::CoInitialize(nullptr);
}

HRESULT __stdcall create_direct_sound_0061bb40(const GUID* device, IDirectSound** output, IUnknown* outer) {
    IUnknown* vendor = nullptr;
    if (!output) return static_cast<HRESULT>(0x80070057);
    *output = nullptr;
    initialize_audio_com_0061bb20();
    if (::CoCreateInstance(direct_sound_class_006fc530, outer, 1,
        direct_sound_iid_006fb220, reinterpret_cast<void**>(output)) >= 0) {
        HRESULT result = 2;
        if ((*output)->QueryInterface(vendor_audio_iid_006fc550, reinterpret_cast<void**>(&vendor)) >= 0) {
            struct VendorCaps { DWORD size; DWORD value_04; DWORD reserved[3]; };
            NR_ASSERT_LAYOUT_32((sizeof(VendorCaps) == 20), "");
            VendorCaps caps{20, 0, {0, 0, 0}};
            using GetCaps = HRESULT (__stdcall*)(IUnknown*, VendorCaps*);
            using SetValue = HRESULT (__stdcall*)(IUnknown*, DWORD);
            auto** table = *reinterpret_cast<void***>(vendor);
            reinterpret_cast<GetCaps>(table[10])(vendor, &caps);
            if (caps.value_04 >= 12) result = 1;
            table = *reinterpret_cast<void***>(vendor);
            reinterpret_cast<SetValue>(table[9])(vendor, 12);
        }
        if (*output && (*output)->Initialize(device) >= 0) return result;
    }
    return direct_sound_fallback_0061b830(device, output, outer);
}

}
