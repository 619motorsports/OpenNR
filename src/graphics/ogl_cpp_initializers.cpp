#include "ogl_capability_startup.h"
#include "ogl_configuration_construct.h"
#include "ogl_crt_dispatcher.h"
#include "ogl_frame_timing.h"
#include "ogl_image_cache_lifecycle.h"
#include "ogl_light_registration.h"
#include "ogl_material_lifetime.h"
#include "ogl_named_cache_lifecycle.h"
#include "ogl_renderer_factories.h"
#include "ogl_resource_reader_cache.h"

namespace nr::graphics {

// These entries need their native object or descriptor providers before the DLL can link.
void __cdecl initialize_ogl_static_1001d2d0();
void __cdecl initialize_ogl_static_1001d330();
void __cdecl initialize_ogl_static_10023640();
void __cdecl initialize_ogl_static_10026240();
void __cdecl initialize_ogl_static_100262a0();
void __cdecl initialize_ogl_static_10033fd0();
void __cdecl initialize_ogl_static_100340c0();
void __cdecl initialize_ogl_static_100373e0();
void __cdecl initialize_ogl_static_10043190();
void __cdecl initialize_ogl_static_100431d0();
void __cdecl initialize_ogl_static_100452d0();
void __cdecl initialize_ogl_static_1004c3c0();
void __cdecl initialize_ogl_static_1004c450();
void __cdecl initialize_ogl_static_1004c490();
void __cdecl initialize_ogl_static_1004c4d0();
void __cdecl initialize_ogl_static_1004c510();
void __cdecl initialize_ogl_static_1004c550();
void __cdecl initialize_ogl_static_1004c590();

void* __cdecl create_ogl_portal_descriptor_1001a080(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_group_descriptor_100226f0(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_lod_switch_descriptor_10022710(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_state_switch_descriptor_10022730(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_transform_descriptor_10022750(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_animated_transform_descriptor_10022770(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_billboard_descriptor_10022790(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_self_lighting_descriptor_100227b0(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_tso_descriptor_100227d0(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_tsoreference_descriptor_100227f0(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_app_node_descriptor_10022810(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_shape_descriptor_1002da20(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_progressive_mesh_descriptor_1002da40(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_plain_vertex_list_descriptor_1002da60(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_spanning_vertex_list_descriptor_1002da80(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_lod_morph_vertex_list_descriptor_1002daa0(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_region_morph_vertex_list_descriptor_1002dac0(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_state_morph_vertex_list_descriptor_1002dae0(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_tri_strip_descriptor_1002db00(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_tri_fan_descriptor_1002db20(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_tri_list_descriptor_1002db40(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_progressive_modification_descriptor_1002db60(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_geometry_descriptor_1002db80(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_empty_descriptor_1002dba0(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_texture_descriptor_10036c50(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_track_descriptor_10042730(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_segment_descriptor_10042750(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_ogl_track_detail_descriptor_10042770(void*, std::uint32_t, std::uint32_t);

extern volatile float ogl_color_gamma_ratio_10075c10;
extern const volatile float ogl_color_gamma_exponent_100653c0;

namespace {

constexpr std::size_t ratio_group_count = 24;
const volatile float ratio_source[2] = {1.0f, 5280.0f};
const volatile float ratio_denominators[] = {0x1.a3d70ap+1f, 0.75f, 0x1.90a3d8p+2f, 0x1.68db8cp-2f, 175.0f};
volatile float ratios[ratio_group_count][5];

void __cdecl initialize_gamma_ratio_10001800() {
    ogl_color_gamma_ratio_10075c10 = ratio_source[0] / ogl_color_gamma_exponent_100653c0;
}

template<std::size_t Group, std::size_t Term> void __cdecl initialize_ratio() {
    ratios[Group][Term] = ratio_source[Term == 0 ? 1 : 0] / ratio_denominators[Term];
}

template<auto Initializer> void __cdecl call_initializer() {
    Initializer();
}

template<volatile std::uint8_t* Guard, std::uint32_t NativeEntry> void __cdecl initialize_exit_guard() {
    const auto old = *Guard;
    if ((old & 1) == 0) *Guard = static_cast<std::uint8_t>(old | 1);
    register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
}

template<OglLightDescriptorRegistration* Record, const char* Name, OglLightDescriptorFactory Factory>
void __cdecl register_descriptor() {
    Record->name = Name;
    Record->create = Factory;
    auto* const head = static_cast<OglLightDescriptorRegistration* volatile*>(get_ogl_resource_reader_registry_10006090());
    const auto previous = *head;
    *head = Record;
    Record->next = previous;
}

// 10071014 points to the shared one-character default at 10071010.
char unknown_name_10071010[] = "?";
char* volatile unknown_name_source_10071014 = unknown_name_10071010;
void __cdecl initialize_ogl_unknown_vendor_1001b080() { ogl_frame_field<char*>(ogl_configuration_10079ed0, 0x68) = unknown_name_source_10071014; }
void __cdecl initialize_ogl_unknown_renderer_1001b0a0() { ogl_frame_field<char*>(ogl_configuration_10079ed0, 0x58) = unknown_name_source_10071014; }
void __cdecl initialize_ogl_unknown_version_1001b0c0() { ogl_frame_field<char*>(ogl_configuration_10079ed0, 0x5c) = unknown_name_source_10071014; }

volatile std::uint32_t option_copy_1017a968;
volatile std::uint32_t option_source_1017a96c;
void __cdecl initialize_ogl_static_10057e30() { option_copy_1017a968 = option_source_1017a96c; }

volatile std::uint8_t guard_1018edd0;
volatile std::uint8_t guard_1018ee3d;
volatile std::uint8_t guard_1018ef76;
volatile std::uint8_t guard_1018ef9a;
volatile std::uint8_t guard_1018efd7;

OglLightDescriptorRegistration registration_10079eac;
const char name_10070fd4[] = "PortalDescriptor";
OglLightDescriptorRegistration registration_1007a5c8;
const char name_1007174c[] = "GroupDescriptor";
OglLightDescriptorRegistration registration_1007a5e0;
const char name_1007175c[] = "LodSwitchDescriptor";
OglLightDescriptorRegistration registration_1007a5d4;
const char name_10071770[] = "StateSwitchDescriptor";
OglLightDescriptorRegistration registration_1007a530;
const char name_10071788[] = "TransformDescriptor";
OglLightDescriptorRegistration registration_1007a544;
const char name_1007179c[] = "AnimatedTransformDescriptor";
OglLightDescriptorRegistration registration_1007a5bc;
const char name_100717b8[] = "BillboardDescriptor";
OglLightDescriptorRegistration registration_1007a650;
const char name_100717cc[] = "SelfLightingDescriptor";
OglLightDescriptorRegistration registration_1007a5b0;
const char name_100717e4[] = "TSODescriptor";
OglLightDescriptorRegistration registration_1007a550;
const char name_100717f4[] = "TSOReferenceDescriptor";
OglLightDescriptorRegistration registration_1007a640;
const char name_1007180c[] = "AppNodeDescriptor";
OglLightDescriptorRegistration registration_100dc318;
const char name_10071aa4[] = "AppearanceDescriptor";
OglLightDescriptorRegistration registration_100dc36c;
const char name_10071abc[] = "ShapeDescriptor";
OglLightDescriptorRegistration registration_100dc304;
const char name_10071acc[] = "ProgressiveMeshDescriptor";
OglLightDescriptorRegistration registration_1012cfd0;
const char name_10071ae8[] = "PlainVertexListDescriptor";
OglLightDescriptorRegistration registration_100dc324;
const char name_10071b04[] = "SpanningVertexListDescriptor";
OglLightDescriptorRegistration registration_1012cfb8;
const char name_10071b24[] = "LodMorphVertexListDescriptor";
OglLightDescriptorRegistration registration_100dc2f8;
const char name_10071b44[] = "RegionMorphVertexListDescriptor";
OglLightDescriptorRegistration registration_100dc3c8;
const char name_10071b64[] = "StateMorphVertexListDescriptor";
OglLightDescriptorRegistration registration_100dc39c;
const char name_10071b84[] = "TriStripDescriptor";
OglLightDescriptorRegistration registration_100dc3b8;
const char name_10071b98[] = "TriFanDescriptor";
OglLightDescriptorRegistration registration_100dc3a8;
const char name_10071bac[] = "TriListDescriptor";
OglLightDescriptorRegistration registration_1012cfc4;
const char name_10071bc0[] = "ProgressiveModificationDescriptor";
OglLightDescriptorRegistration registration_100dc378;
const char name_10071be4[] = "GeometryDescriptor";
OglLightDescriptorRegistration registration_100dc2ec;
const char name_10071bf8[] = "EmptyDescriptor";
OglLightDescriptorRegistration registration_1016f9e0;
const char name_100720e8[] = "TextureDescriptor";
OglLightDescriptorRegistration registration_1016fa3c;
const char name_1007238c[] = "TrackDescriptor";
OglLightDescriptorRegistration registration_1016fa28;
const char name_1007239c[] = "SegmentDescriptor";
OglLightDescriptorRegistration registration_1016fa4c;
const char name_100723b0[] = "TrackDetailDescriptor";

} // namespace

// The original startup calls these five stores in 24 groups.
#define OGL_RATIO_GROUP(group) \
    initialize_ratio<group, 0>, initialize_ratio<group, 1>, initialize_ratio<group, 2>, \
    initialize_ratio<group, 3>, initialize_ratio<group, 4>

// rend_ogl.dll 1006A000..1006A2F7. Native slot zero is null.
OglExitCallback ogl_cpp_initializers_1006a000[190] = {
    nullptr,
    initialize_gamma_ratio_10001800, // 1: 10001800
    OGL_RATIO_GROUP(0), // 2: 10004110
    OGL_RATIO_GROUP(1), // 7: 10005D60
    initialize_ogl_resource_reader_10005e50, // 12: 10005E50
    initialize_ogl_resource_reader_startup_100060e0, // 13: 100060E0
    OGL_RATIO_GROUP(2), // 14: 100064E0
    OGL_RATIO_GROUP(3), // 19: 10006CB0
    OGL_RATIO_GROUP(4), // 24: 10009BE0
    OGL_RATIO_GROUP(5), // 29: 1000A830
    call_initializer<&initialize_ogl_capabilities_1000a920>, // 34: 1000A920
    OGL_RATIO_GROUP(6), // 35: 1000B390
    OGL_RATIO_GROUP(7), // 40: 1000D280
    OGL_RATIO_GROUP(8), // 45: 1000FA20
    call_initializer<&initialize_ogl_infinite_light_registration_1000fb10>, // 50: 1000FB10
    call_initializer<&initialize_ogl_point_light_registration_1000fb50>, // 51: 1000FB50
    call_initializer<&initialize_ogl_image_cache_10010430>, // 52: 10010430
    initialize_exit_guard<&guard_1018efd7, 0x10011960>, // 53: 10011960
    OGL_RATIO_GROUP(9), // 54: 10011DA0
    OGL_RATIO_GROUP(10), // 59: 10015E30
    OGL_RATIO_GROUP(11), // 64: 100196F0
    register_descriptor<&registration_10079eac, name_10070fd4, create_ogl_portal_descriptor_1001a080>, // 69: 100197E0
    OGL_RATIO_GROUP(12), // 70: 1001A230
    call_initializer<&initialize_ogl_configuration_1001a320>, // 75: 1001A320
    call_initializer<&initialize_ogl_frame_timing_1001a360>, // 76: 1001A360
    initialize_ogl_unknown_vendor_1001b080, // 77: 1001B080
    initialize_ogl_unknown_renderer_1001b0a0, // 78: 1001B0A0
    initialize_ogl_unknown_version_1001b0c0, // 79: 1001B0C0
    OGL_RATIO_GROUP(13), // 80: 1001CF60
    register_descriptor<&registration_1007a5c8, name_1007174c, create_ogl_group_descriptor_100226f0>, // 85: 1001D050
    register_descriptor<&registration_1007a5e0, name_1007175c, create_ogl_lod_switch_descriptor_10022710>, // 86: 1001D090
    register_descriptor<&registration_1007a5d4, name_10071770, create_ogl_state_switch_descriptor_10022730>, // 87: 1001D0D0
    register_descriptor<&registration_1007a530, name_10071788, create_ogl_transform_descriptor_10022750>, // 88: 1001D110
    register_descriptor<&registration_1007a544, name_1007179c, create_ogl_animated_transform_descriptor_10022770>, // 89: 1001D150
    register_descriptor<&registration_1007a5bc, name_100717b8, create_ogl_billboard_descriptor_10022790>, // 90: 1001D190
    register_descriptor<&registration_1007a650, name_100717cc, create_ogl_self_lighting_descriptor_100227b0>, // 91: 1001D1D0
    register_descriptor<&registration_1007a5b0, name_100717e4, create_ogl_tso_descriptor_100227d0>, // 92: 1001D210
    register_descriptor<&registration_1007a550, name_100717f4, create_ogl_tsoreference_descriptor_100227f0>, // 93: 1001D250
    register_descriptor<&registration_1007a640, name_1007180c, create_ogl_app_node_descriptor_10022810>, // 94: 1001D290
    initialize_ogl_static_1001d2d0, // 95: 1001D2D0
    initialize_ogl_static_1001d330, // 96: 1001D330
    initialize_ogl_scene_default_1001d390, // 97: 1001D390
    initialize_exit_guard<&guard_1018ef9a, 0x100226c0>, // 98: 100226C0
    OGL_RATIO_GROUP(14), // 99: 10023550
    initialize_ogl_static_10023640, // 104: 10023640
    OGL_RATIO_GROUP(15), // 105: 10025DD0
    register_descriptor<&registration_100dc318, name_10071aa4, create_ogl_material_reader_1002da00>, // 110: 10025EC0
    register_descriptor<&registration_100dc36c, name_10071abc, create_ogl_shape_descriptor_1002da20>, // 111: 10025F00
    register_descriptor<&registration_100dc304, name_10071acc, create_ogl_progressive_mesh_descriptor_1002da40>, // 112: 10025F40
    register_descriptor<&registration_1012cfd0, name_10071ae8, create_ogl_plain_vertex_list_descriptor_1002da60>, // 113: 10025F80
    register_descriptor<&registration_100dc324, name_10071b04, create_ogl_spanning_vertex_list_descriptor_1002da80>, // 114: 10025FC0
    register_descriptor<&registration_1012cfb8, name_10071b24, create_ogl_lod_morph_vertex_list_descriptor_1002daa0>, // 115: 10026000
    register_descriptor<&registration_100dc2f8, name_10071b44, create_ogl_region_morph_vertex_list_descriptor_1002dac0>, // 116: 10026040
    register_descriptor<&registration_100dc3c8, name_10071b64, create_ogl_state_morph_vertex_list_descriptor_1002dae0>, // 117: 10026080
    register_descriptor<&registration_100dc39c, name_10071b84, create_ogl_tri_strip_descriptor_1002db00>, // 118: 100260C0
    register_descriptor<&registration_100dc3b8, name_10071b98, create_ogl_tri_fan_descriptor_1002db20>, // 119: 10026100
    register_descriptor<&registration_100dc3a8, name_10071bac, create_ogl_tri_list_descriptor_1002db40>, // 120: 10026140
    register_descriptor<&registration_1012cfc4, name_10071bc0, create_ogl_progressive_modification_descriptor_1002db60>, // 121: 10026180
    register_descriptor<&registration_100dc378, name_10071be4, create_ogl_geometry_descriptor_1002db80>, // 122: 100261C0
    register_descriptor<&registration_100dc2ec, name_10071bf8, create_ogl_empty_descriptor_1002dba0>, // 123: 10026200
    initialize_ogl_static_10026240, // 124: 10026240
    initialize_ogl_static_100262a0, // 125: 100262A0
    initialize_exit_guard<&guard_1018ef76, 0x1002d9d0>, // 126: 1002D9D0
    OGL_RATIO_GROUP(16), // 127: 1002E7E0
    initialize_ogl_named_cache_lifecycle_1002e8d0, // 132: 1002E8D0
    initialize_exit_guard<&guard_1018efd7, 0x10031220>, // 133: 10031220
    OGL_RATIO_GROUP(17), // 134: 100317C0
    OGL_RATIO_GROUP(18), // 139: 10032290
    OGL_RATIO_GROUP(19), // 144: 10033EA0
    register_descriptor<&registration_1016f9e0, name_100720e8, create_ogl_texture_descriptor_10036c50>, // 149: 10033F90
    initialize_ogl_static_10033fd0, // 150: 10033FD0
    initialize_ogl_static_100340c0, // 151: 100340C0
    initialize_exit_guard<&guard_1018ee3d, 0x10036c20>, // 152: 10036C20
    OGL_RATIO_GROUP(20), // 153: 10037230
    register_descriptor<&registration_1016fa3c, name_1007238c, create_ogl_track_descriptor_10042730>, // 158: 10037320
    register_descriptor<&registration_1016fa28, name_1007239c, create_ogl_segment_descriptor_10042750>, // 159: 10037360
    register_descriptor<&registration_1016fa4c, name_100723b0, create_ogl_track_detail_descriptor_10042770>, // 160: 100373A0
    initialize_ogl_static_100373e0, // 161: 100373E0
    initialize_exit_guard<&guard_1018edd0, 0x10042700>, // 162: 10042700
    OGL_RATIO_GROUP(21), // 163: 100430A0
    initialize_ogl_static_10043190, // 168: 10043190
    initialize_ogl_static_100431d0, // 169: 100431D0
    initialize_ogl_static_100452d0, // 170: 100452D0
    OGL_RATIO_GROUP(22), // 171: 1004B3B0
    OGL_RATIO_GROUP(23), // 176: 1004C2D0
    initialize_ogl_static_1004c3c0, // 181: 1004C3C0
    initialize_ogl_static_1004c450, // 182: 1004C450
    initialize_ogl_static_1004c490, // 183: 1004C490
    initialize_ogl_static_1004c4d0, // 184: 1004C4D0
    initialize_ogl_static_1004c510, // 185: 1004C510
    initialize_ogl_static_1004c550, // 186: 1004C550
    initialize_ogl_static_1004c590, // 187: 1004C590
    initialize_exit_guard<&guard_1018ef9a, 0x10055220>, // 188: 10055220
    initialize_ogl_static_10057e30, // 189: 10057E30
};
#undef OGL_RATIO_GROUP

} // namespace nr::graphics
