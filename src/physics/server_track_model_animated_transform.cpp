#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "server_track_model_transform.h"
#include "track_model_descriptor_startup.h"

#include <cstdint>
#include <cstring>
#include <intrin.h>

#pragma intrinsic(__movsd)
#pragma runtime_checks("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const ModelTransformMethods animated_transform_table_006f76a0;
NR_ASSERT_LAYOUT_32((sizeof(ModelTransformMethods) == 0x1c), "");

char animated_transform_registration_name_0075372c[28] =
    "AnimatedTransformDescriptor";
char animated_transform_class_name_00753fa8[28] = "AnimatedTransformDescriptor";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::address;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;

Word terminated_bytes(const char *text) {
  // The stock REPNE SCASB starts with ECX=0xffffffff and includes the NUL.
  Word remaining = 0xffffffffu;
  auto *cursor = reinterpret_cast<const volatile unsigned char *>(text);
  while (remaining != 0) {
    --remaining;
    if (*cursor++ == 0)
      break;
  }
  return ~remaining;
}

void copy_name(char *dest, const char *source) {
  auto *out = reinterpret_cast<volatile unsigned char *>(dest);
  auto *in = reinterpret_cast<const volatile unsigned char *>(source);
  unsigned char byte;
  do {
    byte = *in++;
    *out++ = byte;
  } while (byte != 0);
}

__declspec(noinline) void *__fastcall
share_animated_transform_payload(void *source, void *dest) {
  // Stock share assumes the factory succeeded; do not turn it into clone.
  for (Word offset = 0x3c; offset != 0x6c; offset += 4)
    word(dest, offset) = word(source, offset);
  word(dest, 0x74) = word(source, 0x74);

  void *allocation;
  const Word name_bytes =
      terminated_bytes(static_cast<const char *>(pointer(word(source, 0x70))));
  const int name_status = _memAlloc(&allocation, name_bytes);
  auto *const name =
      name_status != 0 ? static_cast<char *>(allocation) : nullptr;
  word(dest, 0x70) = address(name);
  if (name) {
    copy_name(name, static_cast<const char *>(pointer(word(source, 0x70))));
    const Word alloc_bytes = word(source, 0x74) << 5u;
    const int key_status = _memAlloc(&allocation, alloc_bytes);
    auto *const keys =
        key_status != 0 ? static_cast<unsigned long *>(allocation) : nullptr;
    word(dest, 0x78) = address(keys);
    if (keys) {
      const Word copy_count = word(source, 0x74);
      auto *const in =
          static_cast<const unsigned long *>(pointer(word(source, 0x78)));
      __movsd(keys, in, (copy_count << 5u) >> 2u);
    }
  }

  word(dest, 0x6c) = word(source, 0x6c);
  if (auto *const child = pointer(word(source, 0x6c)))
    word(child, 4) = word(child, 4) + 1u;
  return dest;
}
} // namespace

// 005D9350.
void *__fastcall construct_animated_transform_005d9350(void *object) {
  construct_model_transform_005d90d0(object);
  word(object, 0x00) = address(&animated_transform_table_006f76a0);
  word(object, 0x70) = 0;
  word(object, 0x74) = 0;
  word(object, 0x78) = 0;
  return object;
}

__declspec(noinline) void __fastcall
dispose_animated_transform_005d9370(void *object) {
  auto *const name = pointer(word(object, 0x70));
  word(object) = address(&animated_transform_table_006f76a0);
  if (name)
    _memFree(name);
  if (auto *const keys = pointer(word(object, 0x78)))
    _memFree(keys);
  word(object, 0x78) = 0;
  word(object, 0x70) = 0;
  word(object, 0x74) = 0;
  dispose_model_transform_005d9110(object);
}

