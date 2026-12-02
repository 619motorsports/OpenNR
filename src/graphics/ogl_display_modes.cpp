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
namespace {
template<class T> volatile T& word(void* p, std::uint32_t offset=0) {return ogl_frame_field<T>(p,offset);}
using Query = std::uint32_t (__thiscall*)(void*);
bool accepted_aspect(std::uint32_t width, std::uint32_t height) {
    const double ratio = static_cast<double>(width) / static_cast<double>(static_cast<std::int32_t>(height));
    const double lo_a = static_cast<double>(ogl_display_aspect_100657bc);
    const double hi_a = static_cast<double>(ogl_display_aspect_100657b8);
    const double lo_c = static_cast<double>(ogl_display_aspect_100657b4);
    const double hi_c = static_cast<double>(ogl_display_aspect_100657b0);
    return (ratio > hi_a) || (ratio > lo_a && ratio < hi_a) || (ratio > lo_c && ratio < hi_c);
}
struct ModeScratch {
    std::uint32_t index,count;
    std::uint8_t mode[148];
    void* modes[128];
};
static_assert(offsetof(ModeScratch,mode)==8 && offsetof(ModeScratch,modes)==0x9c && sizeof(ModeScratch)==0x29c);
}

// rend_ogl.dll 1000A350..1000A4BB, 364 bytes.
__declspec(noinline) std::uint32_t __fastcall insert_ogl_display_mode_1000a350(void* object,void*,void**,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t*) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto width=arguments[1];
    if (width<512) return 1;
    const auto height=arguments[2];
    if (height<384 || !accepted_aspect(width,height)) return 1;
    std::uint32_t index=0;
    auto* count=reinterpret_cast<std::uint32_t*>(arguments[4]);
    auto* modes=reinterpret_cast<void**>(arguments[0]);
    if (word<std::uint32_t>(count)) {
        do {
            auto* mode=word<void*>(modes,4*index);
            auto* table=word<Query*>(mode);
            const auto old_width=table[0](mode);
            if (width<=old_width) {
                if (width!=old_width) break;
                mode=word<void*>(modes,4*index);
                table=word<Query*>(mode);
                const auto old_height=table[1](mode);
                if (height<=old_height) {
                    if (height==old_height) return 1;
                    break;
                }
            }
            ++index;
            count=reinterpret_cast<std::uint32_t*>(arguments[4]);
        } while (index<word<std::uint32_t>(count));
    }
    const auto allocated=ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(const_cast<std::uint32_t*>(arguments+1)),16);
    if (allocated && arguments[1]) {
        auto* mode=reinterpret_cast<void*>(arguments[1]);
        word<const void*>(mode)=ogl_display_mode_base_table_100657a4;
        word<std::uint32_t>(mode,4)=0;word<std::uint32_t>(mode,8)=0;word<std::uint32_t>(mode,12)=0;
        const auto depth=arguments[3];
        word<const void*>(mode)=ogl_display_mode_table_10065798;
        word<std::uint32_t>(mode,8)=height;
        count=reinterpret_cast<std::uint32_t*>(arguments[4]);
        word<std::uint32_t>(mode,12)=depth;
        word<std::uint32_t>(mode,4)=width;
        const auto total=word<std::uint32_t>(count);
        for (auto cursor=total;cursor>index;--cursor) word<void*>(modes,4*cursor)=word<void*>(modes,4*(cursor-1));
        word<void*>(modes,4*index)=mode;
        word<std::uint32_t>(count)=total+1;
        return 1;
    }
    count=reinterpret_cast<std::uint32_t*>(arguments[4]);
    if (word<std::uint32_t>(count)) {
        auto* first=word<void*>(modes);
        if (first) {
            word<const void*>(first)=ogl_display_mode_table_10065798;
            ogl_mem_free_10057d08(first);
        }
        word<std::uint32_t>(count)=0;
        word<std::uint32_t>(object,12)=0;
    }
    return 0;
}

// rend_ogl.dll 1000A4C0..1000A692, 467 bytes.
std::uint32_t __fastcall enumerate_ogl_display_modes_1000a4c0(void* object) {
    ModeScratch scratch;
    for (std::uint32_t i=0;i<37;++i) word<std::uint32_t>(scratch.mode,4*i)=0;
    auto* renderer=reinterpret_cast<void* volatile&>(ogl_renderer_interface_10079e64);
    auto* table=word<void**>(renderer);
    word<std::uint16_t>(scratch.mode,36)=148;
    scratch.count=0;scratch.index=0;
    using GetDrawable=void* (__thiscall*)(void*);
    auto* drawable=reinterpret_cast<GetDrawable>(table[0x210/4])(renderer);
    std::uint32_t depth;
    if (drawable) {
        const auto dc=word<HDC>(drawable,12);
        depth=static_cast<std::uint32_t>(GetDeviceCaps(dc,12));
        auto* name=reinterpret_cast<const char*>(glGetString(0x1f01));
        if (name) {
            ogl_strncpy_10059c00(static_cast<char*>(object)+20,name,31);
            word<std::uint8_t>(object,51)=0;
        } else word<std::uint8_t>(object,20)=0;
    } else {
        const auto window=GetDesktopWindow();
        const auto dc=GetDC(window);
        depth=static_cast<std::uint32_t>(GetDeviceCaps(dc,12));
        ReleaseDC(window,dc);
        ogl_strncpy_10059c00(static_cast<char*>(object)+20,ogl_display_name_1006e598,31);
        word<std::uint8_t>(object,51)=0;
    }
    if (depth<16) depth=16;
    if (insert_ogl_display_mode_1000a350(object,nullptr,scratch.modes,512,384,depth,&scratch.count)!=1) return 0;
    auto total=scratch.count;
    if (total<128) {
        auto enumerate=&EnumDisplaySettingsA;
        do {
            if (!enumerate(nullptr,scratch.index,reinterpret_cast<DEVMODEA*>(scratch.mode))) break;
            if (word<std::uint32_t>(scratch.mode,104)==depth) {
                const auto height=word<std::uint32_t>(scratch.mode,112);
                const auto width=word<std::uint32_t>(scratch.mode,108);
                if (insert_ogl_display_mode_1000a350(object,nullptr,scratch.modes,width,height,depth,&scratch.count)!=1) return 0;
                total=scratch.count;
            }
            ++scratch.index;
        } while (total<128);
    }
    if (total>1) {
        const auto bytes=total*4;
        const auto allocated=ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&scratch.index),bytes);
        auto* output=allocated?reinterpret_cast<void*>(scratch.index):nullptr;
        word<void*>(object,16)=output;
        if (output) {
            for (std::uint32_t i=0;i<(bytes>>2);++i) word<std::uint32_t>(output,i*4)=word<std::uint32_t>(scratch.modes,i*4);
            word<std::uint32_t>(object,12)=total;
            return 1;
        }
    }
    for (std::uint32_t i=0;i<total;++i) {
        auto* mode=word<void*>(scratch.modes,i*4);
        if (mode) {
            word<const void*>(mode)=ogl_display_mode_table_10065798;
            ogl_mem_free_10057d08(mode);
        }
        word<std::uint32_t>(object,12)=0;
    }
    return 0;
}
}
#pragma optimize("", on)

