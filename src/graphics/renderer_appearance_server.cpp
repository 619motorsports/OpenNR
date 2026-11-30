#include "physics/track_model_descriptor_startup.h"
#include "renderer_clone_methods.h"
#include "runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86) ||                                 \
    !defined(NR2003_SERVER_FOREGROUND)
#error Server AppearanceDescriptor requires the Server Win32 MSVC ABI.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];

using Word = std::uint32_t;
// i386 MS ABI: low word in EAX, high word in EDX. Query/clone still have
// a single logical result in EAX; the high word carries the actual callback
// EDX.
using AppearanceRegisters = std::uint64_t;

Word __fastcall archive_appearance_005e2900(void *, void *, Archive *);
AppearanceRegisters __fastcall initialize_appearance_005de840(void *);
void __fastcall dispose_appearance_005deb50(void *);
void *__cdecl create_appearance_005d8280();
const char *__fastcall appearance_name_005e3eb0(void *);
void *__fastcall destroy_appearance_005e3ec0(void *, void *, Word);
void __fastcall describe_appearance_005ded70(void *, void *, void *);
AppearanceRegisters __fastcall query_appearance_005defb0(void *, void *,
                                                         void *);
AppearanceRegisters __fastcall copy_appearance_data_005debc0(void *, void *,
                                                             void *, void *);
AppearanceRegisters __fastcall copy_appearance_graph_005df040(void *, void *,
                                                              void *);

struct AppearanceMethods {
  decltype(&archive_appearance_005e2900) archive;
  decltype(&appearance_name_005e3eb0) name;
  decltype(&destroy_appearance_005e3ec0) destroy;
  decltype(&describe_appearance_005ded70) describe;
  decltype(&query_appearance_005defb0) query;
  decltype(&copy_appearance_graph_005df040) clone;
};
static_assert(sizeof(AppearanceMethods) == 0x18);
static_assert(offsetof(AppearanceMethods, name) == 0x04);
static_assert(offsetof(AppearanceMethods, destroy) == 0x08);
static_assert(offsetof(AppearanceMethods, describe) == 0x0c);
static_assert(offsetof(AppearanceMethods, query) == 0x10);
static_assert(offsetof(AppearanceMethods, clone) == 0x14);
extern const AppearanceMethods appearance_table_006f78e8;

