#ifndef _WIN32

#include "win32_compat.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

constexpr std::uint32_t kWindowMagic = 0x4E52574Eu; // 'NRWN'

struct SdlWindowRecord {
    std::uint32_t magic = kWindowMagic;
    SDL_Window*   sdl_window = nullptr;
    SDL_WindowID  sdl_id = 0;
    WNDPROC       wnd_proc = nullptr;
    DWORD         style = 0;
    DWORD         ex_style = 0;
    LONG_PTR      user_data = 0;
    HINSTANCE     instance = nullptr;
    bool          needs_paint = true;
};

struct WindowClassEntry {
    WNDPROC   wnd_proc = nullptr;
    UINT      style = 0;
    HINSTANCE instance = nullptr;
};

std::mutex                                          g_window_mutex;
std::unordered_map<std::string, WindowClassEntry>   g_classes;
std::unordered_map<SDL_WindowID, SdlWindowRecord*>  g_windows_by_id;
std::vector<SdlWindowRecord*>                       g_all_windows;
SdlWindowRecord*                                    g_active_window = nullptr;
std::deque<MSG>                                     g_message_queue;
std::array<bool, 256>                               g_vk_down{};
int                                                 g_cursor_display_count = 0;
bool                                                g_sdl_video_inited = false;
ATOM                                                g_next_atom = 1;

std::string to_lower_ascii(const char* s) {
    if (!s) {
        return {};
    }
    std::string out(s);
    for (char& c : out) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

SdlWindowRecord* as_window(HWND hwnd) {
    if (!hwnd) {
        return nullptr;
    }
    auto* rec = static_cast<SdlWindowRecord*>(hwnd);
    if (rec->magic != kWindowMagic) {
        return nullptr;
    }
    return rec;
}

HWND find_hwnd_by_sdl_id(SDL_WindowID id) {
    std::lock_guard<std::mutex> lock(g_window_mutex);
    const auto it = g_windows_by_id.find(id);
    if (it != g_windows_by_id.end()) {
        return static_cast<HWND>(it->second);
    }
    return static_cast<HWND>(g_active_window);
}

bool ensure_sdl_video() {
    if (g_sdl_video_inited) {
        return true;
    }
    if ((SDL_WasInit(SDL_INIT_VIDEO) & SDL_INIT_VIDEO) == 0) {
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
            return false;
        }
    }
    g_sdl_video_inited = true;
    return true;
}

