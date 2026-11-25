#include "game_server_session_transition.h"
#include "session_bank_release.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::core {
// NR2003.exe 00577860, 51 bytes. Capture the sibling before each recursive release.
void __thiscall ServerSessionPayload::release_00577860() {
    session_bank_detail::release_payload(reinterpret_cast<std::uint8_t*>(this), server_model_bank_00c74e20);
}

// NR2003.exe 00577AD0, 16 bytes.
void* __cdecl recycle_session_payload_00577ad0(ServerSessionPayload* payload) {
    return session_bank_detail::recycle(server_model_bank_00c74e20, 0x9980,
        reinterpret_cast<std::uint8_t*>(payload));
}

// NR2003.exe 00578610, 25 bytes.
void __thiscall ServerModelBank::begin_session_00578610() {
    auto* bank = reinterpret_cast<std::uint8_t*>(this);
    server_packet_field<std::uint32_t>(bank, 0x6C14) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(server_bank_counter_00d358f4) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(server_bank_flag_00cb72f8) = 0;
    server_packet_field<std::uint8_t>(bank, 0x995C) = 0;
}

// NR2003.exe 00578550, 16 bytes. The pool descriptor is inside the existing bank view.
void __cdecl recycle_session_link_00578550(std::uint8_t* link) {
    session_bank_detail::recycle(server_model_bank_00c74e20, 0x9974, link);
}

// NR2003.exe 00578630, 206 bytes. Callbacks can change the active bank and list fields.
void __thiscall ServerModelBank::end_session_00578630() {
    session_bank_detail::end_session(reinterpret_cast<std::uint8_t*>(this), server_model_bank_00c74e20);
}

// NR2003.exe 00577EE0, 184 bytes.
void __thiscall ServerSessionLink::release_00577ee0() {
    session_bank_detail::release_link(reinterpret_cast<std::uint8_t*>(this), server_model_bank_00c74e20);
}
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 00577830, 35 bytes. Capture both public words before the first store.
ServerSessionPayload* __thiscall ServerSessionPayload::construct_00577830(std::uint32_t,std::uint32_t) {
    auto* home=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto second=home[1],first=home[0];
    auto* object=reinterpret_cast<std::uint8_t*>(this);
    server_packet_field<std::uint32_t>(object,0)=first;
    server_packet_field<std::uint32_t>(object,4)=second;
    server_packet_field<std::uint32_t>(object,8)=0;
    server_packet_field<std::uint32_t>(object,16)=0;
    server_packet_field<std::uint32_t>(object,12)=0;
    server_packet_field<std::uint32_t>(object,44)=0;
    server_packet_field<std::uint32_t>(object,40)=0;
    return this;
}

// Main 00577AB0, 20 bytes. The pool descriptor remains an existing bank view.
ServerSessionPayload* __cdecl allocate_session_payload_00577ab0(std::uint32_t) {
    auto* pool=server_packet_field<std::uint8_t*>(server_model_bank_00c74e20,0x9980);
    auto* result=server_packet_field<std::uint8_t*>(pool,0);
    if(result) {
        auto* next=server_packet_field<std::uint8_t*>(result,0);
        server_packet_field<std::uint8_t*>(pool,0)=next;
    }
    return reinterpret_cast<ServerSessionPayload*>(result);
}

// Main 00577A80, 38 bytes. Read the public words after allocation.
ServerSessionPayload* __cdecl create_session_payload_00577a80(std::uint32_t,std::uint32_t) {
    auto* home=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* result=allocate_session_payload_00577ab0(0x30);
    if(result) {
        const auto second=home[1],first=home[0];
        result=result->construct_00577830(first,second);
        if(result)return result;
    }
    return nullptr;
}

// Main 00578530, 20 bytes. The size argument does not affect the native pool.
ServerSessionLink* __cdecl allocate_session_link_00578530(std::uint32_t) {
    auto* pool=server_packet_field<std::uint8_t*>(server_model_bank_00c74e20,0x9974);
    auto* result=server_packet_field<std::uint8_t*>(pool,0);
    if(result) {
        auto* next=server_packet_field<std::uint8_t*>(result,0);
        server_packet_field<std::uint8_t*>(pool,0)=next;
    }
    return reinterpret_cast<ServerSessionLink*>(result);
}

