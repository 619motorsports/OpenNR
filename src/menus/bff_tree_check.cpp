#include "bff_tree.h"

#include <cassert>

namespace nr2003::menus {

void check_bff_tree() {
    ResourceTree tree{};
    ResourceNodeBase first{}, root{}, last{};
    tree.count = 3;
    tree.sentinel.parent = &tree.sentinel;
    tree.sentinel.left = &root;
    root.parent = &tree.sentinel;
    root.left = &first;
    root.right = &last;
    first.parent = &root;
    last.parent = &root;
    ResourceNodeBase* end = nullptr;
    bff_end_005fab70(&tree, nullptr, &end);
    assert(end == &tree.sentinel);
    assert(bff_minimum_0045b2b0(&root) == &first);
    assert(bff_minimum_004712e0(&root) == &first);
    assert(bff_successor_0045b280(&first) == &root);
    assert(bff_successor_0045b280(&root) == &last);
    assert(bff_successor_0045b280(&last) == end);
}

}
