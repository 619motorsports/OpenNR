#include "rts_file_create.h"
#include "../network/rts_runtime_file_lifecycle.h"

namespace nr::physics {
char rts_file_close_log_1002b2cc[6] = "close";
char rts_file_create_log_1002b2d4[7] = "create";

namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
nr2003::network::RtsOpenFilePool* pool() {
    return reinterpret_cast<nr2003::network::RtsOpenFilePool*>(nr2003::network::rts_file_pool_1003bd80);
}
}

// rts.dll 10005660, 5 bytes. The native entry tail-jumps to the complete creator.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005660(std::uint32_t, std::uint32_t) {
    __asm jmp rts_file_create_10006df0
}

// rts.dll 10006DF0, 139 bytes. Registry exhaustion does not change native creation success.
std::uint32_t __cdecl rts_file_create_10006df0(void** output, const char* name) {
    void* memory;
    if (rts_memory_allocate_1000c530(&memory, 0x111) == 0) return 0;
    auto* allocation = *reinterpret_cast<RtsRawFileOpaque* volatile*>(&memory);
    if (allocation == nullptr) return 0;
    const auto* filename = *reinterpret_cast<const char* volatile*>(&name);
    auto* file = allocation->construct_base_10006cf0(filename, 0);
    if (file == nullptr) return 0;
    if (file->open_10006e80(filename, 0, 1) != 1) {
        using Delete = RtsRawFileOpaque* (__thiscall*)(void*, std::uint32_t);
        auto* table = field<void**>(file, 0);
        reinterpret_cast<Delete>(*reinterpret_cast<void* volatile*>(table))(file, 1);
        return 0;
    }
    pool()->add_10007940(file, filename);
    auto* slot = *reinterpret_cast<void** volatile*>(&output);
    field<std::uint8_t>(file, 0x110) = 1;
    *reinterpret_cast<void* volatile*>(slot) = file;
    if (rts_file_log_enabled_10007a70() != 0) rts_file_log_10007a80(rts_file_create_log_1002b2d4, filename);
    return 1;
}

// RTS 10006D60, 136 bytes. Preserve the original public words and call packets.
__declspec(naked) std::uint32_t RtsRawFileOpaque::close_10006d60() {
    __asm {
        push esi
        mov esi, ecx
        push edi
        xor edi, edi
        mov eax, dword ptr [esi + 010ch]
        test eax, eax
        je L10006d7f
        cmp eax, 01h
        je L10006d7f
        cmp eax, 02h
        je L10006d7f
        pop edi
        xor eax, eax
        pop esi
        ret
    L10006d7f:
        mov al, byte ptr [esi + 0110h]
        test al, al
        je L10006dde
        mov eax, dword ptr [esi + 0108h]
        test eax, eax
        je L10006dae
        push eax
        call rts_fclose
        add esp, 04h
        mov dword ptr [esi + 0108h], 00h
        neg eax
        sbb eax, eax
        test eax, eax
        jne L10006de3
    L10006dae:
        call rts_file_log_enabled_10007a70
        test al, al
        je L10006dcc
        mov eax, dword ptr [esi]
        mov ecx, esi
        call dword ptr [eax + 028h]
        push eax
        push offset rts_file_close_log_1002b2cc
        call rts_file_log_10007a80
        add esp, 08h
    L10006dcc:
        push esi
        mov ecx, offset nr2003::network::rts_file_pool_1003bd80
        call nr2003::network::RtsOpenFilePool::remove_100079d0
        mov byte ptr [esi + 0110h], 00h
    L10006dde:
        mov edi, 01h
    L10006de3:
        mov eax, edi
        pop edi
        pop esi
        ret
    }
}

// RTS 10006D40, 32 bytes. Preserve the original public words and call packets.
__declspec(naked) void RtsRawFileOpaque::destroy_10006d40() {
    __asm {
        push esi
        mov esi, ecx
        mov al, byte ptr [esi + 0110h]
        mov dword ptr [esi], offset rts_file_stream_table_10025284
        test al, al
        je L10006d58
        call RtsRawFileOpaque::close_10006d60
    L10006d58:
        mov dword ptr [esi], offset rts_file_base_table_100252b8
        pop esi
        ret
    }
}

// rts.dll 10007B20, 32 bytes. Read the native flags BYTE before the table store.
RtsRawFileOpaque* RtsRawFileOpaque::delete_base_10007b20(std::uint32_t flags) {
    const auto bits = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    field<const std::uintptr_t*>(this, 0) = rts_file_base_table_100252b8;
    if ((bits & 1u) != 0) rts_memory_free_1000c5b0(this);
    return this;
}

// RTS 10007B40, 34 bytes. Retain the late delete flag and original free word.
__declspec(naked) RtsRawFileOpaque* RtsRawFileOpaque::delete_stream_10007b40(std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call RtsRawFileOpaque::destroy_10006d40
        test byte ptr [esp + 08h], 01h
        je L10007b5c
        test esi, esi
        je L10007b5c
        push esi
        call rts_memory_free_1000c5b0
        add esp, 04h
    L10007b5c:
        mov eax, esi
        pop esi
        ret 04h
    }
}

}
