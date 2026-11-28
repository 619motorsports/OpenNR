#include "renderer_clone_methods.h"
#include "main_renderer.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char renderer_description_start_0075493c[] = "%s%s<%s>\n";
static const char renderer_description_open_00754948[] = "%s{\n";
static const char renderer_description_close_00754950[] = "%s}\n";
static const char renderer_description_count_00754b68[] = "%snum_vertices = %d\n";

// Main 005D8B90..005D8BD8. Preserve the formatter's EDX across the current indent implementation.
#pragma runtime_checks("", off)
static __declspec(noinline) std::uint64_t __fastcall begin_description_registers(
    void* state, void* inherited_edx, std::uint32_t context, std::uint32_t object) {
    using Word = std::uint32_t;
    const Word address = reinterpret_cast<Word>(state);
    *reinterpret_cast<volatile Word*>(address) = context;
    const Word table = *reinterpret_cast<const volatile Word*>(object);
    const Word label = *reinterpret_cast<const volatile Word*>(object + 8u);
    const Word target = *reinterpret_cast<const volatile Word*>(table + 4u);
    using Name = void* (__fastcall*)(void*, void*);
    auto* const type = reinterpret_cast<Name>(target)(reinterpret_cast<void*>(object), inherited_edx);
    using Diagnostic = std::uint64_t (__cdecl*)(const char*, ...);
    Diagnostic volatile diagnose = reinterpret_cast<Diagnostic>(&renderer_diagnostic_006c75a5);
    diagnose(renderer_description_start_0075493c, reinterpret_cast<void*>(context + 4u), reinterpret_cast<void*>(label), type);
    const Word first = *reinterpret_cast<const volatile Word*>(address);
    union Registers {
        std::uint64_t raw;
        struct { Word eax, edx; } words;
    } result;
    result.raw = diagnose(renderer_description_open_00754948, reinterpret_cast<void*>(first + 4u));
    const Word current = *reinterpret_cast<const volatile Word*>(address);
    increase_renderer_indent_005ed8c0(reinterpret_cast<void*>(current));
    result.words.eax = address;
    return result.raw;
}

__declspec(noinline) void* __fastcall begin_renderer_description_005d8b90(void* state, void* inherited_edx, void*, void*) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = home[0];
    const Word object = home[1];
    using Begin = void* (__fastcall*)(void*, void*, Word, Word);
    // shortcut: This return carrier requires checked MSVC x86 maps; recheck compiler or flag changes.
    Begin volatile begin = reinterpret_cast<Begin>(&begin_description_registers);
    return begin(state, inherited_edx, context, object);
}
#pragma runtime_checks("", restore)

// Main 005D8BE0..005D8BFE. Reread the description state after the indent callback.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall end_renderer_description_005d8be0(void* state) {
    using Word = std::uint32_t;
    const Word address = reinterpret_cast<Word>(state);
    const Word context = *reinterpret_cast<const volatile Word*>(address);
    decrease_renderer_indent_005ed8f0(reinterpret_cast<void*>(context));
    const Word current = *reinterpret_cast<const volatile Word*>(address);
    renderer_diagnostic_006c75a5(renderer_description_close_00754950, reinterpret_cast<const char*>(current + 4u));
}
#pragma runtime_checks("", restore)

// NR2003.exe 0x005ed8c0. See docs/graphics.md.
#pragma optimize("", off)
__declspec(noinline) void __fastcall increase_renderer_indent_005ed8c0(void* object) {
    const auto address = reinterpret_cast<std::uint32_t>(object);
    auto* const count = reinterpret_cast<volatile std::uint32_t*>(address + 0x104u);
    const auto previous = *count;
    if (previous < 255u) {
        *reinterpret_cast<volatile std::uint8_t*>(address + 4u + previous) = 9;
        const auto current = *count + 1u;
        *count = current;
        *reinterpret_cast<volatile std::uint8_t*>(address + 4u + current) = 0;
    }
}

