#include "physics/session_collision_helpers.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr2003::physics {
void __fastcall collision_no_contacts_00434860(void *, void *, std::uint32_t,
                                               std::uint32_t, std::uint32_t,
                                               std::uint32_t, std::uint32_t);
}

namespace nr2003::server {
using GeometryWord = std::uint32_t;
GeometryWord __cdecl gather_physical_contact_geometry_005150ca(
    GeometryWord *, GeometryWord *, GeometryWord *, GeometryWord *,
    GeometryWord *, GeometryWord *, GeometryWord *, GeometryWord *,
    GeometryWord, GeometryWord, GeometryWord, GeometryWord, GeometryWord);
void __fastcall set_collision_query_group_id_005171da(void *, void *,
                                                    GeometryWord);
void __fastcall update_collision_query_group_0051727a(
    void *, void *, GeometryWord, const GeometryWord *, GeometryWord);
void __fastcall update_collision_query_variant_005177ba(
    void *, void *, GeometryWord, const GeometryWord *, GeometryWord);
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const GeometryWord session_collision_base_table_006ed630[6];
extern const GeometryWord plane_base_table_006ed620[4];
extern const void *const collision_query_group_table_006f3660[];
extern const void *const collision_query_variant_table_006f3678[];
extern const void *const collision_query_holder_table_006f3690[6];
std::uint8_t __fastcall query_holder_00434870(void *, void *, GeometryWord,
                                              GeometryWord, GeometryWord);
std::uint8_t __fastcall holder_has_hit_005751e0(void *, void *, GeometryWord,
                                                GeometryWord, void *,
                                                GeometryWord);
void __fastcall set_holder_id_005751f0(void *, void *, GeometryWord);
void __fastcall set_holder_contact_00575230(void *, void *, GeometryWord,
                                            const GeometryWord *, GeometryWord);
extern const void *const collision_query_part_table_006f36a8[];
extern const void *const collision_query_part_table_006f36b8[];
extern const void *const collision_query_part_table_006f36c8[];
extern const void *const collision_query_part_table_006f36d8[];
extern const void *const collision_query_part_table_006f36e8[];
extern const void *const collision_query_part_table_006f36f8[];
void *__fastcall insert_physical_tree_node_00519390(void *, void *, void **,
                                                    void *);

namespace {
using U = GeometryWord;

struct QueryRows {
  U lengths[576], kinds[576], ids[576], groups[576], values[576], flags[576],
      vectors[576][4];
};
static_assert(sizeof(QueryRows) == 0x5a00 &&
              offsetof(QueryRows, vectors) == 0x3600);

template <class T = U> volatile T &field(void *base, U offset = 0) {
  return *reinterpret_cast<volatile T *>(static_cast<std::uint8_t *>(base) +
                                         offset);
}

void *ptr(U value) { return reinterpret_cast<void *>(value); }
U addr(const void *value) { return reinterpret_cast<U>(value); }
void *offset(void *object, U bytes) { return ptr(addr(object) + bytes); }

// The corresponding release leaves must return records to these same Server
// cells.
void *take_record(U cell) {
  auto *pool = field<void *>(server_zero_state_00760000 + (cell - 0x00760000u));
  auto *record = field<void *>(pool);
  if (record)
    field<void *>(pool) = field<void *>(record);
  return record;
}

void recycle_record(void *record, U cell) {
  auto *pool = field<void *>(server_zero_state_00760000 + (cell - 0x00760000u));
  field(record) = field(pool);
  field(pool) = addr(record);
}

void copy_pair(U *out, const volatile U *in) {
  out[0] = in[0];
  out[1] = in[1];
}

// 005191E0 / 005191C0 / 00519320. The search orders owner unsigned and mask
// signed.
void *find_record(void *bank, U *key) {
  auto *end = offset(bank, 0x9860);
  if (!field(bank, 0x985c))
    return end;
  auto *node = field<void *>(bank, 0x9868);
  U payload[4];
  copy_pair(payload, key);
  copy_pair(payload + 2, static_cast<volatile U *>(offset(node, 24)));
  void *bound = nullptr;
  const U owner = payload[0];
  while (node) {
    const U node_owner = field(node, 16);
    if (node_owner < owner ||
        (node_owner == owner && static_cast<std::int32_t>(field(node, 20)) <
                                    static_cast<std::int32_t>(payload[1]))) {
      node = field<void *>(node, 12);
    } else {
      bound = node;
      node = field<void *>(node, 8);
    }
  }
  if (!bound)
    return end;
  const U bound_owner = field(bound, 16);
  if (owner < bound_owner ||
      (owner == bound_owner && static_cast<std::int32_t>(payload[1]) <
                                   static_cast<std::int32_t>(field(bound, 20))))
    return end;
  return bound;
}

void insert_record(void *bank, U *key, void *link) {
  U entry[4];
  copy_pair(entry, key);
  entry[2] = addr(link);
  entry[3] = 1;
  void *output;
  insert_physical_tree_node_00519390(offset(bank, 0x985c), nullptr, &output,
                                     entry);
}

void delete_link(void *link) {
  using Delete = void(__fastcall *)(void *, void *, U);
  field<Delete>(field<void *>(link))(link, nullptr, 1);
}

U group_mask(volatile QueryRows &rows, U &row, U length) {
  U mask = rows.groups[row] << 16;
  for (U remaining = length; static_cast<std::int32_t>(remaining) > 0;
       --remaining) {
    mask |= 1u << (rows.ids[row] & 31u);
    if (!rows.kinds[row])
      mask |= (rows.flags[row] ? 0x40000000u : 0u) + 0x40000000u;
    ++row;
  }
  return mask;
}

void *make_link(void *holder) {
  auto *link = take_collision_link_00577790(0x5b);
  return link ? initialize_collision_link_00577690(link, nullptr, nullptr,
                                                   holder, nullptr, 1)
              : nullptr;
}

// 0051773A, 005191A0, 00516C6A and 00516D0A within both kind-0/1 branches.
void *build_group(volatile QueryRows &rows, U &row, U length) {
  auto *holder = take_record(0x00bb2fc8);
  if (!holder)
    return nullptr;
  field(holder, 4) = 0;
  field(holder, 8) = 0;
  field(holder, 12) = 0;
  field(holder) = addr(session_collision_base_table_006ed630);
  const U group = rows.groups[row];
  field(holder, 16) = 0;
  field(holder, 20) = group;
  field(holder, 48) = 0;
  field(holder, 60) = 100;
  field(holder, 64) = 0;
  field(holder) = addr(collision_query_group_table_006f3660);
  auto *link = make_link(holder);
  if (!link)
    return nullptr;
  U built = 0;
  while (static_cast<std::int32_t>(built) < static_cast<std::int32_t>(length)) {
    void *part;
    if (rows.kinds[row] == 1) {
      part = take_record(0x00bac9a0);
      if (!part)
        break;
      const U id = rows.ids[row];
      field(part, 68) = addr(holder);
      field(part, 48) = id;
      field(part) = addr(collision_query_part_table_006f36f8);
    } else {
      part = take_record(0x00bb961c);
      if (!part)
        break;
      const U id = rows.ids[row];
      const U flags = rows.flags[row];
      field(part, 48) = id;
      field(part, 68) = addr(holder);
      field(part, 72) = flags;
      field(part) = addr(collision_query_part_table_006f36e8);
      field(part, 4) = 0x40000000u;
    }
    U lower = field(holder, 60);
    U id = field(part, 48);
    if (static_cast<std::int32_t>(id) < static_cast<std::int32_t>(lower))
      lower = id;
    field(holder, 60) = lower;
    U upper = field(holder, 64);
    id = field(part, 48);
    if (static_cast<std::int32_t>(id) > static_cast<std::int32_t>(upper))
      upper = id;
    field(holder, 64) = upper;
    const U head = field(holder, 16);
    field(part, 24) = head;
    field(holder, 16) = addr(part);
    ++built;
    ++row;
  }
  if (built == length)
    return link;
  delete_link(link);
  return nullptr;
}

// 0051791A and the four record-pool lanes selected by 0051836C.
void *build_variant(volatile QueryRows &rows, U &row, U group_index, U group,
                    U flags) {
  auto *holder = take_record(0x00bc3c18);
  if (!holder)
    return nullptr;
  const U id = rows.ids[row];
  field(holder, 4) = 0;
  field(holder, 8) = 0;
  field(holder, 12) = 0;
  field(holder, 16) = 0;
  field(holder, 20) = group & 0xffffu;
  field(holder, 24) = id;
  field(holder, 28) = flags;
  field(holder) = addr(collision_query_variant_table_006f3678);
  auto *link = make_link(holder);
  if (!link)
    return nullptr;
  const U length = rows.lengths[group_index];
  U built = 0;
  while (static_cast<std::int32_t>(built) < static_cast<std::int32_t>(length)) {
    const U kind = rows.kinds[row];
    void *part;
    switch (kind) {
    case 2:
      part = take_record(0x00bc3c14);
      break;
    case 3:
      part = take_record(0x00ba6230);
      break;
    case 4:
      part = take_record(0x00bce764);
      break;
    case 5:
      part = take_record(0x00bb2fc0);
      break;
    default:
      part = nullptr;
      break;
    }
    if (!part)
      break;
    const U value = rows.values[row];
    if (kind == 2)
      field(part) = addr(collision_query_part_table_006f36d8);
    else if (kind == 3)
      field(part) = addr(collision_query_part_table_006f36c8);
    else if (kind == 4)
      field(part) = addr(collision_query_part_table_006f36b8);
    U first = 0;
    if (kind == 5)
      first = rows.vectors[row][0];
    field(part, 4) = value;
    if (kind == 5) {
      const U second = rows.vectors[row][1];
      field(part, 48) = first;
      const U third = rows.vectors[row][2];
      field(part, 52) = second;
      const U fourth = rows.vectors[row][3];
      field(part) = addr(collision_query_part_table_006f36a8);
      field(part, 56) = third;
      field(part, 60) = fourth;
    }
    field(part, 64) = addr(holder);
    const U head = field(holder, 16);
    field(part, 24) = head;
    field(holder, 16) = addr(part);
    ++built;
    ++row;
  }
  if (built == length)
    return link;
  delete_link(link);
  return nullptr;
}

void publish_new(void *link, volatile U &output) {
  const U refs = field(link, 60);
  const U slot = output;
  field(link, 60) = refs + 1u;
  field(ptr(slot)) = addr(link);
  output = slot + 4u;
}

void destroy_group(void *holder, const void *table) {
  auto *node = field<void *>(holder, 12);
  field(holder) = addr(table);
  while (node) {
    auto *anchor = field<void *>(node, 8);
    delete_link(node);
    node = field<void *>(anchor, 8);
  }
  node = field<void *>(holder, 16);
  field(holder, 12) = 0;
  while (node) {
    auto *current = node;
    node = field<void *>(current, 24);
    delete_link(current);
  }
  field(holder, 16) = 0;
  field(holder) = addr(session_collision_base_table_006ed630);
}

void *destroy_part(void *part, std::uint8_t flags, U cell) {
  field(part) = addr(plane_base_table_006ed620);
  if (flags & 1u)
    recycle_record(part, cell);
  return part;
}
} // namespace

// Server 00519130 and 00519150 consume the delete byte after the child
// callbacks.
__declspec(noinline) void *__fastcall
delete_collision_query_group_00519130(void *self, void *, U) {
  auto *flags =
      reinterpret_cast<volatile std::uint8_t *>(_AddressOfReturnAddress()) + 4;
  destroy_group(self, collision_query_group_table_006f3660);
  if (*flags & 1u)
    recycle_record(self, 0x00bb2fc8);
  return self;
}

__declspec(noinline) void *__fastcall
delete_collision_query_variant_00519150(void *self, void *, U) {
  auto *flags =
      reinterpret_cast<volatile std::uint8_t *>(_AddressOfReturnAddress()) + 4;
  destroy_group(self, collision_query_variant_table_006f3678);
  if (*flags & 1u)
    recycle_record(self, 0x00bc3c18);
  return self;
}

void *__fastcall delete_collision_query_part_00519210(void *self, void *,
                                                      U flags) {
  return destroy_part(self, static_cast<std::uint8_t>(flags), 0x00bac9a0);
}

void *__fastcall delete_collision_query_part_00519230(void *self, void *,
                                                      U flags) {
  return destroy_part(self, static_cast<std::uint8_t>(flags), 0x00bb961c);
}

void *__fastcall delete_collision_query_part_00519270(void *self, void *,
                                                      U flags) {
  return destroy_part(self, static_cast<std::uint8_t>(flags), 0x00bc3c14);
}

void *__fastcall delete_collision_query_part_00519290(void *self, void *,
                                                      U flags) {
  return destroy_part(self, static_cast<std::uint8_t>(flags), 0x00ba6230);
}

void *__fastcall delete_collision_query_part_005192b0(void *self, void *,
                                                      U flags) {
  return destroy_part(self, static_cast<std::uint8_t>(flags), 0x00bce764);
}

void *__fastcall delete_collision_query_part_005192e0(void *self, void *,
                                                      U flags) {
  return destroy_part(self, static_cast<std::uint8_t>(flags), 0x00bb2fc0);
}

void *__fastcall query_part_value_00519260(void *self, void *, void *) {
  return offset(self, 0x30);
}

// Server 00519170 does not clear the plane-list head before returning to the
// base.
__declspec(noinline) void *__fastcall
delete_collision_query_holder_00519170(void *self, void *, U) {
  auto *flags =
      reinterpret_cast<volatile std::uint8_t *>(_AddressOfReturnAddress()) + 4;
  auto *plane = field<void *>(self, 16);
  field(self) = addr(collision_query_holder_table_006f3690);
  while (plane) {
    auto *current = plane;
    plane = field<void *>(current, 24);
    delete_link(current);
  }
  field(self) = addr(session_collision_base_table_006ed630);
  if ((*flags & 1u) && self)
    ::_memFree(self); // Server 00519184 -> 005CF7DC.
  return self;
}

const void *const collision_query_holder_table_006f3690[6] = {
    reinterpret_cast<const void *>(&delete_collision_query_holder_00519170),
    reinterpret_cast<const void *>(&query_holder_00434870),
    reinterpret_cast<const void *>(&holder_has_hit_005751e0),
    reinterpret_cast<const void *>(&set_holder_contact_00575230),
    reinterpret_cast<const void *>(&set_holder_id_005751f0),
    reinterpret_cast<const void *>(&physics::collision_no_contacts_00434860),
};

// Shared Server part transform. Keep the stock x87 operation and store order.
__declspec(naked) void __fastcall
transform_collision_query_part_00516dda(void *, void *, const void *) {
  __asm {
        mov eax, [esp+4]
        fld dword ptr [eax+0Ch]
        fmul dword ptr [ecx+34h]
        fld dword ptr [eax+18h]
        fmul dword ptr [ecx+38h]
        faddp st(1), st(0)
        fld dword ptr [ecx+30h]
        fmul dword ptr [eax]
        faddp st(1), st(0)
        fstp dword ptr [ecx+8]
        fld dword ptr [eax+10h]
        fmul dword ptr [ecx+34h]
        fld dword ptr [eax+4]
        fmul dword ptr [ecx+30h]
        faddp st(1), st(0)
        fld dword ptr [eax+1Ch]
        fmul dword ptr [ecx+38h]
        faddp st(1), st(0)
        fstp dword ptr [ecx+0Ch]
        fld dword ptr [eax+14h]
        fmul dword ptr [ecx+34h]
        fld dword ptr [eax+8]
        fmul dword ptr [ecx+30h]
        faddp st(1), st(0)
        fld dword ptr [eax+20h]
        fmul dword ptr [ecx+38h]
        faddp st(1), st(0)
        fstp dword ptr [ecx+10h]
        fld dword ptr [eax+28h]
        fmul dword ptr [ecx+34h]
        fld dword ptr [eax+24h]
        fmul dword ptr [ecx+30h]
        faddp st(1), st(0)
        fld dword ptr [eax+2Ch]
        fmul dword ptr [ecx+38h]
        faddp st(1), st(0)
        fadd dword ptr [ecx+3Ch]
        fstp dword ptr [ecx+14h]
        ret 4
  }
}

__declspec(naked) void __fastcall
update_collision_query_part_005192d0(void *, void *, const void *, U, U) {
  __asm {
        mov eax, [esp+4]
        push eax
        call transform_collision_query_part_00516dda
        ret 0Ch
  }
}

const void *const collision_query_part_table_006f36a8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_005192e0),
    reinterpret_cast<const void *>(&update_collision_query_part_005192d0),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516dda),
    reinterpret_cast<const void *>(&query_part_value_00519260),
};

