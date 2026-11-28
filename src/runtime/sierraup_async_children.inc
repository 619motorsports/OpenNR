// Tracked AsyncOp children used by GetMOTD, HTTP and FTP. The index tree
// owns a record with a child reference; the reverse tree also owns its key.
struct TrackedTransportChild;
using TrackedTransportIndex = ResourceIndexTree<DWORD, TrackedTransportChild*>;
using TrackedTransportReverse = ResourceIndexTree<Ref, TrackedTransportIndex::Node*>;

struct TrackedTransportChild {
    Ref operation;
    TrackedTransportReverse::Node* reverse;
};

struct TrackedTransportMaps {
    TrackedTransportIndex byIndex;
    TrackedTransportReverse byChild;
    BYTE repeatIndex, repeatChild;
};

struct TrackedTransportOwner {
    CRITICAL_SECTION lock;
    TrackedTransportMaps maps;
};

static_assert(sizeof(TrackedTransportChild) == 8 &&
              sizeof(TrackedTransportIndex::Node) == 0x18 &&
              sizeof(TrackedTransportReverse::Node) == 0x18 &&
              offsetof(TrackedTransportIndex::Node, key) == 0xc &&
              offsetof(TrackedTransportIndex::Node, entry) == 0x10 &&
              offsetof(TrackedTransportReverse::Node, key) == 0xc &&
              offsetof(TrackedTransportReverse::Node, entry) == 0x10 &&
              offsetof(TrackedTransportReverse::Node, black) == 0x14 &&
              offsetof(TrackedTransportReverse::Node, nil) == 0x15);
static_assert(offsetof(TrackedTransportOwner, maps) == 0x18 &&
              offsetof(TrackedTransportMaps, byChild) == 0x14 &&
              offsetof(TrackedTransportMaps, repeatIndex) == 0x28 &&
              offsetof(TrackedTransportMaps, repeatChild) == 0x29 &&
              sizeof(TrackedTransportOwner) == 0x44);

auto tracked_transport_key(DWORD index) { return index; }
auto tracked_transport_key(Ref child) { return reinterpret_cast<std::uintptr_t>(child); }

template<class Tree, class Key>
auto* bound_tracked_transport_node(Tree& tree, Key key, bool upper = false) {
    auto* result = tree.header;
    const auto order = tracked_transport_key(key);
    for (auto* node = tree.header->parent; node != tree.nil;) {
        const auto current = tracked_transport_key(node->key);
        if (current < order || (upper && current == order)) node = node->right;
        else {
            result = node;
            node = node->left;
        }
    }
    return result;
}

// 00441CC0 / 00441F30: equal keys insert after existing equal keys.
template<class Tree, class Key, class Entry, class KeepKey>
auto* insert_tracked_transport_node(Tree& tree, Key key, Entry entry, KeepKey keepKey) {
    using Node = typename Tree::Node;
    auto* parent = tree.header;
    bool right = false;
    const auto order = tracked_transport_key(key);
    for (auto* node = parent->parent; node != tree.nil; node = node->child(right)) {
        parent = node;
        right = order >= tracked_transport_key(node->key);
    }
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(Node))) Node{
        tree.nil, parent, tree.nil, keepKey(key), entry, 0, 0};
    if (parent == tree.header) tree.header->left = tree.header->parent = tree.header->right = node;
    else {
        parent->child(right) = node;
        if (parent == tree.header->child(right)) tree.header->child(right) = node;
    }
    ++tree.count;
    tree.balance_insert(node);
    return node;
}

void drop_tracked_transport_record(TrackedTransportChild* record) {
    if (record) {
        release(record->operation);
        crt_free_0048f17d(record);
    }
}

// 004418B0 then 004414F0: unlink both indexes before dropping the record.
auto* erase_tracked_transport_child(TrackedTransportMaps& maps, TrackedTransportIndex::Node* node) {
    auto* const record = node->entry;
    auto* const next = unlink_index_node(maps.byIndex, node);
    crt_free_0048f17d(node);
    --maps.byIndex.count;
    auto* const reverse = record->reverse;
    unlink_index_node(maps.byChild, reverse);
    release(reverse->key);
    crt_free_0048f17d(reverse);
    --maps.byChild.count;
    drop_tracked_transport_record(record);
    return next;
}

template<class Tree, class Drop>
void free_tracked_transport_branch(Tree& tree, typename Tree::Node* node, const Drop& drop) {
    while (node != tree.nil) {
        free_tracked_transport_branch(tree, node->right, drop);
        auto* const left = node->left;
        drop(node->key);
        crt_free_0048f17d(node);
        node = left;
    }
}

template<class Tree>
void free_tracked_transport_sentinels(Tree& tree) {
    crt_free_0048f17d(tree.header);
    tree.header = nullptr;
    tree.count = 0;
    crt_free_0048f17d(tree.nil);
    tree.nil = nullptr;
}

void __fastcall construct_tracked_transport_owner_0047bdb0(void* tracker) {
    auto& owner = *static_cast<TrackedTransportOwner*>(tracker);
    InitializeCriticalSection(&owner.lock);
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&owner.lock); }};
    auto& maps = owner.maps;
    maps.byIndex.allocator = maps.byIndex.comparator = 0;
    construct_index_sentinels(maps.byIndex);
    maps.byIndex.allowDuplicates = 1;
    UpdaterCleanup index{[&] { free_tracked_transport_sentinels(maps.byIndex); }};
    maps.byChild.allocator = maps.byChild.comparator = 0;
    construct_index_sentinels(maps.byChild);
    maps.byChild.allowDuplicates = 1;
    maps.repeatIndex = 1;
    maps.repeatChild = 0;
    index.dismiss();
    lock.dismiss();
}