namespace {

char registration_name_007538d4[] = "AppearanceDescriptor";
char method_name_007541c4[] = "AppearanceDescriptor";
constexpr const char *child_formats[] = {
    "%sBase Texture:\n",  "%sDetail Texture:\n",  "%sLight Map:\n",
    "%sBump Map:\n",      "%sEnvironment Map:\n", "%sSpecular Map:\n",
    "%sMorph Texture:\n",
};
const char opacity_format_00753ce4[] = "%sopacity = %f\n";
const char environment_format_00753cf4[] = "%senvmap_index = %f\n";

#pragma pack(push, 1)
struct AppearanceDescriptor {
  const AppearanceMethods *table;
  Word references;
  char *name;
  PersistentObject *textures[7];
  Word colours[3][6]; // three little-endian double triples
  Word material[7];   // shininess, reflectivity, opacity, and +88h
  Word environment_index;
  Word embm[3]; // three native float bit patterns
  std::uint8_t forced_bumpmap;
};
#pragma pack(pop)
static_assert(sizeof(AppearanceDescriptor) == 0x9d);
static_assert(offsetof(AppearanceDescriptor, references) == 0x04);
static_assert(offsetof(AppearanceDescriptor, name) == 0x08);
static_assert(offsetof(AppearanceDescriptor, textures) == 0x0c);
static_assert(offsetof(AppearanceDescriptor, colours) == 0x28);
static_assert(offsetof(AppearanceDescriptor, material) == 0x70);
static_assert(offsetof(AppearanceDescriptor, environment_index) == 0x8c);
static_assert(offsetof(AppearanceDescriptor, embm) == 0x90);
static_assert(offsetof(AppearanceDescriptor, forced_bumpmap) == 0x9c);

using Table = const void *const *;
Table methods(void *object) { return *static_cast<Table volatile *>(object); }

using GraphMethod = AppearanceRegisters(__fastcall *)(void *, const void *,
                                                      void *);
using DescribeChild = void(__fastcall *)(void *, Table, void *);

Word eax_word(AppearanceRegisters regs) { return static_cast<Word>(regs); }
Word edx_word(AppearanceRegisters regs) {
  return static_cast<Word>(regs >> 32);
}
AppearanceRegisters make_pair(Word low, Word high) {
  return (static_cast<AppearanceRegisters>(high) << 32) | low;
}
Word address(const void *pointer) { return reinterpret_cast<Word>(pointer); }

// Table dispatch through EAX must not replace the caller's EDX.
template <unsigned Slot>
__declspec(naked) AppearanceRegisters __fastcall call_graph_slot(void *, void *,
                                                                 void *) {
  enum { displacement = Slot * sizeof(void *) };
  __asm {
        mov eax, [ecx]
        jmp dword ptr [eax + displacement]
  }
}

// The renderer base copies the graph carrier into AL on the unnamed path.
__declspec(naked) AppearanceRegisters __fastcall
copy_appearance_base(void *, void *, void *, void *) {
  __asm {
        mov eax, [esp + 8]
        jmp copy_renderer_object_data_005d8800
  }
}

AppearanceRegisters diagnostic_double_words(const volatile Word *words) {
  const Word high = words[1];
  return make_pair(words[0], high);
}

void describe_colour(const char *format, const char *indent,
                     const volatile Word *words) {
  const auto blue = diagnostic_double_words(words + 4);
  const auto green = diagnostic_double_words(words + 2);
  const auto red = diagnostic_double_words(words);
  renderer_diagnostic_006c70b5(format, indent, red, green, blue);
}

float embm_value(Word bits) {
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

} // namespace

const AppearanceMethods appearance_table_006f78e8{
    archive_appearance_005e2900, appearance_name_005e3eb0,
    destroy_appearance_005e3ec0, describe_appearance_005ded70,
    query_appearance_005defb0,   copy_appearance_graph_005df040,
};

AppearanceRegisters __fastcall initialize_appearance_005de840(void *object) {
  initialize_renderer_object_005d8710(object);
  auto *const appearance = static_cast<volatile AppearanceDescriptor *>(object);
  for (auto &scale : appearance->embm)
    scale = 0x3f800000u;
  for (auto &texture : appearance->textures)
    texture = nullptr;
  for (unsigned i = 0; i != 5; ++i)
    appearance->material[i] = 0;
  appearance->material[5] = 0x3ff00000u;
  appearance->material[6] = 0;
  appearance->environment_index = 0xffffffffu;
  appearance->forced_bumpmap = 0;
  appearance->table = &appearance_table_006f78e8;
  for (unsigned i = 0; i != 6; i += 2) {
    for (auto &colour : appearance->colours) {
      colour[i] = 0;
      colour[i + 1] = 0;
    }
  }
  return make_pair(address(object), address(object));
}

// 005D8280. The allocator uses the saved ECX word. Keep the returned EDX
// on failure and the constructor's EDX on success for the clone path.
__declspec(naked) void *__cdecl create_appearance_005d8280() {
  __asm {
        push ecx
        lea eax, [esp]
        push 09Dh
        push eax
        call _memAlloc
        add esp, 8
        test eax, eax
        jz no_appearance
        mov ecx, [esp]
        test ecx, ecx
        jz no_appearance
        call initialize_appearance_005de840
        test eax, eax
        jz done
        inc dword ptr [eax + 4]
    done:
        pop ecx
        ret
    no_appearance:
        xor eax, eax
        pop ecx
        ret
  }
}

__declspec(noinline) PersistentLoadingInfo **__cdecl
initialize_appearance_registration_005d82d0() {
  auto *const entry =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f5d938u - 0x00760000u));
  entry->name = registration_name_007538d4;
  entry->factory = create_appearance_005d8280;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  entry->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(entry);
  return head;
}

