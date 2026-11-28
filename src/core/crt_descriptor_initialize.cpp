#include "crt_descriptor_startup.h"

#pragma runtime_checks("", off)
// Keep Win32 import reads at their native call sites.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006D0BA0..006D0D5B. Retain live table reads after external calls.
__declspec(noinline) void __cdecl initialize_crt_descriptors_006d0ba0() {
    using Word = std::uint32_t;
    const Word table = reinterpret_cast<Word>(crt_descriptor_blocks_00faeb80);
    auto* const count = reinterpret_cast<volatile Word*>(&crt_descriptor_count_00faec80);
    Word record = reinterpret_cast<Word>(crt_allocate_006c683a(0x480u));
    if (record == 0) crt_message_exit_006c6708(27);
    *reinterpret_cast<volatile Word*>(table) = record;
    *count = 32;
    Word end = record + 0x480u;
    while (record < end) {
        *reinterpret_cast<volatile std::uint8_t*>(record + 4u) &= 0u;
        *reinterpret_cast<volatile Word*>(record) |= 0xffffffffu;
        *reinterpret_cast<volatile Word*>(record + 8u) &= 0u;
        *reinterpret_cast<volatile std::uint8_t*>(record + 5u) = 10;
        const Word current = *reinterpret_cast<const volatile Word*>(table);
        record += 36u;
        end = current + 0x480u;
    }
    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    if (startup.cbReserved2 != 0) {
        const Word reserved = reinterpret_cast<Word>(startup.lpReserved2);
        if (reserved != 0) {
            Word inherited = *reinterpret_cast<const volatile Word*>(reserved);
            Word flags = reserved + 4u;
            Word handles = flags + inherited;
            if (static_cast<std::int32_t>(inherited) >= 2048) inherited = 2048;
            if (static_cast<std::int32_t>(*count) < static_cast<std::int32_t>(inherited)) {
                Word slot = table + 4u;
                do {
                    record = reinterpret_cast<Word>(crt_allocate_006c683a(0x480u));
                    if (record == 0) {
                        inherited = *count;
                        break;
                    }
                    *count += 32u;
                    *reinterpret_cast<volatile Word*>(slot) = record;
                    end = record + 0x480u;
                    while (record < end) {
                        *reinterpret_cast<volatile std::uint8_t*>(record + 4u) &= 0u;
                        *reinterpret_cast<volatile Word*>(record) |= 0xffffffffu;
                        *reinterpret_cast<volatile Word*>(record + 8u) &= 0u;
                        *reinterpret_cast<volatile std::uint8_t*>(record + 5u) = 10;
                        const Word current = *reinterpret_cast<const volatile Word*>(slot);
                        record += 36u;
                        end = current + 0x480u;
                    }
                    slot += 4u;
                } while (static_cast<std::int32_t>(*count) < static_cast<std::int32_t>(inherited));
            }
            for (Word index = 0; static_cast<std::int32_t>(index) < static_cast<std::int32_t>(inherited); ++index) {
                const Word handle = *reinterpret_cast<const volatile Word*>(handles);
                if (handle != 0xffffffffu) {
                    const auto state = *reinterpret_cast<const volatile std::uint8_t*>(flags);
                    if ((state & 1u) != 0 && ((state & 8u) != 0 || GetFileType(reinterpret_cast<HANDLE>(handle)) != 0)) {
                        const Word block = *reinterpret_cast<const volatile Word*>(table + (index >> 5) * 4u);
                        const Word destination = block + (index & 31u) * 36u;
                        *reinterpret_cast<volatile Word*>(destination) = *reinterpret_cast<const volatile Word*>(handles);
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 4u) = *reinterpret_cast<const volatile std::uint8_t*>(flags);
                    }
                }
                handles += 4u;
                flags += 1u;
            }
        }
    }
    for (Word index = 0; index < 3u; ++index) {
        const Word block = *reinterpret_cast<const volatile Word*>(table);
        const Word destination = block + index * 36u;
        auto* const state = reinterpret_cast<volatile std::uint8_t*>(destination + 4u);
        if (*reinterpret_cast<const volatile Word*>(destination) == 0xffffffffu) {
            *state = 0x81;
            const DWORD which = index == 0 ? static_cast<DWORD>(-10) : index == 1 ? static_cast<DWORD>(-11) : static_cast<DWORD>(-12);
            const auto handle = GetStdHandle(which);
            DWORD type = 0;
            if (handle != INVALID_HANDLE_VALUE) type = GetFileType(handle);
            if (handle == INVALID_HANDLE_VALUE || type == 0) *state |= 0x40;
            else {
                *reinterpret_cast<volatile Word*>(destination) = reinterpret_cast<Word>(handle);
                type &= 0xff;
                if (type == 2) *state |= 0x40;
                else if (type == 3) *state |= 8;
            }
        } else *state |= 0x80;
    }
    SetHandleCount(*count);
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
