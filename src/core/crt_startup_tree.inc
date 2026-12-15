namespace {
namespace startup_tree_heap = CRT_IMAGE(nr2003::menus, nr2003::server);

struct StartupTreeValue {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  view_text::Text text;
#else
  alignas(4) unsigned char text[0x10];
#endif
  AtomicReference *volatile reference;
  unsigned char payload_tail[8];
};
struct StartupTreeNode {
  StartupTreeNode *volatile left;
  StartupTreeNode *volatile parent;
  StartupTreeNode *volatile right;
  StartupTreeValue value;
  volatile std::uint8_t color;
  volatile std::uint8_t is_nil;
};
#ifndef _WIN32
struct StartupTreeNodePtr32 {
  volatile std::uint32_t token;
  StartupTreeNode *get() const {
    return nr::platform::u32_to_ptr<StartupTreeNode>(token);
  }
  operator StartupTreeNode *() const { return get(); }
  StartupTreeNode *operator->() const { return get(); }
  StartupTreeNodePtr32 &operator=(StartupTreeNode *ptr) {
    token = nr::platform::ptr_to_u32(ptr);
    return *this;
  }
  StartupTreeNodePtr32 &operator=(std::nullptr_t) {
    token = 0u;
    return *this;
  }
};
#endif
struct StartupTree {
  volatile std::uint8_t allocator;
  volatile std::uint8_t compare;
#ifndef _WIN32
  StartupTreeNodePtr32 head;
  StartupTreeNodePtr32 nil;
#else
  StartupTreeNode *volatile head;
  StartupTreeNode *volatile nil;
#endif
  volatile std::uint8_t allow_duplicates;
  volatile std::uint32_t size;
};
NR_ASSERT_LAYOUT_32((sizeof(StartupTreeValue) == 0x1c &&
              offsetof(StartupTreeValue, reference) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(StartupTreeNode) == 0x2c &&
              offsetof(StartupTreeNode, left) == 0 &&
              offsetof(StartupTreeNode, parent) == 4 &&
              offsetof(StartupTreeNode, right) == 8 &&
              offsetof(StartupTreeNode, value) == 0x0c &&
              offsetof(StartupTreeNode, color) == 0x28 &&
              offsetof(StartupTreeNode, is_nil) == 0x29), "");
NR_ASSERT_LAYOUT_32((sizeof(StartupTree) == 0x14 &&
              offsetof(StartupTree, allocator) == 0 &&
              offsetof(StartupTree, compare) == 1 &&
              offsetof(StartupTree, head) == 4 &&
              offsetof(StartupTree, nil) == 8 &&
              offsetof(StartupTree, allow_duplicates) == 0x0c &&
              offsetof(StartupTree, size) == 0x10), "");
static_assert(std::is_trivially_default_constructible_v<StartupTree> &&
              std::is_trivially_default_constructible_v<StartupTreeNode>);

constexpr auto startup_tree_home = CRT_IMAGE(0x00f9cea4u, 0x00f9bf14u);

StartupTreeNode *allocate_startup_tree_node() {
  // Start the node lifetime without initializing the sentinel payload.
  return ::new (startup_tree_heap::allocate_no_track_object_00401d10(
      sizeof(StartupTreeNode))) StartupTreeNode;
}

// Main 00659830 / Server 00659340: the construct wrapper passes byte
// addresses in its saved ECX word, not zero-filled allocator/comparator tags.
void construct_startup_tree(StartupTree &tree, std::uint32_t entry_ecx) {
  tree.allocator = static_cast<std::uint8_t>(entry_ecx >> 16);
  tree.compare = static_cast<std::uint8_t>(entry_ecx >> 24);
  tree.allow_duplicates = 0;
  auto *const nil = allocate_startup_tree_node();
  nil->parent = nullptr;
  nil->color = 1;
  nil->is_nil = 0;
  tree.nil = nil;
  nil->is_nil = 1;
  tree.nil->left = nullptr;
  tree.nil->right = nullptr;
  StartupTreeNode *const root = tree.nil;
  auto *const head = allocate_startup_tree_node();
  head->parent = root;
  head->color = 0;
  head->is_nil = 0;
  tree.head = head;
  head->left = head;
  StartupTreeNode *const published_head = tree.head;
  published_head->right = published_head;
  tree.size = 0;
}

void destroy_startup_tree_text(StartupTreeValue &value) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  view_text::destroy(value.text);
#else
  clear_game_view_character_text_0062d470(value.text, nullptr);
#endif
}
} // namespace

// Use the native kernel32 import, not the SDK's intrinsic macro.
#pragma push_macro("InterlockedDecrement")
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG *);

