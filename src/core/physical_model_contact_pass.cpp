#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "physical_model_contact_pass.h"
#include "physical_model_tree_operations.h"
#include "game_server_session_transition.h"
#include "game_server_track_reactions.h"
#include "menus/bff_tree.h"
#include "physics/session_collision_helpers.h"
#include "protected_integer_lifecycle_internal.h"
#include <cstddef>
#include <cmath>
#include <intrin.h>
#pragma intrinsic(fabs)

namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

namespace {
struct ContactScratch { U counts[6]; U records[624]; };
NR_ASSERT_LAYOUT_32((offsetof(ContactScratch,records)==24&&sizeof(ContactScratch)==2520), "");
struct ListScratch { U speed; U records[624]; };
NR_ASSERT_LAYOUT_32((offsetof(ListScratch,records)==4&&sizeof(ListScratch)==2500), "");
struct NeighborScratch { U iterator,count; std::uint8_t seen[48]; };
NR_ASSERT_LAYOUT_32((offsetof(NeighborScratch,seen)==8&&sizeof(NeighborScratch)==56), "");
struct QueryScratch {
    U lengths[576],kinds[576],ids[576],groups[576],values[576],flags[576],vectors[576][4];
};
NR_ASSERT_LAYOUT_32((offsetof(QueryScratch,vectors)==0x3600&&sizeof(QueryScratch)==0x5a00), "");
NR_ASSERT_LAYOUT_32((offsetof(QueryScratch,kinds)==0x900&&offsetof(QueryScratch,ids)==0x1200), "");
NR_ASSERT_LAYOUT_32((offsetof(QueryScratch,groups)==0x1b00&&offsetof(QueryScratch,values)==0x2400), "");
NR_ASSERT_LAYOUT_32((offsetof(QueryScratch,flags)==0x2d00), "");

#pragma float_control(except,off,push)
#pragma float_control(precise,off)
#pragma optimize("gt",on)
__declspec(noinline) U contact_speed(void* model) {
    const auto* p=static_cast<const volatile float*>(model);
    union {float value;U bits;} out;
    out.value=(p[75]*p[75]+p[74]*p[74])+p[73]*p[73];
    return out.bits;
}

__declspec(noinline) bool contact_is_faster(void* model,U speed) {
    const auto* p=static_cast<const volatile float*>(model);
    const float& previous=*reinterpret_cast<const float*>(&speed);
    return (p[75]*p[75]+p[74]*p[74])+p[73]*p[73]>previous;
}

__declspec(noinline) bool contact_track_is_close(U first,U second) {
    using Wrapped=double (__cdecl*)(U,U);
    const auto wrap=reinterpret_cast<Wrapped>(&track_pair_wrap_00516d3a);
    const double distance=std::fabs(wrap(first,second));
    return *reinterpret_cast<const volatile float*>(contact_track_limit_006f6094)>distance;
}

__declspec(noinline) bool contact_positions_are_close(const void* left,const void* right) {
    const auto* a=static_cast<const volatile float*>(left);
    const auto* b=static_cast<const volatile float*>(right);
    const float dx=a[0]-b[0];
    const float dy=a[1]-b[1];
    const float dz=a[2]-b[2];
    return (dz*dz+dy*dy)+dx*dx<=*reinterpret_cast<const volatile float*>(contact_distance_limit_00c74e18);
}
#pragma float_control(pop)
#pragma optimize("",off)

U contact_neighbor(void* object,U input,U record,U index) {
    U candidate;
    const void* position;
    if(index==word<U>(object,0x9938)) {
        candidate=word<U>(object,0x993c);
        if(candidate==input)return 0;
        position=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(candidate),12)+0x98u);
    } else {
        candidate=word<U>(object,0x9870u+index*4u);
        if(!candidate||candidate==input)return 0;
        position=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(record),0x5ae));
    }
    auto* model=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(input),12));
    const void* origin=reinterpret_cast<void*>(nr::platform::ptr_to_u32(model)+0x98u);
    return contact_positions_are_close(position,origin)?candidate:0;
}

