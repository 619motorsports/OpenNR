#pragma optimize("", off)
#include "protected_integer_lifecycle_internal.h"

namespace nr2003::core {
using namespace integer_lifecycle_detail;

// Main 005A4EB0, 595 bytes. Release fields in native order before destroying each lock.
void __fastcall destroy_session_protected_fields_005a4eb0(void* object) {
    auto* floats=&network::protected_pool_00f6eafc;
    auto* integers=&integer_pool_00f6eaf0;
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,0xe4)));
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,0xdc)));
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,0xe0)));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xe8);
    free_integer_cell_005a5cd0(integers,nullptr,reinterpret_cast<U*>(word<U>(object,0xb8)));
    free_integer_cell_005a5cd0(integers,nullptr,reinterpret_cast<U*>(word<U>(object,0xb0)));
    free_integer_cell_005a5cd0(integers,nullptr,reinterpret_cast<U*>(word<U>(object,0xb4)));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xbc);
    free_integer_cell_005a5cd0(integers,nullptr,reinterpret_cast<U*>(word<U>(object,0x8c)));
    free_integer_cell_005a5cd0(integers,nullptr,reinterpret_cast<U*>(word<U>(object,0x84)));
    free_integer_cell_005a5cd0(integers,nullptr,reinterpret_cast<U*>(word<U>(object,0x88)));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0x90);
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,0x60)));
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,0x58)));
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,0x5c)));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0x64);
    const auto count=word<std::int32_t>(floats,4);
    auto* cell=reinterpret_cast<U*>(word<U>(object,0x34));
    free_cell(floats,cell,0x600,count);
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,0x2c)));
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,0x30)));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0x38);
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,8)));
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object)));
    network::free_protected_cell_004f69a0(floats,nullptr,reinterpret_cast<U*>(word<U>(object,4)));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xc);
}
}
