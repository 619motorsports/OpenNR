#include "graphics/renderer_clone_methods.h"
#include "track_model_descriptor_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "track_model_grouping_node.h"
#else
#include "graphics/renderer_shape.h"
#endif

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Light descriptors require the Win32 MSVC ABI.
#endif

#pragma runtime_checks("", off)

#if defined(NR2003_SERVER_FOREGROUND)
#define POINT_CREATE create_point_light_005d8370
#define POINT_CONSTRUCT construct_point_light_005df3d0
#define POINT_DISPOSE dispose_point_light_005df420
#define POINT_COPY copy_point_light_005df430
#define POINT_ARCHIVE archive_point_light_005e2b40
#define POINT_NAME point_light_class_name_005e3f70
#define POINT_DELETE delete_point_light_005e3f80
#define POINT_DESCRIBE describe_point_light_005df4b0
#define POINT_CLONE clone_point_light_005df550
#define POINT_REGISTER register_point_light_005d83b0
#define POINT_METHODS point_light_methods_006f7930
#define POINT_REG_TEXT point_light_registration_name_007538fc
#define POINT_NAME_TEXT point_light_method_name_00754204
#define POINT_VECTOR_TEXT point_light_position_format_00753dc4
#define POINT_DIFFUSE_TEXT point_light_diffuse_format_00753ddc
#define POINT_AMBIENT_TEXT point_light_ambient_format_00753df4

#define INFINITE_CREATE create_infinite_light_005d83e0
#define INFINITE_CONSTRUCT construct_infinite_light_005df210
#define INFINITE_DISPOSE dispose_infinite_light_005df260
#define INFINITE_COPY copy_infinite_light_005df270
#define INFINITE_ARCHIVE archive_infinite_light_005e2cc0
#define INFINITE_NAME infinite_light_class_name_005e3f30
#define INFINITE_DELETE delete_infinite_light_005e3f40
#define INFINITE_DESCRIBE describe_infinite_light_005df2e0
#define INFINITE_CLONE clone_infinite_light_005df380
#define INFINITE_REGISTER register_infinite_light_005d8420
#define INFINITE_METHODS infinite_light_methods_006f7918
#define INFINITE_REG_TEXT infinite_light_registration_name_00753914
#define INFINITE_NAME_TEXT infinite_light_method_name_007541ec
#define INFINITE_VECTOR_TEXT infinite_light_direction_format_00753d7c
#define INFINITE_DIFFUSE_TEXT infinite_light_diffuse_format_00753d94
#define INFINITE_AMBIENT_TEXT infinite_light_ambient_format_00753dac

#define LIGHT_CHILD_CONSTRUCT initialize_child_node_005d8890
#define LIGHT_CHILD_DISPOSE dispose_child_node_005d88a0
#define LIGHT_CHILD_ARCHIVE archive_child_node_005dfe70
#define LIGHT_BASE_COPY copy_renderer_object_data_005d8800
#define LIGHT_QUERY query_renderer_object_005d87f0
#define LIGHT_SCOPE_BEGIN begin_renderer_description_005d86a0
#define LIGHT_SCOPE_END end_renderer_description_005d86f0
#define LIGHT_DIAGNOSTIC renderer_diagnostic_006c70b5
#define LIGHT_ZERO server_zero_state_00760000

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
constexpr auto point_record_offset = 0x00f6d378u - 0x00760000u;
constexpr auto infinite_record_offset = 0x00f5d914u - 0x00760000u;
} // namespace
#else
#define POINT_CREATE create_point_light_005d8860
#define POINT_CONSTRUCT construct_point_light_005df8c0
#define POINT_DISPOSE dispose_point_light_005df910
#define POINT_COPY copy_point_light_005df920
#define POINT_ARCHIVE archive_point_light_005e3030
#define POINT_NAME point_light_class_name_005e4460
#define POINT_DELETE delete_point_light_005e4470
#define POINT_DESCRIBE describe_point_light_005df9a0
#define POINT_CLONE clone_point_light_005dfa40
#define POINT_REGISTER register_point_light_005d88a0
#define POINT_METHODS point_light_methods_006f8930
#define POINT_REG_TEXT point_light_registration_name_00754894
#define POINT_NAME_TEXT point_light_method_name_0075519c
#define POINT_VECTOR_TEXT point_light_position_format_00754d5c
#define POINT_DIFFUSE_TEXT point_light_diffuse_format_00754d74
#define POINT_AMBIENT_TEXT point_light_ambient_format_00754d8c

