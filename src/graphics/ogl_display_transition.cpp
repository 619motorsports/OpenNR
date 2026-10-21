#include "ogl_display_transition.h"
#include "ogl_reset_window.h"
#include "ogl_restore_display.h"
#include <intrin.h>

#pragma optimize("",off)
namespace nr::graphics {
namespace {
template<class T=std::uint32_t> volatile T& field(void* p,std::uint32_t n=0) {return ogl_frame_field<T>(p,n);}
using Query=std::uint32_t (__thiscall*)(void*);
std::uint32_t query(void* receiver,std::uint32_t offset) {
    auto* table=field<Query*>(receiver);
    return table[offset/4](receiver);
}
void dispatch_restore(HWND window) {
    auto* current=reinterpret_cast<void* volatile&>(ogl_renderer_interface_10079e64);
    field<std::uint8_t>(ogl_window_display_state_10075c90,0xb5)=0;
    if (field<std::uint8_t>(current,0x7d)) SendMessageA(window,0xd88,0,reinterpret_cast<LPARAM>(&restore_ogl_display_1000a170));
    else restore_ogl_display_1000a170();
}
std::uint32_t bind(void* receiver,void* drawable) {
    using Bind=std::uint32_t (__thiscall*)(void*,void*);
    auto* table=field<Bind*>(receiver);
    return table[0x1c/4](receiver,drawable);
}
}

// rend_ogl.dll 1000A1E0..1000A34E, 367 bytes. The output pointer is captured after the first API call.
__declspec(noinline) std::uint32_t __fastcall select_ogl_display_mode_1000a1e0(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t,void*) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    alignas(4) std::uint8_t mode[148];
    for (unsigned i=0;i<37;++i) field(mode,i*4)=0;
    std::uint32_t index=0,selected=UINT32_MAX;
    field<std::uint16_t>(mode,36)=148;
    auto result=EnumDisplaySettingsA(nullptr,index,reinterpret_cast<DEVMODEA*>(mode));
    auto* output=reinterpret_cast<void*>(arguments[3]);
    while (result) {
        if ((field(mode,40)&0x1c0000)==0x1c0000) {
            const auto width=field(mode,108);
            const auto requested_width=arguments[0];
            if (width==requested_width) {
                const auto requested_height=arguments[1];
                const auto height=field(mode,112);
                if (height==requested_height) {
                    std::uint32_t depth,requested_depth;
                    if (selected==UINT32_MAX) {requested_depth=arguments[2];depth=field(mode,104);}
                    else {depth=field(mode,104);requested_depth=arguments[2];}
                    if (depth>=requested_depth && (selected==UINT32_MAX || (depth==requested_depth && field(output,104)!=requested_depth))) {
                        for (unsigned i=0;i<37;++i) field(output,i*4)=field(mode,i*4);
                        selected=index;
                    }
                }
            }
        }
        ++index;
        for (unsigned i=0;i<37;++i) field(mode,i*4)=0;
        field<std::uint16_t>(mode,36)=148;
        result=EnumDisplaySettingsA(nullptr,index,reinterpret_cast<DEVMODEA*>(mode));
    }
    if (selected!=UINT32_MAX) return 1;
    if (arguments[0]!=512 || arguments[1]!=384) return 0;
    for (unsigned i=0;i<37;++i) field(output,i*4)=0;
    const auto depth=arguments[2];
    field(output,108)=512;
    field<std::uint16_t>(output,36)=148;
    field(output,104)=depth;
    field(output,112)=384;
    field(output,40)=0x1c0000;
    return 1;
}

// rend_ogl.dll 100148DB..10014933, 89 bytes. Keep the raw receiver mode byte's low bit.
std::uint32_t __fastcall query_ogl_gamma_100148db(void* receiver) {
    alignas(4) std::uint8_t ramp[1536];
    const auto dc=GetDC(reinterpret_cast<HWND volatile&>(ogl_configuration_window_10079e8c));
    const auto result=GetDeviceGammaRamp(dc,ramp);
    const auto mode=field<std::uint8_t>(receiver,0x7c);
    return static_cast<std::uint32_t>(result==1)&mode;
}

// rend_ogl.dll 10014934..1001497A, 71 bytes.
std::uint32_t __fastcall capture_ogl_gamma_10014934(void* receiver) {
    const auto supported=query(receiver,0x15c)&255u;
    if (!supported) return 0;
    const auto dc=GetDC(reinterpret_cast<HWND volatile&>(ogl_configuration_window_10079e8c));
    return static_cast<std::uint32_t>(GetDeviceGammaRamp(dc,static_cast<std::uint8_t*>(receiver)+0xbf));
}

