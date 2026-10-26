#include "physical_model_bank_visit.h"
#include "physical_model_contact_pass.h"
#include "game_server_session_transition.h"
#include "menus/audio_tick.h"
#include "protected_integer_lifecycle_internal.h"
#include <intrin.h>
#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

namespace {
struct ContactExpansionScratch { U count,speed,records[624]; };
static_assert(offsetof(ContactExpansionScratch,records)==8&&sizeof(ContactExpansionScratch)==2504);
#pragma float_control(except,off,push)
#pragma float_control(precise,off)
#pragma optimize("gt",on)
__declspec(noinline) void add_contact_position(float* output,const float* left,const float* right) {
    const auto* b=static_cast<const volatile float*>(right);
    const auto* a=static_cast<const volatile float*>(left);
    const float x=a[0]+b[0];
    const float y=a[1]+b[1];
    const float z=a[2]+b[2];
    auto* target=static_cast<volatile float*>(output);
    target[0]=x;target[1]=y;target[2]=z;
}

__declspec(noinline) void subtract_contact_position(float* output,const float* left,const float* right) {
    const auto* b=static_cast<const volatile float*>(right);
    const auto* a=static_cast<const volatile float*>(left);
    auto* target=static_cast<volatile float*>(output);
    target[0]=a[0]-b[0];target[1]=a[1]-b[1];target[2]=a[2]-b[2];
}

// Separate reads keep the native x87 operand order.
__declspec(noinline) void contact_matrix_dot(float* output,const volatile float* a0,const volatile float* b0,
    const volatile float* a1,const volatile float* b1,const volatile float* a2,const volatile float* b2) {
    const float x0=*a0;
    const float p0=x0*(*b0);
    const float x1=*a1;
    const float p1=x1*(*b1);
    const float sum=p0+p1;
    const float x2=*a2;
    *static_cast<volatile float*>(output)=sum+x2*(*b2);
}
__declspec(noinline) void snapshot_expansion_speed(void* model,void* bank,volatile U* frame,volatile U* speed) {
    const auto* p=static_cast<const volatile float*>(model);
    const float subtotal=p[75]*p[75]+p[74]*p[74];
    *frame=*reinterpret_cast<volatile U*>(reinterpret_cast<U>(bank)+0x9934u);
    *reinterpret_cast<volatile float*>(speed)=subtotal+p[73]*p[73];
}

__declspec(noinline) bool expansion_is_faster(void* model,const volatile U* speed) {
    const auto* p=static_cast<const volatile float*>(model);
    return (p[75]*p[75]+p[74]*p[74])+p[73]*p[73]>
        *reinterpret_cast<const volatile float*>(speed);
}
#pragma float_control(pop)
#pragma optimize("",off)

void recurse_contact_endpoint(void* bank,volatile PhysicalContactIterator& cursor,bool second) {
    PhysicalContactIterator first,last;
    void* node=reinterpret_cast<void*>(contact_iterator_link_005799c0(const_cast<PhysicalContactIterator*>(&cursor),nullptr));
    if(second)second_contact_links_end_00579a30(node,nullptr,&last);
    else first_contact_links_end_005799f0(node,nullptr,&last);
    node=reinterpret_cast<void*>(contact_iterator_link_005799c0(const_cast<PhysicalContactIterator*>(&cursor),nullptr));
    if(second)second_contact_links_00579a10(node,nullptr,&first);
    else first_contact_links_005799d0(node,nullptr,&first);
    traverse_physical_contacts_00578140(bank,nullptr,first,last,0);
}

U traverse_contact_slot(void* bank,U slot,bool second,U phase) {
    PhysicalContactIterator first,last;
    void* node=word<void*>(reinterpret_cast<void*>(slot));
    if(second)second_contact_links_end_00579a30(node,nullptr,&last);
    else first_contact_links_end_005799f0(node,nullptr,&last);
    node=word<void*>(reinterpret_cast<void*>(slot));
    if(second)second_contact_links_00579a10(node,nullptr,&first);
    else first_contact_links_005799d0(node,nullptr,&first);
    return traverse_physical_contacts_00578140(bank,nullptr,first,last,phase);
}
}