// 005D7A90.
void *__cdecl create_animated_transform_005d7a90() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, 0x7c) == 0 || !allocation)
    return nullptr;
  void *const object = construct_animated_transform_005d9350(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// 005D93C0.
void *__fastcall share_animated_transform_005d93c0(void *source) {
  void *const dest = create_animated_transform_005d7a90();
  return share_animated_transform_payload(source, dest);
}

// 005D94C0.
Word __fastcall copy_animated_transform_005d94c0(void *source, void *edx,
                                                 void *dest, void *context) {
  const std::uint8_t base_status = static_cast<std::uint8_t>(
      copy_model_transform_005d91b0(source, edx, dest, context));
  if (!base_status)
    return 0;

  word(dest, 0x74) = word(source, 0x74);
  void *allocation = nullptr;
  const auto *const src_name =
      static_cast<const char *>(pointer(word(source, 0x70)));
  const Word name_bytes = terminated_bytes(src_name);
  char *const dst_name =
      _memAlloc(&allocation, name_bytes) != 0 ? static_cast<char *>(allocation)
                                              : nullptr;
  word(dest, 0x70) = address(dst_name);
  if (!dst_name)
    return 0;
  copy_name(dst_name, src_name);

  const Word key_bytes = word(source, 0x74) << 5u;
  void *const dst_keys =
      _memAlloc(&allocation, key_bytes) != 0 ? allocation : nullptr;
  word(dest, 0x78) = address(dst_keys);
  if (!dst_keys)
    return 0;
  const Word copy_bytes = word(source, 0x74) << 5u;
  std::memcpy(dst_keys, pointer(word(source, 0x78)), copy_bytes);
  return base_status;
}

__declspec(noinline) Word __fastcall
archive_animated_transform_005e03f0(void *object, void *edx,
                                    Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (archive_transform_descriptor_005e0300(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (archive->transferBytes(const_cast<Archive **>(&archive_home), 4) == 0)
    return 0;
  if (word(archive, 5) == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  if (archive->transferString(static_cast<char **>(add(object, 0x70))) == 0)
    return 0;
  auto *const count = add(object, 0x74);
  if (archive->transferBytes(count, 4) == 0)
    return 0;
  return archive->transferPointer(static_cast<void **>(add(object, 0x78)),
                                  word(count) << 5u) != 0;
}

const char *__fastcall animated_transform_class_005e37c0(void *) {
  return animated_transform_class_name_00753fa8;
}

__declspec(noinline) void *__fastcall
delete_animated_transform_005e37d0(void *object, void *, volatile Word flags) {
  dispose_animated_transform_005d9370(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) != 0 &&
      object)
    _memFree(object);
  return object;
}

// 005D9570.
void __fastcall describe_animated_transform_005d9570(void *object, void *edx,
                                                     void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  if (void *const child = pointer(word(object, 0x6c))) {
    using DescribeFn = void(__fastcall *)(void *, void *, void *);
    auto *const table = *reinterpret_cast<void ***>(child);
    reinterpret_cast<DescribeFn>(table[3])(child, table, context);
  }
  end_renderer_description_005d86f0(&scope);
}

// 005D95A0.
Word __fastcall query_animated_transform_005d95a0(void *object, void *edx,
                                                  void *visitor) {
  using VisitFn = Word(__fastcall *)(void *, void *, void *);
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  if (const Word hit = reinterpret_cast<VisitFn>(visitor_table[2])(visitor, edx, object))
    return hit;
  if (void *const child = pointer(word(object, 0x6c))) {
    auto *const child_table = *reinterpret_cast<void ***>(child);
    return reinterpret_cast<VisitFn>(child_table[4])(child, child_table, visitor);
  }
  return 0;
}

// 005D95D0.
void *__fastcall clone_animated_transform_005d95d0(void *object, void *edx,
                                                   void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_animated_transform_005d7a90();
  if (!copy)
    return nullptr;
  if ((copy_animated_transform_005d94c0(object, nullptr, copy, context) & 0xffu) == 0) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

const ModelTransformMethods animated_transform_table_006f76a0{
    archive_animated_transform_005e03f0, animated_transform_class_005e37c0,
    delete_animated_transform_005e37d0,  describe_animated_transform_005d9570,
    query_animated_transform_005d95a0,   clone_animated_transform_005d95d0,
    share_animated_transform_005d93c0,
};

__declspec(noinline) PersistentLoadingInfo **__cdecl
initialize_animated_transform_registration_005d7ad0() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f5d8fcu - 0x00760000u));
  record->name = animated_transform_registration_name_0075372c;
  record->factory = create_animated_transform_005d7a90;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

// 005D7AC0.
void __cdecl cpp_initializer_005d7ac0() {
  initialize_animated_transform_registration_005d7ad0();
}
} // namespace nr2003::server

#pragma runtime_checks("", restore)
