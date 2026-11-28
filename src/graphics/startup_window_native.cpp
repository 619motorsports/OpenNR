#include "startup_window.h"

namespace nr2003::graphics {

// These entries forward to the rebuilt RTS bindings.
void* __cdecl startup_handle_005cfe9a() { return ::rtsGetHandle(); }
const char* __cdecl startup_home_005cfd1a() { return ::fileGetHomeDir(); }
success __cdecl startup_chdir_005cfd14(const char* path) { return ::fileChDir(path); }
success __cdecl startup_allocate_005cfce4(void** output, unsigned long size) { return ::_memAlloc(output, size); }
success __cdecl startup_open_005cfd0e(::PapyFile** output, const char* path) { return ::libfileOpenRead(output, path); }
const char* __cdecl startup_file_name_005cfea0(::PapyFile* file) { return ::fileName(file); }
success __cdecl startup_close_005cfd08(::PapyFile* file) { return ::fileClose(file); }
void __cdecl startup_free_005cfccc(void* allocation) { ::_memFree(allocation); }

}
