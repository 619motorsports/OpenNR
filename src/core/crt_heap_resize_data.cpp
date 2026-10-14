#include "crt_heap_resize.h"

namespace nr2003::core {

const CrtSehScope crt_resize_scopes_006ffde0[2] = {
    {-1, nullptr, reinterpret_cast<char*>(crt_reallocate_006cc08f) + 0x183},
    {-1, nullptr, reinterpret_cast<char*>(crt_reallocate_006cc08f) + 0x2d3}
};
const CrtSehScope crt_size_scopes_006ffdf8[2] = {
    {-1, nullptr, reinterpret_cast<char*>(crt_heap_size_006cc3be) + 0x67},
    {-1, nullptr, reinterpret_cast<char*>(crt_heap_size_006cc3be) + 0xe2}
};

}
