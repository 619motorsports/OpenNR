#include "track_model_spanning.h"
#include "track_model_morph_vertices.h"
#include "track_model_morph_copy_internal.h"
#include "rts_memory_allocate_internal.h"
#include "rts_persistent_fields.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;
static U low(U raw, U byte) { return (raw & 0xffffff00u) | (byte & 0xffu); }
static bool positive(U value) { return static_cast<std::int32_t>(value) > 0; }

static U row_allocation(void* frame, U bytes) {
    auto* packet = static_cast<volatile U*>(add(frame, -20));
    packet[4] = 0x4d;
    packet[3] = address(morph_array_file_00755008);
    packet[2] = address(morph_row_dimension_00754ffc);
    packet[1] = 0x10000;
    packet[0] = bytes;
    return lower_morph_array_home(packet);
}

// Each family retains its own native count captures and packet-store epochs.
static U __cdecl copy_spanning_columns(void* original, void* target, void* frame, U raw) {
    auto& succeeded = *static_cast<volatile std::uint8_t*>(add(frame, 0xf));
    for (U offset = 0x7c; offset != 0x8c; offset += 4) {
        const U source_slot = offset == 0x80 ? 0x20u : 0x24u;
        const auto column = word(original, offset);
        word(frame, source_slot) = column;
        if (!column || !static_cast<std::uint8_t>(raw)) continue;
        const U vertices_slot = offset == 0x7c ? 0x10u : 0x14u;
        if (offset == 0x7c) {
            raw = word(original, 0x70);
            word(frame, 0x10) = raw;
            raw = word(original, 0x74);
            word(frame, 0x1c) = raw;
            succeeded = 1;
            word(frame, -4) = raw * 4u;
            word(frame, -8) = address(add(frame, 0x20));
            const auto status = rts_memory_allocate_from_home(static_cast<volatile U*>(add(frame, -8)));
            const auto output = word(frame, 0x20);
            raw = status ? output : 0;
        } else if (offset == 0x80) {
            raw = word(original, 0x74);
            const auto vertices = word(original, 0x70);
            word(frame, 0x1c) = raw;
            word(frame, 0x14) = vertices;
            word(frame, -4) = raw * 4u;
            word(frame, -8) = address(add(frame, 0x24));
            succeeded = 1;
            const auto status = rts_memory_allocate_from_home(static_cast<volatile U*>(add(frame, -8)));
            const auto output = word(frame, 0x24);
            raw = status ? output : 0;
        } else {
            const auto rows = word(original, 0x74);
            const auto vertices = word(original, 0x70);
            auto* packet = static_cast<volatile U*>(add(frame, -20));
            packet[4] = 0x48;
            packet[3] = address(morph_array_file_00755008);
            packet[2] = address(morph_array_dimension_00754ff0);
            packet[1] = 0x10000;
            packet[0] = rows * 4u;
            word(frame, 0x14) = vertices;
            word(frame, 0x1c) = rows;
            succeeded = 1;
            raw = lower_morph_array_home(packet);
        }
        word(target, offset) = raw;
        if (!raw) succeeded = 0;
        else {
            raw = word(frame, 0x1c);
            U row = 0;
            if (offset == 0x7c) word(frame, 0x14) = 0;
            if (positive(raw)) {
                do {
                    raw = row_allocation(frame, word(frame, vertices_slot) * 8u);
                    word(pointer(word(target, offset)), row * 4u) = raw;
                    const auto output_column = word(target, offset);
                    if (offset == 0x80) raw = output_column;
                    if (!word(pointer(output_column), row * 4u)) { succeeded = 0; break; }
                    const auto vertices = word(frame, vertices_slot);
                    U vertex = 0;
                    raw = 0;
                    if (positive(vertices)) {
                        do {
                            auto* source_row = pointer(word(pointer(word(frame, source_slot)), row * 4u));
                            auto* target_row = pointer(word(pointer(word(target, offset)), row * 4u));
                            ++vertex;
                            word(target_row, vertex * 8u - 8u) = word(source_row, vertex * 8u - 8u);
                            const auto upper = word(source_row, vertex * 8u - 4u);
                            if (offset == 0x7c) row = word(frame, 0x14);
                            word(target_row, vertex * 8u - 4u) = upper;
                            raw = vertex;
                        } while (static_cast<std::int32_t>(vertex) < static_cast<std::int32_t>(word(frame, vertices_slot)));
                        if (offset != 0x7c) original = pointer(word(frame, 0x18));
                    }
                    raw = word(frame, 0x1c);
                    ++row;
                    if (offset == 0x7c) word(frame, 0x14) = row;
                } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(raw));
            }
        }
        raw = low(raw, succeeded);
        succeeded = static_cast<std::uint8_t>(raw);
    }
    for (U offset = 0x8c; offset != 0x9c; offset += 4) {
        const auto column = word(original, offset);
        if (column && static_cast<std::uint8_t>(raw)) {
            const auto vertices = word(original, 0x70);
            const auto rows = word(original, 0x74);
            auto* packet = static_cast<volatile U*>(add(frame, -16));
            packet[3] = vertices;
            packet[2] = rows;
            packet[1] = column;
            packet[0] = address(add(target, offset));
            auto* scratch = static_cast<volatile U*>(add(frame, -28));
            scratch[0] = offset == 0x98 ? column : packet[0];
            raw = lower_morph_rows_home(packet, scratch);
            if (offset != 0x98) succeeded = static_cast<std::uint8_t>(raw);
        }
    }
    return raw;
}

// Base and child calls use the original aligned frame and public context word.
__declspec(naked) U __fastcall copy_spanning_005ddbe0(void*, void*, void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -8
        sub esp, 1ch
        mov eax, [ebp+0ch]
        push ebx
        push esi
        mov esi, [ebp+8]
        push edi
        mov ebx, ecx
        push eax
        push esi
        mov [esp+20h], ebx
        call nr2003::menus::copy_renderer_object_data_005d8cf0
        test al, al
        mov [esp+0fh], al
        jz finished
        mov ecx, [ebx+70h]
        mov [esi+70h], ecx
        mov edx, [ebx+74h]
        mov [esi+74h], edx
        mov ecx, [ebx+78h]
        test ecx, ecx
        jz columns
        mov eax, [ebx+74h]
        shl eax, 2
        push eax
        lea eax, [esp+20h]
        push eax
        call _memAlloc
        mov edx, [esp+24h]
        add esp, 8
        neg eax
        sbb eax, eax
        and eax, edx
        test eax, eax
        mov [esi+78h], eax
        jz failed
        mov eax, [ebx+74h]
        xor edi, edi
        test eax, eax
        jbe child_done
    child:
        mov ecx, [ebx+78h]
        mov eax, [ebp+0ch]
        push eax
        mov ecx, [ecx+edi*4]
        mov edx, [ecx]
        call dword ptr [edx+14h]
        mov ecx, [esi+78h]
        mov [ecx+edi*4], eax
        mov edx, [esi+78h]
        cmp dword ptr [edx+edi*4], 0
        jz failed
        mov eax, [ebx+74h]
        inc edi
        cmp edi, eax
        jb child
        jmp child_done
    failed:
        mov byte ptr [esp+0fh], 0
    child_done:
        mov al, [esp+0fh]
    columns:
        mov edi, esp
        // The deepest exposed word is B-92, through the late row allocator.
        sub esp, 5ch
        push eax
        push edi
        push esi
        push ebx
        call copy_spanning_columns
        add esp, 6ch
    finished:
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 8
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