// Main 00577FA0, 166 bytes. Reload both model pointers after matrix composition.
U __fastcall update_contact_link_frame_00577fa0(void* object,void*) {
    const U self=reinterpret_cast<U>(object);
    void* other=word<void*>(object,4);
    const U other_model=word<U>(other,12);
    if(other_model) {
        void* first=word<void*>(object);
        const U first_model=word<U>(first,12);
        compose_contact_frames_005f6c90(reinterpret_cast<float*>(self+0xau),
            reinterpret_cast<float*>(other_model+0xf0u),reinterpret_cast<float*>(first_model+0xf0u));
        other=word<void*>(object,4);
        first=word<void*>(object);
        const U right=word<U>(other,12);
        const U left=word<U>(first,12);
        auto* delta=reinterpret_cast<float*>(self+0x2eu);
        subtract_contact_position(delta,reinterpret_cast<float*>(left+0x98u),reinterpret_cast<float*>(right+0x98u));
        other=word<void*>(object,4);
        const U current=word<U>(other,12);
        return menus::transform_listener_vector_005f6dc0(delta,reinterpret_cast<float*>(current+0xf0u),delta);
    }
    void* const first=word<void*>(object);
    const U source=word<U>(first,12)+0xf0u;
    for(U offset=0;offset<36;offset+=4)
        word(reinterpret_cast<void*>(self+0xau+offset))=word<U>(reinterpret_cast<void*>(source+offset));
    const U position=word<U>(first,12)+0x98u;
    word(object,0x2e)=word<U>(reinterpret_cast<void*>(position));
    word(object,0x32)=word<U>(reinterpret_cast<void*>(position+4u));
    word(object,0x36)=word<U>(reinterpret_cast<void*>(position+8u));
    return position;
}

// Main 00578050, 192 bytes. The vector and model fields reload after the transform.
U __fastcall solve_contact_link_00578050(void* object,void*) {
    using Solve=void (__fastcall*)(void*,void*,void*,const float*,U);
    const U self=reinterpret_cast<U>(object);
    const U frame=self+0xau;
    void* first=word<void*>(object);
    const U point=word<U>(first,0x14);
    float transformed[3];
    const float* position=reinterpret_cast<float*>(self+0x2eu);
    if(point) {
        menus::transform_audio_voice_vector_005f6d20(transformed,reinterpret_cast<float*>(frame),reinterpret_cast<float*>(point));
        add_contact_position(transformed,reinterpret_cast<float*>(self+0x2eu),transformed);
        first=word<void*>(object);
        void* other=word<void*>(object,4);
        void* model=word<void*>(first,12);
        void* receiver=word<void*>(other,8);
        const U value=word<U>(model,0xec);
        void* table=word<void*>(receiver);
        reinterpret_cast<Solve>(word<U>(table,12))(receiver,nullptr,reinterpret_cast<void*>(frame),transformed,value);
    } else {
        void* model=word<void*>(first,12);
        void* other=word<void*>(object,4);
        const U value=word<U>(model,0xec);
        void* receiver=word<void*>(other,8);
        void* table=word<void*>(receiver);
        reinterpret_cast<Solve>(word<U>(table,12))(receiver,nullptr,reinterpret_cast<void*>(frame),position,value);
    }
    *reinterpret_cast<volatile U*>(server_bank_counter_00d358f4)=frame;
    return update_session_contact_payload_005778a0(word<void*>(object,0x3a),nullptr);
}

