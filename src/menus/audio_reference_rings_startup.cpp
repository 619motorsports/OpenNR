#include "audio_registration_state.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __cdecl initialize_audio_registration_ring_004ee6e0() {
    for (std::uint32_t index = 0; index < 64; ++index) {
        auto* node = static_cast<volatile AudioReferenceRingNode*>(audio_registration_ring_00a6bff0 + index);
        node->payload = nullptr;
        node->next = nullptr;
    }
    for (std::uint32_t index = 0; index < 63; ++index) {
        static_cast<volatile AudioReferenceRingNode*>(audio_registration_ring_00a6bff0 + index)->next =
            audio_registration_ring_00a6bff0 + index + 1;
    }
    static_cast<volatile AudioReferenceRingNode*>(audio_registration_ring_00a6bff0 + 63)->next = audio_registration_ring_00a6bff0;
    *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_tail_00a6c1f4) = audio_registration_ring_00a6bff0;
    *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_head_00a6c1f0) = audio_registration_ring_00a6bff0;
}

void __cdecl initialize_audio_completed_ring_004ee780() {
    for (std::uint32_t index = 0; index < 64; ++index) {
        auto* node = static_cast<volatile AudioReferenceRingNode*>(audio_completed_ring_00a6bd80 + index);
        node->payload = nullptr;
        node->next = nullptr;
    }
    for (std::uint32_t index = 0; index < 63; ++index) {
        static_cast<volatile AudioReferenceRingNode*>(audio_completed_ring_00a6bd80 + index)->next =
            audio_completed_ring_00a6bd80 + index + 1;
    }
    static_cast<volatile AudioReferenceRingNode*>(audio_completed_ring_00a6bd80 + 63)->next = audio_completed_ring_00a6bd80;
    *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_tail_00a6bf84) = audio_completed_ring_00a6bd80;
    *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_head_00a6bf80) = audio_completed_ring_00a6bd80;
}

void __cdecl dispose_audio_registration_ring_004ee740() {
    for (std::uint32_t index = 64; index != 0; --index) {
        auto* value = static_cast<volatile AudioReferenceRingNode*>(audio_registration_ring_00a6bff0 + index - 1)->payload;
        if (value && --reinterpret_cast<volatile std::uint32_t*>(value)[1] == 0) {
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
        }
    }
}

void __cdecl dispose_audio_completed_ring_004ee7e0() {
    for (std::uint32_t index = 64; index != 0; --index) {
        auto* value = static_cast<volatile AudioReferenceRingNode*>(audio_completed_ring_00a6bd80 + index - 1)->payload;
        if (value && --reinterpret_cast<volatile std::uint32_t*>(value)[1] == 0) {
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
        }
    }
}

std::int32_t __cdecl register_audio_registration_ring_exit_004ee730() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_registration_ring_004ee740);
}

std::int32_t __cdecl start_audio_registration_ring_004ee6d0() {
    initialize_audio_registration_ring_004ee6e0();
    return register_audio_registration_ring_exit_004ee730();
}

std::int32_t __cdecl register_audio_completed_ring_exit_004ee7d0() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_completed_ring_004ee7e0);
}

std::int32_t __cdecl start_audio_completed_ring_004ee770() {
    initialize_audio_completed_ring_004ee780();
    return register_audio_completed_ring_exit_004ee7d0();
}

}
