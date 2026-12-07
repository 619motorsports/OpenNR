#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::current_view_rate {

#pragma pack(push, 1)
struct Row {
    std::uint32_t timestamp_low;
    std::uint32_t timestamp_high;
    std::uint32_t tick;
    std::uint32_t callback_word;
    std::uint8_t comparison[0x17];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((offsetof(Row, timestamp_high) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(Row, tick) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(Row, comparison) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(Row) == 0x27 && alignof(Row) == 1), "");

// Camera rows are distinct from the timestamp/rate history rows above.
struct CameraSample {
    float scalar;
    float vectors[2][3];
};

struct CameraRow {
    CameraSample sample;
    std::uint32_t trailing_word;
};
NR_ASSERT_LAYOUT_32((sizeof(CameraSample) == 0x1c), "");
NR_ASSERT_LAYOUT_32((sizeof(CameraRow) == 0x20), "");

// Full stride of the separately dispatched transform/view samples.
struct alignas(4) SnapshotRow {
    std::uint8_t bytes[0xfc];
};
NR_ASSERT_LAYOUT_32((sizeof(SnapshotRow) == 0xfc), "");

using ModelViewBaseSlot = void (__cdecl*)();

} // namespace nr2003::current_view_rate

namespace nr2003::core {

extern volatile current_view_rate::Row current_view_rows_00ebbd28[2];
extern volatile std::uint32_t current_view_selector_00ebbd78;
extern volatile std::uint32_t current_view_epoch_00ebbd04;
extern volatile float current_view_rate_primary_00ebbd7c;
extern volatile float current_view_rate_secondary_00ebbd80;
extern volatile std::uint8_t current_view_rate_valid_00ebbd84;

std::int8_t __cdecl classify_playback_scalar_0059a900(float);

volatile current_view_rate::Row* __cdecl selected_current_view_row_005b9e70();
volatile current_view_rate::Row* __cdecl other_current_view_row_005b9e90();
std::uint32_t __cdecl rotate_current_view_005b9eb0();
void __cdecl refresh_current_view_rate_005b9ed0();

// Receiver prefix shared by multiple view snapshot owners. The first word
// belongs to the caller; the epoch methods touch only the following slots.
struct CurrentViewEpoch {
    std::uint32_t opaque_00;
    volatile std::uint32_t generation[2];

    void __thiscall stamp_005ba070();
    bool __thiscall matches_005ba080() const;
    void __thiscall clear_005ba0c0();
};
NR_ASSERT_LAYOUT_32((offsetof(CurrentViewEpoch, generation) == 4), "");

// Receiver prefixes, not the full row owner. Interpolation receives the +4
// subobject; the two virtual accessors receive the outer owner.
struct CurrentViewSnapshotInterpolation {
    CurrentViewEpoch epoch;

    void __thiscall interpolate_005ba170(float);
};

struct CurrentViewSnapshotOwner {
    std::uint32_t dispatch;
    CurrentViewSnapshotInterpolation interpolation;

    current_view_rate::SnapshotRow* __thiscall presented_row_005ba0f0();
    current_view_rate::SnapshotRow* __thiscall selected_row_005ba110();
    current_view_rate::SnapshotRow* __thiscall presented_row_direct_005ba130();
    current_view_rate::SnapshotRow* __thiscall selected_row_direct_005ba150();
};
NR_ASSERT_LAYOUT_32((offsetof(CurrentViewSnapshotOwner, interpolation) == 4), "");

// Base tables shared by the packed session-model bank and the larger
// scene-view constructors. The final tables depend on the receiving layout.
extern const current_view_rate::ModelViewBaseSlot model_view_base_secondary_006f68fc[1];
extern const current_view_rate::ModelViewBaseSlot model_view_base_primary_006f6900[5];
void __cdecl cpp_initializer_00584cc0();

// The refcount entries take an already adjusted receiver in ECX.
void __fastcall increment_current_view_refcount_005869b0(void*);
std::uint8_t __fastcall decrement_current_view_refcount_005869c0(void*);
std::uint8_t __fastcall current_view_always_accept_0059b2f0(void*, void*, std::uint32_t);

// Prefix of the camera singleton through its interpolated sample.
struct CurrentViewCamera {
    CurrentViewEpoch epoch;
    std::int32_t kind;
    std::uint32_t transition_word;
    std::uint32_t kind_index;
    std::uint32_t kind_value;
    current_view_rate::CameraRow rows[2];
    current_view_rate::CameraSample presented;

