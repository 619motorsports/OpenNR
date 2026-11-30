#include "main_model_render_selection.h"

#include <cstdint>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
bool __cdecl in_server_005f83a0();
void __cdecl begin_controller_event_00501380(std::uint16_t);
void* __cdecl reserve_controller_event_00501530(std::int32_t);
void __cdecl commit_controller_event_00501550();

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

template<class T> volatile T& state(Word address) {
    return *reinterpret_cast<volatile T*>(server_zero_state_00760000 + (address - 0x00760000));
}

// 005AC8E0: reserve before reading the packet and commit even if reserve fails.
void record_render_damage(const Byte* packet) {
    begin_controller_event_00501380(10);
    auto* output = static_cast<Byte*>(reserve_controller_event_00501530(16));
    if (output) {
        __asm {
            mov ecx, packet
            mov eax, output
            mov edx, dword ptr [ecx]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + 4], edx
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov edx, dword ptr [ecx + 0ch]
            mov dword ptr [eax + 0ch], edx
        }
    }
    commit_controller_event_00501550();
}

// 00566D90 -> 0055A210 -> 0055A1B0. The read is unconditional even for a null row.
int selected_session_kind() {
    const auto* base = &state<Byte>(0x00c05a05);
    const auto* row = state<Word>(0x00c05848) == ~0u ? nullptr : base + state<Word>(0x00c05848) * 8;
    int kind;
    __asm {
        mov ecx, row
        movsx eax, word ptr [ecx]
        mov kind, eax
    }
    return kind;
}
} // namespace

void __cdecl notify_render_damage_005928d0(void* model, Word flags) {
    if (in_server_005f83a0() || !(flags & 0xff)) return;
    auto* packet = static_cast<Byte*>(model) + 0x1493;
    if (state<Byte>(0x00b8e1cc) && state<std::int32_t>(0x00b8d5fa) >= 2) {
        record_render_damage(packet);
    }
    const Word slot = *reinterpret_cast<const Word*>(static_cast<Byte*>(model) + 0x5b2);
    if (slot != selected_model_index_0055a610() || selected_session_kind() == 2) return;

    void* observer = state<void*>(0x00bdfebc);
    __asm {
        mov ecx, observer
        mov edx, dword ptr [ecx]
        push packet
        call dword ptr [edx + 34h]
    }
}
}
