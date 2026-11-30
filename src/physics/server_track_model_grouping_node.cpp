#include "graphics/renderer_clone_methods.h"
#include "track_model_grouping_node.h"

#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {

void __cdecl pure_call_006c45d0();
namespace {
struct NodeMethods {
  decltype(&archive_renderer_object_005dfe10) archive;
  decltype(&renderer_object_name_005e3600) name;
  void *(__fastcall *destroy)(void *, void *, std::uint32_t);
  decltype(&describe_renderer_object_005d87d0) describe;
  decltype(&query_renderer_object_005d87f0) query;
  decltype(&pure_call_006c45d0) clone;
};
static_assert(sizeof(NodeMethods) == 0x18);
extern const NodeMethods child_node_table_006f760c;
extern const NodeMethods grouping_node_table_006f7624;

#pragma pack(push, 1)
struct ArchiveMode {
  unsigned char prefix[5];
  std::uint32_t mode;
};
#pragma pack(pop)
} // namespace

char child_node_name_text_00753f2c[20] = "ChildNodeDescriptor";
char grouping_node_name_00753f40[23] = "GroupingNodeDescriptor";

// 005D8890. Return the object in EAX and EDX.
__declspec(naked) void *__fastcall initialize_child_node_005d8890(void *) {
  __asm {
        mov edx, ecx
        call initialize_renderer_object_005d8710
        mov edx, eax
        mov dword ptr [edx], offset child_node_table_006f760c
        ret
  }
}

// 005D88A0.
void __fastcall dispose_child_node_005d88a0(void *object) {
  *static_cast<const NodeMethods *volatile *>(object) =
      &child_node_table_006f760c;
  dispose_renderer_object_005d8730(object);
}

// 005D88B0. Publish the Group table before clearing the 12 dwords.
__declspec(naked) void *__fastcall construct_grouping_node_005d88b0(void *) {
  __asm {
        push esi
        push edi
        mov esi, ecx
        call initialize_child_node_005d8890
        mov ecx, 0Ch
        xor eax, eax
        lea edi, [esi + 0Ch]
        mov dword ptr [esi], offset grouping_node_table_006f7624
        rep stosd
        mov eax, esi
        pop edi
        pop esi
        ret
  }
}

// 005D88D0.
void __fastcall dispose_grouping_node_005d88d0(void *object) {
  *static_cast<const NodeMethods *volatile *>(object) =
      &grouping_node_table_006f7624;
  dispose_child_node_005d88a0(object);
}

// 005D88E0. Test AL, but keep the complete base EAX and EDX.
__declspec(naked) bool __fastcall
copy_grouping_node_data_005d88e0(void *, void *, void *, void *) {
  __asm {
        mov eax, [esp + 8]
        push esi
        push edi
        mov edi, [esp + 0Ch]
        push eax
        push edi
        mov esi, ecx
        call copy_renderer_object_data_005d8800
        test al, al
        jz copied
        add esi, 0Ch
        add edi, 0Ch
        mov ecx, 0Ch
        rep movsd
    copied:
        pop edi
        pop esi
        ret 8
  }
}

const char *__fastcall child_node_name_005e3640(void *) {
  return child_node_name_text_00753f2c;
}

void *__fastcall destroy_child_node_005e3650(void *object, void *,
                                             volatile std::uint32_t flags) {
  dispose_child_node_005d88a0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1) && object)
    _memFree(object);
  return object;
}

const char *__fastcall grouping_node_class_005e3680(void *) {
  return grouping_node_name_00753f40;
}

void *__fastcall delete_grouping_node_005e3690(void *object, void *,
                                               volatile std::uint32_t flags) {
  dispose_grouping_node_005d88d0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1) && object)
    _memFree(object);
  return object;
}

// Each archive uses its own incoming stack word as the version home.
__declspec(noinline) std::uint32_t __fastcall
archive_child_node_005dfe70(void *object, void *edx, Archive *archive) {
  auto *const version =
      static_cast<volatile std::uint32_t *>(_AddressOfReturnAddress()) + 1;
  if (archive_renderer_object_005dfe10(object, edx, archive) != 1)
    return 0;
  *version = 1;
  if (!archive->transferBytes(const_cast<std::uint32_t *>(version), 4))
    return 0;
  const auto *const mode =
      reinterpret_cast<const volatile ArchiveMode *>(archive);
  return mode->mode != 0 || *version == 1;
}

__declspec(noinline) std::uint32_t __fastcall
archive_model_transform_005dfed0(void *object, void *edx, Archive *archive) {
  auto *const version =
      static_cast<volatile std::uint32_t *>(_AddressOfReturnAddress()) + 1;
  if (archive_child_node_005dfe70(object, edx, archive) != 1)
    return 0;
  *version = 1;
  if (!archive->transferBytes(const_cast<std::uint32_t *>(version), 4))
    return 0;
  const auto *const mode =
      reinterpret_cast<const volatile ArchiveMode *>(archive);
  if (mode->mode == 0 && *version != 1)
    return 0;
  return archive->transferBytes(static_cast<unsigned char *>(object) + 0x0c,
                                0x30) != 0;
}

namespace {
const NodeMethods child_node_table_006f760c{
    archive_child_node_005dfe70,    child_node_name_005e3640,
    destroy_child_node_005e3650,    describe_renderer_object_005d87d0,
    query_renderer_object_005d87f0, pure_call_006c45d0,
};
const NodeMethods grouping_node_table_006f7624{
    archive_model_transform_005dfed0, grouping_node_class_005e3680,
    delete_grouping_node_005e3690,    describe_renderer_object_005d87d0,
    query_renderer_object_005d87f0,   pure_call_006c45d0,
};
} // namespace
static_assert(sizeof(child_node_table_006f760c) == 0x18);
static_assert(sizeof(grouping_node_table_006f7624) == 0x18);

} // namespace nr2003::server
#pragma runtime_checks("", restore)
