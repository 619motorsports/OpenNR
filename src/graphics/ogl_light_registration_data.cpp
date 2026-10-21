#include "ogl_light_registration.h"
namespace nr::graphics {
// rend_ogl.dll10079E24..10079E2F and10079E30..10079E3B, two independent loader-zero records.
OglLightDescriptorRegistration ogl_infinite_light_registration_10079e24{};
OglLightDescriptorRegistration ogl_point_light_registration_10079e30{};
// rend_ogl.dll1006ECC8..1006ECDF and1006ECE0..1006ECF4; following alignment is excluded.
const char ogl_infinite_light_descriptor_name_1006ecc8[24]="InfiniteLightDescriptor";
const char ogl_point_light_descriptor_name_1006ece0[21]="PointLightDescriptor";
}
