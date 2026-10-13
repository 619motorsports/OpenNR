#include "crt_termination.h"

#include <cassert>

namespace nr2003::core {
namespace {
unsigned visits;
void __cdecl first() { visits = visits * 10 + 1; }
void __cdecl second() { visits = visits * 10 + 2; }
}

void check_crt_termination_walker() {
    ExitFunction table[] = {nullptr, first, nullptr, second, first, nullptr};
    visits = 0;
    crt_run_table_006c7bb6(table, table);
    assert(visits == 0);
    crt_run_table_006c7bb6(table + 4, table + 2);
    assert(visits == 0);
    crt_run_table_006c7bb6(table, table + 4);
    assert(visits == 12);
    crt_run_table_006c7bb6(table + 4, table + 6);
    assert(visits == 121);
}

}
