#include "../platform/msvc_alias.h"
#include "session_chat.h"
#include "session_transfer_submit.h"
#include "socket_startup.h"
#include "core/game_background.h"
#include "core/game_server_session_transition.h"
#include "core/crt_formatted_output.h"
#include "runtime/rts.h"
#include <cstddef>
#include <intrin.h>

namespace nr2003::network {
// NR2003.exe 005BB380..005BB398.
std::uint32_t __cdecl submit_client_kind_0d_005bb380(const void* volatile input) {
    const auto data = input;
    auto* context = core::game_background_context_00c08194;
    return submit_context_transfer_005c38b0(context, 0xD, 0x60, data);
}

// NR2003.exe 005BB3A0..005BB3B8.
std::uint32_t __cdecl submit_client_kind_02_005bb3a0(const void* volatile input) {
    const auto data = input;
    auto* context = core::game_background_context_00c08194;
    return submit_context_transfer_005c38b0(context, 2, 0x4D, data);
}

// NR2003.exe 005BB3C0..005BB3DB.
std::uint32_t __cdecl submit_client_kind_05_005bb3c0(const void* volatile input) {
    const auto data = input;
    auto* context = core::game_background_context_00c08194;
    return submit_context_transfer_005c38b0(context, 5, 0x9C, data);
}

// NR2003.exe 005BB420..005BB52D. The prefix and output share one native scratch record.
__declspec(noinline) std::uint32_t __cdecl submit_client_timed_text_005bb420(const void*) {
    struct Scratch {
        std::uint32_t prefix, timestamp;
        char* formats[4];
        char output[256];
    } scratch;
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 280), "");
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, output) == 24), "");
    scratch.timestamp = 0xFFFFFFFFu;
    scratch.prefix = 0;
    const auto model = core::selected_server_model_0055ab00();
    const auto record = client_model_record_00574370(static_cast<std::uint32_t>(model));
    const auto time = record ? *reinterpret_cast<const volatile std::int32_t*>(record + 0x9C) : 0;
    scratch.formats[0] = client_timestamp_format_00723544;
    scratch.formats[1] = client_timestamp_format_0072353c;
    scratch.formats[2] = client_timestamp_format_00723534;
    scratch.formats[3] = client_timestamp_format_0072352c;
    const auto quotient = time / 1000;
    const auto remainder = time % 1000;
    if (quotient >= 0 && quotient <= 3 && remainder >= 0 && remainder <= 999) {
        scratch.timestamp = static_cast<std::uint32_t>(quotient * 1000 + remainder);
        scratch.prefix = 0;
        core::format_006c4f81(reinterpret_cast<char*>(&scratch.prefix), scratch.formats[quotient], remainder);
    } else {
        scratch.timestamp = 0xFFFFFFFFu;
        scratch.prefix = 0;
    }
    const auto* const home = reinterpret_cast<const std::uint8_t* const volatile*>(_AddressOfReturnAddress()) + 1;
    const auto* packet = *home;
    const auto text = reinterpret_cast<const char*>(packet + 4);
    const auto type = *reinterpret_cast<const volatile std::uint32_t*>(packet);
    const auto formatted = format_client_text_005b5fc0(scratch.output, 256,
        reinterpret_cast<const char*>(&scratch.prefix), type, text);
    if (!formatted) return formatted;
    const auto* cursor = scratch.output;
    std::uint32_t remaining = 0xFFFFFFFFu;
    do {
        --remaining;
        if (*reinterpret_cast<const volatile char*>(cursor++) == 0) break;
    } while (remaining);
    auto* context = core::game_background_context_00c08194;
    return submit_context_transfer_005c38b0(context, 0x40, ~remaining, scratch.output);
}

// NR2003.exe 005BB530..005BB580.
__declspec(noinline) std::uint32_t __cdecl submit_client_local_text_005bb530(const void* input) {
    auto* context = core::game_background_context_00c08194;
    if (!valid_context_005c2cf0(context)) return 0;
    const auto* packet = static_cast<const std::uint8_t*>(input);
    const auto* text = reinterpret_cast<const char*>(packet + 4);
    const auto* cursor = text;
    std::uint32_t remaining = 0xFFFFFFFFu;
    do {
        --remaining;
        if (*reinterpret_cast<const volatile char*>(cursor++) == 0) break;
    } while (remaining);
    context = core::game_background_context_00c08194;
    submit_context_transfer_005c38b0(context, 0x41, ~remaining + 4u, packet);
    const auto kind = *reinterpret_cast<const volatile std::uint32_t*>(packet);
    return client_local_queue_0055c800()->write(kind, text) ? 1u : 0u;
}
}
