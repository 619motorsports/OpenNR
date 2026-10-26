#include "application_profile.h"
#include "layout_slider.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00614750..00614A29.
__declspec(noinline) void* __fastcall initialize_nine_image_view_00614750(void* view, void*, const char*, std::uint32_t) {
    struct Capture {
        void* view; const char* name; void** last; void* a; void* b; void* c;
        void* first_raw; void* second_raw; std::uint32_t first_height, order;
        std::uint8_t flags[7];
    }; volatile Capture saved;
    saved.view = view;
    initialize_view_resource_base_00614fd0(saved.view, nullptr, 0, 0, 0, 0, 0, 0);
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.order, eax
    }
    field<std::uint32_t>(saved.view, 0x47) = 0;
    field<std::uint32_t>(saved.view, 0x4B) = 0;
    field<void* const*>(saved.view, 0) = nine_image_view_table_006fa440;
    set_view_resource_order_006151b0(saved.view, nullptr, saved.order);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.name, eax
    }
    auto* bytes = static_cast<std::uint8_t*>(saved.view);
    field<std::uint8_t>(saved.view, 0x87) = 0;
    saved.flags[0] = load_profile_image_006146a0(saved.view, nullptr, reinterpret_cast<void**>(bytes + 0x4F), nullptr, saved.name, 0x30);
    std::uint8_t result = load_profile_image_006146a0(saved.view, nullptr, reinterpret_cast<void**>(bytes + 0x53), reinterpret_cast<void**>(bytes + 0x57), saved.name, 0x31);
    // Native stores replace only the low byte of each actual incoming word.
    __asm {
        mov al, result
        mov byte ptr [ebp+0Ch], al
    }
    result = load_profile_image_006146a0(saved.view, nullptr, reinterpret_cast<void**>(bytes + 0x5B), nullptr, saved.name, 0x32);
    __asm {
        mov al, result
        mov byte ptr [ebp+8], al
    }
    saved.flags[1] = load_profile_image_006146a0(saved.view, nullptr, reinterpret_cast<void**>(bytes + 0x5F), reinterpret_cast<void**>(bytes + 0x63), saved.name, 0x33);
    saved.flags[2] = load_profile_image_006146a0(saved.view, nullptr, reinterpret_cast<void**>(bytes + 0x67), nullptr, saved.name, 0x34);
    saved.flags[3] = load_profile_image_006146a0(saved.view, nullptr, reinterpret_cast<void**>(bytes + 0x6B), reinterpret_cast<void**>(bytes + 0x6F), saved.name, 0x35);
    saved.flags[4] = load_profile_image_006146a0(saved.view, nullptr, reinterpret_cast<void**>(bytes + 0x73), nullptr, saved.name, 0x36);
    saved.flags[5] = load_profile_image_006146a0(saved.view, nullptr, reinterpret_cast<void**>(bytes + 0x77), reinterpret_cast<void**>(bytes + 0x7B), saved.name, 0x37);
    saved.last = reinterpret_cast<void**>(bytes + 0x7F);
    saved.flags[6] = load_profile_image_006146a0(saved.view, nullptr, saved.last, reinterpret_cast<void**>(bytes + 0x83), saved.name, 0x38);
    bool complete = saved.flags[0] != 0;
    if (complete) {
        __asm {
        mov al, byte ptr [ebp+0Ch]
        mov result, al
    }
        complete = result != 0;
    }
    if (complete) {
        __asm {
        mov al, byte ptr [ebp+8]
        mov result, al
    }
        complete = result != 0;
    }
    if (complete) complete = saved.flags[1] != 0;
    if (complete) complete = saved.flags[2] != 0;
    if (complete) complete = saved.flags[3] != 0;
    if (complete) complete = saved.flags[4] != 0;
    if (complete) complete = saved.flags[5] != 0;
    if (complete) complete = saved.flags[6] != 0;
    field<std::uint8_t>(saved.view, 0x87) = complete;
    if (!complete) return saved.view;

    saved.a = field<void*>(saved.view, 0x53);
    saved.b = field<void*>(saved.view, 0x4F);
    // The native scratch words now replace both incoming arguments in full.
    __asm {
        mov eax, saved.a
        mov dword ptr [ebp+8], eax
    }
    saved.first_raw = field<void*>(saved.a, 0xC);
    saved.second_raw = field<void*>(saved.b, 0xC);
    auto height = bitmap_height_0061a8d0(saved.first_raw);
    __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
    }
    height = bitmap_height_0061a8d0(saved.second_raw);
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
    }
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

    saved.c = field<void*>(saved.view, 0x5B);
    saved.second_raw = field<void*>(saved.b, 0xC);
    saved.first_raw = field<void*>(saved.c, 0xC);
    height = bitmap_height_0061a8d0(saved.first_raw);
    __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
    }
    height = bitmap_height_0061a8d0(saved.second_raw);
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
    }
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.a, eax
    }
    saved.second_raw = field<void*>(saved.c, 0xC);
    saved.first_raw = field<void*>(saved.a, 0xC);
    saved.first_height = bitmap_height_0061a8d0(saved.first_raw);
    height = bitmap_height_0061a8d0(saved.second_raw);
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

    saved.a = *reinterpret_cast<void* volatile*>(saved.last);
    saved.b = field<void*>(saved.view, 0x77);
    saved.first_raw = field<void*>(saved.a, 0xC);
    saved.second_raw = field<void*>(saved.b, 0xC);
    height = bitmap_height_0061a8d0(saved.first_raw);
    __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
    }
    height = bitmap_height_0061a8d0(saved.second_raw);
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
    }
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

    saved.c = field<void*>(saved.view, 0x5F);
    saved.second_raw = field<void*>(saved.b, 0xC);
    saved.first_raw = field<void*>(saved.c, 0xC);
    height = bitmap_height_0061a8d0(saved.first_raw);
    __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
    }
    height = bitmap_height_0061a8d0(saved.second_raw);
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
    }
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

    saved.first_raw = field<void*>(saved.a, 0xC);
    saved.second_raw = field<void*>(saved.c, 0xC);
    saved.first_height = bitmap_height_0061a8d0(saved.first_raw);
    height = bitmap_height_0061a8d0(saved.second_raw);
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

    saved.a = field<void*>(saved.view, 0x6B);
    saved.b = field<void*>(saved.view, 0x73);
    saved.first_raw = field<void*>(saved.a, 0xC);
    saved.second_raw = field<void*>(saved.b, 0xC);
    height = bitmap_height_0061a8d0(saved.first_raw);
    __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
    }
    height = bitmap_height_0061a8d0(saved.second_raw);
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
    }
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

    saved.c = field<void*>(saved.view, 0x67);
    saved.second_raw = field<void*>(saved.b, 0xC);
    saved.first_raw = field<void*>(saved.c, 0xC);
    height = bitmap_height_0061a8d0(saved.first_raw);
    __asm {
        mov eax, height
        mov dword ptr [ebp+0Ch], eax
    }
    height = bitmap_height_0061a8d0(saved.second_raw);
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.first_height, eax
    }
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;

    saved.first_raw = field<void*>(saved.a, 0xC);
    saved.second_raw = field<void*>(saved.c, 0xC);
    saved.first_height = bitmap_height_0061a8d0(saved.first_raw);
    height = bitmap_height_0061a8d0(saved.second_raw);
    if (height != saved.first_height) field<std::uint8_t>(saved.view, 0x87) = 0;
    return saved.view;
}

