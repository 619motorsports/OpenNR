#include "recording_effect_queue.h"

namespace nr2003::network {
// NR2003.exe 00E7B688..00E7D097: four pool words and 64 slots of 0x68 bytes.
alignas(4) std::uint8_t scene_free_head_00e7b688[0x1a10]{};
// NR2003.exe 00E7D0B0..00E7D0B3: the separately published pool pointer.
alignas(4) std::uint8_t scene_free_cell_00e7d0b0[4]{};
namespace {
volatile std::uint32_t& word(void* p){return *static_cast<volatile std::uint32_t*>(p);}
void* pointer(std::uint32_t p){return reinterpret_cast<void*>(p);}
std::uint32_t address(void* p){return reinterpret_cast<std::uintptr_t>(p);}
}
// NR2003.exe 005AE340, 69 bytes. The stride receives a fresh read in every iteration.
void __cdecl initialize_scene_effect_pool_005ae340() {
    auto at=address(scene_free_head_00e7b688)+0x10u;
    word(scene_free_head_00e7b688+4)=at;
    word(scene_free_head_00e7b688+8)=0x1a00;
    word(scene_free_head_00e7b688+12)=0x68;
    auto stride=0x68u;
    do {
        word(pointer(at))=at+stride;
        stride=word(scene_free_head_00e7b688+12);at+=stride;
    }while(at<address(scene_free_head_00e7b688)+0x1a10u);
    word(pointer(at-stride))=0;
    word(scene_free_head_00e7b688)=word(scene_free_head_00e7b688+4);
}
// NR2003.exe 005AE3B0, five-byte tail entry. The publisher already has source.
void __cdecl start_scene_effect_pool_005ae3b0(){initialize_scene_free_cell_005ae3c0();}
// NR2003.exe 005AE3D0, 20 bytes. The size word is present but ignored.
void* __cdecl allocate_scene_effect_005ae3d0(std::uint32_t) {
    auto* pool=pointer(word(scene_free_cell_00e7d0b0));
    const auto node=word(pool);
    if(node!=0)word(pool)=word(pointer(node));
    return pointer(node);
}
// NR2003.exe 005AE3F0, 16 bytes. Preserve the captured pool pointer across both stores.
void __cdecl recycle_scene_effect_005ae3f0(void* node,std::uint32_t) {
    auto* pool=pointer(word(scene_free_cell_00e7d0b0));
    word(node)=word(pool);word(pool)=address(node);
}
}
