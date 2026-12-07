#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include <cstddef>

#pragma const_seg(".rdata")
#pragma section(".rdata$R", read)

namespace nr::graphics {

const char* __cdecl ogl_compiled_name_10022bc0();
void* __fastcall ogl_resource_adapter_identity_10016c20(void*);
void* __fastcall delete_ogl_resource_adapter_10022bd0(void*, void*, std::uint32_t);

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

// One physical record window, not original array or class bounds.
struct CompiledStaticInterfaceRecords {
    decltype(&add_reference_ogl_archive_10023040) retain;
    decltype(&release_ogl_archive_10023050) release;
    std::uint32_t literal_100662ec;
    decltype(&ogl_compiled_name_10022bc0) name;
    decltype(&delete_ogl_resource_adapter_10022bd0) delete_object;
    decltype(&ogl_resource_adapter_identity_10016c20) identity;
    decltype(&ogl_shared_exit_callback_10057a30) callback_100662fc;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066300;
    decltype(&ogl_default_false_10005b00) default_false;
    decltype(&ogl_empty_one_word_10005bf0) one_word;
    decltype(&ogl_default_true_10005a30) default_true_1006630c;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066310;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066314;
    decltype(&ogl_empty_three_words_10005bd0) three_words_10066318;
    decltype(&ogl_empty_three_words_10005bd0) three_words_1006631c;
    decltype(&ogl_empty_two_words_10005c80) two_words;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066324;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066328;
    decltype(&ogl_default_true_10005a30) default_true_1006632c;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066330;
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledStaticInterfaceRecords) == 80), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledStaticInterfaceRecords, name) == 12), "");

// rend_ogl.dll 100662E4..10066333; the zero word has no proved role.
extern "C" __declspec(allocate(".rdata$R"))
const CompiledStaticInterfaceRecords ogl_compiled_adapter_words_100662e4 = {
    &add_reference_ogl_archive_10023040,
    &release_ogl_archive_10023050,
    0,
    &ogl_compiled_name_10022bc0,
    &delete_ogl_resource_adapter_10022bd0,
    &ogl_resource_adapter_identity_10016c20,
    &ogl_shared_exit_callback_10057a30,
    &ogl_shared_exit_callback_10057a30,
    &ogl_default_false_10005b00,
    &ogl_empty_one_word_10005bf0,
    &ogl_default_true_10005a30,
    &ogl_shared_exit_callback_10057a30,
    &ogl_shared_exit_callback_10057a30,
    &ogl_empty_three_words_10005bd0,
    &ogl_empty_three_words_10005bd0,
    &ogl_empty_two_words_10005c80,
    &ogl_shared_exit_callback_10057a30,
    &ogl_shared_exit_callback_10057a30,
    &ogl_default_true_10005a30,
    &ogl_shared_exit_callback_10057a30
};

// Existing provider types stay local to this data-only unit.
void* __attribute__((thiscall)) get_ogl_resource_auxiliary_vector_1001e4a0(void*, void*);
const char* __cdecl ogl_compiled_name_10022c50();
void* __fastcall delete_ogl_resource_instance_10022c60(void*, void*, std::uint32_t);
void* __fastcall ogl_resource_instance_identity_10016c30(void*);
void __attribute__((thiscall)) capture_ogl_tso_child_10022c00(void*, void*);
void __attribute__((thiscall)) set_ogl_tso_child_vector_10022c10(
    void*, std::uint32_t, std::uint32_t, std::uint32_t);
bool __fastcall test_ogl_resource_instance_child_10022c20(void*);
void __attribute__((thiscall)) forward_ogl_tso_phase34_10022c30(void*);
void __attribute__((thiscall)) forward_ogl_tso_phase38_10022c40(void*);

// A physical record window with four published points, not inferred table bounds.
struct CompiledInstanceInterfaceRecords {
    decltype(&get_ogl_resource_auxiliary_vector_1001e4a0) auxiliary_vector;
    decltype(&add_reference_ogl_archive_10023040) retain;
    decltype(&release_ogl_archive_10023050) release;
    decltype(&ogl_compiled_name_10022c50) name;
    decltype(&delete_ogl_resource_instance_10022c60) delete_object;
    decltype(&ogl_resource_instance_identity_10016c30) identity;
    decltype(&ogl_shared_exit_callback_10057a30) callback_1006634c;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066350;
    decltype(&ogl_default_false_10005b00) default_false;
    decltype(&capture_ogl_tso_child_10022c00) capture;
    decltype(&ogl_default_true_10005a30) default_true;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066360;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066364;
    decltype(&set_ogl_tso_child_vector_10022c10) child_vector;
    decltype(&ogl_empty_three_words_10005bd0) three_words;
    decltype(&ogl_empty_two_words_10005c80) two_words;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066374;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066378;
    decltype(&test_ogl_resource_instance_child_10022c20) test_child;
    decltype(&ogl_shared_exit_callback_10057a30) callback_10066380;
    decltype(&forward_ogl_tso_phase34_10022c30) phase34;
    decltype(&forward_ogl_tso_phase38_10022c40) phase38;
    decltype(&ogl_purecall_1005954c) purecall;
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledInstanceInterfaceRecords) == 92), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledInstanceInterfaceRecords, retain) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledInstanceInterfaceRecords, name) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledInstanceInterfaceRecords, phase34) == 80), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledInstanceInterfaceRecords, phase38) == 84), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledInstanceInterfaceRecords, purecall) == 88), "");

#pragma section(".rdata$S", read)
// rend_ogl.dll 10066334..1006638F, all 23 words have HIGHLOW code relocations.
extern "C" __declspec(allocate(".rdata$S"))
const CompiledInstanceInterfaceRecords ogl_compiled_instance_words_10066334 = {
    &get_ogl_resource_auxiliary_vector_1001e4a0,
    &add_reference_ogl_archive_10023040,
    &release_ogl_archive_10023050,
    &ogl_compiled_name_10022c50,
    &delete_ogl_resource_instance_10022c60,
    &ogl_resource_instance_identity_10016c30,
    &ogl_shared_exit_callback_10057a30,
    &ogl_shared_exit_callback_10057a30,
    &ogl_default_false_10005b00,
    &capture_ogl_tso_child_10022c00,
    &ogl_default_true_10005a30,
    &ogl_shared_exit_callback_10057a30,
    &ogl_shared_exit_callback_10057a30,
    &set_ogl_tso_child_vector_10022c10,
    &ogl_empty_three_words_10005bd0,
    &ogl_empty_two_words_10005c80,
    &ogl_shared_exit_callback_10057a30,
    &ogl_shared_exit_callback_10057a30,
    &test_ogl_resource_instance_child_10022c20,
    &ogl_shared_exit_callback_10057a30,
    &forward_ogl_tso_phase34_10022c30,
    &forward_ogl_tso_phase38_10022c40,
    &ogl_purecall_1005954c
};

}
