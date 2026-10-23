#include "rts_archive_key_tree.h"

namespace nr::physics {
namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset = 0) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
void* add(void* pointer, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}
void copy_forward(void* output, const void* input, std::uint32_t bytes) {
    auto destination = reinterpret_cast<std::uintptr_t>(output);
    auto source = reinterpret_cast<std::uintptr_t>(input);
    for (auto words = bytes >> 2; words != 0; --words, destination += 4, source += 4) {
        *reinterpret_cast<volatile std::uint32_t*>(destination) = *reinterpret_cast<const volatile std::uint32_t*>(source);
    }
    for (auto tail = bytes & 3u; tail != 0; --tail, ++destination, ++source) {
        *reinterpret_cast<volatile std::uint8_t*>(destination) = *reinterpret_cast<const volatile std::uint8_t*>(source);
    }
}
}

// rts.dll 1000A9A0, 57 bytes. Retain the shared buffer before the three DWORD and final WORD copies.
void* RtsArchiveKeyOpaque::copy_record_1000a9a0(void* input) {
    auto* source = *reinterpret_cast<void* volatile*>(&input);
    field<std::uint32_t>(this) = field<std::uint32_t>(source);
    auto* buffer = field<void*>(source, 4);
    field<void*>(this, 4) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    for (std::uint32_t offset = 8; offset != 20; offset += 4) field<std::uint32_t>(this, offset) = field<std::uint32_t>(source, offset);
    field<std::uint16_t>(this, 20) = field<std::uint16_t>(source, 20);
    return this;
}

// rts.dll 1000A9E0, 25 bytes.
void* RtsArchiveKeyOpaque::copy_key_1000a9e0(void* input) {
    auto* source = *reinterpret_cast<void* volatile*>(&input);
    field<std::uint32_t>(this) = field<std::uint32_t>(source);
    auto* buffer = field<void*>(source, 4);
    field<void*>(this, 4) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    return this;
}

// rts.dll 1000AB30, 41 bytes. Keep the final-reference free argument at the original word.
__declspec(naked) void RtsArchiveKeyOpaque::clear_key_1000ab30() {
    __asm {
        push esi
        mov esi, ecx
        mov dword ptr [esi], 00h
        mov eax, dword ptr [esi + 04h]
        test eax, eax
        je L1000ab50
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne L1000ab50
        push eax
        call rts_memory_free_1000c5b0
        add esp, 04h
    L1000ab50:
        mov dword ptr [esi + 04h], 00h
        pop esi
        ret
    }
}

// rts.dll 1000AB60, 20 bytes. The terminator store precedes the returned text pointer.
char* RtsArchiveKeyOpaque::text_1000ab60() {
    auto* buffer = field<void*>(this, 4);
    if (buffer == nullptr) return nullptr;
    const auto size = field<std::uint32_t>(this);
    auto* text = add(buffer, 8);
    field<std::uint8_t>(text, size) = 0;
    return static_cast<char*>(text);
}

// rts.dll 1000AC30, 19 bytes.
void* RtsArchiveKeyOpaque::copy_reference_1000ac30(void** input) {
    auto* buffer = *reinterpret_cast<void* volatile*>(input);
    field<void*>(this) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    return this;
}

// rts.dll 1000AC50, 47 bytes. Retain the replacement across the original free argument home.
__declspec(naked) void* RtsArchiveKeyOpaque::assign_reference_1000ac50(void**) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push esi
        push edi
        mov esi, ecx
        mov edi, dword ptr [eax]
        test edi, edi
        je L1000ac60
        inc dword ptr [edi]
    L1000ac60:
        mov eax, dword ptr [esi]
        test eax, eax
        je L1000ac76
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne L1000ac76
        push eax
        call rts_memory_free_1000c5b0
        add esp, 04h
    L1000ac76:
        mov dword ptr [esi], edi
        mov eax, esi
        pop edi
        pop esi
        ret 04h
    }
}

// rts.dll 1000AC80, 33 bytes.
__declspec(naked) void RtsArchiveKeyOpaque::clear_reference_1000ac80() {
    __asm {
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi]
        test eax, eax
        je L1000ac99
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne L1000ac99
        push eax
        call rts_memory_free_1000c5b0
        add esp, 04h
    L1000ac99:
        mov dword ptr [esi], 00h
        pop esi
        ret
    }
}

