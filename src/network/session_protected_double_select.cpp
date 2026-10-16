#include "session_protected_double.h"
#include "network/internet_client_fields.h"
#include "core/game_server_session_transition.h"

namespace nr2003::network {
// NR2003.exe 0051A000..0051A011.
std::uint8_t* __cdecl selected_double_controller_0051a000() {
    const auto model = core::selected_server_model_0055ab00();
    auto* record = core::server_model_interface_00562f70(model);
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(record) + 0xCu);
}

// NR2003.exe 0055A690..0055A69D. Only AX receives the table word.
std::uint32_t __cdecl selected_double_mode_0055a690() {
    const auto selector = *static_cast<volatile std::uint32_t*>(&protected_double_selector_00c067d8);
    const auto word = client_field<std::uint16_t>(protected_double_modes_00c06995, selector * 8u);
    return (selector & 0xFFFF0000u) | word;
}

// NR2003.exe 00557D60..00557D69.
std::uint32_t* __thiscall ProtectedDoubleConfiguration::field_00557d60(std::uint32_t index) {
    return reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + index * 4u);
}

// NR2003.exe 0055A6A0..0055A6A5.
std::uint32_t __cdecl selected_session_mode_index_0055a6a0() {
    return *static_cast<volatile std::uint32_t*>(&protected_double_selector_00c067d8);
}

// NR2003.exe 0055A6C0..0055A6C9.
std::uint32_t __cdecl set_selected_session_mode_index_0055a6c0(std::uint32_t index) {
    const auto saved_index = index;
    *static_cast<volatile std::uint32_t*>(&protected_double_selector_00c067d8) = saved_index;
    return saved_index;
}

// NR2003.exe 0055A700..0055A719. The two index reads remain separate.
std::uint8_t* __cdecl selected_session_mode_record_0055a700() {
    if (selected_session_mode_index_0055a6a0() == 0xFFFFFFFFu) return nullptr;
    const auto index = selected_session_mode_index_0055a6a0();
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(protected_double_modes_00c06995) + index * 8u);
}

// NR2003.exe 00567280..00567288. The native null path retains its WORD-read fault.
std::int32_t __cdecl selected_session_kind_00567280() {
    return client_field<std::int16_t>(selected_session_mode_record_0055a700(), 0);
}
}
