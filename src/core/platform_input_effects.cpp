#include "platform_input.h"

namespace nr2003::core {
namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) { return *reinterpret_cast<volatile std::uint32_t*>(base + offset); }
}

// NR2003.exe 005D2E10, 83 bytes. Capture the signed axis count, then reload each real effect pointer before its native call.
void __thiscall PlatformInputDevice::stop_effects_005d2e10() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto count = static_cast<std::int32_t>(word(base, 0xae));
    if (count <= 0) return;
    const unsigned offsets[] = {0x162, 0x1a2, 0x1e2, 0x222};
    for (std::int32_t index = 0; index < count; ++index) {
        for (unsigned offset : offsets) {
            auto* const effect = reinterpret_cast<void*>(word(base, offset + static_cast<unsigned>(index) * 4));
            if (effect) {
                auto* const table = *reinterpret_cast<void** volatile*>(effect);
                using Stop = HRESULT (__stdcall*)(void*);
                reinterpret_cast<Stop>(table[8])(effect);
            }
        }
    }
}

// NR2003.exe 005D2E70, 99 bytes. Native start uses one iteration and zero flags, without a substitute effect provider.
void __thiscall PlatformInputDevice::play_effects_005d2e70() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto count = static_cast<std::int32_t>(word(base, 0xae));
    if (count <= 0) return;
    const unsigned offsets[] = {0x162, 0x1a2, 0x1e2, 0x222};
    for (std::int32_t index = 0; index < count; ++index) {
        for (unsigned offset : offsets) {
            auto* const effect = reinterpret_cast<void*>(word(base, offset + static_cast<unsigned>(index) * 4));
            if (effect) {
                auto* const table = *reinterpret_cast<void** volatile*>(effect);
                using Start = HRESULT (__stdcall*)(void*, DWORD, DWORD);
                reinterpret_cast<Start>(table[7])(effect, 1, 0);
            }
        }
    }
}

// NR2003.exe 005D23F0 and 005D2420, 48 bytes each. Native calls can change the unsigned context loop bound.
void __thiscall PlatformInputContext::stop_effects_005d23f0() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto count = word(base, 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    while (index < count) {
        reinterpret_cast<PlatformInputDevice*>(device)->stop_effects_005d2e10();
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
}
void __thiscall PlatformInputContext::play_effects_005d2420() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto count = word(base, 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    while (index < count) {
        reinterpret_cast<PlatformInputDevice*>(device)->play_effects_005d2e70();
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
}

// NR2003.exe 005D22E0 and 005D2300, twenty bytes each.
void __cdecl input_stop_effects_005d22e0() { if (input_direct_mode_00f5e844 != 0) input_context_00f5d508.stop_effects_005d23f0(); }
void __cdecl input_play_effects_005d2300() { if (input_direct_mode_00f5e844 != 0) input_context_00f5d508.play_effects_005d2420(); }

}