// Main 005778A0, 373 bytes. Child links reload after recursive updates.
U __fastcall update_session_contact_payload_005778a0(void* object,void*) {
    using Query=U (__fastcall*)(void*,void*,U,void*,float*,void*);
    using Apply=U (__fastcall*)(void*,void*,U,U,float*,U,void*);
    const U self=reinterpret_cast<U>(object);
    void* const flag=reinterpret_cast<void*>(self+0x28u);
    float position[3];
    auto* first=word<void*>(object);
    auto* table=word<void*>(first);
    const U second=word<U>(object,4);
    U result=reinterpret_cast<Query>(word<U>(table,8))(
        first,nullptr,second,reinterpret_cast<void*>(self+0x10u),position,flag);
    if(!(result&0xffu)) {
        void* child=word<void*>(object,8);
        while(child) {
            auto* current=static_cast<ServerSessionPayload*>(child);
            child=word<void*>(child,12);
            current->release_00577860();
            result=reinterpret_cast<U>(recycle_session_payload_00577ad0(current));
        }
        word(object,8)=0;word(flag)=0;
        return result;
    }
    if(!word<U>(object,8)) {
        void* other=word<void*>(object,4);
        void* candidate=word<void*>(other,12);
        if(candidate) {
            do {
                const U owner=word<U>(object);
                auto* child=create_session_payload_00577a80(owner,reinterpret_cast<U>(candidate));
                if(child) {
                    const U head=word<U>(object,8);
                    word(child,12)=head;word(object,8)=reinterpret_cast<U>(child);
                }
                candidate=word<void*>(candidate,8);
            } while(candidate);
        } else {
            void* owner=word<void*>(object);
            candidate=word<void*>(owner,12);
            while(candidate) {
                const U right=word<U>(object,4);
                auto* child=create_session_payload_00577a80(reinterpret_cast<U>(candidate),right);
                if(child) {
                    const U head=word<U>(object,8);
                    word(child,12)=head;word(object,8)=reinterpret_cast<U>(child);
                }
                candidate=word<void*>(candidate,8);
            }
        }
    }
    void* child=word<void*>(object,8);
    if(child) {
        do {
            result=update_session_contact_payload_005778a0(child,nullptr);
            child=word<void*>(child,12);
        } while(child);
        return result;
    }
    if(!word<U>(object,0x2c)) {
        const U frame=*reinterpret_cast<volatile U*>(server_bank_counter_00d358f4);
        auto* point=reinterpret_cast<float*>(self+0x14u);
        menus::transform_audio_voice_vector_005f6d20(point,reinterpret_cast<float*>(frame),position);
        const U current=*reinterpret_cast<volatile U*>(server_bank_counter_00d358f4);
        add_contact_position(point,reinterpret_cast<float*>(current+0x24u),point);
        word(object,0x20)=0;word(object,0x24)=0;word(object,0x2c)=1;
    }
    first=word<void*>(object);
    const U count=word<U>(flag);
    table=word<void*>(first);
    const U kind=word<U>(object,0x10);
    const U right=word<U>(object,4);
    return reinterpret_cast<Apply>(word<U>(table,0x14))(
        first,nullptr,right,kind,position,count,reinterpret_cast<void*>(self+0x14u));
}

// Main 00578110, 35 bytes. Read the payload after the virtual callback and publication.
U __fastcall apply_contact_link_00578110(void* object,void*) {
    using Apply=void (__fastcall*)(void*,void*,void*);
    const U frame=reinterpret_cast<U>(object)+0xau;
    void* other=word<void*>(object,4);
    void* receiver=word<void*>(other,8);
    void* table=word<void*>(receiver);
    reinterpret_cast<Apply>(word<U>(table,0x10))(receiver,nullptr,reinterpret_cast<void*>(frame));
    *reinterpret_cast<volatile U*>(server_bank_counter_00d358f4)=frame;
    return update_session_contact_payload_005778a0(word<void*>(object,0x3a),nullptr);
}

// Main 00578DA0, 49 bytes. Reload each link after its frame callback.
U __fastcall solve_physical_contact_links_00578da0(void* object,void*) {
    const U count=word(object,0x6c18);
    U cursor=reinterpret_cast<U>(object)+0x6c1cu;
    const U end=cursor+count*4u;
    U result=count;
    while(cursor!=end) {
        update_contact_link_frame_00577fa0(word<void*>(reinterpret_cast<void*>(cursor)),nullptr);
        result=solve_contact_link_00578050(word<void*>(reinterpret_cast<void*>(cursor)),nullptr);
        cursor+=4u;
    }
    return result;
}

// Main 00578DE0, 49 bytes. The captured range survives both callbacks.
U __fastcall apply_physical_contact_links_00578de0(void* object,void*) {
    const U count=word(object,0x6c18);
    U cursor=reinterpret_cast<U>(object)+0x6c1cu;
    const U end=cursor+count*4u;
    U result=count;
    while(cursor!=end) {
        update_contact_link_frame_00577fa0(word<void*>(reinterpret_cast<void*>(cursor)),nullptr);
        result=apply_contact_link_00578110(word<void*>(reinterpret_cast<void*>(cursor)),nullptr);
        cursor+=4u;
    }
    return result;
}

