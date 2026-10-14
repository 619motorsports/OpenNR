#include "sound_curves.h"
#include "resource_objects.h"

namespace nr2003::menus {

const void* const sound_decoder_type_4_table_006f3838[] = {
    reinterpret_cast<const void*>(initialize_neutral_curve_004ea6b0),
    reinterpret_cast<const void*>(evaluate_neutral_curve_004ea6c0),
    reinterpret_cast<const void*>(read_neutral_curve_004ea6d0),
    reinterpret_cast<const void*>(write_neutral_curve_004ea6e0),
    reinterpret_cast<const void*>(copy_parameters_neutral_curve_004ea6f0),
    reinterpret_cast<const void*>(set_parameters_neutral_curve_004ea700),
    reinterpret_cast<const void*>(bounds_neutral_curve_004ea710),
    reinterpret_cast<const void*>(scale_neutral_curve_004ea730),
    reinterpret_cast<const void*>(flag_neutral_curve_004ea740),
    reinterpret_cast<const void*>(set_flag_neutral_curve_004ea750),
    reinterpret_cast<const void*>(extra_neutral_curve_004ea760)
};

const void* const sound_decoder_type_0_table_006f3864[] = {
    reinterpret_cast<const void*>(initialize_linear_curve_004e9c20),
    reinterpret_cast<const void*>(evaluate_linear_curve_004e9bd0),
    reinterpret_cast<const void*>(read_linear_curve_004e9c50),
    reinterpret_cast<const void*>(write_linear_curve_004e9c70),
    reinterpret_cast<const void*>(copy_parameters_linear_curve_004ea630),
    reinterpret_cast<const void*>(set_parameters_linear_curve_004ea650),
    reinterpret_cast<const void*>(bounds_linear_curve_004ea670),
    reinterpret_cast<const void*>(scale_linear_curve_004ea6a0)
};

const void* const sound_decoder_type_1_table_006f3884[] = {
    reinterpret_cast<const void*>(initialize_exponential_curve_004e98f0),
    reinterpret_cast<const void*>(evaluate_exponential_curve_004e9570),
    reinterpret_cast<const void*>(read_exponential_curve_004e9b60),
    reinterpret_cast<const void*>(write_exponential_curve_004e9bb0),
    reinterpret_cast<const void*>(copy_parameters_exponential_curve_004ea580),
    reinterpret_cast<const void*>(set_parameters_exponential_curve_004ea5a0),
    reinterpret_cast<const void*>(bounds_exponential_curve_004ea5c0),
    reinterpret_cast<const void*>(scale_exponential_curve_004ea5f0),
    reinterpret_cast<const void*>(flag_exponential_curve_004ea600),
    reinterpret_cast<const void*>(set_flag_exponential_curve_004ea610),
    reinterpret_cast<const void*>(extra_exponential_curve_004ea620)
};

const void* const sound_decoder_type_2_table_006f38b0[] = {
    reinterpret_cast<const void*>(initialize_bezier_curve_004e93c0),
    reinterpret_cast<const void*>(evaluate_bezier_curve_004e9250),
    reinterpret_cast<const void*>(read_bezier_curve_004e9480),
    reinterpret_cast<const void*>(write_bezier_curve_004e94e0),
    reinterpret_cast<const void*>(copy_parameters_bezier_curve_004ea4b0),
    reinterpret_cast<const void*>(set_parameters_bezier_curve_004ea4d0),
    reinterpret_cast<const void*>(bounds_bezier_curve_004ea520),
    reinterpret_cast<const void*>(scale_bezier_curve_004ea540),
    reinterpret_cast<const void*>(flag_bezier_curve_004ea550),
    reinterpret_cast<const void*>(set_flag_bezier_curve_004ea560),
    reinterpret_cast<const void*>(extra_bezier_curve_004ea570)
};

const void* const sound_decoder_base_table_006f38dc[] = {
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0)
};

}