#define INFINITE_CREATE create_infinite_light_005d88d0
#define INFINITE_CONSTRUCT construct_infinite_light_005df700
#define INFINITE_DISPOSE dispose_infinite_light_005df750
#define INFINITE_COPY copy_infinite_light_005df760
#define INFINITE_ARCHIVE archive_infinite_light_005e31b0
#define INFINITE_NAME infinite_light_class_name_005e4420
#define INFINITE_DELETE delete_infinite_light_005e4430
#define INFINITE_DESCRIBE describe_infinite_light_005df7d0
#define INFINITE_CLONE clone_infinite_light_005df870
#define INFINITE_REGISTER register_infinite_light_005d8910
#define INFINITE_METHODS infinite_light_methods_006f8918
#define INFINITE_REG_TEXT infinite_light_registration_name_007548ac
#define INFINITE_NAME_TEXT infinite_light_method_name_00755184
#define INFINITE_VECTOR_TEXT infinite_light_direction_format_00754d14
#define INFINITE_DIFFUSE_TEXT infinite_light_diffuse_format_00754d2c
#define INFINITE_AMBIENT_TEXT infinite_light_ambient_format_00754d44

#define LIGHT_CHILD_CONSTRUCT initialize_child_node_005d8d80
#define LIGHT_CHILD_DISPOSE dispose_child_node_005d8d90
#define LIGHT_CHILD_ARCHIVE archive_child_node_005e0360
#define LIGHT_BASE_COPY copy_renderer_object_data_005d8cf0
#define LIGHT_QUERY nr2003::menus::query_renderer_object_005d8ce0
#define LIGHT_SCOPE_BEGIN nr2003::menus::begin_renderer_description_005d8b90
#define LIGHT_SCOPE_END nr2003::menus::end_renderer_description_005d8be0
#define LIGHT_DIAGNOSTIC renderer_diagnostic_006c75a5
#define LIGHT_ZERO nr2003::core::main_zero_state_00761000

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}