// Main 00578E20, 62 bytes. Capture the callback only for a nonempty range.
std::uint32_t __fastcall visit_other_model_payloads_00578e20(void* object,void*,PhysicalModelVisitor) {
    auto* home=reinterpret_cast<volatile PhysicalModelVisitor*>(_AddressOfReturnAddress())+1;
    const U count=word(object,4);
    U cursor=reinterpret_cast<U>(object)+8u;
    const U end=cursor+count*4u;
    if(cursor==end)return count;
    const PhysicalModelVisitor callback=*home;
    U result=count;
    do {
        void* item=word<void*>(reinterpret_cast<void*>(cursor));
        void* selected=word<void*>(object,0x993c);
        const U payload=word(item,12);
        const U selected_payload=word(selected,12);
        result=payload;
        if(payload!=selected_payload)result=reinterpret_cast<U>(callback(reinterpret_cast<void*>(payload)));
        cursor+=4u;
    } while(cursor!=end);
    return result;
}

// Main 005F6C90, 143 bytes. Only exact input/output equality uses the scratch matrix.
__declspec(noinline) U __cdecl compose_contact_frames_005f6c90(float*,const float*,const float*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U first=home[1];
    const U second=home[2];
    const U output=home[0];
    float scratch[9];
    const U destination=output==first||output==second?reinterpret_cast<U>(scratch):output;
    for(U index=0;index<3;++index) {
        auto* row=reinterpret_cast<float*>(destination+index*12u);
        auto* a=reinterpret_cast<const volatile float*>(first+index*4u);
        auto* b=reinterpret_cast<const volatile float*>(second);
        contact_matrix_dot(row,b+3,a+3,a,b,a+6,b+6);
        contact_matrix_dot(row+1,a,b+1,a+6,b+7,a+3,b+4);
        contact_matrix_dot(row+2,a,b+2,a+6,b+8,a+3,b+5);
    }
    if(destination!=output) {
        for(U offset=0;offset<36;offset+=4)
            *reinterpret_cast<volatile U*>(output+offset)=*reinterpret_cast<const volatile U*>(destination+offset);
    }
    return first+24u;
}

// Main 00577A20, 87 bytes. Only AL changes on either return path.
__declspec(noinline) U __fastcall validate_session_contact_payload_00577a20(void* object,void*) {
    using Query=U (__fastcall*)(void*,void*,U,void*,void*);
    const U self=reinterpret_cast<U>(object);
    void* const flag=reinterpret_cast<void*>(self+0x28u);
    void* first=word<void*>(object);
    void* table=word<void*>(first);
    const U second=word<U>(object,4);
    U result=reinterpret_cast<Query>(word<U>(table,4))(
        first,nullptr,second,reinterpret_cast<void*>(self+0x10u),flag);
    if(result&0xffu)return (result&0xffffff00u)|1u;
    void* child=word<void*>(object,8);
    while(child) {
        auto* current=static_cast<ServerSessionPayload*>(child);
        child=word<void*>(child,12);
        current->release_00577860();
        result=reinterpret_cast<U>(recycle_session_payload_00577ad0(current));
    }
    word(flag)=0;word(object,8)=0;
    return result&0xffffff00u;
}

// Main 00578390, 182 bytes. Reload owners after the transformed position stores.
__declspec(noinline) U __fastcall query_contact_link_00578390(void* object,void*) {
    using Query=void (__fastcall*)(void*,void*,void*,const float*,U);
    const U self=reinterpret_cast<U>(object);
    void* first=word<void*>(object);
    const U point=word<U>(first,0x14);
    U model=word<U>(first,12);
    float transformed[3];
    void* receiver;
    const float* position;
    U value;
    if(point) {
        menus::transform_audio_voice_vector_005f6d20(transformed,reinterpret_cast<float*>(model+0xf0u),reinterpret_cast<float*>(point));
        first=word<void*>(object);
        model=word<U>(first,12);
        add_contact_position(transformed,reinterpret_cast<float*>(model+0x98u),transformed);
        void* other=word<void*>(object,4);
        receiver=word<void*>(other,8);
        first=word<void*>(object);
        model=word<U>(first,12);
        value=word<U>(reinterpret_cast<void*>(model),0xec);
        position=transformed;
    } else {
        void* other=word<void*>(object,4);
        value=word<U>(reinterpret_cast<void*>(model),0xec);
        position=reinterpret_cast<float*>(model+0x98u);
        receiver=word<void*>(other,8);
    }
    void* table=word<void*>(receiver);
    const U frame=self+0xau;
    reinterpret_cast<Query>(word<U>(table,12))(receiver,nullptr,reinterpret_cast<void*>(frame),position,value);
    *reinterpret_cast<volatile U*>(server_bank_counter_00d358f4)=frame;
    return validate_session_contact_payload_00577a20(word<void*>(object,0x3a),nullptr);
}