void unlink_contact_node(void* node,U next) {
    auto* output=reinterpret_cast<void*>(word<U>(node,0x54));
    word(output)=next;
    auto* current=reinterpret_cast<void*>(word<U>(node,0x50));
    if(current)word(current,0x54)=word<U>(node,0x54);
    word(node,0x50)=0;word(node,0x54)=0;
}

U find_query_record(void* object,U* key,bool excluded) {
    auto* tree=reinterpret_cast<void*>(nr::platform::ptr_to_u32(object)+0x985cu);
    U output;
    if(word<U>(tree)) {
        const U root=word<U>(tree,12);
        U pair[4];
        copy_physical_tree_key_005196d0(pair,nullptr,key);
        copy_physical_tree_value_005196b0(pair+2,nullptr,reinterpret_cast<void*>(root+24u));
        find_physical_tree_node_00519810(tree,nullptr,&output,pair);
    } else if(excluded)physical_tree_end_005197f0(tree,nullptr,&output);
    else physical_tree_end_00519800(tree,nullptr,&output);
    return output;
}

void insert_query_record(void* object,U* key,void* link,bool copy_key) {
    U value[2]={nr::platform::ptr_to_u32(link),1},payload[4];
    if(copy_key)copy_physical_tree_key_005196d0(payload,nullptr,key);
    else {payload[0]=key[0];payload[1]=key[1];}
    copy_physical_tree_value_005196b0(payload+2,nullptr,value);
    void* output;
    insert_physical_tree_node_00519880(reinterpret_cast<void*>(nr::platform::ptr_to_u32(object)+0x985cu),
        nullptr,&output,payload);
}

void destroy_query_link(void* link) {
    using Destroy=void (__fastcall*)(void*,void*,U);
    auto* table=reinterpret_cast<void*>(word<U>(link));
    reinterpret_cast<Destroy>(word<U>(table))(link,nullptr,1);
}

U query_mask(volatile QueryScratch& rows,U& index,U length) {
    U mask=rows.groups[index]<<16;
    if(static_cast<std::int32_t>(length)>0) {
        U remaining=length;
        do {
            const U id=rows.ids[index];
            mask|=1u<<(id&31u);
            if(rows.kinds[index]==0) {
                const U flags=rows.flags[index];
                mask|=(flags?0x40000000u:0u)+0x40000000u;
            }
            ++index;
        } while(--remaining);
    }
    return mask;
}

void* build_query_group(volatile QueryScratch& rows,U& index,U length) {
    using namespace nr2003::physics;
    void* holder=take_collision_query_record_00517c2a(0x44);
    if(!holder)return nullptr;
    initialize_collision_record_00519690(holder,nullptr,0);
    const U group=rows.groups[index];
    word(holder,16)=0;word(holder,20)=group;word(holder,48)=0;
    word(holder,60)=100;word(holder,64)=0;
    word(holder)=nr::platform::ptr_to_u32(contact_group_table_006f4660);
    void* link=take_collision_link_00577c80(0x5b);
    if(!link)return nullptr;
    link=initialize_collision_link_00577b80(link,nullptr,nullptr,holder,nullptr,1);
    if(!link)return nullptr;
    U built=0;
    while(static_cast<std::int32_t>(built)<static_cast<std::int32_t>(length)) {
        void* part;
        if(rows.kinds[index]==1) {
            part=take_collision_query_record_0051715a(0x48);
            if(!part)break;
            const U id=rows.ids[index];
            word(part,68)=nr::platform::ptr_to_u32(holder);word(part,48)=id;
            word(part)=nr::platform::ptr_to_u32(contact_part_table_006f46f8);
        } else {
            part=take_collision_query_record_005171fa(0x4c);
            if(!part)break;
            const U id=rows.ids[index],flags=rows.flags[index];
            word(part,48)=id;word(part,68)=nr::platform::ptr_to_u32(holder);word(part,72)=flags;
            word(part)=nr::platform::ptr_to_u32(contact_part_table_006f46e8);
            word(part,4)=0x40000000u;
        }
        U lower=word<U>(holder,60);
        U id=word<U>(part,48);
        if(static_cast<std::int32_t>(id)<static_cast<std::int32_t>(lower))lower=id;
        word(holder,60)=lower;
        U upper=word<U>(holder,64);
        id=word<U>(part,48);
        if(static_cast<std::int32_t>(id)>static_cast<std::int32_t>(upper))upper=id;
        word(holder,64)=upper;
        const U next=word<U>(holder,16);
        word(part,24)=next;word(holder,16)=nr::platform::ptr_to_u32(part);
        ++built;++index;
    }
    if(built==length)return link;
    destroy_query_link(link);
    return nullptr;
}

