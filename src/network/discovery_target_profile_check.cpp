#include "discovery_target_profile.h"
#include <cstdio>
#include <cstring>

namespace nr2003::network {

bool check_discovery_target_profile() {
    DiscoveryTargetProfile profile{};
    struct GuardedText {
        unsigned char before;
        char text[128];
        unsigned char after;
    } output{0xA5, {}, 0x5A};
    profile.destination = output.text;
    const auto fail = [](const char* operation) {
        std::fprintf(stderr, "Discovery target profile: %s failed\n", operation);
        return false;
    };
    char input[] = " \t race.example \r\n";
    profile.set_value_00422eb0(input, true);
    if (std::strcmp(output.text, "race.example") || std::memcmp(output.text, profile.current_value, 128))
        return fail("trim and parsed copy");
    for (unsigned i = 15; i < 128; ++i)
        if (output.text[i]) return fail("bounded copy zero padding");
    char blank[] = " \t\r\n";
    profile.set_value_00422eb0(blank, false);
    if (output.text[0] || std::strcmp(profile.current_value, "race.example"))
        return fail("blank and unparsed input");
    char long_input[200];
    std::memset(long_input, 'x', sizeof(long_input));
    long_input[199] = 0;
    profile.set_value_00422eb0(long_input, true);
    for (unsigned i = 0; i < 127; ++i)
        if (output.text[i] != 'x') return fail("full 127-character prefix");
    if (output.text[127] || std::memcmp(output.text, profile.current_value, 128))
        return fail("forced terminator and parsed truncation");
    std::memset(profile.current_value, 'q', sizeof(profile.current_value));
    profile.set_value_00422eb0(nullptr, true);
    if (std::memcmp(output.text, profile.current_value, 128))
        return fail("null input with parsed destination");
    profile.destination = nullptr;
    profile.set_value_00422eb0(long_input, false);
    if (profile.current_value[0] != 'x') return fail("null destination without parsed copy");
    profile.destination = output.text;
    std::memset(output.text, 'd', sizeof(output.text));
    profile.reset_default_00422e90();
    if (std::memcmp(output.text, profile.default_value, 128))
        return fail("full nonterminated default reset");
    std::memset(output.text, 'z', sizeof(output.text));
    if (profile.equals_default_00422f70()) return fail("unequal default");
    profile.restore_default_00422f50();
    if (std::memcmp(output.text, profile.default_value, 128) || !profile.equals_default_00422f70())
        return fail("full nonterminated default restore");
    output.text[127] = 'e';
    if (profile.equals_default_00422f70()) return fail("last-byte default comparison");
    char ignored[3] = {'a', 'b', 'c'};
    if (profile.value_string_00422f90(ignored, 0) != output.text ||
        profile.default_string_00422fa0(ignored, 1) != profile.default_value ||
        profile.parsed_string_00422fb0(ignored, 2) != profile.current_value ||
        ignored[0] != 'a' || ignored[1] != 'b' || ignored[2] != 'c')
        return fail("native string pointer identities");
    if (output.before != 0xA5 || output.after != 0x5A)
        return fail("128-byte destination guards");
    return true;
}

}
