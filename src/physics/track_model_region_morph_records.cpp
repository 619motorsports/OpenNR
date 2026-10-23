#include "track_model_region_morph_internal.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
namespace {
U string_bytes(U source) {
    U remaining = 0xffffffffu;
    while (remaining) {
        --remaining;
        if (!*reinterpret_cast<volatile std::uint8_t*>(source++)) break;
    }
    return ~remaining;
}
void copy_string(U target, U source) {
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<volatile std::uint8_t*>(source++);
        *reinterpret_cast<volatile std::uint8_t*>(target++) = byte;
    } while (byte);
}
}

// Native record: string, two tags, count, indices, and eight double arrays.
void __fastcall dispose_region_morph_record_005e3f10(void* record) {
    auto* original = record;
    auto* data = pointer(word(original));
    if (data) ::_memFree(data);
    for (U offset = 0x14; offset != 0x34; offset += 4) {
        data = pointer(word(original, offset));
        if (data) ::_memFree(data);
    }
    data = pointer(word(original, 0x10));
    if (data) ::_memFree(data);
    for (U offset = 0x10; offset != 0x34; offset += 4) word(original, offset) = 0;
    word(original, 0xc) = 0;
}

namespace region_morph_detail {
U __cdecl copy_record_body(void* target, volatile U* home, void* frame) {
    auto* source = pointer(home[0]);
    const auto name = word(source);
    if (name) {
        const auto output = allocate_at(home, string_bytes(name), add(frame, -8));
        word(target) = output;
        if (!output) return 0;
        copy_string(output, word(source));
    }
    word(target, 4) = word(source, 4);
    word(target, 8) = word(source, 8);
    const auto count = word(source, 0xc);
    if (positive(count)) {
        const auto output = allocate_count_at(add(frame, -4), count, 4);
        word(target, 0x10) = output;
        if (!output) return 0;
        const auto fresh_count = word(source, 0xc);
        word(target, 0xc) = fresh_count;
        copy_words(output, word(source, 0x10), fresh_count);
        for (U offset = 0x14; offset != 0x34; offset += 4) {
            if (word(source, offset)) {
                const auto channel = allocate_count_at(add(frame, -4), word(target, 0xc), 8);
                word(target, offset) = channel;
                if (!channel) return 0;
                const auto bytes = word(target, 0xc) * 8u;
                const auto input = word(source, offset);
                copy_words(channel, input, bytes >> 2u);
            }
        }
    }
    return 1;
}

U __cdecl remap_record_body(void* target, volatile U* home, void* frame) {
    auto* source = pointer(home[0]);
    const auto name = word(source);
    word(frame, 0x1c) = address(target);
    if (name) {
        const auto output = allocate_at(words(add(frame, 0x10)), string_bytes(name), add(frame, -8));
        word(target) = output;
        if (!output) return 0;
        copy_string(output, word(source));
    }
    word(target, 4) = word(source, 4);
    word(target, 8) = word(source, 8);
    if (!positive(word(source, 0xc))) return 1;
    word(target, 0xc) = 0;
    U index = 0;
    using Map = U(__thiscall*)(void*, U, void*, U);
    if (positive(word(source, 0xc))) {
        do {
            auto* context = pointer(home[1]);
            word(frame, -4) = 0x20;
            word(frame, -8) = address(add(frame, 0x20));
            const auto inputs = word(source, 0x10);
            const auto map = reinterpret_cast<Map>(word(pointer(word(context)), 0x10));
            const auto input = word(pointer(inputs), index * 4u);
            word(frame, -12) = input;
            const auto mapped = map(context, input, add(frame, 0x20), 0x20);
            const auto count = word(target, 0xc) + mapped;
            ++index;
            word(target, 0xc) = count;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(source, 0xc)));
    }
    const auto indices = allocate_count_at(add(frame, -4), word(target, 0xc), 4);
    word(target, 0x10) = indices;
    if (!indices) {
        word(target, 0xc) = 0;
        return 0;
    }
    for (U offset = 0x14; offset != 0x20; offset += 4) {
        if (word(source, offset)) {
            const auto output = allocate_count_at(add(frame, -4), word(target, 0xc), 8);
            word(target, offset) = output;
            if (!output) return 0;
        }
    }
    index = 0;
    const auto source_count = word(source, 0xc);
    word(frame, 0x14) = 0;
    if (!positive(source_count)) return 1;
    do {
        auto* context = pointer(home[1]);
        word(frame, -4) = 0x20;
        word(frame, -8) = address(add(frame, 0x20));
        const auto inputs = word(source, 0x10);
        const auto map = reinterpret_cast<Map>(word(pointer(word(context)), 0x10));
        const auto input = word(pointer(inputs), index * 4u);
        word(frame, -12) = input;
        const auto mapped = map(context, input, add(frame, 0x20), 0x20);
        auto* destination = pointer(word(frame, 0x1c));
        const auto start = word(frame, 0x14);
        word(frame, 0x10) = mapped;
        const auto output = word(destination, 0x10);
        copy_words(output + start * 4u, address(add(frame, 0x20)), mapped);
        if (word(destination, 0x14) && word(destination, 0x18) && word(destination, 0x1c) && positive(word(frame, 0x10))) {
            const auto start_vertex = word(frame, 0x14) * 8u;
            word(frame, 0x18) = word(frame, 0x10);
            U cursor = start_vertex + 8u;
            do {
                for (U offset = 0x14; offset != 0x20; offset += 4) {
                    auto* fresh_source = pointer(home[0]);
                    const auto to = word(destination, offset);
                    const auto from = word(fresh_source, offset);
                    const auto lower = word(pointer(from), index * 8u);
                    word(pointer(to + cursor - 8u)) = lower;
                    const auto upper = word(pointer(from), index * 8u + 4u);
                    word(pointer(to + cursor - 4u)) = upper;
                }
                cursor += 8u;
                const auto remaining = word(frame, 0x18) - 1u;
                word(frame, 0x18) = remaining;
                if (!remaining) break;
            } while (true);
        }
        const auto mapped_count = word(frame, 0x10);
        const auto next = word(frame, 0x14) + mapped_count;
        ++index;
        word(frame, 0x14) = next;
        source = pointer(home[0]);
    } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(source, 0xc)));
    return 1;
}
}

// Keep S+4 as string output and S-20 as each allocator's size/output word.
__declspec(naked) U __fastcall copy_region_morph_record_005dce10(void*, void*, void*) {
    __asm {
        push ebx
        push ebp
        push esi
        push edi
        mov eax, esp
        sub esp, 3ch
        push eax
        lea edx, [eax+14h]
        push edx
        push ecx
        call region_morph_detail::copy_record_body
        add esp, 48h
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 4
    }
}

// The callback receives the original aligned scratch, with capacity 32.
__declspec(naked) U __fastcall remap_region_morph_record_005dcbf0(void*, void*, void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -8
        sub esp, 94h
        push ebx
        push esi
        push edi
        mov eax, esp
        sub esp, 3ch
        push eax
        lea edx, [ebp+8]
        push edx
        push ecx
        call region_morph_detail::remap_record_body
        add esp, 48h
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