WPARAM sdl_scancode_to_vk(SDL_Scancode sc) {
    if (sc >= SDL_SCANCODE_A && sc <= SDL_SCANCODE_Z) {
        return static_cast<WPARAM>('A' + (sc - SDL_SCANCODE_A));
    }
    if (sc >= SDL_SCANCODE_1 && sc <= SDL_SCANCODE_9) {
        return static_cast<WPARAM>('1' + (sc - SDL_SCANCODE_1));
    }
    if (sc == SDL_SCANCODE_0) {
        return static_cast<WPARAM>('0');
    }
    if (sc >= SDL_SCANCODE_F1 && sc <= SDL_SCANCODE_F12) {
        return static_cast<WPARAM>(VK_F1 + (sc - SDL_SCANCODE_F1));
    }
    if (sc >= SDL_SCANCODE_KP_1 && sc <= SDL_SCANCODE_KP_9) {
        return static_cast<WPARAM>(VK_NUMPAD1 + (sc - SDL_SCANCODE_KP_1));
    }
    switch (sc) {
    case SDL_SCANCODE_RETURN:
    case SDL_SCANCODE_KP_ENTER:     return VK_RETURN;
    case SDL_SCANCODE_ESCAPE:       return VK_ESCAPE;
    case SDL_SCANCODE_BACKSPACE:    return VK_BACK;
    case SDL_SCANCODE_TAB:          return VK_TAB;
    case SDL_SCANCODE_SPACE:        return VK_SPACE;
    case SDL_SCANCODE_MINUS:        return VK_OEM_MINUS;
    case SDL_SCANCODE_EQUALS:       return VK_OEM_PLUS;
    case SDL_SCANCODE_LEFTBRACKET:  return VK_OEM_4;
    case SDL_SCANCODE_RIGHTBRACKET: return VK_OEM_6;
    case SDL_SCANCODE_BACKSLASH:    return VK_OEM_5;
    case SDL_SCANCODE_SEMICOLON:    return VK_OEM_1;
    case SDL_SCANCODE_APOSTROPHE:   return VK_OEM_7;
    case SDL_SCANCODE_GRAVE:        return VK_OEM_3;
    case SDL_SCANCODE_COMMA:        return VK_OEM_COMMA;
    case SDL_SCANCODE_PERIOD:       return VK_OEM_PERIOD;
    case SDL_SCANCODE_SLASH:        return VK_OEM_2;
    case SDL_SCANCODE_CAPSLOCK:     return VK_CAPITAL;
    case SDL_SCANCODE_PRINTSCREEN:  return VK_SNAPSHOT;
    case SDL_SCANCODE_SCROLLLOCK:   return VK_SCROLL;
    case SDL_SCANCODE_PAUSE:        return VK_PAUSE;
    case SDL_SCANCODE_INSERT:       return VK_INSERT;
    case SDL_SCANCODE_HOME:         return VK_HOME;
    case SDL_SCANCODE_PAGEUP:       return VK_PRIOR;
    case SDL_SCANCODE_DELETE:       return VK_DELETE;
    case SDL_SCANCODE_END:          return VK_END;
    case SDL_SCANCODE_PAGEDOWN:     return VK_NEXT;
    case SDL_SCANCODE_RIGHT:        return VK_RIGHT;
    case SDL_SCANCODE_LEFT:         return VK_LEFT;
    case SDL_SCANCODE_DOWN:         return VK_DOWN;
    case SDL_SCANCODE_UP:           return VK_UP;
    case SDL_SCANCODE_NUMLOCKCLEAR: return VK_NUMLOCK;
    case SDL_SCANCODE_KP_DIVIDE:    return VK_DIVIDE;
    case SDL_SCANCODE_KP_MULTIPLY:  return VK_MULTIPLY;
    case SDL_SCANCODE_KP_MINUS:     return VK_SUBTRACT;
    case SDL_SCANCODE_KP_PLUS:      return VK_ADD;
    case SDL_SCANCODE_KP_0:         return VK_NUMPAD0;
    case SDL_SCANCODE_KP_PERIOD:    return VK_DECIMAL;
    case SDL_SCANCODE_LCTRL:
    case SDL_SCANCODE_RCTRL:        return VK_CONTROL;
    case SDL_SCANCODE_LSHIFT:
    case SDL_SCANCODE_RSHIFT:       return VK_SHIFT;
    case SDL_SCANCODE_LALT:
    case SDL_SCANCODE_RALT:         return VK_MENU;
    default:                        return 0;
    }
}

WPARAM current_mouse_wparam() {
    WPARAM w = 0;
    const SDL_MouseButtonFlags buttons = SDL_GetMouseState(nullptr, nullptr);
    if (buttons & SDL_BUTTON_LMASK) w |= MK_LBUTTON;
    if (buttons & SDL_BUTTON_RMASK) w |= MK_RBUTTON;
    if (buttons & SDL_BUTTON_MMASK) w |= MK_MBUTTON;
    const SDL_Keymod mods = SDL_GetModState();
    if (mods & SDL_KMOD_SHIFT) w |= MK_SHIFT;
    if (mods & SDL_KMOD_CTRL)  w |= MK_CONTROL;
    return w;
}

