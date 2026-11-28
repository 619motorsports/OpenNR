#include "renderer_clone_methods.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

extern const void* const persistent_object_table_006e87e4[3];
void __cdecl pure_call_006c45d0();
// Server CRT stdout (0075BD20); not the Main formatter or host printf.
std::int32_t __cdecl renderer_diagnostic_006c70b5(const char*, ...);

namespace {
struct RendererObject {
    const void* const* table;
    std::uint32_t references;
    char* name;
};

static_assert(sizeof(RendererObject) == 0x0c);
static_assert(offsetof(RendererObject, name) == 8);

const char renderer_description_start_007539a4[] = "%s%s<%s>\n";
const char renderer_description_open_007539b0[] = "%s{\n";
const char renderer_description_close_007539b8[] = "%s}\n";
const char renderer_object_name_text_00753f1c[] = "NodeDescriptor";

const char* __fastcall renderer_object_name_005e3600(void*) {
    return renderer_object_name_text_00753f1c;
}

void* __fastcall destroy_renderer_object_005e3610(void* object, void*, std::uint32_t flags) {
    dispose_renderer_object_005d8730(object);
    if ((flags & 1u) != 0 && object != nullptr) _memFree(object);
    return object;
}

struct Description {
    std::uint32_t reserved;
    char indent[256];
    std::uint32_t count;
};
static_assert(offsetof(Description, count) == 0x104);

// Server 005ED3D0 / 005ED400.
void increase_indent(volatile Description& context) {
    auto count = context.count;
    if (count >= 255) return;
    context.indent[count] = '\t';
    count = context.count + 1u;
    context.count = count;
    context.indent[count] = '\0';
}

void decrease_indent(volatile Description& context) {
    auto count = context.count;
    if (count == 0) return;
    context.count = --count;
    context.indent[count] = '\0';
}

// Server 005D86A0 / 005D86F0. Read the saved context after each diagnostic.
void begin_description(Description* volatile* scope, Description* context, void* object, void* edx) {
    *scope = context;
    const auto* base = static_cast<const volatile RendererObject*>(object);
    const auto* table = base->table;
    const auto* name = base->name;
    using Name = const char* (__fastcall*)(void*, void*);
    const auto* type = reinterpret_cast<Name>(const_cast<void*>(table[1]))(object, edx);
    renderer_diagnostic_006c70b5(renderer_description_start_007539a4, context->indent, name, type);
    renderer_diagnostic_006c70b5(renderer_description_open_007539b0, (*scope)->indent);
    increase_indent(**scope);
}

void end_description(Description* volatile* scope) {
    decrease_indent(**scope);
    renderer_diagnostic_006c70b5(renderer_description_close_007539b8, (*scope)->indent);
}
} // namespace

// Server 006F75F4: archive, name, deleting destructor, describe, query, pure.
const void* const renderer_object_table_006f75f4[6] = {
    reinterpret_cast<const void*>(archive_renderer_object_005dfe10),
    reinterpret_cast<const void*>(renderer_object_name_005e3600),
    reinterpret_cast<const void*>(destroy_renderer_object_005e3610),
    reinterpret_cast<const void*>(describe_renderer_object_005d87d0),
    reinterpret_cast<const void*>(query_renderer_object_005d87f0),
    reinterpret_cast<const void*>(pure_call_006c45d0),
};

// Server 005D8710. Return the original object in EAX.
void* __fastcall initialize_renderer_object_005d8710(void* object) {
    auto* const base = static_cast<volatile RendererObject*>(object);
    base->references = 0;
    base->name = nullptr;
    base->table = renderer_object_table_006f75f4;
    return object;
}

// Server 005D8730. _memFree sees the base table and the still-live name home.
void __fastcall dispose_renderer_object_005d8730(void* object) {
    auto* const base = static_cast<volatile RendererObject*>(object);
    auto* const name = base->name;
    base->table = renderer_object_table_006f75f4;
    if (name != nullptr) _memFree(name);
    base->name = nullptr;
    base->table = persistent_object_table_006e87e4;
}

// Server 005D87D0. Its context argument word is also the scope home.
__declspec(noinline) void __fastcall describe_renderer_object_005d87d0(void* object, void* edx, void* context) {
    auto* const scope = reinterpret_cast<Description* volatile*>(_AddressOfReturnAddress()) + 1;
    begin_description(scope, static_cast<Description*>(context), object, edx);
    end_description(scope);
}

// Server 005D87F0.
std::uint32_t __fastcall query_renderer_object_005d87f0(void* object, void*, void* packet) {
    auto* table = *static_cast<void** volatile*>(packet);
    using Query = std::uint32_t (__fastcall*)(void*, void*, void*);
    [[clang::musttail]] return reinterpret_cast<Query>(table[2])(packet, table, object);
}

