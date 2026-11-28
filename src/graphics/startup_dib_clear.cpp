#include "startup_dib.h"

#include <Windows.h>

namespace nr2003::graphics {

// NR2003.exe 005D7950..005D7993. The previous bitmap field remains unchanged.
void __fastcall clear_startup_dib_005d7950(StartupDib* dib, void*) {
    if (dib->memory_dc) {
        SelectObject(static_cast<HDC>(dib->memory_dc), dib->previous_bitmap);
        DeleteDC(static_cast<HDC>(dib->memory_dc));
        dib->memory_dc = nullptr;
    }
    if (dib->bitmap) {
        DeleteObject(dib->bitmap);
        dib->pixels = nullptr;
        dib->bitmap = nullptr;
    }
}

}
