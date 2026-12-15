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

namespace nr2003::network {

// rts.dll 10013300, 39 bytes. Read the other argument slots after the count store.
std::int32_t __cdecl rts_runtime_remove_argument_10013300(std::int32_t index, volatile std::int32_t* count, char* volatile* arguments) {
    const auto remaining = static_cast<std::uint32_t>(*count) - 1u;
    *count = static_cast<std::int32_t>(remaining);
    const auto position = static_cast<volatile std::int32_t&>(index);
    if (position < static_cast<std::int32_t>(remaining)) {
        auto* values = static_cast<char* volatile* volatile&>(arguments);
#ifndef _WIN32
        auto* output = values + static_cast<std::uint32_t>(position);
#else
        auto* output = reinterpret_cast<char* volatile*>(reinterpret_cast<std::uintptr_t>(values) + static_cast<std::uint32_t>(position) * 4u);
#endif
        auto* input = output + 1;
        for (auto copies = remaining - static_cast<std::uint32_t>(position); copies != 0; --copies) *output++ = *input++;
    }
    return position;
}

// rts.dll 10013170, 327 instruction bytes. The native option buffer has no length guard.
void __cdecl rts_runtime_process_options_10013170(volatile std::int32_t* count, char* volatile* arguments) {
    char options[256];
    const auto* count_slot = count;
    if (*count_slot <= 0) return;
    auto* values = static_cast<char* volatile* volatile&>(arguments);
    std::int32_t index = 0;
    do {
        const auto* option = values[index];
        if (nr::physics::rts_profile_compare_prefix_10018240(rts_runtime_error_prefix_1002bb40, option, 3) == 0) {
            const auto device = *reinterpret_cast<const volatile std::int8_t*>(option + 3);
            switch (device) {
            case 'A': case 'a': rts_runtime_set_error_device_10004cc0('A'); break;
            case 'C': case 'c': rts_runtime_set_error_device_10004cc0('C'); break;
            case 'F': case 'f': rts_runtime_set_error_device_10004cc0('F'); break;
            case 'N': case 'n': rts_runtime_set_error_device_10004cc0('N'); break;
            default: goto next;
            }
            rts_runtime_remove_argument_10013300(index, count, values);
            --index;
        } else if (nr::physics::rts_profile_compare_prefix_10018240(rts_runtime_memory_prefix_1002bb44, option, 3) == 0) {
            const auto memory = *reinterpret_cast<const volatile char*>(option + 3);
            if (memory == 'm' || memory == 'M') rts_runtime_set_debug_memory_10014fe5(reinterpret_cast<void*>(0xB0000));
            else if (memory == 'g' || memory == 'G') rts_runtime_set_debug_memory_10014fe5(rts_runtime_debug_memory_1004d298);
        } else if (nr::physics::rts_profile_compare_prefix_10018240(rts_runtime_profile_prefix_1002bb48, option, 3) == 0) {
            auto* output = reinterpret_cast<volatile char*>(options);
            const auto* input = reinterpret_cast<const volatile char*>(rts_runtime_default_options_1002bb4c);
            char byte;
            do { byte = *input++; *output++ = byte; } while (byte != '\0');
            input = option + 3;
            if (*input != '\0') {
                output = options;
                do { byte = *input++; *output++ = byte; } while (byte != '\0');
            }
            rts_runtime_printf_10017bee(rts_runtime_options_message_1002bb58, options);
            rts_runtime_load_options_1000d930(rts_runtime_program_profile_10046fe0, nullptr, options);
            rts_runtime_remove_argument_10013300(index, count, values);
            --index;
        }
    next:
        ++index;
    } while (index < *count_slot);
}

}

