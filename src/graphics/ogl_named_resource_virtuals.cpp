#include "ogl_named_resource_virtuals.h"

namespace nr::graphics {
namespace {
using RawGlPair = void (__stdcall*)(std::uint32_t, std::uint32_t);

void* add(void* pointer, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}

std::int64_t dimension(void* object, std::uint32_t index, std::uint32_t offset) {
    auto* region = add(ogl_frame_field<void*>(object, 0x111), (index << 5) + offset);
    std::int64_t result;
    __asm {
        mov eax, region
        fld dword ptr [eax]
        call truncate_ogl_x87_10059614
        mov dword ptr result, eax
        mov dword ptr result + 4, edx
    }
    return result;
}

void swap_channels(void* pixels, std::int32_t count) {
    auto* cursor = static_cast<std::uint8_t*>(pixels);
    while (count > 0) {
        const auto third = ogl_frame_field<std::uint8_t>(cursor, 2);
        const auto first = ogl_frame_field<std::uint8_t>(cursor, 0);
        ogl_frame_field<std::uint8_t>(cursor, 2) = first;
        ogl_frame_field<std::uint8_t>(cursor, 0) = third;
        cursor = static_cast<std::uint8_t*>(add(cursor, 4));
        --count;
    }
}

void prepare_split(void* region, void* words) {
    __asm {
        mov esi, region
        mov edi, words
        fld dword ptr [edi + 16]
        fmul dword ptr [esi]
        fadd dword ptr [esi + 8]
        fsubr dword ptr [edi + 4]
        fstp dword ptr [edi + 4]
        fld dword ptr [edi + 20]
        fmul dword ptr [esi + 4]
        fadd dword ptr [esi + 12]
        fsubr dword ptr [edi + 8]
        fstp dword ptr [edi + 8]
    }
}

void raw_color(void* color) {
    __asm {
        mov esi, color
        mov eax, dword ptr [esi + 3]
        mov ecx, dword ptr [esi]
        mov edx, dword ptr [esi + 1]
        push eax
        mov eax, dword ptr [esi + 2]
        push ecx
        push edx
        push eax
        call glColor4ub
    }
}

struct SplitScratch { std::uint32_t height; std::uint32_t width; };
static_assert(sizeof(SplitScratch) == 8);

void prepare_rectangle(void* region, void* words, SplitScratch* scratch) {
    __asm {
        mov esi, region
        mov edi, words
        mov ebx, scratch
        fild dword ptr [esi + 8]
        fmul dword ptr [edi + 16]
        fstp dword ptr [ebx + 4]
        fild dword ptr [esi + 12]
        fmul dword ptr [edi + 20]
        fstp dword ptr [ebx]
        fild dword ptr [esi]
        fmul dword ptr [edi + 16]
        fadd dword ptr [edi + 4]
        fstp dword ptr [edi + 12]
        fild dword ptr [esi + 4]
        fmul dword ptr [edi + 20]
        fadd dword ptr [edi + 8]
        fstp dword ptr [edi]
    }
}

void add_coordinate(void* destination, void* first, void* second) {
    __asm {
        mov eax, first
        fld dword ptr [eax]
        mov eax, second
        fadd dword ptr [eax]
        mov eax, destination
        fstp dword ptr [eax]
    }
}
}

// rend_ogl.dll 100317B0 and 10057D00, eight bytes each. Preserve the real secondary-object tail ABI.
__declspec(naked) void __fastcall retain_ogl_named_secondary_100317b0(void*) {
    __asm { sub ecx, 4 }
    __asm { jmp retain_ogl_named_resource_10055410 }
}
__declspec(naked) std::uint32_t __fastcall release_ogl_named_secondary_10057d00(void*) {
    __asm { sub ecx, 4 }
    __asm { jmp release_ogl_named_resource_10055420 }
}

// rend_ogl.dll 10006110, 34 bytes. The flag read follows the actual base destructor callback.
void* __fastcall delete_ogl_named_base_10006110(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_named_base_10005f60(reference);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1u) != 0 && reference != nullptr) ogl_mem_free_10057d08(reference);
    return reference;
}

// rend_ogl.dll 100302B0/25 bytes, 100302D0/25 bytes, 10030680/25 bytes, and 100306A0/25 bytes.
std::int64_t __fastcall width_ogl_compact_region_100302b0(void* object, void*, std::uint32_t volatile index) {
    const auto result = dimension(object, index, 24);
    static_cast<void>(index);
    return result;
}
std::int64_t __fastcall height_ogl_compact_region_100302d0(void* object, void*, std::uint32_t volatile index) {
    const auto result = dimension(object, index, 28);
    static_cast<void>(index);
    return result;
}
std::int64_t __fastcall width_ogl_tiled_region_10030680(void* object, void*, std::uint32_t volatile index) {
    const auto result = dimension(object, index, 24);
    static_cast<void>(index);
    return result;
}
std::int64_t __fastcall height_ogl_tiled_region_100306a0(void* object, void*, std::uint32_t volatile index) {
    const auto result = dimension(object, index, 28);
    static_cast<void>(index);
    return result;
}

// rend_ogl.dll 10031100/26 bytes and 10031120/26 bytes. Split descriptors have a native 28-byte stride.
std::uint32_t __fastcall width_ogl_split_region_10031100(void* object, void*, std::uint32_t index) {
    return ogl_frame_field<std::uint32_t>(add(ogl_frame_field<void*>(object, 0x111), index * 28u), 16);
}
std::uint32_t __fastcall height_ogl_split_region_10031120(void* object, void*, std::uint32_t index) {
    return ogl_frame_field<std::uint32_t>(add(ogl_frame_field<void*>(object, 0x111), index * 28u), 20);
}