// Main 00614A30..00614B47 releases current cells in native order.
__declspec(noinline) void __fastcall dispose_nine_image_view_00614a30(void* view, void*) {
    const auto first = field<std::uint32_t>(view, 0x57);
    field<void* const*>(view, 0) = nine_image_view_table_006fa440;
    if (first) release_slider_bitmap_0061aa10(first);
    const std::uint32_t bitmap_offsets[] = {0x63, 0x6F, 0x7B, 0x83};
    for (auto offset : bitmap_offsets) {
        const auto bitmap = field<std::uint32_t>(view, offset);
        if (bitmap) release_slider_bitmap_0061aa10(bitmap);
    }
    const std::uint32_t resource_offsets[] = {0x4F, 0x53, 0x5B, 0x5F, 0x67, 0x6B, 0x73, 0x77, 0x7F};
    // shortcut: pending-stack aliases differ; add an ABI bridge if callers require them.
    for (auto offset : resource_offsets) {
        auto* resource = field<void*>(view, offset);
        if (resource) resource_manager_00611db0()->release_00612950(resource);
    }
    dispose_linked_view_resource_00614680(view, nullptr);
}

// Main 00614F90..00614FB1 reads the delete flag after resource teardown.
__declspec(noinline) void* __fastcall destroy_nine_image_view_00614f90(void* view, void*, std::uint32_t flags) {
    dispose_nine_image_view_00614a30(view, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1) != 0 && view)
        mem_free_005cfccc(view);
    return view;
}
}
