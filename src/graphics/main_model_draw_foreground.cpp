#include "main_model_draw_dependencies.h"
#include "core/task_scheduler.h"
#include "core/car_resources.h"
#include "physics/rts_profile_file_open.h"
#include "menus/startup_audio.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::graphics {
namespace {
using U=std::uint32_t;
static volatile U& word(U p) {return *reinterpret_cast<volatile U*>(p);}
static volatile std::uint8_t& byte(U p) {return *reinterpret_cast<volatile std::uint8_t*>(p);}
static U __cdecl query(volatile U* homes,volatile U* packet) {
    const std::uint8_t selected=byte(reinterpret_cast<U>(homes)+16);
    const U index=homes[0];
    U descriptor=word(reinterpret_cast<U>(model_bank_descriptors_007216d8)+index*4);
    if(!selected) descriptor+=0x1899;
    std::uint8_t result=byte(descriptor+0x1894)==0;
    const std::uint8_t enabled=byte(reinterpret_cast<U>(model_bank_loading_enabled_007668d8));
    const U result_home=reinterpret_cast<U>(homes)+16;
    byte(result_home)=result;
    if(!enabled||!result) return result;
    const U count=word(descriptor+0x1890);
    if(!count) {
        packet[0]=index;
        const U request=reinterpret_cast<U>(packet);
        __asm {push result_home
            push request
            push offset load_model_sound_banks_004120f0}
        byte(request+4)=selected;
        __asm call nr2003::core::request_foreground_action_005f79a0
        result=byte(result_home);
        __asm add esp,12
        byte(descriptor+0x1894)=result==0;
        result=byte(result_home);
    }
    if(result) {
        if(static_cast<std::int32_t>(count)>0) {
            const U destination=homes[1];
            for(U i=0;i<count;++i) word(destination+i*4)=word(descriptor+0x1880+i*4);
        }
        const U output_count=homes[2];word(output_count)=count;
    }
    return result;
}
static void __cdecl load(volatile U* homes,volatile U* packet,U flag) {
    const U saved_directory=reinterpret_cast<U>(packet)+8;
    if(nr2003::core::file_change_directory_005cfd14(nr2003::core::file_home_directory_005cfd1a())&&
       nr2003::core::file_change_directory_005cfd14(model_bank_directory_00721734)) {
        const U request=homes[0];
        const std::uint8_t selected=byte(request+4);
        const U index=word(request);
        U descriptor=word(reinterpret_cast<U>(model_bank_descriptors_007216d8)+index*4);
        if(!selected) descriptor+=0x1899;
        const U filename=word(descriptor+0x1895);
        if(nr2003::core::file_open_read_005cfd0e(reinterpret_cast<nr2003::core::PapyFile**>(reinterpret_cast<U>(packet)+4),reinterpret_cast<const char*>(filename))) {
            nr2003::menus::read_sound_bank_004ea2d0(reinterpret_cast<void*>(descriptor),nullptr,reinterpret_cast<::PapyFile*>(packet[1]));
            nr2003::core::file_close_005cfd08(reinterpret_cast<nr2003::core::PapyFile*>(packet[1]));
            byte(flag)=1;
            packet[0]=descriptor+0x17A0;
            U previous=0xFFFFFFFFu;
            while(true) {
                const U candidate=previous+1;
                if(static_cast<std::int32_t>(candidate)>=static_cast<std::int32_t>(word(descriptor+0x1820))) break;
                const U sample=word(packet[0]);
                if(nr2003::menus::load_sound_sample_004ea050(reinterpret_cast<void*>(sample),nullptr)!=1) {
                    if(static_cast<std::int32_t>(previous)>0) {
                        U cursor=descriptor+0x17A0;
                        do {
                            nr2003::menus::release_sound_sample_004ea030(reinterpret_cast<void*>(word(cursor)),nullptr);
                            cursor+=4;--previous;
                        } while(previous);
                        flag=homes[1];
                    }
                    byte(flag)=0;
                }
                const U cursor=packet[0];
                const std::uint8_t success=byte(flag);
                packet[0]=cursor+4;previous=candidate;
                if(!success) break;
            }
            if(byte(flag)) {
                const U count=nr2003::menus::build_model_bank_resources_004eab20(reinterpret_cast<void*>(descriptor),
                    reinterpret_cast<nr2003::menus::SoundBankResource**>(descriptor+0x1880),4);
                word(descriptor+0x1890)=count;
            }
        }
    }
    nr2003::core::file_change_directory_005cfd14(reinterpret_cast<const char*>(saved_directory));
}
}
std::uint32_t __cdecl query_model_sound_banks_in_frame(volatile U* homes,volatile U* packet) {
    return query(homes,packet);
}
// Main 00412050, 155 bytes. The request and result byte use the original packet and fifth argument home.
__declspec(naked) bool __cdecl query_model_sound_banks_00412050(U,void*,void*,std::int32_t,U) {
    __asm {sub esp,8
        mov eax,esp
        lea edx,[esp+12]
        push eax
        push edx
        call query
        add esp,8
        add esp,8
        ret}
}
// Main 004120F0, 329 bytes. File slot, cursor and directory buffer retain the original 520-byte packet.
__declspec(naked) void __cdecl load_model_sound_banks_004120f0(void*,void*) {
    __asm {sub esp,520
        lea eax,[esp+8]
        push edi
        mov edi,[esp+532]
        push eax
        mov byte ptr [edi],0
        call nr::physics::rts_file_get_directory_10006140
        add esp,4
        test eax,eax
        jz done
        lea eax,[esp+4]
        lea edx,[esp+528]
        push edi
        push eax
        push edx
        call load
        add esp,12
    done: pop edi
        add esp,520
        ret}
}
}
#pragma optimize("", on)
