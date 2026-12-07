#pragma once
#include "../platform/msvc_alias.h"

#include "resource_manager.h"

namespace nr2003 {
namespace menus {

struct PapyFile;

struct BitmapResource {
    Resource base;
    void* bitmap;
};

#pragma pack(push, 1)
struct BffResource {
    Resource base;
    std::uint8_t unknown_0c[0x10];
    ResourceTree tree;
    void* bitmap;
    std::uint8_t valid;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(BitmapResource) == 0x10), "Bitmap resource size");
NR_ASSERT_LAYOUT_32((offsetof(BitmapResource, bitmap) == 0x0C), "Bitmap object offset");
NR_ASSERT_LAYOUT_32((sizeof(BffResource) == 0x35), "Bff resource size");
NR_ASSERT_LAYOUT_32((offsetof(BffResource, tree) == 0x1C), "Bff tree offset");
NR_ASSERT_LAYOUT_32((offsetof(BffResource, bitmap) == 0x30), "Bff bitmap offset");
NR_ASSERT_LAYOUT_32((offsetof(BffResource, valid) == 0x34), "Bff flag offset");

extern void* base_resource_table_006f8da4[3];
extern void* bitmap_resource_table_006faa70[3];
extern void* bff_resource_table_006f8d98[3];
extern void* wave_resource_table_006fa01c[3];

void __fastcall initialize_resource_00611d90(Resource* object);
Resource* __fastcall initialize_bitmap_0061b660(Resource* object);
Resource* __fastcall initialize_bff_005f9f70(Resource* object);
void __fastcall dispose_bitmap_0061b680(BitmapResource* object);
void __fastcall dispose_bff_005fa0c0(BffResource* object);

bool __fastcall valid_bitmap_0061b7f0(BitmapResource* object);
std::uint8_t __fastcall valid_bff_005fab10(BffResource* object);
bool __fastcall valid_wave_00612c60(BitmapResource* object);

// The unused second parameter retains EDX for the original member-call ABI.
bool __fastcall read_bitmap_0061b6b0(BitmapResource* object, void*, PapyFile* file);
bool __fastcall read_bff_005f9fa0(BffResource* object, void*, PapyFile* file);
bool __fastcall read_wave_00619c90(BitmapResource* object, void*, PapyFile* file);
Resource* __fastcall destroy_base_005fab50(Resource* object, void*, std::uint8_t flags);
BitmapResource* __fastcall destroy_bitmap_0061b800(BitmapResource* object, void*, std::uint8_t flags);
BffResource* __fastcall destroy_bff_005fab20(BffResource* object, void*, std::uint8_t flags);
BitmapResource* __fastcall destroy_wave_00612c70(BitmapResource* object, void*, std::uint8_t flags);
void __cdecl pure_call_006c4ac0();

}
}