void* build_query_variant(volatile QueryScratch& rows,U& index,U group_index,U group,U flags) {
    using namespace nr2003::physics;
    void* holder=take_collision_query_record_00517e0a(0x28);
    if(!holder)return nullptr;
    const U id=rows.ids[index];
    word(holder,4)=0;word(holder,8)=0;word(holder,12)=0;word(holder,16)=0;
    word(holder,20)=group&0xffffu;word(holder,24)=id;word(holder,28)=flags;
    word(holder)=nr::platform::ptr_to_u32(contact_group_table_006f4678);
    void* link=take_collision_link_00577c80(0x5b);
    if(!link)return nullptr;
    link=initialize_collision_link_00577b80(link,nullptr,nullptr,holder,nullptr,1);
    if(!link)return nullptr;
    U built=0;
    const U length=rows.lengths[group_index];
    while(static_cast<std::int32_t>(built)<static_cast<std::int32_t>(length)) {
        void* part=nullptr;
        const U kind=rows.kinds[index];
        switch(kind) {
        case 2:part=take_collision_query_record_005173da(0x44);break;
        case 3:part=take_collision_query_record_005174aa(0x44);break;
        case 4:part=take_collision_query_record_0051757a(0x44);break;
        case 5:part=take_collision_query_record_0051764a(0x44);break;
        }
        if(!part)break;
        const U value=rows.values[index];
        if(kind==2)word(part)=nr::platform::ptr_to_u32(contact_part_table_006f46d8);
        else if(kind==3)word(part)=nr::platform::ptr_to_u32(contact_part_table_006f46c8);
        else if(kind==4)word(part)=nr::platform::ptr_to_u32(contact_part_table_006f46b8);
        U first=0;
        if(kind==5)first=rows.vectors[index][0];
        word(part,4)=value;
        if(kind==5) {
            const U second=rows.vectors[index][1];
            word(part,48)=first;
            const U third=rows.vectors[index][2];
            word(part,52)=second;
            const U fourth=rows.vectors[index][3];
            word(part)=nr::platform::ptr_to_u32(contact_part_table_006f46a8);
            word(part,56)=third;word(part,60)=fourth;
        }
        word(part,64)=nr::platform::ptr_to_u32(holder);
        const U next=word<U>(holder,16);
        word(part,24)=next;word(holder,16)=nr::platform::ptr_to_u32(part);
        ++built;++index;
    }
    if(built==length)return link;
    destroy_query_link(link);
    return nullptr;
}

void append_contact(void* object,U link) {
    const U active=word<U>(object,0x6c14);
    auto* count=reinterpret_cast<void*>(nr::platform::ptr_to_u32(object)+0x138cu+active*0x2c44u);
    const U index=word<U>(count);
    word(count,4u+index*4u)=link;
    word(count)=word<U>(count)+1u;
}
}

