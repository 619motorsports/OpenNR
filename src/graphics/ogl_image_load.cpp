#include "ogl_texture_refresh.h"
#include <intrin.h>

namespace nr::graphics {
// rend_ogl.dll 100114E0, 213 bytes, RET20. Retain the native argument-read epochs.
__declspec(noinline) std::uint32_t __fastcall load_ogl_image_100114e0(void* image, void*, const char*, PapyFile*, std::uint8_t, std::uint8_t, std::uint8_t) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto name = reinterpret_cast<const char*>(homes[0]);
    const auto file = reinterpret_cast<PapyFile*>(homes[1]);
    set_ogl_image_paths_10010bc0(image, nullptr, file, name);
    const auto old_name = ogl_frame_field<void*>(image, 8);
    if (old_name) ogl_mem_free_10057d08(old_name);
    const auto directory = ogl_frame_field<const char*>(image, 0x14);
    const auto filename = ogl_frame_field<const char*>(image, 0x10);
    const auto cached_name = make_ogl_image_name_10010ab0(file, filename, directory);
    ogl_frame_field<const char*>(image, 8) = cached_name;
    if (!cached_name) return 0;
    const auto position = fileGetCurrentPosition(file);
    if (static_cast<std::int32_t>(position) > 0) ogl_frame_field<std::uint32_t>(image, 0xC) = position;
    const auto renderer = ogl_frame_field<void*>(&renderer_10079e88, 0);
    const auto force_file = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
    if (renderer && !force_file) {
        const auto text = ogl_frame_field<void*>(image, 8);
        const auto table = ogl_frame_field<std::uintptr_t>(renderer, 0);
        const auto acquire = *reinterpret_cast<std::uint32_t (__thiscall* volatile*)(void*, void*, void*, std::uint32_t)>(table + 0xF8);
        if (acquire(renderer, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(image) + 0x18u), text, 1) == 1) {
            const auto advance = *reinterpret_cast<const volatile std::uint8_t*>(homes + 3);
            if (!advance) return 1;
            const auto skip = *reinterpret_cast<const volatile std::uint8_t*>(homes + 4);
            if (!skip) return 1;
            if (!file) return 0;
            return skip_surface_stream(file) ? 1u : 0u;
        }
    }
    if (file && read_ogl_image_stream_100115c0(image, nullptr, file, force_file == 0) == 1) return 1;
    release_surface_set(static_cast<SurfaceSet*>(image));
    return 0;
}