// NR2003.exe 0x005ed8f0. See docs/graphics.md.
__declspec(noinline) void __fastcall decrease_renderer_indent_005ed8f0(void* object) {
    const auto address = reinterpret_cast<std::uint32_t>(object);
    auto* const count = reinterpret_cast<volatile std::uint32_t*>(address + 0x104u);
    const auto previous = *count;
    if (previous != 0) {
        const auto current = previous - 1u;
        *count = current;
        *reinterpret_cast<volatile std::uint8_t*>(address + 4u + current) = 0;
    }
}
#pragma optimize("", on)

// Main 005D8CC0..005D8CDA. Keep the original context home as the description state.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall describe_renderer_object_005d8cc0(void* object, void* inherited_edx, void*) {
    using Word = std::uint32_t;
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = *home;
    begin_renderer_description_005d8b90(const_cast<Word*>(home), inherited_edx, reinterpret_cast<void*>(context), object);
    end_renderer_description_005d8be0(const_cast<Word*>(home));
}
#pragma runtime_checks("", restore)

// Main 005D8CE0..005D8CEE. Publish the original object home before loading the query method.
#pragma runtime_checks("", off)
__declspec(noinline) std::uint32_t __fastcall query_renderer_object_005d8ce0(void* object, void*, void*) {
    using Word = std::uint32_t;
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = *home;
    *home = reinterpret_cast<Word>(object);
    const Word table = *reinterpret_cast<const volatile Word*>(context);
    const Word target = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Query = Word (__fastcall*)(void*, void*, void*);
    return reinterpret_cast<Query>(target)(reinterpret_cast<void*>(context), reinterpret_cast<void*>(table), object);
}
#pragma runtime_checks("", restore)

// Main 005DE790..005DE7C5. Read the count after begin and retain the captured context for the diagnostic.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall describe_renderer_node_005de790(void* object, void* inherited_edx, void*) {
    using Word = std::uint32_t;
    const Word address = reinterpret_cast<Word>(object);
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = *home;
    begin_renderer_description_005d8b90(const_cast<Word*>(home), inherited_edx, reinterpret_cast<void*>(context), object);
    const Word count = *reinterpret_cast<const volatile Word*>(address + 0x10u);
    renderer_diagnostic_006c75a5(renderer_description_count_00754b68, reinterpret_cast<const char*>(context + 4u), count);
    end_renderer_description_005d8be0(const_cast<Word*>(home));
}
#pragma runtime_checks("", restore)