// Main 00517E9A, 2496 bytes. Failed construction retains its partially advanced row cursor.
std::int32_t __fastcall query_physical_contact_candidates_00517e9a(
    void* object,void*,U*,U*,U,U,U,U,U,U*,U,void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    volatile QueryScratch rows;
    U groups;
    const U raw_ec=home[6],raw_d8=home[4],raw_radius=home[5],raw_40=home[3],raw_d4=home[2];
    gather_physical_contact_geometry_005155ba(&groups,const_cast<U*>(rows.lengths),
        const_cast<U*>(rows.kinds),const_cast<U*>(rows.vectors[0]),const_cast<U*>(rows.groups),
        const_cast<U*>(rows.ids),const_cast<U*>(rows.flags),const_cast<U*>(rows.values),
        raw_d4,raw_40,raw_d8,raw_radius,raw_ec);
    U total=0,excluded=0;
    U counts=home[1];
    while(static_cast<std::int32_t>(excluded)<static_cast<std::int32_t>(home[8])) {
        U index=0;
        word(reinterpret_cast<void*>(counts))=0;
        U group=0;
        while(static_cast<std::int32_t>(group)<static_cast<std::int32_t>(groups)) {
            if(static_cast<std::int32_t>(rows.kinds[index])<2) {
                const U length=rows.lengths[group];
                const U mask=query_mask(rows,index,length);
                const U owner=word<U>(reinterpret_cast<void*>(home[7]),excluded*4u);
                U key[2]={owner,mask};
                const U found=find_query_record(object,key,true);
                if(found==nr::platform::ptr_to_u32(object)+0x9860u) {
                    index-=length;
                    void* link=build_query_group(rows,index,length);
                    if(link) {
                        insert_query_record(object,key,link,true);
                        const U references=word<U>(link,60),output=home[0];
                        word(link,60)=references+1u;
                        word(reinterpret_cast<void*>(output))=nr::platform::ptr_to_u32(link);
                        home[0]=output+4u;
                        ++total;
                        word(reinterpret_cast<void*>(counts))=word<U>(reinterpret_cast<void*>(counts))+1u;
                    }
                } else {
                    const U output=home[0];
                    word(reinterpret_cast<void*>(output))=word<U>(reinterpret_cast<void*>(found),24);
                    home[0]=output+4u;
                    word(reinterpret_cast<void*>(found),28)=1;
                    ++total;
                    word(reinterpret_cast<void*>(counts))=word<U>(reinterpret_cast<void*>(counts))+1u;
                }
            } else index+=rows.lengths[group];
            ++group;
        }
        ++excluded;counts+=4u;
    }
    U index=0,group=0;
    word(reinterpret_cast<void*>(home[1]),home[8]*4u)=0;
    while(static_cast<std::int32_t>(group)<static_cast<std::int32_t>(groups)) {
        if(static_cast<std::int32_t>(rows.kinds[index])<2) {
            if(home[8])index+=rows.lengths[group];
            else {
                const U length=rows.lengths[group];
                const U mask=query_mask(rows,index,length);
                U key[2]={home[9],mask};
                const U found=find_query_record(object,key,false);
                if(found==nr::platform::ptr_to_u32(object)+0x9860u) {
                    index-=length;
                    void* link=build_query_group(rows,index,length);
                    if(link) {
                        key[0]=home[9];
                        insert_query_record(object,key,link,true);
                        const U references=word<U>(link,60),output=home[0];
                        word(link,60)=references+1u;
                        word(reinterpret_cast<void*>(output))=nr::platform::ptr_to_u32(link);
                        home[0]=output+4u;
                        ++total;
                        auto* count=reinterpret_cast<void*>(home[1]);
                        word(count)=word<U>(count)+1u;
                    }
                } else {
                    const U output=home[0];
                    word(reinterpret_cast<void*>(output))=word<U>(reinterpret_cast<void*>(found),24);
                    word(reinterpret_cast<void*>(found),28)=1;
                    auto* count=reinterpret_cast<void*>(home[1]);
                    home[0]=output+4u;
                    ++total;
                    word(count)=word<U>(count)+1u;
                }
            }
        } else {
            const U id=rows.groups[index],flags=rows.flags[index];
            const U mask=(id<<8)|flags;
            U key[2]={home[9],mask};
            const U found=find_query_record(object,key,false);
            if(found==nr::platform::ptr_to_u32(object)+0x9860u) {
                void* link=build_query_variant(rows,index,group,id,flags);
                if(link) {
                    key[0]=home[9];key[1]=mask;
                    insert_query_record(object,key,link,false);
                    const U references=word<U>(link,60),output=home[0];
                    word(link,60)=references+1u;
                    word(reinterpret_cast<void*>(output))=nr::platform::ptr_to_u32(link);
                    home[0]=output+4u;
                    ++total;
                }
            } else {
                const U output=home[0];
                word(reinterpret_cast<void*>(output))=word<U>(reinterpret_cast<void*>(found),24);
                word(reinterpret_cast<void*>(found),28)=1;
                home[0]=output+4u;
                ++total;
                index+=rows.lengths[group];
            }
        }
        ++group;
    }
    return static_cast<std::int32_t>(total);
}

