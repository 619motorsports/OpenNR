#include "../platform/ptr32.h"
#include "session_model_lifetime.h"
#include "game_server_session_step.h"
#include "protected_integer_lifecycle_internal.h"
#include "session_model_type_tree.h"

namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;
using DeleteModel=void(__fastcall*)(void*,void*,U);

// Main 004346F0. Clear each slot after the delete call.
void __cdecl release_background_models_004346f0() {
    for (U index = 0; index < 48; ++index) {
        auto& slot = word<void*>(server_model_objects_00883500, index * 4);
        if (auto* model = slot) {
            auto& count = word<U>(model, 0x3c);
            const auto remaining = count - 1u;
            count = remaining;
            if (static_cast<std::int32_t>(remaining) <= 0)
                word<DeleteModel>(word<void*>(model))(model, nullptr, 1);
            slot = nullptr;
        }
    }
    release_selected_session_model_00432d30();
    clear_server_model_types_00434730();
}

// Main 00432D30, 91 bytes. Only a deletion callback reloads the selected model.
void __cdecl release_selected_session_model_00432d30() {
    void* selected=word<void*>(selected_collision_model_00894790);
    if(!selected)return;
    for(U remaining=5;remaining!=0;--remaining) {
        auto* slot=selected_collision_parts_0089477c+(remaining-1u)*4u;
        void* part=word<void*>(slot);
        const U count=word<U>(part,0x3c)-1u;
        word(part,0x3c)=count;
        if(static_cast<std::int32_t>(count)<=0) {
            word<DeleteModel>(word<void*>(part))(part,nullptr,1);
            selected=word<void*>(selected_collision_model_00894790);
        }
        word(slot)=0;
    }
    const U count=word<U>(selected,0x3c)-1u;
    word(selected,0x3c)=count;
    if(static_cast<std::int32_t>(count)<=0)word<DeleteModel>(word<void*>(selected))(selected,nullptr,1);
    word(selected_collision_model_00894790)=0;
}

// Main 00578E80, 59 bytes. Copy each part before its active byte changes.
void __fastcall attach_selected_session_model_00578e80(void* receiver,void*,U model,void* selected,const void* parts) {
    word(receiver,0x9938)=model;
    word(receiver,0x993c)=nr::platform::ptr_to_u32(selected);
    word<std::uint8_t>(selected,0x5a)=1;
    for(U index=0;index<5;++index) {
        void* part=word<void*>(const_cast<void*>(parts),index*4u);
        word(receiver,0x9940+index*4u)=nr::platform::ptr_to_u32(part);
        word<std::uint8_t>(part,0x5a)=1;
    }
}
}
