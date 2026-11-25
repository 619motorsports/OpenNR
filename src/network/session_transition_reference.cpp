#include "session_transition.h"

namespace nr2003::network {

// NR2003.exe 006C4980..006C4988, nine bytes.
std::uint32_t __fastcall clear_session_audio_holder_006c4980(void** cell) {
    *static_cast<void* volatile*>(cell) = nullptr;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cell));
}

// NR2003.exe 004ED0C0..004ED0C8, nine bytes.
std::uint32_t __fastcall clear_session_object_holder_004ed0c0(void** cell) {
    *static_cast<void* volatile*>(cell) = nullptr;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cell));
}

namespace {
std::uint32_t release_transition_holder(void** cell, std::uint32_t incoming) {
    auto* const object = *static_cast<void* volatile*>(cell);
    if (!object) return incoming;
    auto& refs = *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 4);
    const auto remaining = refs - 1;
    refs = remaining;
    if (remaining) return remaining;
    using Delete = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Delete>((*static_cast<void***>(object))[0])(object, 1);
}
}

// 006C4A00 and 004ED160 leave incoming EAX unchanged for a null holder.
std::uint32_t __fastcall release_session_audio_holder_006c4a00(void** cell, std::uint32_t incoming) {
    return release_transition_holder(cell, incoming);
}

std::uint32_t __fastcall release_session_object_holder_004ed160(void** cell, std::uint32_t incoming) {
    return release_transition_holder(cell, incoming);
}

}