// Main 005792D0, 1028 bytes. The iterator path captures its output after the first callback.
U __fastcall collect_physical_neighbors_005792d0(void* object,void*,U*,void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U input=home[1];
    auto* model=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(input),12));
    volatile NeighborScratch scratch;
    scratch.iterator=0;scratch.count=0;
    U total=0;
    const auto initial=word<std::int32_t>(model,0x1a4);
    bool linked=false;
    if(initial>=0&&word<std::uint8_t>(object,0x995c)==0) {
        const auto lookup=reinterpret_cast<PhysicalBankLookup>(word<U>(object,0x9954));
        auto* record=lookup(initial);
        linked=word<U>(record,0x596)!=0;
    }
    if(linked) {
        auto* seen=const_cast<std::uint8_t*>(scratch.seen);
        word<std::uint8_t>(seen)=0;
        for(U i=0;i<11;++i)word(seen,1u+i*4u)=0;
        model=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(input),12));
        word<std::uint16_t>(seen,45)=0;
        const auto index=word<std::int32_t>(model,0x1a4);
        word<std::uint8_t>(seen,47)=0;
        const auto lookup=reinterpret_cast<PhysicalBankLookup>(word<U>(object,0x9954));
        const U record=nr::platform::ptr_to_u32(lookup(index));
        scratch.iterator=record;
        const U identity=word<U>(reinterpret_cast<void*>(record),0x5b2);
        U edge=word<U>(reinterpret_cast<void*>(record),8);
        word<std::uint8_t>(reinterpret_cast<void*>(nr::platform::ptr_to_u32(seen)+identity))=1;
        for(U direction=0;direction<2;++direction) {
            if(direction)edge=word<U>(reinterpret_cast<void*>(scratch.iterator),4);
            U current=edge?edge-4u:0;
            while(current) {
                auto* node=reinterpret_cast<void*>(current);
                U id=word<U>(node,0x5b2);
                if(word<std::uint8_t>(reinterpret_cast<void*>(nr::platform::ptr_to_u32(seen)+id)))break;
                model=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(input),12));
                auto* position=reinterpret_cast<void*>(word<U>(node,0x5ae));
                const U second=word<U>(model,0xd4);
                const U first=word<U>(position,0x3c);
                if(!contact_track_is_close(first,second))break;
                id=word<U>(node,0x5b2);
                const U active=word<U>(node,0x596);
                word<std::uint8_t>(reinterpret_cast<void*>(nr::platform::ptr_to_u32(seen)+id))=1;
                if(active) {
                    const U candidate=contact_neighbor(object,input,current,id);
                    if(candidate) {
                        const U output=home[0];
                        word(reinterpret_cast<void*>(output+total*4u))=candidate;
                        ++total;
                    }
                }
                edge=word<U>(node,direction?4u:8u);
                current=edge?edge-4u:0;
            }
        }
        return total;
    }
    model=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(input),12));
    if(word<std::int32_t>(model,0x1a4)>=0)return 0;
    auto next=reinterpret_cast<PhysicalBankNext>(word<U>(object,0x9958));
    auto** cursor=reinterpret_cast<void**>(const_cast<U*>(&scratch.iterator));
    if(!next(cursor))return 0;
    const U output=home[0];
    bool more;
    do {
        const U record=scratch.iterator;
        if(word<U>(reinterpret_cast<void*>(record),4)) {
            const U index=word<U>(reinterpret_cast<void*>(record),0x5b2);
            const U candidate=contact_neighbor(object,input,record,index);
            if(candidate) {
                word(reinterpret_cast<void*>(output+total*4u))=candidate;
                ++total;scratch.count=total;
            }
        }
        next=reinterpret_cast<PhysicalBankNext>(word<U>(object,0x9958));
        more=next(cursor);
        total=scratch.count;
    } while(more);
    return total;
}

