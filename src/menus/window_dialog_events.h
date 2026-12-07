#pragma once
#include "../platform/msvc_alias.h"

#include "window_dialogs.h"

namespace nr2003::menus {
struct WindowDialogBinding {
    const char* name;
    std::uint32_t event, mode;
    void* function;
    void* member;
    std::uint32_t user;
};
NR_ASSERT_LAYOUT_32((sizeof(WindowDialogBinding) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(WindowDialogBinding, member) == 16), "");

void __fastcall copy_file_dialog_selection_006030c0(void*, void*, std::int32_t);
void __fastcall enable_file_dialog_action_00603160(void*, void*, void*, std::uint32_t);
void __fastcall disable_file_dialog_action_006031c0(void*, void*, void*, std::uint32_t);
const char* __fastcall layout_resource_name_00609e90(void*, void*);
void* __fastcall file_list_text_00607030(void*, void*, std::int32_t);
void* __fastcall file_list_child_text_00606800(void*, void*, std::int32_t);
void* __fastcall layout_row_text_00605940(void*, void*, std::int32_t);
void __fastcall enable_dialog_action_0060b400(void*, void*);
void __fastcall disable_dialog_action_0060b320(void*, void*);
void __fastcall apply_dialog_button_state_0060b8f0(void*, void*, std::uint32_t);

void __fastcall set_layout_child_state_0060b1d0(void*, void*, std::uint32_t);
extern const char dialog_binding_name_00755e80[9];
extern const char dialog_binding_name_00755e8c[13];
extern const char dialog_binding_name_00755e9c[12];
extern const char dialog_binding_name_00755ea8[13];
extern const char dialog_binding_name_00755eb8[13];
extern const char dialog_binding_name_00755fc0[9];
extern const char dialog_binding_name_00755fcc[13];
extern const char dialog_binding_name_00756098[9];
extern const char dialog_binding_name_007560a4[13];
extern const char dialog_binding_name_00756178[10];
extern const char dialog_binding_name_00756184[13];
extern const char dialog_binding_name_00756194[9];
extern const char dialog_binding_name_0075623c[10];
extern const char dialog_binding_name_00756248[13];
extern const char dialog_binding_name_00756258[9];
extern const char dialog_binding_name_007562fc[13];
extern WindowDialogBinding file_dialog_bindings_00755ec8[6];
extern WindowDialogBinding error_dialog_bindings_00755fe0[3];
extern WindowDialogBinding ok_cancel_dialog_bindings_007560b8[3];
extern WindowDialogBinding yes_no_cancel_dialog_bindings_007561a0[4];
extern WindowDialogBinding yes_no_delete_dialog_bindings_00756268[4];
extern WindowDialogBinding cancel_dialog_bindings_0075630c[2];
}
