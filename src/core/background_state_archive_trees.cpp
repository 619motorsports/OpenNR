#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "background_state_update.h"
#include "background_state_release.h"
#include "crt_startup.h"
#include "physics/persistent_archive.h"

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* p, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p)+offset);
}
void initialize(void* tree) {
    field(tree,0)=0;
    field(tree,4)=0;
    field(tree,8)=0;
    field(tree,12)=0;
    field(tree,16)=0;
    field(tree,8)=reinterpret_cast<std::uintptr_t>(tree)+4;
}
void register_pool(volatile std::uint8_t& guard, void (__cdecl* callback)()) {
    const auto first=guard;
    if ((first&1u)==0) {
        guard=first|1u;
        register_exit_006c4f40(callback);
        const auto second=guard;
        if ((second&1u)==0) {
            guard=second|1u;
            register_exit_006c4f40(callback);
        }
    }
}
}
// Main 0059D380 and 0059D430, 24 bytes each.
void* __thiscall BackgroundArchiveTreeView::initialize_first_0059d380() { initialize(this); return this; }
void* __thiscall BackgroundArchiveTreeView::initialize_second_0059d430() { initialize(this); return this; }

// Main 0059CEB0, 140 bytes. Capture the right child before clearing the left.
void __thiscall BackgroundArchiveTreeView::clear_first_0059ceb0() {
    auto* node=field<nr::physics::PersistentArchiveNodeView*>(this,12);
    if (node != nullptr) {
        auto* left=field<nr::physics::PersistentArchiveNodeView*>(node,8);
        if (left != nullptr) nr::physics::free_persistent_first_tree_00402ad0(reinterpret_cast<nr::physics::PersistentArchiveNodeView*>(this),nullptr,left);
        auto* right=field<nr::physics::PersistentArchiveNodeView*>(node,12);
        field(node,8)=0;
        if (right != nullptr) nr::physics::free_persistent_first_tree_00402ad0(reinterpret_cast<nr::physics::PersistentArchiveNodeView*>(this),nullptr,right);
        field(node,12)=0;
        register_pool(background_archive_first_guard_00fa28cc,nr::physics::persistent_tree_exit_00402c60);
        memory_free_005cfccc(node);
        const auto count=field(this,0);
        field(this,12)=0;
        field(this,0)=count-1u;
    }
    field(this,12)=0;
    field(this,0)=0;
}

// Main 0059D3A0, 135 bytes. This variant retains its count after a null root.
void __thiscall BackgroundArchiveTreeView::clear_second_0059d3a0() {
    auto* node=field<nr::physics::PersistentArchiveNodeView*>(this,12);
    if (node != nullptr) {
        auto* left=field<nr::physics::PersistentArchiveNodeView*>(node,8);
        if (left != nullptr) nr::physics::free_persistent_second_tree_00402b60(reinterpret_cast<nr::physics::PersistentArchiveNodeView*>(this),nullptr,left);
        auto* right=field<nr::physics::PersistentArchiveNodeView*>(node,12);
        field(node,8)=0;
        if (right != nullptr) nr::physics::free_persistent_second_tree_00402b60(reinterpret_cast<nr::physics::PersistentArchiveNodeView*>(this),nullptr,right);
        field(node,12)=0;
        register_pool(background_archive_second_guard_00fa28cb,nr::physics::persistent_tree_exit_00402c50);
        memory_free_005cfccc(node);
        field(this,0)=field(this,0)-1u;
    }
    field(this,12)=0;
}
}