// 00478660 takes parent + 0x5C. The parent deletes its lock separately.
void __fastcall destroy_tracked_transport_owner_00478660(void* storage) {
    auto& maps = *static_cast<TrackedTransportMaps*>(storage);
    auto& index = maps.byIndex;
    auto& reverse = maps.byChild;
    for (auto* node = index.header->left; node != index.header; node = next_index_node(node))
        drop_tracked_transport_record(node->entry);
    free_tracked_transport_branch(reverse, reverse.header->parent, [](Ref child) { release(child); });
    free_tracked_transport_sentinels(reverse);
    free_tracked_transport_branch(index, index.header->parent, [](DWORD) {});
    free_tracked_transport_sentinels(index);
}

Ref __fastcall insert_tracked_transport_child_0043d210(void* tracker, void*, Ref child, DWORD index) {
    auto& owner = *static_cast<TrackedTransportOwner*>(tracker);
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    const ScopedText operation{retain(child)};
    auto& maps = owner.maps;
    if (!maps.repeatIndex) {
        const auto* const match = bound_tracked_transport_node(maps.byIndex, index);
        if (match != maps.byIndex.header && match->key == index) return child;
    }
    if (!maps.repeatChild) {
        const auto* const match = bound_tracked_transport_node(maps.byChild, child);
        if (match != maps.byChild.header && match->key == child) return child;
    }
    auto* const reverse = insert_tracked_transport_node(maps.byChild, child, maps.byIndex.header,
                                                         [](Ref key) { return retain(key); });
    auto* const storage = cpp_allocate_0048c65e(sizeof(TrackedTransportChild));
    auto* const record = storage ? ::new (storage) TrackedTransportChild{retain(child), reverse} : nullptr;
    reverse->entry = insert_tracked_transport_node(maps.byIndex, index, record, [](DWORD key) { return key; });
    return child;
}

bool untrack_transport_child_0043d3b0(TrackedTransportOwner& owner, Ref child) {
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    const ScopedText operation{retain(child)};
    auto& maps = owner.maps;
    auto* node = bound_tracked_transport_node(maps.byChild, child);
    if (node == maps.byChild.header || node->key != child) return false;
    if (!maps.repeatChild) {
        erase_tracked_transport_child(maps, node->entry);
    } else {
        auto* const end = bound_tracked_transport_node(maps.byChild, child, true);
        do {
            auto* const next = next_index_node(node);
            erase_tracked_transport_child(maps, node->entry);
            node = next;
        } while (node != end);
    }
    return true;
}

void __fastcall clear_tracked_transport_owner_0043d520(void* tracker) {
    auto& owner = *static_cast<TrackedTransportOwner*>(tracker);
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    auto& index = owner.maps.byIndex;
    for (auto* node = index.header->left; node != index.header;) {
        const ScopedText operation{retain(node->entry->operation)};
        node = erase_tracked_transport_child(owner.maps, node);
        kill_transport_operation_0043c840(operation.object, nullptr, 1);
    }
}

void __fastcall cancel_tracked_transport_children_0043d830(Ref parent) {
    clear_tracked_transport_owner_0043d520(&field<TrackedTransportOwner, 0x44>(parent));
}

void forward_tracked_transport_child_0043d670(Ref parent, Ref child, DWORD index) {
    if (field<DWORD, 0x34>(parent) == transport_pending &&
        untrack_transport_child_0043d3b0(field<TrackedTransportOwner, 0x44>(parent), child)) {
        method<BYTE (__thiscall*)(Ref, Ref, DWORD), 0xc>(parent)(parent, child, index);
    }
}

struct TrackedTransportCompletion {
    NativeMethod const* methods;
    LONG references;
    Ref parent;
    DWORD index;
};
static_assert(sizeof(TrackedTransportCompletion) == 0x10 &&
              offsetof(TrackedTransportCompletion, parent) == 8 &&
              offsetof(TrackedTransportCompletion, index) == 0xc);

void __fastcall complete_tracked_transport_child_0043d740(TrackedTransportCompletion* completion, void*, Ref child) {
    // AsyncOp::Finish passes a retained reference to the completion's +4 slot.
    const ScopedText operation{child};
    forward_tracked_transport_child_0043d670(completion->parent, operation.object, completion->index);
}

void __fastcall destroy_tracked_transport_completion_0043d7d0(TrackedTransportCompletion* completion) {
    release(completion->parent);
    completion->methods = ref_base_vtable_004a7548;
}

void* __fastcall delete_tracked_transport_completion_0043d7b0(TrackedTransportCompletion* completion,
                                                               void*, unsigned flags) {
    destroy_tracked_transport_completion_0043d7d0(completion);
    if (flags & 1) crt_free_0048f17d(completion);
    return completion;
}

NativeMethod const tracked_transport_completion_vtable_004a92e0[]{
    reinterpret_cast<NativeMethod>(delete_tracked_transport_completion_0043d7b0),
    reinterpret_cast<NativeMethod>(complete_tracked_transport_child_0043d740),
};

Ref __fastcall track_transport_child_0043d6a0(Ref parent, void*, Ref child, DWORD index) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(TrackedTransportCompletion));
    auto* const completion = storage ? ::new (storage) TrackedTransportCompletion{
        tracked_transport_completion_vtable_004a92e0, 0, retain(parent), index} : nullptr;
    assign_reference(field<Ref, 0x20>(child), reinterpret_cast<Ref>(completion));
    return insert_tracked_transport_child_0043d210(&field<TrackedTransportOwner, 0x44>(parent), nullptr, child, index);
}
