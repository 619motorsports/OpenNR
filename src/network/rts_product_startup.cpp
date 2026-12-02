#include "rts_product_version.h"
#include "rts_message_format.h"
#include "rts_product_version_queries.h"
#include "physics/rts_deferred_loader.h"
#include "physics/rts_profile_native_error.h"
#include <Windows.h>
#include <intrin.h>
#include "rts_product_startup.h"

namespace nr2003::network {

// rts.dll 10014870, 10 bytes. The receiver's complete storage extent remains unknown.
void* __cdecl start_product_version_10014870() {
    return initialize_product_version_100146d0(rts_product_startup_receiver_10058b2c);
}

// rts.dll 10014860, five bytes. Original CRT slot 1002B0D8 selects this entry.
void* __cdecl start_product_version_jump_10014860() {
    return start_product_version_10014870();
}

}

