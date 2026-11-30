#include "physical_model_bank_visit.h"
#include "menus/audio_backend_dispatch.h"
#include "protected_integer_lifecycle_internal.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

// These stock bodies match byte-for-byte (Main = Server + 0x4F0), with no
// image-bound operands. Frame update's two calls reach the matching cdecl
// math leaves: Server 005F67A0 and 005F68D0. The visitor's only call uses
// its cdecl callback; the recursive traversal calls only the list leaves below.
// Server entries: frame 00577AB0, visitor 00578930, traversal 00577C50.
// List entries: active 005794B0, iterator 005794D0, first begin/end
// 005794E0/00579500, second begin/end 00579520/00579540, queue 00579560,
// model/link append 00579580/005795A0. Keep both native append entries.
// The fastcall stack homes are callee-popped: 20 bytes for traversal, four
// for visitor and list operations with a stack argument, zero otherwise.
namespace {
#pragma float_control(except,off,push)
#pragma float_control(precise,off)
#pragma optimize("gt",on)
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

} // namespace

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

} // namespace nr2003::core
#pragma optimize("", on)
#pragma runtime_checks("", restore)