namespace nr::physics {
using nr2003::menus::archive_child_node_005e0360;
using nr2003::menus::copy_renderer_object_data_005d8cf0;
using nr2003::menus::dispose_child_node_005d8d90;
using nr2003::menus::initialize_child_node_005d8d80;
using nr2003::menus::renderer_diagnostic_006c75a5;

namespace {
constexpr auto point_record_offset = 0x00f6e308u - 0x00761000u;
constexpr auto infinite_record_offset = 0x00f5e8a4u - 0x00761000u;
} // namespace
#endif

using nr::physics::ModelDescriptorRegistration;
using nr::physics::RtsPersistentFactory;
using nr2003::core::LoadingHeadAccess;
using Word = std::uint32_t;

struct LightMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *class_name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
static_assert(sizeof(LightMethods) == 0x18);
static_assert(offsetof(LightMethods, archive) == 0x00);
static_assert(offsetof(LightMethods, class_name) == 0x04);
static_assert(offsetof(LightMethods, destroy) == 0x08);
static_assert(offsetof(LightMethods, describe) == 0x0c);
static_assert(offsetof(LightMethods, query) == 0x10);
static_assert(offsetof(LightMethods, clone) == 0x14);
extern const LightMethods INFINITE_METHODS;
extern const LightMethods POINT_METHODS;

namespace {
struct LightColors {
  float diffuse[3];
  float ambient[3];
};

struct DoubleWords {
  Word low;
  Word high;
};

#pragma pack(push, 4)
struct PointLightFields {
  nr2003::menus::RendererCloneHeader base;
  LightColors colors;
  DoubleWords attenuation;
  double position[3];
};
struct InfiniteLightFields {
  nr2003::menus::RendererCloneHeader base;
  LightColors colors;
  double direction[3];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct ArchiveMode {
  std::uint8_t prefix[5];
  Word mode;
};
#pragma pack(pop)

struct alignas(8) DescriptionScope {
  void *context;
};

static_assert(sizeof(DescriptionScope) == 8);
static_assert(sizeof(LightColors) == 0x18);
static_assert(offsetof(LightColors, diffuse) == 0);
static_assert(offsetof(LightColors, ambient) == 0x0c);
static_assert(sizeof(DoubleWords) == 8 && offsetof(DoubleWords, high) == 4);
static_assert(sizeof(PointLightFields) == 0x44);
static_assert(offsetof(PointLightFields, colors) == 0x0c);
static_assert(offsetof(PointLightFields, attenuation) == 0x24);
static_assert(offsetof(PointLightFields, position) == 0x2c);
static_assert(sizeof(InfiniteLightFields) == 0x3c);
static_assert(offsetof(InfiniteLightFields, colors) == 0x0c);
static_assert(offsetof(InfiniteLightFields, direction) == 0x24);
static_assert(offsetof(ArchiveMode, mode) == 5);
static_assert(offsetof(ModelDescriptorRegistration, next) == 0);

// Store each product straight to float. A double spill changes rounding.
__declspec(naked) void __fastcall store_legacy_colors(LightColors *,
                                                      const double *,
                                                      const double *,
                                                      const double *) {
  __asm {
    mov eax, [esp + 4]
    fld qword ptr [edx]
    fmul qword ptr [eax]
    fstp dword ptr [ecx]
    fld qword ptr [edx + 8]
    fmul qword ptr [eax]
    fstp dword ptr [ecx + 4]
    fld qword ptr [edx + 10h]
    fmul qword ptr [eax]
    fstp dword ptr [ecx + 8]
    mov eax, [esp + 8]
    fld qword ptr [edx]
    fmul qword ptr [eax]
    fstp dword ptr [ecx + 0Ch]
    fld qword ptr [edx + 8]
    fmul qword ptr [eax]
    fstp dword ptr [ecx + 10h]
    fld qword ptr [edx + 10h]
    fmul qword ptr [eax]
    fstp dword ptr [ecx + 14h]
    ret 8
  }
}

// Transfer all four old doubles and both scale words before storing colors.
template <std::int32_t Current>
__forceinline bool transfer_colors(Archive *archive, LightColors &colors,
                                   std::int32_t version, bool reading) {
  if (reading && version < Current) {
    alignas(8) double legacy[4];
    alignas(8) double diffuse_scale;
    alignas(8) double ambient_scale;
    if (!archive->transferBytes(legacy, sizeof legacy) ||
        !archive->transferBytes(&diffuse_scale, sizeof diffuse_scale) ||
        !archive->transferBytes(&ambient_scale, sizeof ambient_scale))
      return false;

    store_legacy_colors(&colors, legacy, &diffuse_scale, &ambient_scale);
    return true;
  }
  if (version == Current) {
    return archive->transferBytes(colors.diffuse, sizeof colors.diffuse) != 0 &&
           archive->transferBytes(colors.ambient, sizeof colors.ambient) != 0;
  }
  return !reading;
}

__forceinline Word transfer_vector(Archive *archive, double (&vector)[3]) {
  return archive->transferBytes(&vector[0], sizeof vector[0]) != 0 &&
         archive->transferBytes(&vector[1], sizeof vector[1]) != 0 &&
         archive->transferBytes(&vector[2], sizeof vector[2]) != 0;
}

__forceinline void print_color(const char *format, const char *indent,
                               const volatile float (&color)[3]) {
  const double third = color[2];
  const double second = color[1];
  const double first = color[0];
  LIGHT_DIAGNOSTIC(format, indent, first, second, third);
}

__forceinline PersistentLoadingInfo **
register_light(ModelDescriptorRegistration &record, const char *name,
               RtsPersistentFactory factory) {
  record.name = name;
  record.factory = factory;
  auto *const head = LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record.next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(&record);
  return head;
}
} // namespace

// These are distinct initialized .data objects, not aliases of either table.
char POINT_REG_TEXT[] = "PointLightDescriptor";
char POINT_NAME_TEXT[] = "PointLightDescriptor";
char POINT_VECTOR_TEXT[] = "%sx, y, z= %f, %f, %f\n";
char POINT_DIFFUSE_TEXT[] = "%sdcolor = %f, %f, %f\n";
char POINT_AMBIENT_TEXT[] = "%sacolor = %f, %f, %f\n";
char INFINITE_REG_TEXT[] = "InfiniteLightDescriptor";
char INFINITE_NAME_TEXT[] = "InfiniteLightDescriptor";
char INFINITE_VECTOR_TEXT[] = "%si, j, k= %f, %f, %f\n";
char INFINITE_DIFFUSE_TEXT[] = "%sdcolor = %f, %f, %f\n";
char INFINITE_AMBIENT_TEXT[] = "%sacolor = %f, %f, %f\n";

#define LIGHT_INIT_COLORS                                                      \
  __asm { mov eax, 3f800000h }                                                    \
  __asm { mov dword ptr[esi + 14h], eax }                                      \
  __asm { mov dword ptr [esi + 10h], eax }                                            \
  __asm { mov dword ptr[esi + 0ch], eax }                                      \
  __asm { mov dword ptr [esi + 20h], eax }                                            \
  __asm { mov dword ptr[esi + 1ch], eax }                                      \
  __asm { mov dword ptr [esi + 18h], eax }

// Constructors leave the ChildNode return lane in EDX and the object in EAX.
__declspec(naked) void *__fastcall POINT_CONSTRUCT(void *) {
  __asm {
    push esi
    mov esi, ecx
    call LIGHT_CHILD_CONSTRUCT
    xor eax, eax
    mov dword ptr [esi + 28h], 40100000h
    mov dword ptr [esi + 24h], eax
    mov dword ptr [esi + 2ch], eax
    mov dword ptr [esi + 30h], eax
    mov dword ptr [esi + 34h], eax
    mov dword ptr [esi + 38h], eax
    mov dword ptr [esi + 3ch], eax
    mov dword ptr [esi + 40h], eax
  }
  LIGHT_INIT_COLORS
  __asm {
    mov dword ptr [esi], offset POINT_METHODS
    mov eax, esi
    pop esi
    ret
  }
}

__declspec(naked) void *__fastcall INFINITE_CONSTRUCT(void *) {
  __asm {
    push esi
    mov esi, ecx
    call LIGHT_CHILD_CONSTRUCT
    xor eax, eax
    mov dword ptr [esi + 38h], 0bff00000h
    mov dword ptr [esi + 24h], eax
    mov dword ptr [esi + 28h], eax
    mov dword ptr [esi + 2ch], eax
    mov dword ptr [esi + 30h], eax
    mov dword ptr [esi + 34h], eax
  }
  LIGHT_INIT_COLORS
  __asm {
    mov dword ptr [esi], offset INFINITE_METHODS
    mov eax, esi
    pop esi
    ret
  }
}
#undef LIGHT_INIT_COLORS

// The allocator writes into the pushed ECX word; that same word is popped.
#define LIGHT_FACTORY(Entry, Constructor, Size)                                \
  __declspec(naked) void *__cdecl Entry() {                                    \
    __asm { push ecx }                                                           \
    __asm { lea eax, [esp] }                                                   \
    __asm { push Size }                                                          \
    __asm { push eax }                                                         \
    __asm { call _memAlloc }                                                     \
    __asm {add esp, 8} __asm { test eax, eax }                                 \
    __asm { je create_failed }                                                   \
    __asm { mov ecx, dword ptr[esp] }                                          \
    __asm { test ecx, ecx }                                                       \
    __asm { je create_failed }                                                 \
    __asm { call Constructor }                                                   \
    __asm { test eax, eax }                                                    \
    __asm { je create_done }                                                     \
    __asm { inc dword ptr[eax + 4] }                                           \
    __asm { create_done: }                                                      \
    __asm { pop ecx }                                                          \
    __asm { ret }                                                               \
    __asm {                                                                    \
    create_failed:                                                             \
    }                                                                          \
    __asm { xor eax, eax }                                                        \
    __asm { pop ecx }                                                          \
    __asm { ret }                                                               \
  }
LIGHT_FACTORY(POINT_CREATE, POINT_CONSTRUCT, 44h)
LIGHT_FACTORY(INFINITE_CREATE, INFINITE_CONSTRUCT, 3ch)
#undef LIGHT_FACTORY

#define LIGHT_DISPOSAL(Dispose, Delete, Methods)                               \
  __declspec(naked) void __fastcall Dispose(void *) {                          \
    __asm { mov dword ptr [ecx], offset Methods }                                    \
    __asm { jmp LIGHT_CHILD_DISPOSE }                                          \
  }                                                                            \
  __declspec(naked) void *__fastcall Delete(void *, void *, Word) {            \
    __asm { push esi }                                                           \
    __asm { mov esi, ecx }                                                     \
    __asm { call Dispose }                                                       \
    __asm {test byte ptr[esp + 8], 1} __asm { jz delete_done }                 \
    __asm { test esi, esi }                                                       \
    __asm { jz delete_done }                                                   \
    __asm { push esi }                                                           \
    __asm { call _memFree }                                                    \
    __asm { add esp, 4 }                                                          \
    __asm {                                                                    \
    delete_done:                                                               \
    }                                                                          \
    __asm { mov eax, esi }                                                        \
    __asm { pop esi }                                                          \
    __asm { ret 4 }                                                              \
  }
LIGHT_DISPOSAL(POINT_DISPOSE, POINT_DELETE, POINT_METHODS)
LIGHT_DISPOSAL(INFINITE_DISPOSE, INFINITE_DELETE, INFINITE_METHODS)
#undef LIGHT_DISPOSAL

// The base supplies the complete EAX result, not a new C++ bool value.
#define LIGHT_COPY_WORD(ByteOffset)                                            \
  __asm { mov ecx, dword ptr [esi + ByteOffset] }                                     \
  __asm { mov dword ptr[edi + ByteOffset], ecx }

#define LIGHT_COPY_VECTOR(A, B, C)                                             \
  LIGHT_COPY_WORD(A)                                                           \
  LIGHT_COPY_WORD(B)                                                           \
  LIGHT_COPY_WORD(C)

#define LIGHT_COPY_DOUBLES                                                     \
  LIGHT_COPY_VECTOR(2ch, 30h, 34h)                                             \
  LIGHT_COPY_WORD(38h)

#define LIGHT_COPY(Entry, Tail, Last)                                          \
  __declspec(naked) bool __fastcall Entry(void *, void *, void *, void *) {    \
    __asm { mov eax, dword ptr [esp + 8] }                                            \
    __asm { push esi }                                                         \
    __asm { push edi }                                                           \
    __asm { mov edi, dword ptr[esp + 0ch] }                                    \
    __asm { push eax }                                                           \
    __asm { push edi }                                                         \
    __asm { mov esi, ecx }                                                        \
    __asm { call LIGHT_BASE_COPY }                                             \
    __asm { test al, al }                                                         \
    __asm {jz copy_done} LIGHT_COPY_VECTOR(0ch, 10h, 14h)                      \
        LIGHT_COPY_VECTOR(18h, 1ch, 20h) Tail __asm {                          \
      mov edx, dword ptr[esi + Last]                                           \
    }                                                                          \
    __asm { mov dword ptr [edi + Last], edx }                                         \
    __asm {                                                                    \
    copy_done:                                                                 \
    }                                                                          \
    __asm { pop edi }                                                            \
    __asm { pop esi }                                                          \
    __asm { ret 8 }                                                              \
  }

#define POINT_COPY_TAIL                                                        \
  LIGHT_COPY_DOUBLES                                                           \
  LIGHT_COPY_VECTOR(3ch, 40h, 24h)
#define INFINITE_COPY_TAIL                                                     \
  LIGHT_COPY_VECTOR(24h, 28h, 2ch)                                             \
  LIGHT_COPY_WORD(30h)                                                         \
  LIGHT_COPY_WORD(34h)
LIGHT_COPY(POINT_COPY, POINT_COPY_TAIL, 28h)
LIGHT_COPY(INFINITE_COPY, INFINITE_COPY_TAIL, 38h)
#undef INFINITE_COPY_TAIL
#undef POINT_COPY_TAIL
#undef LIGHT_COPY
#undef LIGHT_COPY_DOUBLES
#undef LIGHT_COPY_VECTOR
#undef LIGHT_COPY_WORD

// The cache callbacks see inherited registers, including EAX from Copy on
// insertion. Only AL decides whether to insert or release the new object.
#define LIGHT_CLONE(Entry, Create, Copy)                                       \
  __declspec(naked) void *__fastcall Entry(void *, void *, void *) {           \
    __asm { push ebx }                                                           \
    __asm { push esi }                                                         \
    __asm { mov esi, dword ptr [esp + 0ch] }                                          \
    __asm { mov ebx, ecx }                                                     \
    __asm { push ebx }                                                           \
    __asm { mov ecx, esi }                                                     \
    __asm { mov eax, dword ptr [esi] }                                              \
    __asm { call dword ptr[eax + 0ch] }                                        \
    __asm { test eax, eax }                                                       \
    __asm { jne clone_hit }                                                    \
    __asm { push edi }                                                           \
    __asm { call Create }                                                      \
    __asm { mov edi, eax }                                                        \
    __asm { test edi, edi }                                                    \
    __asm { je clone_done }                                                      \
    __asm { push esi }                                                         \
    __asm { push edi }                                                           \
    __asm { mov ecx, ebx }                                                     \
    __asm { call Copy }                                                          \
    __asm { test al, al }                                                      \
    __asm { push edi }                                                           \
    __asm { jne clone_insert }                                                 \
    __asm { call PersistentObject::release }                                     \
    __asm {add esp, 4} __asm { xor edi, edi }                                  \
    __asm { jmp clone_done }                                                     \
    __asm {                                                                    \
    clone_insert:                                                              \
    }                                                                          \
    __asm { mov edx, dword ptr [esi] }                                              \
    __asm { push ebx }                                                         \
    __asm { mov ecx, esi }                                                        \
    __asm { call dword ptr[edx + 8] }                                          \
    __asm { clone_done: }                                                       \
    __asm { mov eax, edi }                                                     \
    __asm { pop edi }                                                            \
    __asm {                                                                    \
    clone_hit:                                                                 \
    }                                                                          \
    __asm { pop esi }                                                            \
    __asm { pop ebx }                                                          \
    __asm { ret 4 }                                                              \
  }
LIGHT_CLONE(POINT_CLONE, POINT_CREATE, POINT_COPY)
LIGHT_CLONE(INFINITE_CLONE, INFINITE_CREATE, INFINITE_COPY)
#undef LIGHT_CLONE

__declspec(noinline) Word __fastcall POINT_ARCHIVE(void *object, void *edx,
                                                   Archive *archive) {
  if (LIGHT_CHILD_ARCHIVE(object, edx, archive) != 1)
    return 0;

  alignas(4) volatile std::int32_t version = 3;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&version),
                              sizeof version))
    return 0;

  auto *const light = static_cast<PointLightFields *>(object);
  const auto *const mode =
      reinterpret_cast<const volatile ArchiveMode *>(archive);
  std::int32_t color_version;
  if (mode->mode == 0 && (color_version = version) < 2) {
    auto &attenuation = static_cast<volatile DoubleWords &>(light->attenuation);
    attenuation.low = 0;
    attenuation.high = 0x40100000u;
  } else {
    if (!archive->transferBytes(&light->attenuation, sizeof light->attenuation))
      return 0;
    color_version = version;
  }

  // The scalar transfer can change the mode; choose colors only after it.
  const bool reading_colors = mode->mode == 0;
  if (!transfer_colors<3>(archive, light->colors, color_version,
                          reading_colors))
    return 0;
  return transfer_vector(archive, light->position);
}

