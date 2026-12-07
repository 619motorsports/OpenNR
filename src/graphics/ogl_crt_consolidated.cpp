#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#include "ogl_crt_error.h"
#include "ogl_crt_stream.h"
#include "ogl_crt_lowio.h"
#include "ogl_crt_output.h"
#include "ogl_crt_input.h"
#include "ogl_space_bridge_10059edb.h"
#include "ogl_integer_runtime.h"
#include "ogl_text_wrappers.h"
#include "ogl_fp_startup.h"
#include "ogl_float_conversion.h"
#include "../core/crt_scan.h"
#include "../core/crt_c_initializers.h"
#include <cstring>
#include <cstdarg>
#include "ogl_crt_format.h"
#include "ogl_crt_tls.h"
#include <initializer_list>
#include "ogl_crt_dispatcher.h"

// === src/graphics/ogl_crt_error.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005A5BA, 48 bytes.
void __cdecl ogl_amsg_exit_1005a5ba(std::int32_t code) {
    if (ogl_error_mode_1017a9d4 == 1 ||
        (ogl_error_mode_1017a9d4 == 0 && ogl_application_type_1017a9d8 == 1))
        ogl_error_banner_1005f528();
    ogl_write_runtime_error_1005f561(static_cast<std::uint32_t>(code));
    ogl_error_exit_100727f0(255);
    __assume(0);
}

// rend_ogl.dll 1005F528, 57 bytes.
void __cdecl ogl_error_banner_1005f528() {
    if (ogl_error_mode_1017a9d4 == 1 ||
        (ogl_error_mode_1017a9d4 == 0 && ogl_application_type_1017a9d8 == 1)) {
        ogl_write_runtime_error_1005f561(252);
        if (ogl_error_hook_1017ab50) ogl_error_hook_1017ab50();
        ogl_write_runtime_error_1005f561(255);
    }
}

// rend_ogl.dll 1005F561, 339 bytes.
void __cdecl ogl_write_runtime_error_1005f561(std::uint32_t code) {
    unsigned index = 0;
    do {
        if (code == ogl_error_messages_10072e38[index].code) break;
        ++index;
    } while (index < 18);
    const auto selected_code = index == 18 ? static_cast<std::uint32_t>(ogl_double_descriptor_10072ec8.fields[0]) :
        ogl_error_messages_10072e38[index].code;
    if (code != selected_code) return;
    // The original final comparison reaches adjacent conversion parameters.
    const auto message = [index]() -> const char* {
        return index == 18 ? reinterpret_cast<const char*>(static_cast<std::uint32_t>(ogl_double_descriptor_10072ec8.fields[1])) :
            ogl_error_messages_10072e38[index].message;
    };
    if (ogl_error_mode_1017a9d4 == 1 ||
        (ogl_error_mode_1017a9d4 == 0 && ogl_application_type_1017a9d8 == 1)) {
        const auto length = ogl_strlen_1005d2d0(message());
        const auto buffer = message();
        const auto handle = GetStdHandle(STD_ERROR_HANDLE);
        WriteFile(handle, buffer, length, reinterpret_cast<DWORD*>(&code), nullptr);
    } else if (code != 252) {
        char path[260];
        char text[160];
        if (!GetModuleFileNameA(nullptr, path, 260))
            ogl_strcpy_1005fed0(path, ogl_unknown_program_10067978);
        char* displayed = path;
        if (ogl_strlen_1005d2d0(path) + 1 > 60) {
            displayed = path + ogl_strlen_1005d2d0(path) - 59;
            ogl_strncpy_10059c00(displayed, ogl_ellipsis_10067974, 3);
        }
        ogl_strcpy_1005fed0(text, ogl_error_prefix_10067958);
        ogl_strcat_1005fee0(text, displayed);
        ogl_strcat_1005fee0(text, ogl_error_separator_10067954);
        ogl_strcat_1005fee0(text, message());
        ogl_runtime_message_box_100631ab(text, ogl_runtime_title_1006792c, 0x12010);
    }
}

// rend_ogl.dll 100631AB, 137 bytes.
int __cdecl ogl_runtime_message_box_100631ab(const char* text, const char* title, std::uint32_t flags) {
    if (!ogl_message_box_1017ab68) {
        const auto module = LoadLibraryA(ogl_user32_name_100679ec);
        if (!module) return 0;
        ogl_message_box_1017ab68 = reinterpret_cast<OglMessageBox>(GetProcAddress(module, ogl_message_box_name_100679e0));
        if (!ogl_message_box_1017ab68) return 0;
        ogl_active_window_1017ab6c = reinterpret_cast<OglActiveWindow>(GetProcAddress(module, ogl_window_name_100679d0));
        ogl_active_popup_1017ab70 = reinterpret_cast<OglActivePopup>(GetProcAddress(module, ogl_popup_name_100679bc));
    }
    HWND owner = nullptr;
    if (ogl_active_window_1017ab6c) {
        owner = ogl_active_window_1017ab6c();
        if (owner && ogl_active_popup_1017ab70) owner = ogl_active_popup_1017ab70(owner);
    }
    return ogl_message_box_1017ab68(owner, text, title, flags);
}

}

// === src/graphics/ogl_crt_error_data.cpp ===
namespace nr::graphics {

extern const char ogl_error_10067904[37] = "R6002\r\n- floating point not loaded\r\n";
extern const char ogl_error_100678d8[42] = "R6008\r\n- not enough space for arguments\r\n";
extern const char ogl_error_100678ac[44] = "R6009\r\n- not enough space for environment\r\n";
extern const char ogl_error_10067888[33] = "\r\nabnormal program termination\r\n";
extern const char ogl_error_1006785c[44] = "R6016\r\n- not enough space for thread data\r\n";
extern const char ogl_error_1006782c[45] = "R6017\r\n- unexpected multithread lock error\r\n";
extern const char ogl_error_10067808[33] = "R6018\r\n- unexpected heap error\r\n";
extern const char ogl_error_100677dc[41] = "R6019\r\n- unable to open console device\r\n";
extern const char ogl_error_100677a4[53] = "R6024\r\n- not enough space for _onexit/atexit table\r\n";
extern const char ogl_error_1006777c[38] = "R6025\r\n- pure virtual function call\r\n";
extern const char ogl_error_10067744[53] = "R6026\r\n- not enough space for stdio initialization\r\n";
extern const char ogl_error_1006770c[53] = "R6027\r\n- not enough space for lowio initialization\r\n";
extern const char ogl_error_100676e4[37] = "R6028\r\n- unable to initialize heap\r\n";
extern const char ogl_error_100676d4[15] = "DOMAIN error\r\n";
extern const char ogl_error_100676c4[13] = "SING error\r\n";
extern const char ogl_error_100676b4[14] = "TLOSS error\r\n";
extern const char ogl_error_100676b0[3] = "\r\n";
extern const char ogl_error_100676a0[15] = "runtime error ";
volatile OglRuntimeError ogl_error_messages_10072e38[18] = {
    {2, ogl_error_10067904}, {8, ogl_error_100678d8}, {9, ogl_error_100678ac},
    {10, ogl_error_10067888}, {16, ogl_error_1006785c}, {17, ogl_error_1006782c},
    {18, ogl_error_10067808}, {19, ogl_error_100677dc}, {24, ogl_error_100677a4},
    {25, ogl_error_1006777c}, {26, ogl_error_10067744}, {27, ogl_error_1006770c},
    {28, ogl_error_100676e4}, {120, ogl_error_100676d4}, {121, ogl_error_100676c4},
    {122, ogl_error_100676b4}, {252, ogl_error_100676b0}, {255, ogl_error_100676a0}
};
const char ogl_runtime_title_1006792c[37] = "Microsoft Visual C++ Runtime Library";
const char ogl_error_separator_10067954[3] = "\n\n";
const char ogl_error_prefix_10067958[26] = "Runtime Error!\n\nProgram: ";
const char ogl_ellipsis_10067974[4] = "...";
const char ogl_unknown_program_10067978[23] = "<program name unknown>";
const char ogl_popup_name_100679bc[19] = "GetLastActivePopup";
const char ogl_window_name_100679d0[16] = "GetActiveWindow";
const char ogl_message_box_name_100679e0[12] = "MessageBoxA";
const char ogl_user32_name_100679ec[11] = "user32.dll";
NR_ASSERT_LAYOUT_32((sizeof(OglRuntimeError) == 8), "");

}

// === src/graphics/ogl_crt_error_state.cpp ===
namespace nr::graphics {

std::int32_t ogl_error_mode_1017a9d4;
std::int32_t ogl_application_type_1017a9d8;
OglExitCallback ogl_error_hook_1017ab50;
void (__cdecl* ogl_error_exit_100727f0)(std::uint32_t) = ogl_quick_exit_10059969;
std::uint8_t ogl_exit_returns_1017a9b8;
std::int32_t ogl_exit_in_progress_1017a9bc;
std::int32_t ogl_exit_complete_1017a9c0;
OglExitCallback* ogl_exit_list_begin_10195530;
OglExitCallback* ogl_exit_list_current_1019552c;
OglExitCallback ogl_preterminators_1006a310[2] = {
    nullptr, reinterpret_cast<OglExitCallback>(ogl_stdio_termination_10059b3e)
};
OglExitCallback ogl_terminators_1006a31c[1] = { nullptr };
OglMessageBox ogl_message_box_1017ab68;
OglActiveWindow ogl_active_window_1017ab6c;
OglActivePopup ogl_active_popup_1017ab70;

}

// === src/graphics/ogl_crt_terminate.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10059969, 17 bytes.
void __cdecl ogl_quick_exit_10059969(std::uint32_t code) {
    ogl_doexit_10059989(code, 1, 0);
}

// rend_ogl.dll 10059989, 163 bytes.
void __cdecl ogl_doexit_10059989(std::uint32_t code, std::int32_t quick, std::int32_t returns) {
    lock_ogl_exit_list_10059a2e();
    if (ogl_exit_complete_1017a9c0 == 1) TerminateProcess(GetCurrentProcess(), code);
    ogl_exit_in_progress_1017a9bc = 1;
    ogl_exit_returns_1017a9b8 = static_cast<std::uint8_t>(returns);
    if (!quick) {
        if (ogl_exit_list_begin_10195530) {
            auto cursor = reinterpret_cast<std::uintptr_t>(ogl_exit_list_current_1019552c) - 4;
            while (cursor >= reinterpret_cast<std::uintptr_t>(ogl_exit_list_begin_10195530)) {
                const auto callback = *reinterpret_cast<OglExitCallback*>(cursor);
                if (callback) callback();
                cursor -= 4;
            }
        }
        ogl_call_initializers_10059a40(ogl_preterminators_1006a310, ogl_preterminators_1006a310 + 2);
    }
    ogl_call_initializers_10059a40(ogl_terminators_1006a31c, ogl_terminators_1006a31c + 1);
    if (!returns) {
        ogl_exit_complete_1017a9c0 = 1;
        ExitProcess(code);
    }
    unlock_ogl_exit_list_10059a37();
}

// rend_ogl.dll 10059A40, 26 bytes.
void __cdecl ogl_call_initializers_10059a40(OglExitCallback* first, OglExitCallback* last) {
    while (first < last) {
        if (*first) (*first)();
        ++first;
    }
}

// rend_ogl.dll 10059B3E..10059B51, 20 bytes. The tail target is separate.
std::int32_t __cdecl ogl_stdio_termination_10059b3e() {
    const auto result = ogl_flush_all_1005c575();
    if (ogl_exit_returns_1017a9b8) return ogl_close_all_1005c46a();
    return result;
}

}