void pump_sdl_events() {
    if (!g_sdl_video_inited) {
        return;
    }
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        MSG msg{};
        msg.time = GetTickCount();

        switch (ev.type) {
        case SDL_EVENT_QUIT:
            msg.hwnd = static_cast<HWND>(g_active_window);
            msg.message = WM_QUIT;
            msg.wParam = 0;
            msg.lParam = 0;
            g_message_queue.push_back(msg);
            break;

        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            msg.hwnd = find_hwnd_by_sdl_id(ev.window.windowID);
            msg.message = WM_CLOSE;
            g_message_queue.push_back(msg);
            break;

        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            msg.hwnd = find_hwnd_by_sdl_id(ev.window.windowID);
            msg.message = WM_ACTIVATEAPP;
            msg.wParam = TRUE;
            g_message_queue.push_back(msg);
            break;

        case SDL_EVENT_WINDOW_FOCUS_LOST:
            msg.hwnd = find_hwnd_by_sdl_id(ev.window.windowID);
            msg.message = WM_ACTIVATEAPP;
            msg.wParam = FALSE;
            g_message_queue.push_back(msg);
            break;

        case SDL_EVENT_WINDOW_RESIZED:
            msg.hwnd = find_hwnd_by_sdl_id(ev.window.windowID);
            msg.message = WM_SIZE;
            msg.wParam = 0;
            msg.lParam = static_cast<LPARAM>(
                MAKELONG(static_cast<WORD>(ev.window.data1), static_cast<WORD>(ev.window.data2)));
            g_message_queue.push_back(msg);
            break;

        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP: {
            const WPARAM vk = sdl_scancode_to_vk(ev.key.scancode);
            if (vk != 0 && vk < g_vk_down.size()) {
                g_vk_down[vk] = (ev.type == SDL_EVENT_KEY_DOWN);
            }
            msg.hwnd = find_hwnd_by_sdl_id(ev.key.windowID);
            msg.message = (ev.type == SDL_EVENT_KEY_DOWN) ? WM_KEYDOWN : WM_KEYUP;
            msg.wParam = vk;
            msg.lParam = static_cast<LPARAM>((static_cast<std::uint32_t>(ev.key.scancode) & 0xFFu) << 16);
            if (ev.type == SDL_EVENT_KEY_UP) {
                msg.lParam |= static_cast<LPARAM>(0xC0000000u);
            }
            g_message_queue.push_back(msg);
            break;
        }

        case SDL_EVENT_TEXT_INPUT: {
            const HWND target = find_hwnd_by_sdl_id(ev.text.windowID);
            if (ev.text.text) {
                for (const unsigned char* p = reinterpret_cast<const unsigned char*>(ev.text.text); *p != '\0'; ++p) {
                    MSG cmsg{};
                    cmsg.hwnd = target;
                    cmsg.message = WM_CHAR;
                    cmsg.wParam = static_cast<WPARAM>(*p);
                    cmsg.time = msg.time;
                    g_message_queue.push_back(cmsg);
                }
            }
            break;
        }

        case SDL_EVENT_MOUSE_MOTION:
            msg.hwnd = find_hwnd_by_sdl_id(ev.motion.windowID);
            msg.message = WM_MOUSEMOVE;
            msg.wParam = current_mouse_wparam();
            msg.lParam = static_cast<LPARAM>(
                MAKELONG(static_cast<WORD>(static_cast<int>(ev.motion.x)),
                         static_cast<WORD>(static_cast<int>(ev.motion.y))));
            msg.pt.x = static_cast<LONG>(ev.motion.x);
            msg.pt.y = static_cast<LONG>(ev.motion.y);
            g_message_queue.push_back(msg);
            break;

        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            const bool down = (ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN);
            UINT wm = 0;
            if (ev.button.button == SDL_BUTTON_LEFT) {
                wm = down ? WM_LBUTTONDOWN : WM_LBUTTONUP;
                g_vk_down[VK_LBUTTON] = down;
            } else if (ev.button.button == SDL_BUTTON_RIGHT) {
                wm = down ? WM_RBUTTONDOWN : WM_RBUTTONUP;
                g_vk_down[VK_RBUTTON] = down;
            } else if (ev.button.button == SDL_BUTTON_MIDDLE) {
                wm = down ? WM_MBUTTONDOWN : WM_MBUTTONUP;
                g_vk_down[VK_MBUTTON] = down;
            }
            if (wm != 0) {
                msg.hwnd = find_hwnd_by_sdl_id(ev.button.windowID);
                msg.message = wm;
                msg.wParam = current_mouse_wparam();
                msg.lParam = static_cast<LPARAM>(
                    MAKELONG(static_cast<WORD>(static_cast<int>(ev.button.x)),
                             static_cast<WORD>(static_cast<int>(ev.button.y))));
                msg.pt.x = static_cast<LONG>(ev.button.x);
                msg.pt.y = static_cast<LONG>(ev.button.y);
                g_message_queue.push_back(msg);
            }
            break;
        }

        case SDL_EVENT_MOUSE_WHEEL: {
            msg.hwnd = find_hwnd_by_sdl_id(ev.wheel.windowID);
            msg.message = WM_MOUSEWHEEL;
            const SHORT delta = static_cast<SHORT>(ev.wheel.y * 120.0f);
            msg.wParam = static_cast<WPARAM>(
                (static_cast<std::uint32_t>(static_cast<WORD>(delta)) << 16) |
                (current_mouse_wparam() & 0xFFFFu));
            msg.lParam = static_cast<LPARAM>(
                MAKELONG(static_cast<WORD>(static_cast<int>(ev.wheel.mouse_x)),
                         static_cast<WORD>(static_cast<int>(ev.wheel.mouse_y))));
            g_message_queue.push_back(msg);
            break;
        }

        default:
            break;
        }
    }
}

} // namespace