    current_view_rate::CameraRow* __thiscall selected_row_0056b720();
    current_view_rate::CameraSample* __thiscall presented_row_0056b730();
    void __thiscall interpolate_0056b750(float);
};
NR_ASSERT_LAYOUT_32((offsetof(CurrentViewCamera, rows) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(CurrentViewCamera, presented) == 0x5c), "");

bool __cdecl camera_kind_allows_flag_02_0056bb00(std::int32_t);
bool __cdecl camera_kind_clears_flag_20_0056bb30(std::int32_t);

} // namespace nr2003::core

namespace nr2003::server {

extern volatile current_view_rate::Row current_view_rows_00ebad98[2];
extern volatile std::uint32_t current_view_selector_00ebade8;
extern volatile std::uint32_t current_view_epoch_00ebad74;
extern volatile float current_view_rate_primary_00ebadec;
extern volatile float current_view_rate_secondary_00ebadf0;
extern volatile std::uint8_t current_view_rate_valid_00ebadf4;

std::int8_t __cdecl classify_playback_scalar_0059a410(float);

volatile current_view_rate::Row* __cdecl selected_current_view_row_005b9980();
volatile current_view_rate::Row* __cdecl other_current_view_row_005b99a0();
std::uint32_t __cdecl rotate_current_view_005b99c0();
void __cdecl refresh_current_view_rate_005b99e0();

struct CurrentViewEpoch {
    std::uint32_t opaque_00;
    volatile std::uint32_t generation[2];

    void __thiscall stamp_005b9b80();
    bool __thiscall matches_005b9b90() const;
    void __thiscall clear_005b9bd0();
};
NR_ASSERT_LAYOUT_32((offsetof(CurrentViewEpoch, generation) == 4), "");

struct CurrentViewSnapshotInterpolation {
    CurrentViewEpoch epoch;

    void __thiscall interpolate_005b9c80(float);
};

struct CurrentViewSnapshotOwner {
    std::uint32_t dispatch;
    CurrentViewSnapshotInterpolation interpolation;

    current_view_rate::SnapshotRow* __thiscall presented_row_005b9c00();
    current_view_rate::SnapshotRow* __thiscall selected_row_005b9c20();
    current_view_rate::SnapshotRow* __thiscall presented_row_direct_005b9c40();
    current_view_rate::SnapshotRow* __thiscall selected_row_direct_005b9c60();
};
NR_ASSERT_LAYOUT_32((offsetof(CurrentViewSnapshotOwner, interpolation) == 4), "");

extern const current_view_rate::ModelViewBaseSlot model_view_base_secondary_006f58fc[1];
extern const current_view_rate::ModelViewBaseSlot model_view_base_primary_006f5900[5];
void __cdecl cpp_initializer_005847d0();

void __fastcall increment_current_view_refcount_005864c0(void*);
std::uint8_t __fastcall decrement_current_view_refcount_005864d0(void*);
std::uint8_t __fastcall current_view_always_accept_0059ae00(void*, void*, std::uint32_t);

struct CurrentViewCamera {
    CurrentViewEpoch epoch;
    std::int32_t kind;
    std::uint32_t transition_word;
    std::uint32_t kind_index;
    std::uint32_t kind_value;
    current_view_rate::CameraRow rows[2];
    current_view_rate::CameraSample presented;

    current_view_rate::CameraRow* __thiscall selected_row_0056b230();
    current_view_rate::CameraSample* __thiscall presented_row_0056b240();
    void __thiscall interpolate_0056b260(float);
};
NR_ASSERT_LAYOUT_32((offsetof(CurrentViewCamera, rows) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(CurrentViewCamera, presented) == 0x5c), "");

bool __cdecl camera_kind_allows_flag_02_0056b610(std::int32_t);
bool __cdecl camera_kind_clears_flag_20_0056b640(std::int32_t);

} // namespace nr2003::server
