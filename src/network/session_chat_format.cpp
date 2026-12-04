#include "session_chat.h"
#include "session_activation.h"
#include "session_transition.h"
#include "core/crt_formatted_output.h"
#include "core/crt_startup.h"
#include <intrin.h>

namespace nr2003::network {

char client_text_format_007522fc[] = "%%02x(#%%s) %%.%ds";

// NR2003.exe 005B5FC0..005B602C. Preserve late reads after the first formatter call.
__declspec(noinline) std::uint32_t __cdecl format_client_text_005b5fc0(
    char*, std::int32_t, const char*, std::uint32_t, const char*) {
    const auto* const homes = reinterpret_cast<const volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    const auto size = homes[1];
    if (static_cast<std::int32_t>(size) <= 16) {
        *reinterpret_cast<volatile char*>(homes[0]) = 0;
        return 0;
    }
    char format[32];
    core::format_006c4f81(format, client_text_format_007522fc, size - 15u);
    auto* prefix = reinterpret_cast<const char*>(homes[2]);
    while (*static_cast<const volatile char*>(prefix) == ' ') ++prefix;
    const auto* text = reinterpret_cast<const char*>(homes[4]);
    const auto type = homes[3];
    auto* output = reinterpret_cast<char*>(homes[0]);
    core::format_006c4f81(output, format, type & 0xffu, prefix, text);
    return 1;
}

// NR2003.exe 00574370..005743A1. The second flag read is conditional.
std::uint8_t* __cdecl client_model_record_00574370(std::uint32_t index) {
    const auto offset = index * 0xCEu;
    const auto address = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(client_model_records_00c72730)) + offset;
    if (!*reinterpret_cast<volatile std::uint8_t*>(address) &&
        !*reinterpret_cast<volatile std::uint8_t*>(address + 1u)) return nullptr;
    return reinterpret_cast<std::uint8_t*>(address + 7u);
}

// Main 005743B0, 005743D0 and 005743E0 expose the first row flag and the directory's dirty byte.
std::uint8_t __cdecl client_entry_local_005743b0(std::uint32_t index) {
    return static_cast<volatile std::uint8_t*>(client_model_records_00c72730)[index * 0xceu];
}

std::uint8_t __cdecl client_entries_dirty_005743d0() {
    return *static_cast<volatile std::uint8_t*>(client_view_first_flag_00c74dd0);
}

void __cdecl clear_client_entries_dirty_005743e0() {
    *static_cast<volatile std::uint8_t*>(client_view_first_flag_00c74dd0) = 0;
}

// NR2003.exe 0055C800..0055C805.
messageQueue* __cdecl client_local_queue_0055c800() {
    return reinterpret_cast<messageQueue*>(client_message_queue_00c067ec);
}

// NR2003.exe 0055C810..0055C815.
messageQueue* __cdecl client_formatted_queue_0055c810() {
    return reinterpret_cast<messageQueue*>(formatted_message_queue_00c06808);
}
}

// Keep the native zero-register flags and frame-free call sequence.
#pragma runtime_checks("", off)
#pragma optimize("gsy", on)
namespace nr2003::network {
// NR2003.exe 00559DC0..00559E07, including the final tail jump.
__declspec(noinline) std::uint32_t __cdecl initialize_static_queues_00559dc0() {
    *reinterpret_cast<volatile std::uint32_t*>(client_message_queue_00c067ec) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(client_message_queue_00c067ec + 4) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(formatted_message_queue_00c06808) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(formatted_message_queue_00c06808 + 4) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(message_queue_00c06824) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(message_queue_00c06824 + 4) = 0;
    clear_session_audio_holder_006c4980(reinterpret_cast<void**>(default_session_transition_00c069d7 + 8));
    clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(default_session_transition_00c069d7 + 0x192));
    clear_session_audio_holder_006c4980(reinterpret_cast<void**>(default_session_transition_00c069d7 + 0x19a));
    return clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(default_session_transition_00c069d7 + 0x324));
}

// NR2003.exe 0055C820..0055C825.
messageQueue* __cdecl message_queue_0055c820() {
    return reinterpret_cast<messageQueue*>(message_queue_00c06824);
}

// NR2003.exe 00559E20..00559E47.
__declspec(noinline) void __cdecl release_static_queue_holders_00559e20() {
    release_session_object_holder_004ed160(reinterpret_cast<void**>(default_session_transition_00c069d7 + 0x324));
    release_session_audio_holder_006c4a00(reinterpret_cast<void**>(default_session_transition_00c069d7 + 0x19a));
    release_session_object_holder_004ed160(reinterpret_cast<void**>(default_session_transition_00c069d7 + 0x192));
    release_session_audio_holder_006c4a00(reinterpret_cast<void**>(default_session_transition_00c069d7 + 8));
}

// NR2003.exe 00559E10..00559E1B.
__declspec(noinline) std::int32_t __cdecl register_static_queue_exit_00559e10() {
    return core::register_exit_006c4f40(release_static_queue_holders_00559e20);
}

// CRT slot 0071D780 enters NR2003.exe 00559DB0..00559DB9.
__declspec(noinline) std::int32_t __cdecl initialize_static_queue_lifetime_00559db0() {
    initialize_static_queues_00559dc0();
    return register_static_queue_exit_00559e10();
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
