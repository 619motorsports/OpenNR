#include "crt_descriptor_startup.h"

#pragma runtime_checks("", off)
// Keep critical-section import reads at their native call sites.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006D0D5C..006D0DAF. Keep the record walk separate from the live block slot.
__declspec(noinline) void __cdecl delete_crt_descriptors_006d0d5c() {
    using Word = std::uint32_t;
    const Word table = reinterpret_cast<Word>(crt_descriptor_blocks_00faeb80);
    for (Word bank = 0; bank < 64u; ++bank) {
        auto* const slot = reinterpret_cast<volatile Word*>(table + bank * 4u);
        Word record = *slot;
        if (record == 0) continue;
        Word end = record + 0x480u;
        if (record < end) {
            Word lock = record + 12u;
            do {
                if (*reinterpret_cast<const volatile Word*>(lock - 4u) != 0)
                    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(lock));
                const Word current = *slot;
                record += 36u;
                end = current + 0x480u;
                lock += 36u;
            } while (record < end);
        }
        crt_free_006c6751(reinterpret_cast<void*>(*slot));
        *slot &= 0u;
    }
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
