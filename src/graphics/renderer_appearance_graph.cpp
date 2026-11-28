#include "renderer_appearance.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char appearance_text_00754b80[] = "%sBase Texture:\n";
static const char appearance_text_00754b94[] = "%sDetail Texture:\n";
static const char appearance_text_00754ba8[] = "%sLight Map:\n";
static const char appearance_text_00754bb8[] = "%sBump Map:\n";
static const char appearance_text_00754bc8[] = "%sEnvironment Map:\n";
static const char appearance_text_00754bdc[] = "%sSpecular Map:\n";
static const char appearance_text_00754bf0[] = "%sMorph Texture:\n";
static const char appearance_text_00754c04[] = "%sambient = %f, %f, %f\n";
static const char appearance_text_00754c1c[] = "%sdiffuse = %f, %f, %f\n";
static const char appearance_text_00754c34[] = "%sspecular = %f, %f, %f\n";
static const char appearance_text_00754c50[] = "%sshinyness = %f\n";
static const char appearance_text_00754c64[] = "%sreflectivity = %f\n";
static const char appearance_text_00754c7c[] = "%sopacity = %f\n";
static const char appearance_text_00754c8c[] = "%senvmap_index = %f\n";
static const char appearance_text_00754ca4[] = "%sforced_bumpmap = %d\n";
static const char appearance_text_00754cbc[] = "%sEMBM_TexCoordScale = %f\n";
static const char appearance_text_00754cd8[] = "%sEMBM_NormalScale = %f\n";
static const char appearance_text_00754cf4[] = "%sEMBM_LuminosityScale = %f\n";