// Main 005799A0, 31 bytes. The second head read follows the backlink store.
__declspec(noinline) U __fastcall link_active_contact_model_005799a0(void* object,void*,U*) {
    const U address=*(reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1);
    void* head=reinterpret_cast<void*>(address);
    const U previous=word<U>(head);
    if(previous)word(reinterpret_cast<void*>(previous),0x54)=reinterpret_cast<U>(object)+0x50u;
    const U current=word<U>(head);
    word(object,0x54)=address;word(object,0x50)=current;
    word(head)=reinterpret_cast<U>(object);
    return address;
}

// Main 005799C0, three bytes.
__declspec(noinline) U __fastcall contact_iterator_link_005799c0(void* object,void*) { return word<U>(object); }

// Main 005799D0, 17 bytes. Capture the owner before reading the output home.
__declspec(noinline) PhysicalContactIterator* __fastcall first_contact_links_005799d0(void* object,void*,PhysicalContactIterator*) {
    void* owner=word<void*>(object);
    const U output=*(reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1);
    const U head=word<U>(owner,0x10);
    word(reinterpret_cast<void*>(output),4)=reinterpret_cast<U>(owner);
    word(reinterpret_cast<void*>(output))=head;
    return reinterpret_cast<PhysicalContactIterator*>(output);
}

// Main 005799F0, 20 bytes.
__declspec(noinline) PhysicalContactIterator* __fastcall first_contact_links_end_005799f0(void*,void*,PhysicalContactIterator*) {
    const U output=*(reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1);
    word(reinterpret_cast<void*>(output))=0;word(reinterpret_cast<void*>(output),4)=0;
    return reinterpret_cast<PhysicalContactIterator*>(output);
}

// Main 00579A10, 18 bytes. Keep the second owner's publication order.
__declspec(noinline) PhysicalContactIterator* __fastcall second_contact_links_00579a10(void* object,void*,PhysicalContactIterator*) {
    void* owner=word<void*>(object,4);
    const U output=*(reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1);
    const U head=word<U>(owner,0x10);
    word(reinterpret_cast<void*>(output),4)=reinterpret_cast<U>(owner);
    word(reinterpret_cast<void*>(output))=head;
    return reinterpret_cast<PhysicalContactIterator*>(output);
}

// Main 00579A30, 20 bytes.
__declspec(noinline) PhysicalContactIterator* __fastcall second_contact_links_end_00579a30(void*,void*,PhysicalContactIterator*) {
    const U output=*(reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1);
    word(reinterpret_cast<void*>(output))=0;word(reinterpret_cast<void*>(output),4)=0;
    return reinterpret_cast<PhysicalContactIterator*>(output);
}

// Main 00579A50, 32 bytes. Return the captured model even when it is already queued.
__declspec(noinline) U __fastcall queue_contact_model_00579a50(void* object,void*,void*) {
    const U model=*(reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1);
    if(!word<std::uint8_t>(reinterpret_cast<void*>(model),0x58)) {
        const U count=word<U>(object,4);
        word(object,8u+count*4u)=model;
        const U next=word<U>(object,4)+1u;
        word(object,4)=next;word<std::uint8_t>(reinterpret_cast<void*>(model),0x58)=1;
    }
    return model;
}

// Main 00579A70, 23 bytes. Reload the count after the potentially aliased store.
__declspec(noinline) U __fastcall append_contact_model_00579a70(void* object,void*,U*) {
    const U input=*(reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1);
    const U count=word<U>(object);
    const U value=word<U>(reinterpret_cast<void*>(input));
    word(object,4u+count*4u)=value;
    const U next=word<U>(object)+1u;
    word(object)=next;
    return reinterpret_cast<U>(object)+next*4u;
}

