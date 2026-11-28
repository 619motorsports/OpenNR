#include "renderer_shape.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005df630. See docs/graphics.md.
__declspec(naked) void __fastcall describe_shape_descriptor_005df630(void*, void*, void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d8b90
        MOV ECX,dword ptr [ESI + 0ch]
        TEST ECX,ECX
        JZ loc_005df650
        MOV EAX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EAX + 0ch]
    loc_005df650:
        MOV ECX,dword ptr [ESI + 010h]
        TEST ECX,ECX
        JZ loc_005df65d
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df65d:
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d8be0
        POP EDI
        POP ESI
        RET 04h
    }
}

// Main 005DF670..005DF6A6, 55 bytes. Keep both callback result words and the outgoing EDX chain.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall query_shape_descriptor_005df670(
    void* object, void* inherited_edx, void* context) {
    using Query = std::uint64_t (__fastcall*)(void*, void*, void*);
    union QueryPacket {
        std::uint64_t registers;
        struct { std::uint32_t eax, edx; } words;
    };
    auto* const graph = context;
    auto* const input = static_cast<volatile std::uint32_t*>(object);
    const auto graph_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto query_graph = reinterpret_cast<Query>(reinterpret_cast<volatile std::uint32_t*>(graph_table)[2]);
    QueryPacket packet;
    packet.registers = query_graph(graph, inherited_edx, object);
    auto result = packet.words.eax;
    auto live_edx = packet.words.edx;
    for (std::uint32_t index = 0; result == 0 && index != 2; ++index) {
        const auto child = input[0x0c / 4 + index];
        if (child != 0) {
            const auto table = *reinterpret_cast<volatile std::uint32_t*>(child);
            const auto query = reinterpret_cast<Query>(reinterpret_cast<volatile std::uint32_t*>(table)[4]);
            const auto argument_edx = (index & 1) == 0 ? table : live_edx;
            packet.registers = query(reinterpret_cast<void*>(child), reinterpret_cast<void*>(argument_edx), graph);
            result = packet.words.eax;
            live_edx = packet.words.edx;
        }
    }
    // shortcut: EDX depends on this compiler tail.
    // Recheck the maps after compiler or flag changes.
    packet.words.eax = result;
    packet.words.edx = live_edx;
    return static_cast<std::uint32_t>(*static_cast<volatile std::uint64_t*>(&packet.registers));
}
#pragma optimize("", on)

// NR2003.exe 0x005df6b0. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_shape_descriptor_graph_005df6b0(void*, void*, void*) {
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
        JNZ loc_005df6fb
        PUSH EDI
        CALL create_shape_descriptor_005d87f0
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005df6f8
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_shape_descriptor_data_005df5d0
        TEST AL,AL
        PUSH EDI
        JNZ loc_005df6f0
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005df6f0:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005df6f8:
        MOV EAX,EDI
        POP EDI
    loc_005df6fb:
        POP ESI
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005df5d0. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_shape_descriptor_data_005df5d0(void*, void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0ch]
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 018h]
        PUSH EDI
        PUSH EBP
        MOV ESI,ECX
        CALL copy_renderer_object_data_005d8cf0
        MOV BL,AL
        TEST BL,BL
        JZ loc_005df622
        MOV ECX,dword ptr [ESI + 0ch]
        TEST ECX,ECX
        JZ loc_005df601
        MOV EAX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 0ch],EAX
        JNZ loc_005df601
        XOR BL,BL
    loc_005df601:
        MOV ECX,dword ptr [ESI + 010h]
        TEST ECX,ECX
        JZ loc_005df622
        TEST BL,BL
        JZ loc_005df622
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 010h],EAX
        JNZ loc_005df622
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        RET 08h
    loc_005df622:
        POP EDI
        POP ESI
        MOV AL,BL
        POP EBP
        POP EBX
        RET 08h
    }
}

}
