#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "physical_model_contact_pass.h"
#include "protected_integer_lifecycle_internal.h"
#include <intrin.h>

namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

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
    auto* count=reinterpret_cast<void*>(reinterpret_cast<U>(object)+0x138cu+active*0x2c44u);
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
