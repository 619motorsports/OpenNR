#include "ogl_infinite_light.h"
#include "ogl_compiled_state.h"
#include "ogl_named_resource.h"
#include "physics/track_links.h"
#include <intrin.h>

#pragma optimize("",off)
namespace nr::graphics {
// rend_ogl.dll 1000FB90..1000FC15, 134 bytes. Publication precedes the final table and field writes.
__declspec(noinline) std::uint32_t __fastcall create_ogl_infinite_light_1000fb90(void* renderer,void*,void**) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    void* allocation=renderer;
    if (!ogl_mem_allocate_10057d0e(&allocation,48) || !allocation) {
        auto** output=reinterpret_cast<void**>(*arguments);
        *reinterpret_cast<void* volatile*>(output)=nullptr;
        return 0;
    }
    auto** output=reinterpret_cast<void**>(*arguments);
    ogl_frame_field<void*>(allocation,0)=ogl_named_resource_table_10065550;
    ogl_frame_field<std::uint32_t>(allocation,8)=1;
    ogl_frame_field<void*>(allocation,4)=ogl_pool_table_100658bc;
    *reinterpret_cast<void* volatile*>(output)=allocation;
    ogl_frame_field<const void*>(allocation,0)=ogl_infinite_light_table_100658a8;
    ogl_frame_field<const void*>(allocation,4)=ogl_infinite_light_reference_table_100658a0;
    ogl_frame_field<std::uint32_t>(allocation,36)=0x3f800000;
    ogl_frame_field<std::uint32_t>(allocation,40)=0;
    ogl_frame_field<std::uint32_t>(allocation,44)=0;
    ogl_frame_field<std::uint32_t>(allocation,20)=0;
    ogl_frame_field<std::uint32_t>(allocation,16)=0;
    ogl_frame_field<std::uint32_t>(allocation,12)=0;
    ogl_frame_field<std::uint32_t>(allocation,32)=0;
    ogl_frame_field<std::uint32_t>(allocation,28)=0;
    ogl_frame_field<std::uint32_t>(allocation,24)=0;
    return 1;
}

// rend_ogl.dll 10010180..100101A0, 33 bytes. Public words retain their interleaved read/store order.
__declspec(noinline) void __fastcall set_ogl_infinite_light_direction_10010180(void* object,void*,std::uint32_t,std::uint32_t,std::uint32_t) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto a=arguments[0];
    auto* direction=static_cast<std::uint8_t*>(object)+36;
    ogl_frame_field<std::uint32_t>(direction,0)=a;
    const auto b=arguments[1];
    ogl_frame_field<std::uint32_t>(object,40)=b;
    const auto c=arguments[2];
    ogl_frame_field<std::uint32_t>(object,44)=c;
    // OGL 10057E50 and Main 005F6A70 match across all 101 bytes after the two proved constant relocations.
    nr::physics::normalize_track_vector_005f6a70(reinterpret_cast<float*>(direction));
}

// rend_ogl.dll 100101B0..100101C9, 26 bytes. Forward DWORD copies preserve partial overlap.
void __fastcall set_ogl_infinite_light_first_vector_100101b0(void* object,void*,const void* source) {
    auto* input=const_cast<void*>(source);
    ogl_frame_field<std::uint32_t>(object,12)=ogl_frame_field<std::uint32_t>(input,0);
    ogl_frame_field<std::uint32_t>(object,16)=ogl_frame_field<std::uint32_t>(input,4);
    ogl_frame_field<std::uint32_t>(object,20)=ogl_frame_field<std::uint32_t>(input,8);
}

// rend_ogl.dll 100101D0..100101E9, 26 bytes.
void __fastcall set_ogl_infinite_light_second_vector_100101d0(void* object,void*,const void* source) {
    auto* input=const_cast<void*>(source);
    ogl_frame_field<std::uint32_t>(object,24)=ogl_frame_field<std::uint32_t>(input,0);
    ogl_frame_field<std::uint32_t>(object,28)=ogl_frame_field<std::uint32_t>(input,4);
    ogl_frame_field<std::uint32_t>(object,32)=ogl_frame_field<std::uint32_t>(input,8);
}

// rend_ogl.dll 100101F0..100101F5, six bytes.
const char* __fastcall get_ogl_infinite_light_name_100101f0(void*) {return ogl_infinite_light_name_1006ecf8;}

// rend_ogl.dll 10010200..10010230, 49 bytes. Read the actual flag byte after the base table store.
__declspec(noinline) void* __fastcall delete_ogl_infinite_light_10010200(void* reference,void*,std::uint32_t) {
    auto* flags=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    const auto allocation=reinterpret_cast<std::uintptr_t>(reference)-4u;
    ogl_frame_field<void*>(allocation?reference:nullptr,0)=ogl_pool_table_100658bc;
    const auto flag=*flags;
    if ((flag&1u) && allocation) ogl_mem_free_10057d08(reinterpret_cast<void*>(allocation));
    return reinterpret_cast<void*>(allocation);
}

// rend_ogl.dll 10010240..1001025F, 32 bytes. The flag byte is captured before the table store.
__declspec(noinline) void* __fastcall delete_ogl_reference_base_10010240(void* object,void*,std::uint32_t) {
    auto* flags=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    const auto flag=*flags;
    ogl_frame_field<void*>(object,0)=ogl_pool_table_100658bc;
    if (flag&1u) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 10010260..10010267, eight bytes.
void __fastcall retain_ogl_light_10010260(void* object) {
    add_reference_ogl_object_100060d0(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object)+4u));
}

// rend_ogl.dll 10010270..1001028C, 29 bytes. Null retains the canonical release behavior.
bool __fastcall release_ogl_light_10010270(void* object) {
    return release_ogl_object_100060a0(object?reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object)+4u):nullptr);
}
}
