#pragma once

#include <winsock2.h>

extern "C" {
__declspec(dllimport) int WSAAPI nr2003_setsockopt(SOCKET, int, int, const char*, int);
__declspec(dllimport) int WSAAPI nr2003_recvfrom(SOCKET, char*, int, int, sockaddr*, int*);
}
