#pragma once

// Force-includable Win32 compatibility layer for non-Windows (LP64 POSIX:
// Linux x86_64 and Apple Silicon macOS arm64).
// On Windows (_WIN32), this header is a no-op.

#ifndef _WIN32

#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

// -----------------------------------------------------------------------------
// Calling conventions & __declspec mapping
// -----------------------------------------------------------------------------

#ifndef __cdecl
#define __cdecl
#endif
#ifndef __stdcall
#define __stdcall
#endif
#ifndef __thiscall
#define __thiscall
#endif
#ifndef __fastcall
#define __fastcall
#endif
#ifndef WINAPI
#define WINAPI
#endif
#ifndef WINAPIV
#define WINAPIV
#endif
#ifndef CALLBACK
#define CALLBACK
#endif
#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef PASCAL
#define PASCAL
#endif
#ifndef CDECL
#define CDECL
#endif
#ifndef STDMETHODCALLTYPE
#define STDMETHODCALLTYPE
#endif
#ifndef STDMETHODIMP
#define STDMETHODIMP HRESULT STDMETHODCALLTYPE
#endif
#ifndef STDMETHODIMP_
#define STDMETHODIMP_(type) type STDMETHODCALLTYPE
#endif
#ifndef STDMETHOD
#define STDMETHOD(method) virtual HRESULT STDMETHODCALLTYPE method
#endif
#ifndef STDMETHOD_
#define STDMETHOD_(type, method) virtual type STDMETHODCALLTYPE method
#endif
#ifndef PURE
#define PURE = 0
#endif

#ifndef __declspec
#define NR_DECLSPEC_noinline          __attribute__((noinline))
#define NR_DECLSPEC_noreturn          __attribute__((noreturn))
#define NR_DECLSPEC_dllexport         __attribute__((visibility("default")))
#define NR_DECLSPEC_dllimport
#define NR_DECLSPEC_safebuffers
#define NR_DECLSPEC_align(x)          __attribute__((aligned(x)))
#define NR_DECLSPEC_allocate(x)
#define NR_DECLSPEC_novtable
#define NR_DECLSPEC_naked
#define NR_DECLSPEC_selectany         __attribute__((weak))
#define NR_DECLSPEC_thread            __thread
#define NR_DECLSPEC_deprecated(...)   __attribute__((deprecated))
#define NR_DECLSPEC_EXPAND(x)         NR_DECLSPEC_##x
#define __declspec(x)                 NR_DECLSPEC_EXPAND(x)
#endif

#ifndef __forceinline
#define __forceinline __attribute__((always_inline)) inline
#endif

#ifndef UNREFERENCED_PARAMETER
#define UNREFERENCED_PARAMETER(P) (void)(P)
#endif

// -----------------------------------------------------------------------------
// Fixed-width Win32 primitive types
// -----------------------------------------------------------------------------

using BYTE      = std::uint8_t;
using UCHAR     = std::uint8_t;
using BOOLEAN   = std::uint8_t;
using CHAR      = char;
using WCHAR     = std::uint16_t;
using SHORT     = std::int16_t;
using USHORT    = std::uint16_t;
using WORD      = std::uint16_t;
using ATOM      = std::uint16_t;
using INT       = std::int32_t;
using UINT      = std::uint32_t;
using LONG      = std::int32_t;
using ULONG     = std::uint32_t;
using DWORD     = std::uint32_t;
using BOOL      = std::int32_t;
using LONGLONG  = std::int64_t;
using ULONGLONG = std::uint64_t;
using DWORD64   = std::uint64_t;
using QWORD     = std::uint64_t;
using FLOAT     = float;
using DOUBLE    = double;
using VOID      = void;

using INT8      = std::int8_t;
using UINT8     = std::uint8_t;
using INT16     = std::int16_t;
using UINT16    = std::uint16_t;
using INT32     = std::int32_t;
using UINT32    = std::uint32_t;
using INT64     = std::int64_t;
using UINT64    = std::uint64_t;

using INT_PTR   = std::intptr_t;
using UINT_PTR  = std::uintptr_t;
using LONG_PTR  = std::intptr_t;
using ULONG_PTR = std::uintptr_t;
using DWORD_PTR = std::uintptr_t;
using SIZE_T    = std::size_t;
using SSIZE_T   = std::intptr_t;

using WPARAM    = std::uintptr_t;
using LPARAM    = std::intptr_t;
using LRESULT   = std::intptr_t;

using LPSTR     = char*;
using PSTR      = char*;
using LPCSTR    = const char*;
using PCSTR     = const char*;
using LPWSTR    = WCHAR*;
using PWSTR     = WCHAR*;
using LPCWSTR   = const WCHAR*;
using PCWSTR    = const WCHAR*;
using LPVOID    = void*;
using PVOID     = void*;
using LPCVOID   = const void*;
using LPBYTE    = BYTE*;
using PBYTE     = BYTE*;
using LPWORD    = WORD*;
using PWORD     = WORD*;
using LPDWORD   = DWORD*;
using PDWORD    = DWORD*;
using LPLONG    = LONG*;
using PLONG     = LONG*;
using LPINT     = INT*;
using PINT      = INT*;
using LPUINT    = UINT*;
using PUINT     = UINT*;
using LPBOOL    = BOOL*;
using PBOOL     = BOOL*;
using LPFLOAT   = FLOAT*;

using HANDLE    = void*;
using PHANDLE   = HANDLE*;
using LPHANDLE  = HANDLE*;
using HWND      = void*;
using HMODULE   = void*;
using HINSTANCE = void*;
using HDC       = void*;
using HGLRC     = void*;
using HBRUSH    = void*;
using HCURSOR   = void*;
using HICON     = void*;
using HMENU     = void*;
using HFONT     = void*;
using HBITMAP   = void*;
using HPEN      = void*;
using HRGN      = void*;
using HGDIOBJ   = void*;
using HGLOBAL   = void*;
using HLOCAL    = void*;
using HRSRC     = void*;
using HKEY      = void*;
using HDROP     = void*;
using HMONITOR  = void*;
using HMMIO     = void*;

using HRESULT   = std::int32_t;
using NTSTATUS  = std::int32_t;
using MMRESULT  = UINT;
using FOURCC    = DWORD;
using COLORREF  = DWORD;
using LCID      = DWORD;
using LANGID    = WORD;
using REGSAM    = DWORD;
using D3DVALUE  = float;

using SOCKET    = int;
using FARPROC   = std::intptr_t (*)();
using PROC      = std::intptr_t (*)();

// -----------------------------------------------------------------------------
// Fundamental constants & helper macros
// -----------------------------------------------------------------------------

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef MAX_PATH
#define MAX_PATH 260
#endif

#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE (reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(-1)))
#endif
#ifndef INVALID_FILE_ATTRIBUTES
#define INVALID_FILE_ATTRIBUTES (static_cast<DWORD>(0xFFFFFFFFu))
#endif
#ifndef INVALID_SET_FILE_POINTER
#define INVALID_SET_FILE_POINTER (static_cast<DWORD>(0xFFFFFFFFu))
#endif
#ifndef INVALID_FILE_SIZE
#define INVALID_FILE_SIZE (static_cast<DWORD>(0xFFFFFFFFu))
#endif
#ifndef INVALID_SOCKET
#define INVALID_SOCKET (-1)
#endif
#ifndef SOCKET_ERROR
#define SOCKET_ERROR (-1)
#endif