// NR2003.exe 0x005de7d0. See docs/graphics.md.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall copy_renderer_node_graph_005de7d0(
    void* object, void* inherited_edx, void* volatile context_home) {
    auto* const graph = context_home;
    using Lookup = std::uint64_t (__fastcall*)(void*, void*, void*);
    using Create = std::uint64_t (__fastcall*)(void*, void*);
    using Insert = void (__fastcall*)(void*, void*, void*, void*);
    union CopyPacket {
        std::uint64_t registers;
        struct { std::uint32_t eax, edx; } words;
    } packet;
    const auto lookup_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto lookup = reinterpret_cast<Lookup>(reinterpret_cast<volatile std::uint32_t*>(lookup_table)[3]);
    // shortcut: These EAX/EDX carriers require the checked MSVC x86 maps; recheck compiler and flag changes.
    packet.registers = lookup(graph, inherited_edx, object);
    if (packet.words.eax != 0) return reinterpret_cast<void*>(packet.words.eax);
    // The verified allocator overwrites the factory's initial ECX output candidate before success.
    packet.registers = reinterpret_cast<Create>(&create_renderer_clone_node_005d85a0)(
        nullptr, reinterpret_cast<void*>(packet.words.edx));
    auto* const copy = reinterpret_cast<void*>(packet.words.eax);
    if (copy == nullptr) return nullptr;
    if (!copy_renderer_node_data_005de720(object, reinterpret_cast<void*>(packet.words.edx), copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    const auto insert_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto insert = reinterpret_cast<Insert>(reinterpret_cast<volatile std::uint32_t*>(insert_table)[2]);
    insert(graph, reinterpret_cast<void*>(insert_table), object, copy);
    return copy;
}
#pragma optimize("", on)

// Main 005DE650..005DE6A1. Capture coordinates before the count gate and reload the visitor table for each packet.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall visit_renderer_node_005de650(void* object, void*, void*) {
    using Word = std::uint32_t;
    const Word address = reinterpret_cast<Word>(object);
    auto remaining = *reinterpret_cast<const volatile std::int32_t*>(address + 0x10u) / 3;
    Word coordinates = *reinterpret_cast<const volatile Word*>(address + 0x14u);
    if (remaining <= 0) return;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word visitor = *home;
    volatile Word packet[3];
    using Visit = void (__fastcall*)(void*, void*, const void*);
    do {
        packet[0] = *reinterpret_cast<const volatile Word*>(coordinates);
        packet[1] = *reinterpret_cast<const volatile Word*>(coordinates + 4u);
        const Word last = *reinterpret_cast<const volatile Word*>(coordinates + 8u);
        const Word table = *reinterpret_cast<const volatile Word*>(visitor);
        packet[2] = last;
        const Word target = *reinterpret_cast<const volatile Word*>(table);
        reinterpret_cast<Visit>(target)(reinterpret_cast<void*>(visitor), reinterpret_cast<void*>(table), const_cast<Word*>(packet));
        coordinates += 12u;
    } while (--remaining != 0);
}
#pragma runtime_checks("", restore)

// Main 005DE9D0..005DEA13. The original context home remains the live description state.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall describe_renderer_clone_005de9d0(void* object, void* inherited_edx, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(object);
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = *home;
    using Begin = std::uint64_t (__fastcall*)(void*, void*, void*, void*);
    union BeginPacket {
        std::uint64_t registers;
        struct { Word eax, edx; } words;
    } result;
    // shortcut: The checked MSVC x86 return carrier captures EDX; recheck compiler or flag changes.
    result.registers = reinterpret_cast<Begin>(&begin_renderer_description_005d8b90)(
        const_cast<Word*>(home), inherited_edx, reinterpret_cast<void*>(context), object);
    const Word child = *reinterpret_cast<const volatile Word*>(self + 0x0cu);
    using Describe = void (__fastcall*)(void*, void*, void*);
    if (child != 0) {
        const Word table = *reinterpret_cast<const volatile Word*>(child);
        const Word target = *reinterpret_cast<const volatile Word*>(table + 12u);
        reinterpret_cast<Describe>(target)(reinterpret_cast<void*>(child),
            reinterpret_cast<void*>(result.words.edx), reinterpret_cast<void*>(context));
    }
    Word node = *reinterpret_cast<const volatile Word*>(self + 0x10u);
    while (node != 0) {
        const Word table = *reinterpret_cast<const volatile Word*>(node);
        const Word target = *reinterpret_cast<const volatile Word*>(table + 12u);
        reinterpret_cast<Describe>(target)(reinterpret_cast<void*>(node), reinterpret_cast<void*>(table), reinterpret_cast<void*>(context));
        node = *reinterpret_cast<const volatile Word*>(node + 12u);
    }
    end_renderer_description_005d8be0(const_cast<Word*>(home));
}
#pragma runtime_checks("", restore)

// Main 005DEA20..005DEA63, 68 bytes. Read each next link even after a successful query.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall query_renderer_clone_005dea20(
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
    if (result == 0) {
        const auto child = input[0x0c / 4];
        if (child != 0) {
            const auto table = *reinterpret_cast<volatile std::uint32_t*>(child);
            const auto query = reinterpret_cast<Query>(reinterpret_cast<volatile std::uint32_t*>(table)[4]);
            packet.registers = query(reinterpret_cast<void*>(child), reinterpret_cast<void*>(table), graph);
            result = packet.words.eax;
            live_edx = packet.words.edx;
        }
        if (result == 0) {
            auto node = input[0x10 / 4];
            while (node != 0 && result == 0) {
                const auto table = *reinterpret_cast<volatile std::uint32_t*>(node);
                const auto query = reinterpret_cast<Query>(reinterpret_cast<volatile std::uint32_t*>(table)[4]);
                packet.registers = query(reinterpret_cast<void*>(node), reinterpret_cast<void*>(live_edx), graph);
                result = packet.words.eax;
                live_edx = packet.words.edx;
                node = *reinterpret_cast<volatile std::uint32_t*>(node + 0x0cu);
            }
        }
    }
    // shortcut: EDX depends on this compiler tail.
    // Recheck the maps after compiler or flag changes.
    packet.words.edx = live_edx;
    packet.words.eax = result;
    return static_cast<std::uint32_t>(*static_cast<volatile std::uint64_t*>(&packet.registers));
}
#pragma optimize("", on)

