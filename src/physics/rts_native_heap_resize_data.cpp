#include "rts_native_heap_resize.h"

namespace nr::physics {

// Complete native two-entry SEH tables. Each handler includes its register-restore prefix.
const nr2003::core::CrtSehScope rts_resize_scopes_10025568[2] = {
    {-1, nullptr, reinterpret_cast<char*>(rts_reallocate_10018da1) + 0x183},
    {-1, nullptr, reinterpret_cast<char*>(rts_reallocate_10018da1) + 0x2d3}
};
const nr2003::core::CrtSehScope rts_size_scopes_10025580[2] = {
    {-1, nullptr, reinterpret_cast<char*>(rts_heap_size_100190d0) + 0x67},
    {-1, nullptr, reinterpret_cast<char*>(rts_heap_size_100190d0) + 0xe2}
};

}