// === src/graphics/ogl_crt_stream_data.cpp ===
namespace nr::graphics {

char ogl_input_buffer_10194520[4096]{};
OglCrtStream* volatile* volatile ogl_stream_table_1019450c;
volatile std::int32_t ogl_stream_count_10195520;
OglCrtStream ogl_static_streams_100724d8[20] = {
    {ogl_input_buffer_10194520, 0, ogl_input_buffer_10194520, 0x101, 0, 0, 0x1000, nullptr},
    {nullptr, 0, nullptr, 2, 1, 0, 0, nullptr},
    {nullptr, 0, nullptr, 2, 2, 0, 0, nullptr}
};

}

// === src/graphics/ogl_crt_stream_locks.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10059B52, 47 bytes.
void __cdecl ogl_lock_stream_10059b52(OglCrtStream* stream) {
    const auto address = reinterpret_cast<std::uintptr_t>(stream);
    const auto first = reinterpret_cast<std::uintptr_t>(ogl_static_streams_100724d8);
    if (address >= first && address <= first + 0x260) {
        lock_ogl_locale_1005b7e6(static_cast<std::int32_t>((address - first) >> 5) + 0x1c);
        return;
    }
    EnterCriticalSection(ogl_stream_lock_address(stream));
}

// rend_ogl.dll 10059BA4, 47 bytes.
void __cdecl ogl_unlock_stream_10059ba4(OglCrtStream* stream) {
    const auto address = reinterpret_cast<std::uintptr_t>(stream);
    const auto first = reinterpret_cast<std::uintptr_t>(ogl_static_streams_100724d8);
    if (address >= first && address <= first + 0x260) {
        unlock_ogl_locale_1005b847(static_cast<std::int32_t>((address - first) >> 5) + 0x1c);
        return;
    }
    LeaveCriticalSection(ogl_stream_lock_address(stream));
}

// rend_ogl.dll 10059B81, 35 bytes.
void __cdecl ogl_lock_stream_index_10059b81(std::int32_t index, OglCrtStream* stream) {
    if (index < 20) { lock_ogl_locale_1005b7e6(index + 0x1c); return; }
    EnterCriticalSection(ogl_stream_lock_address(stream));
}

// rend_ogl.dll 10059BD3, 35 bytes.
void __cdecl ogl_unlock_stream_index_10059bd3(std::int32_t index, OglCrtStream* stream) {
    if (index < 20) { unlock_ogl_locale_1005b847(index + 0x1c); return; }
    LeaveCriticalSection(ogl_stream_lock_address(stream));
}

}

// === src/graphics/ogl_crt_stream_flush.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005C575, 9 bytes.
std::int32_t __cdecl ogl_flush_all_1005c575() {
    return ogl_flush_stream_table_1005c57e(1);
}

// rend_ogl.dll 1005C57E, 164 bytes.
std::int32_t __cdecl ogl_flush_stream_table_1005c57e(std::int32_t mode) {
    std::int32_t successful = 0;
    std::int32_t result = 0;
    lock_ogl_locale_1005b7e6(2);
    for (std::int32_t index = 0; index < ogl_stream_count_10195520; ++index) {
        auto stream = ogl_stream_table_1019450c[index];
        if (!stream || !(ogl_stream_flag_byte(stream) & 0x83)) continue;
        ogl_lock_stream_index_10059b81(index, stream);
        stream = ogl_stream_table_1019450c[index];
        const auto flags = stream->flags;
        if (flags & 0x83) {
            if (mode == 1) {
                if (ogl_flush_stream_1005c4eb(stream) != -1) ++successful;
            } else if (mode == 0 && (flags & 2)) {
                if (ogl_flush_stream_1005c4eb(stream) == -1) result = -1;
            }
        }
        ogl_unlock_stream_index_10059bd3(index, ogl_stream_table_1019450c[index]);
    }
    unlock_ogl_locale_1005b847(2);
    return mode == 1 ? successful : result;
}

// rend_ogl.dll 1005C4EB, 46 bytes.
std::int32_t __cdecl ogl_flush_stream_1005c4eb(OglCrtStream* stream) {
    if (ogl_flush_stream_buffer_1005c519(stream)) return -1;
    if (ogl_stream_flag_byte(stream, 1) & 0x40)
        return ogl_commit_descriptor_10061ec2(static_cast<std::uint32_t>(stream->descriptor)) ? -1 : 0;
    return 0;
}

// rend_ogl.dll 1005C519, 92 bytes.
std::int32_t __cdecl ogl_flush_stream_buffer_1005c519(OglCrtStream* stream) {
    std::int32_t result = 0;
    const auto flags = stream->flags;
    if ((flags & 3) == 2 && (flags & 0x108)) {
        const auto base = stream->base;
        const auto amount = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(stream->cursor) -
            reinterpret_cast<std::uintptr_t>(base));
        if (amount > 0) {
            const auto written = ogl_write_descriptor_10061f55(static_cast<std::uint32_t>(stream->descriptor),
                base, static_cast<std::uint32_t>(amount));
            if (written == amount) {
                const auto current_flags = stream->flags;
                if (current_flags & 0x80) stream->flags = current_flags & ~2u;
            } else {
                stream->flags |= 0x20;
                result = -1;
            }
        }
    }
    const auto base = stream->base;
    stream->count &= 0;
    stream->cursor = base;
    return result;
}

}

// === src/graphics/ogl_crt_stream_close.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005C46A, 129 bytes.
std::int32_t __cdecl ogl_close_all_1005c46a() {
    std::int32_t successful = 0;
    lock_ogl_locale_1005b7e6(2);
    for (std::int32_t index = 3; index < ogl_stream_count_10195520; ++index) {
        auto stream = ogl_stream_table_1019450c[index];
        if (!stream) continue;
        if ((ogl_stream_flag_byte(stream) & 0x83) && ogl_close_stream_10061e45(stream) != -1) ++successful;
        if (index >= 20) {
            DeleteCriticalSection(ogl_stream_lock_address(ogl_stream_table_1019450c[index]));
            free_ogl_crt_heap_100618c5(ogl_stream_table_1019450c[index]);
            *reinterpret_cast<volatile std::uintptr_t*>(&ogl_stream_table_1019450c[index]) &= 0;
        }
    }
    unlock_ogl_locale_1005b847(2);
    return successful;
}

// rend_ogl.dll 10061E45, 49 bytes.
std::int32_t __cdecl ogl_close_stream_10061e45(OglCrtStream* stream) {
    if (ogl_stream_flag_byte(stream) & 0x40) {
        stream->flags &= 0;
        return -1;
    }
    ogl_lock_stream_10059b52(stream);
    const auto result = ogl_fclose_lk_10061e76(stream);
    ogl_unlock_stream_10059ba4(stream);
    return result;
}

// rend_ogl.dll 10061E76, 76 bytes.
std::int32_t __cdecl ogl_fclose_lk_10061e76(OglCrtStream* stream) {
    std::int32_t result = -1;
    if (ogl_stream_flag_byte(stream) & 0x83) {
        result = ogl_flush_stream_buffer_1005c519(stream);
        ogl_free_stream_buffer_10063997(stream);
        if (ogl_close_descriptor_100638b7(static_cast<std::uint32_t>(stream->descriptor)) < 0) result = -1;
        else {
            const auto name = stream->temporary_name;
            if (name) {
                free_ogl_crt_heap_100618c5(name);
                stream->temporary_name = nullptr;
            }
        }
    }
    stream->flags &= 0;
    return result;
}

// rend_ogl.dll 10063997, 43 bytes.
void __cdecl ogl_free_stream_buffer_10063997(OglCrtStream* stream) {
    const auto flags = stream->flags;
    if ((flags & 0x83) && (flags & 8)) {
        free_ogl_crt_heap_100618c5(stream->base);
        *reinterpret_cast<volatile std::uint16_t*>(&stream->flags) &= 0xfbf7;
        stream->cursor = nullptr;
        stream->base = nullptr;
        stream->count = 0;
    }
}

}

// === src/graphics/ogl_crt_lowio_data.cpp ===
namespace nr::graphics {

OglDescriptorEntry* volatile ogl_descriptor_blocks_10194400[64]{};
volatile std::uint32_t ogl_descriptor_limit_10194500;
OglDescriptorEntry ogl_bad_descriptor_10072968{INVALID_HANDLE_VALUE, 0, 10, {}, 0, {}};
volatile OglWin32Error ogl_win32_errors_10074f40[45] = {
    {1, 22}, {2, 2}, {3, 2}, {4, 24}, {5, 13}, {6, 9}, {7, 12}, {8, 12}, {9, 12},
    {10, 7}, {11, 8}, {12, 22}, {13, 22}, {15, 2}, {16, 13}, {17, 18}, {18, 2},
    {33, 13}, {53, 2}, {65, 13}, {67, 2}, {80, 17}, {82, 13}, {83, 13}, {87, 22},
    {89, 11}, {108, 13}, {109, 32}, {112, 28}, {114, 9}, {6, 22}, {128, 10},
    {129, 10}, {130, 9}, {131, 22}, {132, 13}, {145, 41}, {158, 13}, {161, 2},
    {164, 11}, {167, 13}, {183, 17}, {206, 2}, {215, 11}, {1816, 12}
};

}

// === src/graphics/ogl_crt_lowio_error.cpp ===
namespace nr::graphics {

// rend_ogl.dll 100626BE, 9 bytes; calls the actual module TLS producer.
volatile std::uint32_t* __cdecl ogl_os_error_pointer_100626be() {
    return reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(get_ogl_thread_state_1005ed6f()) + 12);
}

// rend_ogl.dll 10062642, 115 bytes.
void __cdecl ogl_map_os_error_10062642(std::uint32_t windows_error) {
    *ogl_os_error_pointer_100626be() = windows_error;
    for (unsigned index = 0; index < 45; ++index) {
        if (windows_error == ogl_win32_errors_10074f40[index].windows_error) {
            volatile auto* error = ogl_error_pointer_100626b5();
            *error = ogl_win32_errors_10074f40[index].runtime_error;
            return;
        }
    }
    if (windows_error >= 19 && windows_error <= 36) {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 13;
        return;
    }
    if (windows_error >= 188 && windows_error <= 202) {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 8;
        return;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 22;
}

}

// === src/graphics/ogl_crt_lowio_locks.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10063A83, 95 bytes.
void __cdecl ogl_lock_descriptor_10063a83(std::uint32_t descriptor) {
    auto entry = ogl_descriptor_entry(descriptor);
    if (!entry->lock_initialized) {
        lock_ogl_locale_1005b7e6(17);
        if (!entry->lock_initialized) {
            InitializeCriticalSection(&entry->lock);
            ++entry->lock_initialized;
        }
        unlock_ogl_locale_1005b847(17);
    }
    EnterCriticalSection(&ogl_descriptor_entry(descriptor)->lock);
}

// rend_ogl.dll 10063AE2, 34 bytes.
void __cdecl ogl_unlock_descriptor_10063ae2(std::uint32_t descriptor) {
    LeaveCriticalSection(&ogl_descriptor_entry(descriptor)->lock);
}

}