#ifndef MAKEWORD
#define MAKEWORD(a, b) ((WORD)(((BYTE)(((DWORD_PTR)(a)) & 0xff)) | ((WORD)((BYTE)(((DWORD_PTR)(b)) & 0xff))) << 8))
#endif
#ifndef MAKELONG
#define MAKELONG(a, b) ((LONG)(((WORD)(((DWORD_PTR)(a)) & 0xffff)) | ((DWORD)((WORD)(((DWORD_PTR)(b)) & 0xffff))) << 16))
#endif
#ifndef LOWORD
#define LOWORD(l) ((WORD)(((DWORD_PTR)(l)) & 0xffff))
#endif
#ifndef HIWORD
#define HIWORD(l) ((WORD)((((DWORD_PTR)(l)) >> 16) & 0xffff))
#endif
#ifndef LOBYTE
#define LOBYTE(w) ((BYTE)(((DWORD_PTR)(w)) & 0xff))
#endif
#ifndef HIBYTE
#define HIBYTE(w) ((BYTE)((((DWORD_PTR)(w)) >> 8) & 0xff))
#endif
#ifndef MAKEINTRESOURCEA
#define MAKEINTRESOURCEA(i) ((LPSTR)((ULONG_PTR)((WORD)(i))))
#endif
#ifndef RGB
#define RGB(r, g, b) ((COLORREF)(((BYTE)(r) | ((WORD)((BYTE)(g)) << 8)) | (((DWORD)(BYTE)(b)) << 16)))
#endif
#ifndef mmioFOURCC
#define mmioFOURCC(ch0, ch1, ch2, ch3) \
    ((DWORD)(BYTE)(ch0) | ((DWORD)(BYTE)(ch1) << 8) | ((DWORD)(BYTE)(ch2) << 16) | ((DWORD)(BYTE)(ch3) << 24))
#endif

// HRESULT status codes
#ifndef S_OK
#define S_OK                       ((HRESULT)0L)
#endif
#ifndef S_FALSE
#define S_FALSE                    ((HRESULT)1L)
#endif
#ifndef E_NOTIMPL
#define E_NOTIMPL                  ((HRESULT)0x80004001L)
#endif
#ifndef E_NOINTERFACE
#define E_NOINTERFACE              ((HRESULT)0x80004002L)
#endif
#ifndef E_POINTER
#define E_POINTER                  ((HRESULT)0x80004003L)
#endif
#ifndef E_FAIL
#define E_FAIL                     ((HRESULT)0x80004005L)
#endif
#ifndef E_OUTOFMEMORY
#define E_OUTOFMEMORY              ((HRESULT)0x8007000EL)
#endif
#ifndef E_INVALIDARG
#define E_INVALIDARG               ((HRESULT)0x80070057L)
#endif
#ifndef CLASS_E_CLASSNOTAVAILABLE
#define CLASS_E_CLASSNOTAVAILABLE  ((HRESULT)0x80040111L)
#endif
#ifndef SUCCEEDED
#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#endif
#ifndef FAILED
#define FAILED(hr) (((HRESULT)(hr)) < 0)
#endif

// Win32 error codes
#ifndef ERROR_SUCCESS
#define ERROR_SUCCESS              0u
#define ERROR_FILE_NOT_FOUND       2u
#define ERROR_PATH_NOT_FOUND       3u
#define ERROR_ACCESS_DENIED        5u
#define ERROR_INVALID_HANDLE       6u
#define ERROR_NOT_ENOUGH_MEMORY    8u
#define ERROR_NO_MORE_FILES        18u
#define ERROR_SHARING_VIOLATION    32u
#define ERROR_FILE_EXISTS          80u
#define ERROR_INVALID_PARAMETER    87u
#define ERROR_INSUFFICIENT_BUFFER  122u
#define ERROR_MOD_NOT_FOUND        126u
#define ERROR_PROC_NOT_FOUND       127u
#define ERROR_ALREADY_EXISTS       183u
#define ERROR_MORE_DATA            234u
#endif

// Wait / sync constants
#ifndef INFINITE
#define INFINITE                   0xFFFFFFFFu
#define WAIT_OBJECT_0              0x00000000u
#define WAIT_ABANDONED             0x00000080u
#define WAIT_TIMEOUT               0x00000102u
#define WAIT_FAILED                0xFFFFFFFFu
#endif

// Memory constants
#ifndef HEAP_ZERO_MEMORY
#define HEAP_ZERO_MEMORY           0x00000008u
#define MEM_COMMIT                 0x00001000u
#define MEM_RESERVE                0x00002000u
#define MEM_DECOMMIT               0x00004000u
#define MEM_RELEASE                0x00008000u
#define PAGE_NOACCESS              0x01u
#define PAGE_READONLY              0x02u
#define PAGE_READWRITE             0x04u
#define PAGE_EXECUTE_READ          0x20u
#define PAGE_EXECUTE_READWRITE     0x40u
#define GMEM_FIXED                 0x0000u
#define GMEM_MOVEABLE              0x0002u
#define GMEM_ZEROINIT              0x0040u
#define GPTR                       (GMEM_FIXED | GMEM_ZEROINIT)
#define GHND                       (GMEM_MOVEABLE | GMEM_ZEROINIT)
#endif

// File constants
#ifndef GENERIC_READ
#define GENERIC_READ               0x80000000u
#define GENERIC_WRITE              0x40000000u
#define GENERIC_EXECUTE            0x20000000u
#define GENERIC_ALL                0x10000000u
#define FILE_SHARE_READ            0x00000001u
#define FILE_SHARE_WRITE           0x00000002u
#define FILE_SHARE_DELETE          0x00000004u
#define CREATE_NEW                 1u
#define CREATE_ALWAYS              2u
#define OPEN_EXISTING              3u
#define OPEN_ALWAYS                4u
#define TRUNCATE_EXISTING          5u
#define FILE_ATTRIBUTE_READONLY    0x00000001u
#define FILE_ATTRIBUTE_HIDDEN      0x00000002u
#define FILE_ATTRIBUTE_SYSTEM      0x00000004u
#define FILE_ATTRIBUTE_DIRECTORY   0x00000010u
#define FILE_ATTRIBUTE_ARCHIVE     0x00000020u
#define FILE_ATTRIBUTE_NORMAL      0x00000080u
#define FILE_BEGIN                 0u
#define FILE_CURRENT               1u
#define FILE_END                   2u
#endif

// WinSock constants
#ifndef WSAEWOULDBLOCK
#define WSAEINTR                   EINTR
#define WSAEACCES                  EACCES
#define WSAEFAULT                  EFAULT
#define WSAEINVAL                  EINVAL
#define WSAEWOULDBLOCK             EWOULDBLOCK
#define WSAEINPROGRESS             EINPROGRESS
#define WSAEALREADY                EALREADY
#define WSAEMSGSIZE                EMSGSIZE
#define WSAEADDRINUSE              EADDRINUSE
#define WSAEADDRNOTAVAIL           EADDRNOTAVAIL
#define WSAENETDOWN                ENETDOWN
#define WSAENETUNREACH             ENETUNREACH
#define WSAECONNABORTED            ECONNABORTED
#define WSAECONNRESET              ECONNRESET
#define WSAENOBUFS                 ENOBUFS
#define WSAEISCONN                 EISCONN
#define WSAENOTCONN                ENOTCONN
#define WSAETIMEDOUT               ETIMEDOUT
#define WSAECONNREFUSED            ECONNREFUSED
#define WSAEHOSTUNREACH            EHOSTUNREACH
#endif

