#include "session_protected_double.h"
#include "network/internet_client_fields.h"
#include "network/context_protocol.h"
#include "core/game_main.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_track_initialize.h"

namespace nr2003::network {
using core::rdtsc_005cfcfc;

// NR2003.exe 00550C60..00550F04. Both branches retain their six physical scratch words.
__declspec(noinline) std::uint8_t* __cdecl initialize_selected_double_00550c60() {
    struct alignas(8) Scratch { std::uint32_t word[6]; } volatile scratch;
    struct Capture {
        std::uint8_t* source;
        std::uint8_t* context;
        std::uint8_t* value;
        std::uint8_t* encoded;
        std::uint8_t* key;
        std::uint8_t* controller;
        std::uint32_t source_slot, controller_slot, double_slot, decoded_slot;
    } volatile saved;
    static_assert(sizeof(Scratch) == 24 && alignof(Scratch) == 8);
    auto* initial = core::server_model_interface_00562f70(core::selected_server_model_0055ab00());
    saved.source = client_field<std::uint8_t*>(initial, 0x58A);
    if ((selected_double_mode_0055a690() & 0xFFFFu) == 2) {
        auto* configuration = reinterpret_cast<ProtectedDoubleConfiguration*>(protected_double_configuration_00c055c0);
        scratch.word[0] = *static_cast<volatile std::uint32_t*>(configuration->field_00557d60(0x31));
        saved.controller = selected_double_controller_0051a000();
        __asm fld dword ptr scratch.word[0]
        saved.context = saved.controller + 0x50C;
        scratch.word[1] = reinterpret_cast<std::uint32_t>(saved.controller);
        __asm {
            fstp qword ptr scratch.word[16]
        }
        saved.source_slot = 0;
        saved.controller_slot = 1;
        saved.double_slot = 4;
        saved.decoded_slot = 2;
    } else {
        scratch.word[1] = client_field<std::uint32_t>(saved.source, 0x24);
        saved.controller = selected_double_controller_0051a000();
        __asm fld dword ptr scratch.word[4]
        saved.context = saved.controller + 0x50C;
        scratch.word[0] = reinterpret_cast<std::uint32_t>(saved.controller);
        __asm {
            fstp qword ptr scratch.word[8]
        }
        saved.source_slot = 1;
        saved.controller_slot = 0;
        saved.double_slot = 2;
        saved.decoded_slot = 4;
    }
    auto* initial_lock = saved.context + 12;
    scratch.word[saved.source_slot] = reinterpret_cast<std::uint32_t>(initial_lock);
    lock_protected_005f5890(initial_lock);
    saved.encoded = client_field<std::uint8_t*>(saved.context, 4);
    for (std::uint32_t i = 0; i < 2; ++i) {
        std::uint32_t first, second;
        if (saved.source_slot == 0) {
            first = client_field<std::uint32_t>(saved.encoded, i * 4);
            second = *static_cast<volatile std::uint32_t*>(&protected_double_mask_00f72120[i]);
        } else {
            first = *static_cast<volatile std::uint32_t*>(&protected_double_mask_00f72120[i]);
            second = client_field<std::uint32_t>(saved.encoded, i * 4);
        }
        scratch.word[saved.decoded_slot + i] = first ^ second;
    }
    saved.value = client_field<std::uint8_t*>(saved.context, 0);
    bool equal = true;
    for (std::uint32_t i = 0; i < 2; ++i) {
        const auto decoded = scratch.word[saved.decoded_slot + i];
        const auto value = client_field<std::uint32_t>(saved.value, i * 4);
        if (decoded != value) { equal = false; break; }
    }
    if (!equal) {
        std::uint32_t low;
        do {
            low = static_cast<std::uint32_t>(rdtsc_005cfcfc());
            *static_cast<volatile std::uint32_t*>(&protected_fault_00f7212c) = low;
        } while (low == 0);
    }
    if ((rdtsc_005cfcfc() & 0x3FULL) == 0) {
        saved.key = client_field<std::uint8_t*>(saved.context, 8);
        for (std::uint32_t i = 0; i < 2; ++i)
            client_field<std::uint32_t>(saved.key, i * 4) = static_cast<std::uint32_t>(rdtsc_005cfcfc());
    }
    saved.key = client_field<std::uint8_t*>(saved.context, 8);
    saved.value = client_field<std::uint8_t*>(saved.context, 0);
    core::read_protected_words_0040e980(saved.value,
        const_cast<std::uint32_t*>(&scratch.word[saved.double_slot]), saved.key, 8);
    saved.value = client_field<std::uint8_t*>(saved.context, 0);
    saved.encoded = client_field<std::uint8_t*>(saved.context, 4);
    core::read_protected_words_0040e980(saved.encoded, protected_double_mask_00f72120, saved.value, 8);
    if ((rdtsc_005cfcfc() & 0x3FFULL) == 0) {
        saved.key = client_field<std::uint8_t*>(saved.context, 8);
        const auto replacement = relocate_double_cell_0051c850(saved.context, nullptr, saved.key);
        client_field<void*>(saved.context, 8) = replacement;
    }
    if ((rdtsc_005cfcfc() & 0x1FFULL) == 0) {
        saved.value = client_field<std::uint8_t*>(saved.context, 0);
        const auto replacement = relocate_double_cell_0051c850(saved.context, nullptr, saved.value);
        client_field<void*>(saved.context, 0) = replacement;
    }
    if ((rdtsc_005cfcfc() & 0x7FFULL) == 0) {
        saved.encoded = client_field<std::uint8_t*>(saved.context, 4);
        const auto replacement = relocate_double_cell_0051c850(saved.context, nullptr, saved.encoded);
        client_field<void*>(saved.context, 4) = replacement;
    }
    auto* pending_lock = reinterpret_cast<void*>(scratch.word[saved.source_slot]);
    auto* controller_word = const_cast<std::uint32_t*>(&scratch.word[saved.controller_slot]);
    __asm {
        push pending_lock
        call unlock_protected_005f58a0
        mov ecx, controller_word
        mov eax, dword ptr [ecx]
        mov saved.controller, eax
        add esp, 4
    }
    client_field<std::uint32_t>(saved.controller, 0x538) = 0;
    client_field<std::uint32_t>(saved.controller, 0x53C) = 0xBFF00000u;
    return saved.controller;
}
}
