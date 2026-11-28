#include "lap_time_class_crt.h"

#include "../core/locale_native.h"
#include <malloc.h>

namespace nr2003::menus {
// Main 006D3990, 132 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_compare_environment_names_006d3990(std::uint32_t, std::uint32_t) {
    __asm {
        mov edx, dword ptr [esp + 04h]
        mov ecx, dword ptr [esp + 08h]
        test edx, 03h
        jne lap_crt_label_006d39dc
    lap_crt_label_006d39a0:
        mov eax, dword ptr [edx]
        cmp al, byte ptr [ecx]
        jne lap_crt_label_006d39d4
        or al, al
        je lap_crt_label_006d39d0
        cmp ah, byte ptr [ecx + 01h]
        jne lap_crt_label_006d39d4
        or ah, ah
        je lap_crt_label_006d39d0
        shr eax, 010h
        cmp al, byte ptr [ecx + 02h]
        jne lap_crt_label_006d39d4
        or al, al
        je lap_crt_label_006d39d0
        cmp ah, byte ptr [ecx + 03h]
        jne lap_crt_label_006d39d4
        add ecx, 04h
        add edx, 04h
        or ah, ah
        jne lap_crt_label_006d39a0
        mov edi, edi
    lap_crt_label_006d39d0:
        xor eax, eax
        _emit 0xc3
        nop
    lap_crt_label_006d39d4:
        sbb eax, eax
        shl eax, 1
        inc eax
        _emit 0xc3
        mov edi, edi
    lap_crt_label_006d39dc:
        test edx, 01h
        je lap_crt_label_006d39f8
        mov al, byte ptr [edx]
        inc edx
        cmp al, byte ptr [ecx]
        jne lap_crt_label_006d39d4
        inc ecx
        or al, al
        je lap_crt_label_006d39d0
        test edx, 02h
        je lap_crt_label_006d39a0
    lap_crt_label_006d39f8:
        mov ax, word ptr [edx]
        add edx, 02h
        cmp al, byte ptr [ecx]
        jne lap_crt_label_006d39d4
        or al, al
        je lap_crt_label_006d39d0
        cmp ah, byte ptr [ecx + 01h]
        jne lap_crt_label_006d39d4
        or ah, ah
        je lap_crt_label_006d39d0
        add ecx, 02h
        jmp lap_crt_label_006d39a0
    }
}
// Main 006D72FA, 125 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_find_environment_value_006d72fa(std::uint32_t) {
    __asm {
        cmp dword ptr [lap_crt_data_00fafca4], 00h
        push ebx
        push esi
        mov esi, dword ptr [lap_crt_data_00f9f21c]
        push edi
        je lap_crt_label_006d7371
        test esi, esi
        jne lap_crt_label_006d732b
        cmp dword ptr [lap_crt_data_00f9f224], esi
        je lap_crt_label_006d7371
        call lap_crt_initialize_environment_006d8ec6
        test eax, eax
        jne lap_crt_label_006d7371
        mov esi, dword ptr [lap_crt_data_00f9f21c]
        test esi, esi
        je lap_crt_label_006d7371
    lap_crt_label_006d732b:
        mov ebx, dword ptr [esp + 010h]
        test ebx, ebx
        je lap_crt_label_006d7371
        push ebx
        call lap_crt_provider_006cbb00
        pop ecx
        mov edi, eax
    lap_crt_label_006d733c:
        mov eax, dword ptr [esi]
        test eax, eax
        je lap_crt_label_006d7371
        push eax
        call lap_crt_provider_006cbb00
        cmp eax, edi
        pop ecx
        jbe lap_crt_label_006d7364
        mov eax, dword ptr [esi]
        cmp byte ptr [eax + edi], 03dh
        jne lap_crt_label_006d7364
        push edi
        push ebx
        push eax
        call lap_crt_compare_multibyte_prefix_006d8e87
        add esp, 0ch
        test eax, eax
        je lap_crt_label_006d7369
    lap_crt_label_006d7364:
        add esi, 04h
        jmp lap_crt_label_006d733c
    lap_crt_label_006d7369:
        mov eax, dword ptr [esi]
        lea eax, [eax + edi + 01h]
        jmp lap_crt_label_006d7373
    lap_crt_label_006d7371:
        xor eax, eax
    lap_crt_label_006d7373:
        pop edi
        pop esi
        pop ebx
        _emit 0xc3
    }
}
// Main 006D8E87, 63 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_compare_multibyte_prefix_006d8e87(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        cmp dword ptr [ebp + 010h], 00h
        jne lap_crt_label_006d8e94
        xor eax, eax
        pop ebp
        _emit 0xc3
    lap_crt_label_006d8e94:
        push dword ptr [lap_crt_data_00fae910]
        push dword ptr [ebp + 010h]
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        push dword ptr [ebp + 08h]
        push 01h
        push dword ptr [lap_crt_data_00faeb44]
        call lap_crt_compare_locale_strings_006d96a6
        add esp, 01ch
        test eax, eax
        jne lap_crt_label_006d8ec1
        mov eax, 07fffffffh
        pop ebp
        _emit 0xc3
    lap_crt_label_006d8ec1:
        add eax, -02h
        pop ebp
        _emit 0xc3
    }
}
namespace {
std::uint32_t compare_string_api_00f9f598;

bool is_lead_byte(const CPINFO& info, unsigned char byte) {
    if (info.MaxCharSize < 2) return false;
    for (auto* pair = info.LeadByte; pair[0] && pair[1]; pair += 2) {
        if (byte >= pair[0] && byte <= pair[1]) return true;
    }
    return false;
}
}

