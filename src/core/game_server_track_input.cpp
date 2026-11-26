#include "game_server_track_input.h"
#include "crt_locale.h"
#include "crt_formatted_output.h"
#include "series_profiles.h"

namespace nr2003::core {
alignas(4) std::uint8_t track_input_mode_00751fe0[4]{0x80, 0xff, 0xff, 0xff};

static std::uint32_t input_scan_bytes(const char* text) {
    auto remaining = 0xFFFFFFFFu;
    auto cursor = reinterpret_cast<std::uintptr_t>(text);
    while (remaining != 0) {
        --remaining;
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        ++cursor;
        if (value == 0) break;
    }
    return ~remaining;
}

static void select_session_input() {
    std::int32_t longest = -128;
    const char* best = nullptr;
    for (std::uint32_t index = 0; index < 6; ++index) {
        auto* candidate = server_packet_field<const char*>(session_input_names_00751e9c, index * 8u);
        const auto start = reinterpret_cast<std::uintptr_t>(candidate);
        auto cursor = start;
        const auto delta = reinterpret_cast<std::uintptr_t>(session_input_strings_00e7d1a0) - start;
        std::uint32_t matched = 0;
        auto value = *reinterpret_cast<const volatile std::int8_t*>(cursor);
        if (value == 0) {
            server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) = index;
            return;
        }
        do {
            const auto input = lower_char_006c6254(*reinterpret_cast<const volatile std::int8_t*>(cursor + delta));
            const auto pattern = lower_char_006c6254(value);
            if (pattern != input) break;
            value = *reinterpret_cast<const volatile std::int8_t*>(cursor + 1u);
            ++matched;
            ++cursor;
        } while (value != 0);
        if (value == 0) {
            server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) = index;
            return;
        }
        if (static_cast<std::int32_t>(matched) > longest) {
            best = candidate;
            longest = static_cast<std::int32_t>(matched);
        }
    }
    char message[128];
    if (longest < 4) format_006c4f81(message, session_input_missing_format_00751fe8, session_input_strings_00e7d1a0);
    else {
        format_006c4f81(message, session_input_substitute_format_00751ffc, session_input_strings_00e7d1a0, best);
        copy_n_006c4b00(session_input_strings_00e7d1a0, best, 0x28);
    }
    append_session_input_error_005aef10(message);
    server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) = 0xFFFFFF80u;
}

// NR2003.exe 005AEE00, 270 bytes.
void __cdecl reset_session_input_005aee00() {
    select_session_input();
}

// NR2003.exe 0057AF40, 29 bytes.
std::uint32_t __cdecl session_input_active_0057af40(std::uint32_t index) {
    return server_packet_field<std::uint32_t>(session_input_values_00d35b18, index * 10u) == 0x3F800000u ? 1u : 0u;
}

