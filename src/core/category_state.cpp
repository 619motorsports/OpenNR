#include "series_selection.h"
#include "crt_startup.h"

namespace nr2003 {
namespace core {

// Main 00599520: initialize first, then register the native exit callback.
void __cdecl initialize_category_00599520() {
    initialize_category_state_00599530();
    register_category_cleanup_00599540();
}

// Main 00599530; receiver 00D9568C.
void __cdecl initialize_category_state_00599530() {
    category_state_00d9568c.initialize_00599560(0);
}

// Main 00599540; callback 00599550.
std::int32_t __cdecl register_category_cleanup_00599540() {
    return register_exit_006c4f40(cleanup_category_state_00599550);
}

// Main 00599550: the registered callback only restores the table.
void __cdecl cleanup_category_state_00599550() {
    category_state_00d9568c.reset_table_00599590();
}

// Main 00599560..0059958D; capture the argument before writing the receiver.
CategoryState* __thiscall CategoryState::initialize_00599560(std::int32_t value) {
    const auto initial = static_cast<volatile std::int32_t&>(value);
    static_cast<void** volatile&>(table) = category_table_006f6d8c;
    static_cast<volatile std::int32_t&>(category) =
        valid_category_005996f0(initial) != 0 ? initial : 0;
    return this;
}

// Main 00599590..00599596; category remains unchanged.
void __thiscall CategoryState::reset_table_00599590() {
    static_cast<void** volatile&>(table) = category_table_006f6d8c;
}


std::int32_t __thiscall CategoryState::set_category_005995a0(std::int32_t value) {
    using Validate = std::uint8_t (__thiscall*)(CategoryState*, std::int32_t);
    if (reinterpret_cast<Validate>(table[0x1C / 4])(this, value) != 0) {
        category = value;
        return 1;
    }
    return 0;
}

std::int32_t __thiscall CategoryState::valid_category_005996f0(std::int32_t value) {
    return value >= 0 && value < 4 ? 1 : 0;
}

}
}