// Server 005DFE10. Archive's mode dword is intentionally unaligned.
std::uint32_t __fastcall archive_renderer_object_005dfe10(void* object, void*, Archive* archive) {
    std::uint32_t version = 1;
    if (!archive->transferBytes(&version, sizeof version)) return 0;
    const auto* const mode = reinterpret_cast<const volatile std::uint32_t*>(
        reinterpret_cast<const unsigned char*>(archive) + 5);
    if (*mode == 0 && version != 1) return 0;
    return archive->transferString(&static_cast<RendererObject*>(object)->name) != 0;
}

// Server 005D8800. Leave the destination alone when the source has no name.
bool __fastcall copy_renderer_object_data_005d8800(void* source, void*, void* destination, void*) {
    auto* origin = static_cast<volatile RendererObject*>(source);
    auto* target = static_cast<volatile RendererObject*>(destination);
    const auto* name = origin->name;
    if (!name) return true;
    auto* end = name;
    while (*end++) {}
    void* memory;
    auto* copy = _memAlloc(&memory, static_cast<unsigned long>(end - name))
        ? static_cast<char*>(memory) : nullptr;
    target->name = copy;
    if (!copy) return false;
    name = origin->name;
    while ((*copy++ = *name++) != '\0') {}
    return true;
}

}
#else
namespace nr2003::menus {

// NR2003.exe 0x005d8c00. See docs/graphics.md.
// Main child-node and vertex-list constructors keep their object live in EDX.
__declspec(naked) void __fastcall initialize_renderer_object_005d8c00(void*) {
    __asm {
        mov eax,ecx
        xor ecx,ecx
        mov dword ptr [eax + 04h],ecx
        mov dword ptr [eax + 08h],ecx
        mov dword ptr [eax],offset renderer_object_table_006f85f4
        ret
    }
}

#pragma optimize("", off)
// Main 005DE1C0..005DE1D6, 23 bytes. Clear the next reference before publishing the node base table.
__declspec(noinline) void* __fastcall initialize_renderer_node_base_005de1c0(void* object) {
    initialize_renderer_object_005d8c00(object);
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    words[0x0c / 4] = 0;
    words[0] = reinterpret_cast<std::uint32_t>(renderer_node_base_table_006f8824);
    return object;
}

// Main 005DE600..005DE619, 26 bytes. Publish the node table before clearing count and coordinates.
__declspec(noinline) void* __fastcall initialize_renderer_node_005de600(void* object) {
    initialize_renderer_node_base_005de1c0(object);
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    words[0] = reinterpret_cast<std::uint32_t>(renderer_node_table_006f8878);
    words[0x10 / 4] = 0;
    words[0x14 / 4] = 0;
    return object;
}

// Main 005DE920..005DE937, 24 bytes. Publish the clone table before clearing both references.
__declspec(noinline) void* __fastcall initialize_renderer_clone_005de920(void* object) {
    initialize_renderer_object_005d8c00(object);
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    words[0] = reinterpret_cast<std::uint32_t>(renderer_clone_table_006f88b0);
    words[0x0c / 4] = 0;
    words[0x10 / 4] = 0;
    return object;
}
#pragma optimize("", on)

// NR2003.exe 0x005d85a0. See docs/graphics.md.
__declspec(naked) void* __cdecl create_renderer_clone_node_005d85a0() {
    __asm {
        push ecx
        lea eax,[esp]
        push 018h
        push eax
        call _memAlloc
        add esp,08h
        test eax,eax
        jz loc_005d85ca
        mov ecx,dword ptr [esp]
        test ecx,ecx
        jz loc_005d85ca
        call initialize_renderer_node_005de600
        test eax,eax
        jz loc_005d85c8
        inc dword ptr [eax + 04h]
    loc_005d85c8:
        pop ecx
        ret
    loc_005d85ca:
        xor eax,eax
        pop ecx
        ret
    }
}

// Main 005DE6B0..005DE712, 99 bytes. Allocation overwrites the original count argument.
#pragma optimize("", off)
__declspec(noinline) void __fastcall set_renderer_clone_coordinates_005de6b0(void* object, void*, const void*, std::uint32_t) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* const words = static_cast<volatile Word*>(object);
    const auto previous = words[0x14 / 4];
    if (previous != 0) {
        _memFree(reinterpret_cast<void*>(previous));
        words[0x14 / 4] = 0;
    }
    const auto count = homes[1];
    words[0x10 / 4] = count;
    if (count == 0) return;
    const auto status = _memAlloc(reinterpret_cast<void**>(const_cast<Word*>(homes + 1)), count << 2u);
    const Word bytes = words[0x10 / 4] << 2u;
    const auto candidate = homes[1];
    Word destination = status != 0 ? candidate : 0;
    words[0x14 / 4] = destination;
    Word source = homes[0];
    // Keep forward word access for overlapping buffers.
    for (Word remaining = bytes >> 2u; remaining != 0; --remaining) {
        const auto value = *reinterpret_cast<const volatile Word*>(source);
        *reinterpret_cast<volatile Word*>(destination) = value;
        source += 4u;
        destination += 4u;
    }
}
#pragma optimize("", on)

}
#endif
