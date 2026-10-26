#include "game_server_session_transition.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::core {
// NR2003.exe 00577860, 51 bytes. Capture the sibling before each recursive release.
void __thiscall ServerSessionPayload::release_00577860() {
    auto* payload = reinterpret_cast<std::uint8_t*>(this);
    auto* child = server_packet_field<std::uint8_t*>(payload, 8);
    while (child != nullptr) {
        auto* current = reinterpret_cast<ServerSessionPayload*>(child);
        child = server_packet_field<std::uint8_t*>(child, 12);
        current->release_00577860();
        recycle_session_payload_00577ad0(current);
    }
    server_packet_field<std::uint32_t>(payload, 8) = 0;
    server_packet_field<std::uint32_t>(payload, 12) = 0;
}

// NR2003.exe 00577AD0, 16 bytes.
void* __cdecl recycle_session_payload_00577ad0(ServerSessionPayload* payload) {
    auto* pool = server_packet_field<std::uint8_t*>(server_model_bank_00c74e20, 0x9980);
    const auto next = server_packet_field<std::uint32_t>(pool, 0);
    server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(payload), 0) = next;
    server_packet_field<ServerSessionPayload*>(pool, 0) = payload;
    return pool;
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
    auto* pool = server_packet_field<std::uint8_t*>(server_model_bank_00c74e20, 0x9974);
    const auto next = server_packet_field<std::uint32_t>(pool, 0);
    server_packet_field<std::uint32_t>(link, 0) = next;
    server_packet_field<std::uint8_t*>(pool, 0) = link;
}

// NR2003.exe 00578630, 206 bytes. Callbacks can change the active bank and list fields.
void __thiscall ServerModelBank::end_session_00578630() {
    auto* bank = reinterpret_cast<std::uint8_t*>(this);
    if (server_packet_field<std::uint32_t>(bank, 0x6C18) != 0)
        server_packet_field<std::uint32_t>(bank, 0x6C18) = 0;
    if (server_packet_field<std::uint32_t>(bank, 4) != 0)
        server_packet_field<std::uint32_t>(bank, 4) = 0;
    const auto index = server_packet_field<std::uint32_t>(bank, 0x6C14);
    auto* group = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(bank) + index * 0x2C44u);
    const auto count = server_packet_field<std::uint32_t>(group, 0x138C);
    auto cursor = reinterpret_cast<std::uintptr_t>(group) + 0x1390u;
    const auto end = cursor + count * 4u;
    for (; cursor != end; cursor += 4u) {
        auto* link = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        if (link == nullptr) continue;
        reinterpret_cast<ServerSessionLink*>(link)->release_00577ee0();
        recycle_session_link_00578550(link);
    }
    const auto current = server_packet_field<std::uint32_t>(bank, 0x6C14);
    auto* current_group = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(bank) + current * 0x2C44u);
    if (server_packet_field<std::uint32_t>(current_group, 0x138C) != 0)
        server_packet_field<std::uint32_t>(current_group, 0x138C) = 0;
    auto* node = server_packet_field<std::uint8_t*>(bank, 0x9930);
    while (node != nullptr) {
        auto* destination = server_packet_field<std::uint8_t*>(node, 0x54);
        auto* next = server_packet_field<std::uint8_t*>(node, 0x50);
        server_packet_field<std::uint8_t*>(destination, 0) = next;
        auto* reloaded = server_packet_field<std::uint8_t*>(node, 0x50);
        if (reloaded != nullptr)
            server_packet_field<std::uint8_t*>(reloaded, 0x54) = server_packet_field<std::uint8_t*>(node, 0x54);
        server_packet_field<std::uint32_t>(node, 0x50) = 0;
        server_packet_field<std::uint32_t>(node, 0x54) = 0;
        node = next;
    }
}

// NR2003.exe 00577EE0, 184 bytes.
void __thiscall ServerSessionLink::release_00577ee0() {
    auto* link = reinterpret_cast<std::uint8_t*>(this);
    auto* payload = server_packet_field<ServerSessionPayload*>(link, 0x3A);
    if (payload != nullptr) {
        payload->release_00577860();
        recycle_session_payload_00577ad0(payload);
    }
    auto* destination = server_packet_field<std::uint8_t*>(link, 0x46);
    auto* next = server_packet_field<std::uint8_t*>(link, 0x42);
    server_packet_field<std::uint32_t>(link, 0x3A) = 0;
    server_packet_field<std::uint8_t*>(destination, 0) = next;
    next = server_packet_field<std::uint8_t*>(link, 0x42);
    if (next != nullptr) {
        const auto first = server_packet_field<std::uint32_t>(link, 0);
        if (first == server_packet_field<std::uint32_t>(next, 0))
            server_packet_field<std::uint8_t*>(next, 0x46) = server_packet_field<std::uint8_t*>(link, 0x46);
        else if (first == server_packet_field<std::uint32_t>(next, 4))
            server_packet_field<std::uint8_t*>(next, 0x4E) = server_packet_field<std::uint8_t*>(link, 0x46);
    }
    destination = server_packet_field<std::uint8_t*>(link, 0x4E);
    next = server_packet_field<std::uint8_t*>(link, 0x4A);
    server_packet_field<std::uint32_t>(link, 0x46) = 0;
    server_packet_field<std::uint8_t*>(destination, 0) = next;
    next = server_packet_field<std::uint8_t*>(link, 0x4A);
    if (next != nullptr) {
        const auto second = server_packet_field<std::uint32_t>(link, 4);
        if (second == server_packet_field<std::uint32_t>(next, 4))
            server_packet_field<std::uint8_t*>(next, 0x4E) = server_packet_field<std::uint8_t*>(link, 0x4E);
        else if (second == server_packet_field<std::uint32_t>(next, 0))
            server_packet_field<std::uint8_t*>(next, 0x46) = server_packet_field<std::uint8_t*>(link, 0x4E);
    }
    const auto first = server_packet_field<std::uint8_t*>(link, 0);
    server_packet_field<std::uint32_t>(link, 0x4E) = 0;
    if (first != nullptr) {
        const auto count = server_packet_field<std::uint32_t>(first, 0x3C) - 1u;
        server_packet_field<std::uint32_t>(first, 0x3C) = count;
        if (static_cast<std::int32_t>(count) <= 0) {
            auto* table = server_packet_field<std::uint8_t*>(first, 0);
            using Destroy = void (__fastcall*)(void*, void*, std::uint32_t);
            server_packet_field<Destroy>(table, 0)(first, nullptr, 1);
        }
        server_packet_field<std::uint32_t>(link, 0) = 0;
    }
    auto* second = server_packet_field<std::uint8_t*>(link, 4);
    if (second != nullptr) {
        const auto count = server_packet_field<std::uint32_t>(second, 0x3C) - 1u;
        server_packet_field<std::uint32_t>(second, 0x3C) = count;
        if (static_cast<std::int32_t>(count) <= 0) {
            auto* table = server_packet_field<std::uint8_t*>(second, 0);
            using Destroy = void (__fastcall*)(void*, void*, std::uint32_t);
            server_packet_field<Destroy>(table, 0)(second, nullptr, 1);
        }
        server_packet_field<std::uint32_t>(link, 4) = 0;
    }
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