// === src/graphics/ogl_crt_lowio_handle.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10063A41, 66 bytes.
HANDLE __cdecl ogl_descriptor_handle_10063a41(std::uint32_t descriptor) {
    if (descriptor < ogl_descriptor_limit_10194500) {
        auto entry = ogl_descriptor_entry(descriptor);
        if (entry->flags & 1) return entry->handle;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return INVALID_HANDLE_VALUE;
}

// rend_ogl.dll 100639C2, 127 bytes.
std::int32_t __cdecl ogl_detach_descriptor_handle_100639c2(std::uint32_t descriptor) {
    if (descriptor < ogl_descriptor_limit_10194500) {
        auto entry = ogl_descriptor_entry(descriptor);
        if ((entry->flags & 1) && entry->handle != INVALID_HANDLE_VALUE) {
            if (ogl_application_type_1017a9d8 == 1) {
                if (descriptor == 0) SetStdHandle(STD_INPUT_HANDLE, nullptr);
                else if (descriptor == 1) SetStdHandle(STD_OUTPUT_HANDLE, nullptr);
                else if (descriptor == 2) SetStdHandle(STD_ERROR_HANDLE, nullptr);
            }
            auto& handle = ogl_descriptor_entry(descriptor)->handle;
            *reinterpret_cast<volatile std::uintptr_t*>(&handle) |= 0xffffffffu;
            return 0;
        }
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return -1;
}

// rend_ogl.dll 100621AA, 115 bytes.
std::uint32_t __cdecl ogl_seek_descriptor_lk_100621aa(std::uint32_t descriptor, std::int32_t distance, std::uint32_t origin) {
    const auto handle = ogl_descriptor_handle_10063a41(descriptor);
    if (handle == INVALID_HANDLE_VALUE) {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
        return 0xffffffffu;
    }
    const auto position = SetFilePointer(handle, distance, nullptr, origin);
    const auto error = position == 0xffffffffu ? GetLastError() : 0;
    if (error) { ogl_map_os_error_10062642(error); return 0xffffffffu; }
    ogl_descriptor_entry(descriptor)->flags &= 0xfd;
    return position;
}

}

// === src/graphics/ogl_crt_lowio_commit.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10061EC2, 147 bytes.
std::int32_t __cdecl ogl_commit_descriptor_10061ec2(std::uint32_t descriptor) {
    if (descriptor >= ogl_descriptor_limit_10194500 || !(ogl_descriptor_entry(descriptor)->flags & 1)) {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
        return -1;
    }
    ogl_lock_descriptor_10063a83(descriptor);
    std::int32_t result = 0;
    if (ogl_descriptor_entry(descriptor)->flags & 1) {
        const auto handle = ogl_descriptor_handle_10063a41(descriptor);
        const auto error = FlushFileBuffers(handle) ? 0 : GetLastError();
        if (error) {
            *ogl_os_error_pointer_100626be() = error;
            *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
            result = -1;
        }
    } else {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
        result = -1;
    }
    ogl_unlock_descriptor_10063ae2(descriptor);
    return result;
}

}

// === src/graphics/ogl_crt_lowio_close.cpp ===
namespace nr::graphics {

// rend_ogl.dll 100638B7, 93 bytes.
std::int32_t __cdecl ogl_close_descriptor_100638b7(std::uint32_t descriptor) {
    if (descriptor < ogl_descriptor_limit_10194500 && (ogl_descriptor_entry(descriptor)->flags & 1)) {
        ogl_lock_descriptor_10063a83(descriptor);
        const auto result = ogl_close_descriptor_lk_10063914(descriptor);
        ogl_unlock_descriptor_10063ae2(descriptor);
        return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return -1;
}

// rend_ogl.dll 10063914, 131 bytes.
std::int32_t __cdecl ogl_close_descriptor_lk_10063914(std::uint32_t descriptor) {
    DWORD error = 0;
    if (ogl_descriptor_handle_10063a41(descriptor) != INVALID_HANDLE_VALUE) {
        bool shared_standard_handle = false;
        if (descriptor == 1 || descriptor == 2) {
            const auto error_handle = ogl_descriptor_handle_10063a41(2);
            shared_standard_handle = ogl_descriptor_handle_10063a41(1) == error_handle;
        }
        if (!shared_standard_handle) {
            const auto handle = ogl_descriptor_handle_10063a41(descriptor);
            if (!CloseHandle(handle)) error = GetLastError();
        }
    }
    ogl_detach_descriptor_handle_100639c2(descriptor);
    ogl_descriptor_entry(descriptor)->flags &= 0;
    if (error) { ogl_map_os_error_10062642(error); return -1; }
    return 0;
}

}

// === src/graphics/ogl_crt_lowio_write.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10061F55, 101 bytes.
std::int32_t __cdecl ogl_write_descriptor_10061f55(std::uint32_t descriptor, char* buffer, std::uint32_t count) {
    if (descriptor < ogl_descriptor_limit_10194500 && (ogl_descriptor_entry(descriptor)->flags & 1)) {
        ogl_lock_descriptor_10063a83(descriptor);
        const auto result = ogl_write_descriptor_lk_10061fba(descriptor, buffer, count);
        ogl_unlock_descriptor_10063ae2(descriptor);
        return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return -1;
}

// rend_ogl.dll 10061FBA, 395 bytes.
std::int32_t __cdecl ogl_write_descriptor_lk_10061fba(std::uint32_t descriptor, char* buffer, std::uint32_t count) {
    if (!count) return 0;
    DWORD total = 0;
    std::uint32_t inserted = 0;
    DWORD error = 0;
    if (ogl_descriptor_entry(descriptor)->flags & 0x20)
        ogl_seek_descriptor_lk_100621aa(descriptor, 0, 2);
    auto entry = ogl_descriptor_entry(descriptor);
    DWORD received;
    if (!(entry->flags & 0x80)) {
        if (WriteFile(entry->handle, buffer, count, &received, nullptr)) total = received;
        else error = GetLastError();
    } else {
        char scratch[1028];
        char* cursor = buffer;
        for (;;) {
            char* output = scratch;
            do {
                if (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cursor) -
                    reinterpret_cast<std::uintptr_t>(buffer)) >= count) break;
                const char byte = *reinterpret_cast<const volatile char*>(cursor++);
                if (byte == '\n') {
                    ++inserted;
                    *reinterpret_cast<volatile char*>(output++) = '\r';
                }
                *reinterpret_cast<volatile char*>(output++) = byte;
            } while (output - scratch < 1024);
            const auto chunk = static_cast<DWORD>(output - scratch);
            if (!WriteFile(ogl_descriptor_entry(descriptor)->handle, scratch, chunk, &received, nullptr)) {
                error = GetLastError();
                break;
            }
            total += received;
            if (static_cast<std::int32_t>(received) < static_cast<std::int32_t>(chunk) ||
                static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cursor) -
                    reinterpret_cast<std::uintptr_t>(buffer)) >= count) break;
        }
    }
    if (total) return static_cast<std::int32_t>(total - inserted);
    if (error) {
        if (error == 5) {
            *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
            *ogl_os_error_pointer_100626be() = 5;
        } else ogl_map_os_error_10062642(error);
        return -1;
    }
    if ((ogl_descriptor_entry(descriptor)->flags & 0x40) &&
        *reinterpret_cast<const volatile char*>(buffer) == 0x1a) return 0;
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 28;
    *ogl_os_error_pointer_100626be() = 0;
    return -1;
}

}

// === src/graphics/ogl_crt_output.cpp ===
namespace nr::graphics {

volatile std::uint32_t ogl_buffer_requests_1017a9c4;

// rend_ogl.dll 1005C054, 53 bytes.
__declspec(noinline) std::uint32_t __cdecl ogl_output_character_1005c054(
    std::uint32_t ch, OglCrtStream* stream, volatile std::int32_t* count_ptr) {
    const auto available = static_cast<std::int32_t>(static_cast<std::uint32_t>(stream->count) - 1u);
    stream->count = available;
    std::uint32_t result;
    if (available >= 0) {
        auto destination = stream->cursor;
        const auto character = static_cast<std::uint8_t>(ch);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = character;
        stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(stream->cursor) + 1u);
        result = character;
    } else {
        result = ogl_flush_character_1005c6fc(ch, stream);
    }
    auto* count = reinterpret_cast<volatile std::uint32_t*>(count_ptr);
    if (result == 0xffffffffu) {
        *count |= 0xffffffffu;
    } else {
        *count = *count + 1u;
    }
    return reinterpret_cast<std::uintptr_t>(count);
}

// rend_ogl.dll 1005C089, 49 bytes.
__declspec(noinline) std::uint32_t __cdecl ogl_repeat_character_1005c089(
    std::uint32_t ch, std::int32_t repeat_count, OglCrtStream* stream, volatile std::int32_t* count) {
    auto remaining = static_cast<std::uint32_t>(repeat_count);
    auto result = remaining;
    remaining = remaining - 1u;
    if (static_cast<std::int32_t>(result) <= 0) return result;
    do {
        result = ogl_output_character_1005c054(ch, stream, count);
        if (*count == -1) return result;
        result = remaining;
        remaining = remaining - 1u;
    } while (static_cast<std::int32_t>(result) > 0);
    return result;
}

// rend_ogl.dll 1005C0BA, 56 bytes.
__declspec(noinline) std::uint32_t __cdecl ogl_output_span_1005c0ba(
    const char* text, std::int32_t span_len, OglCrtStream* stream, volatile std::int32_t* count) {
    auto remaining = static_cast<std::uint32_t>(span_len);
    auto result = remaining;
    remaining = remaining - 1u;
    if (static_cast<std::int32_t>(result) <= 0) return result;
    auto input = reinterpret_cast<const volatile signed char*>(text);
    do {
        const auto character = static_cast<std::uint32_t>(static_cast<std::int32_t>(*input));
        ++input;
        result = ogl_output_character_1005c054(character, stream, count);
        if (*count == -1) return result;
        result = remaining;
        remaining = remaining - 1u;
    } while (static_cast<std::int32_t>(result) > 0);
    return result;
}

// rend_ogl.dll 10061CE2, 41 bytes.
std::uint32_t __cdecl ogl_descriptor_terminal_10061ce2(volatile std::uint32_t descriptor) {
    const auto value = descriptor;
    if (value >= ogl_descriptor_limit_10194500) return 0;
    return ogl_descriptor_entry(value)->flags & 0x40u;
}

// rend_ogl.dll 1006221D, 68 bytes.
__declspec(noinline) char* __cdecl ogl_allocate_stream_buffer_1006221d(OglCrtStream* stream) {
    ++ogl_buffer_requests_1017a9c4;
    auto allocation = static_cast<char*>(allocate_ogl_crt_heap_1005aea9(0x1000));
    stream->base = allocation;
    if (allocation) {
        stream->flags |= 8u;
        stream->word_18 = 0x1000;
    } else {
        stream->flags |= 4u;
        stream->base = reinterpret_cast<char*>(const_cast<std::uint32_t*>(&stream->word_14));
        stream->word_18 = 2;
    }
    auto base = stream->base;
    stream->count &= 0;
    stream->cursor = base;
    return base;
}

// rend_ogl.dll 10062145, 101 bytes.
__declspec(noinline) std::uint32_t __cdecl ogl_seek_descriptor_10062145(
    std::uint32_t descriptor, std::int32_t offset, std::uint32_t origin) {
    if (descriptor < ogl_descriptor_limit_10194500 && (ogl_descriptor_entry(descriptor)->flags & 1)) {
        ogl_lock_descriptor_10063a83(descriptor);
        const auto result = ogl_seek_descriptor_lk_100621aa(descriptor, offset, origin);
        ogl_unlock_descriptor_10063ae2(descriptor);
        return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return 0xffffffffu;
}

}