// Main 00579A90, 23 bytes. Retain the separate native link-array entry.
__declspec(noinline) U __fastcall append_contact_link_00579a90(void* object,void*,U*) {
    const U input=*(reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1);
    const U count=word<U>(object);
    const U value=word<U>(reinterpret_cast<void*>(input));
    word(object,4u+count*4u)=value;
    const U next=word<U>(object)+1u;
    word(object)=next;
    return reinterpret_cast<U>(object)+next*4u;
}

// Main 00578140, 580 bytes. The phase home stays live across recursive calls.
__declspec(noinline) U __fastcall traverse_physical_contacts_00578140(
    void* object,void*,PhysicalContactIterator,PhysicalContactIterator,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U initial=home[0];
    const U end=home[2];
    const U owner=home[1];
    volatile PhysicalContactIterator cursor{initial,owner};
    volatile U item;
    while(cursor.link!=end) {
        void* node=reinterpret_cast<void*>(cursor.link);
        if(!word<std::uint16_t>(node,8)) {
            bool special=false;
            if(home[4]==0) {
                void* right=word<void*>(node,4);
                if(word<U>(right,12)) {
                    special=true;
                    bool active=word<std::uint8_t>(right,0x59)!=0;
                    if(!active)active=word<std::uint8_t>(right,0x5a)!=0;
                    if(active) {
                        void* left=word<void*>(node);
                        active=word<std::uint8_t>(left,0x59)!=0;
                        if(!active)active=word<std::uint8_t>(left,0x5a)!=0;
                    }
                    if(active) {
                        if(!word<std::uint16_t>(node,8)) {
                            word<std::uint16_t>(node,8)=1;
                            const U count=word<U>(object,0x6c18);
                            word(object,0x6c1cu+count*4u)=reinterpret_cast<U>(node);
                            const U next=word<U>(object,0x6c18)+1u;
                            word(object,0x6c18)=next;
                            queue_contact_model_00579a50(object,nullptr,word<void*>(node));
                            right=word<void*>(node,4);
                            if(word<U>(right,12))queue_contact_model_00579a50(object,nullptr,right);
                        }
                        recurse_contact_endpoint(object,cursor,false);
                        recurse_contact_endpoint(object,cursor,true);
                    }
                }
            }
            if(!special) {
                item=reinterpret_cast<U>(node);
                if(!word<std::uint16_t>(node,8)) {
                    word<std::uint16_t>(node,8)=1;
                    append_contact_link_00579a90(reinterpret_cast<void*>(reinterpret_cast<U>(object)+0x6c18u),
                        nullptr,const_cast<U*>(&item));
                    queue_contact_model_00579a50(object,nullptr,word<void*>(reinterpret_cast<void*>(item)));
                    void* right=word<void*>(reinterpret_cast<void*>(item),4);
                    if(word<U>(right,12))queue_contact_model_00579a50(object,nullptr,right);
                }
                item=word<U>(reinterpret_cast<void*>(cursor.link));
                if(!word<std::uint8_t>(reinterpret_cast<void*>(item),0x59)&&
                    !word<std::uint8_t>(reinterpret_cast<void*>(item),0x5a)) {
                    word<std::uint8_t>(reinterpret_cast<void*>(item),0x59)=1;
                    link_active_contact_model_005799a0(reinterpret_cast<void*>(item),nullptr,
                        reinterpret_cast<U*>(reinterpret_cast<U>(object)+0x9930u));
                    append_contact_model_00579a70(reinterpret_cast<void*>(reinterpret_cast<U>(object)+0x9c8u),
                        nullptr,const_cast<U*>(&item));
                }
                recurse_contact_endpoint(object,cursor,false);
                void* current=reinterpret_cast<void*>(cursor.link);
                void* right=word<void*>(current,4);
                if(word<U>(right,12)) {
                    item=reinterpret_cast<U>(right);
                    if(!word<std::uint8_t>(right,0x59)&&!word<std::uint8_t>(right,0x5a)) {
                        word<std::uint8_t>(right,0x59)=1;
                        link_active_contact_model_005799a0(right,nullptr,
                            reinterpret_cast<U*>(reinterpret_cast<U>(object)+0x9930u));
                        append_contact_model_00579a70(reinterpret_cast<void*>(reinterpret_cast<U>(object)+0x9c8u),
                            nullptr,const_cast<U*>(&item));
                    }
                    recurse_contact_endpoint(object,cursor,true);
                }
            }
        }
        node=reinterpret_cast<void*>(cursor.link);
        const U current_owner=cursor.owner;
        if(current_owner==word<U>(node))cursor.link=word<U>(node,0x42);
        else if(current_owner==word<U>(node,4))cursor.link=word<U>(node,0x4a);
    }
    return end;
}

