#include "game_server_model_updates.h"

namespace nr2003::core {
// Main .rdata 006F3E7C: 42400000, read by FCOMP at 004FAD1A.
extern const float server_model_prepare_limit_006f3e7c = 48.0f;

// NR2003.exe 004FACC0, 266 bytes.
void __cdecl prepare_session_models_004facc0() {
    auto& delay = *reinterpret_cast<volatile std::uint32_t*>(server_model_prepare_delay_00b6e94c);
    const auto remaining = delay - 1u;
    delay = remaining;
    if (static_cast<std::int32_t>(remaining) >= 0) return;
    auto** cursor = reinterpret_cast<void**>(server_model_prepare_cursor_00b6e948);
    while (nr::physics::next_enabled_model_004f5f70(cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        auto* fields = model + 0x131B;
        const auto now = static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
        const std::int32_t elapsed = now - server_packet_field<std::uint32_t>(fields, 8);
        float rounded;
        __asm {
            fild elapsed
            fstp rounded
        }
        const auto rate = network::task_rate_005f7c50();
        std::uint16_t status;
        __asm {
            fild rate
            fdivr rounded
            fcomp dword ptr [server_model_prepare_limit_006f3e7c]
            fnstsw status
        }
        if ((status & 0x4100) != 0) continue;
        model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        fields = model + 0x131B;
        const auto timestamp = network::interrupt_count_005f7cd0();
        server_packet_field<std::uint32_t>(fields, 8) = timestamp;
        model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        fields = model + 0x131B;
        server_packet_field<std::uint32_t>(fields, 0) = 0;
        server_packet_field<std::uint32_t>(fields, 4) = 0;
        model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        auto* context = server_packet_field<std::uint8_t*>(model, 0x138F);
        if (network::valid_context_005c2cf0(context)) {
            model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
            context = server_packet_field<std::uint8_t*>(model, 0x138F);
            const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
            model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
            auto& mask = server_packet_field<std::uint32_t>(model, 0x131Bu + (index >> 5) * 4u);
            mask = mask | (1u << (index & 31u));
        }
        break;
    }
    delay = network::task_rate_005f7c50();
}
}
