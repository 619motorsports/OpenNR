#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"

#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace nr::graphics {

#pragma pack(push, 1)
struct DxgRenderer {
    std::uint8_t prefix[0x9d92];
    void* child;
    std::uint32_t childUsers;
    std::uint8_t suffix[0x9dd6 - 0x9d9a];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(DxgRenderer, childUsers) == 0x9d96), "");
NR_ASSERT_LAYOUT_32((sizeof(DxgRenderer) == 0x9dd6), "");

DxgRenderer* volatile dxg_active_renderer_100b5aa0;
DxgRenderer* volatile dxg_bound_renderer_100b5aac;

std::int32_t __cdecl begin_dxg_pools_10026d40();
void __cdecl end_dxg_pools_10026ee0();
DxgRenderer* __fastcall construct_dxg_renderer_10009230(DxgRenderer*);
void __fastcall destroy_dxg_renderer_10009480(DxgRenderer*);

// rend_dxg.dll 10009500 and 10009520.
void __fastcall retain_dxg_renderer_child_10009500(DxgRenderer* renderer) {
    if (renderer->child != nullptr) {
        ++renderer->childUsers;
    }
}

void __fastcall release_dxg_renderer_child_10009520(DxgRenderer* renderer) {
    if (renderer->childUsers == 0 || --renderer->childUsers != 0) {
        return;
    }
    void* const child = renderer->child;
    if (child != nullptr) {
        using Delete = void (__fastcall*)(void*, void*, std::uint32_t);
        const auto* table = *static_cast<Delete const* const*>(child);
        table[0](child, nullptr, 1);
        renderer->child = nullptr;
    }
}

// rend_dxg.dll rendererBind, ordinal 40 at 10009560.
std::int32_t __cdecl bind_dxg_renderer_10009560(void** result) {
    dxg_active_renderer_100b5aa0 = nullptr;
    *result = nullptr;
    if (begin_dxg_pools_10026d40() != 1) {
        return 0;
    }
    void* storage = result;
    if (::_memAlloc(&storage, sizeof(DxgRenderer)) != 0 && storage != nullptr) {
        auto* const renderer = construct_dxg_renderer_10009230(static_cast<DxgRenderer*>(storage));
        dxg_active_renderer_100b5aa0 = renderer;
        if (renderer != nullptr) {
            *result = renderer;
            dxg_bound_renderer_100b5aac = renderer;
            return 1;
        }
    } else {
        dxg_active_renderer_100b5aa0 = nullptr;
    }
    *result = nullptr;
    return 0;
}

// rend_dxg.dll rendererUnbind, ordinal 41 at 100095D0.
void __cdecl unbind_dxg_renderer_100095d0() {
    end_dxg_pools_10026ee0();
    if (auto* const renderer = dxg_active_renderer_100b5aa0) {
        destroy_dxg_renderer_10009480(renderer);
        ::_memFree(renderer);
        dxg_active_renderer_100b5aa0 = nullptr;
    }
}

// 10008E00. DLL detach restores the display without freeing the renderer.
BOOL WINAPI dxg_dll_main_10008e00(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_DETACH && dxg_active_renderer_100b5aa0) {
        ChangeDisplaySettingsA(nullptr, 0);
        dxg_active_renderer_100b5aa0 = nullptr;
    }
    return TRUE;
}

} // namespace nr::graphics
