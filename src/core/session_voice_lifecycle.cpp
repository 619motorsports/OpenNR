#include "session_voice_lifecycle.h"
#include "game_session_lifecycle.h"
#include "game_main.h"
#include "../menus/resource_manager.h"
#include "../menus/sound_dispatch_voice.h"

namespace nr2003::core {
namespace {
SessionVoiceRecord* primary_records() {
    return reinterpret_cast<SessionVoiceRecord*>(session_voice_storage_0089e474 + 12);
}

void clear_primary_states() {
    for (std::uint32_t i = 0; i != 413; ++i) primary_records()[i].state = 0;
}

void release_records(SessionVoiceRecord* records, std::uint32_t count) {
    for (std::uint32_t i = 0; i != count; ++i) {
        void* const resource = records[i].resource;
        if (resource != nullptr)
            menus::resource_manager_00611db0()->release_00612950(resource);
        records[i].resource = nullptr;
        records[i].state = 0;
    }
}

bool dispatch_enabled() {
    return *static_cast<volatile std::uint8_t*>(menus::sound_dispatch_enabled_00732a3a) != 0;
}
}

// Main 00453190..00453199 supplies the native ECX receiver.
std::uint32_t __cdecl begin_session_views_00453190() {
    return reinterpret_cast<SessionVoiceControl*>(session_voice_storage_0089e474)->initialize_004538c0();
}

// Main 004531A0..004531A9.
void __cdecl end_session_views_004531a0() {
    reinterpret_cast<SessionVoiceControl*>(session_voice_storage_0089e474)->shutdown_00453930();
}

// Main 004538C0..0045392C.
std::uint32_t __thiscall SessionVoiceControl::initialize_004538c0() {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) != 0) return 1;
    clear_primary_states();
    if (load_session_voice_primary_004533f0() == 0) return 0;
    if (prepare_session_voice_004536e0() != 0 && load_session_voice_secondary_00453700() != 0) {
        if (complete_session_voice_00453800() != 0) {
            set_callback_00454940(0);
            set_session_voice_active_00454890(1);
            return 1;
        }
        release_session_voice_secondary_004537c0();
    }
    release_session_voice_primary_00453640();
    return 0;
}

// Main 00453930..00453959 includes a tail jump to 00453680.
void __thiscall SessionVoiceControl::shutdown_00453930() {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) != 0) return;
    set_session_voice_text_004548f0(nullptr);
    set_session_voice_active_00454890(0);
    release_session_voice_secondary_004537c0();
    release_session_voice_primary_00453640();
    reset_session_voice_primary_00453680();
}

// Main 00453640..0045367B samples the dispatch mode once.
void __cdecl release_session_voice_primary_00453640() {
    if (!dispatch_enabled()) release_records(primary_records(), 413);
}

// Main 00453680..004536D1 retains the distinct dispatch-mode route.
void __cdecl reset_session_voice_primary_00453680() {
    if (dispatch_enabled()) clear_primary_states();
    else release_records(primary_records(), 413);
}

// Main 004537C0..004537FB.
void __cdecl release_session_voice_secondary_004537c0() {
    if (!dispatch_enabled()) release_records(session_voice_secondary_008a1e58, 132);
}

// Main 004536E0..004536E5 and 00453800..00453805 genuinely return one.
std::uint32_t __cdecl prepare_session_voice_004536e0() { return 1; }
std::uint32_t __cdecl complete_session_voice_00453800() { return 1; }

// Main 00454890..004548A2 samples mode before reading the argument byte.
void __cdecl set_session_voice_active_00454890(std::uint8_t value) {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) == 0) session_voice_active_0089e46c = value;
}

// Main 00454940..0045494B ignores the receiver and retains callee argument cleanup.
void __thiscall SessionVoiceControl::set_callback_00454940(std::uint32_t value) {
    session_voice_callback_0089e460 = value;
}
}