__declspec(noinline) Word __fastcall INFINITE_ARCHIVE(void *object, void *edx,
                                                      Archive *archive) {
  if (LIGHT_CHILD_ARCHIVE(object, edx, archive) != 1)
    return 0;

  alignas(4) volatile std::int32_t version = 2;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&version),
                              sizeof version))
    return 0;

  auto *const light = static_cast<InfiniteLightFields *>(object);
  const auto *const mode =
      reinterpret_cast<const volatile ArchiveMode *>(archive);
  const bool reading_colors = mode->mode == 0;
  const std::int32_t color_version = version;
  if (!transfer_colors<2>(archive, light->colors, color_version,
                          reading_colors))
    return 0;
  return transfer_vector(archive, light->direction);
}

const char *__fastcall POINT_NAME(void *) { return POINT_NAME_TEXT; }
const char *__fastcall INFINITE_NAME(void *) { return INFINITE_NAME_TEXT; }

// Raw qword stack transport: a typed floating load here could quiet a NaN
// before the formatter sees it. Push the original dwords in cdecl order.
#define LIGHT_PRINT_VECTOR(Vector, Indent, Format)                             \
  __asm { mov eax, Vector }                                                       \
  __asm { mov ecx, Indent }                                                    \
  __asm { push dword ptr [eax + 14h] }                                               \
  __asm { push dword ptr[eax + 10h] }                                          \
  __asm { push dword ptr [eax + 0ch] }                                               \
  __asm { push dword ptr[eax + 8] }                                            \
  __asm { push dword ptr [eax + 4] }                                                 \
  __asm { push dword ptr[eax] }                                                \
  __asm { push ecx }                                                             \
  __asm { push offset Format }                                                 \
  __asm { call LIGHT_DIAGNOSTIC }                                                \
  __asm {add esp, 20h}

