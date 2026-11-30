#include "discovery_target_profile.h"
#include "core/profile_cstring_exports.h"
#include <cstdio>
#include <cstring>

namespace nr2003::network {

bool check_discovery_target_profile() {
    using Methods = core::MainCString<128>;
    Methods::Profile profile{};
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
    Methods::set(&profile, nullptr, input, true);
    if (std::strcmp(output.text, "race.example") || std::memcmp(output.text, profile.current_value, 128))
        return fail("trim and parsed copy");
    for (unsigned i = 15; i < 128; ++i)
        if (output.text[i]) return fail("bounded copy zero padding");
    char blank[] = " \t\r\n";
    Methods::set(&profile, nullptr, blank, false);
    if (output.text[0] || std::strcmp(profile.current_value, "race.example"))
        return fail("blank and unparsed input");
    char long_input[200];
    std::memset(long_input, 'x', sizeof(long_input));
    long_input[199] = 0;
    Methods::set(&profile, nullptr, long_input, true);
    for (unsigned i = 0; i < 127; ++i)
        if (output.text[i] != 'x') return fail("full 127-character prefix");
    if (output.text[127] || std::memcmp(output.text, profile.current_value, 128))
        return fail("forced terminator and parsed truncation");
    std::memset(profile.current_value, 'q', sizeof(profile.current_value));
    Methods::set(&profile, nullptr, nullptr, true);
    if (std::memcmp(output.text, profile.current_value, 128))
        return fail("null input with parsed destination");
    profile.destination = nullptr;
    Methods::set(&profile, nullptr, long_input, false);
    if (profile.current_value[0] != 'x') return fail("null destination without parsed copy");
    profile.destination = output.text;
    std::memset(output.text, 'd', sizeof(output.text));
    Methods::reset(&profile, nullptr);
    if (std::memcmp(output.text, profile.default_value, 128))
        return fail("full nonterminated default reset");
    std::memset(output.text, 'z', sizeof(output.text));
    if (Methods::equals(&profile, nullptr)) return fail("unequal default");
    Methods::restore(&profile, nullptr);
    if (std::memcmp(output.text, profile.default_value, 128) || !Methods::equals(&profile, nullptr))
        return fail("full nonterminated default restore");
    output.text[127] = 'e';
    if (Methods::equals(&profile, nullptr)) return fail("last-byte default comparison");
    char ignored[3] = {'a', 'b', 'c'};
    if (Methods::live(&profile, nullptr, ignored, 0) != output.text ||
        Methods::saved(&profile, nullptr, ignored, 1) != profile.default_value ||
        Methods::parsed(&profile, nullptr, ignored, 2) != profile.current_value ||
        ignored[0] != 'a' || ignored[1] != 'b' || ignored[2] != 'c')
        return fail("native string pointer identities");
    if (output.before != 0xA5 || output.after != 0x5A)
        return fail("128-byte destination guards");
    return true;
}

}