// Dispatch cells contain source-owned methods; no native VAs survive as
// operands.
const void *const collision_query_group_table_006f3660[6] = {
    reinterpret_cast<const void *>(&delete_collision_query_group_00519130),
    reinterpret_cast<const void *>(&query_holder_00434870),
    reinterpret_cast<const void *>(&holder_has_hit_005751e0),
    reinterpret_cast<const void *>(&update_collision_query_group_0051727a),
    reinterpret_cast<const void *>(&set_collision_query_group_id_005171da),
    reinterpret_cast<const void *>(&physics::collision_no_contacts_00434860),
};

const void *const collision_query_variant_table_006f3678[6] = {
    reinterpret_cast<const void *>(&delete_collision_query_variant_00519150),
    reinterpret_cast<const void *>(&query_holder_00434870),
    reinterpret_cast<const void *>(&holder_has_hit_005751e0),
    reinterpret_cast<const void *>(&update_collision_query_variant_005177ba),
    reinterpret_cast<const void *>(&set_holder_id_005751f0),
    reinterpret_cast<const void *>(&physics::collision_no_contacts_00434860),
};

// Server 005179AA..00518369, ECX plus ten dword homes (ret 0x28).
__declspec(noinline) std::int32_t __fastcall
query_physical_contact_candidates_005179aa(void *bank, void *, U *, U *, U, U,
                                           U, U, U, U *, U, void *) {
  auto *home = reinterpret_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  volatile QueryRows rows;
  U groups;
  const U ec = home[6], d8 = home[4], radius = home[5], v40 = home[3],
          d4 = home[2];
  gather_physical_contact_geometry_005150ca(
      &groups, const_cast<U *>(rows.lengths), const_cast<U *>(rows.kinds),
      const_cast<U *>(rows.vectors[0]), const_cast<U *>(rows.groups),
      const_cast<U *>(rows.ids), const_cast<U *>(rows.flags),
      const_cast<U *>(rows.values), d4, v40, d8, radius, ec);
  auto *end = offset(bank, 0x9860);
  U total = 0;
  U counts = home[1];
  for (U excluded = 0;
       static_cast<std::int32_t>(excluded) < static_cast<std::int32_t>(home[8]);
       ++excluded, counts += 4u) {
    U row = 0;
    field(ptr(counts)) = 0;
    for (U group = 0;
         static_cast<std::int32_t>(group) < static_cast<std::int32_t>(groups);
         ++group) {
      if (static_cast<std::int32_t>(rows.kinds[row]) >= 2) {
        row += rows.lengths[group];
        continue;
      }
      const U length = rows.lengths[group];
      const U mask = group_mask(rows, row, length);
      U key[2] = {field(ptr(home[7]), excluded * 4u), mask};
      auto *found = find_record(bank, key);
      if (found == end) {
        row -= length;
        auto *link = build_group(rows, row, length);
        if (!link)
          continue;
        insert_record(bank, key, link);
        publish_new(link, home[0]);
      } else {
        const U slot = home[0];
        field(ptr(slot)) = field(found, 24);
        home[0] = slot + 4u;
        field(found, 28) = 1;
      }
      ++total;
      field(ptr(counts)) = field(ptr(counts)) + 1u;
    }
  }
  U row = 0;
  const U final_counts = home[1];
  field(ptr(final_counts), home[8] * 4u) = 0;
  for (U group = 0;
       static_cast<std::int32_t>(group) < static_cast<std::int32_t>(groups);
       ++group) {
    if (static_cast<std::int32_t>(rows.kinds[row]) < 2) {
      if (home[8]) {
        row += rows.lengths[group];
        continue;
      }
      const U length = rows.lengths[group];
      const U mask = group_mask(rows, row, length);
      U key[2] = {home[9], mask};
      auto *found = find_record(bank, key);
      if (found == end) {
        row -= length;
        auto *link = build_group(rows, row, length);
        if (!link)
          continue;
        key[0] = home[9];
        insert_record(bank, key, link);
        publish_new(link, home[0]);
        ++total;
        auto *count = ptr(home[1]);
        field(count) = field(count) + 1u;
      } else {
        const U slot = home[0];
        field(ptr(slot)) = field(found, 24);
        field(found, 28) = 1;
        auto *count = ptr(home[1]);
        home[0] = slot + 4u;
        ++total;
        field(count) = field(count) + 1u;
      }
    } else {
      const U id = rows.groups[row], flags = rows.flags[row];
      const U mask = (id << 8) | flags;
      U key[2] = {home[9], mask};
      auto *found = find_record(bank, key);
      if (found == end) {
        auto *link = build_variant(rows, row, group, id, flags);
        if (!link)
          continue;
        key[0] = home[9];
        key[1] = mask;
        insert_record(bank, key, link);
        publish_new(link, home[0]);
        ++total;
      } else {
        const U slot = home[0];
        field(ptr(slot)) = field(found, 24);
        field(found, 28) = 1;
        home[0] = slot + 4u;
        ++total;
        row += rows.lengths[group];
      }
    }
  }
  return static_cast<std::int32_t>(total);
}
} // namespace nr2003::server

#pragma optimize("", on)
#pragma runtime_checks("", restore)