// Windowing constants
#ifndef WM_NULL
#define WM_NULL                    0x0000u
#define WM_CREATE                  0x0001u
#define WM_DESTROY                 0x0002u
#define WM_MOVE                    0x0003u
#define WM_SIZE                    0x0005u
#define WM_ACTIVATE                0x0006u
#define WM_SETFOCUS                0x0007u
#define WM_KILLFOCUS               0x0008u
#define WM_PAINT                   0x000Fu
#define WM_CLOSE                   0x0010u
#define WM_QUIT                    0x0012u
#define WM_ERASEBKGND              0x0014u
#define WM_SHOWWINDOW              0x0018u
#define WM_ACTIVATEAPP             0x001Cu
#define WM_SETCURSOR               0x0020u
#define WM_MOUSEACTIVATE           0x0021u
#define WM_GETMINMAXINFO           0x0024u
#define WM_WINDOWPOSCHANGING       0x0046u
#define WM_WINDOWPOSCHANGED        0x0047u
#define WM_NCDESTROY               0x0082u
#define WM_KEYDOWN                 0x0100u
#define WM_KEYUP                   0x0101u
#define WM_CHAR                    0x0102u
#define WM_DEADCHAR                0x0103u
#define WM_SYSKEYDOWN              0x0104u
#define WM_SYSKEYUP                0x0105u
#define WM_SYSCHAR                 0x0106u
#define WM_COMMAND                 0x0111u
#define WM_SYSCOMMAND              0x0112u
#define WM_TIMER                   0x0113u
#define WM_MOUSEMOVE               0x0200u
#define WM_LBUTTONDOWN             0x0201u
#define WM_LBUTTONUP               0x0202u
#define WM_LBUTTONDBLCLK           0x0203u
#define WM_RBUTTONDOWN             0x0204u
#define WM_RBUTTONUP               0x0205u
#define WM_RBUTTONDBLCLK           0x0206u
#define WM_MBUTTONDOWN             0x0207u
#define WM_MBUTTONUP               0x0208u
#define WM_MBUTTONDBLCLK           0x0209u
#define WM_MOUSEWHEEL              0x020Au
#define WM_USER                    0x0400u
#endif

#ifndef WS_OVERLAPPED
#define WS_OVERLAPPED              0x00000000u
#define WS_POPUP                   0x80000000u
#define WS_CHILD                   0x40000000u
#define WS_MINIMIZE                0x20000000u
#define WS_VISIBLE                 0x10000000u
#define WS_DISABLED                0x08000000u
#define WS_CLIPSIBLINGS            0x04000000u
#define WS_CLIPCHILDREN            0x02000000u
#define WS_MAXIMIZE                0x01000000u
#define WS_CAPTION                 0x00C00000u
#define WS_BORDER                  0x00800000u
#define WS_DLGFRAME                0x00400000u
#define WS_SYSMENU                 0x00080000u
#define WS_THICKFRAME              0x00040000u
#define WS_MINIMIZEBOX             0x00020000u
#define WS_MAXIMIZEBOX             0x00010000u
#define WS_OVERLAPPEDWINDOW        (WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX)
#define WS_EX_TOPMOST              0x00000008u
#define WS_EX_APPWINDOW            0x00040000u
#define CS_VREDRAW                 0x0001u
#define CS_HREDRAW                 0x0002u
#define CS_DBLCLKS                 0x0008u
#define CS_OWNDC                   0x0020u
#define GWL_WNDPROC                (-4)
#define GWL_HINSTANCE              (-6)
#define GWL_STYLE                  (-16)
#define GWL_EXSTYLE                (-20)
#define GWL_USERDATA               (-21)
#define GWL_ID                     (-12)
#define SW_HIDE                    0
#define SW_SHOWNORMAL              1
#define SW_NORMAL                  1
#define SW_SHOWMINIMIZED           2
#define SW_SHOWMAXIMIZED           3
#define SW_MAXIMIZE                3
#define SW_SHOWNOACTIVATE          4
#define SW_SHOW                    5
#define SW_MINIMIZE                6
#define SW_RESTORE                 9
#define SW_SHOWDEFAULT             10
#define PM_NOREMOVE                0x0000u
#define PM_REMOVE                  0x0001u
#define PM_NOYIELD                 0x0002u
#define MB_OK                      0x00000000u
#define MB_OKCANCEL                0x00000001u
#define MB_YESNOCANCEL             0x00000003u
#define MB_YESNO                   0x00000004u
#define MB_ICONHAND                0x00000010u
#define MB_ICONERROR               MB_ICONHAND
#define MB_ICONWARNING             0x00000030u
#define MB_ICONINFORMATION         0x00000040u
#define IDOK                       1
#define IDCANCEL                   2
#define IDYES                      6
#define IDNO                       7
#define MK_LBUTTON                 0x0001u
#define MK_RBUTTON                 0x0002u
#define MK_SHIFT                   0x0004u
#define MK_CONTROL                 0x0008u
#define MK_MBUTTON                 0x0010u
#define SM_CXSCREEN                0
#define SM_CYSCREEN                1
#define ENUM_CURRENT_SETTINGS      ((DWORD)-1)
#define ENUM_REGISTRY_SETTINGS     ((DWORD)-2)
#define CDS_FULLSCREEN             0x00000004u
#define CDS_TEST                   0x00000002u
#define DISP_CHANGE_SUCCESSFUL     0
#define DM_BITSPERPEL              0x00040000u
#define DM_PELSWIDTH               0x00080000u
#define DM_PELSHEIGHT              0x00100000u
#define DM_DISPLAYFREQUENCY        0x00400000u
#endif

// Virtual key codes
#ifndef VK_BACK
#define VK_LBUTTON                 0x01
#define VK_RBUTTON                 0x02
#define VK_MBUTTON                 0x04
#define VK_BACK                    0x08
#define VK_TAB                     0x09
#define VK_RETURN                  0x0D
#define VK_SHIFT                   0x10
#define VK_CONTROL                 0x11
#define VK_MENU                    0x12
#define VK_PAUSE                   0x13
#define VK_CAPITAL                 0x14
#define VK_ESCAPE                  0x1B
#define VK_SPACE                   0x20
#define VK_PRIOR                   0x21
#define VK_NEXT                    0x22
#define VK_END                     0x23
#define VK_HOME                    0x24
#define VK_LEFT                    0x25
#define VK_UP                      0x26
#define VK_RIGHT                   0x27
#define VK_DOWN                    0x28
#define VK_SNAPSHOT                0x2C
#define VK_INSERT                  0x2D
#define VK_DELETE                  0x2E
#define VK_NUMPAD0                 0x60
#define VK_NUMPAD1                 0x61
#define VK_NUMPAD2                 0x62
#define VK_NUMPAD3                 0x63
#define VK_NUMPAD4                 0x64
#define VK_NUMPAD5                 0x65
#define VK_NUMPAD6                 0x66
#define VK_NUMPAD7                 0x67
#define VK_NUMPAD8                 0x68
#define VK_NUMPAD9                 0x69
#define VK_MULTIPLY                0x6A
#define VK_ADD                     0x6B
#define VK_SUBTRACT                0x6D
#define VK_DECIMAL                 0x6E
#define VK_DIVIDE                  0x6F
#define VK_F1                      0x70
#define VK_F2                      0x71
#define VK_F3                      0x72
#define VK_F4                      0x73
#define VK_F5                      0x74
#define VK_F6                      0x75
#define VK_F7                      0x76
#define VK_F8                      0x77
#define VK_F9                      0x78
#define VK_F10                     0x79
#define VK_F11                     0x7A
#define VK_F12                     0x7B
#define VK_NUMLOCK                 0x90
#define VK_SCROLL                  0x91
#define VK_LSHIFT                  0xA0
#define VK_RSHIFT                  0xA1
#define VK_LCONTROL                0xA2
#define VK_RCONTROL                0xA3
#define VK_LMENU                   0xA4
#define VK_RMENU                   0xA5
#define VK_OEM_1                   0xBA
#define VK_OEM_PLUS                0xBB
#define VK_OEM_COMMA               0xBC
#define VK_OEM_MINUS               0xBD
#define VK_OEM_PERIOD              0xBE
#define VK_OEM_2                   0xBF
#define VK_OEM_3                   0xC0
#define VK_OEM_4                   0xDB
#define VK_OEM_5                   0xDC
#define VK_OEM_6                   0xDD
#define VK_OEM_7                   0xDE
#endif

// DirectSound & MMIO constants
#ifndef WAVE_FORMAT_PCM
#define WAVE_FORMAT_PCM            1
#endif
#ifndef DS_OK
#define DS_OK                      S_OK
#define DSERR_GENERIC              E_FAIL
#define DSERR_INVALIDPARAM         E_INVALIDARG
#define DSERR_OUTOFMEMORY          E_OUTOFMEMORY
#define DSERR_UNSUPPORTED          E_NOTIMPL
#define DSERR_NOINTERFACE          E_NOINTERFACE
#define DSERR_CONTROLUNAVAIL       ((HRESULT)0x8878001EL)
#define DSERR_INVALIDCALL          ((HRESULT)0x88780032L)
#define DSERR_PRIOLEVELNEEDED      ((HRESULT)0x88780046L)
#define DSERR_BUFFERLOST           ((HRESULT)0x88780096L)
#define DSERR_NODRIVER             ((HRESULT)0x88780078L)

