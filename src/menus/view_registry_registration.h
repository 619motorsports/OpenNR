#pragma once

#include "view_registry.h"

namespace nr2003::menus {

bool __fastcall insert_registry_resource_00610e50(ViewRegistry*, void*, void*);
bool __fastcall bind_registry_identity_00610da0(ViewRegistry*, void*, void*, void*);
bool __fastcall bind_registry_resource_00610e20(ViewRegistry*, void*, void*, void*);
bool __fastcall attach_registry_resource_00613710(void*, void*);
void check_view_registry_registration_guards();

}
