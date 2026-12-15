#include "rts_runtime_startup.h"
#include "../physics/rts_profile_construction.h"
#include <windows.h>
#include "rts_message_format.h"
#include "../physics/rts_startup_providers.h"
#include <cstdarg>
#include "../physics/rts_native_scan.h"
#include "../physics/rts_profile_command_line.h"
#include <intrin.h>
#include "../physics/rts_custom_memory.h"
#include "rts_runtime_file_lifecycle.h"
#include "../physics/rts_tree_lifecycle.h"

enum success : int;

using namespace nr2003::network;

// rts.dll 10012F70, 6 bytes.
void* __cdecl rtsGetHandle() { return rts_runtime_handle_1004ea44; }

// rts.dll 10012F80, 408 bytes. The native tokenizer has no token-count or token-buffer guard.
success __cdecl rtsBegin(const char* command, void* handle, bool memory) {
    RtsStartupFrame frame;
    const auto* input = static_cast<const char* volatile&>(command);
    if (input != nullptr) {
        std::uint32_t length = 0;
        while (*reinterpret_cast<const volatile char*>(input + length) != '\0') ++length;
        if (length > 0x3FFu) return static_cast<success>(0);
    } else {
        input = rts_runtime_command_1004ea48;
    }
    auto* copied = frame.command;
    char byte;
    do {
        byte = *reinterpret_cast<const volatile char*>(input++);
        *copied++ = byte;
    } while (byte != '\0');
    auto* cursor = frame.command;
    auto* token = frame.tokens;
    const auto first = *cursor;
    frame.count = 0;
    std::uint32_t count = 0;
    bool quoted = false;
    bool separated = true;
    if (first != '\0') {
        do {
            byte = *cursor++;
            if (static_cast<std::int8_t>(byte) <= 0x20) {
                if (quoted) *token++ = ' ';
                else if (!separated) {
                    separated = true;
                    *token++ = '\0';
                }
            } else if (byte == '"') {
                if (separated) {
#ifndef _WIN32
                    frame.arguments[count] = const_cast<char*>(token);
#else
                    auto* slot = reinterpret_cast<char* volatile*>(reinterpret_cast<std::uintptr_t>(&frame) + 4 + count * 4u);
                    *slot = const_cast<char*>(token);
#endif
                    ++count;
                    separated = false;
                    quoted = true;
                } else quoted = !quoted;
            } else {
                if (separated) {
#ifndef _WIN32
                    frame.arguments[count] = const_cast<char*>(token);
#else
                    auto* slot = reinterpret_cast<char* volatile*>(reinterpret_cast<std::uintptr_t>(&frame) + 4 + count * 4u);
                    *slot = const_cast<char*>(token);
#endif
                    ++count;
                    separated = false;
                }
                *token++ = byte;
            }
        } while (*cursor != '\0');
        frame.count = static_cast<std::int32_t>(count);
    }
    *token = '\0';
    rts_runtime_process_options_10013170(&frame.count, frame.arguments);
    if (GetModuleFileNameA(nullptr, rts_runtime_executable_1004e238, 0x808) == 0) {
        input = frame.arguments[0];
        auto* output = reinterpret_cast<volatile char*>(rts_runtime_executable_1004e238);
        do {
            byte = *reinterpret_cast<const volatile char*>(input++);
            *output++ = byte;
        } while (byte != '\0');
    }
    if (rts_runtime_getcwd_10017f78(rts_runtime_directory_1004ce90, 0x403) == nullptr) {
        auto* output = reinterpret_cast<volatile char*>(rts_runtime_directory_1004ce90);
        input = rts_runtime_cwd_fallback_1002bb3c;
        do {
            byte = *reinterpret_cast<const volatile char*>(input++);
            *output++ = byte;
        } while (byte != '\0');
        return static_cast<success>(0);
    }
    if (rts_runtime_error_begin_10004cd0() == 0) return static_cast<success>(0);
    if (rts_runtime_file_begin_10005b60() != 0) {
#ifndef _WIN32
        const auto argument = static_cast<std::uint32_t>(memory ? 1u : 0u);
#else
        const auto argument = *reinterpret_cast<volatile std::uint32_t*>(&memory);
#endif
        if (rts_runtime_memory_begin_1000c3c0(argument) != 0) {
            nr::physics::rts_ProfileManager_Begin();
            rts_runtime_handle_1004ea44 = static_cast<void* volatile&>(handle);
            rts_runtime_detect_cpu_10013120();
            return static_cast<success>(1);
        }
        rts_runtime_file_end_10005dd0();
    }
    rts_runtime_error_end_10004cb0();
    return static_cast<success>(0);
}

// rts.dll 10013330, 41 bytes. Clear the handle only after all five native shutdown calls.
void __cdecl rtsEnd() {
    rts_runtime_release_options_1000df30(rts_runtime_program_profile_10046fe0, nullptr);
    rts_runtime_profile_end_100103f0();
    rts_runtime_memory_end_1000c3f0();
    rts_runtime_file_end_10005dd0();
    rts_runtime_error_end_10004cb0();
    rts_runtime_handle_1004ea44 = nullptr;
}

