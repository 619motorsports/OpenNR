#include "session_result_named_startup.h"
#include "interface_startup.h"
#include "network/session_result_native_construction.h"

namespace nr2003::network {
namespace {
#pragma pack(push, 1)
struct ResultClockRow {
    ValueClockEntry const* table;
    double value;
};
struct NamedResultRow {
    const std::uintptr_t* table;
    std::uint8_t before_clocks[0x32];
    ResultClockRow clocks[4];
    std::uint8_t remaining[0x1e1];
};
#pragma pack(pop)
static_assert(sizeof(ResultClockRow) == 12 && sizeof(NamedResultRow) == 0x247);
}

// Main 00414F50 and the named rows in 005BF660.
void initialize_named_result_rows(void* storage) {
    auto* rows = static_cast<volatile NamedResultRow*>(storage);
    for (unsigned i = 0; i < 26; ++i) {
        for (auto& clock : rows[i].clocks) clock.table = value_table_006eccf0;
        rows[i].table = named_table_006ecd38;
    }
}
}

namespace nr2003::core {
// Main 00414F40.
void __cdecl begin_named_results_00414f40() {
    initialize_named_results_00414f50();
}

// Main 00414F50.
void __cdecl initialize_named_results_00414f50() {
    network::initialize_named_result_rows(startup_named_source_00798a78);
}

}
