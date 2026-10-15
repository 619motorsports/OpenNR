#include "game_server_phase_service.h"
#include "task_clock_math.h"
#include "../menus/audio_root.h"
#include "../physics/track_coordinates.h"
#include "../physics/model_damage_totals.h"
#include "../network/socket_startup.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T> T volatile& field(std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(server_phase_service_00e0bef0) + offset);
}
std::uintptr_t model_address(std::int32_t model) {
    return reinterpret_cast<std::uintptr_t>(nr::physics::model_records_00acca30)
        + static_cast<std::uint32_t>(model) * 0x2214u;
}
}

// NR2003.exe 005A81B0, 89 bytes. The clear is only 148 DWORDs, not the complete service state.
void __cdecl initialize_server_phase_service_005a81b0() {
    __stosd(reinterpret_cast<unsigned long*>(server_phase_service_00e0bef0), 0, 0x94);
    auto* percentage = reinterpret_cast<volatile std::int32_t*>(server_phase_percentage_00751ac4);
    const auto value = *percentage;
    if (value < 50) *percentage = 50;
    else if (value > 99) *percentage = 99;
    using nr2003::menus::audio_percent_scale_006ea4a4;
    __asm {
        mov eax, offset server_phase_percentage_00751ac4
        fild dword ptr [eax]
        fmul dword ptr [audio_percent_scale_006ea4a4]
        mov eax, offset server_phase_service_00e0bef0
        fstp dword ptr [eax + 0x2e8]
    }
}

// NR2003.exe 005A8420, 92 bytes. The context pointer reload follows the actual validity call.
std::uint32_t __cdecl eligible_server_response_005a8420(std::int32_t model) {
    if (model < 0 || model >= 48) return 0;
    const auto base = model_address(model);
    auto* context = reinterpret_cast<std::uint8_t* volatile*>(base + 0x138Fu);
    if (!network::valid_context_005c2cf0(*context)) return 0;
    if (network::context_state_005c2d40(*context) != 2) return 0;
    return *reinterpret_cast<volatile std::uint8_t*>(base + 0x1233u) != 0 ? 1 : 0;
}

// NR2003.exe 005A8480, 151 bytes. Arithmetic starts before the native counter and record stores.
void __cdecl record_server_response_005a8480(std::int32_t model, std::uint32_t response) {
    using nr::physics::track_one_006e97d8;
    std::int32_t required;
    __asm {
        mov ecx, response
        mov eax, model
        mov ebx, offset server_phase_service_00e0bef0
        fld dword ptr [ebx + 0x2e8]
        fadd dword ptr [server_phase_margin_006f3fe8]
        mov esi, dword ptr [ebx + ecx * 4 + 0xc]
        lea eax, [eax + eax * 4]
        inc esi
        add eax, eax
        mov dword ptr [ebx + ecx * 4 + 0xc], esi
        mov dword ptr [ebx + eax + 0x1e], ecx
        mov byte ptr [ebx + eax + 0x1d], 0
        fimul dword ptr [ebx + 8]
        fadd dword ptr [track_one_006e97d8]
        call ftol_006c5018
        mov required, eax
    }
    const auto accepted = field<std::int32_t>(0x18);
    const auto other = field<std::int32_t>(0x14);
    const auto rejected = field<std::int32_t>(0x10);
    const auto passed = accepted >= required;
    if (!passed) {
        const auto count = field<std::uint32_t>(8);
        const auto remaining = count - static_cast<std::uint32_t>(required) + 1u;
        const auto failed = static_cast<std::uint32_t>(other) + static_cast<std::uint32_t>(rejected);
        if (static_cast<std::int32_t>(failed) < static_cast<std::int32_t>(remaining)) return;
    }
    auto* receiver = field<void*>(0);
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    using Finish = void (__fastcall*)(void*, void*, std::uint32_t, std::int32_t, std::int32_t, std::int32_t);
    const auto flag_word = (response & 0xFFFFFF00u) | static_cast<std::uint8_t>(passed);
    reinterpret_cast<Finish>(static_cast<void* volatile*>(table)[3])(
        receiver, nullptr, flag_word, accepted, rejected, other);
    close_server_phase_service_005a8520(0);
}

// NR2003.exe 005A8520, 40 bytes. Notifications precede the final pointer clear.
void __cdecl close_server_phase_service_005a8520(std::int32_t code) {
    if (code != 0) {
        report_server_phase_code_005a8760(0x8A2);
        report_server_phase_code_005a8760(code);
    }
    field<std::uint32_t>(0) = 0;
}

// NR2003.exe 005A8550, 104 bytes. Error stores can alias later service reads.
std::uint32_t __cdecl choose_server_response_005a8550(std::uint32_t* error, std::uint32_t response, std::int32_t model) {
    auto* output = static_cast<volatile std::uint32_t*>(error);
    if (field<void*>(0) == nullptr) { *output = 0x899; return 0; }
    *output = 0x89D;
    const auto offset = static_cast<std::uint32_t>(model) * 10u;
    if (field<std::uint8_t>(0x1C + offset) == 0) return 0;
    *output = 0x89E;
    if (field<std::uint32_t>(0x1E + offset) != 0) return 0;
    if (response == 0) { *output = 0x89F; return 0; }
    record_server_response_005a8480(model, response);
    return 1;
}

}