// Main 00577E40, 153 bytes. Reload owners after each publication.
ServerSessionLink* __thiscall ServerSessionLink::construct_00577e40(
    std::uint32_t,std::uint32_t,std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* object=reinterpret_cast<std::uint8_t*>(this);
    const U second=home[1],first=home[0];
    server_packet_field<U>(object,4)=second;
    const U payload=home[2];
    server_packet_field<U>(object,0)=first;
    server_packet_field<U>(object,0x3a)=payload;
    auto* owner=reinterpret_cast<std::uint8_t*>(first);
    const U first_count=server_packet_field<U>(owner,0x3c)+1u;
    server_packet_field<U>(owner,0x3c)=first_count;
    owner=server_packet_field<std::uint8_t*>(object,0);
    server_packet_field<std::uint8_t*>(object,0x46)=owner+0x10;
    auto* next=server_packet_field<std::uint8_t*>(owner,0x10);
    if(next) {
        if(owner==server_packet_field<std::uint8_t*>(next,0))
            server_packet_field<std::uint8_t*>(next,0x46)=object+0x42;
        else if(owner==server_packet_field<std::uint8_t*>(next,4))
            server_packet_field<std::uint8_t*>(next,0x4e)=object+0x42;
    }
    owner=server_packet_field<std::uint8_t*>(object,0);
    next=server_packet_field<std::uint8_t*>(owner,0x10);
    server_packet_field<std::uint8_t*>(object,0x42)=next;
    server_packet_field<std::uint8_t*>(owner,0x10)=object;
    owner=server_packet_field<std::uint8_t*>(object,4);
    const U second_count=server_packet_field<U>(owner,0x3c)+1u;
    server_packet_field<U>(owner,0x3c)=second_count;
    owner=server_packet_field<std::uint8_t*>(object,4);
    server_packet_field<std::uint8_t*>(object,0x4e)=owner+0x10;
    next=server_packet_field<std::uint8_t*>(owner,0x10);
    if(next) {
        if(owner==server_packet_field<std::uint8_t*>(next,4))
            server_packet_field<std::uint8_t*>(next,0x4e)=object+0x4a;
        else if(owner==server_packet_field<std::uint8_t*>(next,0))
            server_packet_field<std::uint8_t*>(next,0x46)=object+0x4a;
    }
    owner=server_packet_field<std::uint8_t*>(object,4);
    next=server_packet_field<std::uint8_t*>(owner,0x10);
    server_packet_field<std::uint8_t*>(object,0x4a)=next;
    server_packet_field<std::uint8_t*>(owner,0x10)=object;
    return this;
}

// Main 00578450, 212 bytes. Existing pairs update their frame and return zero.
std::uint32_t __cdecl create_physical_contact_link_00578450(
    std::uint32_t,std::uint32_t,std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* first=reinterpret_cast<std::uint8_t*>(home[0]);
    auto* second=reinterpret_cast<std::uint8_t*>(home[1]);
    auto* link=server_packet_field<std::uint8_t*>(first,0x10);
    while(link) {
        auto* right=server_packet_field<std::uint8_t*>(link,4);
        if((right==second&&server_packet_field<std::uint8_t*>(link,0)==first)||
           (right==first&&server_packet_field<std::uint8_t*>(link,0)==second)) {
            server_packet_field<U>(link,0x3e)=home[2];
            return 0;
        }
        if(first==server_packet_field<std::uint8_t*>(link,0))
            link=server_packet_field<std::uint8_t*>(link,0x42);
        else if(first==right)
            link=server_packet_field<std::uint8_t*>(link,0x4a);
        else break;
    }
    link=server_packet_field<std::uint8_t*>(second,0x10);
    while(link) {
        auto* right=server_packet_field<std::uint8_t*>(link,4);
        if((right==second&&server_packet_field<std::uint8_t*>(link,0)==first)||
           (right==first&&server_packet_field<std::uint8_t*>(link,0)==second)) {
            server_packet_field<U>(link,0x3e)=home[2];
            return 0;
        }
        if(second==right)
            link=server_packet_field<std::uint8_t*>(link,0x4a);
        else if(second==server_packet_field<std::uint8_t*>(link,0))
            link=server_packet_field<std::uint8_t*>(link,0x42);
        else break;
    }
    const U second_data=server_packet_field<U>(second,8);
    const U first_data=server_packet_field<U>(first,4);
    auto* payload=create_session_payload_00577a80(first_data,second_data);
    if(payload) {
        auto* result=allocate_session_link_00578530(0x52);
        if(result) {
            result=result->construct_00577e40(reinterpret_cast<U>(first),reinterpret_cast<U>(second),reinterpret_cast<U>(payload));
            if(result) {
                server_packet_field<U>(reinterpret_cast<std::uint8_t*>(result),0x3e)=home[2];
                return reinterpret_cast<U>(result);
            }
        }
        payload->release_00577860();
        recycle_session_payload_00577ad0(payload);
    }
    return 0;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
