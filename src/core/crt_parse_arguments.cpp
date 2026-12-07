#include "crt_arguments.h"

namespace nr2003::core {

// Portable VC6 parse_cmdline equivalent for NR2003.exe 006D08BA.
void __cdecl crt_parse_arguments_006d08ba(const char* cmd, char** argv, char* args,
                                          std::int32_t* numargs, std::int32_t* numchars) {
    const auto is_lead = [](char c) {
        return (crt_multibyte_type_00faea40[static_cast<unsigned char>(c) + 1] & 4) != 0;
    };

    *numchars = 0;
    *numargs = 1;

    const char* p = cmd;
    if (argv) *argv++ = args;

    // Parse program name (argv[0])
    if (*p == '"') {
        ++p;
        while (*p && *p != '"') {
            if (is_lead(*p)) {
                ++(*numchars);
                if (args) *args++ = *p;
                ++p;
                if (!*p) break;
            }
            ++(*numchars);
            if (args) *args++ = *p;
            ++p;
        }
        ++(*numchars);
        if (args) *args++ = '\0';
        if (*p == '"') ++p;
    } else {
        char c;
        do {
            ++(*numchars);
            if (args) *args++ = *p;
            c = *p++;
            if (is_lead(c) && *p) {
                ++(*numchars);
                if (args) *args++ = *p;
                ++p;
            }
        } while (c != ' ' && c != '\t' && c != '\0');
        if (c == '\0') {
            --p;
        } else if (args) {
            *(args - 1) = '\0';
        }
    }

    bool inquote = false;
    for (;;) {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') break;

        if (argv) *argv++ = args;
        ++(*numargs);

        for (;;) {
            bool copychar = true;
            std::uint32_t numslash = 0;
            while (*p == '\\') {
                ++p;
                ++numslash;
            }
            if (*p == '"') {
                if ((numslash & 1u) == 0) {
                    if (inquote && p[1] == '"') {
                        ++p;
                    } else {
                        copychar = false;
                    }
                    inquote = !inquote;
                }
                numslash >>= 1;
            }
            while (numslash--) {
                if (args) *args++ = '\\';
                ++(*numchars);
            }
            if (*p == '\0' || (!inquote && (*p == ' ' || *p == '\t'))) break;
            if (copychar) {
                if (args) {
                    if (is_lead(*p)) {
                        *args++ = *p++;
                        ++(*numchars);
                    }
                    *args++ = *p;
                } else if (is_lead(*p)) {
                    ++p;
                    ++(*numchars);
                }
                ++(*numchars);
            }
            ++p;
        }
        if (args) *args++ = '\0';
        ++(*numchars);
    }

    if (argv) *argv = nullptr;
    ++(*numargs);
}

}
