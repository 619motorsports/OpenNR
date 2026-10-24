#include "physical_model_bank_visit.h"
#include "protected_integer_lifecycle_internal.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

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
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
