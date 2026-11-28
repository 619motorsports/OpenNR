#pragma once
#include "track_model_resources.h"
#include <cstddef>

namespace nr::physics {
#pragma pack(push, 1)
struct PersistentArchiveNodeView {
    volatile std::uint32_t field_00;
    void* volatile field_04;
    PersistentArchiveNodeView* volatile left;
    PersistentArchiveNodeView* volatile right;
};
struct PersistentArchiveFrame {
    void* volatile file;
    volatile std::uint8_t field_04;
    volatile std::uint32_t field_05;
    volatile std::uint8_t close_required;
    volatile std::uint8_t field_0a;
    volatile std::uint32_t field_0b;
    volatile std::uint32_t buckets[0x1000];
    volatile std::uint32_t field_400f;
    PersistentArchiveNodeView first_tree;
    volatile std::uint32_t field_4023;
    PersistentArchiveNodeView second_tree;
};
#pragma pack(pop)
static_assert(sizeof(PersistentArchiveNodeView) == 0x10);
static_assert(offsetof(PersistentArchiveNodeView, left) == 8);
static_assert(offsetof(PersistentArchiveNodeView, right) == 0xc);
static_assert(offsetof(PersistentArchiveFrame, close_required) == 9);
static_assert(offsetof(PersistentArchiveFrame, buckets) == 0xf);
static_assert(offsetof(PersistentArchiveFrame, first_tree) == 0x4013);
static_assert(offsetof(PersistentArchiveFrame, second_tree) == 0x4027);
static_assert(sizeof(PersistentArchiveFrame) == 0x4037);

extern volatile std::uint8_t persistent_tree_guard_00fa2956;
extern volatile std::uint8_t persistent_tree_guard_00fa2955;
void __cdecl persistent_tree_exit_00402c60();
void __cdecl persistent_tree_exit_00402c50();
void __fastcall free_persistent_first_tree_00402ad0(
    PersistentArchiveNodeView*, void*, PersistentArchiveNodeView*);
void __fastcall free_persistent_second_tree_00402b60(
    PersistentArchiveNodeView*, void*, PersistentArchiveNodeView*);
}

namespace nr2003::server {
using nr::physics::PersistentArchiveNodeView;
void __fastcall free_persistent_first_tree_00402ad0(
    PersistentArchiveNodeView*, void*, PersistentArchiveNodeView*);
void __fastcall free_persistent_second_tree_00402b60(
    PersistentArchiveNodeView*, void*, PersistentArchiveNodeView*);
}
