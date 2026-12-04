#include "ogl_white_resource.h"

#pragma const_seg(".rdata")

namespace nr::graphics {
char ogl_white_name_10070f54[16] = "CompiledTexture";

__declspec(allocate(".rdata")) void* ogl_white_table_10065e50[10] = {
    reinterpret_cast<void*>(&retain_ogl_white_view_10015e10),
    reinterpret_cast<void*>(&release_ogl_white_view_10015e20),
    reinterpret_cast<void*>(&zero_ogl_white_10005c10), reinterpret_cast<void*>(&zero_ogl_white_10005c10),
    reinterpret_cast<void*>(&read_ogl_white_word_10015950), reinterpret_cast<void*>(&read_ogl_white_word_10015960),
    reinterpret_cast<void*>(&zero_ogl_white_10036670), reinterpret_cast<void*>(&zero_ogl_white_10036650),
    reinterpret_cast<void*>(&zero_ogl_white_10036680), reinterpret_cast<void*>(&zero_ogl_white_10036660)
};
__declspec(allocate(".rdata")) void* ogl_white_table_10065e78[1] = {
    reinterpret_cast<void*>(&delete_ogl_white_view_10015e00)
};
__declspec(allocate(".rdata")) void* ogl_white_table_10065e7c[2] = {
    reinterpret_cast<void*>(&add_reference_ogl_archive_10023040),
    reinterpret_cast<void*>(&release_ogl_white_reference_10015940)
};
__declspec(allocate(".rdata")) void* ogl_white_table_10065e88[17] = {
    reinterpret_cast<void*>(&name_ogl_white_100159a0), reinterpret_cast<void*>(&delete_ogl_white_100159b0),
    reinterpret_cast<void*>(&identity_ogl_white_10016ce0),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30), reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_default_false_10005b00), reinterpret_cast<void*>(&ogl_empty_one_word_10005bf0),
    reinterpret_cast<void*>(&ogl_default_true_10005a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30), reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_empty_three_words_10005bd0), reinterpret_cast<void*>(&ogl_empty_three_words_10005bd0),
    reinterpret_cast<void*>(&ogl_empty_two_words_10005c80),
    reinterpret_cast<void*>(&clear_ogl_white_dirty_10015970), reinterpret_cast<void*>(&set_ogl_white_dirty_10015990),
    reinterpret_cast<void*>(&ogl_default_true_10005a30), reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30)
};
__declspec(allocate(".rdata")) void* ogl_white_table_10065ecc[10] = {
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c)
};
}
