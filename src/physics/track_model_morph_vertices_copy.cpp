#include "track_model_morph_vertices.h"
#include "rts_persistent_fields.h"
#include "rts_memory_allocate_internal.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;
namespace {
U low(U raw, U byte) { return (raw & 0xffffff00u) | (byte & 0xffu); }
}

static std::int32_t allocate_output_at(volatile U* output, U bytes, volatile U* packet) {
    packet[1] = bytes;
    packet[0] = address(const_cast<U*>(output));
    return rts_memory_allocate_from_home(packet);
}

static U __cdecl allocate_array_body(volatile U* home) {
    const auto status = allocate_output_at(home, home[0], home - 3);
    const auto output = home[0];
    return static_cast<int>(status) ? output : 0;
}

// The allocator overwrites the real first public word, not a private copy.
__declspec(naked) U __cdecl allocate_morph_array_00470ca0(U, U, const char*, const char*, U) {
    __asm {
        mov eax, esp
        sub esp, 34h
        add eax, 4
        push eax
        call allocate_array_body
        add esp, 38h
        ret
    }
}

static U allocate_packet(void* frame, U bytes, const char* dimension, U line) {
    auto* packet = reinterpret_cast<volatile U*>(static_cast<std::uint8_t*>(frame) - 20);
    packet[4] = line;
    packet[3] = address(morph_array_file_00755008);
    packet[2] = address(dimension);
    packet[1] = 0x10000;
    packet[0] = bytes;
    return allocate_array_body(packet);
}

static U __cdecl copy_rows_body(volatile U* home, volatile U* scratch) {
    const auto initial_rows = home[2];
    auto status = allocate_output_at(scratch, initial_rows * 4u, scratch - 5);
    auto output = scratch[0];
    auto* destination = pointer(home[0]);
    U raw = static_cast<int>(status) ? output : 0;
    word(destination) = raw;
    if (!raw) return low(raw, 0);
    if (static_cast<std::int32_t>(initial_rows) <= 0) return low(raw, 1);
    U row = 0, vertices = home[3];
    do {
        status = allocate_output_at(scratch, vertices * 8u, scratch - 5);
        output = scratch[0];
        raw = static_cast<int>(status) ? output : 0;
        word(pointer(word(destination)), row * 4u) = raw;
        if (!word(pointer(word(destination)), row * 4u)) return low(raw, 0);
        U vertex = 0;
        if (static_cast<std::int32_t>(vertices) > 0) {
            do {
                auto* source_row = pointer(word(pointer(home[1]), row * 4u));
                auto* target_row = pointer(word(pointer(word(destination)), row * 4u));
                word(target_row, vertex * 8u) = word(source_row, vertex * 8u);
                const auto upper = word(source_row, vertex * 8u + 4u);
                vertices = home[3];
                word(target_row, vertex * 8u + 4u) = upper;
                ++vertex;
            } while (static_cast<std::int32_t>(vertex) < static_cast<std::int32_t>(vertices));
        }
        raw = home[2];
        ++row;
    } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(raw));
    return low(raw, 1);
}

// Keep the aligned native allocator output at align(entry ESP-4,8)-4.
__declspec(naked) U __cdecl copy_morph_rows_005e48e0(void**, void*, U, U) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -8
        push ecx
        push ebx
        push esi
        push edi
        lea eax, [esp+0ch]
        sub esp, 34h
        push eax
        lea eax, [ebp+8]
        push eax
        call copy_rows_body
        add esp, 3ch
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    }
}