// NR2003.exe 0x005dea70. See docs/graphics.md.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall copy_renderer_clone_graph_005dea70(
    void* object, void* inherited_edx, void* volatile context_home) {
    auto* const graph = context_home;
    using Lookup = std::uint64_t (__fastcall*)(void*, void*, void*);
    using Create = std::uint64_t (__fastcall*)(void*, void*);
    using Insert = void (__fastcall*)(void*, void*, void*, void*);
    union CopyPacket {
        std::uint64_t registers;
        struct { std::uint32_t eax, edx; } words;
    } packet;
    const auto lookup_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto lookup = reinterpret_cast<Lookup>(reinterpret_cast<volatile std::uint32_t*>(lookup_table)[3]);
    // shortcut: These EAX/EDX carriers require the checked MSVC x86 maps; recheck compiler and flag changes.
    packet.registers = lookup(graph, inherited_edx, object);
    if (packet.words.eax != 0) return reinterpret_cast<void*>(packet.words.eax);
    // The verified allocator overwrites the factory's initial ECX output candidate before success.
    packet.registers = reinterpret_cast<Create>(&create_renderer_clone_005d8690)(
        nullptr, reinterpret_cast<void*>(packet.words.edx));
    auto* const copy = reinterpret_cast<void*>(packet.words.eax);
    if (copy == nullptr) return nullptr;
    if (!copy_renderer_clone_links_005de970(object, reinterpret_cast<void*>(packet.words.edx), copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    const auto insert_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto insert = reinterpret_cast<Insert>(reinterpret_cast<volatile std::uint32_t*>(insert_table)[2]);
    insert(graph, reinterpret_cast<void*>(insert_table), object, copy);
    return copy;
}
#pragma optimize("", on)

// NR2003.exe 0x005de970. See docs/graphics.md.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall copy_renderer_clone_links_005de970(
    void* object, void* inherited_edx, void* volatile destination_home,
    void* volatile context_home) {
    auto* const destination = destination_home;
    auto* const graph = context_home;
    auto* const input = static_cast<volatile RendererCloneObject*>(object);
    auto* const output = static_cast<volatile RendererCloneObject*>(destination);
    using CopyBase = std::uint64_t (__fastcall*)(void*, void*, void*, void*);
    union CopyPacket {
        std::uint64_t registers;
        struct { std::uint32_t eax, edx; } words;
    } packet;
    // shortcut: The checked MSVC x86 carrier captures EDX; recheck after flag or compiler changes.
    packet.registers = reinterpret_cast<CopyBase>(&copy_renderer_object_data_005d8cf0)(
        object, inherited_edx, destination, graph);
    auto copied = *reinterpret_cast<const volatile bool*>(&packet.words.eax);
    if (copied) {
        auto* const attribute = input->attribute;
        using CopyChild = void* (__fastcall*)(void*, void*, void*);
        if (attribute != nullptr) {
            auto* const table = *reinterpret_cast<void** volatile*>(attribute);
            const auto copy_attribute = reinterpret_cast<CopyChild>(
                static_cast<void* volatile*>(table)[5]);
            auto* const value = copy_attribute(attribute, reinterpret_cast<void*>(packet.words.edx), graph);
            output->attribute = value;
            if (value == nullptr) copied = false;
        }
        auto* const nodes = input->nodes;
        if (nodes != nullptr && copied) {
            auto* const table = *reinterpret_cast<void** volatile*>(nodes);
            const auto copy_nodes = reinterpret_cast<CopyChild>(
                static_cast<void* volatile*>(table)[5]);
            auto* const value = copy_nodes(nodes, table, graph);
            output->nodes = static_cast<RendererCloneNode*>(value);
            if (value == nullptr) return false;
        }
    }
    return copied;
}
#pragma optimize("", on)

// Main 005DE720..005DE782, 99 bytes. Reload coordinates after allocation and copy forward DWORDs.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall copy_renderer_node_data_005de720(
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

// NR2003.exe 0x005d8cf0. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_renderer_object_data_005d8cf0(void*, void*, void*, void*) {
    __asm {
        PUSH ECX
        PUSH EBX
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        MOV BL,01h
        MOV EDI,dword ptr [ESI + 08h]
        TEST EDI,EDI
        JZ loc_005d8d38
        OR ECX,0ffffffffh
        XOR EAX,EAX
        repne scasb
        NOT ECX
        LEA EAX,[ESP + 0ch]
        PUSH ECX
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 014h]
        MOV ECX,dword ptr [ESP + 01ch]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 08h],EAX
        JZ loc_005d8d41
        MOV EDX,dword ptr [ESI + 08h]
    loc_005d8d2e:
        MOV CL,byte ptr [EDX]
        INC EDX
        MOV byte ptr [EAX],CL
        INC EAX
        TEST CL,CL
        JNZ loc_005d8d2e
    loc_005d8d38:
        POP EDI
        MOV AL,BL
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005d8d41:
        POP EDI
        POP ESI
        XOR AL,AL
        POP EBX
        POP ECX
        RET 08h
    }
}