__declspec(naked) void __cdecl cpp_initializer_005d82c0() {
  __asm { jmp initialize_appearance_registration_005d82d0 }
}

const char *__fastcall appearance_name_005e3eb0(void *) {
  return method_name_007541c4;
}

__declspec(noinline) void __fastcall dispose_appearance_005deb50(void *object) {
  auto *const appearance = static_cast<volatile AppearanceDescriptor *>(object);
  auto *const first = appearance->textures[0];
  appearance->table = &appearance_table_006f78e8;
  PersistentObject::release(first);
  for (unsigned i = 1; i != 7; ++i)
    PersistentObject::release(appearance->textures[i]);
  for (auto &texture : appearance->textures)
    texture = nullptr;
  dispose_renderer_object_005d8730(object);
}

void *__fastcall destroy_appearance_005e3ec0(void *object, void *,
                                             volatile Word flags) {
  dispose_appearance_005deb50(object);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

void __fastcall describe_appearance_005ded70(void *object, void *edx,
                                             void *context) {
  void *volatile scope;
  begin_renderer_description_005d86a0(const_cast<void **>(&scope), edx, context,
                                      object);
  const auto *const appearance =
      static_cast<const volatile AppearanceDescriptor *>(object);
  const auto *const indent = static_cast<const char *>(context) + 4;
  for (unsigned i = 0; i != 7; ++i) {
    if (!appearance->textures[i])
      continue;
    renderer_diagnostic_006c70b5(child_formats[i], indent);
    auto *const child = appearance->textures[i];
    const auto table = methods(child);
    reinterpret_cast<DescribeChild>(table[3])(child, table, context);
  }
  const auto *const ambient = appearance->colours[0];
  const auto *const diffuse = appearance->colours[1];
  const auto *const specular = appearance->colours[2];
  const auto *const material = appearance->material;
  describe_colour("%sambient = %f, %f, %f\n", indent, ambient);
  describe_colour("%sdiffuse = %f, %f, %f\n", indent, diffuse);
  describe_colour("%sspecular = %f, %f, %f\n", indent, specular);
  renderer_diagnostic_006c70b5("%sshinyness = %f\n", indent,
                               diagnostic_double_words(material));
  renderer_diagnostic_006c70b5("%sreflectivity = %f\n", indent,
                               diagnostic_double_words(material + 2));
  renderer_diagnostic_006c70b5(opacity_format_00753ce4, indent,
                               diagnostic_double_words(material + 4));
  // Stock pushes only the index word: its %f also reads the preceding format
  // pointer.
  renderer_diagnostic_006c70b5(environment_format_00753cf4, indent,
                               make_pair(appearance->environment_index,
                                         address(opacity_format_00753ce4)));
  renderer_diagnostic_006c70b5("%sforced_bumpmap = %d\n", indent,
                               static_cast<int>(appearance->forced_bumpmap));
  renderer_diagnostic_006c70b5(
      "%sEMBM_TexCoordScale = %f\n", indent,
      static_cast<double>(embm_value(appearance->embm[0])));
  renderer_diagnostic_006c70b5(
      "%sEMBM_NormalScale = %f\n", indent,
      static_cast<double>(embm_value(appearance->embm[1])));
  renderer_diagnostic_006c70b5(
      "%sEMBM_LuminosityScale = %f\n", indent,
      static_cast<double>(embm_value(appearance->embm[2])));
  end_renderer_description_005d86f0(const_cast<void **>(&scope));
}

AppearanceRegisters __fastcall
query_appearance_005defb0(void *object, void *edx, void *graph) {
  const auto *const appearance =
      static_cast<const volatile AppearanceDescriptor *>(object);
  auto result = call_graph_slot<2>(graph, edx, object);
  for (unsigned i = 0; !eax_word(result) && i != 7; ++i) {
    auto *const child = appearance->textures[i];
    if (!child)
      continue;
    if ((i & 1u) != 0) {
      result = call_graph_slot<4>(
          child, reinterpret_cast<void *>(edx_word(result)), graph);
    } else {
      const auto table = methods(child);
      result = reinterpret_cast<GraphMethod>(table[4])(child, table, graph);
    }
  }
  return result;
}

__declspec(noinline) AppearanceRegisters __fastcall
copy_appearance_data_005debc0(void *source, void *edx, void *destination,
                              void *graph) {
  // Save the pointer before replacing its incoming low byte with AL.
  void *const captured_destination = destination;
  auto *const copied = reinterpret_cast<volatile std::uint8_t *>(&destination);
  const auto base_copy = copy_appearance_base(source, edx, destination, graph);
  const auto base_status = static_cast<std::uint8_t>(base_copy);
  *copied = base_status;
  if (!base_status)
    return base_copy;
  const auto *const input =
      static_cast<const volatile AppearanceDescriptor *>(source);
  auto *const output =
      static_cast<volatile AppearanceDescriptor *>(captured_destination);
  for (unsigned colour = 0; colour != 3; ++colour) {
    auto *const to = const_cast<Word *>(output->colours[colour]);
    const auto *const from = const_cast<const Word *>(input->colours[colour]);
    __movsd(reinterpret_cast<unsigned long *>(to),
            reinterpret_cast<const unsigned long *>(from), 6);
  }

  const Word shininess_low = input->material[0];
  void *const saved_graph = static_cast<void *volatile &>(graph);
  output->material[0] = shininess_low;

  Word live_edx = 0;
  for (unsigned i = 1; i != 7; ++i) {
    const Word value = input->material[i];
    if (i == 4)
      live_edx =
          value; // MOV EDX,[source+80h], then no EDX write before child 0.
    output->material[i] = value;
  }
  for (unsigned i = 0; i != 7; ++i) {
    auto *const child = input->textures[i];
    if (!child || (i != 0 && !*copied))
      continue;
    AppearanceRegisters result;
    if ((i & 1u) != 0) {
      result = call_graph_slot<5>(child, reinterpret_cast<void *>(live_edx),
                                  saved_graph);
    } else {
      const auto table = methods(child);
      result =
          reinterpret_cast<GraphMethod>(table[5])(child, table, saved_graph);
    }
    live_edx = edx_word(result);
    auto *const clone = reinterpret_cast<PersistentObject *>(eax_word(result));
    output->textures[i] = clone;
    if (!clone)
      *copied = 0;
  }
  output->environment_index = input->environment_index;
  output->embm[0] = input->embm[0];
  const Word normal_scale = input->embm[1];
  output->embm[1] = normal_scale;
  const Word luminosity = input->embm[2];
  output->embm[2] = luminosity;
  const auto forced_bumpmap = input->forced_bumpmap;
  const auto status = *copied;
  output->forced_bumpmap = forced_bumpmap;
  return make_pair((luminosity & ~0xffu) | status, normal_scale);
}

// Preserve lookup ECX/EDX into the factory, factory EDX into copy, and
// the last callback's EDX alongside the EAX result.
__declspec(naked) AppearanceRegisters __fastcall
copy_appearance_graph_005df040(void *, void *, void *) {
  __asm {
        push ebx
        push esi
        mov esi, [esp + 0Ch]
        mov ebx, ecx
        push ebx
        mov ecx, esi
        mov eax, [esi]
        call dword ptr [eax + 0Ch]
        test eax, eax
        jnz lookup_hit
        push edi
        call create_appearance_005d8280
        mov edi, eax
        test edi, edi
        jz return_copy
        push esi
        push edi
        mov ecx, ebx
        call copy_appearance_data_005debc0
        test al, al
        push edi
        jnz publish
        call PersistentObject::release
        add esp, 4
        xor edi, edi
        jmp return_copy
    publish:
        mov edx, [esi]
        push ebx
        mov ecx, esi
        call dword ptr [edx + 8]
    return_copy:
        mov eax, edi
        pop edi
    lookup_hit:
        pop esi
        pop ebx
        ret 4
  }
}

} // namespace nr2003::server
#pragma runtime_checks("", restore)