// Helper for Vulkan / renderer surface integration on LP64 POSIX.
extern "C" SDL_Window* nr_platform_get_sdl_window(HWND hwnd) {
    SdlWindowRecord* rec = as_window(hwnd);
    return rec ? rec->sdl_window : nullptr;
}

ATOM WINAPI RegisterClassA(const WNDCLASSA* lpWndClass) {
    if (!lpWndClass || !lpWndClass->lpszClassName) {
        return 0;
    }
    std::lock_guard<std::mutex> lock(g_window_mutex);
    WindowClassEntry entry{};
    entry.wnd_proc = lpWndClass->lpfnWndProc;
    entry.style = lpWndClass->style;
    entry.instance = lpWndClass->hInstance;
    g_classes[to_lower_ascii(lpWndClass->lpszClassName)] = entry;
    return g_next_atom++;
}

ATOM WINAPI RegisterClassExA(const WNDCLASSEXA* lpwcx) {
    if (!lpwcx || !lpwcx->lpszClassName) {
        return 0;
    }
    std::lock_guard<std::mutex> lock(g_window_mutex);
    WindowClassEntry entry{};
    entry.wnd_proc = lpwcx->lpfnWndProc;
    entry.style = lpwcx->style;
    entry.instance = lpwcx->hInstance;
    g_classes[to_lower_ascii(lpwcx->lpszClassName)] = entry;
    return g_next_atom++;
}

HWND WINAPI CreateWindowExA(DWORD dwExStyle,
                            LPCSTR lpClassName,
                            LPCSTR lpWindowName,
                            DWORD dwStyle,
                            int /*X*/,
                            int /*Y*/,
                            int nWidth,
                            int nHeight,
                            HWND /*hWndParent*/,
                            HMENU /*hMenu*/,
                            HINSTANCE hInstance,
                            LPVOID /*lpParam*/) {
    if (!ensure_sdl_video()) {
        return nullptr;
    }

    const int width = (nWidth > 0) ? nWidth : 640;
    const int height = (nHeight > 0) ? nHeight : 480;
    const char* title = lpWindowName ? lpWindowName : "OpenNR2003";

    SDL_Window* sdl_win = SDL_CreateWindow(title, width, height, SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE);
    if (!sdl_win) {
        // Fallback if Vulkan video driver is unavailable (e.g. headless CI)
        sdl_win = SDL_CreateWindow(title, width, height, SDL_WINDOW_RESIZABLE);
    }
    if (!sdl_win) {
        return nullptr;
    }

    auto* rec = new SdlWindowRecord();
    rec->magic = kWindowMagic;
    rec->sdl_window = sdl_win;
    rec->sdl_id = SDL_GetWindowID(sdl_win);
    rec->style = dwStyle;
    rec->ex_style = dwExStyle;
    rec->instance = hInstance;

    {
        std::lock_guard<std::mutex> lock(g_window_mutex);
        if (lpClassName) {
            const auto it = g_classes.find(to_lower_ascii(lpClassName));
            if (it != g_classes.end()) {
                rec->wnd_proc = it->second.wnd_proc;
            }
        }
        g_windows_by_id[rec->sdl_id] = rec;
        g_all_windows.push_back(rec);
        g_active_window = rec;
    }

    SDL_StartTextInput(sdl_win);
    if (rec->wnd_proc) {
        rec->wnd_proc(static_cast<HWND>(rec), WM_CREATE, 0, 0);
    }
    return static_cast<HWND>(rec);
}

