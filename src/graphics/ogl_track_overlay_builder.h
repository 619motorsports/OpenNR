#pragma once
#include "../platform/msvc_alias.h"

#include <cstdint>

namespace nr::graphics {

struct OglTrackOverlayBuilder { alignas(4) std::uint8_t bytes[0xac]; };
NR_ASSERT_LAYOUT_32((sizeof(OglTrackOverlayBuilder) == 0xac), "");

OglTrackOverlayBuilder* __fastcall construct_ogl_track_overlay_1003f0c0(
    OglTrackOverlayBuilder*, void*, void* context, void* archive,
    void* const* first, int first_count, void* const* second, int second_count);
void __fastcall destroy_ogl_track_overlay_1003f370(OglTrackOverlayBuilder*);
std::uint32_t __fastcall build_ogl_track_overlay_1003fab0(OglTrackOverlayBuilder*);

std::uint32_t __fastcall count_ogl_track_overlay_100418b0(const OglTrackOverlayBuilder*);
void** __fastcall begin_ogl_track_overlay_100418c0(OglTrackOverlayBuilder*, void*, void**);
void** __fastcall end_ogl_track_overlay_100418d0(OglTrackOverlayBuilder*, void*, void**);
std::uint32_t __fastcall count_ogl_track_overlay_100418e0(const OglTrackOverlayBuilder*);
void** __fastcall begin_ogl_track_overlay_100418f0(OglTrackOverlayBuilder*, void*, void**);
void** __fastcall end_ogl_track_overlay_10041900(OglTrackOverlayBuilder*, void*, void**);
std::uint32_t __fastcall count_ogl_track_overlay_10041910(const OglTrackOverlayBuilder*);
void** __fastcall begin_ogl_track_overlay_10041920(OglTrackOverlayBuilder*, void*, void**);
void** __fastcall end_ogl_track_overlay_10041930(OglTrackOverlayBuilder*, void*, void**);
std::uint32_t __fastcall count_ogl_track_overlay_10041940(const OglTrackOverlayBuilder*);
void** __fastcall begin_ogl_track_overlay_10041950(OglTrackOverlayBuilder*, void*, void**);
void** __fastcall end_ogl_track_overlay_10041960(OglTrackOverlayBuilder*, void*, void**);
std::uint32_t __fastcall count_ogl_track_overlay_10041970(const OglTrackOverlayBuilder*);
void** __fastcall begin_ogl_track_overlay_10041980(OglTrackOverlayBuilder*, void*, void**);
void** __fastcall end_ogl_track_overlay_10041990(OglTrackOverlayBuilder*, void*, void**);

// Base curve providers shared with the first track builder's derived curves.
extern void* const ogl_track_curve_base_table_10066f68[13];
int __fastcall sample_ogl_track_tangents_10043480(void*, void*, int, float, float, float*, float*);
int __fastcall sample_ogl_track_first_normal_run_10043600(void*, void*, int, float, void*);
int __fastcall sample_ogl_track_second_normal_run_10043650(void*, void*, int, float, void*);
int __fastcall sample_ogl_track_first_normals_100436a0(void*, void*, int, float, float, void*);
int __fastcall sample_ogl_track_second_normals_100436f0(void*, void*, int, float, float, void*);
void __fastcall copy_ogl_track_first_normal_endpoints_10043540(void*, void*, void*, int);
void __fastcall copy_ogl_track_second_normal_endpoints_10043570(void*, void*, void*, int);
void* __fastcall construct_ogl_track_curve_base_10039510(void*, void*, std::uint8_t kind,
    double first_station, double last_station, void* archive, void* first_control, void* last_control,
    void* first_section, void* last_section, double first_height, double last_height,
    std::uint8_t project, void* mix);
void __fastcall place_ogl_track_curve_1003afd0(void*, void*, const void* archive,
    double first_station, double first_height, double first_slope, double last_station,
    double last_height, double last_slope, std::uint8_t straight);
void __fastcall reduce_ogl_track_control_1003b700(void*, void*, double first_phase, double last_phase,
    float* start, float* delta, const void* row);

} // namespace nr::graphics
