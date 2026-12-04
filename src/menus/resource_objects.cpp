#include "resource_objects.h"

namespace nr2003 {
namespace menus {

void __cdecl mem_free_005cfccc(void* allocation);
void* __cdecl create_wave_004ed370(PapyFile* file, float scale, std::int32_t argument_3,
                                 std::int32_t argument_4);

void __fastcall initialize_resource_00611d90(Resource* object) {
    object->table = base_resource_table_006f8da4;
    object->references = 0;
    object->type = 0;
}

Resource* __fastcall initialize_bitmap_0061b660(Resource* object) {
    initialize_resource_00611d90(object);
    object->table = bitmap_resource_table_006faa70;
    reinterpret_cast<BitmapResource*>(object)->bitmap = nullptr;
    return object;
}

Resource* __fastcall initialize_bff_005f9f70(Resource* object) {
    initialize_resource_00611d90(object);
    auto* bff = reinterpret_cast<BffResource*>(object);
    bff->tree.count = 0;
    bff->tree.sentinel = {};
    bff->tree.sentinel.parent = &bff->tree.sentinel;
    object->table = bff_resource_table_006f8d98;
    bff->bitmap = nullptr;
    bff->valid = 0;
    return object;
}

bool __fastcall valid_bitmap_0061b7f0(BitmapResource* object) {
    return object->bitmap != nullptr;
}

std::uint8_t __fastcall valid_bff_005fab10(BffResource* object) {
    return object->valid;
}

bool __fastcall valid_wave_00612c60(BitmapResource* object) {
    return object->bitmap != nullptr;
}

void __fastcall dispose_bitmap_0061b680(BitmapResource* object) {
    object->base.table = bitmap_resource_table_006faa70;
    if (object->bitmap != nullptr) {
        using Release = void (__thiscall*)(void*);
        void** table = *static_cast<void***>(object->bitmap);
        reinterpret_cast<Release>(table[1])(object->bitmap);
        object->bitmap = nullptr;
    }
    object->base.table = base_resource_table_006f8da4;
}

Resource* __fastcall destroy_base_005fab50(Resource* object, void*, std::uint8_t flags) {
    object->table = base_resource_table_006f8da4;
    if ((flags & 1u) != 0) mem_free_005cfccc(object);
    return object;
}

BitmapResource* __fastcall destroy_bitmap_0061b800(BitmapResource* object, void*, std::uint8_t flags) {
    dispose_bitmap_0061b680(object);
    if ((flags & 1u) != 0 && object != nullptr) mem_free_005cfccc(object);
    return object;
}

BffResource* __fastcall destroy_bff_005fab20(BffResource* object, void*, std::uint8_t flags) {
    dispose_bff_005fa0c0(object);
    if ((flags & 1u) != 0 && object != nullptr) mem_free_005cfccc(object);
    return object;
}

BitmapResource* __fastcall destroy_wave_00612c70(BitmapResource* object, void*, std::uint8_t flags) {
    object->base.table = wave_resource_table_006fa01c;
    if (object->bitmap != nullptr) {
        using Destroy = void (__thiscall*)(void*, std::uint32_t);
        void** table = *static_cast<void***>(object->bitmap);
        reinterpret_cast<Destroy>(table[0])(object->bitmap, 1);
    }
    object->base.table = base_resource_table_006f8da4;
    if ((flags & 1u) != 0) mem_free_005cfccc(object);
    return object;
}

bool __fastcall read_wave_00619c90(BitmapResource* object, void*, PapyFile* file) {
    if (file == nullptr) return false;
    object->bitmap = create_wave_004ed370(file, 1.0f, 0, -1);
    return object->bitmap != nullptr;
}

}
}