// rts.dll 1000ACB0, 25 bytes. Forward the final-reference free from the original pending word.
__declspec(naked) void __stdcall rts_archive_release_buffer_1000acb0(void*) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        test eax, eax
        je L1000acc6
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne L1000acc6
        push eax
        call rts_memory_free_1000c5b0
        pop ecx
    L1000acc6:
        ret 04h
    }
}

// rts.dll 1000ACD0, one byte. This is the complete native hook.
__declspec(naked) void __cdecl rts_archive_buffer_hook_1000acd0() { __asm _emit 0xc3 }

// rts.dll 1000ACE0, 25 bytes.
std::uint32_t __cdecl rts_archive_text_length_1000ace0(const char* text) {
    auto* current = *reinterpret_cast<const char* volatile*>(&text);
    std::uint32_t count = 0;
    if (current != nullptr) while (*reinterpret_cast<const volatile std::uint8_t*>(current++) != 0) ++count;
    return count;
}

// rts.dll 1000AD00, 35 bytes. Keep the forward DWORD copy before its BYTE tail.
void __cdecl rts_archive_copy_bytes_1000ad00(void* output, const void* input, std::uint32_t bytes) {
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    if (count != 0) copy_forward(output, input, count);
}

// rts.dll 1000AEA0, 17 bytes.
void* RtsArchiveKeyOpaque::retain_buffer_1000aea0(void* buffer) {
    auto* captured = *reinterpret_cast<void* volatile*>(&buffer);
    field<void*>(this) = captured;
    if (captured != nullptr) ++field<std::uint32_t>(captured);
    return this;
}

// rts.dll 1000AEC0, 59 bytes. Reload the captured fill source BYTE for every output BYTE.
void* RtsArchiveKeyOpaque::fill_buffer_1000aec0(std::int32_t capacity, const std::uint8_t* fill) {
    const auto count = *reinterpret_cast<volatile std::int32_t*>(&capacity);
    field<std::uint32_t>(this) = 0;
    field<std::int32_t>(this, 4) = count;
    if (count > 0) {
        auto* value = *reinterpret_cast<const std::uint8_t* volatile*>(&fill);
        for (std::uint32_t offset = 0; static_cast<std::int32_t>(offset) < count; ++offset) {
            auto* destination = add(this, offset + 8u);
            if (destination != nullptr) field<std::uint8_t>(destination) = *reinterpret_cast<const volatile std::uint8_t*>(value);
        }
    }
    return this;
}

// rts.dll 1000AA00, 270 bytes. Keep the actual incoming fill BYTE and both adjacent reference words.
__declspec(naked) void* RtsArchiveKeyOpaque::construct_text_1000aa00(const char*) {
    __asm {
        sub esp, 08h
        push ebx
        push ebp
        push esi
        mov esi, dword ptr [esp + 018h]
        mov ebx, ecx
        xor ebp, ebp
        cmp esi, ebp
        mov dword ptr [ebx], ebp
        mov dword ptr [ebx + 04h], ebp
        je L1000ab03
        cmp byte ptr [esi], 00h
        je L1000aa29
    L1000aa20:
        mov al, byte ptr [esi + ebp + 01h]
        inc ebp
        test al, al
        jne L1000aa20
    L1000aa29:
        push edi
        lea edi, [ebp + 010h]
        and edi, -010h
        push 012dh
        push offset rts_archive_key_source_name_1002b488
        push offset rts_archive_key_allocation_name_1002b478
        lea eax, [edi + 08h]
        push 01h
        push eax
        mov byte ptr [esp + 030h], 00h
        call rts_profile_allocate_1000ab10
        add esp, 014h
        test eax, eax
        je L1000aa66
        lea ecx, [esp + 01ch]
        push ecx
        push edi
        mov ecx, eax
        call RtsArchiveKeyOpaque::fill_buffer_1000aec0
        push eax
        jmp L1000aa68
    L1000aa66:
        push 00h
    L1000aa68:
        lea ecx, [esp + 014h]
        call RtsArchiveKeyOpaque::retain_buffer_1000aea0
        mov eax, dword ptr [esp + 010h]
        test eax, eax
        je L1000aa90
        test ebp, ebp
        lea edi, [eax + 08h]
        je L1000aa90
        mov ecx, ebp
        mov edx, ecx
        shr ecx, 02h
        rep movsd
        mov ecx, edx
        and ecx, 03h
        rep movsb
    L1000aa90:
        lea eax, [esp + 010h]
        lea ecx, [esp + 014h]
        push eax
        call RtsArchiveKeyOpaque::copy_reference_1000ac30
        lea ecx, [esp + 010h]
        call RtsArchiveKeyOpaque::clear_reference_1000ac80
        mov eax, dword ptr [esp + 014h]
        pop edi
        test eax, eax
        je L1000aab9
        mov ecx, dword ptr [eax]
        inc ecx
        mov dword ptr [eax], ecx
        mov eax, dword ptr [esp + 010h]
    L1000aab9:
        mov ecx, dword ptr [ebx + 04h]
        test ecx, ecx
        je L1000aad4
        mov eax, dword ptr [ecx]
        dec eax
        mov dword ptr [ecx], eax
        jne L1000aad0
        push ecx
        call rts_memory_free_1000c5b0
        add esp, 04h
    L1000aad0:
        mov eax, dword ptr [esp + 010h]
    L1000aad4:
        test eax, eax
        mov dword ptr [ebx + 04h], eax
        je L1000aaef
        mov edx, dword ptr [eax]
        dec edx
        mov dword ptr [eax], edx
        mov ecx, dword ptr [eax]
        test ecx, ecx
        jne L1000aaef
        push eax
        call rts_memory_free_1000c5b0
        add esp, 04h
    L1000aaef:
        mov eax, dword ptr [ebx + 04h]
        test eax, eax
        mov eax, ebx
        je L1000ab05
        mov dword ptr [ebx], ebp
        pop esi
        pop ebp
        pop ebx
        add esp, 08h
        ret 04h
    L1000ab03:
        mov eax, ebx
    L1000ab05:
        pop esi
        pop ebp
        pop ebx
        add esp, 08h
        ret 04h
    }
}

