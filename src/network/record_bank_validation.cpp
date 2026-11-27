#include "record_bank_validation.h"
#include "record_validation.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}

namespace nr2003::network {
bool __fastcall validate_record_bank_00540d20(
    RecordBankView* bank, void*, std::int32_t byte_limit,
    const std::uint8_t* volatile* failure) {
    auto count = bank->count;
    const auto previous = static_cast<std::int32_t>(bank->field_04);
    if (previous >= count) bank->field_04 = 0;
    auto current = bank->field_04;
    const auto start = current;
    std::uint32_t consumed = 0;
    while (static_cast<std::int32_t>(current) < count) {
        const auto limit = *reinterpret_cast<volatile std::int32_t*>(&byte_limit);
        if (static_cast<std::int32_t>(consumed) >= limit) break;
        if (consumed != 0 && current == start) break;
        const auto address = reinterpret_cast<std::uintptr_t>(bank) + 8u
            + current * sizeof(RecordEntryView);
        if (!validate_record_00540f30(reinterpret_cast<RecordEntryView*>(address), nullptr)) {
            // Main 00540D8E stores the address of the failure buffer.
            *failure = core::main_zero_state_00761000 + (0x00be0e68 - 0x00761000);
            return false;
        }
        const auto index = bank->field_04;
        const auto size_address = reinterpret_cast<std::uintptr_t>(bank) + 0xcu
            + index * sizeof(RecordEntryView);
        const auto size = *reinterpret_cast<const volatile std::uint32_t*>(size_address);
        count = bank->count;
        consumed += size;
        const auto next = index + 1u;
        bank->field_04 = next;
        if (static_cast<std::int32_t>(next) >= count) bank->field_04 = 0;
        current = bank->field_04;
    }
    return true;
}
}
