#include "layout_multiline.h"
#include "../core/task_thread.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00609AF0..00609BCF.
__declspec(noinline) void* __fastcall initialize_layout_values_00609af0(void* control, void*, const char*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    struct Capture { void* control; const char* name; std::uint32_t kind, flags, x, y, message; }; volatile Capture saved;
    saved.control = control;
    field<std::uint32_t>(saved.control, 0x1A1) = 0;
    field<std::uint32_t>(saved.control, 0x1A5) = 0;
    field<std::uint8_t>(saved.control, 0x8F) = 1;
    field<std::uint8_t>(saved.control, 0x90) = 1;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.name, eax
    }
    field<void* const*>(saved.control, 0) = layout_control_table_006f9a30;
    field<void*>(saved.control, 0x12) = nullptr;
    field<void*>(saved.control, 0xE) = nullptr;
    field<void*>(saved.control, 0xA) = nullptr;
    field<std::uint8_t>(saved.control, 8) = 0;
    field<std::uint8_t>(saved.control, 9) = 0;
    field<void*>(saved.control, 4) = nullptr;
    core::copy_n_006c4b00(static_cast<char*>(saved.control) + 0x91, saved.name, 0xFF);
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov saved.flags, eax
        mov edx, dword ptr [ebp+0Ch]
        mov saved.kind, edx
        mov ecx, dword ptr [ebp+1Ch]
        mov saved.message, ecx
    }
    field<std::uint32_t>(saved.control, 0x195) = saved.flags;
    __asm {
        mov eax, dword ptr [ebp+18h]
        mov saved.y, eax
    }
    field<std::uint32_t>(saved.control, 0x191) = saved.kind;
    __asm {
        mov edx, dword ptr [ebp+14h]
        mov saved.x, edx
    }
    field<std::uint32_t>(saved.control, 0x1A5) = saved.y;
    field<std::uint32_t>(saved.control, 0x7F) = 0xBF800000;
    field<std::uint32_t>(saved.control, 0x83) = 0xBF800000;
    field<std::uint32_t>(saved.control, 0x87) = 0xBF800000;
    field<std::uint32_t>(saved.control, 0x8B) = 0xBF800000;
    field<std::uint32_t>(saved.control, 0x199) = 0;
    field<std::uint32_t>(saved.control, 0x19D) = saved.message;
    field<std::uint32_t>(saved.control, 0x1A1) = saved.x;
    field<std::uint32_t>(saved.control, 0x1A9) = 0;
    field<std::uint32_t>(saved.control, 0x17) = 0;
    field<std::uint32_t>(saved.control, 0x1B) = 0;
    field<std::uint32_t>(saved.control, 0x1F) = 0;
    field<std::uint32_t>(saved.control, 0x23) = 0;
    field<std::uint32_t>(saved.control, 0x27) = 0;
    field<std::uint32_t>(saved.control, 0x2B) = 0;
    field<std::uint32_t>(saved.control, 0x2F) = 0;
    field<std::uint32_t>(saved.control, 0x33) = 0;
    field<std::uint32_t>(saved.control, 0x37) = 0;
    field<std::uint32_t>(saved.control, 0x43) = 0;
    field<std::uint32_t>(saved.control, 0x47) = 0;
    field<std::uint32_t>(saved.control, 0x4B) = 0;
    field<std::uint32_t>(saved.control, 0x4F) = 0;
    field<std::uint32_t>(saved.control, 0x53) = 0;
    field<std::uint32_t>(saved.control, 0x57) = 0;
    field<std::uint32_t>(saved.control, 0x5B) = 0;
    return saved.control;
}

// NR2003.exe 005FDB60..005FDBA8.
__declspec(noinline) void* __fastcall initialize_multiline_base_005fdb60(void* control, void*, const char* name, std::uint32_t kind, std::uint32_t flags, std::uint32_t x, std::uint32_t y, std::uint32_t message) {
    struct Capture { void* control; }; volatile Capture saved;
    saved.control = control;
    initialize_layout_values_00609af0(saved.control, nullptr, name, kind, flags, x, y, message);
    field<std::uint8_t>(saved.control, 0x8F) = 1;
    field<std::uint8_t>(saved.control, 0x1AD) = 0;
    field<void*>(saved.control, 0x1AE) = nullptr;
    field<void* const*>(saved.control, 0) = layout_multiline_base_table_006f9010;
    return saved.control;
}

// NR2003.exe 00609E80..00609E86.
__declspec(noinline) std::uint32_t __fastcall layout_control_kind_00609e80(void* control, void*) {
    return field<std::uint32_t>(control, 0x191);
}
}

#pragma runtime_checks("", off)
#pragma optimize("gsy", on)
namespace nr2003::menus {
// NR2003.exe 00609EA0..00609EA6.
std::uint32_t __fastcall layout_control_identifier_00609ea0(void* child, void*) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(child) + 0x199);
}

// NR2003.exe 00609E70..00609E77.
void __fastcall invalidate_layout_child_00609e70(void* control, void* incoming_edx) {
    void* const receiver = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(control) + 0x12);
    auto* const table = *static_cast<const std::uintptr_t* volatile*>(receiver);
    using Invalidate = void (__fastcall*)(void*, void*);
    return reinterpret_cast<Invalidate>(table[0x08 / 4])(receiver, incoming_edx);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
