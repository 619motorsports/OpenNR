#include "rts_persistent_transfer.h"
#include "rts_archive_transfer_data.h"
#include "rts_archive_hash_insert.h"
#include "rts_profile_native_error.h"

namespace nr::physics {
// RTS10002000: B=S-108; scratch B+0C..B+6B, public output B+70.
// Nested providers publish these exact words and argument-packet addresses.
extern "C" __declspec(naked) std::uint32_t __fastcall rts_archive_transfer_persistent_10002000(
    void*, void*, void**) {
    __asm {
        sub esp, 60h
        push ebx
        push esi
        mov esi, ecx
        push edi
        mov eax, dword ptr [esi + 5h]
        test eax, eax
        jne write_object
        // Read into the actual public output word; keep the original destination in EBX.
        mov ebx, dword ptr [esp + 70h]
        lea eax, [esp + 70h]
        push 4h
        push eax
        mov dword ptr [ebx], 0h
        call rts_archive_transfer_bytes_10001e20
        cmp eax, 1h
        jne failed
        mov eax, dword ptr [esp + 70h]
        test eax, eax
        je succeeded
        push eax
        mov ecx, esi
        call find_archive_pointer_10001da0
        test eax, eax
        mov dword ptr [ebx], eax
        jne retain_existing
        // The class identifier and class lookup outputs occupy the native scratch.
        lea ecx, [esp + 10h]
        push 4h
        push ecx
        mov ecx, esi
        call rts_archive_transfer_bytes_10001e20
        cmp eax, 1h
        jne failed
        mov eax, dword ptr [esi + 4023h]
        lea edi, [esi + 4023h]
        test eax, eax
        je read_empty_class_tree
        mov edx, dword ptr [esp + 10h]
        mov eax, dword ptr [edi + 0ch]
        mov dword ptr [esp + 18h], edx
        lea edx, [esp + 18h]
        mov ecx, dword ptr [eax + 14h]
        lea eax, [esp + 14h]
        mov dword ptr [esp + 1ch], ecx
        push edx
        push eax
        mov ecx, edi
        call RtsPersistentIdTree::find_100028a0
        mov eax, dword ptr [eax]
        mov dword ptr [esp + 0ch], eax
        jmp read_selected_class
    read_empty_class_tree:
        lea ecx, [esp + 0ch]
        push ecx
        mov ecx, edi
        call RtsPersistentIdTree::end_10002500
        mov eax, dword ptr [esp + 0ch]
    read_selected_class:
        lea ecx, [esi + 4027h]
        cmp eax, ecx
        je read_new_class
        mov eax, dword ptr [eax + 14h]
        push eax
        jmp instantiate
        // A new class name uses the actual string-to-pointer provider frame.
    read_new_class:
        lea edx, [esp + 14h]
        mov ecx, esi
        push edx
        call rts_archive_transfer_string_10001e60
        cmp eax, 1h
        jne failed
        mov eax, dword ptr [esp + 10h]
        mov ecx, dword ptr [esp + 14h]
        mov dword ptr [esp + 20h], eax
        lea edx, [esp + 20h]
        lea eax, [esp + 18h]
        mov dword ptr [esp + 24h], ecx
        push edx
        push eax
        mov ecx, edi
        call RtsPersistentIdTree::insert_100028f0
        mov ecx, dword ptr [esp + 14h]
        push ecx
        // Instantiate, publish the fresh identifier, then invoke the real virtual archive.
    instantiate:
        call instantiate_persistent_10001b00
        mov edi, eax
        add esp, 4h
        test edi, edi
        mov dword ptr [ebx], eax
        je failed
        mov edx, dword ptr [esp + 70h]
        push edi
        push edx
        mov ecx, esi
        call publish_archive_identifier_10001de0
        cmp eax, 1h
        jne failed
        mov eax, dword ptr [edi]
        push esi
        mov ecx, edi
        call dword ptr [eax]
        pop edi
        pop esi
        pop ebx
        add esp, 60h
        ret 4h
    retain_existing:
        inc dword ptr [eax + 4h]
    succeeded:
        pop edi
        pop esi
        mov eax, 1h
        pop ebx
        add esp, 60h
        ret 4h
        // Write null, known-reference, or first-object packets without moving the public word.
    write_object:
        mov eax, dword ptr [esp + 70h]
        test eax, eax
        je write_null
        mov ebx, dword ptr [eax]
        test ebx, ebx
        je write_null
        push ebx
        mov ecx, esi
        call find_archive_identifier_10001dc0
        test eax, eax
        mov dword ptr [esp + 70h], eax
        push 4h
        jne write_known_identifier
        mov eax, dword ptr [esi + 0bh]
        lea edx, [esp + 74h]
        push edx
        mov dword ptr [esp + 78h], eax
        lea ecx, [eax + 1h]
        mov dword ptr [esi + 0bh], ecx
        mov ecx, esi
        call rts_archive_transfer_bytes_10001e20
        cmp eax, 1h
        jne failed
        // Keep the class pointer plus two exact 32-byte name buffers in the native frame.
        mov eax, dword ptr [ebx]
        mov ecx, ebx
        call dword ptr [eax + 4h]
        push 20h
        lea ecx, [esp + 2ch]
        push eax
        push ecx
        mov dword ptr [esp + 18h], eax
        call rts_strncpy
        mov eax, dword ptr [esi + 400fh]
        lea edi, [esi + 400fh]
        add esp, 0ch
        test eax, eax
        je write_empty_class_tree
        lea edx, [esp + 28h]
        push 20h
        lea eax, [esp + 4ch]
        push edx
        push eax
        call rts_strncpy
        mov ecx, dword ptr [edi + 0ch]
        add esp, 0ch
        lea eax, [esp + 48h]
        mov edx, dword ptr [ecx + 30h]
        lea ecx, [esp + 18h]
        push eax
        push ecx
        mov ecx, edi
        mov dword ptr [esp + 70h], edx
        call RtsPersistentNameTree::find_10002510
        mov eax, dword ptr [eax]
        mov dword ptr [esp + 14h], eax
        jmp write_selected_class
    write_empty_class_tree:
        lea edx, [esp + 14h]
        mov ecx, edi
        push edx
        call RtsPersistentNameTree::end_100024f0
        mov eax, dword ptr [esp + 14h]
    write_selected_class:
        lea ecx, [esi + 4013h]
        push 4h
        cmp eax, ecx
        jne write_known_class
        // Allocate a class identifier before serializing its name and inserting the class.
        mov eax, dword ptr [esi + 0bh]
        lea edx, [esp + 14h]
        push edx
        mov dword ptr [esp + 18h], eax
        lea ecx, [eax + 1h]
        mov dword ptr [esi + 0bh], ecx
        mov ecx, esi
        call rts_archive_transfer_bytes_10001e20
        cmp eax, 1h
        jne failed
        lea eax, [esp + 0ch]
        mov ecx, esi
        push eax
        call rts_archive_transfer_string_10001e60
        cmp eax, 1h
        jne failed
        lea ecx, [esp + 28h]
        push 20h
        lea edx, [esp + 4ch]
        push ecx
        push edx
        call rts_strncpy
        mov eax, dword ptr [esp + 1ch]
        add esp, 0ch
        lea ecx, [esp + 48h]
        lea edx, [esp + 18h]
        push ecx
        push edx
        mov ecx, edi
        mov dword ptr [esp + 70h], eax
        call RtsPersistentNameTree::insert_10002580
        jmp publish_written_object
    write_known_class:
        mov eax, dword ptr [eax + 30h]
        lea ecx, [esp + 14h]
        push ecx
        mov ecx, esi
        mov dword ptr [esp + 18h], eax
        call rts_archive_transfer_bytes_10001e20
        cmp eax, 1h
        jne failed
        // Publication rereads the actual public identifier after all callbacks.
    publish_written_object:
        mov edx, dword ptr [esp + 70h]
        push ebx
        push edx
        mov ecx, esi
        call publish_archive_pointer_10001e00
        cmp eax, 1h
        jne failed
        mov eax, dword ptr [ebx]
        push esi
        mov ecx, ebx
        call dword ptr [eax]
        pop edi
        pop esi
        pop ebx
        add esp, 60h
        ret 4h
    write_known_identifier:
        lea ecx, [esp + 74h]
        push ecx
        jmp write_identifier_packet
    write_null:
        lea edx, [esp + 70h]
        push 4h
        mov dword ptr [esp + 74h], 0h
        push edx
    write_identifier_packet:
        mov ecx, esi
        call rts_archive_transfer_bytes_10001e20
        cmp eax, 1h
        je succeeded
    failed:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        add esp, 60h
        ret 4h
    }
}
}