// Main 005796E0, 105 bytes. The query borrows both public argument words.
U __fastcall collect_physical_contact_candidates_005796e0(void* object,void*,U*,void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U output=home[0];
    const U node=home[1];
    U count=0;
    if(node!=word<U>(object,0x993c)&&node) {
        auto* model=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(node),12));
        const U raw_ec=word<U>(model,0xec);
        const U raw_d8=word<U>(model,0xd8);
        const U raw_40=word<U>(model,0x40);
        const U raw_d4=word<U>(model,0xd4);
        count=static_cast<U>(query_physical_contact_candidates_00517e9a(
            object,nullptr,reinterpret_cast<U*>(output),const_cast<U*>(home),
            raw_d4,raw_40,raw_d8,0x40533333u,raw_ec,const_cast<U*>(home+1),0,
            reinterpret_cast<void*>(node)));
    }
    auto* table=reinterpret_cast<void*>(word<U>(object));
    using Collect=U (__fastcall*)(void*,void*,U*,void*);
    const auto collect=reinterpret_cast<Collect>(word<U>(table,0x1c));
    const U additional=collect(object,nullptr,reinterpret_cast<U*>(output+count*4u),
        reinterpret_cast<void*>(node));
    return additional+count;
}

// Main 005790C0, 465 bytes. The final candidate batch captures its frame once.
void __fastcall build_selected_physical_contacts_005790c0(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U selected=word<U>(object,0x993c);
    if(!selected)return;
    auto* model=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(selected),12));
    auto* excluded=reinterpret_cast<U*>(nr::platform::ptr_to_u32(object)+0x9940u);
    const U raw_ec=word<U>(model,0xec);
    const U raw_d8=word<U>(model,0xd8);
    const U raw_40=word<U>(model,0x40);
    const U raw_d4=word<U>(model,0xd4);
    volatile ContactScratch scratch;
    auto* counts=scratch.counts;
    auto* records=scratch.records;
    const auto total=query_physical_contact_candidates_00517e9a(
        object,nullptr,const_cast<U*>(records),const_cast<U*>(counts),
        raw_d4,raw_40,raw_d8,0x40533333u,raw_ec,excluded,5,
        reinterpret_cast<void*>(selected));
    if(total>0) {
        U index=0;
        for(U group=0;group<5;++group) {
            const auto initial=static_cast<std::int32_t>(counts[group]);
            const U first=word<U>(excluded,group*4u);
            if(initial>0) {
                U within=0;
                do {
                    const U frame=home[0];
                    const U second=records[index];
                    const U link=create_physical_contact_link_00578450(first,second,frame);
                    if(link)append_contact(object,link);
                    ++within;++index;
                } while(static_cast<std::int32_t>(within)<static_cast<std::int32_t>(counts[group]));
            }
        }
        while(static_cast<std::int32_t>(index)<total) {
            const U frame=home[0];
            const U second=records[index];
            const U first=word<U>(object,0x993c);
            const U link=create_physical_contact_link_00578450(first,second,frame);
            if(link)append_contact(object,link);
            ++index;
        }
    }
    auto* cursor=reinterpret_cast<U*>(nr::platform::ptr_to_u32(records)+static_cast<U>(total)*4u);
    const U current=word<U>(object,0x993c);
    const auto count=static_cast<std::int32_t>(collect_physical_contact_candidates_005796e0(
        object,nullptr,cursor,reinterpret_cast<void*>(current)));
    if(count>0) {
        const U frame=home[0];
        U remaining=static_cast<U>(count);
        do {
            const U second=word<U>(cursor);
            const U first=word<U>(object,0x993c);
            const U link=create_physical_contact_link_00578450(first,second,frame);
            if(link)append_contact(object,link);
            cursor=reinterpret_cast<U*>(nr::platform::ptr_to_u32(cursor)+4u);
        } while(--remaining);
    }
}

