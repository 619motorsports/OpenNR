#include "game_server_model_prepare.h"
#include "task_thread.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
// NR2003.exe 004F7680, 13 bytes. Copy the original FLOAT bits without a host conversion.
void __thiscall ModelPreparationWeights::set_mean_004f7680(std::uint32_t value) {
    server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0x14C) = value;
}

// NR2003.exe 004F7690, 32 bytes. Keep the native ST0 result and both RET4 exits.
__declspec(naked) void __thiscall ModelPreparationWeights::baseline_004f7690(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        test eax, eax
        jl invalid
        cmp eax, 12
        jg invalid
        fld dword ptr [ecx + eax * 4 + 0e4h]
        ret 4
    invalid:
        fld dword ptr [track_zero_006ea454]
        ret 4
    }
}

// NR2003.exe 004F76B0, 355 bytes. Retain late argument reads and the forward baseline copy.
void __thiscall ModelPreparationWeights::initialize_004f76b0(void* owner, std::uint32_t identity, const char* name, const char* description) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto owner_bits = *reinterpret_cast<void* volatile*>(&owner);
    const auto* first = *reinterpret_cast<const char* volatile*>(&name);
    server_packet_field<std::uint32_t>(model, 0) = reinterpret_cast<std::uintptr_t>(owner_bits);
    copy_n_006c4b00(reinterpret_cast<char*>(model + 0x18), first, 16);
    const auto* second = *reinterpret_cast<const char* volatile*>(&description);
    copy_n_006c4b00(reinterpret_cast<char*>(model + 4), second, 20);
    const auto id = *reinterpret_cast<volatile std::uint32_t*>(&identity);
    server_packet_field<std::uint32_t>(model, 0x28) = id;
    server_packet_field<std::uint32_t>(model, 0x2C) = id;
    for (std::uint32_t offset = 0x38, count = 15; count != 0; --count, offset += 12) {
        server_packet_field<std::uint32_t>(model, offset - 8) = 0x3F800000u;
        server_packet_field<std::uint32_t>(model, offset - 4) = 0;
        server_packet_field<std::uint32_t>(model, offset) = 0x3F800000u;
    }
    server_packet_field<std::uint32_t>(model, 0x48) = 0x3FC00000u;
    server_packet_field<std::uint32_t>(model, 0x90) = 0x3FC00000u;
    server_packet_field<std::uint32_t>(model, 0x9C) = 0x3FC00000u;
    for (std::uint32_t offset = 0; offset < 52; offset += 4)
        server_packet_field<std::uint32_t>(model, 0xE4 + offset) = server_packet_field<std::uint32_t>(model_weight_baselines_00748554, offset);
    server_packet_field<std::uint32_t>(track_target_second_0074851c, 0) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x118) = 0x3FC00000u;
    server_packet_field<std::uint32_t>(model, 0x124) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x11C) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x120) = 0x3F800000u;
    for (std::uint32_t offset = 0x128; offset <= 0x144; offset += 4)
        server_packet_field<std::uint32_t>(model, offset) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x148) = 0;
    server_packet_field<std::uint32_t>(model, 0x14C) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x150) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x154) = 0x3F800000u;
    for (std::uint32_t offset = 0x158; offset <= 0x198; offset += 4)
        server_packet_field<std::uint32_t>(model, offset) = 0;
    server_packet_field<std::uint32_t>(model, 0x19C) = 0x3F800000u;
}
}
