#include "record_bank_startup.h"
#include "record_bank.h"
#include "core/interface_startup.h"
#include "core/crt_startup.h"

namespace nr2003::core {
extern const std::uint8_t background_table_006ece00[];
}

namespace nr2003::network {
void __cdecl initialize_record_bank_00415050() {
    auto* outer = core::startup_background_0079c5b8;
    auto* bank = reinterpret_cast<RecordBankView*>(outer + 0x9f1);
    bank->free_bytes = 0x8000;
    bank->count = 0;
    bank->field_04 = 0;
    *reinterpret_cast<const std::uint8_t* volatile*>(outer) = core::background_table_006ece00;
}

void __cdecl record_bank_exit_00415090() {}

std::int32_t __cdecl register_record_bank_exit_00415080() {
    return core::register_exit_006c4f40(record_bank_exit_00415090);
}

std::int32_t __cdecl start_record_bank_00415040() {
    initialize_record_bank_00415050();
    return register_record_bank_exit_00415080();
}
}