static U __cdecl copy_morph_body(void* original, void* target, volatile U* home, void* frame) {
    U raw;
    const auto context = home[1];
    __asm {
        push context
        push target
        mov ecx, original
        call nr2003::menus::copy_renderer_object_data_005d8cf0
        mov raw, eax
    }
    if (!static_cast<std::uint8_t>(raw)) return raw;
    word(target, 0xc) = word(original, 0xc);
    word(target, 0x10) = word(original, 0x10);
    auto& succeeded = *static_cast<volatile std::uint8_t*>(add(frame, 0x13));
    for (U offset = 0x14; offset != 0x40; offset += 4) {
        const U source_slot = offset == 0x14 || offset >= 0x24 ? 0x24u : 0x20u;
        word(frame, source_slot) = word(original, offset);
        if (!word(frame, source_slot) || !static_cast<std::uint8_t>(raw)) continue;
        const U vertices_slot = offset == 0x14 ? 0x14u : 0x18u;
        const U row_slot = offset == 0x14 ? 0x18u : 0x14u;
        if (offset < 0x24) {
            word(frame, vertices_slot) = word(original, 0xc);
            word(frame, 0x1c) = word(original, 0x10);
            succeeded = 1;
            const auto output_slot = offset == 0x14 ? 0x20u : 0x24u;
            const auto bytes = word(frame, 0x1c) * 4u;
            word(static_cast<std::uint8_t*>(frame) - 4) = bytes;
            word(static_cast<std::uint8_t*>(frame) - 8) = address(add(frame, output_slot));
            const auto status = rts_memory_allocate_from_home(reinterpret_cast<volatile U*>(static_cast<std::uint8_t*>(frame) - 8));
            const auto output = word(frame, output_slot);
            raw = static_cast<int>(status) ? output : 0;
        } else {
            const auto vertices = word(original, 0xc);
            word(static_cast<std::uint8_t*>(frame) - 4) = 0x48;
            word(frame, vertices_slot) = vertices;
            const auto rows = word(original, 0x10);
            auto* packet = reinterpret_cast<volatile U*>(static_cast<std::uint8_t*>(frame) - 20);
            packet[3] = address(morph_array_file_00755008);
            packet[2] = address(morph_array_dimension_00754ff0);
            packet[1] = 0x10000;
            packet[0] = rows * 4u;
            word(frame, 0x1c) = rows;
            succeeded = 1;
            raw = allocate_array_body(packet);
        }
        word(target, offset) = raw;
        if (!raw) succeeded = 0;
        else {
            raw = word(frame, 0x1c);
            word(frame, row_slot) = 0;
            if (static_cast<std::int32_t>(raw) > 0) {
                U row = 0;
                do {
                    raw = allocate_packet(frame, word(frame, vertices_slot) * 8u, morph_row_dimension_00754ffc, 0x4d);
                    word(pointer(word(target, offset)), row * 4u) = raw;
                    if (!word(pointer(word(target, offset)), row * 4u)) { succeeded = 0; break; }
                    U vertex = 0;
                    raw = 0;
                    if (static_cast<std::int32_t>(word(frame, vertices_slot)) > 0) {
                        do {
                            auto* source_row = pointer(word(pointer(word(frame, source_slot)), row * 4u));
                            auto* target_row = pointer(word(pointer(word(target, offset)), row * 4u));
                            word(target_row, vertex * 8u) = word(source_row, vertex * 8u);
                            const auto upper = word(source_row, vertex * 8u + 4u);
                            row = word(frame, row_slot);
                            word(target_row, vertex * 8u + 4u) = upper;
                            ++vertex;
                            raw = vertex;
                        } while (static_cast<std::int32_t>(vertex) < static_cast<std::int32_t>(word(frame, vertices_slot)));
                    }
                    raw = word(frame, 0x1c);
                    ++row;
                    word(frame, row_slot) = row;
                } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(raw));
            }
        }
        raw = low(raw, succeeded);
    }
    for (U offset = 0x40; offset != 0x90; offset += 4) {
        const auto column = word(original, offset);
        if (column && static_cast<std::uint8_t>(raw)) {
            const auto vertices = word(original, 0xc);
            const auto rows = word(original, 0x10);
            auto* packet = reinterpret_cast<volatile U*>(static_cast<std::uint8_t*>(frame) - 16);
            packet[3] = vertices;
            packet[2] = rows;
            packet[1] = column;
            packet[0] = address(add(target, offset));
            auto* scratch = reinterpret_cast<volatile U*>(static_cast<std::uint8_t*>(frame) - 28);
            scratch[0] = offset == 0x40 || offset == 0x8c ? column : packet[0];
            raw = copy_rows_body(packet, scratch);
        }
    }
    return raw;
}

// The readable body uses the actual aligned native scratch and original public homes.
__declspec(naked) U __fastcall copy_model_morph_vertices_005dbb10(void*, void*, void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -8
        sub esp, 1ch
        push ebx
        push esi
        push edi
        mov edi, ecx
        mov esi, [ebp+8]
        mov eax, esp
        sub esp, 5ch
        push eax
        lea eax, [ebp+8]
        push eax
        push esi
        push edi
        call copy_morph_body
        add esp, 10h
        add esp, 5ch
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 8
    }
}
U __cdecl lower_morph_array_home(volatile U* home) {
    return allocate_array_body(home);
}
U __cdecl lower_morph_rows_home(volatile U* home, volatile U* scratch) {
    return copy_rows_body(home, scratch);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
