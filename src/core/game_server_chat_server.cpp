#include <cstdint>

namespace nr2003::server {

std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
std::int32_t __cdecl scan_006c45d9(const char *, const char *, ...);
extern char car_number_format_00722544[4];
extern char car_number_format_0072253c[7];
extern char car_number_format_00722534[6];
extern char car_number_format_0072252c[5];

char server_chat_scan_pattern_00751378[22] = "%%02x(#%%[^)]) %%[^\x01]";

// Server 005B5B40..005B5C99. The variadic scan replaces the public fifth
// stack word with the decoded flags. Retain both native stack scratch areas.
__declspec(naked) std::uint32_t __cdecl decode_server_chat_005b5b40(
    void *, void *, char *, std::int32_t, const char *) {
    __asm {
        sub esp, 50h
        or ecx, -1
        xor eax, eax
        push ebx
        mov ebx, dword ptr [esp + 68h]
        push esi
        push edi
        mov edi, ebx
        repne scasb
        mov edi, dword ptr [esp + 6ch]
        not ecx
        dec ecx
        cmp ecx, edi
        jge scan_failed
        lea eax, [esp + 3ch]
        push offset server_chat_scan_pattern_00751378
        push eax
        call format_006c4a91
        mov esi, dword ptr [esp + 70h]
        lea ecx, [esp + 24h]
        push esi
        // The two formatter words and the pushed output word are still live.
        lea edx, [esp + 7ch]
        push ecx
        lea eax, [esp + 4ch]
        push edx
        push eax
        push ebx
        call scan_006c45d9
        add esp, 1ch
        cmp eax, 3
        jne scan_failed
        mov al, byte ptr [esp + 1ch]
        mov byte ptr [esi + edi - 1], 0
        test al, al
        mov dword ptr [esp + 0ch], offset car_number_format_00722544
        mov dword ptr [esp + 10h], offset car_number_format_0072253c
        mov dword ptr [esp + 14h], offset car_number_format_00722534
        mov dword ptr [esp + 18h], offset car_number_format_0072252c
        lea esi, [esp + 1ch]
        je begin_number
    find_first_digit:
        cmp al, 30h
        jl advance_to_digit
        cmp al, 39h
        jle begin_number
    advance_to_digit:
        mov al, byte ptr [esi + 1]
        inc esi
        test al, al
        jne find_first_digit
    begin_number:
        mov al, byte ptr [esi]
        xor edx, edx
        xor ecx, ecx
        test al, al
        je invalid_number
    read_digit:
        cmp al, 30h
        jl check_number_end
        cmp al, 39h
        jg check_number_end
        movsx eax, al
        lea ecx, [ecx + 4*ecx]
        inc esi
        inc edx
        lea ecx, [eax + 2*ecx - 30h]
        mov al, byte ptr [esi]
        test al, al
        jne read_digit
        jmp check_digit_count
    check_number_end:
        cmp byte ptr [esi], 0
        jne invalid_number
    check_digit_count:
        cmp edx, 1
        jl invalid_number
        cmp edx, 3
        jg invalid_number
        cmp edx, 1
        je use_default_format
        cmp ecx, 9
        jle check_three_digits
        cmp edx, 2
        je use_default_format
    check_three_digits:
        cmp ecx, 63h
        jle format_number
        cmp edx, 3
        jne format_number
    use_default_format:
        xor edx, edx
    format_number:
        lea eax, [edx + 4*edx]
        push ecx
        lea eax, [eax + 4*eax]
        lea eax, [eax + 4*eax]
        lea esi, [ecx + 8*eax]
        mov eax, dword ptr [esp + 64h]
        mov ecx, dword ptr [esp + 4*edx + 10h]
        push ecx
        mov dword ptr [eax + 4], esi
        push eax
        mov dword ptr [eax], 0
        call format_006c4a91
        mov edx, dword ptr [esp + 70h]
        mov eax, dword ptr [esp + 7ch]
        add esp, 0ch
        mov dword ptr [edx], eax
        mov eax, 1
        pop edi
        pop esi
        pop ebx
        add esp, 50h
        ret
    invalid_number:
        mov eax, dword ptr [esp + 60h]
        mov edx, dword ptr [esp + 64h]
        pop edi
        pop esi
        mov dword ptr [eax + 4], -1
        mov dword ptr [eax], 0
        mov eax, dword ptr [esp + 68h]
        pop ebx
        mov dword ptr [edx], eax
        mov eax, 1
        add esp, 50h
        ret
    scan_failed:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        add esp, 50h
        ret
    }
}

} // namespace nr2003::server