__declspec(noinline) void __fastcall POINT_DESCRIBE(void *object, void *edx,
                                                    void *context) {
  DescriptionScope scope;
  LIGHT_SCOPE_BEGIN(&scope, edx, context, object);
  auto *const light = static_cast<const volatile PointLightFields *>(object);
  auto *const vector = light->position;
  auto *const indent = static_cast<const char *>(context) + 4;
  LIGHT_PRINT_VECTOR(vector, indent, POINT_VECTOR_TEXT)
  print_color(POINT_DIFFUSE_TEXT, indent, light->colors.diffuse);
  print_color(POINT_AMBIENT_TEXT, indent, light->colors.ambient);
  LIGHT_SCOPE_END(&scope);
}

__declspec(noinline) void __fastcall INFINITE_DESCRIBE(void *object, void *edx,
                                                       void *context) {
  DescriptionScope scope;
  LIGHT_SCOPE_BEGIN(&scope, edx, context, object);
  auto *const light = static_cast<const volatile InfiniteLightFields *>(object);
  auto *const vector = light->direction;
  auto *const indent = static_cast<const char *>(context) + 4;
  LIGHT_PRINT_VECTOR(vector, indent, INFINITE_VECTOR_TEXT)
  print_color(INFINITE_DIFFUSE_TEXT, indent, light->colors.diffuse);
  print_color(INFINITE_AMBIENT_TEXT, indent, light->colors.ambient);
  LIGHT_SCOPE_END(&scope);
}
#undef LIGHT_PRINT_VECTOR