// Main 00578A60, 826 bytes. Keep the queue cursor across expansion rounds.
__declspec(noinline) U __fastcall prepare_physical_contacts_00578a60(void* object,void*) {
    const U self=reinterpret_cast<U>(object);
    if(word<U>(object,0x6c18))word(object,0x6c18)=0;
    if(word<U>(object,4))word(object,4)=0;
    volatile U item,model_item;
    U category=self+0x9940u;
    U remaining=5;
    do {
        const U owner=word<U>(reinterpret_cast<void*>(category));
        U node=word<U>(reinterpret_cast<void*>(owner),0x10);
        while(node) {
            item=node;
            if(!word<std::uint16_t>(reinterpret_cast<void*>(node),8)) {
                word<std::uint16_t>(reinterpret_cast<void*>(node),8)=1;
                append_contact_link_00579a90(reinterpret_cast<void*>(self+0x6c18u),nullptr,const_cast<U*>(&item));
                model_item=word<U>(reinterpret_cast<void*>(item));
                if(!word<std::uint8_t>(reinterpret_cast<void*>(model_item),0x58)) {
                    append_contact_model_00579a70(reinterpret_cast<void*>(self+4u),nullptr,const_cast<U*>(&model_item));
                    word<std::uint8_t>(reinterpret_cast<void*>(model_item),0x58)=1;
                }
                void* right=word<void*>(reinterpret_cast<void*>(item),4);
                if(word<U>(right,12))queue_contact_model_00579a50(object,nullptr,right);
            }
            if(owner==word<U>(reinterpret_cast<void*>(node)))node=word<U>(reinterpret_cast<void*>(node),0x42);
            else if(owner==word<U>(reinterpret_cast<void*>(node),4))node=word<U>(reinterpret_cast<void*>(node),0x4a);
        }
        category+=4u;--remaining;
    } while(remaining);
    U rounds=2;
    U active=word<U>(object,0x6c14);
    U queue=self+active*0x2c44u+0x138cu;
    U count=word<U>(reinterpret_cast<void*>(queue));
    U cursor=queue+4u;
    U end=cursor+count*4u;
    while(cursor!=end) {
        update_contact_link_frame_00577fa0(word<void*>(reinterpret_cast<void*>(cursor)),nullptr);
        if(query_contact_link_00578390(word<void*>(reinterpret_cast<void*>(cursor)),nullptr)&0xffu) {
            void* node=word<void*>(reinterpret_cast<void*>(cursor));
            void* left=word<void*>(node);
            bool phase=word<std::uint8_t>(left,0x5a)!=0;
            if(!phase)phase=word<std::uint8_t>(word<void*>(node,4),0x5a)!=0;
            if(!word<std::uint16_t>(node,8)) {
                word<std::uint16_t>(node,8)=1;
                const U used=word<U>(object,0x6c18);
                word(object,0x6c1cu+used*4u)=reinterpret_cast<U>(node);
                const U next=word<U>(object,0x6c18)+1u;
                word(object,0x6c18)=next;
                queue_contact_model_00579a50(object,nullptr,word<void*>(node));
                node=word<void*>(node,4);
                if(word<U>(node,12))queue_contact_model_00579a50(object,nullptr,node);
            }
            left=word<void*>(word<void*>(reinterpret_cast<void*>(cursor)));
            if(!word<std::uint8_t>(left,0x59)&&!word<std::uint8_t>(left,0x5a)) {
                word<std::uint8_t>(left,0x59)=1;
                link_active_contact_model_005799a0(left,nullptr,reinterpret_cast<U*>(self+0x9930u));
                const U used=word<U>(object,0x9c8);
                word(object,0x9ccu+used*4u)=reinterpret_cast<U>(left);
                const U next=word<U>(object,0x9c8)+1u;
                word(object,0x9c8)=next;
            }
            const U selected_phase=phase?1u:0u;
            traverse_contact_slot(object,cursor,false,selected_phase);
            void* right=word<void*>(word<void*>(reinterpret_cast<void*>(cursor)),4);
            if(word<U>(right,12)) {
                model_item=reinterpret_cast<U>(right);
                if(!word<std::uint8_t>(right,0x59)&&!word<std::uint8_t>(right,0x5a)) {
                    word<std::uint8_t>(right,0x59)=1;
                    void* previous=word<void*>(object,0x9930);
                    void* current=reinterpret_cast<void*>(model_item);
                    if(previous)word(previous,0x54)=reinterpret_cast<U>(current)+0x50u;
                    const U head=word<U>(object,0x9930);
                    word(current,0x50)=head;word(current,0x54)=self+0x9930u;
                    word(object,0x9930)=reinterpret_cast<U>(current);
                    append_contact_model_00579a70(reinterpret_cast<void*>(self+0x9c8u),nullptr,const_cast<U*>(&model_item));
                }
                traverse_contact_slot(object,cursor,true,selected_phase);
            }
        }
        cursor+=4u;
    }
    do {
        count=word<U>(object,0x9c8);
        if(!count)return 0;
        end=self+0x9ccu+count*4u;
        --rounds;
        expand_physical_contacts_00578f80(object,nullptr,reinterpret_cast<U*>(self+0x9ccu),reinterpret_cast<U*>(end));
        if(word<U>(object,0x9c8))word(object,0x9c8)=0;
        active=word<U>(object,0x6c14);
        queue=self+active*0x2c44u+0x138cu;
        count=word<U>(reinterpret_cast<void*>(queue));
        end=queue+4u+count*4u;
        U result=queue;
        while(cursor!=end) {
            traverse_contact_slot(object,cursor,false,rounds);
            void* node=word<void*>(reinterpret_cast<void*>(cursor));
            void* right=word<void*>(node,4);
            result=word<U>(right,12);
            if(result)result=traverse_contact_slot(object,cursor,true,rounds);
            cursor+=4u;
        }
        if(!rounds)return result;
    } while(true);
}

