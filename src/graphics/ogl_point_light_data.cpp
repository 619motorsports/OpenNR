#include "ogl_point_light.h"
#include "ogl_compiled_state.h"
namespace nr::graphics {
// rend_ogl.dll 100658C4, complete 2-slot table.
void* const ogl_point_light_archive_table_100658c4[2]={
 reinterpret_cast<void*>(&retain_ogl_point_light_archive_100103f0),
 reinterpret_cast<void*>(&release_ogl_point_light_archive_10010400)
};
// rend_ogl.dll 100658D0, complete 17-slot table.
void* const ogl_point_light_reference_table_100658d0[17]={
 reinterpret_cast<void*>(&get_ogl_point_light_name_10010310),
 reinterpret_cast<void*>(&delete_ogl_point_light_10010320),
 reinterpret_cast<void*>(&get_ogl_light_reference_10016c00),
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
// rend_ogl.dll 10065914, complete 6-slot table.
void* const ogl_point_light_table_10065914[6]={
 reinterpret_cast<void*>(&retain_ogl_light_10010260),
 reinterpret_cast<void*>(&release_ogl_light_10010270),
 reinterpret_cast<void*>(&set_ogl_point_light_position_10010290),
 reinterpret_cast<void*>(&set_ogl_point_light_first_vector_100102b0),
 reinterpret_cast<void*>(&set_ogl_point_light_second_vector_100102d0),
 reinterpret_cast<void*>(&get_ogl_point_light_position_100102f0)
};
// rend_ogl.dll 1006592C, complete 2-slot table.
void* const ogl_light_archive_base_table_1006592c[2]={
 reinterpret_cast<void*>(&add_reference_ogl_archive_10023040),
 reinterpret_cast<void*>(&release_ogl_archive_10023050)
};
// rend_ogl.dll 10065938, complete 17-slot table.
void* const ogl_light_reference_base_table_10065938[17]={
 reinterpret_cast<void*>(&ogl_purecall_1005954c),
 reinterpret_cast<void*>(&delete_ogl_reference_base_10010240),
 reinterpret_cast<void*>(&ogl_purecall_1005954c),
 reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
 reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
 reinterpret_cast<void*>(&ogl_default_false_10005b00),
 reinterpret_cast<void*>(&ogl_empty_one_word_10005bf0),
 reinterpret_cast<void*>(&ogl_default_true_10005a30),
 reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
 reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
 reinterpret_cast<void*>(&ogl_purecall_1005954c),
 reinterpret_cast<void*>(&ogl_empty_three_words_10005bd0),
 reinterpret_cast<void*>(&ogl_empty_two_words_10005c80),
 reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
 reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
 reinterpret_cast<void*>(&ogl_default_true_10005a30),
 reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30)
};
// rend_ogl.dll1006ED08..1006ED12; padding excluded.
const char ogl_point_light_name_1006ed08[11]="PointLight";
}
