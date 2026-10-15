#include "rts_directory_operation.h"
#include "../menus/rts_streaming_source.h"

namespace nr::physics {
namespace {

std::uint32_t read_directory_word(std::uint32_t* frame, std::uint32_t index) {
    const auto address = reinterpret_cast<volatile std::uint32_t*>(frame)[index];
    return *reinterpret_cast<volatile std::uint32_t*>(address);
}

}

// rts.dll 10005290, 804 bytes. Case zero writes only the result BYTE. Other cases write a complete DWORD.
void __cdecl rts_directory_operation_10005290(std::int32_t* output, std::uint32_t* arguments) {
    const auto operation = reinterpret_cast<volatile std::uint32_t*>(arguments)[4];
    std::uint32_t result = 0;
    std::uint32_t first, second, third, fourth;
    switch (operation) {
    case 0:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005e50(first);
        break;
    case 1:
        first = read_directory_word(arguments, 0);
        result = static_cast<std::uint32_t>(rts_change_directory_direct_10007bb0(reinterpret_cast<const char*>(first)));
        break;
    case 2: result = rts_file_push_directory_direct_10007e60(); break;
    case 3: result = rts_file_pop_directory_direct_10007ea0(); break;
    case 4:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10006330(first);
        break;
    case 5:
        first = read_directory_word(arguments, 0);
        result = rts_file_get_failed_callback_direct_10006340(reinterpret_cast<RtsFailedLoadCallback*>(first));
        break;
    case 6:
        first = read_directory_word(arguments, 0);
        result = rts_profile_close_direct_10005640(reinterpret_cast<void*>(first));
        break;
    case 7:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005660(first, second);
        break;
    case 8:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005670(first, second);
        break;
    case 9:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005690(first);
        break;
    case 10:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_100056b0(first, second);
        break;
    case 11:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005800(first, second);
        break;
    case 12:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005830(first);
        break;
    case 13:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005850(first);
        break;
    case 14:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005870(first);
        break;
    case 15:
        first = read_directory_word(arguments, 0);
        result = rts_file_get_directory_direct_10005880(reinterpret_cast<char*>(first));
        break;
    case 16:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_100058a0(first);
        break;
    case 17:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_100058c0(first);
        break;
    case 18:
        first = read_directory_word(arguments, 0);
        result = rts_file_get_drive_direct_10005a40(reinterpret_cast<std::uint32_t*>(first));
        break;
    case 19:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005a60(first, second);
        break;
    case 20:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_file_open_direct_10005a70(reinterpret_cast<void**>(first), reinterpret_cast<const char*>(second));
        break;
    case 21:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005a80(first, second);
        break;
    case 22:
        fourth = read_directory_word(arguments, 3); third = read_directory_word(arguments, 2);
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005a90(first, second, third, fourth);
        break;
    case 23:
        third = read_directory_word(arguments, 2); second = read_directory_word(arguments, 1);
        first = read_directory_word(arguments, 0);
        result = rts_profile_read_direct_10005ab0(reinterpret_cast<void*>(first), reinterpret_cast<void*>(second), third);
        break;
    case 24:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005ad0(first, second);
        break;
    case 25:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005ae0(first, second);
        break;
    case 26:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = nr2003::menus::seek_stream_file_direct_10005af0(reinterpret_cast<void*>(first), second);
        break;
    case 27:
        first = read_directory_word(arguments, 0);
        result = rts_file_set_drive_direct_10005b00(first);
        break;
    case 28:
        first = read_directory_word(arguments, 0);
        result = rts_profile_size_direct_10005b20(reinterpret_cast<void*>(first));
        break;
    case 29:
        third = read_directory_word(arguments, 2); second = read_directory_word(arguments, 1);
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10005b30(first, second, third);
        break;
    case 30:
        second = read_directory_word(arguments, 1); first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10008360(first, second);
        break;
    case 31:
        first = read_directory_word(arguments, 0);
        result = rts_directory_raw_10008420(first);
        break;
    case 32:
        rts_directory_raw_10008430(); result = 1;
        break;
    }
    auto* destination = *reinterpret_cast<std::int32_t* volatile*>(&output);
    if (operation == 0) *reinterpret_cast<volatile std::uint8_t*>(destination) = static_cast<std::uint8_t>(result);
    else *reinterpret_cast<volatile std::uint32_t*>(destination) = result;
}

}