BOOL WINAPI DestroyWindow(HWND hWnd) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (!rec) {
        return FALSE;
    }
    if (rec->wnd_proc) {
        rec->wnd_proc(hWnd, WM_DESTROY, 0, 0);
        rec->wnd_proc(hWnd, WM_NCDESTROY, 0, 0);
    }
    {
        std::lock_guard<std::mutex> lock(g_window_mutex);
        g_windows_by_id.erase(rec->sdl_id);
        g_all_windows.erase(std::remove(g_all_windows.begin(), g_all_windows.end(), rec), g_all_windows.end());
        if (g_active_window == rec) {
            g_active_window = g_all_windows.empty() ? nullptr : g_all_windows.back();
        }
    }
    if (rec->sdl_window) {
        SDL_StopTextInput(rec->sdl_window);
        SDL_DestroyWindow(rec->sdl_window);
        rec->sdl_window = nullptr;
    }
    rec->magic = 0;
    delete rec;
    return TRUE;
}

BOOL WINAPI IsWindow(HWND hWnd) {
    return as_window(hWnd) != nullptr ? TRUE : FALSE;
}

BOOL WINAPI ShowWindow(HWND hWnd, int nCmdShow) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (!rec || !rec->sdl_window) {
        return FALSE;
    }
    if (nCmdShow == SW_HIDE) {
        SDL_HideWindow(rec->sdl_window);
    } else if (nCmdShow == SW_MINIMIZE || nCmdShow == SW_SHOWMINIMIZED) {
        SDL_MinimizeWindow(rec->sdl_window);
    } else if (nCmdShow == SW_MAXIMIZE) {
        SDL_MaximizeWindow(rec->sdl_window);
    } else {
        SDL_ShowWindow(rec->sdl_window);
    }
    return TRUE;
}

BOOL WINAPI UpdateWindow(HWND hWnd) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (rec && rec->needs_paint && rec->wnd_proc) {
        rec->wnd_proc(hWnd, WM_PAINT, 0, 0);
        rec->needs_paint = false;
    }
    return TRUE;
}

HWND WINAPI SetActiveWindow(HWND hWnd) {
    HWND prev = static_cast<HWND>(g_active_window);
    SdlWindowRecord* rec = as_window(hWnd);
    if (rec) {
        g_active_window = rec;
        if (rec->sdl_window) {
            SDL_RaiseWindow(rec->sdl_window);
        }
    }
    return prev;
}

HWND WINAPI GetActiveWindow() {
    return static_cast<HWND>(g_active_window);
}

BOOL WINAPI SetForegroundWindow(HWND hWnd) {
    SetActiveWindow(hWnd);
    return TRUE;
}

HWND WINAPI GetForegroundWindow() {
    return static_cast<HWND>(g_active_window);
}

