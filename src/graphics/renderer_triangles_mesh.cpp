#include "renderer_triangles.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

alignas(4) char triangle_strip_count_text_00754b38[24] = "%snum_vertices = %d\n";
alignas(4) char triangle_fan_count_text_00754b50[24] = "%snum_vertices = %d\n";

// Main 005DE360..005DE3C2, 99 bytes. Reload coordinates after allocation and copy forward DWORDs.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall copy_triangle_strip_data_005de360(
    void* object, void* inherited_edx, void* volatile destination_home, void* volatile context_home) {
    auto* const graph = context_home;
    auto* const destination = destination_home;
    auto* const input = static_cast<volatile RendererCloneNode*>(object);
    auto* const output = static_cast<volatile RendererCloneNode*>(destination);
    const auto copied = copy_renderer_node_links_005de240(object, inherited_edx, destination, graph);
    if (!copied) return false;
    output->count = input->count;
    if (input->coordinates != nullptr) {
        auto* const allocated = static_cast<std::uint32_t*>(allocate_renderer_coordinates_005de1e0(input->count));
        output->coordinates = allocated;
        if (allocated == nullptr) return false;
        auto remaining = (input->count * 4u) / 4u;
        auto* from = static_cast<const volatile std::uint32_t*>(input->coordinates);
        auto* to = static_cast<volatile std::uint32_t*>(allocated);
        while (remaining-- != 0) *to++ = *from++;
    }
    return copied;
}
#pragma optimize("", on)

// Main 005DE500..005DE562, 99 bytes. Reload coordinates after allocation and copy forward DWORDs.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall copy_triangle_fan_data_005de500(
    void* object, void* inherited_edx, void* volatile destination_home, void* volatile context_home) {
    auto* const graph = context_home;
    auto* const destination = destination_home;
    auto* const input = static_cast<volatile RendererCloneNode*>(object);
    auto* const output = static_cast<volatile RendererCloneNode*>(destination);
    const auto copied = copy_renderer_node_links_005de240(object, inherited_edx, destination, graph);
    if (!copied) return false;
    output->count = input->count;
    if (input->coordinates != nullptr) {
        auto* const allocated = static_cast<std::uint32_t*>(allocate_renderer_coordinates_005de1e0(input->count));
        output->coordinates = allocated;
        if (allocated == nullptr) return false;
        auto remaining = (input->count * 4u) / 4u;
        auto* from = static_cast<const volatile std::uint32_t*>(input->coordinates);
        auto* to = static_cast<volatile std::uint32_t*>(allocated);
        while (remaining-- != 0) *to++ = *from++;
    }
    return copied;
}
#pragma optimize("", on)

// Main 005DE3D0..005DE405. Keep the original context home live through begin and end.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall describe_triangle_strip_005de3d0(void* object, void* inherited_edx, void*) {
    using Word = std::uint32_t;
    const Word address = reinterpret_cast<Word>(object);
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = *home;
    begin_renderer_description_005d8b90(const_cast<Word*>(home), inherited_edx, reinterpret_cast<void*>(context), object);
    const Word count = *reinterpret_cast<const volatile Word*>(address + 0x10u);
    renderer_diagnostic_006c75a5(triangle_strip_count_text_00754b38, reinterpret_cast<const char*>(context + 4u), count);
    end_renderer_description_005d8be0(const_cast<Word*>(home));
}
#pragma runtime_checks("", restore)

// Main 005DE570..005DE5A5. Read the count after begin and retain the captured diagnostic context.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall describe_triangle_fan_005de570(void* object, void* inherited_edx, void*) {
    using Word = std::uint32_t;
    const Word address = reinterpret_cast<Word>(object);
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = *home;
    begin_renderer_description_005d8b90(const_cast<Word*>(home), inherited_edx, reinterpret_cast<void*>(context), object);
    const Word count = *reinterpret_cast<const volatile Word*>(address + 0x10u);
    renderer_diagnostic_006c75a5(triangle_fan_count_text_00754b50, reinterpret_cast<const char*>(context + 4u), count);
    end_renderer_description_005d8be0(const_cast<Word*>(home));
}
#pragma runtime_checks("", restore)

// NR2003.exe 0x005de410. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_triangle_strip_graph_005de410(void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        PUSH EBX
        MOV ECX,ESI
        MOV EAX,dword ptr [ESI]
        CALL dword ptr [EAX + 0ch]
        TEST EAX,EAX
        JNZ loc_005de45b
        PUSH EDI
        CALL create_triangle_strip_005d84c0
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005de458
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_triangle_strip_data_005de360
        TEST AL,AL
        PUSH EDI
        JNZ loc_005de450
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005de450:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005de458:
        MOV EAX,EDI
        POP EDI
    loc_005de45b:
        POP ESI
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005de5b0. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_triangle_fan_graph_005de5b0(void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        PUSH EBX
        MOV ECX,ESI
        MOV EAX,dword ptr [ESI]
        CALL dword ptr [EAX + 0ch]
        TEST EAX,EAX
        JNZ loc_005de5fb
        PUSH EDI
        CALL create_triangle_fan_005d8530
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005de5f8
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_triangle_fan_data_005de500
        TEST AL,AL
        PUSH EDI
        JNZ loc_005de5f0
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005de5f0:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005de5f8:
        MOV EAX,EDI
        POP EDI
    loc_005de5fb:
        POP ESI
        POP EBX
        RET 04h
    }
}

}