// Main 006D96A6. Only the two stack allocations have exception handlers.
std::uint32_t __cdecl lap_crt_compare_locale_strings_006d96a6(
    std::uint32_t locale, std::uint32_t flags, std::uint32_t left,
    std::uint32_t left_length, std::uint32_t right, std::uint32_t right_length,
    std::uint32_t codepage) {
    using namespace core;
    if (compare_string_api_00f9f598 == 0) {
        if (CompareStringW(0, 0, locale_empty_wide_006fffd4, 1, locale_empty_wide_006fffd4, 1)) {
            compare_string_api_00f9f598 = 1;
        } else if (CompareStringA(0, 0, locale_empty_006fffd0, 1, locale_empty_006fffd0, 1)) {
            compare_string_api_00f9f598 = 2;
        } else {
            return 0;
        }
    }
    auto left_count = static_cast<int>(left_length);
    auto right_count = static_cast<int>(right_length);
    if (left_count > 0) left_count = static_cast<int>(lap_crt_bounded_bytes_length_006d9923(left, left_length));
    if (right_count > 0) right_count = static_cast<int>(lap_crt_bounded_bytes_length_006d9923(right, right_length));
    const auto* left_bytes = reinterpret_cast<const char*>(left);
    const auto* right_bytes = reinterpret_cast<const char*>(right);
    if (compare_string_api_00f9f598 == 2) {
        return CompareStringA(locale, flags, left_bytes, left_count, right_bytes, right_count);
    }
    if (compare_string_api_00f9f598 != 1) return 0;
    if (codepage == 0) codepage = locale_codepage_00f9f3b8;
    if (left_count == 0 || right_count == 0) {
        if (left_count == right_count) return CSTR_EQUAL;
        if (right_count > 1) return CSTR_LESS_THAN;
        if (left_count > 1) return CSTR_GREATER_THAN;
        CPINFO info;
        if (!GetCPInfo(codepage, &info)) return 0;
        if (left_count > 0) {
            return is_lead_byte(info, static_cast<unsigned char>(*left_bytes)) ? CSTR_EQUAL : CSTR_GREATER_THAN;
        }
        if (right_count > 0) {
            return is_lead_byte(info, static_cast<unsigned char>(*right_bytes)) ? CSTR_EQUAL : CSTR_LESS_THAN;
        }
    }

    const int left_size = MultiByteToWideChar(codepage, 9, left_bytes, left_count, nullptr, 0);
    if (left_size == 0) return 0;
    wchar_t* left_wide;
    __try {
        left_wide = static_cast<wchar_t*>(_alloca((left_size * sizeof(wchar_t) + 3u) & ~3u));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
    if (!MultiByteToWideChar(codepage, 1, left_bytes, left_count, left_wide, left_size)) return 0;

    const int right_size = MultiByteToWideChar(codepage, 9, right_bytes, right_count, nullptr, 0);
    if (right_size == 0) return 0;
    wchar_t* right_wide;
    __try {
        right_wide = static_cast<wchar_t*>(_alloca((right_size * sizeof(wchar_t) + 3u) & ~3u));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
    if (!MultiByteToWideChar(codepage, 1, right_bytes, right_count, right_wide, right_size)) return 0;
    return CompareStringW(locale, flags, left_wide, left_size, right_wide, right_size);
}

// Main 006D9923. The final byte is read even when the count is zero.
std::uint32_t __cdecl lap_crt_bounded_bytes_length_006d9923(std::uint32_t address, std::uint32_t count) {
    const auto* const start = reinterpret_cast<const volatile char*>(address);
    const auto* cursor = start;
    for (auto remaining = count; remaining && *cursor; --remaining) ++cursor;
    return *cursor ? count : static_cast<std::uint32_t>(cursor - start);
}
// Main 006D8EC6, 110 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_initialize_environment_006d8ec6() {
    __asm {
        push ecx
        push ebx
        push ebp
        push esi
        mov esi, dword ptr [lap_crt_data_00f9f224]
        push edi
        xor edi, edi
        mov eax, dword ptr [esi]
        cmp eax, edi
        je lap_crt_label_006d8f27
        mov ebx, dword ptr [lap_crt_data_006e91dc]
    lap_crt_label_006d8edf:
        push edi
        push edi
        push edi
        push edi
        push -01h
        push eax
        push edi
        push 01h
        call ebx
        mov ebp, eax
        cmp ebp, edi
        je lap_crt_label_006d8f2f
        push ebp
        call lap_crt_provider_006c683a
        cmp eax, edi
        pop ecx
        mov dword ptr [esp + 010h], eax
        je lap_crt_label_006d8f2f
        push edi
        push edi
        push ebp
        push eax
        push -01h
        push dword ptr [esi]
        push edi
        push 01h
        call ebx
        test eax, eax
        je lap_crt_label_006d8f2f
        push edi
        push dword ptr [esp + 014h]
        call lap_crt_set_environment_entry_006d994e
        mov eax, dword ptr [esi + 04h]
        add esi, 04h
        pop ecx
        cmp eax, edi
        pop ecx
        jne lap_crt_label_006d8edf
    lap_crt_label_006d8f27:
        xor eax, eax
    lap_crt_label_006d8f29:
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        _emit 0xc3
    lap_crt_label_006d8f2f:
        or eax, -01h
        jmp lap_crt_label_006d8f29
    }
}
// Main 006D994E, 391 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_set_environment_entry_006d994e(std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ecx
        push ebx
        push esi
        push edi
        xor edi, edi
        cmp dword ptr [ebp + 08h], edi
        je lap_crt_label_006d99b2
        push 03dh
        push dword ptr [ebp + 08h]
        call lap_crt_find_multibyte_character_006d9c4e
        mov esi, eax
        pop ecx
        cmp esi, edi
        pop ecx
        mov dword ptr [ebp - 08h], esi
        je lap_crt_label_006d99b2
        cmp dword ptr [ebp + 08h], esi
        je lap_crt_label_006d99b2
        mov eax, dword ptr [lap_crt_data_00f9f21c]
        xor ebx, ebx
        cmp byte ptr [esi + 01h], bl
        sete bl
        cmp eax, dword ptr [lap_crt_data_00f9f220]
        jne lap_crt_label_006d9998
        push eax
        call lap_crt_copy_environment_006d9b2d
        pop ecx
        mov dword ptr [lap_crt_data_00f9f21c], eax
    lap_crt_label_006d9998:
        cmp eax, edi
        jne lap_crt_label_006d99f0
        cmp dword ptr [ebp + 0ch], edi
        je lap_crt_label_006d99ba
        cmp dword ptr [lap_crt_data_00f9f224], edi
        je lap_crt_label_006d99ba
        call lap_crt_initialize_environment_006d8ec6
        test eax, eax
        je lap_crt_label_006d99f0
    lap_crt_label_006d99b2:
        or eax, -01h
    lap_crt_label_006d99b5:
        pop edi
        pop esi
        pop ebx
        leave
        _emit 0xc3
    lap_crt_label_006d99ba:
        cmp ebx, edi
        jne lap_crt_label_006d9ace
        push 04h
        call lap_crt_provider_006c683a
        cmp eax, edi
        pop ecx
        mov dword ptr [lap_crt_data_00f9f21c], eax
        je lap_crt_label_006d99b2
        mov dword ptr [eax], edi
        cmp dword ptr [lap_crt_data_00f9f224], edi
        jne lap_crt_label_006d99f0
        push 04h
        call lap_crt_provider_006c683a
        cmp eax, edi
        pop ecx
        mov dword ptr [lap_crt_data_00f9f224], eax
        je lap_crt_label_006d99b2
        mov dword ptr [eax], edi
    lap_crt_label_006d99f0:
        sub esi, dword ptr [ebp + 08h]
        mov edi, dword ptr [lap_crt_data_00f9f21c]
        mov dword ptr [ebp - 04h], edi
        push esi
        push dword ptr [ebp + 08h]
        call lap_crt_find_environment_entry_006d9ad5
        mov esi, eax
        pop ecx
        test esi, esi
        pop ecx
        jl lap_crt_label_006d9a50
        cmp dword ptr [edi], 00h
        je lap_crt_label_006d9a50
        test ebx, ebx
        je lap_crt_label_006d9a48
        push dword ptr [edi + 4*esi]
        lea edi, [edi + 4*esi]
        call lap_crt_provider_006c6751
        pop ecx
    lap_crt_label_006d9a22:
        cmp dword ptr [edi], 00h
        je lap_crt_label_006d9a32
        mov eax, dword ptr [edi + 04h]
        inc esi
        mov dword ptr [edi], eax
        add edi, 04h
        jmp lap_crt_label_006d9a22
    lap_crt_label_006d9a32:
        mov eax, esi
        shl eax, 02h
        push eax
        push dword ptr [ebp - 04h]
        call lap_crt_provider_006cc08f
        pop ecx
        test eax, eax
        pop ecx
        je lap_crt_label_006d9a82
        jmp lap_crt_label_006d9a7d
    lap_crt_label_006d9a48:
        mov eax, dword ptr [ebp + 08h]
        mov dword ptr [edi + 4*esi], eax
        jmp lap_crt_label_006d9a82
    lap_crt_label_006d9a50:
        test ebx, ebx
        jne lap_crt_label_006d9ace
        test esi, esi
        jge lap_crt_label_006d9a5a
        neg esi
    lap_crt_label_006d9a5a:
        lea eax, [4*esi + 08h]
        push eax
        push edi
        call lap_crt_provider_006cc08f
        pop ecx
        test eax, eax
        pop ecx
        je lap_crt_label_006d99b2
        mov ecx, dword ptr [ebp + 08h]
        mov dword ptr [eax + 4*esi], ecx
        and dword ptr [eax + 4*esi + 04h], 00h
    lap_crt_label_006d9a7d:
        mov dword ptr [lap_crt_data_00f9f21c], eax
    lap_crt_label_006d9a82:
        cmp dword ptr [ebp + 0ch], 00h
        je lap_crt_label_006d9ace
        push dword ptr [ebp + 08h]
        call lap_crt_provider_006cbb00
        inc eax
        inc eax
        push eax
        call lap_crt_provider_006c683a
        mov esi, eax
        pop ecx
        test esi, esi
        pop ecx
        je lap_crt_label_006d9ace
        push dword ptr [ebp + 08h]
        push esi
        call lap_crt_provider_006d3a20
        mov eax, esi
        pop ecx
        sub eax, dword ptr [ebp + 08h]
        pop ecx
        add eax, dword ptr [ebp - 08h]
        and byte ptr [eax], 00h
        inc eax
        neg ebx
        sbb ebx, ebx
        not ebx
        and ebx, eax
        push ebx
        push esi
        call dword ptr [lap_crt_data_006e919c]
        push esi
        call lap_crt_provider_006c6751
        pop ecx
    lap_crt_label_006d9ace:
        xor eax, eax
        jmp lap_crt_label_006d99b5
    }
}
// Main 006D9AD5, 88 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_find_environment_entry_006d9ad5(std::uint32_t, std::uint32_t) {
    __asm {
        push esi
        mov esi, dword ptr [lap_crt_data_00f9f21c]
        push edi
        mov eax, dword ptr [esi]
        test eax, eax
        je lap_crt_label_006d9b10
        mov edi, dword ptr [esp + 010h]
    lap_crt_label_006d9ae7:
        push edi
        push eax
        push dword ptr [esp + 014h]
        call lap_crt_compare_multibyte_prefix_006d8e87
        add esp, 0ch
        test eax, eax
        jne lap_crt_label_006d9b06
        mov eax, dword ptr [esi]
        mov al, byte ptr [eax + edi]
        cmp al, 03dh
        je lap_crt_label_006d9b20
        test al, al
        je lap_crt_label_006d9b20
    lap_crt_label_006d9b06:
        mov eax, dword ptr [esi + 04h]
        add esi, 04h
        test eax, eax
        jne lap_crt_label_006d9ae7
    lap_crt_label_006d9b10:
        mov eax, esi
        sub eax, dword ptr [lap_crt_data_00f9f21c]
        sar eax, 02h
        neg eax
    lap_crt_label_006d9b1d:
        pop edi
        pop esi
        _emit 0xc3
    lap_crt_label_006d9b20:
        mov eax, esi
        sub eax, dword ptr [lap_crt_data_00f9f21c]
        sar eax, 02h
        jmp lap_crt_label_006d9b1d
    }
}
// Main 006D9B2D, 103 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_copy_environment_006d9b2d(std::uint32_t) {
    __asm {
        push edi
        mov edi, dword ptr [esp + 08h]
        xor ecx, ecx
        test edi, edi
        jne lap_crt_label_006d9b3c
        xor eax, eax
        pop edi
        _emit 0xc3
    lap_crt_label_006d9b3c:
        cmp dword ptr [edi], 00h
        lea eax, [edi + 04h]
        je lap_crt_label_006d9b4e
    lap_crt_label_006d9b44:
        mov edx, dword ptr [eax]
        inc ecx
        add eax, 04h
        test edx, edx
        jne lap_crt_label_006d9b44
    lap_crt_label_006d9b4e:
        push ebx
        push ebp
        lea eax, [4*ecx + 04h]
        push esi
        push eax
        call lap_crt_provider_006c683a
        mov esi, eax
        pop ecx
        test esi, esi
        mov ebp, esi
        jne lap_crt_label_006d9b6f
        push 09h
        call lap_crt_provider_006c6708
        pop ecx
    lap_crt_label_006d9b6f:
        mov eax, dword ptr [edi]
        mov ebx, edi
    lap_crt_label_006d9b73:
        test eax, eax
        je lap_crt_label_006d9b8a
        push eax
        add ebx, 04h
        call lap_crt_copy_environment_string_006d9ce5
        mov dword ptr [esi], eax
        mov eax, dword ptr [ebx]
        pop ecx
        add esi, 04h
        jmp lap_crt_label_006d9b73
    lap_crt_label_006d9b8a:
        and dword ptr [esi], 00h
        mov eax, ebp
        pop esi
        pop ebp
        pop ebx
        pop edi
        _emit 0xc3
    }
}
// Main 006D9CE5, 43 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_copy_environment_string_006d9ce5(std::uint32_t) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 08h]
        test esi, esi
        je lap_crt_label_006d9d0c
        push esi
        call lap_crt_provider_006cbb00
        inc eax
        push eax
        call lap_crt_provider_006c683a
        pop ecx
        test eax, eax
        pop ecx
        je lap_crt_label_006d9d0c
        push esi
        push eax
        call lap_crt_provider_006d3a20
        pop ecx
        pop ecx
        pop esi
        _emit 0xc3
    lap_crt_label_006d9d0c:
        xor eax, eax
        pop esi
        _emit 0xc3
    }
}
// Main 006D9C4E, 151 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_find_multibyte_character_006d9c4e(std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        cmp dword ptr [lap_crt_data_00fae92c], 00h
        push ebx
        push esi
        jne lap_crt_label_006d9c6b
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 08h]
        call lap_crt_provider_006c6190
        pop ecx
        pop ecx
        jmp lap_crt_label_006d9ce1
    lap_crt_label_006d9c6b:
        push 019h
        call lap_crt_provider_006d0236
        mov esi, dword ptr [ebp + 08h]
        pop ecx
    lap_crt_label_006d9c76:
        movzx bx, byte ptr [esi]
        test bx, bx
        je lap_crt_label_006d9cc9
        movzx eax, bl
        test byte ptr [eax + lap_crt_data_00faea41], 04h
        je lap_crt_label_006d9ca5
        mov al, byte ptr [esi + 01h]
        inc esi
        test al, al
        je lap_crt_label_006d9cb0
        movzx ecx, bx
        movzx eax, al
        shl ecx, 08h
        or ecx, eax
        cmp dword ptr [ebp + 0ch], ecx
        je lap_crt_label_006d9cbc
        jmp lap_crt_label_006d9cad
    lap_crt_label_006d9ca5:
        movzx eax, bx
        cmp dword ptr [ebp + 0ch], eax
        je lap_crt_label_006d9cc9
    lap_crt_label_006d9cad:
        inc esi
        jmp lap_crt_label_006d9c76
    lap_crt_label_006d9cb0:
        push 019h
        call lap_crt_provider_006d0297
        pop ecx
        xor eax, eax
        jmp lap_crt_label_006d9ce1
    lap_crt_label_006d9cbc:
        push 019h
        call lap_crt_provider_006d0297
        pop ecx
        lea eax, [esi - 01h]
        jmp lap_crt_label_006d9ce1
    lap_crt_label_006d9cc9:
        push 019h
        call lap_crt_provider_006d0297
        mov eax, dword ptr [ebp + 0ch]
        pop ecx
        movzx ecx, bx
        sub eax, ecx
        neg eax
        sbb eax, eax
        not eax
        and eax, esi
    lap_crt_label_006d9ce1:
        pop esi
        pop ebx
        pop ebp
        _emit 0xc3
    }
}
}