// === src/graphics/ogl_crt_input_unget.cpp ===
namespace nr::graphics {
// rend_ogl.dll 1006248B..100624F8. See docs/graphics.md.
std::uint32_t __cdecl ogl_unget_character_1006248b(std::uint32_t character, OglCrtStream* stream) {
    if (character == 0xffffffffu) return 0xffffffffu;
    const auto flags = stream->flags;
    if (!(flags & 1u) && (!(flags & 0x80u) || (flags & 2u))) return 0xffffffffu;
    if (!stream->base) ogl_allocate_stream_buffer_1006221d(stream);
    auto cursor = reinterpret_cast<std::uintptr_t>(stream->cursor);
    if (cursor == reinterpret_cast<std::uintptr_t>(stream->base)) {
        if (stream->count != 0) return 0xffffffffu;
        stream->cursor = reinterpret_cast<char*>(cursor + 1u);
    }
    const auto string_input = ogl_stream_flag_byte(stream, 0) & 0x40u;
    stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(stream->cursor) - 1u);
    cursor = reinterpret_cast<std::uintptr_t>(stream->cursor);
    if (string_input) {
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != static_cast<std::uint8_t>(character)) {
            stream->cursor = reinterpret_cast<char*>(cursor + 1u);
            return 0xffffffffu;
        }
    } else {
        *reinterpret_cast<volatile std::uint8_t*>(cursor) = static_cast<std::uint8_t>(character);
    }
    const auto updated_flags = stream->flags;
    stream->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(stream->count) + 1u);
    stream->flags = (updated_flags & ~0x10u) | 1u;
    return character & 0xffu;
}
}

// === src/graphics/ogl_crt_input_read.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10063B04..10063B68. See docs/graphics.md.
std::int32_t __cdecl ogl_read_descriptor_10063b04(std::uint32_t descriptor, char* buffer, std::uint32_t count) {
    if (descriptor < ogl_descriptor_limit_10194500 && (ogl_descriptor_entry(descriptor)->flags & 1u)) {
        ogl_lock_descriptor_10063a83(descriptor);
        const auto result = ogl_read_descriptor_lk_10063b69(descriptor, buffer, count);
        ogl_unlock_descriptor_10063ae2(descriptor);
        return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() = 0;
    return -1;
}

// rend_ogl.dll 10063B69..10063D41. See docs/graphics.md.
std::int32_t __cdecl ogl_read_descriptor_lk_10063b69(std::uint32_t descriptor, char* buffer, std::uint32_t count) {
    if (!count) return 0;
    auto* entry = ogl_descriptor_entry(descriptor);
    auto flags = entry->flags;
    if (flags & 2u) return 0;
    auto* output = reinterpret_cast<volatile std::uint8_t*>(buffer);
    std::uint32_t total = 0;
    if (flags & 0x48u) {
        const auto pending = entry->lookahead;
        if (pending != '\n') {
            --count;
            *output = pending;
            ++output;
            total = 1;
            ogl_descriptor_entry(descriptor)->lookahead = '\n';
        }
    }
    DWORD transferred;
    const auto handle = ogl_descriptor_entry(descriptor)->handle;
    if (!ReadFile(handle, const_cast<std::uint8_t*>(output), count, &transferred, nullptr)) {
        const auto error = GetLastError();
        if (error == ERROR_ACCESS_DENIED) {
            *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
            *ogl_os_error_pointer_100626be() = ERROR_ACCESS_DENIED;
        } else {
            if (error == ERROR_BROKEN_PIPE) return 0;
            ogl_map_os_error_10062642(error);
        }
        return -1;
    }
    entry = ogl_descriptor_entry(descriptor);
    total += transferred;
    flags = entry->flags;
    if (!(flags & 0x80u)) return static_cast<std::int32_t>(total);
    const auto first = reinterpret_cast<const volatile std::uint8_t*>(buffer);
    entry->flags = transferred && *first == '\n' ? flags | 4u : flags & ~4u;
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(buffer);
    const auto end = reinterpret_cast<std::uintptr_t>(buffer) + total;
    output = reinterpret_cast<volatile std::uint8_t*>(buffer);
    while (reinterpret_cast<std::uintptr_t>(input) < end) {
        const auto character = *input;
        if (character == 0x1a) {
            entry = ogl_descriptor_entry(descriptor);
            flags = entry->flags;
            if (!(flags & 0x40u)) entry->flags = flags | 2u;
            break;
        }
        if (character != '\r') {
            *output++ = character;
            ++input;
            continue;
        }
        if (reinterpret_cast<std::uintptr_t>(input) < end - 1u) {
            if (input[1] == '\n') {
                input += 2;
                *output++ = '\n';
            } else {
                *output++ = '\r';
                ++input;
            }
            continue;
        }
        ++input;
        std::uint8_t lookahead;
        const auto next_handle = ogl_descriptor_entry(descriptor)->handle;
        const auto success = ReadFile(next_handle, &lookahead, 1, &transferred, nullptr);
        if ((!success && GetLastError() != 0) || transferred == 0) {
            *output++ = '\r';
        } else if (ogl_descriptor_entry(descriptor)->flags & 0x48u) {
            if (lookahead == '\n') *output++ = '\n';
            else {
                *output++ = '\r';
                ogl_descriptor_entry(descriptor)->lookahead = lookahead;
            }
        } else if (output == reinterpret_cast<volatile std::uint8_t*>(buffer) && lookahead == '\n') {
            *output++ = '\n';
        } else {
            ogl_seek_descriptor_lk_100621aa(descriptor, -1, 1);
            if (lookahead != '\n') *output++ = '\r';
        }
    }
    return static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(output) -
                                     reinterpret_cast<std::uintptr_t>(buffer));
}
}

// === src/graphics/ogl_crt_input_refill.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100623AF..1006248A. See docs/graphics.md.
std::uint32_t __cdecl ogl_refill_character_100623af(OglCrtStream* stream) {
    auto flags = stream->flags;
    if (!(flags & 0x83u) || (flags & 0x40u)) return 0xffffffffu;
    if (flags & 2u) {
        stream->flags = flags | 0x20u;
        return 0xffffffffu;
    }
    flags |= 1u;
    stream->flags = flags;
    if (!(flags & 0x10cu)) ogl_allocate_stream_buffer_1006221d(stream);
    else stream->cursor = stream->base;
    const auto size = stream->word_18;
    auto* const buffer = stream->base;
    const auto descriptor = static_cast<std::uint32_t>(stream->descriptor);
    auto count = ogl_read_descriptor_10063b04(descriptor, buffer, size);
    stream->count = count;
    if (count == 0 || count == -1) {
        stream->flags = stream->flags | (count == 0 ? 0x10u : 0x20u);
        stream->count = 0;
        return 0xffffffffu;
    }
    flags = stream->flags;
    if (!(flags & 0x82u)) {
        const auto file = static_cast<std::uint32_t>(stream->descriptor);
        const auto* const entry = file == 0xffffffffu
            ? &ogl_bad_descriptor_10072968
            : ogl_descriptor_entry(file);
        if ((entry->flags & 0x82u) == 0x82u) stream->flags = flags | 0x2000u;
    }
    if (stream->word_18 == 0x200u) {
        flags = stream->flags;
        if ((flags & 8u) && !(flags & 0x400u)) stream->word_18 = 0x1000u;
    }
    auto* const cursor = reinterpret_cast<const volatile std::uint8_t*>(stream->cursor);
    count = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
    stream->count = count;
    const auto character = *cursor;
    stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
    return character;
}
}

// === src/graphics/ogl_crt_input_character.cpp ===
namespace nr::graphics {
// rend_ogl.dll 1005D270..1005D289. See docs/graphics.md.
std::uint32_t __cdecl ogl_input_character_1005d270(OglCrtStream* stream) {
    const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(stream->count) - 1u);
    stream->count = count;
    if (count < 0) return ogl_refill_character_100623af(stream);
    auto* const cursor = reinterpret_cast<const volatile std::uint8_t*>(stream->cursor);
    const auto character = *cursor;
    stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
    return character;
}

// rend_ogl.dll 1005D28A..1005D2A0. Its actual callers discard EAX.
void __cdecl ogl_return_character_1005d28a(std::uint32_t character, OglCrtStream* stream) {
    if (character != 0xffffffffu) ogl_unget_character_1006248b(character, stream);
}

// rend_ogl.dll 1005D2A1..1005D2C4. Count every sample, including the terminating byte.
std::uint32_t __cdecl ogl_skip_space_1005d2a1(volatile std::int32_t* count, OglCrtStream* stream) {
    std::uint32_t character;
    do {
        *count = static_cast<std::int32_t>(static_cast<std::uint32_t>(*count) + 1u);
        character = ogl_input_character_1005d270(stream);
    } while (classify_ogl_space_10059edb(static_cast<std::int32_t>(character)) != 0);
    return character;
}

// rend_ogl.dll 1005D239..1005D26F. The caller supplies an already-classified hexadecimal byte.
std::uint32_t __cdecl ogl_scan_digit_1005d239(std::uint32_t character) {
    std::uint32_t digit;
    if (*reinterpret_cast<const volatile std::int32_t*>(&ogl_multibyte_width_10072bac) < 2) {
        const auto* table = ogl_character_types_100729a0;
        digit = *reinterpret_cast<const volatile std::uint8_t*>(table + static_cast<std::int32_t>(character)) & 4u;
    } else digit = classify_ogl_character_1005d34b(static_cast<std::int32_t>(character), 4u);
    return digit ? character : (character & ~0x20u) - 7u;
}
}

// === src/graphics/ogl_crt_input_multibyte.cpp ===
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::graphics {
// rend_ogl.dll 10062261..100622BD. Capture the decrement provider after incrementing.
std::int32_t __cdecl ogl_scan_multibyte_10062261(wchar_t* output, const char* input, std::uint32_t count) {
    auto* const readers = reinterpret_cast<volatile LONG*>(&ogl_locale_readers_1019419c);
    InterlockedIncrement(readers);
    auto volatile decrement = &InterlockedDecrement;
    const bool locked = *reinterpret_cast<const volatile std::int32_t*>(&ogl_locale_writers_10194198) != 0;
    if (locked) {
        decrement(readers);
        lock_ogl_locale_1005b7e6(19);
    }
    const auto result = ogl_scan_multibyte_lk_100622be(output, input, count);
    if (locked) unlock_ogl_locale_1005b847(19);
    else decrement(readers);
    return result;
}

// rend_ogl.dll 100622BE..10062386. Retain the native failed-conversion fallback.
std::int32_t __cdecl ogl_scan_multibyte_lk_100622be(wchar_t* output, const char* input, std::uint32_t count) {
    if (!input || !count) return 0;
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(input);
    if (!character) {
        if (output) *reinterpret_cast<volatile wchar_t*>(output) = 0;
        return 0;
    }
    if (*reinterpret_cast<const volatile std::uint32_t*>(&ogl_locale_lcid_1017ab9c) == 0) {
        if (output) *reinterpret_cast<volatile wchar_t*>(output) = character;
        return 1;
    }
    const auto* const table = ogl_character_types_100729a0;
    const auto lead_high = *(reinterpret_cast<const volatile std::uint8_t*>(table + character) + 1);
    if (!(lead_high & 0x80u)) {
        const auto codepage = *reinterpret_cast<const volatile std::uint32_t*>(&ogl_locale_codepage_1017abac);
        if (MultiByteToWideChar(codepage, 9, input, 1, output, output ? 1 : 0)) return 1;
    } else {
        auto width = *reinterpret_cast<const volatile std::int32_t*>(&ogl_multibyte_width_10072bac);
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) {
                *ogl_error_pointer_100626b5() = 42;
                return -1;
            }
            const auto codepage = *reinterpret_cast<const volatile std::uint32_t*>(&ogl_locale_codepage_1017abac);
            const auto result = MultiByteToWideChar(codepage, 9, input, width, output, output ? 1 : 0);
            width = *reinterpret_cast<const volatile std::int32_t*>(&ogl_multibyte_width_10072bac);
            if (result) return width;
        }
        if (count >= static_cast<std::uint32_t>(width) &&
            *reinterpret_cast<const volatile std::uint8_t*>(input + 1) != 0) return width;
    }
    *ogl_error_pointer_100626b5() = 42;
    return -1;
}
}

