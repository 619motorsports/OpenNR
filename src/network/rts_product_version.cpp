#include "rts_product_version.h"
#include "rts_message_format.h"

namespace nr2003::network {

// rts.dll 100146D0 proves the 64-byte destination and all four version DWORDs.
char rts_product_version_text_1002bba8[64] = "unknown";
volatile std::int32_t rts_product_version_numbers_10058b30[4]{};
char rts_product_version_format_1002bc94[15] = "%s.%d.%d.%d.%d";

}

// rts.dll 10014980, 64 bytes. Retain the native reverse-order version reads.
const char* __cdecl productVersionString() {
    using namespace nr2003::network;
    if (*reinterpret_cast<volatile char*>(rts_product_version_text_1002bba8) == 0) {
        const auto micro = rts_product_version_numbers_10058b30[3];
        const auto mini = rts_product_version_numbers_10058b30[2];
        const auto minor = rts_product_version_numbers_10058b30[1];
        const auto major = rts_product_version_numbers_10058b30[0];
        rts_format_buffer_100166e0(rts_product_version_text_1002bba8,
            rts_product_version_format_1002bc94, rts_product_name_1002bbe8,
            major, minor, mini, micro);
    }
    return nr2003::network::rts_product_version_text_1002bba8;
}

// rts.dll 100149C0 and 100149D0, six bytes each.
int __cdecl productMajorVersion() {
    return nr2003::network::rts_product_version_numbers_10058b30[0];
}

int __cdecl productMinorVersion() {
    return nr2003::network::rts_product_version_numbers_10058b30[1];
}