// rend_ogl.dll 1002EEF0, seven bytes.
std::uint32_t __fastcall count_ogl_named_regions_1002eef0(void* object) { return ogl_frame_field<std::uint32_t>(object, 0x10c); }

// rend_ogl.dll 10031280, the complete five-byte zero-result body with RET 24.
std::uint32_t __fastcall reject_ogl_named_update_10031280(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t) { return 0; }

// rend_ogl.dll 1002FF80, 328 bytes. Preserve the incoming pitch-byte flag and late pixel/width reloads.
std::uint32_t __fastcall update_ogl_compact_pixels_1002ff80(void* object, void*, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, std::int32_t, void*) {
    if (ogl_frame_field<std::uint8_t>(object, 0x119) == 0) return 0;
    std::uint8_t* words;
    __asm {
        lea eax, dword ptr [ebp + 8]
        mov words, eax
    }
    const auto bgra = ogl_frame_field<std::uint8_t>(ogl_named_resource_bgra_10075dc7, 0);
    const auto height = ogl_frame_field<std::int32_t>(words, 12);
    const auto stride = ogl_frame_field<std::int32_t>(words, 16) >> 2;
    ogl_frame_field<std::uint8_t>(words, 16) = bgra != 0 ? 0 : 1;
    const auto format = bgra != 0 ? 0x80e1u : 0x1908u;
    if (bgra == 0) {
        auto* row = ogl_frame_field<void*>(words, 20);
        if (height > 0) {
            ogl_frame_field<std::uint32_t>(words, 12) = static_cast<std::uint32_t>(height);
            std::uint32_t remaining;
            do {
                swap_channels(row, ogl_frame_field<std::int32_t>(words, 8));
                row = add(row, static_cast<std::uint32_t>(stride) << 2);
                remaining = ogl_frame_field<std::uint32_t>(words, 12) - 1u;
                ogl_frame_field<std::uint32_t>(words, 12) = remaining;
            } while (remaining != 0);
        }
    }
    decltype(&glPixelStorei) store;
    __asm {
        mov eax, dword ptr [glPixelStorei]
        mov store, eax
    }
    store(GL_UNPACK_ALIGNMENT, 1);
    store(GL_PACK_ALIGNMENT, 1);
    store(GL_UNPACK_ROW_LENGTH, stride);
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<std::uint32_t>(object, 0x115));
    auto* pixels = ogl_frame_field<void*>(words, 20);
    auto width = ogl_frame_field<std::int32_t>(words, 8);
    const auto y = ogl_frame_field<std::int32_t>(words, 4);
    const auto x = ogl_frame_field<std::int32_t>(words, 0);
    glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, width, height, format, GL_UNSIGNED_BYTE, pixels);
    if (ogl_frame_field<std::uint8_t>(words, 16) != 0) {
        auto* row = ogl_frame_field<void*>(words, 20);
        if (height > 0) {
            const auto bytes = static_cast<std::uint32_t>(stride) << 2;
            ogl_frame_field<std::uint32_t>(words, 20) = bytes;
            for (std::int32_t remaining = height; remaining > 0; --remaining) {
                if (width > 0) {
                    swap_channels(row, width);
                    width = ogl_frame_field<std::int32_t>(words, 8);
                }
                row = add(row, ogl_frame_field<std::uint32_t>(words, 20));
            }
        }
    }
    store(GL_UNPACK_ROW_LENGTH, 0);
    return 1;
}

// rend_ogl.dll 10030FC0, 319 bytes. All eleven native incoming words retain their original scratch aliases.
void __fastcall draw_ogl_split_resource_10030fc0(void* object, void*, std::uint32_t, float, float, std::uint32_t, float, float,
    std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::int32_t) {
    std::uint8_t* words;
    __asm {
        lea eax, dword ptr [ebp + 8]
        mov words, eax
    }
    auto* description = add(ogl_frame_field<void*>(object, 0x111), ogl_frame_field<std::uint32_t>(words, 0) * 28u);
    prepare_split(description, words);
    raw_color(words + 12);
    auto* region = ogl_frame_field<void*>(description, 24);
    if (region == nullptr) return;
    RawGlPair vertex;
    RawGlPair coordinate;
    __asm {
        mov eax, dword ptr [glVertex2f]
        mov vertex, eax
        mov eax, dword ptr [glTexCoord2f]
        mov coordinate, eax
    }
    do {
        const auto texture = ogl_frame_field<std::uint32_t>(region, 32);
        SplitScratch scratch;
        prepare_rectangle(region, words, &scratch);
        glBindTexture(GL_TEXTURE_2D, texture);
        glBegin(GL_POLYGON);
        coordinate(ogl_frame_field<std::uint32_t>(region, 16), ogl_frame_field<std::uint32_t>(region, 28));
        add_coordinate(&scratch.height, words, &scratch.height);
        const auto first_x = ogl_frame_field<std::uint32_t>(words, 12);
        const auto bottom = scratch.height;
        vertex(first_x, bottom);
        coordinate(ogl_frame_field<std::uint32_t>(region, 20), ogl_frame_field<std::uint32_t>(region, 28));
        add_coordinate(&scratch.width, words + 12, &scratch.width);
        const auto right = scratch.width;
        vertex(right, bottom);
        coordinate(ogl_frame_field<std::uint32_t>(region, 20), ogl_frame_field<std::uint32_t>(region, 24));
        vertex(right, ogl_frame_field<std::uint32_t>(words, 0));
        coordinate(ogl_frame_field<std::uint32_t>(region, 16), ogl_frame_field<std::uint32_t>(region, 24));
        vertex(ogl_frame_field<std::uint32_t>(words, 12), ogl_frame_field<std::uint32_t>(words, 0));
        glEnd();
        region = ogl_frame_field<void*>(region, 36);
    } while (region != nullptr);
}

}
