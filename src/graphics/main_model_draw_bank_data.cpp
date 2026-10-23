#include "main_model_draw_banks.h"

namespace nr2003::menus {
// The next physical word is the separately owned -1.0F at006F3A2C.
void* const model_bank_parent_table_006f3a28[1] = {
    reinterpret_cast<void*>(delete_model_bank_parent_004f0530)
};
}
namespace nr2003::core {
// The pointer slot excludes the four-byte gap before the pool header.
unsigned char parent_record_pool_slot_00a6c260[4]{};
// Five DWORDs and322 complete48-byte records, including the final sentinel.
unsigned char parent_record_pool_header_00a6c268[20 + 322 * 48]{};
}
