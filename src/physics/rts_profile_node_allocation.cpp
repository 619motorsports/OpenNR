#include "rts_tree_lifecycle.h"

namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rts.dll 100027C0, 43 bytes. ECX and the last two stack arguments are not read.
// RTS 100027C0: 43 bytes. Preserve original public words and nested call packets.
__declspec(naked) void* __thiscall RtsProfileOpaque::allocate_node_100027c0(std::uint32_t, std::uint32_t, const char*) {
    __asm {
        push ecx
        mov eax, dword ptr [esp + 8h]
        // lea ecx, [esp]; retain the native zero-displacement encoding.
        _emit 08dh
        _emit 04ch
        _emit 024h
        _emit 000h
        push eax
        push ecx
        mov dword ptr [esp + 8h], 0h
        call rts_memory_allocate_1000c530
        add esp, 8h
        test eax, eax
        jne allocated
        pop ecx
        ret 0ch
    allocated:
        // mov eax, dword ptr [esp]; retain the native zero-displacement encoding.
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 000h
        pop ecx
        ret 0ch
    }
}

// rts.dll 100027F0, 16 bytes. The native return is the original ECX pointer.
void* __thiscall RtsProfileOpaque::construct_tree_100027f0() {
    field<std::uint32_t>(this, 0) = 0;
    field<std::uint32_t>(this, 4) = 0;
    field<std::uint32_t>(this, 8) = 0;
    field<std::uint32_t>(this, 12) = 0;
    return this;
}

// rts.dll 1000AB10, 29 bytes. The allocation output reuses the native first argument word.
__declspec(naked) void* __cdecl rts_profile_allocate_1000ab10(std::uint32_t, const char*, const char*) {
    __asm {
        mov eax, dword ptr [esp + 4h]
        lea ecx, [esp + 4h]
        push eax
        push ecx
        call rts_memory_allocate_1000c530
        mov ecx, dword ptr [esp + 0ch]
        add esp, 8h
        neg eax
        sbb eax, eax
        and eax, ecx
        ret
    }
}

// rts.dll 10011F20, 57 bytes. Child and parent links are reloaded after the preceding writes.
void __thiscall RtsProfileOpaque::rotate_left_10011f20() {
    auto* pivot = field<void*>(this, 12);
    const auto moved = field<void*>(pivot, 8);
    field<void*>(this, 12) = moved;
    auto* child = field<void*>(pivot, 8);
    if (child != nullptr)
        field<void*>(child, 4) = this;
    const auto old_parent = field<void*>(this, 4);
    field<void*>(pivot, 4) = old_parent;
    auto* parent = field<void*>(this, 4);
    const auto parent_left = field<void*>(parent, 8);
    if (this == parent_left)
        field<void*>(parent, 8) = pivot;
    else
        field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 8) = this;
    field<void*>(this, 4) = pivot;
}

// rts.dll 10011F60, 57 bytes.
void __thiscall RtsProfileOpaque::rotate_right_10011f60() {
    auto* pivot = field<void*>(this, 8);
    const auto moved = field<void*>(pivot, 12);
    field<void*>(this, 8) = moved;
    auto* child = field<void*>(pivot, 12);
    if (child != nullptr)
        field<void*>(child, 4) = this;
    const auto old_parent = field<void*>(this, 4);
    field<void*>(pivot, 4) = old_parent;
    auto* parent = field<void*>(this, 4);
    const auto parent_left = field<void*>(parent, 8);
    if (this == parent_left)
        field<void*>(parent, 8) = pivot;
    else
        field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 12) = this;
    field<void*>(this, 4) = pivot;
}

// rts.dll 100124C0, 12 bytes. EAX returns the supplied output pointer.
void** __thiscall RtsProfileOpaque::tree_end_100124c0(void** output) {
    *reinterpret_cast<void* volatile*>(output) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(this) + 4);
    return output;
}

// rts.dll 10012680, 27 bytes. Capture the input value after all four base-node stores.
void* __thiscall RtsProfileOpaque::construct_node_10012680(void** value) {
    field<std::uint32_t>(this, 0) = 0;
    field<std::uint32_t>(this, 4) = 0;
    field<std::uint32_t>(this, 8) = 0;
    field<std::uint32_t>(this, 12) = 0;
    const auto entry = *reinterpret_cast<void* volatile*>(value);
    field<void*>(this, 16) = entry;
    return this;
}

}