// Main 0051887A, 174 bytes. Deletion can change the tree before the actual erase helper.
void __fastcall clear_unused_physical_contacts_0051887a(void* object) {
    auto* root=reinterpret_cast<void*>(word<U>(object,0x9868));
    auto* tree=reinterpret_cast<void*>(nr::platform::ptr_to_u32(object)+0x985cu);
    U node;
    if(root)node=nr::platform::ptr_to_u32(menus::bff_minimum_0045b2b0(
        reinterpret_cast<menus::ResourceNodeBase*>(root)));
    else physical_tree_end_00519800(tree,nullptr,&node);
    const U end=nr::platform::ptr_to_u32(object)+0x9860u;
    while(node!=end) {
        if(word<U>(reinterpret_cast<void*>(node),28)==0) {
            auto* link=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(node),24));
            const U references=word<U>(link,60)-1u;
            word(link,60)=references;
            if(static_cast<std::int32_t>(references)<=0)destroy_query_link(link);
            void* output;
            void* result=erase_physical_tree_node_00519b10(tree,nullptr,&output,reinterpret_cast<void*>(node));
            node=word<U>(result);
        } else {
            word(reinterpret_cast<void*>(node),28)=0;
            U next=word<U>(reinterpret_cast<void*>(node),12);
            if(next) {
                U child=word<U>(reinterpret_cast<void*>(next),8);
                while(child) {next=child;child=word<U>(reinterpret_cast<void*>(next),8);}
                node=next;
            } else {
                U parent=word<U>(reinterpret_cast<void*>(node),4);
                while(node==word<U>(reinterpret_cast<void*>(parent),12)) {
                    node=parent;parent=word<U>(reinterpret_cast<void*>(parent),4);
                }
                node=parent;
            }
        }
    }
}

