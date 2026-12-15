#include "../platform/ptr32.h"
#include "crt_descriptor_startup.h"
#include "crt_descriptor_state.h"

// === src/core/crt_descriptor_initialize.cpp ===
#pragma runtime_checks("", off)
// Keep Win32 import reads at their native call sites.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006D0BA0..006D0D5B. Retain live table reads after external calls.
__declspec(noinline) void __cdecl initialize_crt_descriptors_006d0ba0() {
#ifndef _WIN32
    constexpr std::uint32_t kPerBlock = 32u;
    constexpr std::uint32_t kBlockBytes = kPerBlock * static_cast<std::uint32_t>(sizeof(CrtDescriptor));
    auto init_block = [](CrtDescriptor* block) {
        for (std::uint32_t i = 0; i < kPerBlock; ++i) {
            block[i].flags = 0;
            block[i].handle = INVALID_HANDLE_VALUE;
            block[i].lock_initialized = 0;
            block[i].unknown_05[0] = 10;
        }
    };
    auto* const first = static_cast<CrtDescriptor*>(crt_allocate_006c683a(kBlockBytes));
    if (first == nullptr) crt_message_exit_006c6708(27);
    crt_descriptor_blocks_00faeb80[0] = first;
    crt_descriptor_count_00faec80 = kPerBlock;
    init_block(first);

    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    for (DWORD index = 0; index < 3u; ++index) {
        auto& row = crt_descriptor_blocks_00faeb80[0][index];
        if (row.handle == INVALID_HANDLE_VALUE) {
            row.flags = 0x81;
            const DWORD which = index == 0 ? STD_INPUT_HANDLE : index == 1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE;
            const auto handle = GetStdHandle(which);
            DWORD type = 0;
            if (handle != INVALID_HANDLE_VALUE) type = GetFileType(handle);
            if (handle == INVALID_HANDLE_VALUE || type == 0) {
                row.flags |= 0x40;
            } else {
                row.handle = handle;
                type &= 0xffu;
                if (type == FILE_TYPE_CHAR) row.flags |= 0x40;
                else if (type == FILE_TYPE_PIPE) row.flags |= 8;
            }
        } else {
            row.flags |= 0x80;
        }
    }
    SetHandleCount(crt_descriptor_count_00faec80);
#else
    using Word = std::uint32_t;
    const Word table = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80);
    auto* const count = reinterpret_cast<volatile Word*>(&crt_descriptor_count_00faec80);
    Word record = nr::platform::ptr_to_u32(crt_allocate_006c683a(0x480u));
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
        const Word reserved = nr::platform::ptr_to_u32(startup.lpReserved2);
        if (reserved != 0) {
            Word inherited = *reinterpret_cast<const volatile Word*>(reserved);
            Word flags = reserved + 4u;
            Word handles = flags + inherited;
            if (static_cast<std::int32_t>(inherited) >= 2048) inherited = 2048;
            if (static_cast<std::int32_t>(*count) < static_cast<std::int32_t>(inherited)) {
                Word slot = table + 4u;
                do {
                    record = nr::platform::ptr_to_u32(crt_allocate_006c683a(0x480u));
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
                *reinterpret_cast<volatile Word*>(destination) = nr::platform::ptr_to_u32(handle);
                type &= 0xff;
                if (type == 2) *state |= 0x40;
                else if (type == 3) *state |= 8;
            }
        } else *state |= 0x80;
    }
    SetHandleCount(*count);
#endif
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_descriptor_lock.cpp ===
namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct LockWord { volatile std::uint32_t value; };
#pragma pack(pop)
}

// Main 006D7D28. Initialization uses the captured record; entry uses the current block.
void __cdecl crt_lock_descriptor_006d7d28(std::int32_t descriptor) {
#ifndef _WIN32
    auto& row = crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
    if (row.lock_initialized == 0) {
        crt_lock_006d0236(17);
        if (row.lock_initialized == 0) {
            InitializeCriticalSection(&row.lock);
            row.lock_initialized += 1;
        }
        crt_unlock_006d0297(17);
    }
    EnterCriticalSection(&crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].lock);
#else
    const auto value = static_cast<std::uint32_t>(descriptor);
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto offset = (value & 31u) * 36u;
    const auto record = reinterpret_cast<const LockWord*>(slot)->value + offset;
    auto* const initialized = reinterpret_cast<LockWord*>(record + 8u);
    if (initialized->value == 0) {
        crt_lock_006d0236(17);
        if (initialized->value == 0) {
            InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(record + 12u));
            initialized->value = initialized->value + 1u;
        }
        crt_unlock_006d0297(17);
    }
    const auto current = reinterpret_cast<const LockWord*>(slot)->value;
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(current + offset + 12u));
#endif
}

// Main 006D7D87. The native path has no descriptor bound check.
void __cdecl crt_unlock_descriptor_006d7d87(std::int32_t descriptor) {
#ifndef _WIN32
    LeaveCriticalSection(&crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].lock);
#else
    const auto value = static_cast<std::uint32_t>(descriptor);
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto current = reinterpret_cast<const LockWord*>(slot)->value;
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(current + (value & 31u) * 36u + 12u));
#endif
}

}
