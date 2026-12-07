#include "../platform/msvc_alias.h"
#include "parent_record_pool_publish.h"

NR_ASSERT_LAYOUT_32((sizeof(unsigned int) == 4 && sizeof(void*) == 4), "");
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// Main [004F0510,004F0522). Signature and storage remain unqualified.
unsigned int __cdecl return_parent_record_004f0510(unsigned int record, unsigned int) {
    auto header = *reinterpret_cast<unsigned int volatile*>(parent_record_pool_slot_00a6c260);
    auto tail = *reinterpret_cast<unsigned int volatile*>(header + 4);
    *reinterpret_cast<unsigned int volatile*>(header + 4) = record;
    *reinterpret_cast<unsigned int volatile*>(tail) = record;
    return header;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