namespace {
// Main 00659960 / Server 00659470. Like the view-address lifetime frame,
// state 0 covers both releases; unwinding only repeats the COW cleanup.
__declspec(noinline) void destroy_startup_tree_value(StartupTreeValue &value) {
  auto *const reference = value.reference;
#ifdef _WIN32
  __try {
    if (reference && InterlockedDecrement(&reference->count) <= 0)
      reference->methods[0](reference, 1);
    destroy_startup_tree_text(value);
  } __finally {
    if (AbnormalTermination())
      destroy_startup_tree_text(value);
  }
#else
  if (reference && InterlockedDecrement(&reference->count) <= 0)
    reference->methods[0](reference, 1);
  destroy_startup_tree_text(value);
#endif
}
#pragma pop_macro("InterlockedDecrement")

// Main 0065BEE0 / Server 0065B9F0, also inlined at the outermost level of exit.
void clear_startup_tree_subtree(StartupTree &tree, StartupTreeNode *node) {
  while (node != tree.nil) {
    clear_startup_tree_subtree(tree, node->right);
    auto *const left = node->left;
    destroy_startup_tree_value(node->value);
    startup_tree_heap::delete_no_track_object_00401cf0(node);
    node = left;
  }
}

template <bool Left> StartupTreeNode *startup_tree_extreme(StartupTreeNode *node) {
  auto *child = Left ? node->left : node->right;
  while (!child->is_nil) {
    node = child;
    child = Left ? node->left : node->right;
  }
  return node;
}

// Main 0065ADF0 / Server 0065A900. The header is not the nil sentinel.
StartupTreeNode *startup_tree_successor(StartupTreeNode *node) {
  auto *const right = node->right;
  if (!right->is_nil)
    return startup_tree_extreme<true>(right);
  auto *parent = node->parent;
  while (node == parent->right) {
    node = parent;
    parent = parent->parent;
  }
  return node->right == parent ? node : parent;
}

template <bool Left>
StartupTreeNode *volatile &startup_tree_child(StartupTreeNode *node) {
  if constexpr (Left)
    return node->left;
  else
    return node->right;
}

template <bool TestLeft = true>
void replace_startup_tree_link(StartupTree &tree, StartupTreeNode *node,
                               StartupTreeNode *replacement) {
  StartupTreeNode *const head = tree.head;
  if (head->parent == node) {
    head->parent = replacement;
  } else {
    auto *const parent = node->parent;
    if (startup_tree_child<TestLeft>(parent) == node)
      startup_tree_child<TestLeft>(parent) = replacement;
    else
      startup_tree_child<!TestLeft>(parent) = replacement;
  }
}

template <bool Left>
void rotate_startup_tree(StartupTree &tree, StartupTreeNode *node,
                         StartupTreeNode *pivot) {
  startup_tree_child<!Left>(node) = startup_tree_child<Left>(pivot);
  auto *const middle = startup_tree_child<Left>(pivot);
  if (middle != tree.nil)
    middle->parent = node;
  pivot->parent = node->parent;
  replace_startup_tree_link<Left>(tree, node, pivot);
  startup_tree_child<Left>(pivot) = node;
  node->parent = pivot;
}

template <bool Left>
void rotate_startup_tree(StartupTree &tree, StartupTreeNode *node) {
  rotate_startup_tree<Left>(tree, node, startup_tree_child<!Left>(node));
}

// The mirrored branches test the near color first. Keep the subsequent
// loads live: rotations and recoloring can change the link being read.
template <bool Left>
bool repair_startup_tree_branch(StartupTree &tree, StartupTreeNode *node,
                                StartupTreeNode *sibling) {
  if (sibling->color == 0) {
    sibling->color = 1;
    node->parent->color = 0;
    rotate_startup_tree<Left>(tree, node->parent);
    sibling = startup_tree_child<!Left>(node->parent);
  }
  if (startup_tree_child<Left>(sibling)->color == 1 &&
      startup_tree_child<!Left>(sibling)->color == 1) {
    sibling->color = 0;
    return false;
  }
  if (startup_tree_child<!Left>(sibling)->color == 1) {
    startup_tree_child<Left>(sibling)->color = 1;
    auto *const pivot = startup_tree_child<Left>(sibling);
    sibling->color = 0;
    rotate_startup_tree<!Left>(tree, sibling, pivot);
    sibling = startup_tree_child<!Left>(node->parent);
  }
  sibling->color = node->parent->color;
  node->parent->color = 1;
  startup_tree_child<!Left>(sibling)->color = 1;
  rotate_startup_tree<Left>(tree, node->parent);
  return true;
}

void fix_startup_tree_erase(StartupTree &tree, StartupTreeNode *node) {
  StartupTreeNode *head = tree.head;
  while (head->parent != node && node->color == 1) {
    auto *const parent = node->parent;
    auto *const left = parent->left;
    const bool repaired =
        node == left ? repair_startup_tree_branch<true>(tree, node, parent->right)
                     : repair_startup_tree_branch<false>(tree, node, left);
    if (repaired)
      break;
    head = tree.head;
    node = node->parent;
  }
  node->color = 1;
}

// Main 0065A880 / Server 0065A390. Relink the successor itself; do not
// copy its payload over the node whose payload is about to be destroyed.
StartupTreeNode *erase_startup_tree_node(StartupTree &tree,
                                         StartupTreeNode *node) {
  auto *const next = startup_tree_successor(node);
  auto *const left = node->left;
  StartupTreeNode *const nil = tree.nil;
  auto *successor = node;
  StartupTreeNode *replacement;
  if (left == nil) {
    replacement = node->right;
  } else {
    auto *const right = node->right;
    if (right == nil) {
      replacement = left;
    } else {
      successor = startup_tree_extreme<true>(right);
      replacement = successor->right;
    }
  }
  if (successor == node) {
    replacement->parent = node->parent;
    replace_startup_tree_link(tree, node, replacement);
    StartupTreeNode *head = tree.head;
    if (head->left == node) {
      auto *const right = node->right;
      head->left = right == tree.nil
                       ? node->parent : startup_tree_extreme<true>(replacement);
    }
    head = tree.head;
    if (head->right == node) {
      auto *const live_left = node->left;
      head->right = live_left == tree.nil
                        ? node->parent : startup_tree_extreme<false>(replacement);
    }
  } else {
    left->parent = successor;
    successor->left = node->left;
    if (successor == node->right) {
      replacement->parent = successor;
    } else {
      replacement->parent = successor->parent;
      successor->parent->left = replacement;
      successor->right = node->right;
      node->right->parent = successor;
    }
    replace_startup_tree_link(tree, node, successor);
    successor->parent = node->parent;
    const auto old_node_color = node->color;
    const auto old_color = successor->color;
    successor->color = old_node_color;
    node->color = old_color;
  }
  if (node->color == 1)
    fix_startup_tree_erase(tree, replacement);
  destroy_startup_tree_value(node->value);
  startup_tree_heap::delete_no_track_object_00401cf0(node);
  tree.size = tree.size - 1u;
  return next;
}

// Main 0064E0C0 -> 0064E0D0 / Server 0064DBD0 -> 0064DBE0.
void __cdecl CRT_IMAGE(finish_startup_tree_0064e0c0,
                       finish_startup_tree_0064dbd0)() {
  auto &tree = *std::launder(reinterpret_cast<StartupTree *>(
      startup_zero_storage<startup_tree_home>()));
  StartupTreeNode *const end = tree.head;
  const auto count = tree.size;
  auto *first = end->left;
  if (count != 0) {
    clear_startup_tree_subtree(tree, end->parent);
    StartupTreeNode *head = tree.head;
    head->parent = tree.nil;
    head = tree.head;
    tree.size = 0;
    head->left = head;
    head = tree.head;
    head->right = head;
    // The native begin getter observes the reset header; its output is dead.
    (void)tree.head->left;
  } else {
    while (first != end) {
      auto *const node = first;
      first = startup_tree_successor(first);
      erase_startup_tree_node(tree, node);
    }
  }
  startup_tree_heap::delete_no_track_object_00401cf0(tree.head);
  StartupTreeNode *const nil = tree.nil;
  tree.head = nullptr;
  tree.size = 0;
  startup_tree_heap::delete_no_track_object_00401cf0(nil);
  tree.nil = nullptr;
}

[[gnu::used]] __declspec(noinline) void __fastcall
construct_startup_tree_3541(std::uint32_t entry_ecx) {
  auto *const tree = ::new (startup_zero_storage<startup_tree_home>()) StartupTree;
  construct_startup_tree(*tree, entry_ecx);
}
} // namespace

// The table walker carries ECX across calls. Return with the exit pointer there.
#ifdef _WIN32
__declspec(naked) void __cdecl CRT_IMAGE(cpp_initializer_0064e080,
                                        cpp_initializer_0064db90)() {
  __asm {
    push ecx
    call construct_startup_tree_3541
    pop ecx
  }
  // Clang's MS asm cannot encode this function address as a COFF push immediate.
  __asm__ volatile("pushl $%c0"
                   :
                   : "i"(&CRT_IMAGE(finish_startup_tree_0064e0c0,
                                    finish_startup_tree_0064dbd0)));
  __asm {
    call CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)
    pop ecx
    ret
  }
}
#else
void __cdecl CRT_IMAGE(cpp_initializer_0064e080, cpp_initializer_0064db90)() {
  construct_startup_tree_3541(0);
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      &CRT_IMAGE(finish_startup_tree_0064e0c0, finish_startup_tree_0064dbd0));
}
#endif
