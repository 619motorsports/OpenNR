#include "crt_formatted_output.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_formatted_output() {
    unsigned char saved_fpu[108];
    __asm { lea eax, saved_fpu
        fnsave [eax] }
    const DWORD saved_error = GetLastError();
    CrtFloatEntry saved_entries[6];
    std::memcpy(saved_entries, crt_float_entries_0075d468, sizeof(saved_entries));
    crt_install_float_entries_006c4e7a();
    assert(crt_float_entries_0075d468[0] == crt_float_entries_0075d468[5]);
    struct IntegerCase { const char* format; std::int32_t value; const char* expected; };
    const IntegerCase cases[] = {
        {"%d", -123, "-123"}, {"%d", INT32_MIN, "-2147483648"},
        {"%u", -1, "4294967295"}, {"%#x", 123, "0x7b"}, {"%#o", 8, "010"},
        {"%08d", -123, "-0000123"}, {"%-6d", 123, "123   "},
        {"%.5d", 12, "00012"}, {"%+d", 123, "+123"}, {"% 6d", 123, "   123"}
    };
    char storage[128];
    std::memset(storage, '!', sizeof(storage));
    char* text = storage + 1;
    for (const auto& item : cases) {
        const auto count = format_006c4f81(text, item.format, item.value);
        assert(count == static_cast<int>(std::strlen(item.expected)) && std::strcmp(text, item.expected) == 0);
        assert(storage[0] == '!' && storage[127] == '!');
    }
    assert(format_006c4f81(text, "%*.*d", 6, 4, 12) == 6 && std::strcmp(text, "  0012") == 0);
    assert(format_006c4f81(text, "%s", static_cast<const char*>(nullptr)) == 6 && std::strcmp(text, "(null)") == 0);
    assert(format_006c4f81(text, "Error starting %s", "tool.exe") == 23 && std::strcmp(text, "Error starting tool.exe") == 0);
    assert(format_006c4f81(text, "%S", L"wide") == 4 && std::strcmp(text, "wide") == 0);
    assert(format_006c4f81(text, "%I64u", UINT64_MAX) == 20);
    assert(std::strcmp(text, "18446744073709551615") == 0);
    assert(format_006c4f81(text, "%I64X", 0x123456789ABCDEF0ULL) == 16);
    assert(std::strcmp(text, "123456789ABCDEF0") == 0);
    assert(format_006c4f81(text, "%p", reinterpret_cast<void*>(0x1234)) == 8 && std::strcmp(text, "00001234") == 0);
    int written = -1;
    assert(format_006c4f81(text, "abc%n!", &written) == 4 && written == 3 && std::strcmp(text, "abc!") == 0);
    assert(format_006c4f81(text, "%.2f", 6.5) == 4 && std::strcmp(text, "6.50") == 0);
    assert(format_006c4f81(text, "%.3g", 6.5) == 3 && std::strcmp(text, "6.5") == 0);
    assert(format_006c4f81(text, "%E", 125.0) == 13 && std::strcmp(text, "1.250000E+002") == 0);
    assert(storage[0] == '!' && storage[127] == '!');
    std::uint32_t single = 0;
    std::uint64_t wide = 0;
    crt_float_assign_006cbd29(0, &single, "6.5");
    crt_float_assign_006cbd29(1, &wide, "125");
    assert(single == 0x40D00000 && wide == 0x405F400000000000ULL);
    std::memcpy(crt_float_entries_0075d468, saved_entries, sizeof(saved_entries));
    SetLastError(saved_error);
    __asm { lea eax, saved_fpu
        frstor [eax] }
}

}
