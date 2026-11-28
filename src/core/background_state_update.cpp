#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "background_state_update.h"
#include "background_state_acquire.h"
#include "background_state_tree_lifecycle.h"
#include "crt_startup.h"
#include "game_background.h"
#include "menus/bff_tree.h"
#include "network/communication.h"
#include "network/session_result_archive.h"
#include "network/session_transfer_submit.h"
#include "network/socket_startup.h"

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* p, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p)+offset);
}
void release(void* p) { network::snapshot_release_jump_005cff12(static_cast<PersistentObject*>(p)); }
}

// Main 0059B650, 60 bytes. Acquire again after the context queries.
void __cdecl update_game_states_0059b650() {
    if (acquire_background_state_service_0059b7a0() == nullptr) return;
    if (!network::valid_context_005c2cf0(game_background_context_00c08194)) return;
    if (network::context_mode_005c2d20(game_background_context_00c08194) != 1) return;
    reinterpret_cast<BackgroundStateUpdateView*>(acquire_background_state_service_0059b7a0())->update_phase_0059ba20();
}

// Main 0059BAE0, 365 bytes. Re-read each tree count after external calls.
void __thiscall BackgroundStateUpdateView::clear_0059bae0() {
    const std::uint32_t offsets[]={7u,11u,55u,59u};
    for (const auto offset : offsets) {
        auto* object=field<void*>(this,offset);
        if (object != nullptr) {
            release(object);
            field(this,offset)=0;
        }
    }
    while (field<std::int32_t>(this,15)>0) {
        auto* root=field<menus::ResourceNodeBase*>(this,27);
        auto* node=root ? menus::bff_minimum_0045b2b0(root) : reinterpret_cast<menus::ResourceNodeBase*>(reinterpret_cast<std::uintptr_t>(this)+19);
        release(field<void*>(node,16));
        if (field(this,15)==0) break;
        menus::bff_successor_0045b280(node);
        const auto count=field(this,15);
        field(this,15)=count-1u;
        reinterpret_cast<menus::ResourceNodeBase*>(reinterpret_cast<std::uintptr_t>(this)+19)->remove_10012af0(node);
        field(node,8)=0;
        field(node,12)=0;
        field(node,4)=0;
        background_tree_pool_0059d450();
        background_tree_pool_0059d450();
        memory_free_005cfccc(node);
    }
    while (field<std::int32_t>(this,35)>0) {
        auto* root=field<menus::ResourceNodeBase*>(this,47);
        auto* node=root ? menus::bff_minimum_0045b2b0(root) : reinterpret_cast<menus::ResourceNodeBase*>(reinterpret_cast<std::uintptr_t>(this)+39);
        release(field<void*>(node,16));
        if (field(this,35)==0) break;
        menus::bff_successor_0045b280(node);
        const auto count=field(this,35);
        field(this,35)=count-1u;
        reinterpret_cast<menus::ResourceNodeBase*>(reinterpret_cast<std::uintptr_t>(this)+39)->remove_10012af0(node);
        field(node,8)=0;
        field(node,12)=0;
        field(node,4)=0;
        background_tree_pool_0059d480();
        const auto guard=background_tree_guard_00fa9bd5;
        if ((guard&1u)==0) {
            background_tree_guard_00fa9bd5=guard|1u;
            register_exit_006c4f40(background_tree_exit_0059d4b0);
        }
        memory_free_005cfccc(node);
    }
    auto* name=field<void*>(this,3);
    if (name != nullptr) {
        memory_free_005cfccc(name);
        field(this,3)=0;
    }
    field<std::uint8_t>(this,0)=0;
    field<std::uint8_t>(this,1)=0;
    field<std::uint8_t>(this,2)=0;
    network::submit_context_transfer_005c38b0(game_background_context_00c08194,8,0,nullptr);
}
}
