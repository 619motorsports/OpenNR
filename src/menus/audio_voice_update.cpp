#include "audio_tick.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_initialization.h"
#include "../network/socket_service.h"
#include "../core/task_scheduler.h"
#include "../core/game_main.h"

namespace nr2003::server {
void __fastcall dispatch_audio_root_voice_004f2f80(menus::AudioRoot*, void*, void**);
}

namespace nr2003 {
namespace {

template<class T>
volatile T& voice_field(void* voice, unsigned offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(voice) + offset);
}

template<auto Dispatch>
void apply_audio_voice_root(void* voice, menus::AudioRoot* const* root_slot) {
    auto* root = *static_cast<menus::AudioRoot* const volatile*>(root_slot);
    if (!root) {
        voice_field<std::uint32_t>(voice, 0x2c) = 0;
        voice_field<std::uint32_t>(voice, 0x3c) = 0;
        voice_field<std::uint32_t>(voice, 0x30) = 0x3f800000;
        return;
    }
    void* retained = voice;
    if (voice) ++voice_field<std::uint32_t>(voice, 4);
    Dispatch(root, nullptr, &retained);
    if (retained && --voice_field<std::uint32_t>(retained, 4) == 0) {
        using Destroy = void* (__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<Destroy>((*static_cast<void***>(retained))[0])(retained, 1);
    }
    auto* source = voice_field<void*>(voice, 8);
    if (!source) {
        voice_field<std::uint32_t>(voice, 0x30) = 0;
        return;
    }
    auto* method = (*static_cast<void***>(source))[8];
    __asm {
        mov ecx, source
        call method
        mov eax, voice
        fstp dword ptr [eax + 30h]
    }
}

void update_audio_voice_position(void* voice, const float* position) {
    if (!voice_field<std::uint8_t>(voice, 0x50)) {
        voice_field<const float*>(voice, 0x14e) = nullptr;
        return;
    }
    auto* bytes = static_cast<std::uint8_t*>(voice);
    auto* output = reinterpret_cast<float*>(bytes + 0xf6);
    auto* pose = voice_field<std::uint8_t>(voice, 0x51)
        ? reinterpret_cast<const float*>(bytes + 0x5e) : position;
    for (unsigned i = 0; i != 22; ++i) {
        voice_field<std::uint32_t>(output, 4 * i) =
            *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(pose) + 4 * i);
    }
    menus::transform_audio_voice_vector_005f6d20(output, pose + 22, reinterpret_cast<const float*>(bytes + 0x52));
    __asm {
        mov eax, output
        mov ecx, pose
        fld dword ptr [eax]
        fadd dword ptr [ecx]
        fld dword ptr [eax + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [eax + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
    }
    voice_field<const float*>(voice, 0x14e) = output;
}

}

#if defined(NR2003_SERVER_AUDIO)
namespace server {

// Server 004F03B0..004F0426.
void __fastcall apply_audio_voice_root_004f03b0(void* voice, void*, menus::AudioRoot* const* root) {
    apply_audio_voice_root<dispatch_audio_root_voice_004f2f80>(voice, root);
}

// Server 004F0490..004F058D matches Main 004F0980 and uses the same vector math.
void __fastcall update_audio_voice_position_004f0490(void* voice, void*, const float* position) {
    update_audio_voice_position(voice, position);
}

}
#endif
}

#if !defined(NR2003_SERVER_AUDIO)
namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006e9808;
using nr::physics::track_constant_006ea4b0;
using nr2003::network::task_rate_005f7c50;
using nr2003::core::task_cpu_rate_005f7fb0;
using nr2003::core::rdtsc_005cfcfc;

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) std::uint32_t __fastcall audio_voice_time_active_004f0810(void*) {
    __asm {
        FLD dword ptr [ECX + 018h]
        FCOMP dword ptr [audio_voice_duration_sentinel_006f3a2c]
        FNSTSW AX
        TEST AH,044h
        JNP L004f0833
        FLD dword ptr [ECX + 01ch]
        FCOMP dword ptr [ECX + 018h]
        FNSTSW AX
        TEST AH,05h
        JP L004f0833
        MOV EAX,01h
        RET
    L004f0833:
        XOR EAX,EAX
        RET
    }
}

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) void __fastcall advance_audio_voice_time_004f0840(void*, void*, float) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV AL,byte ptr [ESI + 0155h]
        TEST AL,AL
        JNZ L004f0890
        FLD dword ptr [ESP + 08h]
        FADD dword ptr [ESI + 01ch]
        FST dword ptr [ESI + 01ch]
        FLD dword ptr [ESI + 018h]
        FCOMP dword ptr [audio_voice_duration_sentinel_006f3a2c]
        FNSTSW AX
        TEST AH,044h
        JNP L004f088e
        MOV ECX,dword ptr [ESI + 0ch]
        TEST ECX,ECX
        JZ L004f088e
        FCOMP dword ptr [ESI + 018h]
        FNSTSW AX
        AND EAX,0100h
        JNZ L004f0890
        MOV EAX,dword ptr [ESI + 010h]
        PUSH EAX
        CALL ECX
        ADD ESP,04h
        MOV dword ptr [ESI + 0ch],00h
        POP ESI
        RET 04h
    L004f088e:
        FSTP st(0)
    L004f0890:
        POP ESI
        RET 04h
    }
}

// Main 004F08A0..004F0916.
void __fastcall apply_audio_voice_root_004f08a0(void* voice, void*, AudioRoot* const* root) {
    apply_audio_voice_root<dispatch_audio_root_voice_004f3470>(voice, root);
}

// Main 004F0980..004F0A7D.
void __fastcall update_audio_voice_position_004f0980(void* voice, void*, const float* position) {
    update_audio_voice_position(voice, position);
}

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) std::uint32_t __fastcall audio_voice_special_004f0a80(void*) {
    __asm {
        MOV ECX,dword ptr [ECX + 08h]
        TEST ECX,ECX
        JZ L004f0a8c
        MOV EAX,dword ptr [ECX]
        JMP dword ptr [EAX + 024h]
    L004f0a8c:
        XOR AL,AL
        RET
    }
}

}
#endif