BOOL WINAPI PeekMessageA(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg) {
    pump_sdl_events();
    for (auto it = g_message_queue.begin(); it != g_message_queue.end(); ++it) {
        if (hWnd && it->hwnd && it->hwnd != hWnd) {
            continue;
        }
        if ((wMsgFilterMin != 0 || wMsgFilterMax != 0) &&
            (it->message < wMsgFilterMin || it->message > wMsgFilterMax)) {
            continue;
        }
        if (lpMsg) {
            *lpMsg = *it;
        }
        if ((wRemoveMsg & PM_REMOVE) != 0) {
            g_message_queue.erase(it);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL WINAPI GetMessageA(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax) {
    while (!PeekMessageA(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, PM_REMOVE)) {
        Sleep(1);
    }
    return (lpMsg && lpMsg->message == WM_QUIT) ? FALSE : TRUE;
}

BOOL WINAPI TranslateMessage(const MSG* /*lpMsg*/) {
    // WM_CHAR is emitted directly from SDL_EVENT_TEXT_INPUT.
    return TRUE;
}

LRESULT WINAPI DispatchMessageA(const MSG* lpMsg) {
    if (!lpMsg) {
        return 0;
    }
    SdlWindowRecord* rec = as_window(lpMsg->hwnd);
    if (rec && rec->wnd_proc) {
        return rec->wnd_proc(lpMsg->hwnd, lpMsg->message, lpMsg->wParam, lpMsg->lParam);
    }
    return DefWindowProcA(lpMsg->hwnd, lpMsg->message, lpMsg->wParam, lpMsg->lParam);
}

LRESULT WINAPI DefWindowProcA(HWND hWnd, UINT Msg, WPARAM /*wParam*/, LPARAM /*lParam*/) {
    if (Msg == WM_CLOSE) {
        DestroyWindow(hWnd);
        PostQuitMessage(0);
    }
    return 0;
}

LRESULT WINAPI CallWindowProcA(WNDPROC lpPrevWndFunc, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (lpPrevWndFunc) {
        return lpPrevWndFunc(hWnd, Msg, wParam, lParam);
    }
    return DefWindowProcA(hWnd, Msg, wParam, lParam);
}

LRESULT WINAPI SendMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (rec && rec->wnd_proc) {
        return rec->wnd_proc(hWnd, Msg, wParam, lParam);
    }
    return 0;
}

BOOL WINAPI PostMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    MSG msg{};
    msg.hwnd = hWnd;
    msg.message = Msg;
    msg.wParam = wParam;
    msg.lParam = lParam;
    msg.time = GetTickCount();
    g_message_queue.push_back(msg);
    return TRUE;
}

void WINAPI PostQuitMessage(int nExitCode) {
    MSG msg{};
    msg.hwnd = static_cast<HWND>(g_active_window);
    msg.message = WM_QUIT;
    msg.wParam = static_cast<WPARAM>(nExitCode);
    msg.time = GetTickCount();
    g_message_queue.push_back(msg);
}

BOOL WINAPI GetClientRect(HWND hWnd, LPRECT lpRect) {
    if (!lpRect) {
        return FALSE;
    }
    SdlWindowRecord* rec = as_window(hWnd);
    int w = 640;
    int h = 480;
    if (rec && rec->sdl_window) {
        SDL_GetWindowSize(rec->sdl_window, &w, &h);
    }
    lpRect->left = 0;
    lpRect->top = 0;
    lpRect->right = static_cast<LONG>(w);
    lpRect->bottom = static_cast<LONG>(h);
    return TRUE;
}

BOOL WINAPI GetWindowRect(HWND hWnd, LPRECT lpRect) {
    if (!lpRect) {
        return FALSE;
    }
    SdlWindowRecord* rec = as_window(hWnd);
    int x = 0, y = 0, w = 640, h = 480;
    if (rec && rec->sdl_window) {
        SDL_GetWindowPosition(rec->sdl_window, &x, &y);
        SDL_GetWindowSize(rec->sdl_window, &w, &h);
    }
    lpRect->left = static_cast<LONG>(x);
    lpRect->top = static_cast<LONG>(y);
    lpRect->right = static_cast<LONG>(x + w);
    lpRect->bottom = static_cast<LONG>(y + h);
    return TRUE;
}

BOOL WINAPI AdjustWindowRectEx(LPRECT /*lpRect*/, DWORD /*dwStyle*/, BOOL /*bMenu*/, DWORD /*dwExStyle*/) {
    return TRUE;
}

BOOL WINAPI MoveWindow(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL /*bRepaint*/) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (!rec || !rec->sdl_window) {
        return FALSE;
    }
    SDL_SetWindowPosition(rec->sdl_window, X, Y);
    if (nWidth > 0 && nHeight > 0) {
        SDL_SetWindowSize(rec->sdl_window, nWidth, nHeight);
    }
    return TRUE;
}

BOOL WINAPI SetWindowPos(HWND hWnd, HWND /*hWndInsertAfter*/, int X, int Y, int cx, int cy, UINT /*uFlags*/) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (!rec || !rec->sdl_window) {
        return FALSE;
    }
    if (cx > 0 && cy > 0) {
        SDL_SetWindowSize(rec->sdl_window, cx, cy);
    }
    if (X != 0 || Y != 0) {
        SDL_SetWindowPosition(rec->sdl_window, X, Y);
    }
    return TRUE;
}