// NR2003.exe 005AF890, 653 bytes.
void __cdecl poll_session_input_005af890() {
    if (*reinterpret_cast<volatile std::uint8_t*>(session_input_text_00e7d100) == 0) return;
    char* next = session_input_text_00e7d100;
    std::uint32_t strings = 0, floats = 0;
    auto* token = session_input_token_005cff54(session_input_delimiters_006f71f0, session_input_text_00e7d100, &next);
    auto output = reinterpret_cast<std::uintptr_t>(session_input_strings_00e7d1a0);
    while (token != nullptr) {
        auto left = reinterpret_cast<std::uintptr_t>(token);
        auto right = reinterpret_cast<std::uintptr_t>(session_input_stop_token_006f71ec);
        bool equal;
        do {
            const auto a = *reinterpret_cast<const volatile std::uint8_t*>(left);
            const auto b = *reinterpret_cast<const volatile std::uint8_t*>(right);
            equal = a == b;
            if (!equal || a == 0) break;
            ++left;
            ++right;
        } while (true);
        if (equal) {
            select_session_input();
            return;
        }
        float value;
        if (scan_006c4ac9(token, session_input_float_format_007521ac, &value) == 1) {
            if (floats == 4) {
                append_session_input_error_005aef10(session_input_float_error_007521b0);
                return;
            }
            auto* destination = session_input_floats_00e7d0dc + floats * 4u;
            __asm {
                mov eax, destination
                fld value
                fstp dword ptr [eax]
            }
            ++floats;
        } else {
            if (input_scan_bytes(token) - 1u >= 0x27u) {
                append_session_input_error_005aef10(session_input_length_error_007521e0);
                return;
            }
            if (output == reinterpret_cast<std::uintptr_t>(session_input_strings_end_00e7d240)) {
                append_session_input_error_005aef10(session_input_string_error_007521c8);
                return;
            }
            ++strings;
            auto destination = output;
            output += 0x28u;
            auto source = reinterpret_cast<std::uintptr_t>(token);
            std::uint8_t byte;
            do {
                byte = *reinterpret_cast<const volatile std::uint8_t*>(source++);
                *reinterpret_cast<volatile std::uint8_t*>(destination++) = byte;
            } while (byte != 0);
        }
        token = session_input_token_005cff54(session_input_delimiters_006f71f0, next, &next);
    }
    server_packet_field<std::uint32_t>(session_input_float_count_00e7d198, 0) = floats;
    server_packet_field<std::uint32_t>(session_input_string_count_00e7d0d0, 0) = strings - 1u;
    if (static_cast<std::int32_t>(strings) > -1) select_session_input();
}

// NR2003.exe 005AEF10, 59 bytes.
void __cdecl append_session_input_error_005aef10(const char* text) {
    server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) = 0xFFFFFF80u;
    const auto bytes = input_scan_bytes(text);
    auto source = reinterpret_cast<std::uintptr_t>(text);
    auto destination = reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100)
        + input_scan_bytes(session_input_text_00e7d100) - 1u;
    for (std::uint32_t remaining = bytes >> 2; remaining != 0; --remaining) {
        const auto value = *reinterpret_cast<const volatile std::uint32_t*>(source);
        *reinterpret_cast<volatile std::uint32_t*>(destination) = value;
        source += 4u;
        destination += 4u;
    }
    for (std::uint32_t remaining = bytes & 3u; remaining != 0; --remaining)
        *reinterpret_cast<volatile std::uint8_t*>(destination++) = *reinterpret_cast<const volatile std::uint8_t*>(source++);
}

// NR2003.exe 005AF0D0, 141 bytes.
void __cdecl clear_session_input_005af0d0(const char* text) {
    const auto first = *reinterpret_cast<volatile std::uint8_t*>(session_input_text_00e7d100);
    if (first == 0 && text == nullptr) return;
    if (text != nullptr) copy_n_006c4b00(session_input_text_00e7d100, text, 0x80);
    else {
        const auto mode = server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0);
        if (mode == 0xFFFFFF80u) {
            auto destination = reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100)
                + input_scan_bytes(session_input_text_00e7d100) - 1u;
            const auto low = server_packet_field<std::uint32_t>(session_input_failure_suffix_007520a0, 0);
            const auto high = server_packet_field<std::uint32_t>(session_input_failure_suffix_007520a0, 4);
            *reinterpret_cast<volatile std::uint32_t*>(destination) = low;
            *reinterpret_cast<volatile std::uint32_t*>(destination + 4u) = high;
        } else {
            const auto low = server_packet_field<std::uint32_t>(session_input_success_suffix_007520a8, 0);
            auto destination = reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100)
                + input_scan_bytes(session_input_text_00e7d100) - 1u;
            const auto high = server_packet_field<std::uint8_t>(session_input_success_suffix_007520a8, 4);
            *reinterpret_cast<volatile std::uint32_t*>(destination) = low;
            *reinterpret_cast<volatile std::uint8_t*>(destination + 4u) = high;
        }
    }
    write_game_server_report_004fabc0(1, session_input_text_00e7d100);
    *reinterpret_cast<volatile std::uint8_t*>(session_input_text_00e7d100) = 0;
    server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) = 0xFFFFFF80u;
}
}
