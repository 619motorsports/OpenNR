#include "crt_arguments.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D753E..006D754E. Forward the full character word and full classifier result.
__declspec(noinline) std::int32_t __cdecl crt_is_lead_byte_006d753e(std::uint32_t character) {
    return crt_classify_byte_006d7587(character, 0, 4);
}

}
#pragma runtime_checks("", restore)
