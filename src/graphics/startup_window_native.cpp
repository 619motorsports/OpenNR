#include "startup_window.h"

namespace nr2003::graphics {

// Original NR2003.exe RTS IAT jumps retain their six-byte encoding and ABI.
__declspec(naked) void* __cdecl startup_handle_005cfe9a() { __asm jmp dword ptr [rtsGetHandle] }
__declspec(naked) const char* __cdecl startup_home_005cfd1a() { __asm jmp dword ptr [fileGetHomeDir] }
__declspec(naked) success __cdecl startup_chdir_005cfd14(const char*) { __asm jmp dword ptr [fileChDir] }
__declspec(naked) success __cdecl startup_allocate_005cfce4(void**, unsigned long) { __asm jmp dword ptr [_memAlloc] }
__declspec(naked) success __cdecl startup_open_005cfd0e(::PapyFile**, const char*) { __asm jmp dword ptr [libfileOpenRead] }
__declspec(naked) const char* __cdecl startup_file_name_005cfea0(::PapyFile*) { __asm jmp dword ptr [fileName] }
__declspec(naked) success __cdecl startup_close_005cfd08(::PapyFile*) { __asm jmp dword ptr [fileClose] }
__declspec(naked) void __cdecl startup_free_005cfccc(void*) { __asm jmp dword ptr [_memFree] }

}
