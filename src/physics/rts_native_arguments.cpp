#include "rts_native_crt_startup.h"

namespace nr::physics {

// rts.dll 0x1001c23e, 153 bytes (_setargv). Both passes use the actual multibyte classification table.
void __cdecl rts_setargv() {
    if (rts_mbctable_initialized == 0) rts_initmbctable();
    GetModuleFileNameA(nullptr, rts_module_filename, 260);
    const auto* command = reinterpret_cast<const std::uint8_t*>(rts_acmdln);
    rts_pgmptr = rts_module_filename;
    const auto* input = reinterpret_cast<const std::uint8_t*>(rts_module_filename);
    if (*reinterpret_cast<const volatile std::uint8_t*>(command) != 0) input = command;
    std::int32_t arguments;
    std::int32_t characters;
    rts_parse_cmdline(input, nullptr, nullptr, &arguments, &characters);
    const auto size = static_cast<std::uint32_t>(characters) + static_cast<std::uint32_t>(arguments) * 4;
    auto** result = static_cast<char**>(rts_profile_crt_malloc_100191be(size));
    if (result == nullptr) rts_profile_crt_fatal_10017da5(8);
    auto* text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(result) +
                                       static_cast<std::uint32_t>(arguments) * 4);
    rts_parse_cmdline(input, result, text, &arguments, &characters);
    rts_argv = result;
    rts_argc = static_cast<std::int32_t>(static_cast<std::uint32_t>(arguments) - 1);
}

// rts.dll 0x1001c2d7, 436 bytes (parse_cmdline). The quoted-program count pass retains its original lead-byte advance.
void __cdecl rts_parse_cmdline(const std::uint8_t* command, char** argv, char* destination,
                               std::int32_t* argument_count, std::int32_t* character_count) {
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(command);
    auto* output = reinterpret_cast<volatile std::uint8_t*>(destination);
    auto* arguments = reinterpret_cast<volatile std::uint32_t*>(argument_count);
    auto* characters = reinterpret_cast<volatile std::uint32_t*>(character_count);
    auto* pointers = reinterpret_cast<char* volatile*>(argv);
    *characters &= 0;
    *arguments = 1;
    if (pointers != nullptr) {
        *pointers++ = const_cast<char*>(reinterpret_cast<const volatile char*>(output));
    }
    if (*input == '"') {
        for (;;) {
            const auto byte = input[1];
            ++input;
            if (byte == '"' || byte == 0) break;
            if ((reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[byte + 1] & 4) != 0) {
                ++*characters;
                if (output != nullptr) {
                    *output++ = *input;
                    ++input;
                }
            }
            ++*characters;
            if (output != nullptr) *output++ = *input;
        }
        ++*characters;
        if (output != nullptr) {
            *output &= 0;
            ++output;
        }
        if (*input == '"') ++input;
    } else {
        for (;;) {
            ++*characters;
            if (output != nullptr) *output++ = *input;
            const auto byte = *input++;
            if ((reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[byte + 1] & 4) != 0) {
                ++*characters;
                if (output != nullptr) *output++ = *input;
                ++input;
            }
            if (byte == ' ' || byte == 0 || byte == '\t') {
                if (byte == 0) --input;
                else if (output != nullptr) output[-1] &= 0;
                break;
            }
        }
    }
    bool quoted = false;
    while (*input != 0) {
        for (;;) {
            const auto byte = *input;
            if (byte != ' ' && byte != '\t') break;
            ++input;
        }
        if (*input == 0) break;
        if (pointers != nullptr) *pointers++ = const_cast<char*>(reinterpret_cast<const volatile char*>(output));
        ++*arguments;
        for (;;) {
            bool copy = true;
            std::uint32_t slashes = 0;
            while (*input == '\\') {
                ++input;
                ++slashes;
            }
            if (*input == '"') {
                if ((slashes & 1) == 0) {
                    if (quoted && input[1] == '"') ++input;
                    else copy = false;
                    quoted = !quoted;
                }
                slashes >>= 1;
            }
            while (slashes != 0) {
                if (output != nullptr) *output++ = '\\';
                ++*characters;
                --slashes;
            }
            const auto byte = *input;
            if (byte == 0 || (!quoted && (byte == ' ' || byte == '\t'))) break;
            if (copy) {
                if (output != nullptr) {
                    if ((reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[byte + 1] & 4) != 0) {
                        *output++ = byte;
                        ++input;
                        ++*characters;
                    }
                    *output++ = *input;
                } else if ((reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[byte + 1] & 4) != 0) {
                    ++input;
                    ++*characters;
                }
                ++*characters;
            }
            ++input;
        }
        if (output != nullptr) {
            *output &= 0;
            ++output;
        }
        ++*characters;
    }
    if (pointers != nullptr) *reinterpret_cast<volatile std::uint32_t*>(pointers) &= 0;
    ++*arguments;
}

}
