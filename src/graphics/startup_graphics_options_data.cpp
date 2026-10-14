#include "startup_graphics_options.h"

namespace nr2003::graphics {

char renderer_filename_0072c6f8[256] = "rend_ogl.dll";
std::uint8_t sequences_enabled_0072d590 = 1;
std::uint8_t menu_animations_enabled_0072d591 = 1;
char renderer_description_0072c888[27] = "Last renderer DLL selected";
char renderer_key_0072c8a4[16] = "lastRendererDLL";
char renderer_section_0072c8b4[9] = "Graphics";
char sequences_description_0072d700[29] = "Intro/exit sequences enabled";
char sequences_key_0072d720[10] = "sequences";
char sequences_section_0072d72c[17] = "Gameplay Options";
char menu_animations_description_0072d740[38] = "enable the background menu animations";
char menu_animations_key_0072d768[25] = "menuBackgroundAnimations";
char menu_animations_section_0072d784[17] = "Gameplay Options";
char bool_format_0071e860[3] = "%d";

core::SeasonNameProfile renderer_profile_00894ef0{};
ProfileSingleValueBool sequences_profile_00895a60{};
ProfileSingleValueBool menu_animations_profile_00895b90{};

}