// rts.dll 1000AD30, 186 bytes. The actual capacity argument becomes the shared-buffer reference word.
__declspec(naked) void** __cdecl rts_archive_allocate_text_1000ad30(void**, const void*, std::uint32_t, std::uint32_t) {
    __asm {
        push ecx
        push esi
        mov esi, dword ptr [esp + 010h]
        test esi, esi
        je L1000addd
        push edi
        mov edi, dword ptr [esp + 01ch]
        lea ecx, [esp + 08h]
        mov byte ptr [esp + 014h], 00h
        lea eax, [edi + 08h]
        push eax
        push ecx
        call rts_memory_allocate_1000c530
        add esp, 08h
        test eax, eax
        je L1000ad7c
        mov ecx, dword ptr [esp + 08h]
        test ecx, ecx
        je L1000ad7c
        lea edx, [esp + 014h]
        push edx
        push edi
        call RtsArchiveKeyOpaque::fill_buffer_1000aec0
        test eax, eax
        mov dword ptr [esp + 01ch], eax
        je L1000adac
        inc dword ptr [eax]
        jmp L1000ad87
    L1000ad7c:
        push 00h
        lea ecx, [esp + 020h]
        call RtsArchiveKeyOpaque::retain_buffer_1000aea0
    L1000ad87:
        mov eax, dword ptr [esp + 01ch]
        test eax, eax
        je L1000adac
        mov ecx, dword ptr [esp + 018h]
        lea edi, [eax + 08h]
        test ecx, ecx
        je L1000adac
        mov eax, ecx
        shr ecx, 02h
        rep movsd
        mov ecx, eax
        and ecx, 03h
        rep movsb
        mov eax, dword ptr [esp + 01ch]
    L1000adac:
        mov esi, dword ptr [esp + 010h]
        pop edi
        test eax, eax
        mov dword ptr [esi], eax
        je L1000add8
        mov ecx, dword ptr [eax]
        inc ecx
        mov dword ptr [eax], ecx
        mov eax, dword ptr [esp + 018h]
        test eax, eax
        je L1000add8
        mov edx, dword ptr [eax]
        dec edx
        mov dword ptr [eax], edx
        mov ecx, dword ptr [eax]
        test ecx, ecx
        jne L1000add8
        push eax
        call rts_memory_free_1000c5b0
        add esp, 04h
    L1000add8:
        mov eax, esi
        pop esi
        pop ecx
        ret
    L1000addd:
        mov eax, dword ptr [esp + 0ch]
        pop esi
        mov dword ptr [eax], 00h
        pop ecx
        ret
    }
}

}
