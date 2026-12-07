#pragma once
#include "../platform/msvc_alias.h"

#include <cstdint>
#include <cstddef>

namespace nr::physics {

extern std::uint8_t track_refresh_flag_00bcf730;
extern float track_length_value_00bad918;
std::uint8_t __cdecl track_refresh_enabled_0050f7e0();
float __cdecl track_length_00516e1a();
// The public receiver home is also a coordinate output. Compile the body with its strict80 ABI rule.
void __cdecl calculate_track_frame_005f5960(void* frame, float distance, float offset, float height);
std::uint32_t __cdecl calculate_track_coordinates_005150fa(
    float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*,
    float, float, std::uint32_t);
void check_track_frame_data();

namespace track_camera {
using CameraWord = std::uint32_t;
struct CameraTriple { CameraWord x, y, z; };
struct CameraPose { float xyz[3]; float yaw, pitch; CameraWord mode; CameraTriple lens; };
NR_ASSERT_LAYOUT_32((sizeof(CameraPose) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(CameraPose, yaw) == 0xc && offsetof(CameraPose, pitch) == 0x10), "");

#pragma pack(push, 1)
struct CameraMarker {
    CameraWord distance, parameter_04, parameter_08, offset, reserved;
    CameraWord parameter_14, parameter_18, parameter_1c;
    CameraTriple position, lens;
    std::uint8_t terminator;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(CameraMarker) == 0x39 && offsetof(CameraMarker, terminator) == 0x38), "");
struct CameraMarkerBank {
    std::int32_t count;
    CameraMarker markers[64];
};
NR_ASSERT_LAYOUT_32((sizeof(CameraMarkerBank) == 0xe44), "");

inline constexpr CameraTriple default_camera_lens{0x3fae3da8, 0, 0xbe000000};
using CameraSample = void (*)(float*, float distance, float offset);
void clamp_cockpit_angle(volatile float& angle, const volatile float& upper, const volatile float& lower);
void initialize_lens(volatile CameraTriple& lens);
void set_sample_pose(CameraPose& pose, float distance, CameraSample sample);
void initialize_markers(CameraMarkerBank (&banks)[3], const volatile float& length,
                        const volatile CameraTriple& base);
}

std::uint32_t truncate_track_load_scalar(const volatile float& value);

using TrackPathLength = float (__cdecl*)();
using TrackPathFloor = double (__cdecl*)(double);
std::uint32_t track_path_row_count(TrackPathLength, TrackPathFloor, const volatile float&);
bool normalize_track_path_sum(volatile float&, const volatile float&, const volatile std::uint8_t&);
void scale_track_path_reference(volatile float&, const volatile float&, const volatile float&);

using TrackPathFormatter = std::int32_t (__cdecl*)(char*, const char*, ...);
void format_track_path_values(TrackPathFormatter, char*, const char*, const char*,
                              const char* const volatile*, const volatile std::int32_t&,
                              const volatile float&, const volatile float&);

#if defined(NR2003_EXTENDED_X87) && ((defined(__clang__) && defined(__i386__)) || !defined(_WIN32))
namespace x87_abi {
// The compiler rule binds ST0 input and the native EAX/EDX result.
struct FtolRegisters { std::uint32_t low, scratch, high; };
#ifdef _WIN32
extern "C" FtolRegisters __attribute__((regcall)) legacy_ftol_006c5018(long double);
#else
extern "C" FtolRegisters legacy_ftol_006c5018(long double);
#endif
}
#endif

}

namespace nr2003::server {
std::uint32_t truncate_track_load_scalar(const volatile float& value);
std::uint32_t track_path_row_count(nr::physics::TrackPathLength, nr::physics::TrackPathFloor, const volatile float&);
bool normalize_track_path_sum(volatile float&, const volatile float&, const volatile std::uint8_t&);
void scale_track_path_reference(volatile float&, const volatile float&, const volatile float&);
void format_track_path_values(nr::physics::TrackPathFormatter, char*, const char*, const char*,
                              const char* const volatile*, const volatile std::int32_t&,
                              const volatile float&, const volatile float&);
}