// rend_ogl.dll 10014AD5..10014B1B, 71 bytes.
std::uint32_t __fastcall restore_ogl_gamma_10014ad5(void* receiver) {
    const auto supported=query(receiver,0x15c)&255u;
    if (!supported) return 0;
    const auto dc=GetDC(reinterpret_cast<HWND volatile&>(ogl_configuration_window_10079e8c));
    return static_cast<std::uint32_t>(SetDeviceGammaRamp(dc,static_cast<std::uint8_t*>(receiver)+0xbf));
}

// rend_ogl.dll 1000A180..1000A1CF, 80 bytes. The reset request always returns one.
std::uint32_t __fastcall request_ogl_display_reset_1000a180(void* receiver) {
    if (field<std::uint8_t>(receiver,0xbe)) {
        auto* table=field<Query*>(receiver);
        field<std::uint8_t>(ogl_window_display_state_10075c90,0xb5)=0;
        table[0x160/4](receiver);
        auto* current=reinterpret_cast<void* volatile&>(ogl_renderer_interface_10079e64);
        if (field<std::uint8_t>(current,0x7d)) {
            const auto window=reinterpret_cast<HWND volatile&>(ogl_configuration_window_10079e8c);
            SendMessageA(window,0xd88,0,reinterpret_cast<LPARAM>(&reset_ogl_window_1000a1d0));
        } else reset_ogl_window_1000a1d0();
    }
    return 1;
}

// rend_ogl.dll 10009FD0..1000A169, 410 bytes. Status replaces only the low byte of the actual public mode home.
__declspec(noinline) void* __fastcall transition_ogl_display_10009fd0(void* receiver,void*,void*) {
    auto* argument=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* current=reinterpret_cast<void* volatile&>(ogl_renderer_interface_10079e64);
    const auto original_mode=field<std::uint8_t>(current,0x7c);
    auto* mode=reinterpret_cast<void*>(*argument);
    auto* drawable=field<void*>(receiver,0xaa);
    auto* table=field<Query*>(mode);
    const auto window=field<HWND>(drawable,8);
    field(ogl_window_display_state_10075c90,0x14)=table[0](mode);
    const auto height=query(mode,4);
    table=field<Query*>(mode);
    field(ogl_window_display_state_10075c90,0)=height;
    field(ogl_window_display_state_10075c90,12)=table[2](mode);
    using Reset=void (__thiscall*)(void*);
    auto* reset_table=field<void**>(receiver);
    reinterpret_cast<Reset>(reset_table[0x180/4])(receiver);
    capture_ogl_gamma_10014934(receiver);
    const auto depth=field(ogl_window_display_state_10075c90,12);
    const auto selected_height=field(ogl_window_display_state_10075c90,0);
    const auto width=field(ogl_window_display_state_10075c90,0x14);
    auto* selected=ogl_window_display_state_10075c90+0x20;
    if (select_ogl_display_mode_1000a1e0(receiver,nullptr,width,selected_height,depth,selected)!=1) return nullptr;
    dispatch_restore(window);
    const auto status=field<std::uint8_t>(ogl_window_display_state_10075c90,0xb4);
    *reinterpret_cast<volatile std::uint8_t*>(argument)=status;
    if (original_mode && status) field<std::uint8_t>(receiver,0xbe)=1;
    if (!status && (field(ogl_window_display_state_10075c90,0x14)!=512 || field(ogl_window_display_state_10075c90,0)!=384)) return nullptr;
    const auto special=field<std::uint8_t>(ogl_capabilities_10075d60,0x12);
    drawable=field<void*>(receiver,0xaa);
    if (special) return drawable;
    bind(receiver,nullptr);
    if (bind(receiver,drawable)==1) return drawable;
    if (*reinterpret_cast<volatile std::uint8_t*>(argument) && field<std::uint8_t>(receiver,0xbe)) {
        const auto retry_depth=field(ogl_window_display_state_10075c90,12);
        if (select_ogl_display_mode_1000a1e0(receiver,nullptr,640,480,retry_depth,selected)==1) {
            dispatch_restore(window);
            const auto ignored_status=field<std::uint8_t>(ogl_window_display_state_10075c90,0xb4);
        }
    }
    bind(receiver,nullptr);
    bind(receiver,drawable);
    return nullptr;
}
}