const LightMethods INFINITE_METHODS{
    INFINITE_ARCHIVE,  INFINITE_NAME, INFINITE_DELETE,
    INFINITE_DESCRIBE, LIGHT_QUERY,   INFINITE_CLONE,
};
const LightMethods POINT_METHODS{
    POINT_ARCHIVE,  POINT_NAME,  POINT_DELETE,
    POINT_DESCRIBE, LIGHT_QUERY, POINT_CLONE,
};

__declspec(noinline) PersistentLoadingInfo **__cdecl POINT_REGISTER() {
  auto &record = *reinterpret_cast<ModelDescriptorRegistration *>(
      LIGHT_ZERO + point_record_offset);
  return register_light(record, POINT_REG_TEXT, POINT_CREATE);
}

__declspec(noinline) PersistentLoadingInfo **__cdecl INFINITE_REGISTER() {
  auto &record = *reinterpret_cast<ModelDescriptorRegistration *>(
      LIGHT_ZERO + infinite_record_offset);
  return register_light(record, INFINITE_REG_TEXT, INFINITE_CREATE);
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl cpp_initializer_005d83a0() {
  __asm { jmp POINT_REGISTER }
}
__declspec(naked) void __cdecl cpp_initializer_005d8410() {
  __asm { jmp INFINITE_REGISTER }
}
} // namespace nr2003::server
#else
} // namespace nr::physics

namespace nr2003::core {
__declspec(naked) void __cdecl cpp_initializer_005d8890() {
  __asm { jmp nr::physics::POINT_REGISTER }
}
__declspec(naked) void __cdecl cpp_initializer_005d8900() {
  __asm { jmp nr::physics::INFINITE_REGISTER }
}
} // namespace nr2003::core
#endif

#pragma runtime_checks("", restore)
