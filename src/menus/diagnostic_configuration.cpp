#include "diagnostic_configuration.h"

static_assert(sizeof(void*) == 4);

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
unsigned char* __cdecl diagnostic_configuration_00656fa0() {
    return diagnostic_configuration_00f9ceb8;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