LONG_PTR WINAPI GetWindowLongA(HWND hWnd, int nIndex) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (!rec) {
        return 0;
    }
    switch (nIndex) {
    case GWL_WNDPROC:   return reinterpret_cast<LONG_PTR>(rec->wnd_proc);
    case GWL_STYLE:     return static_cast<LONG_PTR>(rec->style);
    case GWL_EXSTYLE:   return static_cast<LONG_PTR>(rec->ex_style);
    case GWL_USERDATA:  return rec->user_data;
    case GWL_HINSTANCE: return reinterpret_cast<LONG_PTR>(rec->instance);
    default:            return 0;
    }
}

LONG_PTR WINAPI SetWindowLongA(HWND hWnd, int nIndex, LONG_PTR dwNewLong) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (!rec) {
        return 0;
    }
    const LONG_PTR prev = GetWindowLongA(hWnd, nIndex);
    switch (nIndex) {
    case GWL_WNDPROC:   rec->wnd_proc = reinterpret_cast<WNDPROC>(dwNewLong); break;
    case GWL_STYLE:     rec->style = static_cast<DWORD>(dwNewLong); break;
    case GWL_EXSTYLE:   rec->ex_style = static_cast<DWORD>(dwNewLong); break;
    case GWL_USERDATA:  rec->user_data = dwNewLong; break;
    case GWL_HINSTANCE: rec->instance = reinterpret_cast<HINSTANCE>(dwNewLong); break;
    default:            break;
    }
    return prev;
}

int WINAPI ShowCursor(BOOL bShow) {
    if (bShow) {
        ++g_cursor_display_count;
    } else {
        --g_cursor_display_count;
    }
    if (g_sdl_video_inited) {
        if (g_cursor_display_count >= 0) {
            SDL_ShowCursor();
        } else {
            SDL_HideCursor();
        }
    }
    return g_cursor_display_count;
}

BOOL WINAPI GetCursorPos(LPPOINT lpPoint) {
    if (!lpPoint) {
        return FALSE;
    }
    float x = 0.0f;
    float y = 0.0f;
    if (g_sdl_video_inited) {
        SDL_GetGlobalMouseState(&x, &y);
    }
    lpPoint->x = static_cast<LONG>(x);
    lpPoint->y = static_cast<LONG>(y);
    return TRUE;
}

BOOL WINAPI SetCursorPos(int X, int Y) {
    if (g_sdl_video_inited) {
        SDL_WarpMouseGlobal(static_cast<float>(X), static_cast<float>(Y));
    }
    return TRUE;
}

BOOL WINAPI ScreenToClient(HWND hWnd, LPPOINT lpPoint) {
    if (!lpPoint) {
        return FALSE;
    }
    SdlWindowRecord* rec = as_window(hWnd);
    if (rec && rec->sdl_window) {
        int wx = 0, wy = 0;
        SDL_GetWindowPosition(rec->sdl_window, &wx, &wy);
        lpPoint->x -= static_cast<LONG>(wx);
        lpPoint->y -= static_cast<LONG>(wy);
    }
    return TRUE;
}

BOOL WINAPI ClientToScreen(HWND hWnd, LPPOINT lpPoint) {
    if (!lpPoint) {
        return FALSE;
    }
    SdlWindowRecord* rec = as_window(hWnd);
    if (rec && rec->sdl_window) {
        int wx = 0, wy = 0;
        SDL_GetWindowPosition(rec->sdl_window, &wx, &wy);
        lpPoint->x += static_cast<LONG>(wx);
        lpPoint->y += static_cast<LONG>(wy);
    }
    return TRUE;
}

BOOL WINAPI GetUpdateRect(HWND hWnd, LPRECT lpRect, BOOL /*bErase*/) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (!rec || !rec->needs_paint) {
        return FALSE;
    }
    if (lpRect) {
        GetClientRect(hWnd, lpRect);
    }
    return TRUE;
}

HDC WINAPI BeginPaint(HWND hWnd, LPPAINTSTRUCT lpPaint) {
    if (lpPaint) {
        std::memset(lpPaint, 0, sizeof(*lpPaint));
        GetClientRect(hWnd, &lpPaint->rcPaint);
    }
    SdlWindowRecord* rec = as_window(hWnd);
    if (rec) {
        rec->needs_paint = false;
    }
    return reinterpret_cast<HDC>(static_cast<std::uintptr_t>(1));
}

