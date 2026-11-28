#include "renderer_vertices.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005da000. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_vertex_list_005da000(void*) {
    __asm {
        MOV EDX,ECX
        CALL initialize_renderer_object_005d8c00
        MOV dword ptr [EDX],offset vertex_list_table_006f86ec
        MOV EAX,EDX
        RET
    }
}

// Main 005DA070..005DA07A, 11 bytes. Publish the list table before object cleanup.
#pragma optimize("", off)
__declspec(noinline) void __fastcall dispose_vertex_list_005da070(void* object) {
    static_cast<volatile RendererCloneHeader*>(object)->table = vertex_list_table_006f86ec;
    dispose_renderer_object_005d8c20(object);
}
#pragma optimize("", on)

// NR2003.exe 0x005da080. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_vertex_channels_005da080(void*) {
    __asm {
        MOV EAX,ECX
        XOR ECX,ECX
        MOV dword ptr [EAX + 04h],ECX
        MOV dword ptr [EAX + 08h],ECX
        MOV dword ptr [EAX + 0ch],ECX
        MOV dword ptr [EAX + 010h],ECX
        MOV dword ptr [EAX + 014h],ECX
        MOV dword ptr [EAX + 018h],ECX
        MOV dword ptr [EAX + 01ch],ECX
        MOV dword ptr [EAX + 020h],ECX
        MOV dword ptr [EAX + 024h],ECX
        MOV dword ptr [EAX + 028h],ECX
        MOV dword ptr [EAX + 02ch],ECX
        MOV dword ptr [EAX + 030h],ECX
        MOV dword ptr [EAX + 034h],ECX
        MOV dword ptr [EAX + 038h],ECX
        MOV dword ptr [EAX + 03ch],ECX
        MOV dword ptr [EAX + 040h],ECX
        MOV dword ptr [EAX + 044h],ECX
        MOV dword ptr [EAX + 048h],ECX
        MOV dword ptr [EAX + 04ch],ECX
        MOV dword ptr [EAX + 050h],ECX
        MOV dword ptr [EAX + 054h],ECX
        MOV dword ptr [EAX + 058h],ECX
        MOV dword ptr [EAX + 05ch],ECX
        MOV dword ptr [EAX + 060h],ECX
        MOV dword ptr [EAX],offset vertex_channels_table_006f8710
        RET
    }
}

// Main 005DA0E0..005DA2B6, 471 bytes. Clear the slots after all conditional frees.
#pragma optimize("", off)
__declspec(noinline) void __fastcall dispose_vertex_channels_005da0e0(void* object) {
    auto* const channels = static_cast<volatile RendererVertexChannels*>(object);
    auto* const first = channels->channels[0];
    channels->table = vertex_channels_table_006f8710;
    if (first != nullptr) _memFree(first);
    for (std::uint32_t index = 1; index != 24; ++index) {
        auto* const data = channels->channels[index];
        if (data != nullptr) _memFree(data);
    }
    for (std::uint32_t index = 0; index != 24; ++index)
        channels->channels[index] = nullptr;
}
#pragma optimize("", on)

// Main 005DAA20..005DAA67, 72 bytes. Initialize channels before publishing the plain vertex tables.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall initialize_plain_vertices_005daa20(void* object) {
    initialize_vertex_list_005da000(object);
    auto* const channels = &static_cast<RendererPlainVertices*>(object)->attributes;
    initialize_vertex_channels_005da080(channels);
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    words[0] = reinterpret_cast<std::uint32_t>(plain_vertices_table_006f8718);
    for (std::uint32_t index = 0x70 / 4; index != 0x90 / 4; ++index)
        words[index] = 0;
    words[0x0c / 4] = reinterpret_cast<std::uint32_t>(plain_channels_table_006f8714);
    return object;
}
#pragma optimize("", on)

// Main 005DAA70..005DAB36, 199 bytes. Clear primary buffers before channel and base cleanup.
#pragma optimize("", off)
__declspec(noinline) void __fastcall dispose_plain_vertices_005daa70(void* object) {
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    const auto first = words[0x74 / 4];
    words[0] = reinterpret_cast<std::uint32_t>(plain_vertices_table_006f8718);
    words[0x0c / 4] = reinterpret_cast<std::uint32_t>(plain_channels_table_006f8714);
    if (first != 0) _memFree(reinterpret_cast<void*>(first));
    for (std::uint32_t index = 0x78 / 4; index != 0x90 / 4; ++index) {
        const auto data = words[index];
        if (data != 0) _memFree(reinterpret_cast<void*>(data));
    }
    for (std::uint32_t index = 0x70 / 4; index != 0x90 / 4; ++index)
        words[index] = 0;
    dispose_vertex_channels_005da0e0(&static_cast<RendererPlainVertices*>(object)->attributes);
    dispose_vertex_list_005da070(object);
}
#pragma optimize("", on)

// Main 005E3DB0..005E3DD1, 34 bytes. Read the flag after cleanup.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall destroy_vertex_list_005e3db0(void* object, void*, std::uint32_t flags) {
    dispose_vertex_list_005da070(object);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((flag & 1) != 0 && object != nullptr) _memFree(object);
    return object;
}
#pragma optimize("", on)

// Main 005E3DE0..005E3E01, 34 bytes. Read the flag after cleanup.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall destroy_vertex_channels_005e3de0(void* object, void*, std::uint32_t flags) {
    dispose_vertex_channels_005da0e0(object);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((flag & 1) != 0 && object != nullptr) _memFree(object);
    return object;
}
#pragma optimize("", on)

// Main 005E3E20..005E3E41, 34 bytes. Read the flag after cleanup.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall destroy_plain_vertices_005e3e20(void* object, void*, std::uint32_t flags) {
    dispose_plain_vertices_005daa70(object);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((flag & 1) != 0 && object != nullptr) _memFree(object);
    return object;
}
#pragma optimize("", on)

// NR2003.exe 0x005e4a10. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_plain_channels_005e4a10(void*, void*, std::uint32_t) {
    __asm {
        SUB ECX,0ch
        JMP destroy_plain_vertices_005e3e20
    }
}

// NR2003.exe 0x005d81c0. See docs/graphics.md.
__declspec(naked) void* __cdecl create_plain_vertices_005d81c0() {
    __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 090h
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d81ed
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ loc_005d81ed
        CALL initialize_plain_vertices_005daa20
        TEST EAX,EAX
        JZ loc_005d81eb
        INC dword ptr [EAX + 04h]
    loc_005d81eb:
        POP ECX
        RET
    loc_005d81ed:
        XOR EAX,EAX
        POP ECX
        RET
    }
}

// Main 005DA010..005DA033, 36 bytes. Use the incoming count home as the allocation output.
#pragma optimize("", off)
__declspec(noinline) void* __cdecl allocate_vertex_channel_005da010(std::uint32_t) {
    auto* const home = static_cast<std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto count = *static_cast<volatile std::uint32_t*>(home);
    const auto status = _memAlloc(reinterpret_cast<void**>(home), count * 8u);
    const auto output = *static_cast<volatile std::uint32_t*>(home);
    return status != 0 ? reinterpret_cast<void*>(output) : nullptr;
}
#pragma optimize("", on)

}