#define DSBCAPS_PRIMARYBUFFER      0x00000001u
#define DSBCAPS_STATIC             0x00000002u
#define DSBCAPS_LOCHARDWARE        0x00000004u
#define DSBCAPS_LOCSOFTWARE        0x00000008u
#define DSBCAPS_CTRL3D             0x00000010u
#define DSBCAPS_CTRLFREQUENCY      0x00000020u
#define DSBCAPS_CTRLPAN            0x00000040u
#define DSBCAPS_CTRLVOLUME         0x00000080u
#define DSBCAPS_CTRLPOSITIONNOTIFY 0x00000100u
#define DSBCAPS_STICKYFOCUS        0x00004000u
#define DSBCAPS_GLOBALFOCUS        0x00008000u
#define DSBCAPS_GETCURRENTPOSITION2 0x00010000u
#define DSBCAPS_MUTE3DATMAXDISTANCE 0x00020000u

#define DSBPLAY_LOOPING            0x00000001u
#define DSBSTATUS_PLAYING          0x00000001u
#define DSBSTATUS_BUFFERLOST       0x00000002u
#define DSBSTATUS_LOOPING          0x00000004u
#define DSBLOCK_FROMWRITECURSOR    0x00000001u
#define DSBLOCK_ENTIREBUFFER       0x00000002u

#define DSSCL_NORMAL               0x00000001u
#define DSSCL_PRIORITY             0x00000002u
#define DSSCL_EXCLUSIVE            0x00000003u
#define DSSCL_WRITEPRIMARY         0x00000004u

#define DSBVOLUME_MIN              (-10000)
#define DSBVOLUME_MAX              0
#define DSBPAN_LEFT                (-10000)
#define DSBPAN_CENTER              0
#define DSBPAN_RIGHT               10000
#define DSBFREQUENCY_ORIGINAL      0u

#define DS3DMODE_NORMAL            0x00000000u
#define DS3DMODE_HEADRELATIVE      0x00000001u
#define DS3DMODE_DISABLE           0x00000002u
#define DS3D_IMMEDIATE             0x00000000u
#define DS3D_DEFERRED              0x00000001u
#define DS3D_DEFAULTDISTANCEFACTOR 1.0f
#define DS3D_DEFAULTROLLOFFFACTOR  1.0f
#define DS3D_DEFAULTDOPPLERFACTOR  1.0f
#endif

#ifndef MMSYSERR_NOERROR
#define MMSYSERR_NOERROR           0u
#define MMSYSERR_ERROR             1u
#define MMIOERR_BASE               256u
#define MMIOERR_FILENOTFOUND       (MMIOERR_BASE + 1u)
#define MMIOERR_OUTOFMEMORY        (MMIOERR_BASE + 2u)
#define MMIOERR_CANNOTOPEN         (MMIOERR_BASE + 3u)
#define MMIOERR_CANNOTCLOSE        (MMIOERR_BASE + 4u)
#define MMIOERR_CANNOTREAD         (MMIOERR_BASE + 5u)
#define MMIOERR_CANNOTWRITE        (MMIOERR_BASE + 6u)
#define MMIOERR_CANNOTSEEK         (MMIOERR_BASE + 7u)
#define MMIOERR_CHUNKNOTFOUND      (MMIOERR_BASE + 9u)
#define MMIO_READ                  0x00000000u
#define MMIO_WRITE                 0x00000001u
#define MMIO_READWRITE             0x00000002u
#define MMIO_ALLOCBUF              0x00010000u
#define MMIO_FINDCHUNK             0x0010u
#define MMIO_FINDRIFF              0x0020u
#define MMIO_FINDLIST              0x0040u
#define FOURCC_RIFF                mmioFOURCC('R', 'I', 'F', 'F')
#define FOURCC_LIST                mmioFOURCC('L', 'I', 'S', 'T')
#define FOURCC_MEM                 mmioFOURCC('M', 'E', 'M', ' ')
#endif

// CRT floating-point control masks
#ifndef _MCW_PC
#define _MCW_EM                    0x0008001Fu
#define _MCW_IC                    0x00040000u
#define _MCW_RC                    0x00000300u
#define _MCW_PC                    0x00030000u
#define _PC_24                     0x00020000u
#define _PC_53                     0x00010000u
#define _PC_64                     0x00000000u
#define _RC_NEAR                   0x00000000u
#define _RC_DOWN                   0x00000100u
#define _RC_UP                     0x00000200u
#define _RC_CHOP                   0x00000300u
#define _CW_DEFAULT                (_RC_NEAR | _PC_53 | _MCW_EM)
#endif

// -----------------------------------------------------------------------------
// Win32 structures
// -----------------------------------------------------------------------------

union LARGE_INTEGER {
    struct {
        DWORD LowPart;
        LONG  HighPart;
    };
    struct {
        DWORD LowPart;
        LONG  HighPart;
    } u;
    LONGLONG QuadPart;
};

union ULARGE_INTEGER {
    struct {
        DWORD LowPart;
        DWORD HighPart;
    };
    struct {
        DWORD LowPart;
        DWORD HighPart;
    } u;
    ULONGLONG QuadPart;
};

struct RECT {
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
};
using PRECT   = RECT*;
using LPRECT  = RECT*;
using LPCRECT = const RECT*;

struct POINT {
    LONG x;
    LONG y;
};
using PPOINT  = POINT*;
using LPPOINT = POINT*;

struct SIZE {
    LONG cx;
    LONG cy;
};
using PSIZE  = SIZE*;
using LPSIZE = SIZE*;

struct GUID {
    DWORD Data1;
    WORD  Data2;
    WORD  Data3;
    BYTE  Data4[8];
};
using IID      = GUID;
using CLSID    = GUID;
using LPGUID   = GUID*;
using LPCGUID  = const GUID*;
using REFGUID  = const GUID&;
using REFIID   = const IID&;
using REFCLSID = const CLSID&;

inline bool operator==(const GUID& a, const GUID& b) noexcept {
    return std::memcmp(&a, &b, sizeof(GUID)) == 0;
}
inline bool operator!=(const GUID& a, const GUID& b) noexcept {
    return !(a == b);
}

struct CRITICAL_SECTION {
    pthread_mutex_t mutex;
    BOOL            initialized;
};
using LPCRITICAL_SECTION     = CRITICAL_SECTION*;
using PRTL_CRITICAL_SECTION  = CRITICAL_SECTION*;

struct SYSTEMTIME {
    WORD wYear;
    WORD wMonth;
    WORD wDayOfWeek;
    WORD wDay;
    WORD wHour;
    WORD wMinute;
    WORD wSecond;
    WORD wMilliseconds;
};
using LPSYSTEMTIME = SYSTEMTIME*;

struct FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};
using PFILETIME  = FILETIME*;
using LPFILETIME = FILETIME*;

struct WIN32_FIND_DATAA {
    DWORD    dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD    nFileSizeHigh;
    DWORD    nFileSizeLow;
    DWORD    dwReserved0;
    DWORD    dwReserved1;
    CHAR     cFileName[MAX_PATH];
    CHAR     cAlternateFileName[14];
};
using LPWIN32_FIND_DATAA = WIN32_FIND_DATAA*;

struct SECURITY_ATTRIBUTES {
    DWORD  nLength;
    LPVOID lpSecurityDescriptor;
    BOOL   bInheritHandle;
};
using LPSECURITY_ATTRIBUTES = SECURITY_ATTRIBUTES*;

struct OVERLAPPED {
    ULONG_PTR Internal;
    ULONG_PTR InternalHigh;
    union {
        struct {
            DWORD Offset;
            DWORD OffsetHigh;
        };
        PVOID Pointer;
    };
    HANDLE hEvent;
};
using LPOVERLAPPED = OVERLAPPED*;