// NR2003.exe 0x005df260. See docs/graphics.md.
__declspec(naked) void __fastcall describe_appearance_005df260(void*, void*, void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0fffffff8h
        SUB ESP,08h
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [EBP + 08h]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d8b90
        MOV EAX,dword ptr [ESI + 0ch]
        TEST EAX,EAX
        JZ loc_005df29c
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754b80
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 0ch]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df29c:
        MOV EAX,dword ptr [ESI + 010h]
        TEST EAX,EAX
        JZ loc_005df2bd
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754b94
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 010h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df2bd:
        MOV EAX,dword ptr [ESI + 014h]
        TEST EAX,EAX
        JZ loc_005df2de
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754ba8
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 014h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df2de:
        MOV EAX,dword ptr [ESI + 018h]
        TEST EAX,EAX
        JZ loc_005df2ff
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754bb8
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 018h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df2ff:
        MOV EAX,dword ptr [ESI + 01ch]
        TEST EAX,EAX
        JZ loc_005df320
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754bc8
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 01ch]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df320:
        MOV EAX,dword ptr [ESI + 020h]
        TEST EAX,EAX
        JZ loc_005df341
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754bdc
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 020h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df341:
        MOV EAX,dword ptr [ESI + 024h]
        TEST EAX,EAX
        JZ loc_005df362
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754bf0
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 024h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df362:
        MOV EAX,dword ptr [ESI + 03ch]
        MOV ECX,dword ptr [ESI + 038h]
        MOV EDX,dword ptr [ESI + 034h]
        PUSH EAX
        MOV EAX,dword ptr [ESI + 030h]
        PUSH ECX
        MOV ECX,dword ptr [ESI + 02ch]
        PUSH EDX
        MOV EDX,dword ptr [ESI + 028h]
        PUSH EAX
        ADD EDI,04h
        PUSH ECX
        PUSH EDX
        PUSH EDI
        PUSH offset appearance_text_00754c04
        CALL renderer_diagnostic_006c75a5
        MOV EAX,dword ptr [ESI + 054h]
        MOV ECX,dword ptr [ESI + 050h]
        MOV EDX,dword ptr [ESI + 04ch]
        PUSH EAX
        MOV EAX,dword ptr [ESI + 048h]
        PUSH ECX
        MOV ECX,dword ptr [ESI + 044h]
        PUSH EDX
        MOV EDX,dword ptr [ESI + 040h]
        PUSH EAX
        PUSH ECX
        PUSH EDX
        PUSH EDI
        PUSH offset appearance_text_00754c1c
        CALL renderer_diagnostic_006c75a5
        MOV EAX,dword ptr [ESI + 06ch]
        MOV ECX,dword ptr [ESI + 068h]
        MOV EDX,dword ptr [ESI + 064h]
        ADD ESP,040h
        PUSH EAX
        MOV EAX,dword ptr [ESI + 060h]
        PUSH ECX
        MOV ECX,dword ptr [ESI + 05ch]
        PUSH EDX
        MOV EDX,dword ptr [ESI + 058h]
        PUSH EAX
        PUSH ECX
        PUSH EDX
        PUSH EDI
        PUSH offset appearance_text_00754c34
        CALL renderer_diagnostic_006c75a5
        MOV EAX,dword ptr [ESI + 074h]
        MOV ECX,dword ptr [ESI + 070h]
        PUSH EAX
        PUSH ECX
        PUSH EDI
        PUSH offset appearance_text_00754c50
        CALL renderer_diagnostic_006c75a5
        MOV EDX,dword ptr [ESI + 07ch]
        MOV EAX,dword ptr [ESI + 078h]
        PUSH EDX
        PUSH EAX
        PUSH EDI
        PUSH offset appearance_text_00754c64
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 084h]
        MOV EDX,dword ptr [ESI + 080h]
        ADD ESP,040h
        PUSH ECX
        PUSH EDX
        PUSH EDI
        PUSH offset appearance_text_00754c7c
        CALL renderer_diagnostic_006c75a5
        MOV EAX,dword ptr [ESI + 08ch]
        PUSH EAX
        PUSH EDI
        PUSH offset appearance_text_00754c8c
        CALL renderer_diagnostic_006c75a5
        XOR ECX,ECX
        MOV CL,byte ptr [ESI + 09ch]
        PUSH ECX
        PUSH EDI
        PUSH offset appearance_text_00754ca4
        CALL renderer_diagnostic_006c75a5
        FLD float ptr [ESI + 090h]
        FSTP double ptr [ESP + 020h]
        ADD ESP,020h
        PUSH EDI
        PUSH offset appearance_text_00754cbc
        CALL renderer_diagnostic_006c75a5
        FLD float ptr [ESI + 094h]
        ADD ESP,08h
        FSTP double ptr [ESP]
        PUSH EDI
        PUSH offset appearance_text_00754cd8
        CALL renderer_diagnostic_006c75a5
        FLD float ptr [ESI + 098h]
        ADD ESP,08h
        FSTP double ptr [ESP]
        PUSH EDI
        PUSH offset appearance_text_00754cf4
        CALL renderer_diagnostic_006c75a5
        ADD ESP,010h
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d8be0
        POP EDI
        POP ESI
        MOV ESP,EBP
        POP EBP
        RET 04h
    }
}