// Main 00578700, 697 bytes. Buffer ends stay captured across contact callbacks.
U __fastcall build_physical_contact_lists_00578700(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    U node=word<U>(object,0x9930);
    while(node) {
        auto* current=reinterpret_cast<void*>(node);
        const U next=word<U>(current,0x50);
        if(word<std::uint8_t>(current,0x59)==0&&word<std::uint8_t>(current,0x5a)==0)
            unlink_contact_node(current,next);
        node=next;
    }
    node=word<U>(object,0x9930);
    volatile ListScratch scratch;
    while(node) {
        auto* current=reinterpret_cast<void*>(node);
        const auto retained=word<std::uint8_t>(current,0x5a);
        const U next=word<U>(current,0x50);
        word<std::uint8_t>(current,0x59)=0;
        if(retained==0)unlink_contact_node(current,next);
        auto* model=reinterpret_cast<void*>(word<U>(current,12));
        const auto index=word<std::int32_t>(model,0x1a4);
        bool active=index<0;
        if(!active) {
            const auto lookup=reinterpret_cast<PhysicalBankLookup>(word<U>(object,0x9954));
            auto* record=lookup(index);
            active=word<U>(record,4)!=0;
        }
        if(active) {
            model=reinterpret_cast<void*>(word<U>(current,12));
            scratch.speed=contact_speed(model);
            const auto count=static_cast<std::int32_t>(collect_physical_contact_candidates_005796e0(
                object,nullptr,const_cast<U*>(scratch.records),current));
            for(U i=0;static_cast<std::int32_t>(i)<count;++i) {
                const U candidate=scratch.records[i];
                auto* candidate_model=reinterpret_cast<void*>(word<U>(reinterpret_cast<void*>(candidate),12));
                bool reverse=false;
                if(candidate_model)reverse=contact_is_faster(candidate_model,scratch.speed);
                const U frame=home[0];
                const U link=reverse?create_physical_contact_link_00578450(candidate,node,frame):
                    create_physical_contact_link_00578450(node,candidate,frame);
                if(link)append_contact(object,link);
            }
        }
        node=next;
    }
    clear_unused_physical_contacts_0051887a(object);
    U bank=nr::platform::ptr_to_u32(object)+(word<U>(object,0x6c14)^1u)*0x2c44u;
    const U count=word<U>(reinterpret_cast<void*>(bank),0x138c);
    U cursor=bank+0x1390u;
    const U previous_end=cursor+count*4u;
    while(cursor!=previous_end) {
        const U link=word<U>(reinterpret_cast<void*>(cursor));
        const U frame=home[0];
        if(frame==word<U>(reinterpret_cast<void*>(link),0x3e))append_contact(object,link);
        else if(link) {
            reinterpret_cast<ServerSessionLink*>(link)->release_00577ee0();
            recycle_session_link_00578550(reinterpret_cast<std::uint8_t*>(link));
        }
        cursor+=4u;
    }
    bank=nr::platform::ptr_to_u32(object)+(word<U>(object,0x6c14)^1u)*0x2c44u;
    auto* previous_count=reinterpret_cast<void*>(bank+0x138cu);
    if(word<U>(previous_count))word(previous_count)=0;
    bank=nr::platform::ptr_to_u32(object)+word<U>(object,0x6c14)*0x2c44u;
    const U current_count=word<U>(reinterpret_cast<void*>(bank),0x138c);
    cursor=bank+0x1390u;
    const U current_end=cursor+current_count*4u;
    while(cursor!=current_end) {
        const U link=word<U>(reinterpret_cast<void*>(cursor));
        cursor+=4u;
        word<std::uint16_t>(reinterpret_cast<void*>(link),8)=0;
    }
    const U models=word<U>(object,4);
    cursor=nr::platform::ptr_to_u32(object)+8u;
    const U model_end=cursor+models*4u;
    while(cursor!=model_end) {
        const U model=word<U>(reinterpret_cast<void*>(cursor));
        cursor+=4u;
        word<std::uint8_t>(reinterpret_cast<void*>(model),0x58)=0;
    }
    return cursor;
}

// Main 005789C0, 153 bytes. The second callback home is read after the counter store.
std::uint32_t __fastcall begin_physical_contact_pass_005789c0(
    void* object,void*,PhysicalBankLookup,PhysicalBankNext) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U lookup=home[0];
    const U previous=word(object,0x9934);
    word(object,0x9954)=lookup;
    const U active=word<U>(object,0x6c14)^1u;
    word(object,0x9934)=previous+1u;
    const U next=home[1];
    word(object,0x6c14)=active;
    word(object,0x9958)=next;
    auto* count=reinterpret_cast<void*>(nr::platform::ptr_to_u32(object)+0x138cu+active*0x2c44u);
    if(word<U>(count))word(count)=0;
    const auto selected=word<std::int32_t>(object,0x9938);
    if(selected>=0) {
        auto* record=reinterpret_cast<PhysicalBankLookup>(word<U>(object,0x9954))(selected);
        if(word<U>(record,4))
            build_selected_physical_contacts_005790c0(object,nullptr,word<U>(object,0x9934));
    }
    return build_physical_contact_lists_00578700(object,nullptr,word<U>(object,0x9934));
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
