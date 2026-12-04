#pragma once

#include <winsock2.h>

// Native WSOCK32 ordinals 21 and 17 use these SDK import names.
#pragma comment(linker, "/alternatename:__imp__nr2003_setsockopt@20=__imp__setsockopt@20")
#pragma comment(linker, "/alternatename:__imp__nr2003_recvfrom@24=__imp__recvfrom@24")

extern "C" {
__declspec(dllimport) int WSAAPI nr2003_setsockopt(SOCKET, int, int, const char*, int);
__declspec(dllimport) int WSAAPI nr2003_recvfrom(SOCKET, char*, int, int, sockaddr*, int*);
}
