#include "startup_window.h"

namespace nr2003::graphics {

// NR2003.exe 004E8E10..004E8E33; the one-slot table supplies this deleting destructor.
StartupDib* __fastcall destroy_startup_dib_004e8e10(StartupDib* dib, void*, std::uint32_t flags) {
    dib->methods = startup_dib_table_006f3810;
    clear_startup_dib_005d7950(dib, nullptr);
    if (flags & 1u) startup_free_005cfccc(dib);
    return dib;
}

}