struct STARTUPINFOA {
    DWORD  cb;
    LPSTR  lpReserved;
    LPSTR  lpDesktop;
    LPSTR  lpTitle;
    DWORD  dwX;
    DWORD  dwY;
    DWORD  dwXSize;
    DWORD  dwYSize;
    DWORD  dwXCountChars;
    DWORD  dwYCountChars;
    DWORD  dwFillAttribute;
    DWORD  dwFlags;
    WORD   wShowWindow;
    WORD   cbReserved2;
    LPBYTE lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
};
using LPSTARTUPINFOA = STARTUPINFOA*;

struct PROCESS_INFORMATION {
    HANDLE hProcess;
    HANDLE hThread;
    DWORD  dwProcessId;
    DWORD  dwThreadId;
};
using LPPROCESS_INFORMATION = PROCESS_INFORMATION*;

struct MEMORYSTATUS {
    DWORD  dwLength;
    DWORD  dwMemoryLoad;
    SIZE_T dwTotalPhys;
    SIZE_T dwAvailPhys;
    SIZE_T dwTotalPageFile;
    SIZE_T dwAvailPageFile;
    SIZE_T dwTotalVirtual;
    SIZE_T dwAvailVirtual;
};
using LPMEMORYSTATUS = MEMORYSTATUS*;

struct SYSTEM_INFO {
    union {
        DWORD dwOemId;
        struct {
            WORD wProcessorArchitecture;
            WORD wReserved;
        };
    };
    DWORD     dwPageSize;
    LPVOID    lpMinimumApplicationAddress;
    LPVOID    lpMaximumApplicationAddress;
    DWORD_PTR dwActiveProcessorMask;
    DWORD     dwNumberOfProcessors;
    DWORD     dwProcessorType;
    DWORD     dwAllocationGranularity;
    WORD      wProcessorLevel;
    WORD      wProcessorRevision;
};
using LPSYSTEM_INFO = SYSTEM_INFO*;

struct WSADATA {
    WORD   wVersion;
    WORD   wHighVersion;
    char   szDescription[257];
    char   szSystemStatus[129];
    WORD   iMaxSockets;
    WORD   iMaxUdpDg;
    char*  lpVendorInfo;
};
using LPWSADATA = WSADATA*;

using SOCKADDR    = struct sockaddr;
using SOCKADDR_IN = struct sockaddr_in;
using IN_ADDR     = struct in_addr;
using HOSTENT     = struct hostent;
using TIMEVAL     = struct timeval;

// Windowing structs
using WNDPROC = LRESULT (CALLBACK*)(HWND, UINT, WPARAM, LPARAM);

struct MSG {
    HWND   hwnd;
    UINT   message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD  time;
    POINT  pt;
};
using PMSG   = MSG*;
using LPMSG  = MSG*;

struct WNDCLASSA {
    UINT      style;
    WNDPROC   lpfnWndProc;
    int       cbClsExtra;
    int       cbWndExtra;
    HINSTANCE hInstance;
    HICON     hIcon;
    HCURSOR   hCursor;
    HBRUSH    hbrBackground;
    LPCSTR    lpszMenuName;
    LPCSTR    lpszClassName;
};

struct WNDCLASSEXA {
    UINT      cbSize;
    UINT      style;
    WNDPROC   lpfnWndProc;
    int       cbClsExtra;
    int       cbWndExtra;
    HINSTANCE hInstance;
    HICON     hIcon;
    HCURSOR   hCursor;
    HBRUSH    hbrBackground;
    LPCSTR    lpszMenuName;
    LPCSTR    lpszClassName;
    HICON     hIconSm;
};

struct PAINTSTRUCT {
    HDC  hdc;
    BOOL fErase;
    RECT rcPaint;
    BOOL fRestore;
    BOOL fIncUpdate;
    BYTE rgbReserved[32];
};
using LPPAINTSTRUCT = PAINTSTRUCT*;

struct DEVMODEA {
    BYTE  dmDeviceName[32];
    WORD  dmSpecVersion;
    WORD  dmDriverVersion;
    WORD  dmSize;
    WORD  dmDriverExtra;
    DWORD dmFields;
    LONG  dmPositionX;
    LONG  dmPositionY;
    DWORD dmDisplayOrientation;
    DWORD dmDisplayFixedOutput;
    SHORT dmColor;
    SHORT dmDuplex;
    SHORT dmYResolution;
    SHORT dmTTOption;
    SHORT dmCollate;
    BYTE  dmFormName[32];
    WORD  dmLogPixels;
    DWORD dmBitsPerPel;
    DWORD dmPelsWidth;
    DWORD dmPelsHeight;
    DWORD dmDisplayFlags;
    DWORD dmDisplayFrequency;
};
using LPDEVMODEA = DEVMODEA*;

// Audio / DirectSound / MMIO structs
#pragma pack(push, 1)
struct WAVEFORMATEX {
    WORD  wFormatTag;
    WORD  nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD  nBlockAlign;
    WORD  wBitsPerSample;
    WORD  cbSize;
};
#pragma pack(pop)
static_assert(sizeof(WAVEFORMATEX) == 18, "WAVEFORMATEX must be 18 bytes");
using PWAVEFORMATEX   = WAVEFORMATEX*;
using LPWAVEFORMATEX  = WAVEFORMATEX*;
using LPCWAVEFORMATEX = const WAVEFORMATEX*;

struct D3DVECTOR {
    float x;
    float y;
    float z;
};

struct DSBUFFERDESC {
    DWORD          dwSize;
    DWORD          dwFlags;
    DWORD          dwBufferBytes;
    DWORD          dwReserved;
    LPWAVEFORMATEX lpwfxFormat;
    GUID           guid3DAlgorithm;
};
using LPDSBUFFERDESC  = DSBUFFERDESC*;
using LPCDSBUFFERDESC = const DSBUFFERDESC*;

struct DSCAPS {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwMinSecondarySampleRate;
    DWORD dwMaxSecondarySampleRate;
    DWORD dwPrimaryBuffers;
    DWORD dwMaxHwMixingAllBuffers;
    DWORD dwMaxHwMixingStaticBuffers;
    DWORD dwMaxHwMixingStreamingBuffers;
    DWORD dwFreeHwMixingAllBuffers;
    DWORD dwFreeHwMixingStaticBuffers;
    DWORD dwFreeHwMixingStreamingBuffers;
    DWORD dwMaxHw3DAllBuffers;
    DWORD dwMaxHw3DStaticBuffers;
    DWORD dwMaxHw3DStreamingBuffers;
    DWORD dwFreeHw3DAllBuffers;
    DWORD dwFreeHw3DStaticBuffers;
    DWORD dwFreeHw3DStreamingBuffers;
    DWORD dwTotalHwMemBytes;
    DWORD dwFreeHwMemBytes;
    DWORD dwMaxContigFreeHwMemBytes;
    DWORD dwUnlockTransferRateHwBuffers;
    DWORD dwPlayCpuOverheadSwBuffers;
    DWORD dwReserved1;
    DWORD dwReserved2;
};
using LPDSCAPS = DSCAPS*;

struct DSBCAPS {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwBufferBytes;
    DWORD dwUnlockTransferRate;
    DWORD dwPlayCpuOverhead;
};
using LPDSBCAPS = DSBCAPS*;

struct DS3DBUFFER {
    DWORD     dwSize;
    D3DVECTOR vPosition;
    D3DVECTOR vVelocity;
    DWORD     dwInsideConeAngle;
    DWORD     dwOutsideConeAngle;
    D3DVECTOR vConeOrientation;
    LONG      lConeOutsideVolume;
    D3DVALUE  flMinDistance;
    D3DVALUE  flMaxDistance;
    DWORD     dwMode;
};
using LPDS3DBUFFER  = DS3DBUFFER*;
using LPCDS3DBUFFER = const DS3DBUFFER*;

