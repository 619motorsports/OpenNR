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
}
