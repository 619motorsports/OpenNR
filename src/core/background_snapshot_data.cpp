#include "background_snapshot_objects.h"
namespace nr2003::core {
char weekend_descriptor_name_00752fc4[22]="WeekendInfoDescriptor";
char session_descriptor_name_00752fdc[22]="SessionInfoDescriptor";
std::uint32_t weekend_loading_info_00ee1070[3]{};
std::uint32_t session_loading_info_00ee1044[3]{};
char weekend_loading_name_00752f44[22]="WeekendInfoDescriptor";
char session_loading_name_00752f5c[22]="SessionInfoDescriptor";
void* const weekend_descriptor_table_006f7678[3]={
    reinterpret_cast<void*>(archive_weekend_descriptor_005bf3f0),
    reinterpret_cast<void*>(weekend_descriptor_class_005c13b0),
    reinterpret_cast<void*>(delete_weekend_descriptor_005c13c0)};
void* const session_descriptor_table_006f7684[3]={
    reinterpret_cast<void*>(archive_session_descriptor_005bf570),
    reinterpret_cast<void*>(session_descriptor_class_005c13e0),
    reinterpret_cast<void*>(delete_session_descriptor_005c13f0)};
}
