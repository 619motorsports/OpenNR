#include "../platform/ptr32.h"
#include "crt_descriptor_startup.h"
#include "crt_formatted_output.h"

// === src/core/crt_descriptor_delete.cpp ===
#pragma runtime_checks("", off)
// Keep critical-section import reads at their native call sites.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006D0D5C..006D0DAF. Keep the record walk separate from the live block slot.
__declspec(noinline) void __cdecl delete_crt_descriptors_006d0d5c() {
    using Word = std::uint32_t;
    const Word table = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80);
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_descriptor_is_tty.cpp ===
namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct DescriptorBlockPointer { volatile std::uint32_t value; };
#pragma pack(pop)
}

// Main 006D711B. The unsigned bound precedes the signed block index.
std::int32_t __cdecl crt_descriptor_is_tty_006d711b(std::int32_t descriptor) {
    const auto value = static_cast<std::uint32_t>(descriptor);
    if (value >= static_cast<volatile std::uint32_t&>(crt_descriptor_count_00faec80)) return 0;
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto base = reinterpret_cast<const DescriptorBlockPointer*>(slot)->value;
    const auto flags = *reinterpret_cast<volatile std::uint8_t*>(base + (value & 31u) * 36u + 4u);
    return flags & 0x40;
}

}
