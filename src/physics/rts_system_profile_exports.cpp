#include "rts_archive_lifecycle.h"
#include "rts_custom_memory.h"
#include "rts_profile_native_error.h"

#include <windows.h>

namespace nr::physics {

std::uint32_t __cdecl rts_driver_request_10001030(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

extern "C" {
extern volatile std::uint8_t rts_additional_setup_1003bd24;
extern volatile std::uint32_t rts_request_result_1003bd28;
extern volatile std::uint16_t rts_request_low_1003bd28;
extern volatile std::uint16_t rts_request_high_1003bd2a;
extern volatile std::uint8_t rts_request_high_byte_1003bd2a;
extern volatile std::uint8_t rts_request_disabled_1003bd2c;
extern char rts_confidentiality_text_1003bd2d[];
extern char rts_system_probe_name_1002b21c[];
}

namespace {

// 100042D0: a skipped request leaves both response words unchanged.
void request(std::uint16_t a, std::uint16_t b, std::uint16_t c, std::uint16_t d) {
    if (rts_request_disabled_1003bd2c != 0) return;
    const auto result = rts_driver_request_10001030(a, b, c, d);
    rts_request_low_1003bd28 = static_cast<std::uint16_t>(result);
    rts_request_high_1003bd2a = static_cast<std::uint16_t>(result >> 16);
}

// 100043B0: only the low 16 bits of the rotated word reach the driver.
std::uint16_t rotate_word(std::uint32_t word, unsigned count) {
    return static_cast<std::uint16_t>((word << count) | (word >> (16 - count)));
}

// 100044A0 calls 10004430 and conditionally tail-calls 10004450.
void prepare_request() {
    request(2, 0xb4eb, 0x4b4d, 0xd35a);
    if (rts_additional_setup_1003bd24 != 0) request(5, 0xbf0b, 0x9f10, 0x6589);
}

struct Date {
    int month;
    int day;
    int year;
};

void unpack_date(Date& date, std::uint16_t word) {
    date.year = 1990 + (word >> 9);
    date.month = (word >> 5) & 15;
    date.day = word & 31;
}

// 10004AC0.
void request_date(Date& date) {
    prepare_request();
    request(8, 0, 0, 0);
    unpack_date(date, static_cast<std::uint16_t>(rts_request_result_1003bd28));
}

// 10004B10. The public caller supplies scratch for all three outputs.
int set_defaults(Date& date, Date& other_date, std::uint16_t& code) {
    code = 0;
    date = {};
    other_date = {};
    prepare_request();
    request(9, 0, 0, 0);
    const auto response = rts_request_high_1003bd2a;
    switch (response) {
    case 0xfffa: return 11;
    case 0xfffb: return 10;
    case 0xfffc: return 9;
    case 0xfffd:
        request_date(other_date);
        return 8;
    case 0xfffe:
        request_date(other_date);
        return 7;
    default:
        const auto packed_date = static_cast<std::uint16_t>(rts_request_result_1003bd28);
        code = response;
        unpack_date(date, packed_date);
        request_date(other_date);
        return 0;
    }
}
}

// 100042B0 loads the binary64 value at 10025248.
double __cdecl rts_seconds_past_expiration_100042b0() {
    return -1.0;
}

const char* __cdecl rts_confidentiality_message_100042c0() {
    return rts_confidentiality_text_1003bd2d;
}

// 10004C00 jumps to 100043E0. The Windows directory call's result is not tested.
bool __cdecl rts_sys_proc_check_10004c00() {
    char directory[264];
    GetSystemDirectoryA(directory, 261);
    return rts_memory_change_directory_10007ee0(directory) != 0 &&
        static_cast<std::uint8_t>(rts_file_exists_10005e80(rts_system_probe_name_1002b21c)) != 0;
}

// 10004C10 jumps to 10004470.
void __cdecl rts_sys_proc_init_10004c10() {
    rts_request_disabled_1003bd2c = 0;
    rts_additional_setup_1003bd24 = 0;
}

// 10004C20 jumps to 10004480, which passes zero to 10004320.
std::uint16_t __cdecl rts_sys_proc_begin_10004c20() {
    if (rts_request_disabled_1003bd2c != 0) return 0;
    request(1, 0xd128, 0x556d, 0x4dff);
    const auto low = static_cast<std::uint16_t>(rts_request_result_1003bd28);
    const auto high = rts_request_high_1003bd2a;
    const auto rotated_high = rotate_word(high, low & 15u);
    const auto next_low = rts_request_low_1003bd28;
    const auto next_high = rts_request_high_byte_1003bd2a;
    const auto rotated_low = rotate_word(next_low, next_high & 7u);
    request(static_cast<std::uint16_t>(rotated_low ^ high ^ 0xd35au), rotated_high,
        static_cast<std::uint16_t>(low ^ high), 0);
    if (rts_request_low_1003bd28 == 0x5729) return rts_request_high_1003bd2a;
    rts_request_high_1003bd2a = 0;
    return 0;
}

int __cdecl rts_sys_proc_set_defaults_10004c30() {
    Date date;
    Date other_date;
    std::uint16_t code;
    return set_defaults(date, other_date, code);
}

// ECX supplies this. EDX is unused and the callee pops the text argument.
std::uint8_t* __fastcall rts_err_startup_construct_10004c80(std::uint8_t* self, void*, const char*) {
    return self;
}

}

namespace nr2003::network {

// These entries use the filename field of the existing native ProgramProfile receiver.
const char* __fastcall rts_program_profile_get_file_name_10004c50(std::uint8_t* self, void*) {
    return reinterpret_cast<const char*>(self + 4);
}

void __fastcall rts_program_profile_set_file_name_10004c60(std::uint8_t* self, void*, const char* name) {
    nr::physics::rts_strncpy(reinterpret_cast<char*>(self + 4), name, 256);
}

}
