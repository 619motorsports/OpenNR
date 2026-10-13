#pragma once

#include "view_manager.h"
#include "runtime/rts.h"

namespace nr2003::menus {

inline bool remove_view_node(ViewListNode*& head, ViewListNode*& cursor, void* value) {
    if (!head) return false;
    ViewListNode* node = head;
    ViewListNode* previous = nullptr;
    while (node && node->value != value) { previous = node; node = node->next; }
    if (!node) return false;
    if (cursor == node) cursor = node->next;
    if (previous) previous->next = node->next;
    else head = node->next;
    ::_memFree(node);
    return true;
}

}