// === src/graphics/ogl_crt_input_stream.cpp ===
namespace nr::graphics {
namespace {

std::uint32_t classify(std::uint32_t character, std::uint32_t mask) {
    if (ogl_multibyte_width_10072bac > 1)
        return classify_ogl_character_1005d34b(static_cast<std::int32_t>(character), mask);
    return ogl_character_types_100729a0[static_cast<std::int32_t>(character)] & mask;
}

}

// rend_ogl.dll 1005C814..1005D238. See docs/graphics.md.
std::int32_t __cdecl ogl_scan_stream_1005c814(OglCrtStream* stream, const char* format_text, void* const* arguments) {
    const auto* format = reinterpret_cast<const std::uint8_t*>(format_text);
    std::uint32_t consumed = 0, assignments = 0, character = 0;
    std::uint8_t conversions = 0;
    const auto result = [&] {
        return assignments == 0 && conversions == 0 && character == UINT32_MAX
            ? -1 : static_cast<std::int32_t>(assignments);
    };
    const auto read = [&] { ++consumed; return ogl_input_character_1005d270(stream); };
    const auto unread = [&](std::uint32_t value) { --consumed; ogl_return_character_1005d28a(value, stream); };

    while (*format != 0) {
        if (classify(*format, 8) != 0) {
            --consumed;
            const auto next = ogl_skip_space_1005d2a1(reinterpret_cast<volatile std::int32_t*>(&consumed), stream);
            ogl_return_character_1005d28a(next, stream);
            do { ++format; } while (classify_ogl_space_10059edb(format[0]) != 0);
        }
        if (*format != '%') {
            character = read();
            const auto literal = *format++;
            if (literal != character) { unread(character); return result(); }
            if ((ogl_character_types_100729a0[character & 0xff] & 0x8000) != 0) {
                const auto next = read();
                if (*format++ != next) {
                    unread(next);
                    unread(character);
                    return result();
                }
                --consumed;
            }
        } else {
            std::uint8_t suppression = 0, word_length = 1, wide_length = 0;
            std::uint32_t width = 0, width_digits = 0, wide_integer = 0;
            std::uint64_t number64 = 0;
            for (;;) {
                const auto modifier = *++format;
                if (classify(modifier, 4) != 0) {
                    ++width_digits;
                    width = width * 10 + modifier - '0';
                } else if (modifier == '*') ++suppression;
                else if (modifier == 'N' || modifier == 'F') {}
                else if (modifier == 'I' && format[1] == '6' && format[2] == '4') {
                    ++wide_integer;
                    number64 = 0;
                    format += 2;
                } else if (modifier == 'L') ++word_length;
                else if (modifier == 'l') { ++word_length; ++wide_length; }
                else if (modifier == 'h') { --word_length; --wide_length; }
                else if (modifier == 'w') ++wide_length;
                else break;
            }
            const auto* saved_arguments = arguments;
            void* destination;
            if (suppression == 0) destination = *arguments++;
            if (wide_length == 0) wide_length = *format == 'S' || *format == 'C' ? 1 : 0xff;
            auto type = std::uint32_t(*format | 0x20);
            if (type != 'n') {
                character = type == 'c' || type == '{' ? read() : ogl_skip_space_1005d2a1(reinterpret_cast<volatile std::int32_t*>(&consumed), stream);
            }
            if (width_digits != 0 && width == 0) { unread(character); return result(); }

            if (type == 'e' || type == 'f' || type == 'g') {
                char text[352];
                auto* output = text;
                std::uint32_t digits = 0;
                if (character == '-') *output++ = '-';
                if (character == '+' || character == '-') { --width; character = read(); }
                if (width_digits == 0 || static_cast<std::int32_t>(width) > 349) width = 349;
                while (classify(character, 4) != 0 && width-- != 0) {
                    ++digits;
                    *output++ = static_cast<char>(character);
                    character = read();
                }
                if (static_cast<std::uint8_t>(character) == static_cast<std::uint8_t>(*reinterpret_cast<const volatile char*>(&ogl_decimal_point_10072bb0)) && width-- != 0) {
                    character = read();
                    *output++ = *reinterpret_cast<const volatile char*>(&ogl_decimal_point_10072bb0);
                    while (classify(character, 4) != 0 && width-- != 0) {
                        ++digits;
                        *output++ = static_cast<char>(character);
                        character = read();
                    }
                }
                if (digits != 0 && (character == 'e' || character == 'E') && width-- != 0) {
                    *output++ = 'e';
                    character = read();
                    if (character == '-') *output++ = '-';
                    if (character == '+' || character == '-') {
                        if (width-- != 0) character = read();
                        else width = 0;
                    }
                    while (classify(character, 4) != 0 && width-- != 0) {
                        ++digits;
                        *output++ = static_cast<char>(character);
                        character = read();
                    }
                }
                unread(character);
                if (digits == 0) return result();
                if (suppression == 0) {
                    ++assignments;
                    *output = 0;
                    ogl_float_assign_100727fc(
                        static_cast<std::int8_t>(word_length) - 1, destination, text);
                }
            } else if (type == 'c' || type == 's' || type == '{') {
                std::uint8_t inversion = type == '{' ? 0 : 0xff;
                const std::uint8_t* set;
                if (type == 'c') {
                    if (width_digits == 0) { ++width; width_digits = 1; }
                    set = reinterpret_cast<const std::uint8_t*>(ogl_scan_character_set_10072998);
                } else if (type == 's') {
                    set = reinterpret_cast<const std::uint8_t*>(ogl_scan_space_set_10072990);
                } else {
                    set = format + 1;
                    if (*set == '^') { inversion = 0xff; ++set; ++format; }
                    else format = set;
                }
                std::uint8_t accepted[32];
                zero_ogl_memory_1005ffc0(accepted, 0, sizeof(accepted));
                std::uint8_t previous = 0;
                if (type == '{' && *set == ']') { accepted[11] = 0x20; previous = ']'; ++set; }
                // The original scans through a missing closing bracket without a bounds check.
                while (*set != ']') {
                    const auto value = *set++;
                    if (value == '-' && previous != 0 && *set != ']') {
                        const auto next = *set++;
                        const auto first = previous <= next ? previous : next;
                        const auto last = previous <= next ? next : previous;
                        for (std::uint32_t entry = first; entry <= last; ++entry)
                            accepted[entry >> 3] |= static_cast<std::uint8_t>(1U << (entry & 7));
                        previous = 0;
                    } else {
                        previous = value;
                        accepted[value >> 3] |= static_cast<std::uint8_t>(1U << (value & 7));
                    }
                }
                if (*set == 0) return result();
                if (type == '{') format = set;
                unread(character);
                std::uint32_t matched = 0;
                auto* output = suppression == 0 ? static_cast<std::uint8_t*>(destination) : nullptr;
                while (width_digits == 0 || width-- != 0) {
                    character = read();
                    if (character == UINT32_MAX ||
                        ((accepted[character >> 3] ^ inversion) & (1U << (character & 7))) == 0) {
                        unread(character);
                        break;
                    }
                    if (suppression == 0) {
                        if (static_cast<std::int8_t>(wide_length) <= 0) *output++ = static_cast<std::uint8_t>(character);
                        else {
                            char encoded[2];
                            encoded[0] = static_cast<char>(character);
                            if ((ogl_character_types_100729a0[character & 0xff] & 0x8000) != 0)
                                encoded[1] = static_cast<char>(read());
                            wchar_t converted;
                            ogl_scan_multibyte_10062261(&converted, encoded, ogl_multibyte_width_10072bac);
                            std::memcpy(output, &converted, sizeof(converted));
                            output += sizeof(converted);
                        }
                    }
                    ++matched;
                }
                if (matched == 0) return result();
                if (suppression == 0) {
                    ++assignments;
                    if (type != 'c') {
                        *output = 0;
                        if (static_cast<std::int8_t>(wide_length) > 0) output[1] = 0;
                    }
                }
            } else if (type == 'd' || type == 'i' || type == 'o' || type == 'u' || type == 'x' || type == 'p' || type == 'n') {
                std::uint32_t number = 0, digits = 0;
                bool negative = false, stopped_after_sign = false;
                if (type == 'n') number = consumed;
                else {
                    if (type == 'p') word_length = 1;
                    const bool prefix = type == 'i' || type == 'x';
                    if (type == 'i') type = 'd';
                    negative = character == '-';
                    if (negative || character == '+') {
                        --width;
                        stopped_after_sign = width == 0 && width_digits != 0;
                        if (!stopped_after_sign) character = read();
                    }
                    if (prefix && character == '0') {
                        character = read();
                        if (static_cast<std::uint8_t>(character) == 'x' || static_cast<std::uint8_t>(character) == 'X') {
                            character = read();
                            type = 'x';
                        } else {
                            digits = 1;
                            if (type == 'x') { unread(character); character = '0'; }
                            else type = 'o';
                        }
                    }
                    if (!stopped_after_sign) {
                        for (;;) {
                            const bool hexadecimal = type == 'x' || (wide_integer == 0 && type == 'p');
                            if (classify(character, hexadecimal ? 0x80 : 4) == 0 ||
                                (!hexadecimal && type == 'o' && static_cast<std::int32_t>(character) > '7')) {
                                unread(character);
                                break;
                            }
                            if (wide_integer != 0) {
                                if (hexadecimal) number64 = nr2003::core::crt_scan_shift_left(number64, 4);
                                else if (type == 'o') number64 = nr2003::core::crt_scan_shift_left(number64, 3);
                                else number64 = nr2003::core::crt_multiply_006c69f0(number64, 10);
                            } else if (hexadecimal) number <<= 4;
                            else if (type == 'o') number <<= 3;
                            else number *= 10;
                            if (hexadecimal) character = ogl_scan_digit_1005d239(character);
                            ++digits;
                            if (wide_integer != 0) number64 += static_cast<std::int32_t>(character - '0');
                            else number += character - '0';
                            if (width_digits != 0 && --width == 0) break;
                            character = read();
                        }
                    }
                    if (negative) {
                        if (wide_integer != 0) number64 = 0 - number64;
                        else number = 0 - number;
                    }
                    if (digits == 0) return result();
                    if (suppression == 0) ++assignments;
                }
                if (suppression == 0) {
                    if (wide_integer != 0) std::memcpy(destination, &number64, 8);
                    else if (word_length == 0) {
                        const auto narrowed = static_cast<std::uint16_t>(number);
                        std::memcpy(destination, &narrowed, 2);
                    } else std::memcpy(destination, &number, 4);
                }
            } else {
                if (*format != character) { unread(character); return result(); }
                --conversions;
                if (suppression == 0) arguments = saved_arguments;
            }
            ++conversions;
            ++format;
        }
        if (character == UINT32_MAX && (*format != '%' || format[1] != 'n')) return result();
    }
    return result();
}

}

// === src/graphics/ogl_crt_input_string.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10059EA7..10059EDA. Only the four native stream fields receive initial values.
std::int32_t __cdecl ogl_scan_string_10059ea7(const char* input, const char* format, ...) {
    OglCrtStream stream;
    stream.flags = 0x49;
    stream.cursor = stream.base = const_cast<char*>(input);
    stream.count = static_cast<std::int32_t>(ogl_strlen_1005d2d0(input));
    va_list arguments;
    va_start(arguments, format);
    const auto result = ogl_scan_stream_1005c814(&stream, format, reinterpret_cast<void* const*>(arguments));
    va_end(arguments);
    return result;
}
}

// === src/graphics/ogl_crt_input_data.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10072990..10072995 and 10072998..10072999.
char ogl_scan_space_set_10072990[6] = {' ', '\t', '-', '\r', ']', '\0'};
char ogl_scan_character_set_10072998[2] = {']', '\0'};
}

