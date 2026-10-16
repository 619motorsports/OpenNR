#include "ogl_named_region_construct_draw.h"

namespace nr::graphics {
namespace {

using RawGlPair = void (__stdcall*)(std::uint32_t, std::uint32_t);
using RawGlParameter = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t);

struct RegionScratch {
    std::uint32_t columns;
    std::uint32_t rows;
    std::uint32_t reused;
    std::uint32_t external;
    std::uint32_t internal;
    void* description;
};
static_assert(sizeof(RegionScratch) == 24);
static_assert(offsetof(RegionScratch, reused) == 8);
static_assert(offsetof(RegionScratch, internal) == 16);

void write_region(void* region, void* record, RegionScratch* scratch, const float* padding) {
    const auto next = scratch->reused + 32u;
    __asm {
        mov esi, record
        mov edi, region
        mov ebx, scratch
        mov ecx, padding
        fld dword ptr [ecx]
        movsx edx, word ptr [esi + 4]
        mov dword ptr [ebx + 8], edx
        fild dword ptr [ebx + 8]
        movsx edx, word ptr [esi + 6]
        fadd st(0), st(1)
        fild dword ptr [ebx]
        mov dword ptr [ebx + 8], edx
        movsx edx, word ptr [esi + 8]
        fdivr dword ptr [ogl_upload_one_100653d0]
        mov dword ptr [edi], 0
        mov dword ptr [edi + 8], 0
        fmul st(0), st(1)
        fstp dword ptr [edi + 4]
        fild dword ptr [ebx + 8]
        mov dword ptr [ebx + 8], edx
        movsx edx, word ptr [esi + 10]
        fadd st(0), st(2)
        fstp dword ptr [ebx]
        fild dword ptr [ebx + 4]
        fdivr dword ptr [ogl_upload_one_100653d0]
        fmul dword ptr [ebx]
        fstp dword ptr [edi + 12]
        fild dword ptr [ebx + 8]
        mov dword ptr [ebx + 8], edx
        mov edx, dword ptr [ebx]
        fstp dword ptr [edi + 16]
        fild dword ptr [ebx + 8]
        mov ecx, next
        mov dword ptr [ebx + 8], ecx
        fstp dword ptr [edi + 20]
        fxch st(1)
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fld st(0)
        fadd dword ptr [edi + 16]
        fstp dword ptr [edi + 16]
        fadd dword ptr [edi + 20]
        fstp dword ptr [edi + 20]
        fstp dword ptr [edi + 24]
        mov dword ptr [edi + 28], edx
    }
}

void prepare_draw(void* region, void* words) {
    __asm {
        mov esi, region
        mov edi, words
        mov al, byte ptr [edi + 28]
        fld dword ptr [edi + 16]
        fmul dword ptr [esi + 16]
        fsubr dword ptr [edi + 4]
        fstp dword ptr [edi + 4]
        fld dword ptr [edi + 20]
        fmul dword ptr [esi + 20]
        fsubr dword ptr [edi + 8]
        fstp dword ptr [edi + 8]
        test al, 1
        jz region_width
        fild dword ptr [edi + 36]
        fmul dword ptr [edi + 16]
        jmp width_ready
    region_width:
        fld dword ptr [edi + 16]
        fmul dword ptr [esi + 24]
    width_ready:
        fstp dword ptr [edi]
        test al, 2
        jz region_height
        fild dword ptr [edi + 40]
        fmul dword ptr [edi + 20]
        jmp height_ready
    region_height:
        fld dword ptr [edi + 20]
        fmul dword ptr [esi + 28]
    height_ready:
        mov ecx, dword ptr [esi + 4]
        mov edx, dword ptr [esi + 12]
        fstp dword ptr [edi + 16]
        test al, 4
        mov dword ptr [edi + 28], ecx
        mov dword ptr [edi + 20], edx
        jz horizontal_ready
        fld dword ptr [edi]
        fdiv dword ptr [esi + 24]
        fstp dword ptr [edi + 28]
    horizontal_ready:
        test al, 8
        jz vertical_ready
        fld dword ptr [edi + 16]
        fdiv dword ptr [esi + 28]
        fstp dword ptr [edi + 20]
    vertical_ready:
    }
}

void set_raw_color(void* color) {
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

void add_coordinate(void* destination, const void* first, const void* second) {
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

// rend_ogl.dll 10030350, 530 bytes. Keep partial allocations and the native six-word output/scratch layout.
std::uint32_t __fastcall populate_ogl_region_resource_10030350(void* object, void*, void*) {
    void* incoming;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov incoming, eax
    }
    RegionScratch scratch;
    scratch.description = ogl_frame_field<void*>(incoming, 12);
    const auto count = ogl_frame_field<std::uint32_t>(incoming, 20);
    const auto alpha = ogl_frame_field<std::uint8_t>(object, 0x110);
    const auto kind = ogl_frame_field<std::int32_t>(scratch.description, 0);
    ogl_frame_field<std::uint32_t>(object, 0x10c) = count;
    if (map_ogl_named_resource_format_1002efe0(kind, alpha, &scratch.internal, &scratch.external) != 1) return 0;
    const auto first = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&scratch.reused), count * 4u);
    const auto textures = first != 0 ? scratch.reused : 0;
    ogl_frame_field<std::uint32_t>(object, 0x115) = textures;
    if (textures == 0) return 0;
    const auto bytes = ogl_frame_field<std::uint32_t>(object, 0x10c) * 4u;
    for (std::uint32_t offset = 0; offset < bytes; offset += 4u) {
        ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(textures + offset), 0) = 0;
    }
    const auto second = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&scratch.reused),
        ogl_frame_field<std::uint32_t>(object, 0x10c) << 5);
    const auto regions = second != 0 ? scratch.reused : 0;
    ogl_frame_field<std::uint32_t>(object, 0x111) = regions;
    if (regions == 0) return 0;
    std::int32_t index = 0;
    std::uint32_t record_offset = 0;
    if (ogl_frame_field<std::int32_t>(object, 0x10c) > 0) {
        scratch.reused = 0;
        for (;;) {
            auto* record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(
                ogl_frame_field<void*>(incoming, 8)) + record_offset);
            scratch.columns = 0;
            scratch.rows = 0;
            const auto flag = ogl_frame_field<std::uint8_t>(object, 0x119);
            const auto texture = build_ogl_named_texture_1002f040(object, nullptr, scratch.description,
                ogl_frame_field<std::int16_t>(record, 0), ogl_frame_field<std::int16_t>(record, 2),
                ogl_frame_field<std::int16_t>(record, 4), ogl_frame_field<std::int16_t>(record, 6),
                scratch.internal, scratch.external, &scratch.columns, &scratch.rows, flag);
            auto* table = ogl_frame_field<void*>(object, 0x115);
            ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(table) + static_cast<std::uint32_t>(index) * 4u), 0) = texture;
            if (texture == 0) return 0;
            const auto* padding = ogl_frame_field<std::uint8_t>(object, 0x119) != 0
                ? &ogl_region_extent_pad_10065f48 : &ogl_image_zero_10065820;
            auto* region = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(object, 0x111)) + scratch.reused);
            write_region(region, record, &scratch, padding);
            record_offset += 12u;
            ++index;
            if (index >= ogl_frame_field<std::int32_t>(object, 0x10c)) break;
            __asm {
                mov eax, dword ptr [ebp + 8]
                mov incoming, eax
            }
        }
    }
    return 1;
}