struct DS3DLISTENER {
    DWORD     dwSize;
    D3DVECTOR vPosition;
    D3DVECTOR vVelocity;
    D3DVECTOR vOrientFront;
    D3DVECTOR vOrientTop;
    D3DVALUE  flDistanceFactor;
    D3DVALUE  flRolloffFactor;
    D3DVALUE  flDopplerFactor;
};
using LPDS3DLISTENER  = DS3DLISTENER*;
using LPCDS3DLISTENER = const DS3DLISTENER*;

struct MMCKINFO {
    FOURCC ckid;
    DWORD  cksize;
    FOURCC fccType;
    DWORD  dwDataOffset;
    DWORD  dwFlags;
};
static_assert(sizeof(MMCKINFO) == 20, "MMCKINFO must be 20 bytes");
using LPMMCKINFO  = MMCKINFO*;
using LPCMMCKINFO = const MMCKINFO*;

using LPMMIOPROC = LRESULT (CALLBACK*)(LPSTR, UINT, LPARAM, LPARAM);

struct MMIOINFO {
    DWORD      dwFlags;
    FOURCC     fccIOProc;
    LPMMIOPROC pIOProc;
    UINT       wErrorRet;
    HANDLE     htask;
    LONG       cchBuffer;
    LPSTR      pchBuffer;
    LPSTR      pchNext;
    LPSTR      pchEndRead;
    LPSTR      pchEndWrite;
    LONG       lBufOffset;
    LONG       lDiskOffset;
    DWORD      adwInfo[3];
    DWORD      dwReserved1;
    DWORD      dwReserved2;
    HMMIO      hmmio;
};
using LPMMIOINFO  = MMIOINFO*;
using LPCMMIOINFO = const MMIOINFO*;

// -----------------------------------------------------------------------------
// COM & DirectSound Interfaces
// -----------------------------------------------------------------------------

struct IUnknown {
    virtual ~IUnknown() = default;
    STDMETHOD(QueryInterface)(REFIID riid, void** ppvObject) PURE;
    STDMETHOD_(ULONG, AddRef)() PURE;
    STDMETHOD_(ULONG, Release)() PURE;
};

struct IDirectSoundBuffer;
struct IDirectSound3DListener;
struct IDirectSound3DBuffer;

struct IDirectSound : public IUnknown {
    STDMETHOD(CreateSoundBuffer)(LPCDSBUFFERDESC pcDSBufferDesc, IDirectSoundBuffer** ppDSBuffer, IUnknown* pUnkOuter) PURE;
    STDMETHOD(GetCaps)(LPDSCAPS pDSCaps) PURE;
    STDMETHOD(DuplicateSoundBuffer)(IDirectSoundBuffer* pDSBufferOriginal, IDirectSoundBuffer** ppDSBufferDuplicate) PURE;
    STDMETHOD(SetCooperativeLevel)(HWND hwnd, DWORD dwLevel) PURE;
    STDMETHOD(Compact)() PURE;
    STDMETHOD(GetSpeakerConfig)(LPDWORD pdwSpeakerConfig) PURE;
    STDMETHOD(SetSpeakerConfig)(DWORD dwSpeakerConfig) PURE;
    STDMETHOD(Initialize)(LPCGUID pcGuidDevice) PURE;
};
using LPDIRECTSOUND = IDirectSound*;

struct IDirectSoundBuffer : public IUnknown {
    STDMETHOD(GetCaps)(LPDSBCAPS pDSBufferCaps) PURE;
    STDMETHOD(GetCurrentPosition)(LPDWORD pdwCurrentPlayCursor, LPDWORD pdwCurrentWriteCursor) PURE;
    STDMETHOD(GetFormat)(LPWAVEFORMATEX pwfxFormat, DWORD dwSizeAllocated, LPDWORD pdwSizeWritten) PURE;
    STDMETHOD(GetVolume)(LPLONG plVolume) PURE;
    STDMETHOD(GetPan)(LPLONG plPan) PURE;
    STDMETHOD(GetFrequency)(LPDWORD pdwFrequency) PURE;
    STDMETHOD(GetStatus)(LPDWORD pdwStatus) PURE;
    STDMETHOD(Initialize)(IDirectSound* pDirectSound, LPCDSBUFFERDESC pcDSBufferDesc) PURE;
    STDMETHOD(Lock)(DWORD dwOffset, DWORD dwBytes, LPVOID* ppvAudioPtr1, LPDWORD pdwAudioBytes1,
                    LPVOID* ppvAudioPtr2, LPDWORD pdwAudioBytes2, DWORD dwFlags) PURE;
    STDMETHOD(Play)(DWORD dwReserved1, DWORD dwPriority, DWORD dwFlags) PURE;
    STDMETHOD(SetCurrentPosition)(DWORD dwNewPosition) PURE;
    STDMETHOD(SetFormat)(LPCWAVEFORMATEX pcfxFormat) PURE;
    STDMETHOD(SetVolume)(LONG lVolume) PURE;
    STDMETHOD(SetPan)(LONG lPan) PURE;
    STDMETHOD(SetFrequency)(DWORD dwFrequency) PURE;
    STDMETHOD(Stop)() PURE;
    STDMETHOD(Unlock)(LPVOID pvAudioPtr1, DWORD dwAudioBytes1, LPVOID pvAudioPtr2, DWORD dwAudioBytes2) PURE;
    STDMETHOD(Restore)() PURE;
};
using LPDIRECTSOUNDBUFFER = IDirectSoundBuffer*;

struct IDirectSound3DListener : public IUnknown {
    STDMETHOD(GetAllParameters)(LPDS3DLISTENER pListener) PURE;
    STDMETHOD(GetDistanceFactor)(D3DVALUE* pflDistanceFactor) PURE;
    STDMETHOD(GetDopplerFactor)(D3DVALUE* pflDopplerFactor) PURE;
    STDMETHOD(GetOrientation)(D3DVECTOR* pvOrientFront, D3DVECTOR* pvOrientTop) PURE;
    STDMETHOD(GetPosition)(D3DVECTOR* pvPosition) PURE;
    STDMETHOD(GetRolloffFactor)(D3DVALUE* pflRolloffFactor) PURE;
    STDMETHOD(GetVelocity)(D3DVECTOR* pvVelocity) PURE;
    STDMETHOD(SetAllParameters)(LPCDS3DLISTENER pcListener, DWORD dwApply) PURE;
    STDMETHOD(SetDistanceFactor)(D3DVALUE flDistanceFactor, DWORD dwApply) PURE;
    STDMETHOD(SetDopplerFactor)(D3DVALUE flDopplerFactor, DWORD dwApply) PURE;
    STDMETHOD(SetOrientation)(D3DVALUE xFront, D3DVALUE yFront, D3DVALUE zFront,
                              D3DVALUE xTop, D3DVALUE yTop, D3DVALUE zTop, DWORD dwApply) PURE;
    STDMETHOD(SetPosition)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD dwApply) PURE;
    STDMETHOD(SetRolloffFactor)(D3DVALUE flRolloffFactor, DWORD dwApply) PURE;
    STDMETHOD(SetVelocity)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD dwApply) PURE;
    STDMETHOD(CommitDeferredSettings)() PURE;
};
using LPDIRECTSOUND3DLISTENER = IDirectSound3DListener*;

