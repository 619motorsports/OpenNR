#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr::graphics {

#pragma pack(push, 1)
struct OglTrackListLink {
    OglTrackListLink* previous;
    OglTrackListLink* next;
};

struct OglTrackListNode {
    OglTrackListLink link;
    void* payload;
};

struct OglTrackList {
    OglTrackListLink end;
    std::uint32_t count;
    void* allocator;
};

struct OglTrackTreeLink {
    std::uint32_t color;
    OglTrackTreeLink* parent;
    OglTrackTreeLink* left;
    OglTrackTreeLink* right;
};

struct OglTrackTree {
    std::uint32_t count;
    OglTrackTreeLink end; // left is the root; parent points back to end.
};

struct OglTrackTreeEntry {
    double key;
    void* descriptor; // the tree never takes ownership
};

struct OglTrackSectionBuilder {
    void* archive;
    OglTrackList sections;
    OglTrackList components;
    OglTrackTree tree;
    OglTrackTreeLink* cursor;
    std::uint8_t grouped;
    OglTrackListLink* previous_section;
    OglTrackListLink* current_section;
    void* context;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(OglTrackListNode) == 0x0c && offsetof(OglTrackListNode, payload) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(OglTrackList) == 0x10 && offsetof(OglTrackList, count) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(OglTrackTree) == 0x14 && offsetof(OglTrackTree, end) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(OglTrackTreeEntry) == 0x0c && offsetof(OglTrackTreeEntry, descriptor) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTrackSectionBuilder, sections) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTrackSectionBuilder, components) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTrackSectionBuilder, tree) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTrackSectionBuilder, cursor) == 0x38), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTrackSectionBuilder, previous_section) == 0x3d), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTrackSectionBuilder, current_section) == 0x41), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTrackSectionBuilder, context) == 0x45), "");
NR_ASSERT_LAYOUT_32((sizeof(OglTrackSectionBuilder) == 0x49), ""); // next stack record begins at +0x50

// ECX is the raw record. The unused EDX argument keeps all six inputs on the stack (RET 18h).
// After construction neither the record nor its embedded list/tree sentinels can be moved.
OglTrackSectionBuilder* __fastcall construct_ogl_track_section_builder_1003e290(
    OglTrackSectionBuilder*, void*, void* context, void* archive,
    void* const* first, std::int32_t first_count, void* const* second, std::int32_t second_count);
std::uint32_t __fastcall build_ogl_track_section_1003e450(OglTrackSectionBuilder*);

void* __fastcall construct_ogl_track_segment_1003a400(void*, void*, std::uint8_t, void*, void*, void*,
    void*, void*, void*, void*, void*);
void* __fastcall construct_ogl_track_gap_1003a740(void*, void*, std::uint8_t, double, double,
    void*, void*, void*, void*, void*, void*, std::uint8_t, void*,
    double, double, std::uint8_t, void*);

// Getters return borrowed node/sentinel pointers in *out and the address of out in EAX.
// Nodes are traversed through +4; payloads are at +8 and are not refcounted by the lists.
// Section nodes are newest first. Component nodes are in creation order.
std::uint32_t __fastcall count_ogl_track_sections_1003f060(const OglTrackSectionBuilder*);
void** __fastcall first_ogl_track_section_1003f070(OglTrackSectionBuilder*, void*, void** out);
void** __fastcall end_ogl_track_sections_1003f080(OglTrackSectionBuilder*, void*, void** out);
std::uint32_t __fastcall count_ogl_track_components_1003f090(const OglTrackSectionBuilder*);
void** __fastcall first_ogl_track_component_1003f0a0(OglTrackSectionBuilder*, void*, void** out);
void** __fastcall end_ogl_track_components_1003f0b0(OglTrackSectionBuilder*, void*, void** out);

// After a successful build, transfer the payloads or discard them, then destroy the builder.
// Discard frees payloads only; destroy frees list and tree nodes, not the record or descriptors.
void discard_ogl_track_section_payloads(OglTrackSectionBuilder*);
void destroy_ogl_track_section_builder(OglTrackSectionBuilder*);

// Shared with the second track builder. Tree insertion consumes 12 input bytes, not ownership.
void* __fastcall insert_ogl_track_tree_10042d00(void* tree, void*, void* output, const void* key_and_payload);
void __fastcall clear_ogl_track_tree_10042f30(void* tree, void*, void* root);
void __fastcall destroy_ogl_track_tree_10042b90(void* tree);
void* __fastcall construct_ogl_track_component_1003dd90(void* component, void*, void* reader,
    const void* previous_section, const void* current_section);
// Releases owned reader and subrecords, but neither frees the component nor the borrowed sections.
void __fastcall clear_ogl_track_component_1003e1d0(void* component);

extern volatile std::uint8_t ogl_track_list_guard_1018eded;
extern volatile std::uint8_t ogl_track_list_guard_1018edee;
extern std::uint8_t ogl_track_list_allocator_1018edf0[];
extern std::uint8_t ogl_track_list_allocator_1018ee00[];

} // namespace nr::graphics