// === src/graphics/ogl_crt_character_flush.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005C6FC, 280 bytes.
__declspec(noinline) std::uint32_t __cdecl ogl_flush_character_1005c6fc(std::uint32_t character, OglCrtStream* stream) {
    auto flags = stream->flags;
    const auto descriptor = static_cast<std::uint32_t>(stream->descriptor);
    if (!(flags & 0x82u) || (flags & 0x40u)) {
        stream->flags = flags | 0x20u;
        return 0xffffffffu;
    }
    if (flags & 1u) {
        stream->count &= 0;
        if (!(flags & 0x10u)) {
            stream->flags = flags | 0x20u;
            return 0xffffffffu;
        }
        auto base = stream->base;
        flags &= ~1u;
        stream->cursor = base;
        stream->flags = flags;
    }
    flags = stream->flags;
    stream->count &= 0;
    std::uint32_t written = 0;
    flags = (flags & ~0x10u) | 2u;
    stream->flags = flags;
    if (!(flags & 0x10cu)) {
        bool allocate = true;
        if (stream == &ogl_static_streams_100724d8[1] || stream == &ogl_static_streams_100724d8[2])
            allocate = ogl_descriptor_terminal_10061ce2(descriptor) == 0;
        if (allocate) ogl_allocate_stream_buffer_1006221d(stream);
    }
    std::uint32_t expected;
    if (*reinterpret_cast<volatile std::uint16_t*>(&stream->flags) & 0x108u) {
        auto base = stream->base;
        expected = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(stream->cursor) - reinterpret_cast<std::uintptr_t>(base));
        stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + 1u);
        stream->count = static_cast<std::int32_t>(stream->word_18 - 1u);
        if (static_cast<std::int32_t>(expected) > 0) {
            written = static_cast<std::uint32_t>(ogl_write_descriptor_10061f55(descriptor, base, expected));
        } else {
            const auto* entry = descriptor == 0xffffffffu
                ? &ogl_bad_descriptor_10072968
                : ogl_descriptor_entry(descriptor);
            if (entry->flags & 0x20u) ogl_seek_descriptor_10062145(descriptor, 0, 2);
        }
        auto destination = stream->base;
        *reinterpret_cast<volatile std::uint8_t*>(destination) = static_cast<std::uint8_t>(character);
    } else {
        expected = 1;
        auto byte = static_cast<char>(character);
        written = static_cast<std::uint32_t>(ogl_write_descriptor_10061f55(descriptor, &byte, expected));
    }
    if (written != expected) {
        stream->flags |= 0x20u;
        return 0xffffffffu;
    }
    return character & 0xffu;
}

}

// === src/graphics/ogl_crt_format.cpp ===
namespace nr::graphics {
namespace {

constexpr std::uint8_t format_class(unsigned character) {
    if (character >= '1' && character <= '9') return 5;
    switch (character) {
    case '%': return 1;
    case '.': return 2;
    case '*': return 3;
    case '0': return 4;
    case ' ': case '#': case '+': case '-': return 6;
    case 'F': case 'I': case 'L': case 'N': case 'h': case 'l': case 'w': return 7;
    }
    for (char conversion : "BCEGSXZcdefginopsux")
        if (character == static_cast<unsigned>(conversion)) return 8;
    return 0;
}

// The native table packs the ASCII class below the state transition.
constexpr auto format_states_100674f0 = [] {
    constexpr std::uint8_t transitions[9][8]{
        {},
        {1, 0, 0, 0, 0, 0, 0, 1}, // percent
        {0, 4, 4, 4, 0, 0, 0, 0}, // dot
        {0, 3, 3, 0, 5, 0, 0, 0}, // star
        {0, 2, 2, 3, 5, 5, 0, 0}, // zero
        {0, 3, 3, 3, 5, 5, 0, 0}, // digit
        {0, 2, 2, 0, 0, 0, 0, 0}, // flag
        {0, 6, 6, 6, 6, 6, 6, 0}, // size
        {0, 7, 7, 7, 7, 7, 7, 0}, // conversion
    };
    struct Table { std::uint8_t bytes[0x78 - 0x20 + 1]; } table{};
    for (unsigned index = 0; index < sizeof(table.bytes); ++index) {
        const auto state = index < sizeof(transitions) ? transitions[index / 8][index % 8] : 0;
        table.bytes[index] = static_cast<std::uint8_t>((state << 4) | format_class(index + 0x20));
    }
    return table;
}();

constexpr char null_text_1006755c[] = "(null)";
constexpr wchar_t null_wide_1006754c[] = L"(null)";
NR_ASSERT_LAYOUT_32((sizeof(wchar_t) == 2), "");

struct FormatScratch {
    char buffer[512];
    volatile std::uint32_t float_low, float_high;
    volatile std::uint32_t divisor_low, divisor_high;
    volatile std::uint32_t wide_buffer;
    volatile std::uint32_t capitals, state, hex_offset, skip, wide;
    volatile std::uint32_t width, prefix_length, prefix;
    volatile std::uint32_t count, precision, length, text, flags;
};
NR_ASSERT_LAYOUT_32((sizeof(FormatScratch) == 584), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, float_low) == 0x200 && offsetof(FormatScratch, float_high) == 0x204), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, divisor_low) == 0x208 && offsetof(FormatScratch, divisor_high) == 0x20c), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, wide_buffer) == 0x210 && offsetof(FormatScratch, capitals) == 0x214), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, state) == 0x218 && offsetof(FormatScratch, hex_offset) == 0x21c), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, skip) == 0x220 && offsetof(FormatScratch, wide) == 0x224), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, width) == 0x228 && offsetof(FormatScratch, prefix_length) == 0x22c), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, prefix) == 0x230 && offsetof(FormatScratch, count) == 0x234), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, precision) == 0x238 && offsetof(FormatScratch, length) == 0x23c), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatScratch, text) == 0x240 && offsetof(FormatScratch, flags) == 0x244), "");
}

const char* volatile ogl_null_text_pointer_10072960 = null_text_1006755c;
const wchar_t* volatile ogl_null_wide_pointer_10072964 = null_wide_1006754c;