struct IDirectSound3DBuffer : public IUnknown {
    STDMETHOD(GetAllParameters)(LPDS3DBUFFER pDs3dBuffer) PURE;
    STDMETHOD(GetConeAngles)(LPDWORD pdwInsideConeAngle, LPDWORD pdwOutsideConeAngle) PURE;
    STDMETHOD(GetConeOrientation)(D3DVECTOR* pvOrientation) PURE;
    STDMETHOD(GetConeOutsideVolume)(LPLONG plConeOutsideVolume) PURE;
    STDMETHOD(GetMaxDistance)(D3DVALUE* pflMaxDistance) PURE;
    STDMETHOD(GetMinDistance)(D3DVALUE* pflMinDistance) PURE;
    STDMETHOD(GetMode)(LPDWORD pdwMode) PURE;
    STDMETHOD(GetPosition)(D3DVECTOR* pvPosition) PURE;
    STDMETHOD(GetVelocity)(D3DVECTOR* pvVelocity) PURE;
    STDMETHOD(SetAllParameters)(LPCDS3DBUFFER pcDs3dBuffer, DWORD dwApply) PURE;
    STDMETHOD(SetConeAngles)(DWORD dwInsideConeAngle, DWORD dwOutsideConeAngle, DWORD dwApply) PURE;
    STDMETHOD(SetConeOrientation)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD dwApply) PURE;
    STDMETHOD(SetConeOutsideVolume)(LONG lConeOutsideVolume, DWORD dwApply) PURE;
    STDMETHOD(SetMaxDistance)(D3DVALUE flMaxDistance, DWORD dwApply) PURE;
    STDMETHOD(SetMinDistance)(D3DVALUE flMinDistance, DWORD dwApply) PURE;
    STDMETHOD(SetMode)(DWORD dwMode, DWORD dwApply) PURE;
    STDMETHOD(SetPosition)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD dwApply) PURE;
    STDMETHOD(SetVelocity)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD dwApply) PURE;
};
using LPDIRECTSOUND3DBUFFER = IDirectSound3DBuffer*;

extern const IID IID_IUnknown;
extern const IID IID_IDirectSound;
extern const IID IID_IDirectSoundBuffer;
extern const IID IID_IDirectSound3DListener;
extern const IID IID_IDirectSound3DBuffer;

// -----------------------------------------------------------------------------
// Win32 Function Declarations (implemented in win32_compat.cpp,
// sdl3_window_backend.cpp, and sdl3_audio_backend.cpp)
// -----------------------------------------------------------------------------

// Timers
DWORD     WINAPI GetTickCount();
ULONGLONG WINAPI GetTickCount64();
DWORD     WINAPI timeGetTime();
BOOL      WINAPI QueryPerformanceCounter(LARGE_INTEGER* lpPerformanceCount);
BOOL      WINAPI QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency);
void      WINAPI Sleep(DWORD dwMilliseconds);
void      WINAPI GetLocalTime(LPSYSTEMTIME lpSystemTime);
void      WINAPI GetSystemTime(LPSYSTEMTIME lpSystemTime);
BOOL      WINAPI SystemTimeToFileTime(const SYSTEMTIME* lpSystemTime, LPFILETIME lpFileTime);

// Synchronization & Threads
using LPTHREAD_START_ROUTINE = DWORD (WINAPI*)(LPVOID lpThreadParameter);

void   WINAPI InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
BOOL   WINAPI InitializeCriticalSectionAndSpinCount(LPCRITICAL_SECTION lpCriticalSection, DWORD dwSpinCount);
void   WINAPI DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void   WINAPI EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
BOOL   WINAPI TryEnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void   WINAPI LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);

HANDLE WINAPI CreateEventA(LPSECURITY_ATTRIBUTES lpEventAttributes, BOOL bManualReset, BOOL bInitialState, LPCSTR lpName);
BOOL   WINAPI SetEvent(HANDLE hEvent);
BOOL   WINAPI ResetEvent(HANDLE hEvent);
BOOL   WINAPI PulseEvent(HANDLE hEvent);
DWORD  WINAPI WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
DWORD  WINAPI WaitForMultipleObjects(DWORD nCount, const HANDLE* lpHandles, BOOL bWaitAll, DWORD dwMilliseconds);

HANDLE WINAPI CreateThread(LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize,
                           LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter,
                           DWORD dwCreationFlags, LPDWORD lpThreadId);
BOOL   WINAPI CloseHandle(HANDLE hObject);
DWORD  WINAPI GetCurrentThreadId();
DWORD  WINAPI GetCurrentProcessId();
BOOL   WINAPI GetExitCodeThread(HANDLE hThread, LPDWORD lpExitCode);

// Interlocked atomics
inline LONG InterlockedIncrement(volatile LONG* addend) {
    return __atomic_add_fetch(addend, 1, __ATOMIC_SEQ_CST);
}
inline LONG InterlockedDecrement(volatile LONG* addend) {
    return __atomic_sub_fetch(addend, 1, __ATOMIC_SEQ_CST);
}
inline LONG InterlockedExchange(volatile LONG* target, LONG value) {
    return __atomic_exchange_n(target, value, __ATOMIC_SEQ_CST);
}
inline LONG InterlockedExchangeAdd(volatile LONG* addend, LONG value) {
    return __atomic_fetch_add(addend, value, __ATOMIC_SEQ_CST);
}
inline LONG InterlockedCompareExchange(volatile LONG* destination, LONG exchange, LONG comparand) {
    LONG expected = comparand;
    __atomic_compare_exchange_n(destination, &expected, exchange, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    return expected;
}

// Memory
HANDLE WINAPI GetProcessHeap();
LPVOID WINAPI HeapAlloc(HANDLE hHeap, DWORD dwFlags, SIZE_T dwBytes);
LPVOID WINAPI HeapReAlloc(HANDLE hHeap, DWORD dwFlags, LPVOID lpMem, SIZE_T dwBytes);
BOOL   WINAPI HeapFree(HANDLE hHeap, DWORD dwFlags, LPVOID lpMem);
SIZE_T WINAPI HeapSize(HANDLE hHeap, DWORD dwFlags, LPCVOID lpMem);
LPVOID WINAPI VirtualAlloc(LPVOID lpAddress, SIZE_T dwSize, DWORD flAllocationType, DWORD flProtect);
BOOL   WINAPI VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType);
BOOL   WINAPI VirtualProtect(LPVOID lpAddress, SIZE_T dwSize, DWORD flNewProtect, PDWORD lpflOldProtect);
HGLOBAL WINAPI GlobalAlloc(UINT uFlags, SIZE_T dwBytes);
HGLOBAL WINAPI GlobalFree(HGLOBAL hMem);
LPVOID  WINAPI GlobalLock(HGLOBAL hMem);
BOOL    WINAPI GlobalUnlock(HGLOBAL hMem);
void    WINAPI GlobalMemoryStatus(LPMEMORYSTATUS lpBuffer);

// Files & Directories
HANDLE WINAPI CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
                          LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition,
                          DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
BOOL   WINAPI ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead,
                       LPDWORD lpNumberOfBytesRead, LPOVERLAPPED lpOverlapped);
BOOL   WINAPI WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite,
                        LPDWORD lpNumberOfBytesWritten, LPOVERLAPPED lpOverlapped);
DWORD  WINAPI SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod);
DWORD  WINAPI GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh);
BOOL   WINAPI FlushFileBuffers(HANDLE hFile);
HANDLE WINAPI FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData);
BOOL   WINAPI FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData);
BOOL   WINAPI FindClose(HANDLE hFindFile);
DWORD  WINAPI GetFileAttributesA(LPCSTR lpFileName);
BOOL   WINAPI SetFileAttributesA(LPCSTR lpFileName, DWORD dwFileAttributes);
DWORD  WINAPI GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer);
BOOL   WINAPI SetCurrentDirectoryA(LPCSTR lpPathName);
BOOL   WINAPI CreateDirectoryA(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES lpSecurityAttributes);
BOOL   WINAPI RemoveDirectoryA(LPCSTR lpPathName);
BOOL   WINAPI DeleteFileA(LPCSTR lpFileName);
BOOL   WINAPI MoveFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName);
BOOL   WINAPI CopyFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists);
DWORD  WINAPI GetFullPathNameA(LPCSTR lpFileName, DWORD nBufferLength, LPSTR lpBuffer, LPSTR* lpFilePart);
DWORD  WINAPI GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer);
DWORD  WINAPI GetLastError();
void   WINAPI SetLastError(DWORD dwErrCode);

