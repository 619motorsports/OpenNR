#include "short_model_reset.h"

namespace nr2003::core {
std::uint8_t* __cdecl publish_server_auxiliary_004f5950() {
    auto* object = &nr::physics::model_aux_records_00b32e20[0][0];
    for (std::uint32_t remaining = 48; remaining; --remaining, object += 0x32C)
        *reinterpret_cast<const std::uint8_t* volatile*>(object) = auxiliary_server_table_006f3dec;
    return object;
}

std::uint8_t* __cdecl publish_client_auxiliary_00562e60() {
    auto* object = server_selected_auxiliary_00c087a8;
    for (std::uint32_t remaining = 48; remaining; --remaining, object += 0x32C)
        *reinterpret_cast<const std::uint8_t* volatile*>(object) = auxiliary_client_table_006f5e18;
    return object;
}

__declspec(naked) void __cdecl auxiliary_server_startup_004f5940() {
    __asm jmp publish_server_auxiliary_004f5950
}
__declspec(naked) void __cdecl auxiliary_client_startup_00562e50() {
    __asm jmp publish_client_auxiliary_00562e60
}
}
