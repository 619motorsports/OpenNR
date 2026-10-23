#include "track_model_region_morph_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
static std::uint8_t __cdecl copy_region_body(void* source, void* target, volatile U* home, void* frame, U first_column) {
    auto* status = reinterpret_cast<volatile std::uint8_t*>(home + 1);
    for (U offset = 0x74; offset != 0x94; offset += 4) {
        const auto present = offset == 0x74 ? first_column : word(source, offset);
        if (present && *status) {
            const auto output = allocate_count_at(add(frame, -4), word(source, 0x70), 8);
            word(target, offset) = output;
            if (!output) *status = 0;
            else {
                const auto bytes = word(source, 0x70) * 8u;
                const auto input = word(source, offset);
                copy_words(output, input, bytes >> 2u);
            }
        }
    }
    const auto captured_status = *status;
    word(target, 0x94) = 0;
    const auto count = word(source, 0x94);
    if (!positive(count) || !captured_status) return captured_status;
    const auto allocation = allocate_at(home, count * 52u + 4u, add(frame, -8));
    U records = 0;
    if (allocation) {
        word(pointer(allocation)) = count;
        records = allocation + 4u;
        if (static_cast<std::int32_t>(count - 1u) >= 0) {
            auto cursor = records;
            auto remaining = count;
            do {
                for (U offset = 0; offset != 52; offset += 4) word(pointer(cursor), offset) = 0;
                cursor += 52;
            } while (--remaining);
        }
    }
    word(target, 0x98) = records;
    if (!records) return 0;
    U index = 0, offset = 0;
    if (positive(word(source, 0x94))) {
        do {
            const auto input = word(source, 0x98) + offset;
            word(frame, -4) = input;
            auto* output = pointer(word(target, 0x98) + offset);
            // This call's public source word shares the native channel output home.
            if (copy_record_body(output, words(add(frame, -4)), add(frame, -24)) != 1) return 0;
            const auto next_count = word(target, 0x94) + 1u;
            offset += 52;
            ++index;
            word(target, 0x94) = next_count;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(source, 0x94)));
    }
    return *status;
}

// Existing base/channel providers run on the original frame before lowering.
__declspec(naked) std::uint8_t __fastcall copy_region_morph_005dd0a0(void*, void*, void*, void*) {
    __asm {
        push ebx
        mov ebx, [esp+8]
        push ebp
        push esi
        mov esi, [esp+14h]
        push edi
        push esi
        push ebx
        mov ebp, ecx
        call nr2003::menus::copy_renderer_object_data_005d8cf0
        test al, al
        jz finished
        mov eax, [ebp+70h]
        lea edx, [ebx+0ch]
        mov [ebx+70h], eax
        mov ecx, [ebp+70h]
        push ecx
        push esi
        push edx
        lea ecx, [ebp+0ch]
        call nr2003::menus::copy_vertex_channels_005da2c0
        mov ecx, [ebp+74h]
        mov byte ptr [esp+18h], al
        mov edi, esp
        // Protect the nested allocator operation and pending dispatcher packet.
        sub esp, 54h
        push ecx
        push edi
        lea eax, [edi+14h]
        push eax
        push ebx
        push ebp
        call copy_region_body
        add esp, 68h
    finished:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 8
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
