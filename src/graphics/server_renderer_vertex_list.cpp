#include "../platform/msvc_alias.h"
#include "server_renderer_vertex_list.h"

#include "physics/rts_persistent_fields.h"
#include "renderer_clone_methods.h"
#include "runtime/rts.h"

namespace nr2003::server {
void __cdecl pure_call_006c45d0();

namespace {
using U = std::uint32_t;
using nr::physics::persistent_detail::word;
char vertex_list_class_00753ff0[] = "VertexListDescriptor";

// NR2003_Server.exe 0x005e38b0.
const char *__fastcall vertex_list_name_005e38b0(void *) {
  return vertex_list_class_00753ff0;
}

// NR2003_Server.exe 0x005e38c0.
void *__fastcall delete_vertex_list_005e38c0(void *object, void *,
                                             U volatile flags) {
  dispose_vertex_list_005d9b80(object);
  if ((*reinterpret_cast<volatile unsigned char *>(&flags) & 1u) && object)
    _memFree(object);
  return object;
}

// NR2003_Server.exe 0x005e3880.
void *__fastcall build_vertex_list_005e3880(void *, void *, void *) {
  return nullptr;
}

// NR2003_Server.exe 0x005e3890.
void __fastcall read_vertex_list_005e3890(void *, void *, U, float *) {}

// NR2003_Server.exe 0x005e38a0.
U __fastcall count_vertex_list_005e38a0(void *) { return 0; }

const struct {
  decltype(&archive_vertex_list_005e06f0) archive;
  decltype(&vertex_list_name_005e38b0) name;
  decltype(&delete_vertex_list_005e38c0) destroy;
  decltype(&describe_renderer_object_005d87d0) describe;
  decltype(&query_renderer_object_005d87f0) query;
  decltype(&pure_call_006c45d0) pure;
  decltype(&build_vertex_list_005e3880) build;
  decltype(&read_vertex_list_005e3890) coordinates;
  decltype(&count_vertex_list_005e38a0) count;
} vertex_list_table_006f76ec{
    archive_vertex_list_005e06f0,   vertex_list_name_005e38b0,
    delete_vertex_list_005e38c0,    describe_renderer_object_005d87d0,
    query_renderer_object_005d87f0, pure_call_006c45d0,
    build_vertex_list_005e3880,     read_vertex_list_005e3890,
    count_vertex_list_005e38a0,
};
NR_ASSERT_LAYOUT_32((sizeof(vertex_list_table_006f76ec) == 9 * 4), "");
} // namespace

// NR2003_Server.exe 0x005d9b10.
void *__fastcall initialize_vertex_list_005d9b10(void *object) {
  initialize_renderer_object_005d8710(object);
  *static_cast<const void *volatile *>(object) = &vertex_list_table_006f76ec;
  return object;
}

// NR2003_Server.exe 0x005d9b80.
void __fastcall dispose_vertex_list_005d9b80(void *object) {
  *static_cast<const void *volatile *>(object) = &vertex_list_table_006f76ec;
  dispose_renderer_object_005d8730(object);
}

// NR2003_Server.exe 0x005d9b20.
void *__cdecl allocate_vertex_channel_005d9b20(U count) {
  void *allocation = nullptr;
  const auto status = _memAlloc(&allocation, count * 8u);
  return status != 0 ? allocation : nullptr;
}

// NR2003_Server.exe 0x005ddcf0.
void *__cdecl allocate_vertex_indices_005ddcf0(U count) {
  void *allocation = nullptr;
  const auto status = _memAlloc(&allocation, count * 4u);
  return status != 0 ? allocation : nullptr;
}

// NR2003_Server.exe 0x005e06f0.
std::uint32_t __fastcall archive_vertex_list_005e06f0(void *object, void *,
                                                      Archive *archive) {
  if (archive_renderer_object_005dfe10(object, nullptr, archive) != 1u)
    return 0;
  std::int32_t version = 1;
  if (!archive->transferBytes(&version, 4))
    return 0;
  if (word(archive, 5) == 0 && version != 1)
    return 0;
  return 1;
}
} // namespace nr2003::server