// NR2003.exe 0x005de240. See docs/graphics.md.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall copy_renderer_node_links_005de240(
    void* object, void* inherited_edx, void* volatile destination_home,
    void* volatile context_home) {
    auto* const destination = destination_home;
    auto* const graph = context_home;
    auto* const input = static_cast<volatile RendererCloneNode*>(object);
    auto* const output = static_cast<volatile RendererCloneNode*>(destination);
    using CopyBase = std::uint64_t (__fastcall*)(void*, void*, void*, void*);
    union CopyPacket {
        std::uint64_t registers;
        struct { std::uint32_t eax, edx; } words;
    } packet;
    // shortcut: The checked MSVC x86 carrier captures EDX; recheck after flag or compiler changes.
    packet.registers = reinterpret_cast<CopyBase>(&copy_renderer_object_data_005d8cf0)(
        object, inherited_edx, destination, graph);
    const auto copied = *reinterpret_cast<const volatile bool*>(&packet.words.eax);
    if (copied) {
        auto* const child = input->next;
        if (child != nullptr) {
            auto* const table = *reinterpret_cast<void** volatile*>(child);
            using CopyChild = void* (__fastcall*)(void*, void*, void*);
            const auto copy_child = reinterpret_cast<CopyChild>(
                static_cast<void* volatile*>(table)[5]);
            auto* const value = copy_child(child, reinterpret_cast<void*>(packet.words.edx), graph);
            output->next = static_cast<RendererCloneNode*>(value);
            if (value == nullptr) return false;
        }
    }
    return copied;
}
#pragma optimize("", on)

// Main 005DE1E0..005DE203, 36 bytes. Reuse the incoming count home as the allocation output.
#pragma optimize("", off)
__declspec(noinline) void* __cdecl allocate_renderer_coordinates_005de1e0(std::uint32_t) {
    auto* const home = static_cast<std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto count = *static_cast<volatile std::uint32_t*>(home);
    const auto status = _memAlloc(reinterpret_cast<void**>(home), count * 4u);
    const auto output = *static_cast<volatile std::uint32_t*>(home);
    return status != 0 ? reinterpret_cast<void*>(output) : nullptr;
}
#pragma optimize("", on)

}
