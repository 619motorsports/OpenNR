#pragma once
#include "physics/rts_persistent_fields.h"
#include "server_renderer_vertex_list.h"

namespace nr2003::server::vertex_lists_detail {
using U = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::address;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;

constexpr U record_size = 0x34;
inline bool positive(U count) { return static_cast<std::int32_t>(count) > 0; }

// Volatile DWORD reads/stores deliberately preserve the forward overlap
// behavior.
inline void forward_words(U to, U from, U count) {
  for (; count != 0; --count, to += 4, from += 4)
    word(pointer(to)) = word(pointer(from));
}

U __cdecl initialize_records(void *allocation, U count);
U __fastcall copy_region_record_005dc920(void *, void *, void *);
U __fastcall remap_region_record_005dc700(void *, void *, void *, void *);
U __fastcall archive_plain_vertices_005e0d00(void *, void *, Archive *);
U __fastcall archive_region_morph_005e0e60(void *, void *, Archive *);
bool __fastcall copy_plain_vertices_data_005da870(void *, void *, void *,
                                                  void *);
bool __fastcall copy_region_morph_data_005dcbb0(void *, void *, void *, void *);
} // namespace nr2003::server::vertex_lists_detail
