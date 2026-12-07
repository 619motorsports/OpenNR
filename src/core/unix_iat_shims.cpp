#ifndef _WIN32

#include "platform/win32_compat.h"

#include <netdb.h>
#include <arpa/inet.h>

// Portable LP64 IAT function-pointer slots used by recovered x86 Win32 code
// that originally loaded function pointers from the PE Import Address Table.
extern "C" {
extern void* const game_view_gethostbyname_import = reinterpret_cast<void*>(&::gethostbyname);
extern void* const game_view_inet_addr_import     = reinterpret_cast<void*>(&::inet_addr);
extern void* const game_view_inet_ntoa_import     = reinterpret_cast<void*>(&::inet_ntoa);
extern void* const main_GetVersion_006e9128       = reinterpret_cast<void*>(&::GetVersion);
extern void* const server_leave_critical_section_import = reinterpret_cast<void*>(&::LeaveCriticalSection);
extern void* const lap_crt_data_006e91dc          = reinterpret_cast<void*>(
    static_cast<int (*)(UINT, DWORD, LPCWSTR, int, LPSTR, int, LPCSTR, LPBOOL)>(&::WideCharToMultiByte));
extern void* const lap_crt_data_006e919c          = reinterpret_cast<void*>(&::SetEnvironmentVariableA);
}

#endif // !_WIN32