// Dynamic Libraries
HMODULE WINAPI LoadLibraryA(LPCSTR lpLibFileName);
FARPROC WINAPI GetProcAddress(HMODULE hModule, LPCSTR lpProcName);
BOOL    WINAPI FreeLibrary(HMODULE hLibModule);
HMODULE WINAPI GetModuleHandleA(LPCSTR lpModuleName);
DWORD   WINAPI GetModuleFileNameA(HMODULE hModule, LPSTR lpFilename, DWORD nSize);

// INI files (delegates to nr::platform::IniFile)
UINT  WINAPI GetPrivateProfileIntA(LPCSTR lpAppName, LPCSTR lpKeyName, INT nDefault, LPCSTR lpFileName);
DWORD WINAPI GetPrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpDefault,
                                      LPSTR lpReturnedString, DWORD nSize, LPCSTR lpFileName);
BOOL  WINAPI WritePrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpString, LPCSTR lpFileName);

// Sockets
int WINAPI WSAStartup(WORD wVersionRequired, LPWSADATA lpWSAData);
int WINAPI WSACleanup();
int WINAPI closesocket(SOCKET s);
int WINAPI ioctlsocket(SOCKET s, long cmd, unsigned long* argp);
int WINAPI WSAGetLastError();
void WINAPI WSASetLastError(int iError);

// CRT helpers
int          _stricmp(const char* a, const char* b);
int          _strnicmp(const char* a, const char* b, std::size_t count);
char*        _strdup(const char* s);
int          _vsnprintf(char* buffer, std::size_t count, const char* format, std::va_list args);
int          _snprintf(char* buffer, std::size_t count, const char* format, ...);
int          _finite(double x);
int          _isnan(double x);
unsigned int _control87(unsigned int new_cw, unsigned int mask);
unsigned int _clear87();
unsigned int _status87();
unsigned int _clearfp();
char*        _strupr(char* s);
char*        _strlwr(char* s);

// Debug / UI / Process / COM
void      WINAPI OutputDebugStringA(LPCSTR lpOutputString);
int       WINAPI MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
LPSTR     WINAPI GetCommandLineA();
BOOL      WINAPI CreateProcessA(LPCSTR lpApplicationName, LPSTR lpCommandLine,
                                LPSECURITY_ATTRIBUTES lpProcessAttributes,
                                LPSECURITY_ATTRIBUTES lpThreadAttributes,
                                BOOL bInheritHandles, DWORD dwCreationFlags,
                                LPVOID lpEnvironment, LPCSTR lpCurrentDirectory,
                                LPSTARTUPINFOA lpStartupInfo,
                                LPPROCESS_INFORMATION lpProcessInformation);
HINSTANCE WINAPI ShellExecuteA(HWND hwnd, LPCSTR lpOperation, LPCSTR lpFile,
                               LPCSTR lpParameters, LPCSTR lpDirectory, INT nShowCmd);
BOOL      WINAPI SystemParametersInfoA(UINT uiAction, UINT uiParam, PVOID pvParam, UINT fWinIni);
void      WINAPI GetSystemInfo(LPSYSTEM_INFO lpSystemInfo);
HRESULT   WINAPI CoInitialize(LPVOID pvReserved);
void      WINAPI CoUninitialize();
HRESULT   WINAPI CoCreateInstance(REFCLSID rclsid, IUnknown* pUnkOuter, DWORD dwClsContext,
                                  REFIID riid, LPVOID* ppv);

// Windowing (implemented in sdl3_window_backend.cpp)
ATOM      WINAPI RegisterClassA(const WNDCLASSA* lpWndClass);
ATOM      WINAPI RegisterClassExA(const WNDCLASSEXA* lpwcx);
HWND      WINAPI CreateWindowExA(DWORD dwExStyle, LPCSTR lpClassName, LPCSTR lpWindowName,
                                 DWORD dwStyle, int X, int Y, int nWidth, int nHeight,
                                 HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam);
BOOL      WINAPI DestroyWindow(HWND hWnd);
BOOL      WINAPI IsWindow(HWND hWnd);
BOOL      WINAPI ShowWindow(HWND hWnd, int nCmdShow);
BOOL      WINAPI UpdateWindow(HWND hWnd);
HWND      WINAPI SetActiveWindow(HWND hWnd);
HWND      WINAPI GetActiveWindow();
BOOL      WINAPI SetForegroundWindow(HWND hWnd);
HWND      WINAPI GetForegroundWindow();
BOOL      WINAPI PeekMessageA(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg);
BOOL      WINAPI GetMessageA(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax);
BOOL      WINAPI TranslateMessage(const MSG* lpMsg);
LRESULT   WINAPI DispatchMessageA(const MSG* lpMsg);
LRESULT   WINAPI DefWindowProcA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
LRESULT   WINAPI SendMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
BOOL      WINAPI PostMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
void      WINAPI PostQuitMessage(int nExitCode);
BOOL      WINAPI GetClientRect(HWND hWnd, LPRECT lpRect);
BOOL      WINAPI GetWindowRect(HWND hWnd, LPRECT lpRect);
BOOL      WINAPI AdjustWindowRectEx(LPRECT lpRect, DWORD dwStyle, BOOL bMenu, DWORD dwExStyle);
BOOL      WINAPI MoveWindow(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint);
BOOL      WINAPI SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags);
LONG_PTR  WINAPI GetWindowLongA(HWND hWnd, int nIndex);
LONG_PTR  WINAPI SetWindowLongA(HWND hWnd, int nIndex, LONG_PTR dwNewLong);
int       WINAPI ShowCursor(BOOL bShow);
BOOL      WINAPI GetCursorPos(LPPOINT lpPoint);
BOOL      WINAPI SetCursorPos(int X, int Y);
BOOL      WINAPI ScreenToClient(HWND hWnd, LPPOINT lpPoint);
BOOL      WINAPI ClientToScreen(HWND hWnd, LPPOINT lpPoint);
BOOL      WINAPI GetUpdateRect(HWND hWnd, LPRECT lpRect, BOOL bErase);
HDC       WINAPI BeginPaint(HWND hWnd, LPPAINTSTRUCT lpPaint);
BOOL      WINAPI EndPaint(HWND hWnd, const PAINTSTRUCT* lpPaint);
BOOL      WINAPI InvalidateRect(HWND hWnd, const RECT* lpRect, BOOL bErase);
HCURSOR   WINAPI LoadCursorA(HINSTANCE hInstance, LPCSTR lpCursorName);
HCURSOR   WINAPI SetCursor(HCURSOR hCursor);
HGDIOBJ   WINAPI GetStockObject(int i);
int       WINAPI GetSystemMetrics(int nIndex);
BOOL      WINAPI EnumDisplaySettingsA(LPCSTR lpszDeviceName, DWORD iModeNum, DEVMODEA* lpDevMode);
LONG      WINAPI ChangeDisplaySettingsA(DEVMODEA* lpDevMode, DWORD dwFlags);
SHORT     WINAPI GetAsyncKeyState(int vKey);
SHORT     WINAPI GetKeyState(int nVirtKey);

// Audio / DirectSound / MMIO (implemented in sdl3_audio_backend.cpp)
HRESULT  WINAPI DirectSoundCreate(LPCGUID pcGuidDevice, LPDIRECTSOUND* ppDS, IUnknown* pUnkOuter);
HMMIO    WINAPI mmioOpenA(LPSTR szFilename, LPMMIOINFO lpmmioinfo, DWORD dwOpenFlags);
MMRESULT WINAPI mmioClose(HMMIO hmmio, UINT wFlags);
LONG     WINAPI mmioRead(HMMIO hmmio, char* pch, LONG cch);
LONG     WINAPI mmioSeek(HMMIO hmmio, LONG lOffset, int iOrigin);
MMRESULT WINAPI mmioDescend(HMMIO hmmio, LPMMCKINFO lpck, const MMCKINFO* lpckParent, UINT wFlags);
MMRESULT WINAPI mmioAscend(HMMIO hmmio, LPMMCKINFO lpck, UINT wFlags);
FOURCC   WINAPI mmioStringToFOURCCA(LPCSTR sz, UINT wFlags);

#endif // !_WIN32