BOOL WINAPI EndPaint(HWND /*hWnd*/, const PAINTSTRUCT* /*lpPaint*/) {
    return TRUE;
}

BOOL WINAPI InvalidateRect(HWND hWnd, const RECT* /*lpRect*/, BOOL /*bErase*/) {
    SdlWindowRecord* rec = as_window(hWnd);
    if (rec) {
        rec->needs_paint = true;
    }
    return TRUE;
}

HCURSOR WINAPI LoadCursorA(HINSTANCE /*hInstance*/, LPCSTR /*lpCursorName*/) {
    return reinterpret_cast<HCURSOR>(static_cast<std::uintptr_t>(1));
}

HCURSOR WINAPI SetCursor(HCURSOR hCursor) {
    return hCursor;
}

HGDIOBJ WINAPI GetStockObject(int /*i*/) {
    return reinterpret_cast<HGDIOBJ>(static_cast<std::uintptr_t>(1));
}

int WINAPI GetSystemMetrics(int nIndex) {
    if (ensure_sdl_video()) {
        const SDL_DisplayID disp = SDL_GetPrimaryDisplay();
        const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(disp);
        if (mode) {
            if (nIndex == SM_CXSCREEN) return mode->w;
            if (nIndex == SM_CYSCREEN) return mode->h;
        }
    }
    if (nIndex == SM_CXSCREEN) return 1920;
    if (nIndex == SM_CYSCREEN) return 1080;
    return 0;
}

BOOL WINAPI EnumDisplaySettingsA(LPCSTR /*lpszDeviceName*/, DWORD iModeNum, DEVMODEA* lpDevMode) {
    if (!lpDevMode) {
        return FALSE;
    }
    if (!ensure_sdl_video()) {
        return FALSE;
    }
    const SDL_DisplayID disp = SDL_GetPrimaryDisplay();
    if (disp == 0) {
        return FALSE;
    }

    auto fill_mode = [lpDevMode](const SDL_DisplayMode* m) {
        std::memset(lpDevMode, 0, sizeof(*lpDevMode));
        lpDevMode->dmSize = sizeof(*lpDevMode);
        lpDevMode->dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT | DM_DISPLAYFREQUENCY;
        lpDevMode->dmBitsPerPel = 32;
        lpDevMode->dmPelsWidth = static_cast<DWORD>(m->w);
        lpDevMode->dmPelsHeight = static_cast<DWORD>(m->h);
        lpDevMode->dmDisplayFrequency = m->refresh_rate > 0.0f ? static_cast<DWORD>(m->refresh_rate + 0.5f) : 60u;
    };

    if (iModeNum == ENUM_CURRENT_SETTINGS || iModeNum == ENUM_REGISTRY_SETTINGS) {
        const SDL_DisplayMode* desktop = SDL_GetDesktopDisplayMode(disp);
        if (!desktop) {
            return FALSE;
        }
        fill_mode(desktop);
        return TRUE;
    }

    int count = 0;
    SDL_DisplayMode** modes = SDL_GetFullscreenDisplayModes(disp, &count);
    if (!modes || count <= 0 || static_cast<int>(iModeNum) >= count) {
        if (modes) {
            SDL_free(modes);
        }
        return FALSE;
    }
    fill_mode(modes[iModeNum]);
    SDL_free(modes);
    return TRUE;
}

LONG WINAPI ChangeDisplaySettingsA(DEVMODEA* /*lpDevMode*/, DWORD /*dwFlags*/) {
    return DISP_CHANGE_SUCCESSFUL;
}

SHORT WINAPI GetAsyncKeyState(int vKey) {
    if (vKey >= 0 && vKey < static_cast<int>(g_vk_down.size()) && g_vk_down[static_cast<std::size_t>(vKey)]) {
        return static_cast<SHORT>(0x8000);
    }
    return 0;
}

SHORT WINAPI GetKeyState(int nVirtKey) {
    return GetAsyncKeyState(nVirtKey);
}

#endif // !_WIN32
