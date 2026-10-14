#include "crt_float_producer.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_float_producer() {
    unsigned char saved_fpu[108];
    __asm { lea eax, saved_fpu
        fnsave [eax] }
    struct ParseCase { const char* text; std::uint64_t bits; unsigned consumed; };
    const ParseCase cases[] = {
        {"0!", 0, 1}, {"1!", 0x3FF0000000000000ULL, 1},
        {"-1!", 0xBFF0000000000000ULL, 2}, {"6.5!", 0x401A000000000000ULL, 3},
        {"125!", 0x405F400000000000ULL, 3}, {"0.125!", 0x3FC0000000000000ULL, 5},
        {" \t+1.25e2!", 0x405F400000000000ULL, 9}, {"1e-3!", 0x3F50624DD2F1A9FCULL, 4}
    };
    for (const auto& item : cases) {
        unsigned char record[14];
        std::memset(record, 0x5A, sizeof(record));
        const char* end = nullptr;
        assert(crt_scan_extended_006d86e7(record + 1, &end, item.text, 0, 0, 0, 0) == 0);
        assert(end == item.text + item.consumed && record[0] == 0x5A && record[13] == 0x5A);
        double value;
        crt_extended_to_double_006d6e5b(record + 1, &value);
        std::uint64_t bits;
        std::memcpy(&bits, &value, sizeof(bits));
        assert(bits == item.bits);
        crt_scan_double_006d6f01(&value, item.text);
        std::memcpy(&bits, &value, sizeof(bits));
        assert(bits == item.bits);
    }
    unsigned char empty[12];
    const char no_digits[] = "xyz";
    const char* end = nullptr;
    assert(crt_scan_extended_006d86e7(empty, &end, no_digits, 0, 0, 0, 0) == 4);
    assert(end == no_digits);
    struct FormatCase { std::uint64_t bits; const char* fixed; const char* exponential; };
    const FormatCase formats[] = {
        {0x3FF0000000000000ULL, "1.000", "1.00e+000"},
        {0xBFF0000000000000ULL, "-1.000", "-1.00e+000"},
        {0x401A000000000000ULL, "6.500", "6.50e+000"},
        {0x405F400000000000ULL, "125.000", "1.25e+002"},
        {0x3FC0000000000000ULL, "0.125", "1.25e-001"}
    };
    for (const auto& item : formats) {
        double value;
        std::memcpy(&value, &item.bits, sizeof(value));
        char text[80];
        std::memset(text, '!', sizeof(text));
        crt_float_convert_006cc019(&value, text + 1, 'f', 3, 0);
        assert(std::strcmp(text + 1, item.fixed) == 0 && text[0] == '!' && text[79] == '!');
        crt_float_convert_006cc019(&value, text + 1, 'e', 2, 0);
        assert(std::strcmp(text + 1, item.exponential) == 0 && text[0] == '!' && text[79] == '!');
    }
    __asm { lea eax, saved_fpu
        frstor [eax] }
}

}
