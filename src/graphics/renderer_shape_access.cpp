#include "renderer_shape.h"

namespace nr2003::menus {

static const char child_node_name_text_00754ec4[] = "ChildNodeDescriptor";
static const char shape_descriptor_name_text_00755174[] = "ShapeDescriptor";

// NR2003.exe 005E3B30 returns the string at 00754EC4.
const char *__fastcall child_node_name_005e3b30(void *) {
  return child_node_name_text_00754ec4;
}

// NR2003.exe 005E43E0 returns the string at 00755174.
const char *__fastcall shape_descriptor_name_005e43e0(void *) {
  return shape_descriptor_name_text_00755174;
}

} // namespace nr2003::menus
