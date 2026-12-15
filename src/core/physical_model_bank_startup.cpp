#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "physical_model_startup.h"
#include "crt_startup.h"
#include "game_server_session_transition.h"
#include "physical_model_bank_visit.h"
#include "physical_model_contact_pass.h"
#include "protected_integer_lifecycle_internal.h"
#include "physics/session_collision_helpers.h"
#include "physics/session_collision_link_lifetime.h"
#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

struct PhysicalModelBankDispatchStorage {
    decltype(&ServerModelBank::begin_session_00578610) begin;
    decltype(&ServerModelBank::end_session_00578630) end;
    decltype(&begin_physical_contact_pass_005789c0) start_pass;
    decltype(&prepare_physical_contacts_00578a60) prepare;
    decltype(&solve_physical_contact_links_00578da0) solve;
    decltype(&apply_physical_contact_links_00578de0) apply;
    decltype(&visit_other_model_payloads_00578e20) visit;
    decltype(&collect_physical_neighbors_005792d0) neighbors;
    std::uint32_t trailing_word;
};
NR_ASSERT_LAYOUT_32((sizeof(PhysicalModelBankDispatchStorage)==36), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,begin)==0), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,end)==4), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,start_pass)==8), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,prepare)==12), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,solve)==16), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,apply)==20), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,visit)==24), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,neighbors)==28), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicalModelBankDispatchStorage,trailing_word)==32), "");

struct CollisionLinkDispatchStorage {
    decltype(&physics::delete_collision_link_00579980) delete_link;
    PhysicalModelBankDispatchStorage physical_model_bank_table_006f611c;
};
NR_ASSERT_LAYOUT_32((offsetof(CollisionLinkDispatchStorage,delete_link)==0), "");
NR_ASSERT_LAYOUT_32((offsetof(CollisionLinkDispatchStorage,physical_model_bank_table_006f611c)==4), "");
NR_ASSERT_LAYOUT_32((sizeof(CollisionLinkDispatchStorage)==40), "");
}

namespace nr2003::physics {
// Main 006F6118..006F613F. The bank starts at 006F611C; the final zero's role is unknown.
const core::CollisionLinkDispatchStorage collision_link_table_006f6118={
    &delete_collision_link_00579980,
    {
        &core::ServerModelBank::begin_session_00578610,&core::ServerModelBank::end_session_00578630,
        &core::begin_physical_contact_pass_005789c0,&core::prepare_physical_contacts_00578a60,
        &core::solve_physical_contact_links_00578da0,&core::apply_physical_contact_links_00578de0,
        &core::visit_other_model_payloads_00578e20,&core::collect_physical_neighbors_005792d0,0
    }
};
}

namespace nr2003::core {

// Main 00579750, 10 bytes; original CRT slot 0071DB08.
void __cdecl initialize_physical_model_bank_00579750() {
    construct_physical_model_bank_storage_00579760();
    register_physical_model_bank_exit_00579770();
}

// Main 00579760, 10 bytes.
void* __cdecl construct_physical_model_bank_storage_00579760() {
    return construct_physical_model_bank_00578590(server_model_bank_00c74e20);
}

// Main 00578590, 115 bytes. The 48-slot count belongs to this field only.
void* __fastcall construct_physical_model_bank_00578590(void* object) {
    word(object,4)=0;
    word(object,0x9c8)=0;
    for(U index=0;index<2;++index)word(object,0x138c+index*0x2c44)=0;
    auto* sentinel=reinterpret_cast<std::uint8_t*>(object)+0x9860;
    word(object,0x6c18)=0;
    word(object,0x985c)=0;
    word(sentinel)=0;
    word(sentinel,4)=0;
    word(sentinel,8)=0;
    word(sentinel,12)=0;
    word(object,0x9864)=nr::platform::ptr_to_u32(sentinel);
    word(object,0x9930)=0;
    word(object,0x9934)=0;
    word<std::uint8_t>(object,0x995c)=0;
    word(object)=nr::platform::ptr_to_u32(&physics::collision_link_table_006f6118.physical_model_bank_table_006f611c);
    for(U index=0;index<48;++index)word(object,0x9870+index*4)=0;
    return object;
}

// Main 00579770, 12 bytes.
std::int32_t __cdecl register_physical_model_bank_exit_00579770() {
    return register_exit_006c4f40(destroy_physical_model_bank_00579780);
}

// Main 00579780, 80 bytes. The genuine nonempty-tree edge remains external.
void __cdecl destroy_physical_model_bank_00579780() {
    auto* object=server_model_bank_00c74e20;
    word(object,0x9940)=0;
    word(object,0x9944)=0;
    word(object)=nr::platform::ptr_to_u32(&physics::collision_link_table_006f6118.physical_model_bank_table_006f611c);
    word(object,0x9948)=0;
    word(object,0x993c)=0;
    word(object,0x994c)=0;
    word(object,0x9950)=0;
    auto* root=nr::platform::u32_to_ptr<void>(word<U>(object,0x9868));
    if(root)destroy_physical_model_bank_tree_00579ab0(object+0x985c,nullptr,root);
    word(object,0x9868)=0;
    word(object,0x985c)=0;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
