#include "svcar_descriptor.h"

namespace nr2003::core {
char svcar_descriptor_name_00752fb4[16]="SVCarDescriptor";
void* const svcar_descriptor_table_006f766c[3]={
    reinterpret_cast<void*>(archive_svcar_descriptor_005bf290),
    reinterpret_cast<void*>(svcar_descriptor_class_005c1320),
    reinterpret_cast<void*>(delete_svcar_descriptor_005c1330)};

// Main 005C1320, six bytes.
const char* __fastcall svcar_descriptor_class_005c1320(void*) { return svcar_descriptor_name_00752fb4; }
}