// rend_ogl.dll 1005B913, 1825 bytes.
__declspec(noinline) std::int32_t __cdecl ogl_format_stream_1005b913(
    OglCrtStream* stream, const char* format_ptr, const void* args_ptr) {
    FormatScratch scratch{};
    auto& low_flags = *reinterpret_cast<volatile std::uint8_t*>(&scratch.flags);
    auto& high_flags = reinterpret_cast<volatile std::uint8_t*>(&scratch.flags)[1];
    auto& flags_word = *reinterpret_cast<volatile std::uint16_t*>(&scratch.flags);
    auto prefix = reinterpret_cast<volatile std::uint8_t*>(&scratch.prefix) + 2;
    auto count = reinterpret_cast<volatile std::int32_t*>(&scratch.count);
    volatile std::uint32_t arg_cursor = reinterpret_cast<std::uintptr_t>(args_ptr);
    auto cursor = reinterpret_cast<std::uintptr_t>(format_ptr);
    std::uint32_t previous_state = 0;
    auto character = *reinterpret_cast<const volatile std::int8_t*>(cursor);
    ++cursor;
    scratch.length = 0;
    scratch.count = 0;
    while (character) {
        const std::uint32_t precision_epoch = scratch.precision;
        if (static_cast<std::int32_t>(scratch.count) < 0) break;
        std::uint32_t kind = 0;
        if (character >= 0x20 && character <= 0x78)
            kind = format_states_100674f0.bytes[character - 0x20] & 15u;
        const auto transition = static_cast<std::int8_t>(format_states_100674f0.bytes[previous_state + kind * 8u]);
        const auto state = static_cast<std::int32_t>(transition) >> 4;
        scratch.state = static_cast<std::uint32_t>(state);
        bool literal = state == 0;
        switch (state) {
        case 1:
            scratch.precision = 0xffffffffu;
            scratch.capitals = 0;
            scratch.skip = 0;
            scratch.width = 0;
            scratch.prefix_length = 0;
            scratch.flags = 0;
            scratch.wide = 0;
            break;
        case 2:
            switch (character) {
            case ' ': scratch.flags |= 2u; break;
            case '#': low_flags |= 0x80u; break;
            case '+': scratch.flags |= 1u; break;
            case '-': scratch.flags |= 4u; break;
            case '0': scratch.flags |= 8u; break;
            }
            break;
        case 3:
            if (character == '*') {
                const auto value = ogl_format_argument_1005c0f2(&arg_cursor);
                scratch.width = value;
                if (static_cast<std::int32_t>(value) < 0) {
                    scratch.flags |= 4u;
                    scratch.width = 0u - value;
                }
            } else scratch.width = scratch.width * 10u + static_cast<std::uint32_t>(character) - 0x30u;
            break;
        case 4:
            scratch.precision = 0;
            break;
        case 5:
            if (character == '*') {
                const auto value = ogl_format_argument_1005c0f2(&arg_cursor);
                scratch.precision = value;
                if (static_cast<std::int32_t>(value) < 0) scratch.precision |= 0xffffffffu;
            } else scratch.precision = precision_epoch * 10u + static_cast<std::uint32_t>(character) - 0x30u;
            break;
        case 6:
            switch (character) {
            case 'h': scratch.flags |= 0x20u; break;
            case 'l': scratch.flags |= 0x10u; break;
            case 'w': high_flags |= 8u; break;
            case 'I':
                if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) == '6' &&
                    *reinterpret_cast<const volatile std::uint8_t*>(cursor + 1u) == '4') {
                    cursor += 2;
                    high_flags |= 0x80u;
                } else {
                    scratch.state = 0;
                    literal = true;
                }
                break;
            }
            break;
        }
        if (literal) {
            auto types = *reinterpret_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
            scratch.wide = 0;
            const auto index = static_cast<std::uint8_t>(character);
            if (reinterpret_cast<const volatile std::uint8_t*>(types)[index * 2u + 1u] & 0x80u) {
                ogl_output_character_1005c054(static_cast<std::uint32_t>(character), stream, count);
                character = *reinterpret_cast<const volatile std::int8_t*>(cursor);
                ++cursor;
            }
            ogl_output_character_1005c054(static_cast<std::uint32_t>(character), stream, count);
        } else if (state == 7) {
            bool numeric = false;
            if (character == 'C' || character == 'c') {
                if (character == 'C' && !(flags_word & 0x830u)) high_flags |= 8u;
                if (flags_word & 0x810u) {
                    const auto wide_ch = ogl_format_argument16_1005c10f(&arg_cursor);
                    const auto converted = ogl_format_wide_character_10061d0b(scratch.buffer, wide_ch);
                    scratch.length = static_cast<std::uint32_t>(converted);
                    if (converted < 0) scratch.skip = 1;
                } else {
                    const auto value = ogl_format_argument_1005c0f2(&arg_cursor);
                    *reinterpret_cast<volatile std::uint8_t*>(scratch.buffer) = static_cast<std::uint8_t>(value);
                    scratch.length = 1;
                }
                scratch.text = reinterpret_cast<std::uintptr_t>(scratch.buffer);
            } else if (character == 'S' || character == 's') {
                if (character == 'S' && !(flags_word & 0x830u)) high_flags |= 8u;
                auto remaining = scratch.precision;
                if (remaining == 0xffffffffu) remaining = 0x7fffffffu;
                auto text = ogl_format_argument_1005c0f2(&arg_cursor);
                const auto wide = (flags_word & 0x810u) != 0;
                scratch.text = text;
                if (!text) {
                    const void* fallback = wide ? static_cast<const void*>(ogl_null_wide_pointer_10072964)
                                                : static_cast<const void*>(ogl_null_text_pointer_10072960);
                    text = reinterpret_cast<std::uintptr_t>(fallback);
                    scratch.text = text;
                }
                auto scan = text;
                if (wide) {
                    scratch.wide = 1;
                    while (remaining-- && *reinterpret_cast<const volatile std::uint16_t*>(scan)) scan += 2;
                    scratch.length = static_cast<std::uint32_t>(static_cast<std::int32_t>(scan - text) >> 1);
                } else {
                    while (remaining-- && *reinterpret_cast<const volatile std::uint8_t*>(scan)) ++scan;
                    scratch.length = scan - text;
                }
            } else if (character == 'Z') {
                auto record = ogl_format_argument_1005c0f2(&arg_cursor);
                auto text = record ? *reinterpret_cast<const volatile std::uint32_t*>(record + 4u) : 0u;
                if (!text) {
                    const auto* null_text = ogl_null_text_pointer_10072960;
                    scratch.text = reinterpret_cast<std::uintptr_t>(null_text);
                    scratch.length = ogl_strlen_1005d2d0(null_text);
                } else if (high_flags & 8u) {
                    const auto length = static_cast<std::uint32_t>(static_cast<std::int32_t>(*reinterpret_cast<const volatile std::int16_t*>(record))) >> 1;
                    scratch.text = text;
                    scratch.length = length;
                    scratch.wide = 1;
                } else {
                    scratch.wide &= 0;
                    scratch.text = text;
                    scratch.length = static_cast<std::uint32_t>(static_cast<std::int32_t>(*reinterpret_cast<const volatile std::int16_t*>(record)));
                }
            } else if (character == 'E' || character == 'G' || character == 'e' || character == 'f' || character == 'g') {
                if (character == 'E' || character == 'G') {
                    scratch.capitals = 1;
                    character = static_cast<std::int8_t>(character + 0x20);
                }
                scratch.flags |= 0x40u;
                auto text = scratch.buffer;
                scratch.text = reinterpret_cast<std::uintptr_t>(text);
                if (static_cast<std::int32_t>(precision_epoch) < 0) scratch.precision = 6;
                else if (!precision_epoch && character == 'g') scratch.precision = 1;
                auto argument_cursor = arg_cursor;
                const auto capitals = static_cast<int>(scratch.capitals);
                argument_cursor += 8;
                arg_cursor = argument_cursor;
                const auto precision = static_cast<int>(scratch.precision);
                scratch.float_low = *reinterpret_cast<const volatile std::uint32_t*>(argument_cursor - 8u);
                scratch.float_high = *reinterpret_cast<const volatile std::uint32_t*>(argument_cursor - 4u);
                double float_val = 0.0;
                const std::uint32_t words[2] = {scratch.float_low, scratch.float_high};
                std::memcpy(&float_val, words, sizeof(float_val));
                ogl_float_format_100727f4(&float_val, text, static_cast<int>(character), precision, capitals);
                const auto alternate = scratch.flags & 0x80u;
                if (alternate && scratch.precision == 0) ogl_float_decimal_10072800(scratch.buffer);
                if (character == 'g' && !alternate) ogl_float_trim_100727f8(scratch.buffer);
                if (*reinterpret_cast<volatile std::uint8_t*>(scratch.buffer) == '-') {
                    high_flags |= 1u;
                    text = scratch.buffer + 1;
                    scratch.text = reinterpret_cast<std::uintptr_t>(text);
                }
                scratch.length = ogl_strlen_1005d2d0(text);
            } else if (character == 'n') {
                const auto destination = ogl_format_argument_1005c0f2(&arg_cursor);
                if (low_flags & 0x20u)
                    *reinterpret_cast<volatile std::uint16_t*>(destination) = *reinterpret_cast<volatile std::uint16_t*>(&scratch.count);
                else *reinterpret_cast<volatile std::uint32_t*>(destination) = scratch.count;
                scratch.skip = 1;
            } else {
                switch (character) {
                case 'p': scratch.precision = 8; [[fallthrough]];
                case 'X': scratch.hex_offset = 7; goto hexadecimal;
                case 'x': scratch.hex_offset = 0x27;
                hexadecimal:
                    scratch.length = 16;
                    if (low_flags & 0x80u) {
                        const auto offset = *reinterpret_cast<volatile std::uint8_t*>(&scratch.hex_offset);
                        prefix[0] = '0';
                        scratch.prefix_length = 2;
                        prefix[1] = static_cast<std::uint8_t>(offset + 0x51u);
                    }
                    numeric = true;
                    break;
                case 'o':
                    scratch.length = 8;
                    if (low_flags & 0x80u) high_flags |= 2u;
                    numeric = true;
                    break;
                case 'd': case 'i': scratch.flags |= 0x40u; [[fallthrough]];
                case 'u': scratch.length = 10; numeric = true; break;
                }
            }
            if (numeric) {
                std::uint32_t low, high;
                if (high_flags & 0x80u) {
                    OglFormatDoubleWord value;
                    value.value = ogl_format_argument64_1005c0ff(&arg_cursor);
                    low = value.words.low;
                    high = value.words.high;
                } else if (low_flags & 0x20u) {
                    const auto is_signed = (low_flags & 0x40u) != 0;
                    const auto value = ogl_format_argument_1005c0f2(&arg_cursor);
                    low = is_signed ? static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))) : static_cast<std::uint16_t>(value);
                    high = static_cast<std::int32_t>(low) < 0 ? 0xffffffffu : 0u;
                } else {
                    const auto is_signed = (low_flags & 0x40u) != 0;
                    low = ogl_format_argument_1005c0f2(&arg_cursor);
                    high = is_signed && static_cast<std::int32_t>(low) < 0 ? 0xffffffffu : 0u;
                }
                if ((low_flags & 0x40u) && static_cast<std::int32_t>(high) < 0) {
                    const auto old_low = low;
                    low = 0u - low;
                    high = 0u - (high + static_cast<std::uint32_t>(old_low != 0));
                    high_flags |= 1u;
                }
                if (!(high_flags & 0x80u)) high = 0;
                if (static_cast<std::int32_t>(scratch.precision) < 0) scratch.precision = 1;
                else scratch.flags &= 0xfffffff7u;
                if (!(low | high)) scratch.prefix_length &= 0;
                const auto end = reinterpret_cast<std::uintptr_t>(scratch.buffer + 511);
                scratch.text = end;
                for (;;) {
                    const auto precision = scratch.precision;
                    scratch.precision = precision - 1u;
                    if (static_cast<std::int32_t>(precision) <= 0 && !(low | high)) break;
                    const auto radix = scratch.length;
                    const auto radix_high = static_cast<std::int32_t>(radix) < 0 ? 0xffffffffu : 0u;
                    const auto numerator_low = low;
                    const auto numerator_high = high;
                    OglFormatDoubleWord remainder;
                    remainder.value = ogl_format_unsigned_remainder_10061dd0(numerator_low, numerator_high, radix, radix_high);
                    auto digit = remainder.words.low + 0x30u;
                    OglFormatDoubleWord quotient;
                    quotient.value = ogl_format_unsigned_divide_1005a3a0(numerator_low, numerator_high, radix, radix_high);
                    low = quotient.words.low;
                    high = quotient.words.high;
                    if (static_cast<std::int32_t>(digit) > 0x39) digit += scratch.hex_offset;
                    const auto destination = scratch.text;
                    scratch.text = destination - 1u;
                    *reinterpret_cast<volatile std::uint8_t*>(destination) = static_cast<std::uint8_t>(digit);
                }
                const auto length = end - scratch.text;
                scratch.text = scratch.text + 1u;
                scratch.length = length;
                if ((high_flags & 2u) &&
                    (*reinterpret_cast<const volatile std::uint8_t*>(scratch.text) != '0' || !length)) {
                    scratch.text = scratch.text - 1u;
                    const auto padded_length = length + 1u;
                    const auto destination = scratch.text;
                    *reinterpret_cast<volatile std::uint8_t*>(destination) = '0';
                    scratch.length = padded_length;
                }
            }
            if (scratch.skip == 0) {
                const auto saved_flags = scratch.flags;
                if (saved_flags & 0x40u) {
                    if (saved_flags & 0x100u) { prefix[0] = '-'; scratch.prefix_length = 1; }
                    else if (saved_flags & 1u) { prefix[0] = '+'; scratch.prefix_length = 1; }
                    else if (saved_flags & 2u) { prefix[0] = ' '; scratch.prefix_length = 1; }
                }
                const auto padding = scratch.width - scratch.prefix_length - scratch.length;
                if (!(saved_flags & 12u)) ogl_repeat_character_1005c089(' ', static_cast<std::int32_t>(padding), stream, count);
                ogl_output_span_1005c0ba(reinterpret_cast<const char*>(const_cast<const std::uint8_t*>(prefix)), static_cast<std::int32_t>(scratch.prefix_length), stream, count);
                if ((saved_flags & 8u) && !(saved_flags & 4u)) ogl_repeat_character_1005c089('0', static_cast<std::int32_t>(padding), stream, count);
                if (scratch.wide && static_cast<std::int32_t>(scratch.length) > 0) {
                    auto bits = scratch.length;
                    auto text = scratch.text;
                    auto remaining = bits - 1u;
                    do {
                        bits = (bits & 0xffff0000u) | *reinterpret_cast<const volatile std::uint16_t*>(text);
                        text += 2;
                        const auto converted = ogl_format_wide_character_10061d0b(reinterpret_cast<char*>(const_cast<std::uint32_t*>(&scratch.wide_buffer)), bits);
                        if (converted <= 0) break;
                        ogl_output_span_1005c0ba(reinterpret_cast<const char*>(const_cast<const std::uint32_t*>(&scratch.wide_buffer)), converted, stream, count);
                        bits = remaining;
                        --remaining;
                    } while (bits);
                } else {
                    const std::uint32_t text = scratch.text;
                    ogl_output_span_1005c0ba(reinterpret_cast<const char*>(text), static_cast<std::int32_t>(scratch.length), stream, count);
                }
                if (low_flags & 4u) ogl_repeat_character_1005c089(' ', static_cast<std::int32_t>(padding), stream, count);
            }
        }
        character = *reinterpret_cast<const volatile std::int8_t*>(cursor);
        ++cursor;
        if (character) previous_state = scratch.state;
    }
    return static_cast<std::int32_t>(scratch.count);
}

}

// === src/graphics/ogl_crt_format_arguments.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005C0F2, 13 bytes. Reload the cursor after its actual word changes.
std::uint32_t __cdecl ogl_format_argument_1005c0f2(volatile std::uint32_t* volatile cursor) {
    auto word = cursor;
    *word = *word + 4u;
    const auto address = *word;
    return *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
}

// rend_ogl.dll 1005C0FF, 16 bytes. Read low then high, without a floating-point load.
std::uint64_t __cdecl ogl_format_argument64_1005c0ff(volatile std::uint32_t* volatile cursor) {
    auto word = cursor;
    *word = *word + 8u;
    const auto address = *word;
    const auto low = *reinterpret_cast<const volatile std::uint32_t*>(address - 8u);
    const auto high = *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
    OglFormatDoubleWord result;
    result.words.low = low;
    result.words.high = high;
    return result.value;
}

// rend_ogl.dll 1005C10F, 14 bytes. Native MOV AX retains the advanced address's upper bits.
std::uint32_t __cdecl ogl_format_argument16_1005c10f(volatile std::uint32_t* volatile cursor) {
    auto word = cursor;
    *word = *word + 4u;
    const auto address = *word;
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(address - 4u);
    return (address & 0xffff0000u) | value;
}

