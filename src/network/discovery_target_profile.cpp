#include "discovery_target_profile.h"
#include "core/crt_strings.h"

namespace nr2003::network {

void __thiscall DiscoveryTargetProfile::reset_default_00422e90() {
    core::copy_n_006c4b00(default_value, destination, 128);
}

void __thiscall DiscoveryTargetProfile::set_value_00422eb0(char* input, bool parsed) {
    char* output = destination;
    if (input && output) {
        while (*input && core::is_space_006c4cd1(static_cast<signed char>(*input)))
            ++input;
        core::copy_n_006c4b00(output, input, 128);
        output[127] = '\0';
        std::int32_t length = 0;
        while (output[length])
            ++length;
        while (length && core::is_space_006c4cd1(static_cast<signed char>(output[length - 1])))
            output[--length] = '\0';
    }
    if (parsed)
        core::copy_n_006c4b00(current_value, output, 128);
}

void __thiscall DiscoveryTargetProfile::restore_default_00422f50() {
    core::copy_n_006c4b00(destination, default_value, 128);
}

bool __thiscall DiscoveryTargetProfile::equals_default_00422f70() {
    return core::compare_n_006c4fe0(destination, default_value, 128) == 0;
}

const char* __thiscall DiscoveryTargetProfile::value_string_00422f90(char*, std::uint32_t) {
    return destination;
}

const char* __thiscall DiscoveryTargetProfile::default_string_00422fa0(char*, std::uint32_t) {
    return default_value;
}

const char* __thiscall DiscoveryTargetProfile::parsed_string_00422fb0(char*, std::uint32_t) {
    return current_value;
}

}
