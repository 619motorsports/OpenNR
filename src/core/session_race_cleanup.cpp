#include "../platform/msvc_alias.h"
#include "session_race_cleanup.h"
#include "car_resources.h"
#include "crt_startup.h"
#include "game_session_lifecycle.h"

#if defined(NR2003_SERVER_FOREGROUND)
// Call the named import thunk so each free reads the IAT at the call site.
void __cdecl _memFree(void *);
#define RACE_CLEANUP_EDITION(main, server) server
namespace nr2003::server {
bool __cdecl release_resource_005d3970(core::ReferenceResource *);
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);
#else
#define RACE_CLEANUP_EDITION(main, server) main
namespace nr2003::core {
#endif

#define RACE_PRIMARY                                                           \
  RACE_CLEANUP_EDITION(session_race_primary_00d7cb48,                          \
                       session_race_primary_00d7bbb8)
#define RACE_SECONDARY                                                         \
  RACE_CLEANUP_EDITION(session_race_secondary_00d7cb34,                        \
                       session_race_secondary_00d7bba4)
#define RACE_ACTIVE                                                            \
  RACE_CLEANUP_EDITION(session_race_active_00d7cb5c,                           \
                       session_race_active_00d7bbcc)
#define RACE_ALLOCATOR_BASE                                                    \
  RACE_CLEANUP_EDITION(session_race_allocator_00fa9d00,                        \
                       session_race_allocator_00fa8d60)
#define RACE_ALLOCATOR_GUARD                                                   \
  RACE_CLEANUP_EDITION(session_race_allocator_guard_00fa9d15,                  \
                       session_race_allocator_guard_00fa8d75)
#define RACE_ALLOCATOR                                                         \
  RACE_CLEANUP_EDITION(session_race_allocator_00587700,                        \
                       session_race_allocator_00587210)
#define RACE_ALLOCATOR_EXIT                                                    \
  RACE_CLEANUP_EDITION(session_race_allocator_exit_00587730,                   \
                       session_race_allocator_exit_00587240)
#define RACE_FREE_NODES                                                        \
  RACE_CLEANUP_EDITION(free_session_race_nodes_00587670,                       \
                       free_session_race_nodes_00587180)
#define RACE_REGISTER_EXIT                                                     \
  RACE_CLEANUP_EDITION(register_exit_006c4f40, register_exit_006c4a50)
#define RACE_RELEASE_RESOURCE                                                  \
  RACE_CLEANUP_EDITION(release_resource_005d3e60, release_resource_005d3970)
#define RACE_FREE_MEMORY                                                       \
  RACE_CLEANUP_EDITION(memory_free_005cfccc, ::_memFree) // Server 005CF7DC.

namespace {
using core::SessionRaceNode;
using core::SessionRaceTree;

template <class T> T volatile &field(void *object, std::uint32_t offset) {
  return *reinterpret_cast<T volatile *>(static_cast<std::uint8_t *>(object) +
                                         offset);
}
SessionRaceNode *root(SessionRaceTree &tree) {
  return field<SessionRaceNode *>(&tree, 12);
}
#pragma pack(push, 1)
struct PayloadResourceField {
  core::ReferenceResource *value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((alignof(PayloadResourceField) == 1 &&
              sizeof(PayloadResourceField) == 4), "");

core::ReferenceResource *payload_resource(void *payload) {
  // The stock dword load at +0x211 is unaligned.
  return reinterpret_cast<const volatile PayloadResourceField *>(
             static_cast<const std::uint8_t *>(payload) + 0x211)
      ->value;
}
void release_payload(SessionRaceNode *node) {
  auto *payload = field<void *>(node, 16);
  if (payload != nullptr) {
    auto *resource = payload_resource(payload);
    if (resource != nullptr)
      RACE_RELEASE_RESOURCE(resource);
    RACE_FREE_MEMORY(payload);
  }
}
} // namespace

// Main 00587730 / Server 00587240 contains only RET.
void __cdecl RACE_ALLOCATOR_EXIT() {}

// Main 00587700..00587728 / Server 00587210..00587238.
void *__cdecl RACE_ALLOCATOR() {
  const auto guard = RACE_ALLOCATOR_GUARD;
  if ((guard & 1u) == 0) {
    RACE_ALLOCATOR_GUARD = guard | 1u;
    RACE_REGISTER_EXIT(RACE_ALLOCATOR_EXIT);
  }
  return RACE_ALLOCATOR_BASE;
}

// Main 00587670..005876FA / Server 00587180..0058720A: ECX is the tree,
// EDX is unused, and RET 4 pops the node. The guard reload follows
// registration.
void __fastcall RACE_FREE_NODES(SessionRaceTree *tree, void *,
                                SessionRaceNode *node) {
  if (node == nullptr)
    return;
  auto *child = field<SessionRaceNode *>(node, 8);
  if (child != nullptr)
    RACE_FREE_NODES(tree, nullptr, child);
  child = field<SessionRaceNode *>(node, 12);
  field<SessionRaceNode *>(node, 8) = nullptr;
  if (child != nullptr)
    RACE_FREE_NODES(tree, nullptr, child);
  field<SessionRaceNode *>(node, 12) = nullptr;
  const auto guard = RACE_ALLOCATOR_GUARD;
  if ((guard & 1u) == 0) {
    RACE_ALLOCATOR_GUARD = guard | 1u;
    RACE_REGISTER_EXIT(RACE_ALLOCATOR_EXIT);
    const auto next_guard = RACE_ALLOCATOR_GUARD;
    if ((next_guard & 1u) == 0) {
      RACE_ALLOCATOR_GUARD = next_guard | 1u;
      RACE_REGISTER_EXIT(RACE_ALLOCATOR_EXIT);
    }
  }
  RACE_FREE_MEMORY(node);
  tree->count = tree->count - 1u;
}

// Main 00586EB0..00587008 / Server 005869C0..00586B18 retain distinct teardown
// routes.
void __cdecl RACE_CLEANUP_EDITION(close_session_race_00586eb0,
                                  close_session_race_005869c0)() {
  if (RACE_ACTIVE == 0)
    return;
  auto *node = root(RACE_PRIMARY);
  auto *end = &RACE_PRIMARY.sentinel;
  if (node != nullptr) {
    for (node = menus::bff_minimum_0045b2b0(node); node != end;
         node = menus::bff_successor_0045b280(node))
      release_payload(node);
  }
  RACE_FREE_NODES(&RACE_PRIMARY, nullptr, root(RACE_PRIMARY));
  auto *cached_root = root(RACE_SECONDARY);
  field<SessionRaceNode *>(&RACE_PRIMARY, 12) = nullptr;
  end = &RACE_SECONDARY.sentinel;
  if (cached_root != nullptr) {
    node = menus::bff_minimum_0045b2b0(cached_root);
    cached_root = root(RACE_SECONDARY);
  } else
    node = end;
  while (node != end) {
    auto *payload = field<void *>(node, 16);
    if (payload != nullptr) {
      auto *resource = payload_resource(payload);
      if (resource != nullptr)
        RACE_RELEASE_RESOURCE(resource);
      RACE_FREE_MEMORY(payload);
      cached_root = root(RACE_SECONDARY);
    }
    auto *child = field<SessionRaceNode *>(node, 12);
    if (child != nullptr) {
      node = child;
      while ((child = field<SessionRaceNode *>(node, 8)) != nullptr)
        node = child;
    } else {
      auto *parent = field<SessionRaceNode *>(node, 4);
      while (node == field<SessionRaceNode *>(parent, 12)) {
        node = parent;
        parent = field<SessionRaceNode *>(parent, 4);
      }
      node = parent;
    }
  }
  if (cached_root != nullptr) {
    auto *child = field<SessionRaceNode *>(cached_root, 8);
    if (child != nullptr)
      RACE_FREE_NODES(&RACE_SECONDARY, nullptr, child);
    child = field<SessionRaceNode *>(cached_root, 12);
    field<SessionRaceNode *>(cached_root, 8) = nullptr;
    if (child != nullptr)
      RACE_FREE_NODES(&RACE_SECONDARY, nullptr, child);
    field<SessionRaceNode *>(cached_root, 12) = nullptr;
    RACE_ALLOCATOR();
    RACE_ALLOCATOR();
    RACE_FREE_MEMORY(cached_root);
    RACE_SECONDARY.count = RACE_SECONDARY.count - 1u;
  }
  field<SessionRaceNode *>(&RACE_SECONDARY, 12) = nullptr;
  RACE_ACTIVE = 0;
}
}
