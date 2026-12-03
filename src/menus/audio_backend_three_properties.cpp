#include "audio_backend_three.h"
#include "../core/task_clock_math.h"
#include <cstring>
#if defined(NR2003_SERVER_AUDIO)
#include "../core/session_model_geometry.h"
#else
#include "../physics/track_coordinates.h"
#endif

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

using menus::AudioBuffer;

extern const GUID backend_three_buffer_properties_006f9ab0 = {0x0306A6A7, 0xB224, 0x11D2,
    {0x99, 0xE5, 0, 0, 0xE8, 0xD8, 0xC7, 0x22}};
extern const GUID audio_property_iid_006fa1b0 = {0x31EFAC30, 0x515C, 0x11D0,
    {0xA9, 0xAA, 0, 0xAA, 0, 0x61, 0xBE, 0x93}};

namespace {
const GUID backend_three_listener_properties_006f9aa0 = {0x0306A6A8, 0xB224, 0x11D2,
    {0x99, 0xE5, 0, 0, 0xE8, 0xD8, 0xC7, 0x22}};
const float backend_three_gain_scale_006ec6e4 = -10000.0f;
}
#else
namespace nr2003::menus {
#endif

#if defined(NR2003_SERVER_AUDIO)
std::uint8_t __fastcall set_backend_three_gain_004f45f0(AudioBuffer* storage, void*, float gain) {
#else
std::uint8_t __fastcall set_backend_three_gain_004f4ae0(void* storage, void*, float gain) {
    using nr::physics::track_one_006e97d8;
#endif
    using nr2003::core::_ftol;
    // Both images convert the live ST0 product; only its low dword is passed to Set.
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    auto* property = buffer->property;
    HRESULT result = 0;
    if (property && buffer->flag_4e) {
#if defined(NR2003_SERVER_AUDIO)
        float one = 0.0f;
        std::memcpy(&one, &session_one_006e87d8, sizeof(one));
        std::int32_t value = static_cast<std::int32_t>(
            (static_cast<double>(one) - static_cast<double>(gain)) *
            static_cast<double>(backend_three_gain_scale_006ec6e4));
        const auto& property_set = backend_three_buffer_properties_006f9ab0;
#else
        std::int32_t value = static_cast<std::int32_t>(
            (static_cast<double>(track_one_006e97d8) - static_cast<double>(gain)) *
            static_cast<double>(backend_three_gain_scale_006ed6e4));
        const auto& property_set = backend_three_buffer_properties_006faab0;
#endif
        using Set = HRESULT (__stdcall*)(IUnknown*, const GUID&, DWORD, void*, DWORD, void*, DWORD);
        auto** table = *reinterpret_cast<void** const volatile*>(property);
        result = reinterpret_cast<Set>(table[4])(property, property_set,
            4, nullptr, 0, &value, 4);
    }
    return result >= 0;
}

#if defined(NR2003_SERVER_AUDIO)
std::uint8_t __fastcall prepare_backend_three_properties_004f4640(AudioBuffer* storage) {
    const auto& property_iid = audio_property_iid_006fa1b0;
    const auto& property_set = backend_three_listener_properties_006f9aa0;
#else
std::uint8_t __fastcall prepare_backend_three_properties_004f4b30(void* storage) {
    const auto& property_iid = audio_property_iid_006fb1b0;
    const auto& property_set = backend_three_listener_properties_006faaa0;
#endif
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    if (!native) return 0;
    IUnknown* volatile property = nullptr;
    const auto result = native->QueryInterface(property_iid,
        reinterpret_cast<void**>(const_cast<IUnknown**>(&property)));
    auto* receiver = property;
    if (receiver && result >= 0) {
        DWORD support = 0;
        using QuerySupport = HRESULT (__stdcall*)(IUnknown*, const GUID&, DWORD, DWORD*);
        using Set = HRESULT (__stdcall*)(IUnknown*, const GUID&, DWORD, void*, DWORD, void*, DWORD);
        auto** table = *reinterpret_cast<void** const volatile*>(receiver);
        reinterpret_cast<QuerySupport>(table[5])(receiver, property_set, 2, &support);
        receiver = property;
        DWORD environment = 0x12;
        table = *reinterpret_cast<void** const volatile*>(receiver);
        reinterpret_cast<Set>(table[4])(receiver, property_set,
            11, nullptr, 0, &environment, 4);
        receiver = property;
        DWORD value = 0;
        table = *reinterpret_cast<void** const volatile*>(receiver);
        reinterpret_cast<Set>(table[4])(receiver, property_set,
            2, nullptr, 0, &value, 4);
        receiver = property;
        receiver->Release();
    }
    return 1;
}

}