// rend_ogl.dll 10059E2E, 82 bytes.
__declspec(noinline) std::int32_t __cdecl format_ogl_effect_name_10059e2e(char* destination, const char* format, ...) {
    OglCrtStream scratch{};
    scratch.base = destination;
    scratch.cursor = destination;
    scratch.flags = 0x42;
    scratch.count = 0x7fffffff;

    va_list args;
    va_start(args, format);
    const auto result = ogl_format_stream_1005b913(&scratch, format, args);
    va_end(args);

    const auto available = static_cast<std::int32_t>(static_cast<std::uint32_t>(scratch.count) - 1u);
    scratch.count = available;
    if (available < 0) {
        ogl_flush_character_1005c6fc(0, &scratch);
    } else {
        *reinterpret_cast<volatile std::uint8_t*>(scratch.cursor) = 0;
    }
    return result;
}

}

// === src/graphics/ogl_crt_format_wide.cpp ===
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::graphics {

// rend_ogl.dll 10061D0B, 89 bytes.
__declspec(noinline) std::int32_t __cdecl ogl_format_wide_character_10061d0b(char* destination, std::uint32_t character) {
    auto* readers = reinterpret_cast<volatile LONG*>(&ogl_locale_readers_1019419c);
    InterlockedIncrement(readers);
    bool locked = false;
    if (*reinterpret_cast<volatile std::int32_t*>(&ogl_locale_writers_10194198) != 0) {
        InterlockedDecrement(readers);
        lock_ogl_locale_1005b7e6(19);
        locked = true;
    }
    const auto converted = ogl_convert_wide_character_10061d64(destination, character);
    if (locked) {
        unlock_ogl_locale_1005b847(19);
    } else {
        InterlockedDecrement(readers);
    }
    return converted;
}

// rend_ogl.dll 10061D64, 105 bytes.
__declspec(noinline) std::int32_t __cdecl ogl_convert_wide_character_10061d64(char* destination, std::uint32_t character) {
    if (!destination) return 0;
    const auto wide_ch = static_cast<wchar_t>(character & 0xffffu);
    if (*reinterpret_cast<volatile std::uint32_t*>(&ogl_locale_lcid_1017ab9c) == 0) {
        if (static_cast<std::uint16_t>(wide_ch) <= 255u) {
            *reinterpret_cast<volatile std::uint8_t*>(destination) = static_cast<std::uint8_t>(wide_ch);
            return 1;
        }
    } else {
        BOOL used_default = FALSE;
        const int result = WideCharToMultiByte(
            ogl_locale_codepage_1017abac,
            0x220,
            &wide_ch,
            1,
            destination,
            static_cast<int>(ogl_multibyte_width_10072bac),
            nullptr,
            &used_default);
        if (result != 0 && used_default == FALSE) return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 42;
    return -1;
}

}

// === src/graphics/ogl_crt_format_arithmetic.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005A3A0, 104 bytes.
__declspec(noinline) std::uint64_t __stdcall ogl_format_unsigned_divide_1005a3a0(
    std::uint32_t num_low, std::uint32_t num_high, std::uint32_t div_low, std::uint32_t div_high) {
    const std::uint64_t numerator = (static_cast<std::uint64_t>(num_high) << 32) | num_low;
    const std::uint64_t divisor = (static_cast<std::uint64_t>(div_high) << 32) | div_low;
    return numerator / divisor;
}

// rend_ogl.dll 10061DD0, 117 bytes.
__declspec(noinline) std::uint64_t __stdcall ogl_format_unsigned_remainder_10061dd0(
    std::uint32_t num_low, std::uint32_t num_high, std::uint32_t div_low, std::uint32_t div_high) {
    const std::uint64_t numerator = (static_cast<std::uint64_t>(num_high) << 32) | num_low;
    const std::uint64_t divisor = (static_cast<std::uint64_t>(div_high) << 32) | div_low;
    return numerator % divisor;
}

}

// === src/graphics/ogl_crt_tls.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005ED5C, 19 bytes. Only these two fields are initialized here.
void __cdecl initialize_ogl_thread_fields_1005ed5c(void* state) {
    ogl_thread_field<void*>(state, 0x50) = ogl_thread_actions_100750b0;
    ogl_thread_field<std::uint32_t>(state, 0x14) = 1;
}

// rend_ogl.dll 1005ECEA, 84 bytes.
std::int32_t __cdecl initialize_ogl_thread_runtime_1005ecea() {
    initialize_ogl_locks_1005b751();
    const auto index = TlsAlloc();
    ogl_tls_index_10072e30 = index;
    if (index == 0xffffffffu) return 0;
    void* state = allocate_zero_ogl_blocks_1005c32d(1, 0x74);
    if (!state || !TlsSetValue(ogl_tls_index_10072e30, state)) return 0;
    initialize_ogl_thread_fields_1005ed5c(state);
    const auto thread = GetCurrentThreadId();
    ogl_thread_field<std::uint32_t>(state, 4) |= 0xffffffffu;
    ogl_thread_field<std::uint32_t>(state, 0) = thread;
    return 1;
}

// rend_ogl.dll 1005ED3E, 30 bytes.
void __cdecl destroy_ogl_thread_runtime_1005ed3e() {
    destroy_ogl_locks_1005b77a();
    const auto index = ogl_tls_index_10072e30;
    if (index != 0xffffffffu) {
        TlsFree(index);
        ogl_tls_index_10072e30 |= 0xffffffffu;
    }
}

// rend_ogl.dll 1005ED6F, 103 bytes.
void* __cdecl get_ogl_thread_state_1005ed6f() {
    const auto saved_error = GetLastError();
    void* state = TlsGetValue(ogl_tls_index_10072e30);
    if (!state) {
        state = allocate_zero_ogl_blocks_1005c32d(1, 0x74);
        if (!state || !TlsSetValue(ogl_tls_index_10072e30, state)) ogl_amsg_exit_1005a5ba(16);
        else {
            initialize_ogl_thread_fields_1005ed5c(state);
            const auto thread = GetCurrentThreadId();
            ogl_thread_field<std::uint32_t>(state, 4) |= 0xffffffffu;
            ogl_thread_field<std::uint32_t>(state, 0) = thread;
        }
    }
    SetLastError(saved_error);
    return state;
}

// rend_ogl.dll 1005EDD6, 160 bytes.
void __cdecl release_ogl_thread_state_1005edd6(void* state) {
    const auto index = ogl_tls_index_10072e30;
    if (index == 0xffffffffu) return;
    if (!state) state = TlsGetValue(index);
    if (state) {
        for (const auto offset : {0x24u, 0x28u, 0x30u, 0x38u, 0x40u, 0x44u}) {
            const auto pointer = ogl_thread_field<void*>(state, offset);
            if (pointer) free_ogl_crt_heap_100618c5(pointer);
        }
        const auto actions = ogl_thread_field<void*>(state, 0x50);
        if (actions != ogl_thread_actions_100750b0) free_ogl_crt_heap_100618c5(actions);
        free_ogl_crt_heap_100618c5(state);
    }
    TlsSetValue(ogl_tls_index_10072e30, nullptr);
}

}

// === src/graphics/ogl_crt_tls_data.cpp ===
namespace nr::graphics {
volatile std::uint32_t ogl_tls_index_10072e30 = 0xffffffffu;

// rend_ogl.dll 100750B0..10075127; signal 8 covers the seven floating-point exceptions.
OglExceptionAction ogl_thread_actions_100750b0[10] = {
    {0xc0000005, 11, 0}, {0xc000001d, 4, 0}, {0xc0000096, 4, 0},
    {0xc000008d, 8, 0}, {0xc000008e, 8, 0}, {0xc000008f, 8, 0}, {0xc0000090, 8, 0},
    {0xc0000091, 8, 0}, {0xc0000092, 8, 0}, {0xc0000093, 8, 0},
};
}

// === src/graphics/ogl_crt_calloc.cpp ===
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This native SEH frame requires MSVC x86.
#endif

namespace nr::graphics {

const OglTextScope ogl_calloc_scopes_10067568[2] = {
    {-1, nullptr, nullptr},
    {-1, nullptr, nullptr},
};

// rend_ogl.dll 1005C32D..1005C467.
void* __cdecl allocate_zero_ogl_blocks_1005c32d(std::uint32_t count, std::uint32_t elem_size) {
    const std::uint32_t raw_size = count * elem_size;
    std::uint32_t aligned_size = raw_size;
    if (aligned_size <= 0xFFFFFFE0u) {
        if (aligned_size == 0) {
            aligned_size = 1;
        }
        aligned_size = (aligned_size + 0xFu) & ~0xFu;
    }

    for (;;) {
        void* result = nullptr;
        if (aligned_size <= 0xFFFFFFE0u) {
            const int mode = ogl_heap_mode_101943e8;
            if (mode == 3) {
                if (raw_size <= ogl_small_heap_limit_101943e0) {
                    lock_ogl_locale_1005b7e6(9);
                    {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() {
                        unlock_ogl_locale_1005b847(9);
                    });
                        result = allocate_ogl_small_block_100606fa(raw_size);
                    }
                    if (result != nullptr) {
                        zero_ogl_memory_1005ffc0(result, 0, raw_size);
                    }
                }
            } else if (mode == 2) {
                if (aligned_size <= ogl_legacy_small_limit_10074f24) {
                    lock_ogl_locale_1005b7e6(9);
                    {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() {
                        unlock_ogl_locale_1005b847(9);
                    });
                        result = allocate_ogl_legacy_block_1006119d(aligned_size >> 4);
                    }
                    if (result != nullptr) {
                        zero_ogl_memory_1005ffc0(result, 0, aligned_size);
                    }
                }
            }
            if (result == nullptr) {
                result = HeapAlloc(ogl_heap_handle_101943e4, HEAP_ZERO_MEMORY, aligned_size);
            }
        }

        if (result != nullptr || ogl_malloc_retry_1017ab5c == 0) {
            return result;
        }
        if (call_ogl_new_handler_10061572(aligned_size) == 0) {
            return nullptr;
        }
    }
}

}

// === src/graphics/ogl_crt_initializers.cpp ===
namespace nr::graphics {

// rend_ogl.dll 100595E5, 47 bytes.
void __cdecl initialize_ogl_exit_list_100595e5() {
    auto& begin = reinterpret_cast<OglExitCallback* volatile&>(ogl_exit_list_begin_10195530);
    auto first = static_cast<OglExitCallback*>(allocate_ogl_crt_heap_1005aea9(128));
    begin = first;
    if (!first) {
        ogl_amsg_exit_1005a5ba(24);
        first = begin;
    }
    *reinterpret_cast<volatile std::uint32_t*>(first) &= 0;
    ogl_exit_list_current_1019552c = begin;
}

// rend_ogl.dll 10059A96, 168 bytes.
void __cdecl initialize_ogl_streams_10059a96() {
    auto count = ogl_stream_count_10195520;
    if (!count) {
        count = 512;
        ogl_stream_count_10195520 = count;
    } else if (count < 20) {
        count = 20;
        ogl_stream_count_10195520 = count;
    }
    auto table = static_cast<OglCrtStream**>(allocate_zero_ogl_blocks_1005c32d(count, 4));
    ogl_stream_table_1019450c = table;
    if (!table) {
        ogl_stream_count_10195520 = 20;
        table = static_cast<OglCrtStream**>(allocate_zero_ogl_blocks_1005c32d(20, 4));
        ogl_stream_table_1019450c = table;
        if (!table) ogl_amsg_exit_1005a5ba(26);
    }
    for (unsigned index = 0; index < 20; ++index) {
        ogl_stream_table_1019450c[index] = ogl_static_streams_100724d8 + index;
    }
    for (unsigned index = 0; index < 3; ++index) {
        const auto handle = ogl_descriptor_blocks_10194400[index >> 5][index & 31].handle;
        if (handle == INVALID_HANDLE_VALUE || !handle) {
            ogl_static_streams_100724d8[index].descriptor |= -1;
        }
    }
}

}