// Main 00578F80, 310 bytes. Reload the public end word after every model.
__declspec(noinline) U __fastcall expand_physical_contacts_00578f80(void* object,void*,U*,U*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    U end=home[1];
    U cursor=home[0];
    volatile ContactExpansionScratch scratch;
    U frame;
    if(cursor==end)return end;
    do {
        void* original=word<void*>(reinterpret_cast<void*>(cursor));
        void* model=word<void*>(original,12);
        if(model) {
            snapshot_expansion_speed(model,object,&frame,&scratch.speed);
            scratch.count=collect_physical_contact_candidates_005796e0(object,nullptr,
                const_cast<U*>(scratch.records),original);
            U index=0;
            if(static_cast<std::int32_t>(scratch.count)>0) {
                do {
                    const U candidate=scratch.records[index];
                    void* candidate_model=word<void*>(reinterpret_cast<void*>(candidate),12);
                    bool reverse=false;
                    if(candidate_model) {
                        if(!word<U>(reinterpret_cast<void*>(candidate),8))reverse=true;
                        else reverse=expansion_is_faster(candidate_model,&scratch.speed);
                    }
                    const U current=word<U>(reinterpret_cast<void*>(cursor));
                    const U link=reverse?create_physical_contact_link_00578450(candidate,current,frame):
                        create_physical_contact_link_00578450(current,candidate,frame);
                    if(link) {
                        const U active=word<U>(object,0x6c14);
                        void* queue=reinterpret_cast<void*>(reinterpret_cast<U>(object)+0x138cu+active*0x2c44u);
                        const U count=word<U>(queue);
                        word(queue,4u+count*4u)=link;
                        const U next=word<U>(queue)+1u;
                        word(queue)=next;
                    }
                    ++index;
                } while(static_cast<std::int32_t>(index)<static_cast<std::int32_t>(scratch.count));
            }
        }
        end=home[1];cursor+=4u;
    } while(cursor!=end);
    return end;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
