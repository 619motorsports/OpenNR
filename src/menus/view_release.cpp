#include "view_list.h"

namespace nr2003::menus {

bool __fastcall release_view_object_0060fab0(ViewManager* view, void*, void* resource) {
    return release_view_fields<notify_view_resource_removed_00613740>(view, resource);
}

}