// rend_ogl.dll 100115C0, 496 bytes, RET8. The second public home becomes the allocation output.
__declspec(noinline) std::uint32_t __fastcall read_ogl_image_stream_100115c0(void* image, void*, PapyFile*, std::uint8_t) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto file = reinterpret_cast<PapyFile*>(homes[0]);
    std::uint32_t header[8];
    auto* header_pointer = header;
    __asm {
        MOV EDI, header_pointer
        XOR EAX, EAX
        MOV ECX, 8
        REP STOSD
    }
    if (_fileReadExact(file, header, 2) != 1) return 0;
    const auto version = static_cast<std::uint16_t>(ogl_frame_field<std::uint32_t>(header, 0));
    if (version != 2 && version != 3 && version != 4) return 0;
    if (_fileReadExact(file, reinterpret_cast<std::uint8_t*>(header) + 2, 30) != 1) return 0;
    const auto adjust = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    __asm {
        MOV EAX, header_pointer
        FLD DWORD PTR [ogl_image_zero_10065820]
        MOVZX ECX, adjust
        TEST ECX, ECX
        JZ priority_ready
        MOV ECX, DWORD PTR [renderer_10079e88]
        TEST ECX, ECX
        JZ subtract_priority
        MOV EDX, DWORD PTR [ECX]
        FSTP ST(0)
        CALL DWORD PTR [EDX + 0xF0]
        MOV EAX, header_pointer
    subtract_priority:
        FSUB DWORD PTR [EAX + 0x18]
        MOV ESI, image
        MOV DWORD PTR [ESI + 0x3D], 0
        FCOM DWORD PTR [ogl_image_zero_10065820]
        FNSTSW AX
        AND EAX, 0x4100
        JNZ priority_ready
        MOV EAX, header_pointer
        MOV EDI, DWORD PTR [EAX + 8]
        MOV EDX, DWORD PTR [EAX + 4]
        MOV ECX, DWORD PTR [EAX + 0x10]
    trim_level:
        CMP ECX, 1
        JLE save_header
        CMP EDX, 2
        JLE save_header
        CMP EDI, 2
        JLE save_header
        FSUB DWORD PTR [ogl_upload_one_100653d0]
        MOV ESI, image
        MOV EAX, DWORD PTR [ESI + 0x3D]
        DEC ECX
        DEC EDX
        DEC EDI
        FCOM DWORD PTR [ogl_image_zero_10065820]
        INC EAX
        MOV DWORD PTR [ESI + 0x3D], EAX
        FNSTSW AX
        AND EAX, 0x4100
        JZ trim_level
    save_header:
        MOV EAX, header_pointer
        MOV DWORD PTR [EAX + 8], EDI
        MOV DWORD PTR [EAX + 4], EDX
        MOV DWORD PTR [EAX + 0x10], ECX
    priority_ready:
    }
    const auto count = ogl_frame_field<std::uint32_t>(header, 0x10);
    const auto bytes = count * 4u;
    __asm { FSTP ST(0) }
    const auto allocated = ogl_mem_allocate_10057d0e(const_cast<void**>(homes + 1), bytes);
    if (!allocated) return 0;
    const auto surfaces = homes[1];
    if (!surfaces) return 0;
    std::uint32_t current = 0;
    auto actual_count = ogl_frame_field<std::int32_t>(header, 0x10);
    while (static_cast<std::int32_t>(current) < actual_count) {
        ogl_frame_field<std::uint32_t>(surfaces, current * 4u) = 0;
        actual_count = ogl_frame_field<std::int32_t>(header, 0x10);
        ++current;
    }
    ogl_frame_field<void*>(image, 0x30) = surfaces;
    const auto width_shift = ogl_frame_field<std::uint32_t>(header, 4);
    const auto height_shift = ogl_frame_field<std::uint32_t>(header, 8);
    ogl_frame_field<std::int32_t>(image, 0x28) = actual_count;
    ogl_frame_field<std::uint32_t>(image, 0x1C) = 1u << (width_shift & 31);
    ogl_frame_field<std::uint32_t>(image, 0x20) = 1u << (height_shift & 31);
    const auto flags = ogl_frame_field<std::uint8_t>(header, 3);
    ogl_frame_field<std::uint16_t>(image, 0x26) = (flags >> 1) & 1;
    const auto bias = ogl_frame_field<std::uint32_t>(header, 0x18);
    ogl_frame_field<std::uint32_t>(image, 0x35) = bias;
    const auto modes = ogl_frame_field<std::uint32_t>(header, 0x1C);
    ogl_frame_field<std::uint16_t>(image, 0x24) = flags & 1;
    const auto extra = ogl_frame_field<std::uint32_t>(header, 0x14);
    ogl_frame_field<std::uint32_t>(image, 0x2C) = extra;
    ogl_frame_field<std::uint8_t>(image, 0x41) = static_cast<std::uint8_t>(modes >> 8);
    ogl_frame_field<std::uint8_t>(image, 0x34) = static_cast<std::uint8_t>(modes) != 0;
    auto level = static_cast<std::int32_t>(static_cast<std::uint32_t>(actual_count) - 1u);
    while (level >= 0) {
        const auto images = ogl_frame_field<std::uintptr_t>(image, 0x30);
        if (read_surface(reinterpret_cast<PixelSurface**>(images + static_cast<std::uint32_t>(level) * 4u), file) != 1) return 0;
        level = static_cast<std::int32_t>(static_cast<std::uint32_t>(level) - 1u);
    }
    auto skipped = ogl_frame_field<std::int32_t>(image, 0x3D);
    std::uint32_t index = 0;
    while (static_cast<std::int32_t>(index) < skipped) {
        if (skip_surface(file) != 1) return 0;
        skipped = ogl_frame_field<std::int32_t>(image, 0x3D);
        ++index;
    }
    return 1;
}
}
