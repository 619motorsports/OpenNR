#include "view_manager.h"

#include <cassert>

namespace nr2003::menus {

void check_view_selection() {
    ViewManager view{};
    int identities[4]{};
    auto* a = &identities[0];
    auto* b = &identities[1];
    auto* c = &identities[2];
    auto* missing = &identities[3];
    assert(select_view_resource_0060f730(&view, nullptr, nullptr));
    assert(activate_view_resource_0060f7f0(&view, nullptr, nullptr));
    assert(!activate_view_resource_0060f7f0(&view, nullptr, missing));
    assert(view.current_resource == missing);
    assert(select_view_resource_0060f730(&view, nullptr, missing));

    ViewListNode nodes[] = {{a, &nodes[1]}, {b, &nodes[2]}, {c, nullptr}};
    view.resources = nodes;
    view.current_resource = b;
    assert(rotate_view_resource_0060f750(&view, nullptr, a));
    assert(view.resources == &nodes[1] && nodes[1].next == &nodes[2]);
    assert(nodes[2].next == &nodes[0] && nodes[0].next == nullptr);
    assert(view.resource_cursor == &nodes[2]);

    view.resources = nodes;
    nodes[0].next = &nodes[1]; nodes[1].next = &nodes[2]; nodes[2].next = nullptr;
    view.current_resource = a;
    assert(rotate_view_resource_0060f750(&view, nullptr, b));
    assert(nodes[0].next == &nodes[2] && nodes[2].next == &nodes[1] && !nodes[1].next);
    assert(view.resource_cursor == &nodes[2]);
    assert(rotate_view_resource_0060f750(&view, nullptr, b));
    assert(!rotate_view_resource_0060f750(&view, nullptr, missing));
    assert(nodes[0].next == &nodes[2] && nodes[2].next == &nodes[1]);

    view.current_resource = nullptr;
    assert(!activate_view_resource_0060f7f0(&view, nullptr, missing));
    assert(view.current_resource == missing && view.resources == nodes);
    nodes[0].next = nullptr;
    view.current_resource = a;
    assert(rotate_view_resource_0060f750(&view, nullptr, a));
    assert(view.resources == nodes && !view.resource_cursor);
}

}
