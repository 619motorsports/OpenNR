#include "rts_concrete_file.h"

namespace nr::physics {
namespace {

template<class T> T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void copy_mode(char* output, const char* input) {
    std::uint32_t offset = 0;
    std::uint8_t value;
    do {
        value = *reinterpret_cast<const volatile std::uint8_t*>(input + offset);
        *reinterpret_cast<volatile std::uint8_t*>(output + offset) = value;
        ++offset;
    } while (value != 0);
}

}

// RTS 10006E80, 318 bytes. Preserve the original public words and call packets.
__declspec(naked) std::uint32_t RtsRawFileOpaque::open_10006e80(const char*, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 08h
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 010ch]
        test eax, eax
        je L10006ea3
        cmp eax, 01h
        je L10006ea3
        cmp eax, 02h
        je L10006ea3
        xor eax, eax
        pop esi
        add esp, 08h
        ret 0ch
    L10006ea3:
        mov al, byte ptr [esp + 018h]
        mov byte ptr [esp + 04h], 00h
        test al, al
        je L10006ec6
        xor eax, eax
    L10006eb2:
        mov cl, byte ptr [eax + rts_file_mode_1002b2dc]
        mov byte ptr [esp + eax + 04h], cl
        inc eax
        test cl, cl
        jne L10006eb2
        jmp L10006f96
    L10006ec6:
        xor eax, eax
    L10006ec8:
        mov cl, byte ptr [eax + rts_file_mode_1002b2e0]
        mov byte ptr [esp + eax + 04h], cl
        inc eax
        test cl, cl
        jne L10006ec8
        mov edx, dword ptr [esp + 014h]
        mov eax, edx
        and eax, 0201h
        cmp eax, 0201h
        jne L10006efc
        xor eax, eax
    L10006eeb:
        mov cl, byte ptr [eax + rts_file_mode_1002b2e4]
        mov byte ptr [esp + eax + 04h], cl
        inc eax
        test cl, cl
        jne L10006eeb
        jmp L10006f72
    L10006efc:
        mov ecx, edx
        and ecx, 0202h
        cmp ecx, 0202h
        jne L10006f1f
        xor eax, eax
    L10006f0e:
        mov cl, byte ptr [eax + rts_file_mode_1002b2e8]
        mov byte ptr [esp + eax + 04h], cl
        inc eax
        test cl, cl
        jne L10006f0e
        jmp L10006f72
    L10006f1f:
        mov eax, edx
        and eax, 02h
        cmp al, 02h
        jne L10006f3b
        xor eax, eax
    L10006f2a:
        mov cl, byte ptr [eax + rts_file_mode_1002b2ec]
        mov byte ptr [esp + eax + 04h], cl
        inc eax
        test cl, cl
        jne L10006f2a
        jmp L10006f72
    L10006f3b:
        mov ecx, edx
        and ecx, 0ah
        cmp cl, 0ah
        jne L10006f58
        xor eax, eax
    L10006f47:
        mov cl, byte ptr [eax + rts_file_mode_1002b2f0]
        mov byte ptr [esp + eax + 04h], cl
        inc eax
        test cl, cl
        jne L10006f47
        jmp L10006f72
    L10006f58:
        mov eax, edx
        and eax, 08h
        cmp al, 08h
        jne L10006f72
        xor eax, eax
    L10006f63:
        mov cl, byte ptr [eax + rts_file_mode_1002b2f4]
        mov byte ptr [esp + eax + 04h], cl
        inc eax
        test cl, cl
        jne L10006f63
    L10006f72:
        and edx, 04000h
        cmp edx, 04000h
        jne L10006f96
        lea ecx, [esp + 04h]
        push 062h
        push ecx
        call rts_strchr
        add esp, 08h
        test eax, eax
        je L10006f96
        mov byte ptr [eax], 074h
    L10006f96:
        mov eax, dword ptr [esp + 010h]
        lea edx, [esp + 04h]
        push edx
        push eax
        call rts_open_stream_100172b5
        add esp, 08h
        xor ecx, ecx
        test eax, eax
        setne cl
        mov dword ptr [esi + 0108h], eax
        mov eax, ecx
        pop esi
        add esp, 08h
        ret 0ch
    }
}

// rts.dll 10007110, 107 bytes. Reload the original output home after the stream callback.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t RtsRawFileOpaque::read_10007110(std::uint32_t* output_count, void* output, std::uint32_t bytes){
    __asm {
        mov eax, dword ptr [ecx + 0x10c]
        push edi
        xor edi, edi
        test eax, eax
        je native_1000712d
        cmp eax, 0x1
        je native_1000712d
        cmp eax, 0x2
        je native_1000712d
        xor eax, eax
        pop edi
        ret 0xc
    native_1000712d:
        mov eax, dword ptr [esp + 0x10]
        push esi
        mov esi, dword ptr [ecx + 0x108]
        mov ecx, dword ptr [esp + 0x10]
        push esi
        push eax
        push 0x1
        push ecx
        call rts_read_stream_1001748d
        add esp, 0x10
        test eax, eax
        je native_1000715f
        mov edx, dword ptr [esp + 0xc]
        mov edi, 0x1
        pop esi
        mov dword ptr [edx], eax
        mov eax, edi
        pop edi
        ret 0xc
    native_1000715f:
        test byte ptr [esi + 0xc], 0x20
        jne native_1000716a
        mov edi, 0x1
    native_1000716a:
        mov eax, dword ptr [esp + 0xc]
        pop esi
        mov dword ptr [eax], 0x0
        mov eax, edi
        pop edi
        ret 0xc
    }
}
#pragma runtime_checks("", restore)

// rts.dll 100078A0, 128 bytes. Publish the original force word as the read-count output.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t RtsRawFileOpaque::prepare_100078a0(std::uint32_t force){
    __asm {
        push esi
        mov esi, ecx
        push edi
        mov eax, 0x1
        mov ecx, dword ptr [esi + 0x111]
        lea edx, [esi + ecx + 0x11d]
        mov ecx, dword ptr [esi + 0x119]
        cmp ecx, edx
        jbe native_100078c6
        cmp byte ptr [esp + 0xc], al
        jne native_1000791b
    native_100078c6:
        lea edi, [esi + 0x11d]
        push 0x800
        lea eax, [esp + 0x10]
        push edi
        push eax
        mov ecx, esi
        call RtsRawFileOpaque::read_10007110
        cmp eax, 0x1
        jne native_10007914
        mov ecx, dword ptr [esp + 0xc]
        mov dword ptr [esi + 0x115], edi
        test ecx, ecx
        lea edx, [ecx + esi + 0x11d]
        mov dword ptr [esi + 0x111], 0x0
        sete cl
        mov dword ptr [esi + 0x119], edx
        mov byte ptr [esi + 0x921], cl
        pop edi
        pop esi
        ret 0x4
    native_10007914:
        mov byte ptr [esi + 0x921], 0x1
    native_1000791b:
        pop edi
        pop esi
        ret 0x4
    }
}
#pragma runtime_checks("", restore)

}
