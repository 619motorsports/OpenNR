#include "audio_backend_three.h"
#include "../core/task_clock_math.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

std::uint8_t __fastcall set_backend_three_gain_004f4ae0(void* storage, void*, float gain) {
    using nr2003::core::_ftol;
    using nr::physics::track_one_006e97d8;
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    auto* property = buffer->property;
    HRESULT result = 0;
    if (property && buffer->flag_4e) {
        std::int32_t value;
        __asm {
            fld dword ptr [track_one_006e97d8]
            fsub gain
            fmul dword ptr [backend_three_gain_scale_006ed6e4]
            call _ftol
            mov value, eax
        }
        using Set = HRESULT (__stdcall*)(IUnknown*, const GUID&, DWORD, void*, DWORD, void*, DWORD);
        auto** table = *reinterpret_cast<void** const volatile*>(property);
        result = reinterpret_cast<Set>(table[4])(property, backend_three_buffer_properties_006faab0,
            4, nullptr, 0, &value, 4);
    }
    return result >= 0;
}

std::uint8_t __fastcall prepare_backend_three_properties_004f4b30(void* storage) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    if (!native) return 0;
    IUnknown* volatile property = nullptr;
    const auto result = native->QueryInterface(audio_property_iid_006fb1b0,
        reinterpret_cast<void**>(const_cast<IUnknown**>(&property)));
    auto* receiver = property;
    if (receiver && result >= 0) {
        DWORD support = 0;
        using QuerySupport = HRESULT (__stdcall*)(IUnknown*, const GUID&, DWORD, DWORD*);
        using Set = HRESULT (__stdcall*)(IUnknown*, const GUID&, DWORD, void*, DWORD, void*, DWORD);
        auto** table = *reinterpret_cast<void** const volatile*>(receiver);
        reinterpret_cast<QuerySupport>(table[5])(receiver, backend_three_listener_properties_006faaa0, 2, &support);
        receiver = property;
        DWORD environment = 0x12;
        table = *reinterpret_cast<void** const volatile*>(receiver);
        reinterpret_cast<Set>(table[4])(receiver, backend_three_listener_properties_006faaa0,
            11, nullptr, 0, &environment, 4);
        receiver = property;
        DWORD value = 0;
        table = *reinterpret_cast<void** const volatile*>(receiver);
        reinterpret_cast<Set>(table[4])(receiver, backend_three_listener_properties_006faaa0,
            2, nullptr, 0, &value, 4);
        receiver = property;
        receiver->Release();
    }
    return 1;
}

}

namespace nr2003::server {

// 004F45F0 and 004F4640 use the same property IDs and values as Main.
std::uint8_t __fastcall set_backend_three_gain_004f45f0(menus::AudioBuffer* buffer, void*, float gain) {
    return menus::set_backend_three_gain_004f4ae0(buffer, nullptr, gain);
}

std::uint8_t __fastcall prepare_backend_three_properties_004f4640(menus::AudioBuffer* buffer) {
    return menus::prepare_backend_three_properties_004f4b30(buffer);
}

}
