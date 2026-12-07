#include "../platform/ptr32.h"
#include "crt_descriptor_startup.h"

#pragma runtime_checks("", off)
// Keep Win32 import reads at their native call sites.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006D7A21, 291 bytes. Keep captured records and live block bounds separate.
__declspec(noinline) std::int32_t __cdecl allocate_crt_descriptor_006d7a21() {
    using Word = std::uint32_t;
    Word result = 0xffffffffu;
    crt_lock_006d0236(18);
    const Word table = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80);
    for (Word bank = 0; bank < 64u; ++bank) {
        const Word slot = table + bank * 4u;
        Word record = *reinterpret_cast<const volatile Word*>(slot);
        if (record != 0) {
            Word end = record + 0x480u;
            while (record < end) {
                if ((*reinterpret_cast<const volatile std::uint8_t*>(record + 4u) & 1u) == 0) {
                    auto* const initialized = reinterpret_cast<volatile Word*>(record + 8u);
                    if (*initialized == 0) {
                        crt_lock_006d0236(17);
                        if (*initialized == 0) {
                            InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(record + 12u));
                            *initialized += 1u;
                        }
                        crt_unlock_006d0297(17);
                    }
                    auto* const lock = reinterpret_cast<CRITICAL_SECTION*>(record + 12u);
                    EnterCriticalSection(lock);
                    if ((*reinterpret_cast<const volatile std::uint8_t*>(record + 4u) & 1u) == 0) {
                        *reinterpret_cast<volatile Word*>(record) |= 0xffffffffu;
                        const Word difference = record - *reinterpret_cast<const volatile Word*>(slot);
                        result = static_cast<Word>(static_cast<std::int32_t>(difference) / 36) + bank * 32u;
                        if (result != 0xffffffffu) goto finished;
                        // Native sentinel advances without releasing the selected record lock.
                        break;
                    }
                    LeaveCriticalSection(lock);
                }
                const Word current = *reinterpret_cast<const volatile Word*>(slot);
                record += 36u;
                end = current + 0x480u;
            }
        } else {
            const Word allocation = nr::platform::ptr_to_u32(crt_allocate_006c683a(0x480u));
            if (allocation == 0) goto finished;
            static_cast<volatile Word&>(crt_descriptor_count_00faec80) += 32u;
            Word end = allocation + 0x480u;
            *reinterpret_cast<volatile Word*>(slot) = allocation;
            record = allocation;
            while (record < end) {
                *reinterpret_cast<volatile std::uint8_t*>(record + 4u) &= 0u;
                *reinterpret_cast<volatile Word*>(record) |= 0xffffffffu;
                *reinterpret_cast<volatile Word*>(record + 8u) &= 0u;
                *reinterpret_cast<volatile std::uint8_t*>(record + 5u) = 10;
                const Word current = *reinterpret_cast<const volatile Word*>(slot);
                record += 36u;
                end = current + 0x480u;
            }
            result = bank * 32u;
            crt_lock_descriptor_006d7d28(static_cast<std::int32_t>(result));
            goto finished;
        }
    }
finished:
    crt_unlock_006d0297(18);
    return static_cast<std::int32_t>(result);
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
