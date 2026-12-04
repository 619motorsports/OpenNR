#include "ogl_display_modes.h"
#include "ogl_texture_interface.h"
#include "ogl_crt_error.h"
#include <GL/gl.h>
#include <intrin.h>
#include "ogl_profile_export_leaves.h"
#include "ogl_compiled_state.h"
#include "ogl_display_adapter.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_named_resource_virtuals.h"
#include "ogl_screenshot.h"
#include "ogl_display_profile.h"
#include "ogl_startup_profile.h"
#include "ogl_crt_format.h"
#include "ogl_rts_program_profile.h"

#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 10009CD0..10009D4A, 123 bytes. Allocation overwrites the real public output word.
__declspec(noinline) std::uint32_t __fastcall create_ogl_display_adapter_10009cd0(void*,void*,void**) {
    auto** argument=reinterpret_cast<void**>(_AddressOfReturnAddress())+1;
    auto** output=static_cast<void**>(*argument);
    *reinterpret_cast<void* volatile*>(output)=nullptr;
    if (!ogl_mem_allocate_10057d0e(argument,52)) return 0;
    auto* object=*reinterpret_cast<void* volatile*>(argument);
    if (!object) return 0;
    ogl_frame_field<void*>(object,0)=ogl_named_resource_table_10065550;
    ogl_frame_field<std::uint32_t>(object,8)=1;
    ogl_frame_field<void*>(object,4)=ogl_named_resource_table_100656d8;
    ogl_frame_field<std::uint32_t>(object,12)=0;
    ogl_frame_field<std::uint32_t>(object,16)=0;
    ogl_frame_field<const void*>(object,0)=ogl_display_adapter_table_1006575c;
    ogl_frame_field<const void*>(object,4)=ogl_display_adapter_reference_table_10065750;
    ogl_frame_field<std::uint8_t>(object,20)=0;
    if (enumerate_ogl_display_modes_1000a4c0(object)==1) {
        *reinterpret_cast<void* volatile*>(output)=object;
        return 1;
    }
    auto* table=ogl_frame_field<void**>(object,0);
    using Release=std::uint32_t (__thiscall*)(void*);
    reinterpret_cast<Release>(table[1])(object);
    return 0;
}

// rend_ogl.dll 1000A6B0..1000A722, 115 bytes. The receiver is the secondary interface at allocation + 4.
void __fastcall destroy_ogl_display_adapter_1000a6b0(void* reference) {
    const auto count=ogl_frame_field<std::uint32_t>(reference,8);
    ogl_frame_field<const void*>(reference,static_cast<std::size_t>(-4))=ogl_display_adapter_table_1006575c;
    ogl_frame_field<const void*>(reference,0)=ogl_display_adapter_reference_table_10065750;
    std::uint32_t index=0;
    if (count) {
        std::uint32_t total;
        do {
            auto* array=ogl_frame_field<void*>(reference,12);
            auto* mode=ogl_frame_field<void*>(array,index*4);
            if (mode) {
                ogl_frame_field<const void*>(mode,0)=ogl_display_mode_table_10065798;
                ogl_mem_free_10057d08(mode);
            }
            array=ogl_frame_field<void*>(reference,12);
            total=ogl_frame_field<std::uint32_t>(reference,8);
            ogl_frame_field<void*>(array,index*4)=nullptr;
            ++index;
        } while (index<total);
    }
    auto* array=ogl_frame_field<void*>(reference,12);
    ogl_frame_field<std::uint32_t>(reference,8)=0;
    if (array) ogl_mem_free_10057d08(array);
    const auto allocation=reinterpret_cast<std::uintptr_t>(reference)-4u;
    ogl_frame_field<void*>(reference,12)=nullptr;
    destroy_ogl_named_base_10005f60(allocation?reference:nullptr);
}

// rend_ogl.dll 1000A780..1000A7A5, 38 bytes. The flag byte is read after all destructor callbacks.
__declspec(noinline) void* __fastcall delete_ogl_display_adapter_1000a780(void* reference,void*,std::uint32_t) {
    auto* flags=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    destroy_ogl_display_adapter_1000a6b0(reference);
    const auto allocation=reinterpret_cast<std::uintptr_t>(reference)-4u;
    const auto flag=*reinterpret_cast<volatile std::uint8_t*>(flags);
    if ((flag&1u) && allocation) ogl_mem_free_10057d08(reinterpret_cast<void*>(allocation));
    return reinterpret_cast<void*>(allocation);
}

// rend_ogl.dll 1000A730..1000A748, 25 bytes. The unsigned bound precedes the array read.
void* __fastcall get_ogl_display_mode_1000a730(void* object,void*,std::uint32_t index) {
    if (index>=ogl_frame_field<std::uint32_t>(object,12)) return nullptr;
    auto* array=ogl_frame_field<void*>(object,16);
    return ogl_frame_field<void*>(array,index*4);
}

// rend_ogl.dll 1000A6A0..1000A6AA, 11 bytes. The native predicate returns its boolean in AL.
bool __fastcall has_ogl_display_capability_1000a6a0(void*) {
    return ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60,0x13)==0;
}

// rend_ogl.dll 1000A760..1000A774, 21 bytes. Native code tests only the low public byte.
__declspec(noinline) const char* __fastcall get_ogl_display_label_1000a760(void*,void*,std::uint32_t) {
    auto* option=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    return *option?ogl_display_label_1006e594:ogl_display_label_1006e58c;
}
}
#pragma optimize("", on)

