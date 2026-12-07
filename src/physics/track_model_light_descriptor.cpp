#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "track_model_descriptor_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "track_model_grouping_node.h"
#else
#include "graphics/renderer_shape.h"
#endif

#include <cstddef>
#include <cstdint>
#include <cstring>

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
NR_ASSERT_LAYOUT_32((sizeof(LightMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(LightMethods, archive) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(LightMethods, class_name) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(LightMethods, destroy) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(LightMethods, describe) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(LightMethods, query) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(LightMethods, clone) == 0x14), "");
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

NR_ASSERT_LAYOUT_32((sizeof(DescriptionScope) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(LightColors) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(LightColors, diffuse) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(LightColors, ambient) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(DoubleWords) == 8 && offsetof(DoubleWords, high) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(PointLightFields) == 0x44), "");
NR_ASSERT_LAYOUT_32((offsetof(PointLightFields, colors) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(PointLightFields, attenuation) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(PointLightFields, position) == 0x2c), "");
NR_ASSERT_LAYOUT_32((sizeof(InfiniteLightFields) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(InfiniteLightFields, colors) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(InfiniteLightFields, direction) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(ArchiveMode, mode) == 5), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorRegistration, next) == 0), "");

// Store each product straight to float (unit built with /arch:IA32 /fp:strict).
void store_legacy_colors(LightColors *colors, const double *legacy,
                         const double *diffuse_scale,
                         const double *ambient_scale) {
  colors->diffuse[0] = static_cast<float>(legacy[0] * *diffuse_scale);
  colors->diffuse[1] = static_cast<float>(legacy[1] * *diffuse_scale);
  colors->diffuse[2] = static_cast<float>(legacy[2] * *diffuse_scale);
  colors->ambient[0] = static_cast<float>(legacy[0] * *ambient_scale);
  colors->ambient[1] = static_cast<float>(legacy[1] * *ambient_scale);
  colors->ambient[2] = static_cast<float>(legacy[2] * *ambient_scale);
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

namespace {
void init_light_colors(LightColors &colors) {
  colors.diffuse[0] = 1.0f;
  colors.diffuse[1] = 1.0f;
  colors.diffuse[2] = 1.0f;
  colors.ambient[0] = 1.0f;
  colors.ambient[1] = 1.0f;
  colors.ambient[2] = 1.0f;
}
} // namespace

void *__fastcall POINT_CONSTRUCT(void *object) {
  LIGHT_CHILD_CONSTRUCT(object);
  auto *const light = static_cast<PointLightFields *>(object);
  light->attenuation.low = 0;
  light->attenuation.high = 0x40100000u;
  light->position[0] = 0.0;
  light->position[1] = 0.0;
  light->position[2] = 0.0;
  init_light_colors(light->colors);
  *static_cast<const LightMethods **>(object) = &POINT_METHODS;
  return object;
}

void *__fastcall INFINITE_CONSTRUCT(void *object) {
  LIGHT_CHILD_CONSTRUCT(object);
  auto *const light = static_cast<InfiniteLightFields *>(object);
  light->direction[0] = 0.0;
  light->direction[1] = 0.0;
  light->direction[2] = -1.0;
  init_light_colors(light->colors);
  *static_cast<const LightMethods **>(object) = &INFINITE_METHODS;
  return object;
}

void *__cdecl POINT_CREATE() {
  void *allocation = nullptr;
  if (static_cast<int>(_memAlloc(&allocation, sizeof(PointLightFields))) == 0 ||
      allocation == nullptr)
    return nullptr;
  auto *const object = POINT_CONSTRUCT(allocation);
  if (object != nullptr)
    ++reinterpret_cast<Word *>(object)[1];
  return object;
}

void *__cdecl INFINITE_CREATE() {
  void *allocation = nullptr;
  if (static_cast<int>(_memAlloc(&allocation, sizeof(InfiniteLightFields))) ==
          0 ||
      allocation == nullptr)
    return nullptr;
  auto *const object = INFINITE_CONSTRUCT(allocation);
  if (object != nullptr)
    ++reinterpret_cast<Word *>(object)[1];
  return object;
}

void __fastcall POINT_DISPOSE(void *object) {
  *static_cast<const LightMethods *volatile *>(object) = &POINT_METHODS;
  LIGHT_CHILD_DISPOSE(object);
}

void *__fastcall POINT_DELETE(void *object, void *, volatile Word flags) {
  POINT_DISPOSE(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

void __fastcall INFINITE_DISPOSE(void *object) {
  *static_cast<const LightMethods *volatile *>(object) = &INFINITE_METHODS;
  LIGHT_CHILD_DISPOSE(object);
}

void *__fastcall INFINITE_DELETE(void *object, void *, volatile Word flags) {
  INFINITE_DISPOSE(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

bool __fastcall POINT_COPY(void *object, void *edx, void *destination,
                           void *context) {
  if (!LIGHT_BASE_COPY(object, edx, destination, context))
    return false;
  const auto *const src = static_cast<const PointLightFields *>(object);
  auto *const dst = static_cast<PointLightFields *>(destination);
  dst->colors = src->colors;
  dst->position[0] = src->position[0];
  dst->position[1] = src->position[1];
  dst->position[2] = src->position[2];
  dst->attenuation = src->attenuation;
  return true;
}

bool __fastcall INFINITE_COPY(void *object, void *edx, void *destination,
                              void *context) {
  if (!LIGHT_BASE_COPY(object, edx, destination, context))
    return false;
  const auto *const src = static_cast<const InfiniteLightFields *>(object);
  auto *const dst = static_cast<InfiniteLightFields *>(destination);
  dst->colors = src->colors;
  dst->direction[0] = src->direction[0];
  dst->direction[1] = src->direction[1];
  dst->direction[2] = src->direction[2];
  return true;
}

void *__fastcall POINT_CLONE(void *object, void *, void *context) {
  auto *const table = *reinterpret_cast<void ***>(context);
  using Lookup = void *(__thiscall *)(void *, void *);
  if (auto *const existing = reinterpret_cast<Lookup>(table[3])(context, object))
    return existing;
  auto *const clone = POINT_CREATE();
  if (clone == nullptr)
    return nullptr;
  if (!POINT_COPY(object, nullptr, clone, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(clone));
    return nullptr;
  }
  auto *const publish_table = *reinterpret_cast<void ***>(context);
  using Publish = void(__thiscall *)(void *, void *, void *);
  reinterpret_cast<Publish>(publish_table[2])(context, object, clone);
  return clone;
}

void *__fastcall INFINITE_CLONE(void *object, void *, void *context) {
  auto *const table = *reinterpret_cast<void ***>(context);
  using Lookup = void *(__thiscall *)(void *, void *);
  if (auto *const existing = reinterpret_cast<Lookup>(table[3])(context, object))
    return existing;
  auto *const clone = INFINITE_CREATE();
  if (clone == nullptr)
    return nullptr;
  if (!INFINITE_COPY(object, nullptr, clone, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(clone));
    return nullptr;
  }
  auto *const publish_table = *reinterpret_cast<void ***>(context);
  using Publish = void(__thiscall *)(void *, void *, void *);
  reinterpret_cast<Publish>(publish_table[2])(context, object, clone);
  return clone;
}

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

namespace {
void print_vector_words(const char *format, const char *indent,
                        const volatile double (&vector)[3]) {
  const auto *const words = reinterpret_cast<const volatile Word *>(vector);
  LIGHT_DIAGNOSTIC(format, indent, words[0], words[1], words[2], words[3],
                   words[4], words[5]);
}
} // namespace

__declspec(noinline) void __fastcall POINT_DESCRIBE(void *object, void *edx,
                                                    void *context) {
  DescriptionScope scope;
  LIGHT_SCOPE_BEGIN(&scope, edx, context, object);
  auto *const light = static_cast<const volatile PointLightFields *>(object);
  auto *const indent = static_cast<const char *>(context) + 4;
  print_vector_words(POINT_VECTOR_TEXT, indent, light->position);
  print_color(POINT_DIFFUSE_TEXT, indent, light->colors.diffuse);
  print_color(POINT_AMBIENT_TEXT, indent, light->colors.ambient);
  LIGHT_SCOPE_END(&scope);
}

__declspec(noinline) void __fastcall INFINITE_DESCRIBE(void *object, void *edx,
                                                       void *context) {
  DescriptionScope scope;
  LIGHT_SCOPE_BEGIN(&scope, edx, context, object);
  auto *const light = static_cast<const volatile InfiniteLightFields *>(object);
  auto *const indent = static_cast<const char *>(context) + 4;
  print_vector_words(INFINITE_VECTOR_TEXT, indent, light->direction);
  print_color(INFINITE_DIFFUSE_TEXT, indent, light->colors.diffuse);
  print_color(INFINITE_AMBIENT_TEXT, indent, light->colors.ambient);
  LIGHT_SCOPE_END(&scope);
}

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
void __cdecl cpp_initializer_005d83a0() { POINT_REGISTER(); }
void __cdecl cpp_initializer_005d8410() { INFINITE_REGISTER(); }
} // namespace nr2003::server
#else
} // namespace nr::physics

namespace nr2003::core {
void __cdecl cpp_initializer_005d8890() { nr::physics::POINT_REGISTER(); }
void __cdecl cpp_initializer_005d8900() { nr::physics::INFINITE_REGISTER(); }
} // namespace nr2003::core
#endif

#pragma runtime_checks("", restore)
