#pragma once
#include <cstdint>

namespace nr2003::core {
struct CurrentViewCamera;
}

namespace nr2003::network {

struct SessionTransition {
    void __thiscall initialize_00568a20(void*, void*, std::uint32_t);
    void __thiscall destroy_00568c30();
    std::uint32_t __thiscall set_00568e20(std::uint32_t, std::uint32_t, float, void*);
    std::uint32_t __thiscall set_linked_00568d10(std::uint32_t, std::uint32_t, float);
    void __thiscall set_replay_rate_00569270(std::uint32_t rate_bits);
    std::uint32_t __thiscall merge_current_view_0056b8a0(core::CurrentViewCamera*);
};

extern std::uint8_t default_session_transition_00c069d7[];
SessionTransition* __cdecl default_session_transition_0055a610();

std::uint32_t __stdcall reset_session_snapshot_00568c60(void*);
std::uint32_t __fastcall clear_session_audio_holder_006c4980(void**);
std::uint32_t __fastcall clear_session_object_holder_004ed0c0(void**);
std::uint32_t __fastcall release_session_audio_holder_006c4a00(void**, std::uint32_t incoming = 0);
std::uint32_t __fastcall release_session_object_holder_004ed160(void**, std::uint32_t incoming = 0);
float __cdecl session_square_complement_00569210(float);
float __cdecl session_root_complement_00569230(float);
float __cdecl session_square_00569250(float);
float __cdecl session_root_00569260(float);

}

namespace nr2003::server {

struct CurrentViewCamera;

struct RecordingTransition {
    void __thiscall initialize_00568530(std::uintptr_t, std::uintptr_t, std::uint32_t);
    std::uint32_t __thiscall set_00568930(std::uint32_t, std::uint32_t, float, std::uint32_t);
    std::uint32_t __thiscall merge_current_view_0056b3b0(CurrentViewCamera*);
};

}
