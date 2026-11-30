#pragma once

#include <cstddef>
#include <cstdint>

class Archive;
class PersistentObject;

namespace nr2003::server {

void *__fastcall construct_model_transform_005d90d0(void *);
void __fastcall dispose_model_transform_005d9110(void *);
std::uint32_t __fastcall copy_model_transform_005d91b0(void *, void *, void *,
                                                       void *);
std::uint32_t __fastcall archive_transform_descriptor_005e0300(void *, void *,
                                                               Archive *);

struct ModelTransformMethods {
  decltype(&archive_transform_descriptor_005e0300) archive;
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, std::uint32_t);
  void(__fastcall *describe)(void *, void *, void *);
  std::uint32_t(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
  void *(__fastcall *share)(void *);
};
static_assert(sizeof(ModelTransformMethods) == 0x1c);
static_assert(offsetof(ModelTransformMethods, archive) == 0x00);
static_assert(offsetof(ModelTransformMethods, name) == 0x04);
static_assert(offsetof(ModelTransformMethods, destroy) == 0x08);
static_assert(offsetof(ModelTransformMethods, describe) == 0x0c);
static_assert(offsetof(ModelTransformMethods, query) == 0x10);
static_assert(offsetof(ModelTransformMethods, clone) == 0x14);
static_assert(offsetof(ModelTransformMethods, share) == 0x18);

struct ModelTransformFields {
  const ModelTransformMethods *table;
  std::uint32_t references;
  char *name;
  std::uint32_t grouping_fields[12];
  std::uint32_t translation[3][2];
  std::uint32_t yaw_pitch_roll[3][2];
  PersistentObject *child;
};
static_assert(sizeof(ModelTransformFields) == 0x70);
static_assert(offsetof(ModelTransformFields, references) == 0x04);
static_assert(offsetof(ModelTransformFields, name) == 0x08);
static_assert(offsetof(ModelTransformFields, grouping_fields) == 0x0c);
static_assert(offsetof(ModelTransformFields, translation) == 0x3c);
static_assert(offsetof(ModelTransformFields, yaw_pitch_roll) == 0x54);
static_assert(offsetof(ModelTransformFields, child) == 0x6c);

extern const ModelTransformMethods transform_descriptor_table_006f7684;

} // namespace nr2003::server
