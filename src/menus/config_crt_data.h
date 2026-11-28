#pragma once

#include <cstdint>

namespace nr2003::menus::config {
using CrtExit = void(__cdecl*)(std::uint32_t);
using CrtInitializer = void(__cdecl*)();

extern CrtExit volatile crt_exit_00433340;
extern CrtInitializer volatile crt_preterminators_004320d0[2];
extern CrtInitializer volatile crt_terminators_004320dc[1];

struct CrtErrorEntry {
    std::uint32_t code;
    const char* text;
};

struct CrtOldPage {
    std::uint32_t available_units;
    std::uint32_t largest_free_run;
};

struct CrtOldRegion {
    void* next;
    void* previous;
    CrtOldPage* cursor;
    CrtOldPage* first_available;
    std::uintptr_t base;
    std::uintptr_t limit;
    CrtOldPage pages[1024];
    std::uint32_t trailing_words[2];
};

extern const volatile CrtErrorEntry crt_error_table_00433b28[19];
extern CrtOldRegion crt_old_root_00433da0;
extern const volatile std::uint16_t crt_initial_classes_00433844[257];
extern const volatile std::int8_t format_states_0042f9b0[89];
} // namespace nr2003::menus::config
