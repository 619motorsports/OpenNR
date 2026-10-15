#include "ogl_compiled_state.h"

#pragma const_seg(".rdata")

namespace nr::graphics {

__declspec(allocate(".rdata")) void* ogl_pool_table_1006654c[2] = {
    reinterpret_cast<void*>(&set_compiled_word_10022fd0), reinterpret_cast<void*>(&set_compiled_word_10022fe0)
};
__declspec(allocate(".rdata")) void* ogl_pool_table_10066554[1] = {
    reinterpret_cast<void*>(&delete_compiled_state_subobject_10023520)
};
__declspec(allocate(".rdata")) void* ogl_pool_table_10066558[2] = {
    reinterpret_cast<void*>(&add_reference_ogl_archive_10023040), reinterpret_cast<void*>(&release_ogl_archive_10023050)
};
__declspec(allocate(".rdata")) void* ogl_pool_table_10066560[17] = {
    reinterpret_cast<void*>(&compiled_state_name_10022ff0),
    reinterpret_cast<void*>(&delete_compiled_state_10023000),
    reinterpret_cast<void*>(&compiled_state_identity_10016c40),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_default_false_10005b00),
    reinterpret_cast<void*>(&ogl_empty_one_word_10005bf0),
    reinterpret_cast<void*>(&ogl_default_true_10005a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_empty_three_words_10005bd0),
    reinterpret_cast<void*>(&ogl_empty_three_words_10005bd0),
    reinterpret_cast<void*>(&ogl_empty_two_words_10005c80),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_default_true_10005a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30)
};
__declspec(allocate(".rdata")) void* ogl_pool_table_100665a4[2] = {
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c)
};
__declspec(allocate(".rdata")) void* ogl_pool_table_10065ef4[1] = {
    reinterpret_cast<void*>(&delete_ogl_pool_base_10015900)
};

}