// Main 005DF4A0..005DF52B, 140 bytes. Keep both callback result words and the outgoing EDX chain.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall query_appearance_005df4a0(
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
    for (std::uint32_t index = 0; result == 0 && index != 7; ++index) {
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

// Main 005DF530..005DF57F, 80 bytes. Reuse a graph entry or register a successful appearance copy.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall copy_appearance_graph_005df530(void* object, void* inherited_edx, void* context) {
    using Lookup = void* (__fastcall*)(void*, void*, void*);
    using Insert = void (__fastcall*)(void*, void*, void*, void*);
    auto* const graph = context;
    const auto lookup_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto lookup = reinterpret_cast<Lookup>(reinterpret_cast<volatile std::uint32_t*>(lookup_table)[3]);
    if (auto* const existing = lookup(graph, inherited_edx, object)) return existing;
    auto* const copy = create_appearance_005d8770();
    if (copy == nullptr) return nullptr;
    if (!copy_appearance_data_005df0b0(object, nullptr, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    const auto insert_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto insert = reinterpret_cast<Insert>(reinterpret_cast<volatile std::uint32_t*>(insert_table)[2]);
    insert(graph, reinterpret_cast<void*>(insert_table), object, copy);
    return copy;
}
#pragma optimize("", on)

// NR2003.exe 0x005df0b0. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_appearance_data_005df0b0(void*, void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 08h]
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0ch]
        PUSH EAX
        PUSH EBP
        MOV EBX,ECX
        CALL copy_renderer_object_data_005d8cf0
        TEST AL,AL
        MOV byte ptr [ESP + 0ch],AL
        JZ loc_005df252
        PUSH ESI
        PUSH EDI
        LEA ESI,[EBX + 028h]
        LEA EDI,[EBP + 028h]
        MOV ECX,06h
        rep movsd
        LEA ESI,[EBX + 040h]
        LEA EDI,[EBP + 040h]
        MOV ECX,06h
        rep movsd
        LEA ESI,[EBX + 058h]
        LEA EDI,[EBP + 058h]
        MOV ECX,06h
        rep movsd
        MOV ECX,dword ptr [EBX + 070h]
        MOV ESI,dword ptr [ESP + 018h]
        MOV dword ptr [EBP + 070h],ECX
        MOV EDX,dword ptr [EBX + 074h]
        MOV dword ptr [EBP + 074h],EDX
        MOV EAX,dword ptr [EBX + 078h]
        MOV dword ptr [EBP + 078h],EAX
        MOV ECX,dword ptr [EBX + 07ch]
        MOV dword ptr [EBP + 07ch],ECX
        MOV EDX,dword ptr [EBX + 080h]
        MOV dword ptr [EBP + 080h],EDX
        MOV EAX,dword ptr [EBX + 084h]
        MOV dword ptr [EBP + 084h],EAX
        MOV ECX,dword ptr [EBX + 088h]
        MOV dword ptr [EBP + 088h],ECX
        MOV ECX,dword ptr [EBX + 0ch]
        TEST ECX,ECX
        JZ loc_005df150
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 0ch],EAX
        JNZ loc_005df150
        MOV byte ptr [ESP + 014h],AL
    loc_005df150:
        MOV ECX,dword ptr [EBX + 010h]
        TEST ECX,ECX
        JZ loc_005df170
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df170
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 010h],EAX
        JNZ loc_005df170
        MOV byte ptr [ESP + 014h],AL
    loc_005df170:
        MOV ECX,dword ptr [EBX + 014h]
        TEST ECX,ECX
        JZ loc_005df190
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df190
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 014h],EAX
        JNZ loc_005df190
        MOV byte ptr [ESP + 014h],AL
    loc_005df190:
        MOV ECX,dword ptr [EBX + 018h]
        TEST ECX,ECX
        JZ loc_005df1b0
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df1b0
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 018h],EAX
        JNZ loc_005df1b0
        MOV byte ptr [ESP + 014h],AL
    loc_005df1b0:
        MOV ECX,dword ptr [EBX + 01ch]
        TEST ECX,ECX
        JZ loc_005df1d0
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df1d0
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 01ch],EAX
        JNZ loc_005df1d0
        MOV byte ptr [ESP + 014h],AL
    loc_005df1d0:
        MOV ECX,dword ptr [EBX + 020h]
        TEST ECX,ECX
        JZ loc_005df1f0
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df1f0
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 020h],EAX
        JNZ loc_005df1f0
        MOV byte ptr [ESP + 014h],AL
    loc_005df1f0:
        MOV ECX,dword ptr [EBX + 024h]
        TEST ECX,ECX
        JZ loc_005df210
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df210
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 024h],EAX
        JNZ loc_005df210
        MOV byte ptr [ESP + 014h],AL
    loc_005df210:
        MOV EAX,dword ptr [EBX + 08ch]
        POP EDI
        MOV dword ptr [EBP + 08ch],EAX
        MOV ECX,dword ptr [EBX + 090h]
        MOV dword ptr [EBP + 090h],ECX
        MOV EDX,dword ptr [EBX + 094h]
        MOV dword ptr [EBP + 094h],EDX
        MOV EAX,dword ptr [EBX + 098h]
        MOV dword ptr [EBP + 098h],EAX
        MOV CL,byte ptr [EBX + 09ch]
        MOV AL,byte ptr [ESP + 010h]
        MOV byte ptr [EBP + 09ch],CL
        POP ESI
    loc_005df252:
        POP EBP
        POP EBX
        RET 08h
    }
}

}