// rend_ogl.dll 100300D0, 480 bytes. The actual eleven incoming words retain the native floating scratch aliases.
void __fastcall draw_ogl_region_resource_100300d0(void* object, void*, std::uint32_t, float, float, std::uint32_t, float, float,
    std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::int32_t) {
    std::uint8_t* words;
    __asm {
        lea eax, dword ptr [ebp + 8]
        mov words, eax
    }
    const auto index = ogl_frame_field<std::uint32_t>(words, 0);
    auto* region = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(object, 0x111)) + (index << 5));
    prepare_draw(region, words);
    set_raw_color(words + 12);
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<std::uint32_t>(object, 0x115));
    const auto filter = ogl_frame_field<std::uint8_t>(words, 32);
    ogl_frame_field<std::uint32_t>(words, 36) = 0;
    ogl_frame_field<std::uint32_t>(words, 40) = 0;
    if (filter != 0) {
        decltype(&glGetTexParameterfv) query;
        __asm {
            mov eax, dword ptr [glGetTexParameterfv]
            mov query, eax
        }
        query(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, reinterpret_cast<float*>(words + 36));
        query(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, reinterpret_cast<float*>(words + 40));
        RawGlParameter set;
        __asm {
            mov eax, dword ptr [glTexParameterf]
            mov set, eax
        }
        set(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, 0x46180000u);
        set(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, 0x46180000u);
    }
    glBegin(GL_POLYGON);
    const auto first_v = ogl_frame_field<std::uint32_t>(words, 20);
    RawGlPair coordinate;
    __asm {
        mov eax, dword ptr [glTexCoord2f]
        mov coordinate, eax
    }
    coordinate(ogl_frame_field<std::uint32_t>(region, 0), first_v);
    add_coordinate(words + 16, words + 16, words + 8);
    const auto first_x = ogl_frame_field<std::uint32_t>(words, 4);
    RawGlPair vertex;
    __asm {
        mov eax, dword ptr [glVertex2f]
        mov vertex, eax
    }
    vertex(first_x, ogl_frame_field<std::uint32_t>(words, 16));
    const auto second_u = ogl_frame_field<std::uint32_t>(words, 28);
    coordinate(second_u, first_v);
    add_coordinate(words + 20, words, words + 4);
    vertex(ogl_frame_field<std::uint32_t>(words, 20), ogl_frame_field<std::uint32_t>(words, 16));
    coordinate(second_u, ogl_frame_field<std::uint32_t>(region, 8));
    const auto last_y = ogl_frame_field<std::uint32_t>(words, 8);
    vertex(ogl_frame_field<std::uint32_t>(words, 20), last_y);
    coordinate(ogl_frame_field<std::uint32_t>(region, 0), ogl_frame_field<std::uint32_t>(region, 8));
    vertex(ogl_frame_field<std::uint32_t>(words, 4), last_y);
    glEnd();
    if (ogl_frame_field<std::uint8_t>(words, 32) != 0) {
        RawGlParameter restore;
        __asm {
            mov eax, dword ptr [glTexParameterf]
            mov restore, eax
        }
        restore(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, ogl_frame_field<std::uint32_t>(words, 36));
        restore(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, ogl_frame_field<std::uint32_t>(words, 40));
    }
}

}
