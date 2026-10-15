#include "rts_product_startup.h"
#include "physics/rts_profile_native_error.h"
#include <Windows.h>

namespace nr2003::network {

// rts.dll 1002BC28/1002BC50/1002BC4E, complete writable terminated literals.
char rts_product_name_query_1002bc28[37] = "\\StringFileInfo\\040904B0\\ProductName";
char rts_product_version_query_1002bc50[40] = "\\StringFileInfo\\040904B0\\ProductVersion";
char rts_product_version_separator_1002bc4e[2] = ".";

// rts.dll 100146D0, 400 bytes. Only the final path byte has an explicit initial value.
void* __fastcall initialize_product_version_100146d0(void* receiver) {
    struct Frame {
        char* volatile text;
        volatile DWORD handle;
        volatile UINT length;
        char path[260];
    } frame;
    static_assert(sizeof(Frame) == 0x110 && offsetof(Frame, path) == 12);
    if (::GetModuleFileNameA(nullptr, frame.path, 260) == 0)
        return receiver;
    frame.path[259] = 0;
    const auto size = ::GetFileVersionInfoSizeA(frame.path, const_cast<DWORD*>(&frame.handle));
    if (size != 0) {
        const auto allocation = ::GlobalAlloc(0, size);
        if (allocation != nullptr && ::GetFileVersionInfoA(frame.path, frame.handle, size, allocation) != 0
            && ::VerQueryValueA(allocation, rts_product_name_query_1002bc28,
                reinterpret_cast<void**>(const_cast<char**>(&frame.text)), const_cast<UINT*>(&frame.length)) != 0) {
            const auto name = frame.text;
            if (name != nullptr) {
                nr::physics::rts_strncpy(rts_product_name_1002bbe8, name, 63);
                const auto current_name = frame.text;
                nr::physics::rts_strncpy(rts_product_version_text_1002bba8, current_name, 62);
                auto* end = reinterpret_cast<volatile char*>(rts_product_version_text_1002bba8);
                const auto separator = *reinterpret_cast<volatile std::uint16_t*>(rts_product_version_separator_1002bc4e);
                while (*end++ != 0) {}
                *reinterpret_cast<volatile std::uint16_t*>(end - 1) = separator;
            }
            if (::VerQueryValueA(allocation, rts_product_version_query_1002bc50,
                reinterpret_cast<void**>(const_cast<char**>(&frame.text)), const_cast<UINT*>(&frame.length)) != 0) {
                auto* current = reinterpret_cast<const volatile signed char*>(frame.text);
                if (current != nullptr) {
                    auto* end = reinterpret_cast<volatile char*>(rts_product_version_text_1002bba8);
                    while (*end++ != 0) {}
                    --end;
                    auto character = *current;
                    auto* source = current;
                    while (character != 0 && end < rts_product_version_text_1002bba8 + 63) {
                        character = *source++;
                        if (character != ' ') {
                            *end = character == ',' ? '.' : static_cast<char>(character);
                            ++end;
                        }
                        character = *source;
                    }
                    character = *current;
                    *end = 0;
                    std::uint32_t offset = 0;
                    do {
                        while (character == ' ') {
                            ++current;
                            frame.text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(current));
                            character = *current;
                        }
                        if (*current == 0) break;
                        const auto number = product_atoi_10016db7(
                            reinterpret_cast<const char*>(const_cast<const signed char*>(current)));
                        current = reinterpret_cast<const volatile signed char*>(frame.text);
                        *reinterpret_cast<volatile std::uint32_t*>(
                            reinterpret_cast<std::uintptr_t>(rts_product_version_numbers_10058b30) + offset) = number;
                        character = *current;
                        while (character > ' ') {
                            ++current;
                            frame.text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(current));
                            character = *current;
                        }
                        offset += 4;
                    } while (offset < 16);
                }
            }
        }
        ::GlobalFree(allocation);
    }
    return receiver;
}

}
