/* Auto-generated portable ELF (x86_64/aarch64) + Mach-O (arm64) link-alias trampolines for server. */
/* 241 function branch trampolines. */

#if defined(__APPLE__)
.text
/* fileCreate(PapyFile**, char const*) -> nr::physics::rts_archive_create_report_10005c60(void**, char const*) */
.globl __Z10fileCreatePP8PapyFilePKc
.p2align 2
__Z10fileCreatePP8PapyFilePKc:
    b __ZN2nr7physics34rts_archive_create_report_10005c60EPPvPKc
/* fileDelete(char const*) -> nr::physics::rts_file_delete_10005d60(unsigned int) */
.globl __Z10fileDeletePKc
.p2align 2
__Z10fileDeletePKc:
    b __ZN2nr7physics24rts_file_delete_10005d60Ej
/* memFreeTemp(void*) -> nr::physics::rts_memory_free_temp_1000c640(void*) */
.globl __Z11memFreeTempPv
.p2align 2
__Z11memFreeTempPv:
    b __ZN2nr7physics29rts_memory_free_temp_1000c640EPv
/* fileFindNext(char*) -> nr::physics::rts_file_find_next_10005ff0(unsigned int) */
.globl __Z12fileFindNextPc
.p2align 2
__Z12fileFindNextPc:
    b __ZN2nr7physics27rts_file_find_next_10005ff0Ej
/* fileOpenRead(PapyFile**, char const*) -> nr::physics::rts_file_open_raw_100064c0(void**, char const*) */
.globl __Z12fileOpenReadPP8PapyFilePKc
.p2align 2
__Z12fileOpenReadPP8PapyFilePKc:
    b __ZN2nr7physics26rts_file_open_raw_100064c0EPPvPKc
/* piffEndChunk(PapyFile*, piffChunk*) -> nr::physics::rts_piff_end_1000d3f0(void*, void const*) */
.globl __Z12piffEndChunkP8PapyFileP9piffChunk
.p2align 2
__Z12piffEndChunkP8PapyFileP9piffChunk:
    b __ZN2nr7physics21rts_piff_end_1000d3f0EPvPKv
/* warn_General(int, char const*, char const*, unsigned long) -> rts_warn_general_10014bd0(int, char const*, char const*, unsigned long) */
.globl __Z12warn_GeneraliPKcS0_m
.p2align 2
__Z12warn_GeneraliPKcS0_m:
    b __Z25rts_warn_general_10014bd0iPKcS0_m
/* _memAllocTemp(void**, unsigned long) -> nr::physics::rts_memory_allocate_temp_1000c6b0(void**, unsigned int) */
.globl __Z13_memAllocTempPPvm
.p2align 2
__Z13_memAllocTempPPvm:
    b __ZN2nr7physics33rts_memory_allocate_temp_1000c6b0EPPvj
/* fileFindFirst(char*, char const*) -> nr::physics::rts_file_find_first_10005ef0(unsigned int, unsigned int) */
.globl __Z13fileFindFirstPcPKc
.p2align 2
__Z13fileFindFirstPcPKc:
    b __ZN2nr7physics28rts_file_find_first_10005ef0Ejj
/* libfileExists(char const*) -> nr::physics::rts_archive_exists_10008350(char const*) */
.globl __Z13libfileExistsPKc
.p2align 2
__Z13libfileExistsPKc:
    b __ZN2nr7physics27rts_archive_exists_10008350EPKc
/* fileReadAtMost(PapyFile*, unsigned long*, void*, unsigned long) -> nr::physics::rts_archive_read_at_most_10006600(void*, unsigned int*, void*, unsigned int) */
.globl __Z14fileReadAtMostP8PapyFilePmPvm
.p2align 2
__Z14fileReadAtMostP8PapyFilePmPvm:
    b __ZN2nr7physics33rts_archive_read_at_most_10006600EPvPjS1_j
/* fileWriteInt32(PapyFile*, long) -> nr::physics::rts_file_write_int32_10006c70(void*, int) */
.globl __Z14fileWriteInt32P8PapyFilel
.p2align 2
__Z14fileWriteInt32P8PapyFilel:
    b __ZN2nr7physics29rts_file_write_int32_10006c70EPvi
/* piffStartChunk(PapyFile*, piffChunk*, unsigned long, unsigned long) -> nr::physics::rts_piff_start_1000d3c0(void*, void*, unsigned int, unsigned int) */
.globl __Z14piffStartChunkP8PapyFileP9piffChunkmm
.p2align 2
__Z14piffStartChunkP8PapyFileP9piffChunkmm:
    b __ZN2nr7physics23rts_piff_start_1000d3c0EPvS1_jj
/* piffWriteChunk(PapyFile*, unsigned long, unsigned long, long, void*) -> nr::physics::rts_piff_write_1000d460(void*, unsigned int, unsigned int, int, void const*) */
.globl __Z14piffWriteChunkP8PapyFilemmlPv
.p2align 2
__Z14piffWriteChunkP8PapyFilemmlPv:
    b __ZN2nr7physics23rts_piff_write_1000d460EPvjjiPKv
/* fileFlushCaches() -> nr::physics::rts_archive_flush_10006b00() */
.globl __Z15fileFlushCachesv
.p2align 2
__Z15fileFlushCachesv:
    b __ZN2nr7physics26rts_archive_flush_10006b00Ev
/* piffWriteChunkHeader(PapyFile*, unsigned long, unsigned long, long) -> nr::physics::rts_piff_header_1000d370(void*, unsigned int, unsigned int, int) */
.globl __Z20piffWriteChunkHeaderP8PapyFilemml
.p2align 2
__Z20piffWriteChunkHeaderP8PapyFilemml:
    b __ZN2nr7physics24rts_piff_header_1000d370EPvjji
/* fileMkDir(char const*) -> nr::physics::rts_file_mkdir_100061b0(unsigned int) */
.globl __Z9fileMkDirPKc
.p2align 2
__Z9fileMkDirPKc:
    b __ZN2nr7physics23rts_file_mkdir_100061b0Ej
/* nr::physics::PitLaneMap::entry_00536280(int) -> nr::physics::pit_lane_entry_00536280(void*, int) */
.globl __ZN2nr7physics10PitLaneMap14entry_00536280Ei
.p2align 2
__ZN2nr7physics10PitLaneMap14entry_00536280Ei:
    b __ZN2nr7physics23pit_lane_entry_00536280EPvi
/* nr::physics::boundary_words(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj
.p2align 2
__ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj:
    b __ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
/* nr::physics::track_frame_abi::calculate_track_coordinates_words_005150fa(float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_coordinates_005150fa(float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float, float, unsigned int) */
.globl __ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj
.p2align 2
__ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj:
    b __ZN2nr7physics36calculate_track_coordinates_005150faEPfS1_S1_S1_S1_S1_S1_S1_S1_S1_S1_ffj
/* nr::physics::build_polynomial(void const*, void*) -> nr::physics::build_track_field_005113ba(void const*, void*, float) */
.globl __ZN2nr7physics16build_polynomialEPKvPv
.p2align 2
__ZN2nr7physics16build_polynomialEPKvPv:
    b __ZN2nr7physics26build_track_field_005113baEPKvPvf
/* nr::physics::model_time_00509a20() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl __ZN2nr7physics19model_time_00509a20Ev
.p2align 2
__ZN2nr7physics19model_time_00509a20Ev:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
/* nr::physics::pit_lane_count_00536160(nr::physics::PitLaneMap*) -> nr::physics::PitLaneMap::count_00536160() */
.globl __ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
.p2align 2
__ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE:
    b __ZN2nr7physics10PitLaneMap14count_00536160Ev
/* nr::physics::track_segments_intersect_words_005124ea(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_segments_intersect_005124ea(float, float, float, float, float, float, float, float) */
.globl __ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
.p2align 2
__ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj:
    b __ZN2nr7physics33track_segments_intersect_005124eaEffffffff
/* nr2003::core::search_abi::wrap_position(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core10search_abi13wrap_positionEj
.p2align 2
__ZN6nr20034core10search_abi13wrap_positionEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::search_abi::adjust_surface(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr2003::server::adjust_track_surface_005139ba(void*, unsigned int, float, float, float, float*, float*) */
.globl __ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
.p2align 2
__ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_:
    b __ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_
/* nr2003::core::search_abi::boundary_nonnegative(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.p2align 2
__ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    b __ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
/* nr2003::core::stop_pair_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl __ZN6nr20034core14stop_pair_wrapEjj
.p2align 2
__ZN6nr20034core14stop_pair_wrapEjj:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* nr2003::core::pit_stall_random(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl __ZN6nr20034core16pit_stall_randomEj
.p2align 2
__ZN6nr20034core16pit_stall_randomEj:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
/* nr2003::core::stall_signed_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl __ZN6nr20034core17stall_signed_wrapEjj
.p2align 2
__ZN6nr20034core17stall_signed_wrapEjj:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* nr2003::core::track_convert_abi::wrap_position(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core17track_convert_abi13wrap_positionEj
.p2align 2
__ZN6nr20034core17track_convert_abi13wrap_positionEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::track_convert_abi::adjust(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr2003::server::adjust_track_surface_005139ba(void*, unsigned int, float, float, float, float*, float*) */
.globl __ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
.p2align 2
__ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_:
    b __ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_
/* nr2003::core::track_convert_abi::boundary(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
.p2align 2
__ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj:
    b __ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
/* nr2003::core::SeriesProfileValue::destroy_005cfcd2() -> destroy_single_stream_100134d0 */
.globl __ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev
.p2align 2
__ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev:
    b _destroy_single_stream_100134d0
/* nr2003::core::SeriesProfileValue::initialize_005cfcc6(int, char const*, char const*, char const*, int, int) -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl __ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii
.p2align 2
__ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii:
    b __ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
/* nr2003::core::SeriesProfileValue::uninitialize_005cfcc0() -> ProfileValue::Uninitialize() */
.globl __ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev
.p2align 2
__ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev:
    b __ZN12ProfileValue12UninitializeEv
/* nr2003::core::pacing_signed_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl __ZN6nr20034core18pacing_signed_wrapEjj
.p2align 2
__ZN6nr20034core18pacing_signed_wrapEjj:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* nr2003::core::stall_forward_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl __ZN6nr20034core18stall_forward_wrapEjj
.p2align 2
__ZN6nr20034core18stall_forward_wrapEjj:
    b __ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
/* nr2003::core::stall_lane_segment(nr::physics::PitLaneMap*, int) -> nr::physics::PitLaneMap::segment_00536260(int) */
.globl __ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi
.p2align 2
__ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi:
    b __ZN2nr7physics10PitLaneMap16segment_00536260Ei
/* nr2003::core::pacing_forward_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl __ZN6nr20034core19pacing_forward_wrapEjj
.p2align 2
__ZN6nr20034core19pacing_forward_wrapEjj:
    b __ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
/* nr2003::core::single_base_destroy(nr2003::core::SeriesProfileValue*) -> destroy_single_stream_100134d0 */
.globl __ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE
.p2align 2
__ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE:
    b _destroy_single_stream_100134d0
/* nr2003::core::vehicle_extended_abi::pit_lane_distance_00536210(nr::physics::PitLaneMap*, int) -> nr::physics::pit_lane_distance_00536210(void*, int) */
.globl __ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi
.p2align 2
__ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi:
    b __ZN2nr7physics26pit_lane_distance_00536210EPvi
/* nr2003::core::vehicle_extended_abi::pit_lane_rectangle_words_005368c0(nr::physics::PitLaneMap*, void*, void const*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char*) -> nr::physics::PitLaneMap::rectangle_005368c0(void*, void const*, float, float, float, float, float, unsigned char*) */
.globl __ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh
.p2align 2
__ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh:
    b __ZN2nr7physics10PitLaneMap18rectangle_005368c0EPvPKvfffffPh
/* nr2003::core::vehicle_extended_abi::calculate_track_frame_words_005f5960(void*, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_frame_005f5960(void*, float, float, float) */
.globl __ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj
.p2align 2
__ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj:
    b __ZN2nr7physics30calculate_track_frame_005f5960EPvfff
/* nr2003::core::pit_exit_lane_segment(nr::physics::PitLaneMap*, int) -> nr::physics::PitLaneMap::segment_00536260(int) */
.globl __ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi
.p2align 2
__ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi:
    b __ZN2nr7physics10PitLaneMap16segment_00536260Ei
/* nr2003::core::stall_selection_speed(nr2003::core::TrackPitSelection*) -> nr2003::core::TrackPitSelection::speed_004fff80() */
.globl __ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE
.p2align 2
__ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE:
    b __ZN6nr20034core17TrackPitSelection14speed_004fff80Ev
/* nr2003::core::pit_path_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core22pit_path_wrap_0051700aEj
.p2align 2
__ZN6nr20034core22pit_path_wrap_0051700aEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::random_normal_005f56e0(unsigned int) -> nr2003::core::sample_main_normal(unsigned int) */
.globl __ZN6nr20034core22random_normal_005f56e0Ej
.p2align 2
__ZN6nr20034core22random_normal_005f56e0Ej:
    b __ZN6nr20034core18sample_main_normalEj
/* nr2003::core::single_base_initialize(nr2003::core::SeriesProfileValue*, int, char const*, char const*, char const*, int, int) -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl __ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
.p2align 2
__ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii:
    b __ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
/* nr2003::core::pit_exit_selection_speed(nr2003::core::TrackPitSelection*) -> nr2003::core::TrackPitSelection::speed_004fff80() */
.globl __ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
.p2align 2
__ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE:
    b __ZN6nr20034core17TrackPitSelection14speed_004fff80Ev
/* nr2003::core::single_base_uninitialize(nr2003::core::SeriesProfileValue*) -> ProfileValue::Uninitialize() */
.globl __ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE
.p2align 2
__ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE:
    b __ZN12ProfileValue12UninitializeEv
/* nr2003::core::main_auxiliary_sample_st0(nr2003::core::VehicleAuxiliarySwitches*, unsigned int, void const*) -> nr2003::core::VehicleAuxiliarySwitches::sample_00520910(unsigned int, void const*) */
.globl __ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
.p2align 2
__ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv:
    b __ZN6nr20034core24VehicleAuxiliarySwitches15sample_00520910EjPKv
/* nr2003::core::construct_profile_005cfd02(nr2003::core::SeriesProfileValue*, void*, int, char const*, char const*, char const*, int, int) -> construct_single_stream_10013470 */
.globl __ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
.p2align 2
__ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii:
    b _construct_single_stream_10013470
/* nr2003::core::main_auxiliary_damage_scale_st0() -> nr::physics::get_damage_scale_00547ec0() */
.globl __ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
.p2align 2
__ZN6nr20034core31main_auxiliary_damage_scale_st0Ev:
    b __ZN2nr7physics25get_damage_scale_00547ec0Ev
/* nr2003::menus::compressed_voice_position_004f11e0(nr2003::menus::WaveVoice*) -> nr2003::menus::compressed_voice_position_x87(nr2003::menus::WaveVoice*) */
.globl __ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE
.p2align 2
__ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE:
    b __ZN6nr20035menus29compressed_voice_position_x87EPNS0_9WaveVoiceE
/* nr2003::menus::stereo_22050_16_voice_position_004f1590(nr2003::menus::WaveVoice*) -> nr2003::menus::stereo_voice_position_x87(nr2003::menus::WaveVoice*) */
.globl __ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE
.p2align 2
__ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE:
    b __ZN6nr20035menus25stereo_voice_position_x87EPNS0_9WaveVoiceE
/* nr2003::server::search_abi::adjust_surface(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr2003::server::adjust_track_surface_005139ba(void*, unsigned int, float, float, float, float*, float*) */
.globl __ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_
.p2align 2
__ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_:
    b __ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_
/* nr2003::server::search_abi::boundary_nonnegative(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.p2align 2
__ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    b __ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
/* nr2003::server::draw_detail::mix_curves(unsigned int volatile*, unsigned int volatile*) -> nr2003::server::mix_model_sound_curves_in_frame(unsigned int volatile*, unsigned int volatile*) */
.globl __ZN6nr20036server11draw_detail10mix_curvesEPVjS3_
.p2align 2
__ZN6nr20036server11draw_detail10mix_curvesEPVjS3_:
    b __ZN6nr20036server31mix_model_sound_curves_in_frameEPVjS2_
/* nr2003::server::draw_detail::attenuation(unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::model_track_attenuation_callback_005645e0(unsigned int, unsigned int, unsigned int, unsigned int) */
.globl __ZN6nr20036server11draw_detail11attenuationEjjjj
.p2align 2
__ZN6nr20036server11draw_detail11attenuationEjjjj:
    b __ZN6nr20036server41model_track_attenuation_callback_005645e0Ejjjj
/* nr2003::server::draw_detail::random_sample(unsigned int) -> nr2003::core::server_random_uniform_005f51c0(unsigned int) */
.globl __ZN6nr20036server11draw_detail13random_sampleEj
.p2align 2
__ZN6nr20036server11draw_detail13random_sampleEj:
    b __ZN6nr20034core30server_random_uniform_005f51c0Ej
/* nr2003::server::draw_detail::sample_attenuation(void*, long double (*)(unsigned int, unsigned int, unsigned int, unsigned int)) -> nr2003::server::sample_model_track_attenuation_0051609a(void*, long double (*)(unsigned int, unsigned int, unsigned int, unsigned int)) */
.globl __ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE
.p2align 2
__ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE:
    b __ZN6nr20036server39sample_model_track_attenuation_0051609aEPvPFejjjjE
/* nr2003::server::ServerResults::race_clock_00539180() -> server_results_race_clock_00539180_impl */
.globl __ZN6nr20036server13ServerResults19race_clock_00539180Ev
.p2align 2
__ZN6nr20036server13ServerResults19race_clock_00539180Ev:
    b _server_results_race_clock_00539180_impl
/* nr2003::server::ServerResults::session_seconds_00539170() -> server_results_session_seconds_00539170_impl */
.globl __ZN6nr20036server13ServerResults24session_seconds_00539170Ev
.p2align 2
__ZN6nr20036server13ServerResults24session_seconds_00539170Ev:
    b _server_results_session_seconds_00539170_impl
/* nr2003::server::boundary_words(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj
.p2align 2
__ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj:
    b __ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
/* nr2003::server::track_convert_abi::adjust(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr2003::server::adjust_track_surface_005139ba(void*, unsigned int, float, float, float, float*, float*) */
.globl __ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_
.p2align 2
__ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_:
    b __ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_
/* nr2003::server::track_convert_abi::boundary(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj
.p2align 2
__ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj:
    b __ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
/* nr2003::server::destroy_profile_base(nr2003::core::SeriesProfileValue*) -> destroy_single_stream_100134d0 */
.globl __ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE
.p2align 2
__ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE:
    b _destroy_single_stream_100134d0
/* nr2003::server::AuxiliarySetupWeights::set_weight_004f7530(unsigned int, unsigned int, unsigned int) -> nr2003::server::set_weight_body_004f7530(nr2003::server::AuxiliarySetupWeights*, unsigned int, unsigned int, unsigned int) */
.globl __ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj
.p2align 2
__ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj:
    b __ZN6nr20036server24set_weight_body_004f7530EPNS0_21AuxiliarySetupWeightsEjjj
/* nr2003::server::garage_random_uniform(unsigned int) -> nr2003::core::server_random_uniform_005f51c0(unsigned int) */
.globl __ZN6nr20036server21garage_random_uniformEj
.p2align 2
__ZN6nr20036server21garage_random_uniformEj:
    b __ZN6nr20034core30server_random_uniform_005f51c0Ej
/* nr2003::server::read_track_length_st0() -> nr2003::server::track_length_0051692a() */
.globl __ZN6nr20036server21read_track_length_st0Ev
.p2align 2
__ZN6nr20036server21read_track_length_st0Ev:
    b __ZN6nr20036server21track_length_0051692aEv
/* nr2003::server::initialize_segment_words(void const*, unsigned int, int) -> nr2003::server::initialize_segment_st0(void const*, unsigned int, int) */
.globl __ZN6nr20036server24initialize_segment_wordsEPKvji
.p2align 2
__ZN6nr20036server24initialize_segment_wordsEPKvji:
    b __ZN6nr20036server22initialize_segment_st0EPKvji
/* nr2003::server::penalty_track_length_st0() -> nr2003::server::track_length_0051692a() */
.globl __ZN6nr20036server24penalty_track_length_st0Ev
.p2align 2
__ZN6nr20036server24penalty_track_length_st0Ev:
    b __ZN6nr20036server21track_length_0051692aEv
/* nr2003::server::mechanical_random_uniform(unsigned int) -> nr2003::core::server_random_uniform_005f51c0(unsigned int) */
.globl __ZN6nr20036server25mechanical_random_uniformEj
.p2align 2
__ZN6nr20036server25mechanical_random_uniformEj:
    b __ZN6nr20034core30server_random_uniform_005f51c0Ej
/* nr2003::server::build_surface_sample_words(void*, void const*, unsigned int, unsigned int, int) -> nr2003::server::build_surface_sample_values_0050fc10(void*, void const*, float, float, int) */
.globl __ZN6nr20036server26build_surface_sample_wordsEPvPKvjji
.p2align 2
__ZN6nr20036server26build_surface_sample_wordsEPvPKvjji:
    b __ZN6nr20036server36build_surface_sample_values_0050fc10EPvPKvffi
/* nr2003::server::construct_autochat_profile(nr2003::core::BoundedStringProfile<80ul>*, int, char const*, char const*, char const*, char*, int, int) -> nr2003::core::construct_80(nr2003::core::BoundedStringProfile<80ul>*, int, char const*, char const*, char const*, char*, int, int) */
.globl __ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii
.p2align 2
__ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii:
    b __ZN6nr20034core12construct_80EPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
/* nr2003::server::model_frame_height_005513a0(unsigned int) -> nr2003_server_model_frame_height_005513a0_impl */
.globl __ZN6nr20036server27model_frame_height_005513a0Ej
.p2align 2
__ZN6nr20036server27model_frame_height_005513a0Ej:
    b _nr2003_server_model_frame_height_005513a0_impl
/* nr2003::server::model_frame_motion_00551460(unsigned int) -> nr2003_server_model_frame_motion_00551460_impl */
.globl __ZN6nr20036server27model_frame_motion_00551460Ej
.p2align 2
__ZN6nr20036server27model_frame_motion_00551460Ej:
    b _nr2003_server_model_frame_motion_00551460_impl
/* nr2003::server::model_frame_lateral_00551430(unsigned int) -> nr2003_server_model_frame_lateral_00551430_impl */
.globl __ZN6nr20036server28model_frame_lateral_00551430Ej
.p2align 2
__ZN6nr20036server28model_frame_lateral_00551430Ej:
    b _nr2003_server_model_frame_lateral_00551430_impl
/* nr2003::server::track_material_auxiliary_0050fbf0(unsigned int) -> nr2003_server_track_material_auxiliary_0050fbf0_impl */
.globl __ZN6nr20036server33track_material_auxiliary_0050fbf0Ej
.p2align 2
__ZN6nr20036server33track_material_auxiliary_0050fbf0Ej:
    b _nr2003_server_track_material_auxiliary_0050fbf0_impl
/* nr2003::network::RecordedGridView::cell_time_00543880(unsigned int, unsigned int) -> nr2003::network::grid_abi::cell_time_00543880(nr2003::network::RecordedGridView*, unsigned int, unsigned int) */
.globl __ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
.p2align 2
__ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj:
    b __ZN6nr20037network8grid_abi18cell_time_00543880EPNS0_16RecordedGridViewEjj
/* nr2003::network::grid_abi::last_row_words_00543e80(nr2003::network::RecordedGridView*, unsigned int, unsigned int) -> nr2003::network::RecordedGridView::last_row_before_00543e80(double) */
.globl __ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj
.p2align 2
__ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj:
    b __ZN6nr20037network16RecordedGridView24last_row_before_00543e80Ed
/* nr2003::network::grid_abi::gap_to_earliest_00543be0(nr2003::network::RecordedGridView*, unsigned int, unsigned int) -> nr2003::network::RecordedGridView::gap_to_earliest_00543be0(unsigned int, unsigned int) */
.globl __ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj
.p2align 2
__ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj:
    b __ZN6nr20037network16RecordedGridView24gap_to_earliest_00543be0Ejj
/* nr2003::network::grid_abi::row_count_words_00543ec0(nr2003::network::RecordedGridView*, unsigned int, unsigned int) -> nr2003::network::RecordedGridView::row_count_before_00543ec0(double) */
.globl __ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj
.p2align 2
__ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj:
    b __ZN6nr20037network16RecordedGridView25row_count_before_00543ec0Ed
/* nr2003::network::grid_abi::last_column_words_00543f10(nr2003::network::RecordedGridView*, unsigned int, unsigned int, unsigned int) -> nr2003::network::RecordedGridView::last_column_before_00543f10(double, unsigned int) */
.globl __ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj
.p2align 2
__ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj:
    b __ZN6nr20037network16RecordedGridView27last_column_before_00543f10Edj
/* nr2003::network::grid_abi::best_overall_words_00544150(nr2003::network::RecordedGridView*, unsigned int, unsigned int, int*, int*) -> nr2003::network::RecordedGridView::best_overall_before_00544150(double, int*, int*) */
.globl __ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_
.p2align 2
__ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_:
    b __ZN6nr20037network16RecordedGridView28best_overall_before_00544150EdPiS2_
/* nr2003::network::grid_abi::best_interval_words_00544030(nr2003::network::RecordedGridView*, unsigned int, unsigned int, unsigned int, int*, unsigned int) -> nr2003::network::RecordedGridView::best_interval_before_00544030(double, unsigned int, int*, unsigned int) */
.globl __ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij
.p2align 2
__ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij:
    b __ZN6nr20037network16RecordedGridView29best_interval_before_00544030EdjPij
/* nr2003::network::grid_abi::cached_best_overall_00544410(nr2003::network::RecordedGridView*, int*, int*) -> nr2003::network::RecordedGridView::cached_best_overall_00544410(int*, int*) */
.globl __ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_
.p2align 2
__ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_:
    b __ZN6nr20037network16RecordedGridView28cached_best_overall_00544410EPiS2_
/* nr2003::network::grid_abi::cached_best_interval_005443f0(nr2003::network::RecordedGridView*, unsigned int, int*) -> nr2003::network::RecordedGridView::cached_best_interval_005443f0(unsigned int, int*) */
.globl __ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi
.p2align 2
__ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi:
    b __ZN6nr20037network16RecordedGridView29cached_best_interval_005443f0EjPi
/* nr2003::physics::contact_random_uniform(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl __ZN6nr20037physics22contact_random_uniformEj
.p2align 2
__ZN6nr20037physics22contact_random_uniformEj:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
/* buffered_audio_stream_construct -> construct_single_stream_10013470 */
.globl _buffered_audio_stream_construct
.p2align 2
_buffered_audio_stream_construct:
    b _construct_single_stream_10013470
/* buffered_audio_stream_destroy -> destroy_single_stream_100134d0 */
.globl _buffered_audio_stream_destroy
.p2align 2
_buffered_audio_stream_destroy:
    b _destroy_single_stream_100134d0
/* car_profile_load_from_memory_005cf9d4 -> nr::physics::rts_profile_load_from_memory_10010bc0(int, char const*) */
.globl _car_profile_load_from_memory_005cf9d4
.p2align 2
_car_profile_load_from_memory_005cf9d4:
    b __ZN2nr7physics37rts_profile_load_from_memory_10010bc0EiPKc
/* class_model_rts_file_change_dir -> fileChDir(char const*) */
.globl _class_model_rts_file_change_dir
.p2align 2
_class_model_rts_file_change_dir:
    b __Z9fileChDirPKc
/* class_model_rts_file_get_home_dir -> fileGetHomeDir() */
.globl _class_model_rts_file_get_home_dir
.p2align 2
_class_model_rts_file_get_home_dir:
    b __Z14fileGetHomeDirv
/* construct_player_defaults -> construct_single_stream_10013470 */
.globl _construct_player_defaults
.p2align 2
_construct_player_defaults:
    b _construct_single_stream_10013470
/* destroy_player_defaults -> destroy_single_stream_100134d0 */
.globl _destroy_player_defaults
.p2align 2
_destroy_player_defaults:
    b _destroy_single_stream_100134d0
/* nr_cstring_main_equals_16 -> nr_cstring_server_equals_16 */
.globl _nr_cstring_main_equals_16
.p2align 2
_nr_cstring_main_equals_16:
    b _nr_cstring_server_equals_16
/* nr_cstring_main_equals_52 -> nr_cstring_server_equals_52 */
.globl _nr_cstring_main_equals_52
.p2align 2
_nr_cstring_main_equals_52:
    b _nr_cstring_server_equals_52
/* nr_cstring_main_equals_68 -> nr_cstring_server_equals_68 */
.globl _nr_cstring_main_equals_68
.p2align 2
_nr_cstring_main_equals_68:
    b _nr_cstring_server_equals_68
/* nr_cstring_main_initialize_16 -> nr_cstring_server_initialize_16 */
.globl _nr_cstring_main_initialize_16
.p2align 2
_nr_cstring_main_initialize_16:
    b _nr_cstring_server_initialize_16
/* nr_cstring_main_initialize_52 -> nr_cstring_server_initialize_52 */
.globl _nr_cstring_main_initialize_52
.p2align 2
_nr_cstring_main_initialize_52:
    b _nr_cstring_server_initialize_52
/* nr_cstring_main_initialize_68 -> nr_cstring_server_initialize_68 */
.globl _nr_cstring_main_initialize_68
.p2align 2
_nr_cstring_main_initialize_68:
    b _nr_cstring_server_initialize_68
/* nr_cstring_main_live_16 -> nr_cstring_server_live_16 */
.globl _nr_cstring_main_live_16
.p2align 2
_nr_cstring_main_live_16:
    b _nr_cstring_server_live_16
/* nr_cstring_main_live_52 -> nr_cstring_server_live_52 */
.globl _nr_cstring_main_live_52
.p2align 2
_nr_cstring_main_live_52:
    b _nr_cstring_server_live_52
/* nr_cstring_main_live_68 -> nr_cstring_server_live_68 */
.globl _nr_cstring_main_live_68
.p2align 2
_nr_cstring_main_live_68:
    b _nr_cstring_server_live_68
/* nr_cstring_main_parsed_16 -> nr_cstring_server_parsed_16 */
.globl _nr_cstring_main_parsed_16
.p2align 2
_nr_cstring_main_parsed_16:
    b _nr_cstring_server_parsed_16
/* nr_cstring_main_parsed_52 -> nr_cstring_server_parsed_52 */
.globl _nr_cstring_main_parsed_52
.p2align 2
_nr_cstring_main_parsed_52:
    b _nr_cstring_server_parsed_52
/* nr_cstring_main_parsed_68 -> nr_cstring_server_parsed_68 */
.globl _nr_cstring_main_parsed_68
.p2align 2
_nr_cstring_main_parsed_68:
    b _nr_cstring_server_parsed_68
/* nr_cstring_main_reset_16 -> nr_cstring_server_reset_16 */
.globl _nr_cstring_main_reset_16
.p2align 2
_nr_cstring_main_reset_16:
    b _nr_cstring_server_reset_16
/* nr_cstring_main_reset_52 -> nr_cstring_server_reset_52 */
.globl _nr_cstring_main_reset_52
.p2align 2
_nr_cstring_main_reset_52:
    b _nr_cstring_server_reset_52
/* nr_cstring_main_reset_68 -> nr_cstring_server_reset_68 */
.globl _nr_cstring_main_reset_68
.p2align 2
_nr_cstring_main_reset_68:
    b _nr_cstring_server_reset_68
/* nr_cstring_main_restore_16 -> nr_cstring_server_restore_16 */
.globl _nr_cstring_main_restore_16
.p2align 2
_nr_cstring_main_restore_16:
    b _nr_cstring_server_restore_16
/* nr_cstring_main_restore_52 -> nr_cstring_server_restore_52 */
.globl _nr_cstring_main_restore_52
.p2align 2
_nr_cstring_main_restore_52:
    b _nr_cstring_server_restore_52
/* nr_cstring_main_restore_68 -> nr_cstring_server_restore_68 */
.globl _nr_cstring_main_restore_68
.p2align 2
_nr_cstring_main_restore_68:
    b _nr_cstring_server_restore_68
/* nr_cstring_main_saved_16 -> nr_cstring_server_saved_16 */
.globl _nr_cstring_main_saved_16
.p2align 2
_nr_cstring_main_saved_16:
    b _nr_cstring_server_saved_16
/* nr_cstring_main_saved_52 -> nr_cstring_server_saved_52 */
.globl _nr_cstring_main_saved_52
.p2align 2
_nr_cstring_main_saved_52:
    b _nr_cstring_server_saved_52
/* nr_cstring_main_saved_68 -> nr_cstring_server_saved_68 */
.globl _nr_cstring_main_saved_68
.p2align 2
_nr_cstring_main_saved_68:
    b _nr_cstring_server_saved_68
/* nr_cstring_main_set_16 -> nr_cstring_server_set_16 */
.globl _nr_cstring_main_set_16
.p2align 2
_nr_cstring_main_set_16:
    b _nr_cstring_server_set_16
/* nr_cstring_main_set_52 -> nr_cstring_server_set_52 */
.globl _nr_cstring_main_set_52
.p2align 2
_nr_cstring_main_set_52:
    b _nr_cstring_server_set_52
/* nr_cstring_main_set_68 -> nr_cstring_server_set_68 */
.globl _nr_cstring_main_set_68
.p2align 2
_nr_cstring_main_set_68:
    b _nr_cstring_server_set_68
/* pit_motion_capture_abi -> nr2003::server::CrashFrameAuxiliary::capture_0059fdc0(unsigned int, void const*, unsigned int, unsigned int) */
.globl _pit_motion_capture_abi
.p2align 2
_pit_motion_capture_abi:
    b __ZN6nr20036server19CrashFrameAuxiliary16capture_0059fdc0EjPKvjj
/* reflap_rts_file_change_dir -> fileChDir(char const*) */
.globl _reflap_rts_file_change_dir
.p2align 2
_reflap_rts_file_change_dir:
    b __Z9fileChDirPKc
/* reflap_rts_file_close -> fileClose(PapyFile*) */
.globl _reflap_rts_file_close
.p2align 2
_reflap_rts_file_close:
    b __Z9fileCloseP8PapyFile
/* reflap_rts_file_create -> nr::physics::rts_archive_create_report_10005c60(void**, char const*) */
.globl _reflap_rts_file_create
.p2align 2
_reflap_rts_file_create:
    b __ZN2nr7physics34rts_archive_create_report_10005c60EPPvPKc
/* reflap_rts_file_delete -> nr::physics::rts_file_delete_10005d60(unsigned int) */
.globl _reflap_rts_file_delete
.p2align 2
_reflap_rts_file_delete:
    b __ZN2nr7physics24rts_file_delete_10005d60Ej
/* reflap_rts_file_exists -> fileExists(char const*) */
.globl _reflap_rts_file_exists
.p2align 2
_reflap_rts_file_exists:
    b __Z10fileExistsPKc
/* reflap_rts_file_get_home_dir -> fileGetHomeDir() */
.globl _reflap_rts_file_get_home_dir
.p2align 2
_reflap_rts_file_get_home_dir:
    b __Z14fileGetHomeDirv
/* reflap_rts_file_write -> fileWrite(PapyFile*, void const*, unsigned long) */
.globl _reflap_rts_file_write
.p2align 2
_reflap_rts_file_write:
    b __Z9fileWriteP8PapyFilePKvm
/* reflap_rts_file_write_int32 -> nr::physics::rts_file_write_int32_10006c70(void*, int) */
.globl _reflap_rts_file_write_int32
.p2align 2
_reflap_rts_file_write_int32:
    b __ZN2nr7physics29rts_file_write_int32_10006c70EPvi
/* renderer_callback_release_005cfa22 -> PersistentObject::release(PersistentObject*) */
.globl _renderer_callback_release_005cfa22
.p2align 2
_renderer_callback_release_005cfa22:
    b __ZN16PersistentObject7releaseEPS_
/* server_apply_summary_grid_words -> nr2003::server::apply_summary_grid_entry_00543240(nr2003::network::RecordedGridView*, void*, int, int, double, unsigned int, unsigned int, unsigned int, unsigned int) */
.globl _server_apply_summary_grid_words
.p2align 2
_server_apply_summary_grid_words:
    b __ZN6nr20036server33apply_summary_grid_entry_00543240EPNS_7network16RecordedGridViewEPviidjjjj
/* server_construct_profile_005cf812 -> construct_single_stream_10013470 */
.globl _server_construct_profile_005cf812
.p2align 2
_server_construct_profile_005cf812:
    b _construct_single_stream_10013470
/* server_get_active_window_import -> GetActiveWindow() */
.globl _server_get_active_window_import
.p2align 2
_server_get_active_window_import:
    b __Z15GetActiveWindowv
/* server_get_desktop_window_import -> GetDesktopWindow() */
.globl _server_get_desktop_window_import
.p2align 2
_server_get_desktop_window_import:
    b __Z16GetDesktopWindowv
/* server_get_parent_import -> GetParent(void*) */
.globl _server_get_parent_import
.p2align 2
_server_get_parent_import:
    b __Z9GetParentPv
/* server_get_window_rect_import -> GetWindowRect(void*, RECT*) */
.globl _server_get_window_rect_import
.p2align 2
_server_get_window_rect_import:
    b __Z13GetWindowRectPvP4RECT
/* server_pcm_rts_mem_free -> _memFree(void*) */
.globl _server_pcm_rts_mem_free
.p2align 2
_server_pcm_rts_mem_free:
    b __Z8_memFreePv
/* server_product_version_006e8670 -> productVersionString() */
.globl _server_product_version_006e8670
.p2align 2
_server_product_version_006e8670:
    b __Z20productVersionStringv
/* server_read_lane_race_flags -> nr2003::server::read_lane_race_flags_0053d100(nr2003::server::StartupTrackRules const*, unsigned char*, unsigned int) */
.globl _server_read_lane_race_flags
.p2align 2
_server_read_lane_race_flags:
    b __ZN6nr20036server29read_lane_race_flags_0053d100EPKNS0_17StartupTrackRulesEPhj
/* server_remaining_lap_count -> nr2003::server::lap_count_00543ed0(nr2003::server::StartupLapRecords const*, int) */
.globl _server_remaining_lap_count
.p2align 2
_server_remaining_lap_count:
    b __ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi
/* server_restore_profile_defaults_005cf8fc -> nr::physics::rts_restore_profile_defaults_10010ee0(int) */
.globl _server_restore_profile_defaults_005cf8fc
.p2align 2
_server_restore_profile_defaults_005cf8fc:
    b __ZN2nr7physics37rts_restore_profile_defaults_10010ee0Ei
/* server_result_lap_count -> nr2003::server::lap_count_00543ed0(nr2003::server::StartupLapRecords const*, int) */
.globl _server_result_lap_count
.p2align 2
_server_result_lap_count:
    b __ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi
/* server_result_test_slow_range -> nr2003::server::test_slow_range_00536470(nr2003::server::TrackRangeDirectory*, void const*, int) */
.globl _server_result_test_slow_range
.p2align 2
_server_result_test_slow_range:
    b __ZN6nr20036server24test_slow_range_00536470EPNS0_19TrackRangeDirectoryEPKvi
/* server_season_destroy_005cf7e2 -> destroy_single_stream_100134d0 */
.globl _server_season_destroy_005cf7e2
.p2align 2
_server_season_destroy_005cf7e2:
    b _destroy_single_stream_100134d0
/* server_season_initialize_005cf7d6 -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl _server_season_initialize_005cf7d6
.p2align 2
_server_season_initialize_005cf7d6:
    b __ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
/* server_season_uninitialize_005cf7d0 -> ProfileValue::Uninitialize() */
.globl _server_season_uninitialize_005cf7d0
.p2align 2
_server_season_uninitialize_005cf7d0:
    b __ZN12ProfileValue12UninitializeEv
/* server_set_window_pos_import -> SetWindowPos(void*, void*, int, int, int, int, unsigned int) */
.globl _server_set_window_pos_import
.p2align 2
_server_set_window_pos_import:
    b __Z12SetWindowPosPvS_iiiij
/* server_show_window_import -> ShowWindow(void*, int) */
.globl _server_show_window_import
.p2align 2
_server_show_window_import:
    b __Z10ShowWindowPvi
/* server_stream_construct_006e862c -> construct_single_stream_10013470 */
.globl _server_stream_construct_006e862c
.p2align 2
_server_stream_construct_006e862c:
    b _construct_single_stream_10013470
/* server_stream_destroy_006e8628 -> destroy_single_stream_100134d0 */
.globl _server_stream_destroy_006e8628
.p2align 2
_server_stream_destroy_006e8628:
    b _destroy_single_stream_100134d0
/* server_update_window_import -> UpdateWindow(void*) */
.globl _server_update_window_import
.p2align 2
_server_update_window_import:
    b __Z12UpdateWindowPv
/* server_window_address_006e8544 -> rtsGetHandle() */
.globl _server_window_address_006e8544
.p2align 2
_server_window_address_006e8544:
    b __Z12rtsGetHandlev
/* server_windows_version_006e8534 -> versionGetWindowsVersion() */
.globl _server_windows_version_006e8534
.p2align 2
_server_windows_version_006e8534:
    b __Z24versionGetWindowsVersionv
/* state_read_track_range_00536170 -> nr2003::server::test_track_range_00536170(nr2003::server::TrackRangeDirectory*, void const*, int, void*) */
.globl _state_read_track_range_00536170
.p2align 2
_state_read_track_range_00536170:
    b __ZN6nr20036server25test_track_range_00536170EPNS0_19TrackRangeDirectoryEPKviPv
/* vs_raw_0040ecf0 -> nr::physics::track_model_group_count_0040ecf0() */
.globl _vs_raw_0040ecf0
.p2align 2
_vs_raw_0040ecf0:
    b __ZN2nr7physics32track_model_group_count_0040ecf0Ev
/* vs_raw_00410a90 -> nr2003::server::interpolate_track_path_front_00410a90(void const*, float) */
.globl _vs_raw_00410a90
.p2align 2
_vs_raw_00410a90:
    b __ZN6nr20036server37interpolate_track_path_front_00410a90EPKvf
/* vs_raw_00410ae0 -> nr2003::server::interpolate_track_path_rear_00410ae0(void const*, float) */
.globl _vs_raw_00410ae0
.p2align 2
_vs_raw_00410ae0:
    b __ZN6nr20036server36interpolate_track_path_rear_00410ae0EPKvf
/* vs_raw_00413e20 -> nr2003::server::get_track_model_rules_00413e20() */
.globl _vs_raw_00413e20
.p2align 2
_vs_raw_00413e20:
    b __ZN6nr20036server30get_track_model_rules_00413e20Ev
/* vs_raw_00415210 -> nr2003::core::track_session_rules_00415210() */
.globl _vs_raw_00415210
.p2align 2
_vs_raw_00415210:
    b __ZN6nr20034core28track_session_rules_00415210Ev
/* vs_raw_00415a30 -> nr2003::server::StageTrackRules::restrict_lap_count_00415a30(unsigned int) */
.globl _vs_raw_00415a30
.p2align 2
_vs_raw_00415a30:
    b __ZN6nr20036server15StageTrackRules27restrict_lap_count_00415a30Ej
/* vs_raw_00417fc0 -> nr2003::core::TrackSessionRules::mode_00417fc0() */
.globl _vs_raw_00417fc0
.p2align 2
_vs_raw_00417fc0:
    b __ZN6nr20034core17TrackSessionRules13mode_00417fc0Ev
/* vs_raw_00434780 -> nr2003::server::activate_session_model_00434780(unsigned int, unsigned char) */
.globl _vs_raw_00434780
.p2align 2
_vs_raw_00434780:
    b __ZN6nr20036server31activate_session_model_00434780Ejh
/* vs_raw_004fabc0 -> nr2003::core::write_game_server_report_004fabc0(unsigned long, char const*) */
.globl _vs_raw_004fabc0
.p2align 2
_vs_raw_004fabc0:
    b __ZN6nr20034core33write_game_server_report_004fabc0EmPKc
/* vs_raw_004fff50 -> nr::physics::pit_lane_record_004fff50(int) */
.globl _vs_raw_004fff50
.p2align 2
_vs_raw_004fff50:
    b __ZN2nr7physics24pit_lane_record_004fff50Ei
/* vs_raw_004fff80 -> nr2003::server::pit_lane_speed_004ffa90(unsigned char*) */
.globl _vs_raw_004fff80
.p2align 2
_vs_raw_004fff80:
    b __ZN6nr20036server23pit_lane_speed_004ffa90EPh
/* vs_raw_004fffa0 -> nr2003::server::pit_lane_flag_004ffab0(unsigned char*) */
.globl _vs_raw_004fffa0
.p2align 2
_vs_raw_004fffa0:
    b __ZN6nr20036server22pit_lane_flag_004ffab0EPh
/* vs_raw_005099b0 -> nr2003::server::race_mode_005094c0() */
.globl _vs_raw_005099b0
.p2align 2
_vs_raw_005099b0:
    b __ZN6nr20036server18race_mode_005094c0Ev
/* vs_raw_00509a20 -> nr2003::server::race_clock_00509530() */
.globl _vs_raw_00509a20
.p2align 2
_vs_raw_00509a20:
    b __ZN6nr20036server19race_clock_00509530Ev
/* vs_raw_00509b60 -> nr2003::server::game_server_model_mode_00509670(int) */
.globl _vs_raw_00509b60
.p2align 2
_vs_raw_00509b60:
    b __ZN6nr20036server31game_server_model_mode_00509670Ei
/* vs_raw_0050a170 -> nr2003::server::evaluate_track_path_drag_00509c80(float) */
.globl _vs_raw_0050a170
.p2align 2
_vs_raw_0050a170:
    b __ZN6nr20036server33evaluate_track_path_drag_00509c80Ef
/* vs_raw_0050a1b0 -> nr2003::server::evaluate_track_path_rear_00509cc0(float) */
.globl _vs_raw_0050a1b0
.p2align 2
_vs_raw_0050a1b0:
    b __ZN6nr20036server33evaluate_track_path_rear_00509cc0Ef
/* vs_raw_0050a1f0 -> nr2003::server::evaluate_track_path_front_00509d00(float) */
.globl _vs_raw_0050a1f0
.p2align 2
_vs_raw_0050a1f0:
    b __ZN6nr20036server34evaluate_track_path_front_00509d00Ef
/* vs_raw_005100c0 -> nr2003::server::track_material_grip_0050fbd0(unsigned int) */
.globl _vs_raw_005100c0
.p2align 2
_vs_raw_005100c0:
    b __ZN6nr20036server28track_material_grip_0050fbd0Ej
/* vs_raw_00516d3a -> nr2003::server::track_pair_wrap_0051684a(unsigned int, unsigned int) */
.globl _vs_raw_00516d3a
.p2align 2
_vs_raw_00516d3a:
    b __ZN6nr20036server24track_pair_wrap_0051684aEjj
/* vs_raw_00516daa -> nr2003::server::track_pair_forward_wrap_005168ba(unsigned int, unsigned int) */
.globl _vs_raw_00516daa
.p2align 2
_vs_raw_00516daa:
    b __ZN6nr20036server32track_pair_forward_wrap_005168baEjj
/* vs_raw_00516e1a -> nr2003::server::track_length_0051692a() */
.globl _vs_raw_00516e1a
.p2align 2
_vs_raw_00516e1a:
    b __ZN6nr20036server21track_length_0051692aEv
/* vs_raw_0051700a -> nr2003::server::track_position_wrap_00516b1a(unsigned int) */
.globl _vs_raw_0051700a
.p2align 2
_vs_raw_0051700a:
    b __ZN6nr20036server28track_position_wrap_00516b1aEj
/* vs_raw_0051a870 -> nr2003::core::TrackFrameController::query_0051a870(void*, unsigned int, unsigned int) */
.globl _vs_raw_0051a870
.p2align 2
_vs_raw_0051a870:
    b __ZN6nr20034core20TrackFrameController14query_0051a870EPvjj
/* vs_raw_0051ce70 -> nr2003::server::update_track_surface_pose_slot_0051c980(void*, unsigned char*) */
.globl _vs_raw_0051ce70
.p2align 2
_vs_raw_0051ce70:
    b __ZN6nr20036server39update_track_surface_pose_slot_0051c980EPvPh
/* vs_raw_0051ce80 -> nr2003::server::neighbor_priority_0051c990(void*, unsigned char*, unsigned char*) */
.globl _vs_raw_0051ce80
.p2align 2
_vs_raw_0051ce80:
    b __ZN6nr20036server26neighbor_priority_0051c990EPvPhS2_
/* vs_raw_0051cf70 -> nr2003::server::report_neighbor_0051ca80(void*, unsigned char*, unsigned char*) */
.globl _vs_raw_0051cf70
.p2align 2
_vs_raw_0051cf70:
    b __ZN6nr20036server24report_neighbor_0051ca80EPvPhS2_
/* vs_raw_0051cfa0 -> nr2003::server::classify_neighbor_0051cab0(void*, unsigned char*, unsigned char*) */
.globl _vs_raw_0051cfa0
.p2align 2
_vs_raw_0051cfa0:
    b __ZN6nr20036server26classify_neighbor_0051cab0EPvPhS2_
/* vs_raw_0051d080 -> nr2003::server::report_short_neighbor_0051cb90(void*, unsigned char*, unsigned char*) */
.globl _vs_raw_0051d080
.p2align 2
_vs_raw_0051d080:
    b __ZN6nr20036server30report_short_neighbor_0051cb90EPvPhS2_
/* vs_raw_0051d0d0 -> nr2003::server::report_neighbor_pair_0051cbe0(void*, unsigned char*, unsigned char*) */
.globl _vs_raw_0051d0d0
.p2align 2
_vs_raw_0051d0d0:
    b __ZN6nr20036server29report_neighbor_pair_0051cbe0EPvPhS2_
/* vs_raw_0051db70 -> nr2003::server::apply_pit_motion_correction_0051d680(unsigned char*) */
.globl _vs_raw_0051db70
.p2align 2
_vs_raw_0051db70:
    b __ZN6nr20036server36apply_pit_motion_correction_0051d680EPh
/* vs_raw_0051dc10 -> nr2003::server::counter_rotate_pit_car_motion_0051d720(unsigned char*) */
.globl _vs_raw_0051dc10
.p2align 2
_vs_raw_0051dc10:
    b __ZN6nr20036server38counter_rotate_pit_car_motion_0051d720EPh
/* vs_raw_0051dd90 -> nr2003::server::update_pit_motion_tail_0051d8a0(unsigned char*, unsigned int) */
.globl _vs_raw_0051dd90
.p2align 2
_vs_raw_0051dd90:
    b __ZN6nr20036server31update_pit_motion_tail_0051d8a0EPhj
/* vs_raw_0051f7f0 -> nr2003::server::dispatch_crash_if_pit_motion_cannot_continue_0051f300(unsigned char*) */
.globl _vs_raw_0051f7f0
.p2align 2
_vs_raw_0051f7f0:
    b __ZN6nr20036server53dispatch_crash_if_pit_motion_cannot_continue_0051f300EPh
/* vs_raw_0051fe40 -> nr2003::server::activate_switches_0051fe40(void*, void*, unsigned char) */
.globl _vs_raw_0051fe40
.p2align 2
_vs_raw_0051fe40:
    b __ZN6nr20036server26activate_switches_0051fe40EPvS1_h
/* vs_raw_00520170 -> nr2003::core::VehicleAuxiliarySwitches::update_00520170() */
.globl _vs_raw_00520170
.p2align 2
_vs_raw_00520170:
    b __ZN6nr20034core24VehicleAuxiliarySwitches15update_00520170Ev
/* vs_raw_00520260 -> nr2003::core::VehicleAuxiliarySwitches::start_00520260() */
.globl _vs_raw_00520260
.p2align 2
_vs_raw_00520260:
    b __ZN6nr20034core24VehicleAuxiliarySwitches14start_00520260Ev
/* vs_raw_00520a50 -> nr2003::server::auxiliary_switches_active_00520a50(void*) */
.globl _vs_raw_00520a50
.p2align 2
_vs_raw_00520a50:
    b __ZN6nr20036server34auxiliary_switches_active_00520a50EPv
/* vs_raw_00520e50 -> nr2003::server::any_switch_activity_00520960(void*) */
.globl _vs_raw_00520e50
.p2align 2
_vs_raw_00520e50:
    b __ZN6nr20036server28any_switch_activity_00520960EPv
/* vs_raw_00520f40 -> nr2003::core::VehicleAuxiliarySwitches::active_00520f40() */
.globl _vs_raw_00520f40
.p2align 2
_vs_raw_00520f40:
    b __ZN6nr20034core24VehicleAuxiliarySwitches15active_00520f40Ev
/* vs_raw_00520fb0 -> nr2003::server::sum_switch_value_loss_00520ac0(void const*) */
.globl _vs_raw_00520fb0
.p2align 2
_vs_raw_00520fb0:
    b __ZN6nr20036server30sum_switch_value_loss_00520ac0EPKv
/* vs_raw_005215c0 -> nr2003::core::VehicleAuxiliaryControl::update_contact_flags_005215c0() */
.globl _vs_raw_005215c0
.p2align 2
_vs_raw_005215c0:
    b __ZN6nr20034core23VehicleAuxiliaryControl29update_contact_flags_005215c0Ev
/* vs_raw_00521950 -> nr2003::core::VehicleAuxiliaryControl::refresh_binding_00521950() */
.globl _vs_raw_00521950
.p2align 2
_vs_raw_00521950:
    b __ZN6nr20034core23VehicleAuxiliaryControl24refresh_binding_00521950Ev
/* vs_raw_00521bc0 -> nr2003::server::start_garage_auxiliary_005216d0(unsigned char*) */
.globl _vs_raw_00521bc0
.p2align 2
_vs_raw_00521bc0:
    b __ZN6nr20036server31start_garage_auxiliary_005216d0EPh
/* vs_raw_00521ee0 -> nr2003::core::VehicleAuxiliaryControl::set_enabled_00521ee0(unsigned char) */
.globl _vs_raw_00521ee0
.p2align 2
_vs_raw_00521ee0:
    b __ZN6nr20034core23VehicleAuxiliaryControl20set_enabled_00521ee0Eh
/* vs_raw_00521fe0 -> nr2003::server::reset_stage_auxiliary_mode_00521af0(void*) */
.globl _vs_raw_00521fe0
.p2align 2
_vs_raw_00521fe0:
    b __ZN6nr20036server35reset_stage_auxiliary_mode_00521af0EPv
/* vs_raw_00522320 -> nr2003::core::VehicleAuxiliaryControl::finish_mode_00522320() */
.globl _vs_raw_00522320
.p2align 2
_vs_raw_00522320:
    b __ZN6nr20034core23VehicleAuxiliaryControl20finish_mode_00522320Ev
/* vs_raw_005234b0 -> nr2003::core::VehicleAuxiliaryControl::set_first_005234b0(unsigned char, unsigned char) */
.globl _vs_raw_005234b0
.p2align 2
_vs_raw_005234b0:
    b __ZN6nr20034core23VehicleAuxiliaryControl18set_first_005234b0Ehh
/* vs_raw_00523520 -> nr2003::core::VehicleAuxiliaryControl::set_second_00523520(unsigned char, unsigned char) */
.globl _vs_raw_00523520
.p2align 2
_vs_raw_00523520:
    b __ZN6nr20034core23VehicleAuxiliaryControl19set_second_00523520Ehh
/* vs_raw_005237b0 -> nr2003::core::VehicleAuxiliaryControl::activate_005237b0(unsigned char) */
.globl _vs_raw_005237b0
.p2align 2
_vs_raw_005237b0:
    b __ZN6nr20034core23VehicleAuxiliaryControl17activate_005237b0Eh
/* vs_raw_00523ac0 -> nr2003::core::VehicleAuxiliaryControl::snapshot_mode_00523ac0(void*) */
.globl _vs_raw_00523ac0
.p2align 2
_vs_raw_00523ac0:
    b __ZN6nr20034core23VehicleAuxiliaryControl22snapshot_mode_00523ac0EPv
/* vs_raw_00523b00 -> nr2003::server::StageAuxiliaryControl::write_group_00523610(void*, unsigned int, unsigned char) */
.globl _vs_raw_00523b00
.p2align 2
_vs_raw_00523b00:
    b __ZN6nr20036server21StageAuxiliaryControl20write_group_00523610EPvjh
/* vs_raw_00527560 -> nr2003::server::path_segment_speed_00527070(unsigned char*, unsigned char*, unsigned int) */
.globl _vs_raw_00527560
.p2align 2
_vs_raw_00527560:
    b __ZN6nr20036server27path_segment_speed_00527070EPhS1_j
/* vs_raw_0052b4c0 -> nr2003::server::reset_garage_neighbor_events_0052afd0(unsigned char*) */
.globl _vs_raw_0052b4c0
.p2align 2
_vs_raw_0052b4c0:
    b __ZN6nr20036server37reset_garage_neighbor_events_0052afd0EPh
/* vs_raw_0052b930 -> nr2003::core::SessionTrackModel::update_0052b930() */
.globl _vs_raw_0052b930
.p2align 2
_vs_raw_0052b930:
    b __ZN6nr20034core17SessionTrackModel15update_0052b930Ev
/* vs_raw_0052e0a0 -> nr2003::server::CrashTrackModel::activate_bank_0052dbb0(unsigned int) */
.globl _vs_raw_0052e0a0
.p2align 2
_vs_raw_0052e0a0:
    b __ZN6nr20036server15CrashTrackModel22activate_bank_0052dbb0Ej
/* vs_raw_0052f2c0 -> nr2003::server::compare_track_path_range_0052edd0(float, float, float) */
.globl _vs_raw_0052f2c0
.p2align 2
_vs_raw_0052f2c0:
    b __ZN6nr20036server33compare_track_path_range_0052edd0Efff
/* vs_raw_0052f7d0 -> nr2003::server::refresh_pace_car_garage_0052f2e0(unsigned char*) */
.globl _vs_raw_0052f7d0
.p2align 2
_vs_raw_0052f7d0:
    b __ZN6nr20036server32refresh_pace_car_garage_0052f2e0EPh
/* vs_raw_00535c90 -> nr2003::server::select_track_range_segment_00535c90(nr2003::server::TrackRangeDirectory*, int, int*) */
.globl _vs_raw_00535c90
.p2align 2
_vs_raw_00535c90:
    b __ZN6nr20036server35select_track_range_segment_00535c90EPNS0_19TrackRangeDirectoryEiPi
/* vs_raw_00536270 -> nr2003::server::test_track_range_point_00536270(nr2003::server::TrackRangeDirectory*, void const*, nr2003::server::TrackRangePoint const*, int, unsigned char*) */
.globl _vs_raw_00536270
.p2align 2
_vs_raw_00536270:
    b __ZN6nr20036server31test_track_range_point_00536270EPNS0_19TrackRangeDirectoryEPKvPKNS0_15TrackRangePointEiPh
/* vs_raw_00536280 -> nr2003::server::resolve_stage_range_point_00535d90(nr2003::server::TrackRangeDirectory*, void*, int) */
.globl _vs_raw_00536280
.p2align 2
_vs_raw_00536280:
    b __ZN6nr20036server34resolve_stage_range_point_00535d90EPNS0_19TrackRangeDirectoryEPvi
/* vs_raw_00538ab0 -> nr2003::server::model_interface_005385c0() */
.globl _vs_raw_00538ab0
.p2align 2
_vs_raw_00538ab0:
    b __ZN6nr20036server24model_interface_005385c0Ev
/* vs_raw_00538ac0 -> nr2003::server::server_session_interface_005385d0() */
.globl _vs_raw_00538ac0
.p2align 2
_vs_raw_00538ac0:
    b __ZN6nr20036server33server_session_interface_005385d0Ev
/* vs_raw_00538ae0 -> nr2003::server::race_interface_005385f0() */
.globl _vs_raw_00538ae0
.p2align 2
_vs_raw_00538ae0:
    b __ZN6nr20036server23race_interface_005385f0Ev
/* vs_raw_00538b20 -> nr2003::server::background_recorder_00538630() */
.globl _vs_raw_00538b20
.p2align 2
_vs_raw_00538b20:
    b __ZN6nr20036server28background_recorder_00538630Ev
/* vs_raw_00538b40 -> nr2003::core::background_model_interface_00538b40() */
.globl _vs_raw_00538b40
.p2align 2
_vs_raw_00538b40:
    b __ZN6nr20034core35background_model_interface_00538b40Ev
/* vs_raw_0053b6a0 -> nr2003::server::query_session_lane_0053b1b0(nr2003::server::StartupSession*, void*, unsigned int) */
.globl _vs_raw_0053b6a0
.p2align 2
_vs_raw_0053b6a0:
    b __ZN6nr20036server27query_session_lane_0053b1b0EPNS0_14StartupSessionEPvj
/* vs_raw_005443c0 -> nr2003::server::lap_count_00543ed0(nr2003::server::StartupLapRecords const*, int) */
.globl _vs_raw_005443c0
.p2align 2
_vs_raw_005443c0:
    b __ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi
/* vs_raw_00544bf0 -> nr2003::server::race_configuration_00544700() */
.globl _vs_raw_00544bf0
.p2align 2
_vs_raw_00544bf0:
    b __ZN6nr20036server27race_configuration_00544700Ev
/* vs_raw_00546840 -> nr2003::server::server_simulation_tick_00546350() */
.globl _vs_raw_00546840
.p2align 2
_vs_raw_00546840:
    b __ZN6nr20036server31server_simulation_tick_00546350Ev
/* vs_raw_005500b0 -> nr2003::server::set_control_pair_override_0054fbc0(unsigned char) */
.globl _vs_raw_005500b0
.p2align 2
_vs_raw_005500b0:
    b __ZN6nr20036server34set_control_pair_override_0054fbc0Eh
/* vs_raw_00567280 -> nr2003::network::selected_session_kind_00567280() */
.globl _vs_raw_00567280
.p2align 2
_vs_raw_00567280:
    b __ZN6nr20037network30selected_session_kind_00567280Ev
/* vs_raw_005672e0 -> nr2003::network::controller_stage_thunk_005672e0() */
.globl _vs_raw_005672e0
.p2align 2
_vs_raw_005672e0:
    b __ZN6nr20037network31controller_stage_thunk_005672e0Ev
/* vs_raw_00567610 -> nr2003::server::get_model_damage_00567120(int) */
.globl _vs_raw_00567610
.p2align 2
_vs_raw_00567610:
    b __ZN6nr20036server25get_model_damage_00567120Ei
/* vs_raw_005a02b0 -> nr2003::server::CrashFrameAuxiliary::capture_0059fdc0(unsigned int, void const*, unsigned int, unsigned int) */
.globl _vs_raw_005a02b0
.p2align 2
_vs_raw_005a02b0:
    b __ZN6nr20036server19CrashFrameAuxiliary16capture_0059fdc0EjPKvjj
/* vs_raw_005f56b0 -> nr2003::core::server_random_uniform_005f51c0(unsigned int) */
.globl _vs_raw_005f56b0
.p2align 2
_vs_raw_005f56b0:
    b __ZN6nr20034core30server_random_uniform_005f51c0Ej
/* vs_raw_005f5890 -> nr2003::server::lock_protected_005f53a0(void*) */
.globl _vs_raw_005f5890
.p2align 2
_vs_raw_005f5890:
    b __ZN6nr20036server23lock_protected_005f53a0EPv
/* vs_raw_005f58a0 -> nr2003::server::unlock_protected_005f53b0(void*) */
.globl _vs_raw_005f58a0
.p2align 2
_vs_raw_005f58a0:
    b __ZN6nr20036server25unlock_protected_005f53b0EPv
/* vs_raw_005f5a30 -> nr2003::core::forward_track_position_005f5a30(void*, void const*) */
.globl _vs_raw_005f5a30
.p2align 2
_vs_raw_005f5a30:
    b __ZN6nr20034core31forward_track_position_005f5a30EPvPKv
/* vs_raw_005f5a60 -> nr2003::core::write_track_quaternion_005f5a60(void*, void const*) */
.globl _vs_raw_005f5a60
.p2align 2
_vs_raw_005f5a60:
    b __ZN6nr20034core31write_track_quaternion_005f5a60EPvPKv
/* vs_raw_005f5ac0 -> nr2003::server::set_track_velocity_005f55d0(unsigned int, void const*, void const*) */
.globl _vs_raw_005f5ac0
.p2align 2
_vs_raw_005f5ac0:
    b __ZN6nr20036server27set_track_velocity_005f55d0EjPKvS2_
/* vs_raw_005f60c0 -> nr2003::core::advance_car_samples_005f60c0(void*, unsigned int) */
.globl _vs_raw_005f60c0
.p2align 2
_vs_raw_005f60c0:
    b __ZN6nr20034core28advance_car_samples_005f60c0EPvj
/* vs_raw_005f6320 -> nr2003::core::apply_car_samples_005f6320(void*, unsigned int) */
.globl _vs_raw_005f6320
.p2align 2
_vs_raw_005f6320:
    b __ZN6nr20034core26apply_car_samples_005f6320EPvj
/* vs_raw_005f74c0 -> nr2003::server::extract_track_frame_angles_005f6fd0(void*, void*, void*, void const*) */
.globl _vs_raw_005f74c0
.p2align 2
_vs_raw_005f74c0:
    b __ZN6nr20036server35extract_track_frame_angles_005f6fd0EPvS1_S1_PKv
/* vs_raw_005f7c50 -> nr2003::server::task_get_rate_005f7760() */
.globl _vs_raw_005f7c50
.p2align 2
_vs_raw_005f7c50:
    b __ZN6nr20036server22task_get_rate_005f7760Ev
/* vs_raw_006c4f81 -> nr2003::server::format_006c4a91(char*, char const*, ...) */
.globl _vs_raw_006c4f81
.p2align 2
_vs_raw_006c4f81:
    b __ZN6nr20036server15format_006c4a91EPcPKcz

#elif defined(__x86_64__)
.section .text.nr_unix_aliases,"ax",@progbits
/* fileCreate(PapyFile**, char const*) -> nr::physics::rts_archive_create_report_10005c60(void**, char const*) */
.globl _Z10fileCreatePP8PapyFilePKc
.type _Z10fileCreatePP8PapyFilePKc, @function
.p2align 4
_Z10fileCreatePP8PapyFilePKc:
    jmp _ZN2nr7physics34rts_archive_create_report_10005c60EPPvPKc@PLT
.size _Z10fileCreatePP8PapyFilePKc, .-_Z10fileCreatePP8PapyFilePKc
/* fileDelete(char const*) -> nr::physics::rts_file_delete_10005d60(unsigned int) */
.globl _Z10fileDeletePKc
.type _Z10fileDeletePKc, @function
.p2align 4
_Z10fileDeletePKc:
    jmp _ZN2nr7physics24rts_file_delete_10005d60Ej@PLT
.size _Z10fileDeletePKc, .-_Z10fileDeletePKc
/* memFreeTemp(void*) -> nr::physics::rts_memory_free_temp_1000c640(void*) */
.globl _Z11memFreeTempPv
.type _Z11memFreeTempPv, @function
.p2align 4
_Z11memFreeTempPv:
    jmp _ZN2nr7physics29rts_memory_free_temp_1000c640EPv@PLT
.size _Z11memFreeTempPv, .-_Z11memFreeTempPv
/* fileFindNext(char*) -> nr::physics::rts_file_find_next_10005ff0(unsigned int) */
.globl _Z12fileFindNextPc
.type _Z12fileFindNextPc, @function
.p2align 4
_Z12fileFindNextPc:
    jmp _ZN2nr7physics27rts_file_find_next_10005ff0Ej@PLT
.size _Z12fileFindNextPc, .-_Z12fileFindNextPc
/* fileOpenRead(PapyFile**, char const*) -> nr::physics::rts_file_open_raw_100064c0(void**, char const*) */
.globl _Z12fileOpenReadPP8PapyFilePKc
.type _Z12fileOpenReadPP8PapyFilePKc, @function
.p2align 4
_Z12fileOpenReadPP8PapyFilePKc:
    jmp _ZN2nr7physics26rts_file_open_raw_100064c0EPPvPKc@PLT
.size _Z12fileOpenReadPP8PapyFilePKc, .-_Z12fileOpenReadPP8PapyFilePKc
/* piffEndChunk(PapyFile*, piffChunk*) -> nr::physics::rts_piff_end_1000d3f0(void*, void const*) */
.globl _Z12piffEndChunkP8PapyFileP9piffChunk
.type _Z12piffEndChunkP8PapyFileP9piffChunk, @function
.p2align 4
_Z12piffEndChunkP8PapyFileP9piffChunk:
    jmp _ZN2nr7physics21rts_piff_end_1000d3f0EPvPKv@PLT
.size _Z12piffEndChunkP8PapyFileP9piffChunk, .-_Z12piffEndChunkP8PapyFileP9piffChunk
/* warn_General(int, char const*, char const*, unsigned long) -> rts_warn_general_10014bd0(int, char const*, char const*, unsigned long) */
.globl _Z12warn_GeneraliPKcS0_m
.type _Z12warn_GeneraliPKcS0_m, @function
.p2align 4
_Z12warn_GeneraliPKcS0_m:
    jmp _Z25rts_warn_general_10014bd0iPKcS0_m@PLT
.size _Z12warn_GeneraliPKcS0_m, .-_Z12warn_GeneraliPKcS0_m
/* _memAllocTemp(void**, unsigned long) -> nr::physics::rts_memory_allocate_temp_1000c6b0(void**, unsigned int) */
.globl _Z13_memAllocTempPPvm
.type _Z13_memAllocTempPPvm, @function
.p2align 4
_Z13_memAllocTempPPvm:
    jmp _ZN2nr7physics33rts_memory_allocate_temp_1000c6b0EPPvj@PLT
.size _Z13_memAllocTempPPvm, .-_Z13_memAllocTempPPvm
/* fileFindFirst(char*, char const*) -> nr::physics::rts_file_find_first_10005ef0(unsigned int, unsigned int) */
.globl _Z13fileFindFirstPcPKc
.type _Z13fileFindFirstPcPKc, @function
.p2align 4
_Z13fileFindFirstPcPKc:
    jmp _ZN2nr7physics28rts_file_find_first_10005ef0Ejj@PLT
.size _Z13fileFindFirstPcPKc, .-_Z13fileFindFirstPcPKc
/* libfileExists(char const*) -> nr::physics::rts_archive_exists_10008350(char const*) */
.globl _Z13libfileExistsPKc
.type _Z13libfileExistsPKc, @function
.p2align 4
_Z13libfileExistsPKc:
    jmp _ZN2nr7physics27rts_archive_exists_10008350EPKc@PLT
.size _Z13libfileExistsPKc, .-_Z13libfileExistsPKc
/* fileReadAtMost(PapyFile*, unsigned long*, void*, unsigned long) -> nr::physics::rts_archive_read_at_most_10006600(void*, unsigned int*, void*, unsigned int) */
.globl _Z14fileReadAtMostP8PapyFilePmPvm
.type _Z14fileReadAtMostP8PapyFilePmPvm, @function
.p2align 4
_Z14fileReadAtMostP8PapyFilePmPvm:
    jmp _ZN2nr7physics33rts_archive_read_at_most_10006600EPvPjS1_j@PLT
.size _Z14fileReadAtMostP8PapyFilePmPvm, .-_Z14fileReadAtMostP8PapyFilePmPvm
/* fileWriteInt32(PapyFile*, long) -> nr::physics::rts_file_write_int32_10006c70(void*, int) */
.globl _Z14fileWriteInt32P8PapyFilel
.type _Z14fileWriteInt32P8PapyFilel, @function
.p2align 4
_Z14fileWriteInt32P8PapyFilel:
    jmp _ZN2nr7physics29rts_file_write_int32_10006c70EPvi@PLT
.size _Z14fileWriteInt32P8PapyFilel, .-_Z14fileWriteInt32P8PapyFilel
/* piffStartChunk(PapyFile*, piffChunk*, unsigned long, unsigned long) -> nr::physics::rts_piff_start_1000d3c0(void*, void*, unsigned int, unsigned int) */
.globl _Z14piffStartChunkP8PapyFileP9piffChunkmm
.type _Z14piffStartChunkP8PapyFileP9piffChunkmm, @function
.p2align 4
_Z14piffStartChunkP8PapyFileP9piffChunkmm:
    jmp _ZN2nr7physics23rts_piff_start_1000d3c0EPvS1_jj@PLT
.size _Z14piffStartChunkP8PapyFileP9piffChunkmm, .-_Z14piffStartChunkP8PapyFileP9piffChunkmm
/* piffWriteChunk(PapyFile*, unsigned long, unsigned long, long, void*) -> nr::physics::rts_piff_write_1000d460(void*, unsigned int, unsigned int, int, void const*) */
.globl _Z14piffWriteChunkP8PapyFilemmlPv
.type _Z14piffWriteChunkP8PapyFilemmlPv, @function
.p2align 4
_Z14piffWriteChunkP8PapyFilemmlPv:
    jmp _ZN2nr7physics23rts_piff_write_1000d460EPvjjiPKv@PLT
.size _Z14piffWriteChunkP8PapyFilemmlPv, .-_Z14piffWriteChunkP8PapyFilemmlPv
/* fileFlushCaches() -> nr::physics::rts_archive_flush_10006b00() */
.globl _Z15fileFlushCachesv
.type _Z15fileFlushCachesv, @function
.p2align 4
_Z15fileFlushCachesv:
    jmp _ZN2nr7physics26rts_archive_flush_10006b00Ev@PLT
.size _Z15fileFlushCachesv, .-_Z15fileFlushCachesv
/* piffWriteChunkHeader(PapyFile*, unsigned long, unsigned long, long) -> nr::physics::rts_piff_header_1000d370(void*, unsigned int, unsigned int, int) */
.globl _Z20piffWriteChunkHeaderP8PapyFilemml
.type _Z20piffWriteChunkHeaderP8PapyFilemml, @function
.p2align 4
_Z20piffWriteChunkHeaderP8PapyFilemml:
    jmp _ZN2nr7physics24rts_piff_header_1000d370EPvjji@PLT
.size _Z20piffWriteChunkHeaderP8PapyFilemml, .-_Z20piffWriteChunkHeaderP8PapyFilemml
/* fileMkDir(char const*) -> nr::physics::rts_file_mkdir_100061b0(unsigned int) */
.globl _Z9fileMkDirPKc
.type _Z9fileMkDirPKc, @function
.p2align 4
_Z9fileMkDirPKc:
    jmp _ZN2nr7physics23rts_file_mkdir_100061b0Ej@PLT
.size _Z9fileMkDirPKc, .-_Z9fileMkDirPKc
/* nr::physics::PitLaneMap::entry_00536280(int) -> nr::physics::pit_lane_entry_00536280(void*, int) */
.globl _ZN2nr7physics10PitLaneMap14entry_00536280Ei
.type _ZN2nr7physics10PitLaneMap14entry_00536280Ei, @function
.p2align 4
_ZN2nr7physics10PitLaneMap14entry_00536280Ei:
    jmp _ZN2nr7physics23pit_lane_entry_00536280EPvi@PLT
.size _ZN2nr7physics10PitLaneMap14entry_00536280Ei, .-_ZN2nr7physics10PitLaneMap14entry_00536280Ei
/* nr::physics::boundary_words(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj
.type _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj, @function
.p2align 4
_ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj:
    jmp _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff@PLT
.size _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj, .-_ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj
/* nr::physics::track_frame_abi::calculate_track_coordinates_words_005150fa(float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_coordinates_005150fa(float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float, float, unsigned int) */
.globl _ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj
.type _ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj, @function
.p2align 4
_ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj:
    jmp _ZN2nr7physics36calculate_track_coordinates_005150faEPfS1_S1_S1_S1_S1_S1_S1_S1_S1_S1_ffj@PLT
.size _ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj, .-_ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj
/* nr::physics::build_polynomial(void const*, void*) -> nr::physics::build_track_field_005113ba(void const*, void*, float) */
.globl _ZN2nr7physics16build_polynomialEPKvPv
.type _ZN2nr7physics16build_polynomialEPKvPv, @function
.p2align 4
_ZN2nr7physics16build_polynomialEPKvPv:
    jmp _ZN2nr7physics26build_track_field_005113baEPKvPvf@PLT
.size _ZN2nr7physics16build_polynomialEPKvPv, .-_ZN2nr7physics16build_polynomialEPKvPv
/* nr::physics::model_time_00509a20() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _ZN2nr7physics19model_time_00509a20Ev
.type _ZN2nr7physics19model_time_00509a20Ev, @function
.p2align 4
_ZN2nr7physics19model_time_00509a20Ev:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size _ZN2nr7physics19model_time_00509a20Ev, .-_ZN2nr7physics19model_time_00509a20Ev
/* nr::physics::pit_lane_count_00536160(nr::physics::PitLaneMap*) -> nr::physics::PitLaneMap::count_00536160() */
.globl _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
.type _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE, @function
.p2align 4
_ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE:
    jmp _ZN2nr7physics10PitLaneMap14count_00536160Ev@PLT
.size _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE, .-_ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
/* nr::physics::track_segments_intersect_words_005124ea(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_segments_intersect_005124ea(float, float, float, float, float, float, float, float) */
.globl _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
.type _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj, @function
.p2align 4
_ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj:
    jmp _ZN2nr7physics33track_segments_intersect_005124eaEffffffff@PLT
.size _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj, .-_ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
/* nr2003::core::search_abi::wrap_position(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core10search_abi13wrap_positionEj
.type _ZN6nr20034core10search_abi13wrap_positionEj, @function
.p2align 4
_ZN6nr20034core10search_abi13wrap_positionEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core10search_abi13wrap_positionEj, .-_ZN6nr20034core10search_abi13wrap_positionEj
/* nr2003::core::search_abi::adjust_surface(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr2003::server::adjust_track_surface_005139ba(void*, unsigned int, float, float, float, float*, float*) */
.globl _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
.type _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_, @function
.p2align 4
_ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_:
    jmp _ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_@PLT
.size _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_, .-_ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
/* nr2003::core::search_abi::boundary_nonnegative(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.type _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, @function
.p2align 4
_ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    jmp _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff@PLT
.size _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, .-_ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
/* nr2003::core::stop_pair_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _ZN6nr20034core14stop_pair_wrapEjj
.type _ZN6nr20034core14stop_pair_wrapEjj, @function
.p2align 4
_ZN6nr20034core14stop_pair_wrapEjj:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size _ZN6nr20034core14stop_pair_wrapEjj, .-_ZN6nr20034core14stop_pair_wrapEjj
/* nr2003::core::pit_stall_random(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _ZN6nr20034core16pit_stall_randomEj
.type _ZN6nr20034core16pit_stall_randomEj, @function
.p2align 4
_ZN6nr20034core16pit_stall_randomEj:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size _ZN6nr20034core16pit_stall_randomEj, .-_ZN6nr20034core16pit_stall_randomEj
/* nr2003::core::stall_signed_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _ZN6nr20034core17stall_signed_wrapEjj
.type _ZN6nr20034core17stall_signed_wrapEjj, @function
.p2align 4
_ZN6nr20034core17stall_signed_wrapEjj:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size _ZN6nr20034core17stall_signed_wrapEjj, .-_ZN6nr20034core17stall_signed_wrapEjj
/* nr2003::core::track_convert_abi::wrap_position(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core17track_convert_abi13wrap_positionEj
.type _ZN6nr20034core17track_convert_abi13wrap_positionEj, @function
.p2align 4
_ZN6nr20034core17track_convert_abi13wrap_positionEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core17track_convert_abi13wrap_positionEj, .-_ZN6nr20034core17track_convert_abi13wrap_positionEj
/* nr2003::core::track_convert_abi::adjust(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr2003::server::adjust_track_surface_005139ba(void*, unsigned int, float, float, float, float*, float*) */
.globl _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
.type _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_, @function
.p2align 4
_ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_:
    jmp _ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_@PLT
.size _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_, .-_ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
/* nr2003::core::track_convert_abi::boundary(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
.type _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj, @function
.p2align 4
_ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj:
    jmp _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff@PLT
.size _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj, .-_ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
/* nr2003::core::SeriesProfileValue::destroy_005cfcd2() -> destroy_single_stream_100134d0 */
.globl _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev
.type _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev, @function
.p2align 4
_ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev:
    jmp destroy_single_stream_100134d0@PLT
.size _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev, .-_ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev
/* nr2003::core::SeriesProfileValue::initialize_005cfcc6(int, char const*, char const*, char const*, int, int) -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl _ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii
.type _ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii, @function
.p2align 4
_ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii:
    jmp _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_@PLT
.size _ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii, .-_ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii
/* nr2003::core::SeriesProfileValue::uninitialize_005cfcc0() -> ProfileValue::Uninitialize() */
.globl _ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev
.type _ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev, @function
.p2align 4
_ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev:
    jmp _ZN12ProfileValue12UninitializeEv@PLT
.size _ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev, .-_ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev
/* nr2003::core::pacing_signed_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _ZN6nr20034core18pacing_signed_wrapEjj
.type _ZN6nr20034core18pacing_signed_wrapEjj, @function
.p2align 4
_ZN6nr20034core18pacing_signed_wrapEjj:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size _ZN6nr20034core18pacing_signed_wrapEjj, .-_ZN6nr20034core18pacing_signed_wrapEjj
/* nr2003::core::stall_forward_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl _ZN6nr20034core18stall_forward_wrapEjj
.type _ZN6nr20034core18stall_forward_wrapEjj, @function
.p2align 4
_ZN6nr20034core18stall_forward_wrapEjj:
    jmp _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj@PLT
.size _ZN6nr20034core18stall_forward_wrapEjj, .-_ZN6nr20034core18stall_forward_wrapEjj
/* nr2003::core::stall_lane_segment(nr::physics::PitLaneMap*, int) -> nr::physics::PitLaneMap::segment_00536260(int) */
.globl _ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi
.type _ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi, @function
.p2align 4
_ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi:
    jmp _ZN2nr7physics10PitLaneMap16segment_00536260Ei@PLT
.size _ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi, .-_ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi
/* nr2003::core::pacing_forward_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl _ZN6nr20034core19pacing_forward_wrapEjj
.type _ZN6nr20034core19pacing_forward_wrapEjj, @function
.p2align 4
_ZN6nr20034core19pacing_forward_wrapEjj:
    jmp _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj@PLT
.size _ZN6nr20034core19pacing_forward_wrapEjj, .-_ZN6nr20034core19pacing_forward_wrapEjj
/* nr2003::core::single_base_destroy(nr2003::core::SeriesProfileValue*) -> destroy_single_stream_100134d0 */
.globl _ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE
.type _ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE, @function
.p2align 4
_ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE:
    jmp destroy_single_stream_100134d0@PLT
.size _ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE, .-_ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE
/* nr2003::core::vehicle_extended_abi::pit_lane_distance_00536210(nr::physics::PitLaneMap*, int) -> nr::physics::pit_lane_distance_00536210(void*, int) */
.globl _ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi
.type _ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi, @function
.p2align 4
_ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi:
    jmp _ZN2nr7physics26pit_lane_distance_00536210EPvi@PLT
.size _ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi, .-_ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi
/* nr2003::core::vehicle_extended_abi::pit_lane_rectangle_words_005368c0(nr::physics::PitLaneMap*, void*, void const*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char*) -> nr::physics::PitLaneMap::rectangle_005368c0(void*, void const*, float, float, float, float, float, unsigned char*) */
.globl _ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh
.type _ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh, @function
.p2align 4
_ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh:
    jmp _ZN2nr7physics10PitLaneMap18rectangle_005368c0EPvPKvfffffPh@PLT
.size _ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh, .-_ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh
/* nr2003::core::vehicle_extended_abi::calculate_track_frame_words_005f5960(void*, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_frame_005f5960(void*, float, float, float) */
.globl _ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj
.type _ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj, @function
.p2align 4
_ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj:
    jmp _ZN2nr7physics30calculate_track_frame_005f5960EPvfff@PLT
.size _ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj, .-_ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj
/* nr2003::core::pit_exit_lane_segment(nr::physics::PitLaneMap*, int) -> nr::physics::PitLaneMap::segment_00536260(int) */
.globl _ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi
.type _ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi, @function
.p2align 4
_ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi:
    jmp _ZN2nr7physics10PitLaneMap16segment_00536260Ei@PLT
.size _ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi, .-_ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi
/* nr2003::core::stall_selection_speed(nr2003::core::TrackPitSelection*) -> nr2003::core::TrackPitSelection::speed_004fff80() */
.globl _ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE
.type _ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE, @function
.p2align 4
_ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE:
    jmp _ZN6nr20034core17TrackPitSelection14speed_004fff80Ev@PLT
.size _ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE, .-_ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE
/* nr2003::core::pit_path_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core22pit_path_wrap_0051700aEj
.type _ZN6nr20034core22pit_path_wrap_0051700aEj, @function
.p2align 4
_ZN6nr20034core22pit_path_wrap_0051700aEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core22pit_path_wrap_0051700aEj, .-_ZN6nr20034core22pit_path_wrap_0051700aEj
/* nr2003::core::random_normal_005f56e0(unsigned int) -> nr2003::core::sample_main_normal(unsigned int) */
.globl _ZN6nr20034core22random_normal_005f56e0Ej
.type _ZN6nr20034core22random_normal_005f56e0Ej, @function
.p2align 4
_ZN6nr20034core22random_normal_005f56e0Ej:
    jmp _ZN6nr20034core18sample_main_normalEj@PLT
.size _ZN6nr20034core22random_normal_005f56e0Ej, .-_ZN6nr20034core22random_normal_005f56e0Ej
/* nr2003::core::single_base_initialize(nr2003::core::SeriesProfileValue*, int, char const*, char const*, char const*, int, int) -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
.type _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii, @function
.p2align 4
_ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii:
    jmp _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_@PLT
.size _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii, .-_ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
/* nr2003::core::pit_exit_selection_speed(nr2003::core::TrackPitSelection*) -> nr2003::core::TrackPitSelection::speed_004fff80() */
.globl _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
.type _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE, @function
.p2align 4
_ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE:
    jmp _ZN6nr20034core17TrackPitSelection14speed_004fff80Ev@PLT
.size _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE, .-_ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
/* nr2003::core::single_base_uninitialize(nr2003::core::SeriesProfileValue*) -> ProfileValue::Uninitialize() */
.globl _ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE
.type _ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE, @function
.p2align 4
_ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE:
    jmp _ZN12ProfileValue12UninitializeEv@PLT
.size _ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE, .-_ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE
/* nr2003::core::main_auxiliary_sample_st0(nr2003::core::VehicleAuxiliarySwitches*, unsigned int, void const*) -> nr2003::core::VehicleAuxiliarySwitches::sample_00520910(unsigned int, void const*) */
.globl _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
.type _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv, @function
.p2align 4
_ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv:
    jmp _ZN6nr20034core24VehicleAuxiliarySwitches15sample_00520910EjPKv@PLT
.size _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv, .-_ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
/* nr2003::core::construct_profile_005cfd02(nr2003::core::SeriesProfileValue*, void*, int, char const*, char const*, char const*, int, int) -> construct_single_stream_10013470 */
.globl _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
.type _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii, @function
.p2align 4
_ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii:
    jmp construct_single_stream_10013470@PLT
.size _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii, .-_ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
/* nr2003::core::main_auxiliary_damage_scale_st0() -> nr::physics::get_damage_scale_00547ec0() */
.globl _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
.type _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev, @function
.p2align 4
_ZN6nr20034core31main_auxiliary_damage_scale_st0Ev:
    jmp _ZN2nr7physics25get_damage_scale_00547ec0Ev@PLT
.size _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev, .-_ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
/* nr2003::menus::compressed_voice_position_004f11e0(nr2003::menus::WaveVoice*) -> nr2003::menus::compressed_voice_position_x87(nr2003::menus::WaveVoice*) */
.globl _ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE
.type _ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE, @function
.p2align 4
_ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE:
    jmp _ZN6nr20035menus29compressed_voice_position_x87EPNS0_9WaveVoiceE@PLT
.size _ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE, .-_ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE
/* nr2003::menus::stereo_22050_16_voice_position_004f1590(nr2003::menus::WaveVoice*) -> nr2003::menus::stereo_voice_position_x87(nr2003::menus::WaveVoice*) */
.globl _ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE
.type _ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE, @function
.p2align 4
_ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE:
    jmp _ZN6nr20035menus25stereo_voice_position_x87EPNS0_9WaveVoiceE@PLT
.size _ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE, .-_ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE
/* nr2003::server::search_abi::adjust_surface(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr2003::server::adjust_track_surface_005139ba(void*, unsigned int, float, float, float, float*, float*) */
.globl _ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_
.type _ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_, @function
.p2align 4
_ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_:
    jmp _ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_@PLT
.size _ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_, .-_ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_
/* nr2003::server::search_abi::boundary_nonnegative(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.type _ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, @function
.p2align 4
_ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    jmp _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff@PLT
.size _ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, .-_ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
/* nr2003::server::draw_detail::mix_curves(unsigned int volatile*, unsigned int volatile*) -> nr2003::server::mix_model_sound_curves_in_frame(unsigned int volatile*, unsigned int volatile*) */
.globl _ZN6nr20036server11draw_detail10mix_curvesEPVjS3_
.type _ZN6nr20036server11draw_detail10mix_curvesEPVjS3_, @function
.p2align 4
_ZN6nr20036server11draw_detail10mix_curvesEPVjS3_:
    jmp _ZN6nr20036server31mix_model_sound_curves_in_frameEPVjS2_@PLT
.size _ZN6nr20036server11draw_detail10mix_curvesEPVjS3_, .-_ZN6nr20036server11draw_detail10mix_curvesEPVjS3_
/* nr2003::server::draw_detail::attenuation(unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::model_track_attenuation_callback_005645e0(unsigned int, unsigned int, unsigned int, unsigned int) */
.globl _ZN6nr20036server11draw_detail11attenuationEjjjj
.type _ZN6nr20036server11draw_detail11attenuationEjjjj, @function
.p2align 4
_ZN6nr20036server11draw_detail11attenuationEjjjj:
    jmp _ZN6nr20036server41model_track_attenuation_callback_005645e0Ejjjj@PLT
.size _ZN6nr20036server11draw_detail11attenuationEjjjj, .-_ZN6nr20036server11draw_detail11attenuationEjjjj
/* nr2003::server::draw_detail::random_sample(unsigned int) -> nr2003::core::server_random_uniform_005f51c0(unsigned int) */
.globl _ZN6nr20036server11draw_detail13random_sampleEj
.type _ZN6nr20036server11draw_detail13random_sampleEj, @function
.p2align 4
_ZN6nr20036server11draw_detail13random_sampleEj:
    jmp _ZN6nr20034core30server_random_uniform_005f51c0Ej@PLT
.size _ZN6nr20036server11draw_detail13random_sampleEj, .-_ZN6nr20036server11draw_detail13random_sampleEj
/* nr2003::server::draw_detail::sample_attenuation(void*, long double (*)(unsigned int, unsigned int, unsigned int, unsigned int)) -> nr2003::server::sample_model_track_attenuation_0051609a(void*, long double (*)(unsigned int, unsigned int, unsigned int, unsigned int)) */
.globl _ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE
.type _ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE, @function
.p2align 4
_ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE:
    jmp _ZN6nr20036server39sample_model_track_attenuation_0051609aEPvPFejjjjE@PLT
.size _ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE, .-_ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE
/* nr2003::server::ServerResults::race_clock_00539180() -> server_results_race_clock_00539180_impl */
.globl _ZN6nr20036server13ServerResults19race_clock_00539180Ev
.type _ZN6nr20036server13ServerResults19race_clock_00539180Ev, @function
.p2align 4
_ZN6nr20036server13ServerResults19race_clock_00539180Ev:
    jmp server_results_race_clock_00539180_impl@PLT
.size _ZN6nr20036server13ServerResults19race_clock_00539180Ev, .-_ZN6nr20036server13ServerResults19race_clock_00539180Ev
/* nr2003::server::ServerResults::session_seconds_00539170() -> server_results_session_seconds_00539170_impl */
.globl _ZN6nr20036server13ServerResults24session_seconds_00539170Ev
.type _ZN6nr20036server13ServerResults24session_seconds_00539170Ev, @function
.p2align 4
_ZN6nr20036server13ServerResults24session_seconds_00539170Ev:
    jmp server_results_session_seconds_00539170_impl@PLT
.size _ZN6nr20036server13ServerResults24session_seconds_00539170Ev, .-_ZN6nr20036server13ServerResults24session_seconds_00539170Ev
/* nr2003::server::boundary_words(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj
.type _ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj, @function
.p2align 4
_ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj:
    jmp _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff@PLT
.size _ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj, .-_ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj
/* nr2003::server::track_convert_abi::adjust(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr2003::server::adjust_track_surface_005139ba(void*, unsigned int, float, float, float, float*, float*) */
.globl _ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_
.type _ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_, @function
.p2align 4
_ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_:
    jmp _ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_@PLT
.size _ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_, .-_ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_
/* nr2003::server::track_convert_abi::boundary(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::server::track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj
.type _ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj, @function
.p2align 4
_ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj:
    jmp _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff@PLT
.size _ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj, .-_ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj
/* nr2003::server::destroy_profile_base(nr2003::core::SeriesProfileValue*) -> destroy_single_stream_100134d0 */
.globl _ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE
.type _ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE, @function
.p2align 4
_ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE:
    jmp destroy_single_stream_100134d0@PLT
.size _ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE, .-_ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE
/* nr2003::server::AuxiliarySetupWeights::set_weight_004f7530(unsigned int, unsigned int, unsigned int) -> nr2003::server::set_weight_body_004f7530(nr2003::server::AuxiliarySetupWeights*, unsigned int, unsigned int, unsigned int) */
.globl _ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj
.type _ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj, @function
.p2align 4
_ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj:
    jmp _ZN6nr20036server24set_weight_body_004f7530EPNS0_21AuxiliarySetupWeightsEjjj@PLT
.size _ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj, .-_ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj
/* nr2003::server::garage_random_uniform(unsigned int) -> nr2003::core::server_random_uniform_005f51c0(unsigned int) */
.globl _ZN6nr20036server21garage_random_uniformEj
.type _ZN6nr20036server21garage_random_uniformEj, @function
.p2align 4
_ZN6nr20036server21garage_random_uniformEj:
    jmp _ZN6nr20034core30server_random_uniform_005f51c0Ej@PLT
.size _ZN6nr20036server21garage_random_uniformEj, .-_ZN6nr20036server21garage_random_uniformEj
/* nr2003::server::read_track_length_st0() -> nr2003::server::track_length_0051692a() */
.globl _ZN6nr20036server21read_track_length_st0Ev
.type _ZN6nr20036server21read_track_length_st0Ev, @function
.p2align 4
_ZN6nr20036server21read_track_length_st0Ev:
    jmp _ZN6nr20036server21track_length_0051692aEv@PLT
.size _ZN6nr20036server21read_track_length_st0Ev, .-_ZN6nr20036server21read_track_length_st0Ev
/* nr2003::server::initialize_segment_words(void const*, unsigned int, int) -> nr2003::server::initialize_segment_st0(void const*, unsigned int, int) */
.globl _ZN6nr20036server24initialize_segment_wordsEPKvji
.type _ZN6nr20036server24initialize_segment_wordsEPKvji, @function
.p2align 4
_ZN6nr20036server24initialize_segment_wordsEPKvji:
    jmp _ZN6nr20036server22initialize_segment_st0EPKvji@PLT
.size _ZN6nr20036server24initialize_segment_wordsEPKvji, .-_ZN6nr20036server24initialize_segment_wordsEPKvji
/* nr2003::server::penalty_track_length_st0() -> nr2003::server::track_length_0051692a() */
.globl _ZN6nr20036server24penalty_track_length_st0Ev
.type _ZN6nr20036server24penalty_track_length_st0Ev, @function
.p2align 4
_ZN6nr20036server24penalty_track_length_st0Ev:
    jmp _ZN6nr20036server21track_length_0051692aEv@PLT
.size _ZN6nr20036server24penalty_track_length_st0Ev, .-_ZN6nr20036server24penalty_track_length_st0Ev
/* nr2003::server::mechanical_random_uniform(unsigned int) -> nr2003::core::server_random_uniform_005f51c0(unsigned int) */
.globl _ZN6nr20036server25mechanical_random_uniformEj
.type _ZN6nr20036server25mechanical_random_uniformEj, @function
.p2align 4
_ZN6nr20036server25mechanical_random_uniformEj:
    jmp _ZN6nr20034core30server_random_uniform_005f51c0Ej@PLT
.size _ZN6nr20036server25mechanical_random_uniformEj, .-_ZN6nr20036server25mechanical_random_uniformEj
/* nr2003::server::build_surface_sample_words(void*, void const*, unsigned int, unsigned int, int) -> nr2003::server::build_surface_sample_values_0050fc10(void*, void const*, float, float, int) */
.globl _ZN6nr20036server26build_surface_sample_wordsEPvPKvjji
.type _ZN6nr20036server26build_surface_sample_wordsEPvPKvjji, @function
.p2align 4
_ZN6nr20036server26build_surface_sample_wordsEPvPKvjji:
    jmp _ZN6nr20036server36build_surface_sample_values_0050fc10EPvPKvffi@PLT
.size _ZN6nr20036server26build_surface_sample_wordsEPvPKvjji, .-_ZN6nr20036server26build_surface_sample_wordsEPvPKvjji
/* nr2003::server::construct_autochat_profile(nr2003::core::BoundedStringProfile<80ul>*, int, char const*, char const*, char const*, char*, int, int) -> nr2003::core::construct_80(nr2003::core::BoundedStringProfile<80ul>*, int, char const*, char const*, char const*, char*, int, int) */
.globl _ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii
.type _ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii, @function
.p2align 4
_ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii:
    jmp _ZN6nr20034core12construct_80EPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii@PLT
.size _ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii, .-_ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii
/* nr2003::server::model_frame_height_005513a0(unsigned int) -> nr2003_server_model_frame_height_005513a0_impl */
.globl _ZN6nr20036server27model_frame_height_005513a0Ej
.type _ZN6nr20036server27model_frame_height_005513a0Ej, @function
.p2align 4
_ZN6nr20036server27model_frame_height_005513a0Ej:
    jmp nr2003_server_model_frame_height_005513a0_impl@PLT
.size _ZN6nr20036server27model_frame_height_005513a0Ej, .-_ZN6nr20036server27model_frame_height_005513a0Ej
/* nr2003::server::model_frame_motion_00551460(unsigned int) -> nr2003_server_model_frame_motion_00551460_impl */
.globl _ZN6nr20036server27model_frame_motion_00551460Ej
.type _ZN6nr20036server27model_frame_motion_00551460Ej, @function
.p2align 4
_ZN6nr20036server27model_frame_motion_00551460Ej:
    jmp nr2003_server_model_frame_motion_00551460_impl@PLT
.size _ZN6nr20036server27model_frame_motion_00551460Ej, .-_ZN6nr20036server27model_frame_motion_00551460Ej
/* nr2003::server::model_frame_lateral_00551430(unsigned int) -> nr2003_server_model_frame_lateral_00551430_impl */
.globl _ZN6nr20036server28model_frame_lateral_00551430Ej
.type _ZN6nr20036server28model_frame_lateral_00551430Ej, @function
.p2align 4
_ZN6nr20036server28model_frame_lateral_00551430Ej:
    jmp nr2003_server_model_frame_lateral_00551430_impl@PLT
.size _ZN6nr20036server28model_frame_lateral_00551430Ej, .-_ZN6nr20036server28model_frame_lateral_00551430Ej
/* nr2003::server::track_material_auxiliary_0050fbf0(unsigned int) -> nr2003_server_track_material_auxiliary_0050fbf0_impl */
.globl _ZN6nr20036server33track_material_auxiliary_0050fbf0Ej
.type _ZN6nr20036server33track_material_auxiliary_0050fbf0Ej, @function
.p2align 4
_ZN6nr20036server33track_material_auxiliary_0050fbf0Ej:
    jmp nr2003_server_track_material_auxiliary_0050fbf0_impl@PLT
.size _ZN6nr20036server33track_material_auxiliary_0050fbf0Ej, .-_ZN6nr20036server33track_material_auxiliary_0050fbf0Ej
/* nr2003::network::RecordedGridView::cell_time_00543880(unsigned int, unsigned int) -> nr2003::network::grid_abi::cell_time_00543880(nr2003::network::RecordedGridView*, unsigned int, unsigned int) */
.globl _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
.type _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj, @function
.p2align 4
_ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj:
    jmp _ZN6nr20037network8grid_abi18cell_time_00543880EPNS0_16RecordedGridViewEjj@PLT
.size _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj, .-_ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
/* nr2003::network::grid_abi::last_row_words_00543e80(nr2003::network::RecordedGridView*, unsigned int, unsigned int) -> nr2003::network::RecordedGridView::last_row_before_00543e80(double) */
.globl _ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj
.type _ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj, @function
.p2align 4
_ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj:
    jmp _ZN6nr20037network16RecordedGridView24last_row_before_00543e80Ed@PLT
.size _ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj, .-_ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj
/* nr2003::network::grid_abi::gap_to_earliest_00543be0(nr2003::network::RecordedGridView*, unsigned int, unsigned int) -> nr2003::network::RecordedGridView::gap_to_earliest_00543be0(unsigned int, unsigned int) */
.globl _ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj
.type _ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj, @function
.p2align 4
_ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj:
    jmp _ZN6nr20037network16RecordedGridView24gap_to_earliest_00543be0Ejj@PLT
.size _ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj, .-_ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj
/* nr2003::network::grid_abi::row_count_words_00543ec0(nr2003::network::RecordedGridView*, unsigned int, unsigned int) -> nr2003::network::RecordedGridView::row_count_before_00543ec0(double) */
.globl _ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj
.type _ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj, @function
.p2align 4
_ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj:
    jmp _ZN6nr20037network16RecordedGridView25row_count_before_00543ec0Ed@PLT
.size _ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj, .-_ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj
/* nr2003::network::grid_abi::last_column_words_00543f10(nr2003::network::RecordedGridView*, unsigned int, unsigned int, unsigned int) -> nr2003::network::RecordedGridView::last_column_before_00543f10(double, unsigned int) */
.globl _ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj
.type _ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj, @function
.p2align 4
_ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj:
    jmp _ZN6nr20037network16RecordedGridView27last_column_before_00543f10Edj@PLT
.size _ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj, .-_ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj
/* nr2003::network::grid_abi::best_overall_words_00544150(nr2003::network::RecordedGridView*, unsigned int, unsigned int, int*, int*) -> nr2003::network::RecordedGridView::best_overall_before_00544150(double, int*, int*) */
.globl _ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_
.type _ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_, @function
.p2align 4
_ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_:
    jmp _ZN6nr20037network16RecordedGridView28best_overall_before_00544150EdPiS2_@PLT
.size _ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_, .-_ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_
/* nr2003::network::grid_abi::best_interval_words_00544030(nr2003::network::RecordedGridView*, unsigned int, unsigned int, unsigned int, int*, unsigned int) -> nr2003::network::RecordedGridView::best_interval_before_00544030(double, unsigned int, int*, unsigned int) */
.globl _ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij
.type _ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij, @function
.p2align 4
_ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij:
    jmp _ZN6nr20037network16RecordedGridView29best_interval_before_00544030EdjPij@PLT
.size _ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij, .-_ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij
/* nr2003::network::grid_abi::cached_best_overall_00544410(nr2003::network::RecordedGridView*, int*, int*) -> nr2003::network::RecordedGridView::cached_best_overall_00544410(int*, int*) */
.globl _ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_
.type _ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_, @function
.p2align 4
_ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_:
    jmp _ZN6nr20037network16RecordedGridView28cached_best_overall_00544410EPiS2_@PLT
.size _ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_, .-_ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_
/* nr2003::network::grid_abi::cached_best_interval_005443f0(nr2003::network::RecordedGridView*, unsigned int, int*) -> nr2003::network::RecordedGridView::cached_best_interval_005443f0(unsigned int, int*) */
.globl _ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi
.type _ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi, @function
.p2align 4
_ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi:
    jmp _ZN6nr20037network16RecordedGridView29cached_best_interval_005443f0EjPi@PLT
.size _ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi, .-_ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi
/* nr2003::physics::contact_random_uniform(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _ZN6nr20037physics22contact_random_uniformEj
.type _ZN6nr20037physics22contact_random_uniformEj, @function
.p2align 4
_ZN6nr20037physics22contact_random_uniformEj:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size _ZN6nr20037physics22contact_random_uniformEj, .-_ZN6nr20037physics22contact_random_uniformEj
/* buffered_audio_stream_construct -> construct_single_stream_10013470 */
.globl buffered_audio_stream_construct
.type buffered_audio_stream_construct, @function
.p2align 4
buffered_audio_stream_construct:
    jmp construct_single_stream_10013470@PLT
.size buffered_audio_stream_construct, .-buffered_audio_stream_construct
/* buffered_audio_stream_destroy -> destroy_single_stream_100134d0 */
.globl buffered_audio_stream_destroy
.type buffered_audio_stream_destroy, @function
.p2align 4
buffered_audio_stream_destroy:
    jmp destroy_single_stream_100134d0@PLT
.size buffered_audio_stream_destroy, .-buffered_audio_stream_destroy
/* car_profile_load_from_memory_005cf9d4 -> nr::physics::rts_profile_load_from_memory_10010bc0(int, char const*) */
.globl car_profile_load_from_memory_005cf9d4
.type car_profile_load_from_memory_005cf9d4, @function
.p2align 4
car_profile_load_from_memory_005cf9d4:
    jmp _ZN2nr7physics37rts_profile_load_from_memory_10010bc0EiPKc@PLT
.size car_profile_load_from_memory_005cf9d4, .-car_profile_load_from_memory_005cf9d4
/* class_model_rts_file_change_dir -> fileChDir(char const*) */
.globl class_model_rts_file_change_dir
.type class_model_rts_file_change_dir, @function
.p2align 4
class_model_rts_file_change_dir:
    jmp _Z9fileChDirPKc@PLT
.size class_model_rts_file_change_dir, .-class_model_rts_file_change_dir
/* class_model_rts_file_get_home_dir -> fileGetHomeDir() */
.globl class_model_rts_file_get_home_dir
.type class_model_rts_file_get_home_dir, @function
.p2align 4
class_model_rts_file_get_home_dir:
    jmp _Z14fileGetHomeDirv@PLT
.size class_model_rts_file_get_home_dir, .-class_model_rts_file_get_home_dir
/* construct_player_defaults -> construct_single_stream_10013470 */
.globl construct_player_defaults
.type construct_player_defaults, @function
.p2align 4
construct_player_defaults:
    jmp construct_single_stream_10013470@PLT
.size construct_player_defaults, .-construct_player_defaults
/* destroy_player_defaults -> destroy_single_stream_100134d0 */
.globl destroy_player_defaults
.type destroy_player_defaults, @function
.p2align 4
destroy_player_defaults:
    jmp destroy_single_stream_100134d0@PLT
.size destroy_player_defaults, .-destroy_player_defaults
/* nr_cstring_main_equals_16 -> nr_cstring_server_equals_16 */
.globl nr_cstring_main_equals_16
.type nr_cstring_main_equals_16, @function
.p2align 4
nr_cstring_main_equals_16:
    jmp nr_cstring_server_equals_16@PLT
.size nr_cstring_main_equals_16, .-nr_cstring_main_equals_16
/* nr_cstring_main_equals_52 -> nr_cstring_server_equals_52 */
.globl nr_cstring_main_equals_52
.type nr_cstring_main_equals_52, @function
.p2align 4
nr_cstring_main_equals_52:
    jmp nr_cstring_server_equals_52@PLT
.size nr_cstring_main_equals_52, .-nr_cstring_main_equals_52
/* nr_cstring_main_equals_68 -> nr_cstring_server_equals_68 */
.globl nr_cstring_main_equals_68
.type nr_cstring_main_equals_68, @function
.p2align 4
nr_cstring_main_equals_68:
    jmp nr_cstring_server_equals_68@PLT
.size nr_cstring_main_equals_68, .-nr_cstring_main_equals_68
/* nr_cstring_main_initialize_16 -> nr_cstring_server_initialize_16 */
.globl nr_cstring_main_initialize_16
.type nr_cstring_main_initialize_16, @function
.p2align 4
nr_cstring_main_initialize_16:
    jmp nr_cstring_server_initialize_16@PLT
.size nr_cstring_main_initialize_16, .-nr_cstring_main_initialize_16
/* nr_cstring_main_initialize_52 -> nr_cstring_server_initialize_52 */
.globl nr_cstring_main_initialize_52
.type nr_cstring_main_initialize_52, @function
.p2align 4
nr_cstring_main_initialize_52:
    jmp nr_cstring_server_initialize_52@PLT
.size nr_cstring_main_initialize_52, .-nr_cstring_main_initialize_52
/* nr_cstring_main_initialize_68 -> nr_cstring_server_initialize_68 */
.globl nr_cstring_main_initialize_68
.type nr_cstring_main_initialize_68, @function
.p2align 4
nr_cstring_main_initialize_68:
    jmp nr_cstring_server_initialize_68@PLT
.size nr_cstring_main_initialize_68, .-nr_cstring_main_initialize_68
/* nr_cstring_main_live_16 -> nr_cstring_server_live_16 */
.globl nr_cstring_main_live_16
.type nr_cstring_main_live_16, @function
.p2align 4
nr_cstring_main_live_16:
    jmp nr_cstring_server_live_16@PLT
.size nr_cstring_main_live_16, .-nr_cstring_main_live_16
/* nr_cstring_main_live_52 -> nr_cstring_server_live_52 */
.globl nr_cstring_main_live_52
.type nr_cstring_main_live_52, @function
.p2align 4
nr_cstring_main_live_52:
    jmp nr_cstring_server_live_52@PLT
.size nr_cstring_main_live_52, .-nr_cstring_main_live_52
/* nr_cstring_main_live_68 -> nr_cstring_server_live_68 */
.globl nr_cstring_main_live_68
.type nr_cstring_main_live_68, @function
.p2align 4
nr_cstring_main_live_68:
    jmp nr_cstring_server_live_68@PLT
.size nr_cstring_main_live_68, .-nr_cstring_main_live_68
/* nr_cstring_main_parsed_16 -> nr_cstring_server_parsed_16 */
.globl nr_cstring_main_parsed_16
.type nr_cstring_main_parsed_16, @function
.p2align 4
nr_cstring_main_parsed_16:
    jmp nr_cstring_server_parsed_16@PLT
.size nr_cstring_main_parsed_16, .-nr_cstring_main_parsed_16
/* nr_cstring_main_parsed_52 -> nr_cstring_server_parsed_52 */
.globl nr_cstring_main_parsed_52
.type nr_cstring_main_parsed_52, @function
.p2align 4
nr_cstring_main_parsed_52:
    jmp nr_cstring_server_parsed_52@PLT
.size nr_cstring_main_parsed_52, .-nr_cstring_main_parsed_52
/* nr_cstring_main_parsed_68 -> nr_cstring_server_parsed_68 */
.globl nr_cstring_main_parsed_68
.type nr_cstring_main_parsed_68, @function
.p2align 4
nr_cstring_main_parsed_68:
    jmp nr_cstring_server_parsed_68@PLT
.size nr_cstring_main_parsed_68, .-nr_cstring_main_parsed_68
/* nr_cstring_main_reset_16 -> nr_cstring_server_reset_16 */
.globl nr_cstring_main_reset_16
.type nr_cstring_main_reset_16, @function
.p2align 4
nr_cstring_main_reset_16:
    jmp nr_cstring_server_reset_16@PLT
.size nr_cstring_main_reset_16, .-nr_cstring_main_reset_16
/* nr_cstring_main_reset_52 -> nr_cstring_server_reset_52 */
.globl nr_cstring_main_reset_52
.type nr_cstring_main_reset_52, @function
.p2align 4
nr_cstring_main_reset_52:
    jmp nr_cstring_server_reset_52@PLT
.size nr_cstring_main_reset_52, .-nr_cstring_main_reset_52
/* nr_cstring_main_reset_68 -> nr_cstring_server_reset_68 */
.globl nr_cstring_main_reset_68
.type nr_cstring_main_reset_68, @function
.p2align 4
nr_cstring_main_reset_68:
    jmp nr_cstring_server_reset_68@PLT
.size nr_cstring_main_reset_68, .-nr_cstring_main_reset_68
/* nr_cstring_main_restore_16 -> nr_cstring_server_restore_16 */
.globl nr_cstring_main_restore_16
.type nr_cstring_main_restore_16, @function
.p2align 4
nr_cstring_main_restore_16:
    jmp nr_cstring_server_restore_16@PLT
.size nr_cstring_main_restore_16, .-nr_cstring_main_restore_16
/* nr_cstring_main_restore_52 -> nr_cstring_server_restore_52 */
.globl nr_cstring_main_restore_52
.type nr_cstring_main_restore_52, @function
.p2align 4
nr_cstring_main_restore_52:
    jmp nr_cstring_server_restore_52@PLT
.size nr_cstring_main_restore_52, .-nr_cstring_main_restore_52
/* nr_cstring_main_restore_68 -> nr_cstring_server_restore_68 */
.globl nr_cstring_main_restore_68
.type nr_cstring_main_restore_68, @function
.p2align 4
nr_cstring_main_restore_68:
    jmp nr_cstring_server_restore_68@PLT
.size nr_cstring_main_restore_68, .-nr_cstring_main_restore_68
/* nr_cstring_main_saved_16 -> nr_cstring_server_saved_16 */
.globl nr_cstring_main_saved_16
.type nr_cstring_main_saved_16, @function
.p2align 4
nr_cstring_main_saved_16:
    jmp nr_cstring_server_saved_16@PLT
.size nr_cstring_main_saved_16, .-nr_cstring_main_saved_16
/* nr_cstring_main_saved_52 -> nr_cstring_server_saved_52 */
.globl nr_cstring_main_saved_52
.type nr_cstring_main_saved_52, @function
.p2align 4
nr_cstring_main_saved_52:
    jmp nr_cstring_server_saved_52@PLT
.size nr_cstring_main_saved_52, .-nr_cstring_main_saved_52
/* nr_cstring_main_saved_68 -> nr_cstring_server_saved_68 */
.globl nr_cstring_main_saved_68
.type nr_cstring_main_saved_68, @function
.p2align 4
nr_cstring_main_saved_68:
    jmp nr_cstring_server_saved_68@PLT
.size nr_cstring_main_saved_68, .-nr_cstring_main_saved_68
/* nr_cstring_main_set_16 -> nr_cstring_server_set_16 */
.globl nr_cstring_main_set_16
.type nr_cstring_main_set_16, @function
.p2align 4
nr_cstring_main_set_16:
    jmp nr_cstring_server_set_16@PLT
.size nr_cstring_main_set_16, .-nr_cstring_main_set_16
/* nr_cstring_main_set_52 -> nr_cstring_server_set_52 */
.globl nr_cstring_main_set_52
.type nr_cstring_main_set_52, @function
.p2align 4
nr_cstring_main_set_52:
    jmp nr_cstring_server_set_52@PLT
.size nr_cstring_main_set_52, .-nr_cstring_main_set_52
/* nr_cstring_main_set_68 -> nr_cstring_server_set_68 */
.globl nr_cstring_main_set_68
.type nr_cstring_main_set_68, @function
.p2align 4
nr_cstring_main_set_68:
    jmp nr_cstring_server_set_68@PLT
.size nr_cstring_main_set_68, .-nr_cstring_main_set_68
/* pit_motion_capture_abi -> nr2003::server::CrashFrameAuxiliary::capture_0059fdc0(unsigned int, void const*, unsigned int, unsigned int) */
.globl pit_motion_capture_abi
.type pit_motion_capture_abi, @function
.p2align 4
pit_motion_capture_abi:
    jmp _ZN6nr20036server19CrashFrameAuxiliary16capture_0059fdc0EjPKvjj@PLT
.size pit_motion_capture_abi, .-pit_motion_capture_abi
/* reflap_rts_file_change_dir -> fileChDir(char const*) */
.globl reflap_rts_file_change_dir
.type reflap_rts_file_change_dir, @function
.p2align 4
reflap_rts_file_change_dir:
    jmp _Z9fileChDirPKc@PLT
.size reflap_rts_file_change_dir, .-reflap_rts_file_change_dir
/* reflap_rts_file_close -> fileClose(PapyFile*) */
.globl reflap_rts_file_close
.type reflap_rts_file_close, @function
.p2align 4
reflap_rts_file_close:
    jmp _Z9fileCloseP8PapyFile@PLT
.size reflap_rts_file_close, .-reflap_rts_file_close
/* reflap_rts_file_create -> nr::physics::rts_archive_create_report_10005c60(void**, char const*) */
.globl reflap_rts_file_create
.type reflap_rts_file_create, @function
.p2align 4
reflap_rts_file_create:
    jmp _ZN2nr7physics34rts_archive_create_report_10005c60EPPvPKc@PLT
.size reflap_rts_file_create, .-reflap_rts_file_create
/* reflap_rts_file_delete -> nr::physics::rts_file_delete_10005d60(unsigned int) */
.globl reflap_rts_file_delete
.type reflap_rts_file_delete, @function
.p2align 4
reflap_rts_file_delete:
    jmp _ZN2nr7physics24rts_file_delete_10005d60Ej@PLT
.size reflap_rts_file_delete, .-reflap_rts_file_delete
/* reflap_rts_file_exists -> fileExists(char const*) */
.globl reflap_rts_file_exists
.type reflap_rts_file_exists, @function
.p2align 4
reflap_rts_file_exists:
    jmp _Z10fileExistsPKc@PLT
.size reflap_rts_file_exists, .-reflap_rts_file_exists
/* reflap_rts_file_get_home_dir -> fileGetHomeDir() */
.globl reflap_rts_file_get_home_dir
.type reflap_rts_file_get_home_dir, @function
.p2align 4
reflap_rts_file_get_home_dir:
    jmp _Z14fileGetHomeDirv@PLT
.size reflap_rts_file_get_home_dir, .-reflap_rts_file_get_home_dir
/* reflap_rts_file_write -> fileWrite(PapyFile*, void const*, unsigned long) */
.globl reflap_rts_file_write
.type reflap_rts_file_write, @function
.p2align 4
reflap_rts_file_write:
    jmp _Z9fileWriteP8PapyFilePKvm@PLT
.size reflap_rts_file_write, .-reflap_rts_file_write
/* reflap_rts_file_write_int32 -> nr::physics::rts_file_write_int32_10006c70(void*, int) */
.globl reflap_rts_file_write_int32
.type reflap_rts_file_write_int32, @function
.p2align 4
reflap_rts_file_write_int32:
    jmp _ZN2nr7physics29rts_file_write_int32_10006c70EPvi@PLT
.size reflap_rts_file_write_int32, .-reflap_rts_file_write_int32
/* renderer_callback_release_005cfa22 -> PersistentObject::release(PersistentObject*) */
.globl renderer_callback_release_005cfa22
.type renderer_callback_release_005cfa22, @function
.p2align 4
renderer_callback_release_005cfa22:
    jmp _ZN16PersistentObject7releaseEPS_@PLT
.size renderer_callback_release_005cfa22, .-renderer_callback_release_005cfa22
/* server_apply_summary_grid_words -> nr2003::server::apply_summary_grid_entry_00543240(nr2003::network::RecordedGridView*, void*, int, int, double, unsigned int, unsigned int, unsigned int, unsigned int) */
.globl server_apply_summary_grid_words
.type server_apply_summary_grid_words, @function
.p2align 4
server_apply_summary_grid_words:
    jmp _ZN6nr20036server33apply_summary_grid_entry_00543240EPNS_7network16RecordedGridViewEPviidjjjj@PLT
.size server_apply_summary_grid_words, .-server_apply_summary_grid_words
/* server_construct_profile_005cf812 -> construct_single_stream_10013470 */
.globl server_construct_profile_005cf812
.type server_construct_profile_005cf812, @function
.p2align 4
server_construct_profile_005cf812:
    jmp construct_single_stream_10013470@PLT
.size server_construct_profile_005cf812, .-server_construct_profile_005cf812
/* server_get_active_window_import -> GetActiveWindow() */
.globl server_get_active_window_import
.type server_get_active_window_import, @function
.p2align 4
server_get_active_window_import:
    jmp _Z15GetActiveWindowv@PLT
.size server_get_active_window_import, .-server_get_active_window_import
/* server_get_desktop_window_import -> GetDesktopWindow() */
.globl server_get_desktop_window_import
.type server_get_desktop_window_import, @function
.p2align 4
server_get_desktop_window_import:
    jmp _Z16GetDesktopWindowv@PLT
.size server_get_desktop_window_import, .-server_get_desktop_window_import
/* server_get_parent_import -> GetParent(void*) */
.globl server_get_parent_import
.type server_get_parent_import, @function
.p2align 4
server_get_parent_import:
    jmp _Z9GetParentPv@PLT
.size server_get_parent_import, .-server_get_parent_import
/* server_get_window_rect_import -> GetWindowRect(void*, RECT*) */
.globl server_get_window_rect_import
.type server_get_window_rect_import, @function
.p2align 4
server_get_window_rect_import:
    jmp _Z13GetWindowRectPvP4RECT@PLT
.size server_get_window_rect_import, .-server_get_window_rect_import
/* server_pcm_rts_mem_free -> _memFree(void*) */
.globl server_pcm_rts_mem_free
.type server_pcm_rts_mem_free, @function
.p2align 4
server_pcm_rts_mem_free:
    jmp _Z8_memFreePv@PLT
.size server_pcm_rts_mem_free, .-server_pcm_rts_mem_free
/* server_product_version_006e8670 -> productVersionString() */
.globl server_product_version_006e8670
.type server_product_version_006e8670, @function
.p2align 4
server_product_version_006e8670:
    jmp _Z20productVersionStringv@PLT
.size server_product_version_006e8670, .-server_product_version_006e8670
/* server_read_lane_race_flags -> nr2003::server::read_lane_race_flags_0053d100(nr2003::server::StartupTrackRules const*, unsigned char*, unsigned int) */
.globl server_read_lane_race_flags
.type server_read_lane_race_flags, @function
.p2align 4
server_read_lane_race_flags:
    jmp _ZN6nr20036server29read_lane_race_flags_0053d100EPKNS0_17StartupTrackRulesEPhj@PLT
.size server_read_lane_race_flags, .-server_read_lane_race_flags
/* server_remaining_lap_count -> nr2003::server::lap_count_00543ed0(nr2003::server::StartupLapRecords const*, int) */
.globl server_remaining_lap_count
.type server_remaining_lap_count, @function
.p2align 4
server_remaining_lap_count:
    jmp _ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi@PLT
.size server_remaining_lap_count, .-server_remaining_lap_count
/* server_restore_profile_defaults_005cf8fc -> nr::physics::rts_restore_profile_defaults_10010ee0(int) */
.globl server_restore_profile_defaults_005cf8fc
.type server_restore_profile_defaults_005cf8fc, @function
.p2align 4
server_restore_profile_defaults_005cf8fc:
    jmp _ZN2nr7physics37rts_restore_profile_defaults_10010ee0Ei@PLT
.size server_restore_profile_defaults_005cf8fc, .-server_restore_profile_defaults_005cf8fc
/* server_result_lap_count -> nr2003::server::lap_count_00543ed0(nr2003::server::StartupLapRecords const*, int) */
.globl server_result_lap_count
.type server_result_lap_count, @function
.p2align 4
server_result_lap_count:
    jmp _ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi@PLT
.size server_result_lap_count, .-server_result_lap_count
/* server_result_test_slow_range -> nr2003::server::test_slow_range_00536470(nr2003::server::TrackRangeDirectory*, void const*, int) */
.globl server_result_test_slow_range
.type server_result_test_slow_range, @function
.p2align 4
server_result_test_slow_range:
    jmp _ZN6nr20036server24test_slow_range_00536470EPNS0_19TrackRangeDirectoryEPKvi@PLT
.size server_result_test_slow_range, .-server_result_test_slow_range
/* server_season_destroy_005cf7e2 -> destroy_single_stream_100134d0 */
.globl server_season_destroy_005cf7e2
.type server_season_destroy_005cf7e2, @function
.p2align 4
server_season_destroy_005cf7e2:
    jmp destroy_single_stream_100134d0@PLT
.size server_season_destroy_005cf7e2, .-server_season_destroy_005cf7e2
/* server_season_initialize_005cf7d6 -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl server_season_initialize_005cf7d6
.type server_season_initialize_005cf7d6, @function
.p2align 4
server_season_initialize_005cf7d6:
    jmp _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_@PLT
.size server_season_initialize_005cf7d6, .-server_season_initialize_005cf7d6
/* server_season_uninitialize_005cf7d0 -> ProfileValue::Uninitialize() */
.globl server_season_uninitialize_005cf7d0
.type server_season_uninitialize_005cf7d0, @function
.p2align 4
server_season_uninitialize_005cf7d0:
    jmp _ZN12ProfileValue12UninitializeEv@PLT
.size server_season_uninitialize_005cf7d0, .-server_season_uninitialize_005cf7d0
/* server_set_window_pos_import -> SetWindowPos(void*, void*, int, int, int, int, unsigned int) */
.globl server_set_window_pos_import
.type server_set_window_pos_import, @function
.p2align 4
server_set_window_pos_import:
    jmp _Z12SetWindowPosPvS_iiiij@PLT
.size server_set_window_pos_import, .-server_set_window_pos_import
/* server_show_window_import -> ShowWindow(void*, int) */
.globl server_show_window_import
.type server_show_window_import, @function
.p2align 4
server_show_window_import:
    jmp _Z10ShowWindowPvi@PLT
.size server_show_window_import, .-server_show_window_import
/* server_stream_construct_006e862c -> construct_single_stream_10013470 */
.globl server_stream_construct_006e862c
.type server_stream_construct_006e862c, @function
.p2align 4
server_stream_construct_006e862c:
    jmp construct_single_stream_10013470@PLT
.size server_stream_construct_006e862c, .-server_stream_construct_006e862c
/* server_stream_destroy_006e8628 -> destroy_single_stream_100134d0 */
.globl server_stream_destroy_006e8628
.type server_stream_destroy_006e8628, @function
.p2align 4
server_stream_destroy_006e8628:
    jmp destroy_single_stream_100134d0@PLT
.size server_stream_destroy_006e8628, .-server_stream_destroy_006e8628
/* server_update_window_import -> UpdateWindow(void*) */
.globl server_update_window_import
.type server_update_window_import, @function
.p2align 4
server_update_window_import:
    jmp _Z12UpdateWindowPv@PLT
.size server_update_window_import, .-server_update_window_import
/* server_window_address_006e8544 -> rtsGetHandle() */
.globl server_window_address_006e8544
.type server_window_address_006e8544, @function
.p2align 4
server_window_address_006e8544:
    jmp _Z12rtsGetHandlev@PLT
.size server_window_address_006e8544, .-server_window_address_006e8544
/* server_windows_version_006e8534 -> versionGetWindowsVersion() */
.globl server_windows_version_006e8534
.type server_windows_version_006e8534, @function
.p2align 4
server_windows_version_006e8534:
    jmp _Z24versionGetWindowsVersionv@PLT
.size server_windows_version_006e8534, .-server_windows_version_006e8534
/* state_read_track_range_00536170 -> nr2003::server::test_track_range_00536170(nr2003::server::TrackRangeDirectory*, void const*, int, void*) */
.globl state_read_track_range_00536170
.type state_read_track_range_00536170, @function
.p2align 4
state_read_track_range_00536170:
    jmp _ZN6nr20036server25test_track_range_00536170EPNS0_19TrackRangeDirectoryEPKviPv@PLT
.size state_read_track_range_00536170, .-state_read_track_range_00536170
/* vs_raw_0040ecf0 -> nr::physics::track_model_group_count_0040ecf0() */
.globl vs_raw_0040ecf0
.type vs_raw_0040ecf0, @function
.p2align 4
vs_raw_0040ecf0:
    jmp _ZN2nr7physics32track_model_group_count_0040ecf0Ev@PLT
.size vs_raw_0040ecf0, .-vs_raw_0040ecf0
/* vs_raw_00410a90 -> nr2003::server::interpolate_track_path_front_00410a90(void const*, float) */
.globl vs_raw_00410a90
.type vs_raw_00410a90, @function
.p2align 4
vs_raw_00410a90:
    jmp _ZN6nr20036server37interpolate_track_path_front_00410a90EPKvf@PLT
.size vs_raw_00410a90, .-vs_raw_00410a90
/* vs_raw_00410ae0 -> nr2003::server::interpolate_track_path_rear_00410ae0(void const*, float) */
.globl vs_raw_00410ae0
.type vs_raw_00410ae0, @function
.p2align 4
vs_raw_00410ae0:
    jmp _ZN6nr20036server36interpolate_track_path_rear_00410ae0EPKvf@PLT
.size vs_raw_00410ae0, .-vs_raw_00410ae0
/* vs_raw_00413e20 -> nr2003::server::get_track_model_rules_00413e20() */
.globl vs_raw_00413e20
.type vs_raw_00413e20, @function
.p2align 4
vs_raw_00413e20:
    jmp _ZN6nr20036server30get_track_model_rules_00413e20Ev@PLT
.size vs_raw_00413e20, .-vs_raw_00413e20
/* vs_raw_00415210 -> nr2003::core::track_session_rules_00415210() */
.globl vs_raw_00415210
.type vs_raw_00415210, @function
.p2align 4
vs_raw_00415210:
    jmp _ZN6nr20034core28track_session_rules_00415210Ev@PLT
.size vs_raw_00415210, .-vs_raw_00415210
/* vs_raw_00415a30 -> nr2003::server::StageTrackRules::restrict_lap_count_00415a30(unsigned int) */
.globl vs_raw_00415a30
.type vs_raw_00415a30, @function
.p2align 4
vs_raw_00415a30:
    jmp _ZN6nr20036server15StageTrackRules27restrict_lap_count_00415a30Ej@PLT
.size vs_raw_00415a30, .-vs_raw_00415a30
/* vs_raw_00417fc0 -> nr2003::core::TrackSessionRules::mode_00417fc0() */
.globl vs_raw_00417fc0
.type vs_raw_00417fc0, @function
.p2align 4
vs_raw_00417fc0:
    jmp _ZN6nr20034core17TrackSessionRules13mode_00417fc0Ev@PLT
.size vs_raw_00417fc0, .-vs_raw_00417fc0
/* vs_raw_00434780 -> nr2003::server::activate_session_model_00434780(unsigned int, unsigned char) */
.globl vs_raw_00434780
.type vs_raw_00434780, @function
.p2align 4
vs_raw_00434780:
    jmp _ZN6nr20036server31activate_session_model_00434780Ejh@PLT
.size vs_raw_00434780, .-vs_raw_00434780
/* vs_raw_004fabc0 -> nr2003::core::write_game_server_report_004fabc0(unsigned long, char const*) */
.globl vs_raw_004fabc0
.type vs_raw_004fabc0, @function
.p2align 4
vs_raw_004fabc0:
    jmp _ZN6nr20034core33write_game_server_report_004fabc0EmPKc@PLT
.size vs_raw_004fabc0, .-vs_raw_004fabc0
/* vs_raw_004fff50 -> nr::physics::pit_lane_record_004fff50(int) */
.globl vs_raw_004fff50
.type vs_raw_004fff50, @function
.p2align 4
vs_raw_004fff50:
    jmp _ZN2nr7physics24pit_lane_record_004fff50Ei@PLT
.size vs_raw_004fff50, .-vs_raw_004fff50
/* vs_raw_004fff80 -> nr2003::server::pit_lane_speed_004ffa90(unsigned char*) */
.globl vs_raw_004fff80
.type vs_raw_004fff80, @function
.p2align 4
vs_raw_004fff80:
    jmp _ZN6nr20036server23pit_lane_speed_004ffa90EPh@PLT
.size vs_raw_004fff80, .-vs_raw_004fff80
/* vs_raw_004fffa0 -> nr2003::server::pit_lane_flag_004ffab0(unsigned char*) */
.globl vs_raw_004fffa0
.type vs_raw_004fffa0, @function
.p2align 4
vs_raw_004fffa0:
    jmp _ZN6nr20036server22pit_lane_flag_004ffab0EPh@PLT
.size vs_raw_004fffa0, .-vs_raw_004fffa0
/* vs_raw_005099b0 -> nr2003::server::race_mode_005094c0() */
.globl vs_raw_005099b0
.type vs_raw_005099b0, @function
.p2align 4
vs_raw_005099b0:
    jmp _ZN6nr20036server18race_mode_005094c0Ev@PLT
.size vs_raw_005099b0, .-vs_raw_005099b0
/* vs_raw_00509a20 -> nr2003::server::race_clock_00509530() */
.globl vs_raw_00509a20
.type vs_raw_00509a20, @function
.p2align 4
vs_raw_00509a20:
    jmp _ZN6nr20036server19race_clock_00509530Ev@PLT
.size vs_raw_00509a20, .-vs_raw_00509a20
/* vs_raw_00509b60 -> nr2003::server::game_server_model_mode_00509670(int) */
.globl vs_raw_00509b60
.type vs_raw_00509b60, @function
.p2align 4
vs_raw_00509b60:
    jmp _ZN6nr20036server31game_server_model_mode_00509670Ei@PLT
.size vs_raw_00509b60, .-vs_raw_00509b60
/* vs_raw_0050a170 -> nr2003::server::evaluate_track_path_drag_00509c80(float) */
.globl vs_raw_0050a170
.type vs_raw_0050a170, @function
.p2align 4
vs_raw_0050a170:
    jmp _ZN6nr20036server33evaluate_track_path_drag_00509c80Ef@PLT
.size vs_raw_0050a170, .-vs_raw_0050a170
/* vs_raw_0050a1b0 -> nr2003::server::evaluate_track_path_rear_00509cc0(float) */
.globl vs_raw_0050a1b0
.type vs_raw_0050a1b0, @function
.p2align 4
vs_raw_0050a1b0:
    jmp _ZN6nr20036server33evaluate_track_path_rear_00509cc0Ef@PLT
.size vs_raw_0050a1b0, .-vs_raw_0050a1b0
/* vs_raw_0050a1f0 -> nr2003::server::evaluate_track_path_front_00509d00(float) */
.globl vs_raw_0050a1f0
.type vs_raw_0050a1f0, @function
.p2align 4
vs_raw_0050a1f0:
    jmp _ZN6nr20036server34evaluate_track_path_front_00509d00Ef@PLT
.size vs_raw_0050a1f0, .-vs_raw_0050a1f0
/* vs_raw_005100c0 -> nr2003::server::track_material_grip_0050fbd0(unsigned int) */
.globl vs_raw_005100c0
.type vs_raw_005100c0, @function
.p2align 4
vs_raw_005100c0:
    jmp _ZN6nr20036server28track_material_grip_0050fbd0Ej@PLT
.size vs_raw_005100c0, .-vs_raw_005100c0
/* vs_raw_00516d3a -> nr2003::server::track_pair_wrap_0051684a(unsigned int, unsigned int) */
.globl vs_raw_00516d3a
.type vs_raw_00516d3a, @function
.p2align 4
vs_raw_00516d3a:
    jmp _ZN6nr20036server24track_pair_wrap_0051684aEjj@PLT
.size vs_raw_00516d3a, .-vs_raw_00516d3a
/* vs_raw_00516daa -> nr2003::server::track_pair_forward_wrap_005168ba(unsigned int, unsigned int) */
.globl vs_raw_00516daa
.type vs_raw_00516daa, @function
.p2align 4
vs_raw_00516daa:
    jmp _ZN6nr20036server32track_pair_forward_wrap_005168baEjj@PLT
.size vs_raw_00516daa, .-vs_raw_00516daa
/* vs_raw_00516e1a -> nr2003::server::track_length_0051692a() */
.globl vs_raw_00516e1a
.type vs_raw_00516e1a, @function
.p2align 4
vs_raw_00516e1a:
    jmp _ZN6nr20036server21track_length_0051692aEv@PLT
.size vs_raw_00516e1a, .-vs_raw_00516e1a
/* vs_raw_0051700a -> nr2003::server::track_position_wrap_00516b1a(unsigned int) */
.globl vs_raw_0051700a
.type vs_raw_0051700a, @function
.p2align 4
vs_raw_0051700a:
    jmp _ZN6nr20036server28track_position_wrap_00516b1aEj@PLT
.size vs_raw_0051700a, .-vs_raw_0051700a
/* vs_raw_0051a870 -> nr2003::core::TrackFrameController::query_0051a870(void*, unsigned int, unsigned int) */
.globl vs_raw_0051a870
.type vs_raw_0051a870, @function
.p2align 4
vs_raw_0051a870:
    jmp _ZN6nr20034core20TrackFrameController14query_0051a870EPvjj@PLT
.size vs_raw_0051a870, .-vs_raw_0051a870
/* vs_raw_0051ce70 -> nr2003::server::update_track_surface_pose_slot_0051c980(void*, unsigned char*) */
.globl vs_raw_0051ce70
.type vs_raw_0051ce70, @function
.p2align 4
vs_raw_0051ce70:
    jmp _ZN6nr20036server39update_track_surface_pose_slot_0051c980EPvPh@PLT
.size vs_raw_0051ce70, .-vs_raw_0051ce70
/* vs_raw_0051ce80 -> nr2003::server::neighbor_priority_0051c990(void*, unsigned char*, unsigned char*) */
.globl vs_raw_0051ce80
.type vs_raw_0051ce80, @function
.p2align 4
vs_raw_0051ce80:
    jmp _ZN6nr20036server26neighbor_priority_0051c990EPvPhS2_@PLT
.size vs_raw_0051ce80, .-vs_raw_0051ce80
/* vs_raw_0051cf70 -> nr2003::server::report_neighbor_0051ca80(void*, unsigned char*, unsigned char*) */
.globl vs_raw_0051cf70
.type vs_raw_0051cf70, @function
.p2align 4
vs_raw_0051cf70:
    jmp _ZN6nr20036server24report_neighbor_0051ca80EPvPhS2_@PLT
.size vs_raw_0051cf70, .-vs_raw_0051cf70
/* vs_raw_0051cfa0 -> nr2003::server::classify_neighbor_0051cab0(void*, unsigned char*, unsigned char*) */
.globl vs_raw_0051cfa0
.type vs_raw_0051cfa0, @function
.p2align 4
vs_raw_0051cfa0:
    jmp _ZN6nr20036server26classify_neighbor_0051cab0EPvPhS2_@PLT
.size vs_raw_0051cfa0, .-vs_raw_0051cfa0
/* vs_raw_0051d080 -> nr2003::server::report_short_neighbor_0051cb90(void*, unsigned char*, unsigned char*) */
.globl vs_raw_0051d080
.type vs_raw_0051d080, @function
.p2align 4
vs_raw_0051d080:
    jmp _ZN6nr20036server30report_short_neighbor_0051cb90EPvPhS2_@PLT
.size vs_raw_0051d080, .-vs_raw_0051d080
/* vs_raw_0051d0d0 -> nr2003::server::report_neighbor_pair_0051cbe0(void*, unsigned char*, unsigned char*) */
.globl vs_raw_0051d0d0
.type vs_raw_0051d0d0, @function
.p2align 4
vs_raw_0051d0d0:
    jmp _ZN6nr20036server29report_neighbor_pair_0051cbe0EPvPhS2_@PLT
.size vs_raw_0051d0d0, .-vs_raw_0051d0d0
/* vs_raw_0051db70 -> nr2003::server::apply_pit_motion_correction_0051d680(unsigned char*) */
.globl vs_raw_0051db70
.type vs_raw_0051db70, @function
.p2align 4
vs_raw_0051db70:
    jmp _ZN6nr20036server36apply_pit_motion_correction_0051d680EPh@PLT
.size vs_raw_0051db70, .-vs_raw_0051db70
/* vs_raw_0051dc10 -> nr2003::server::counter_rotate_pit_car_motion_0051d720(unsigned char*) */
.globl vs_raw_0051dc10
.type vs_raw_0051dc10, @function
.p2align 4
vs_raw_0051dc10:
    jmp _ZN6nr20036server38counter_rotate_pit_car_motion_0051d720EPh@PLT
.size vs_raw_0051dc10, .-vs_raw_0051dc10
/* vs_raw_0051dd90 -> nr2003::server::update_pit_motion_tail_0051d8a0(unsigned char*, unsigned int) */
.globl vs_raw_0051dd90
.type vs_raw_0051dd90, @function
.p2align 4
vs_raw_0051dd90:
    jmp _ZN6nr20036server31update_pit_motion_tail_0051d8a0EPhj@PLT
.size vs_raw_0051dd90, .-vs_raw_0051dd90
/* vs_raw_0051f7f0 -> nr2003::server::dispatch_crash_if_pit_motion_cannot_continue_0051f300(unsigned char*) */
.globl vs_raw_0051f7f0
.type vs_raw_0051f7f0, @function
.p2align 4
vs_raw_0051f7f0:
    jmp _ZN6nr20036server53dispatch_crash_if_pit_motion_cannot_continue_0051f300EPh@PLT
.size vs_raw_0051f7f0, .-vs_raw_0051f7f0
/* vs_raw_0051fe40 -> nr2003::server::activate_switches_0051fe40(void*, void*, unsigned char) */
.globl vs_raw_0051fe40
.type vs_raw_0051fe40, @function
.p2align 4
vs_raw_0051fe40:
    jmp _ZN6nr20036server26activate_switches_0051fe40EPvS1_h@PLT
.size vs_raw_0051fe40, .-vs_raw_0051fe40
/* vs_raw_00520170 -> nr2003::core::VehicleAuxiliarySwitches::update_00520170() */
.globl vs_raw_00520170
.type vs_raw_00520170, @function
.p2align 4
vs_raw_00520170:
    jmp _ZN6nr20034core24VehicleAuxiliarySwitches15update_00520170Ev@PLT
.size vs_raw_00520170, .-vs_raw_00520170
/* vs_raw_00520260 -> nr2003::core::VehicleAuxiliarySwitches::start_00520260() */
.globl vs_raw_00520260
.type vs_raw_00520260, @function
.p2align 4
vs_raw_00520260:
    jmp _ZN6nr20034core24VehicleAuxiliarySwitches14start_00520260Ev@PLT
.size vs_raw_00520260, .-vs_raw_00520260
/* vs_raw_00520a50 -> nr2003::server::auxiliary_switches_active_00520a50(void*) */
.globl vs_raw_00520a50
.type vs_raw_00520a50, @function
.p2align 4
vs_raw_00520a50:
    jmp _ZN6nr20036server34auxiliary_switches_active_00520a50EPv@PLT
.size vs_raw_00520a50, .-vs_raw_00520a50
/* vs_raw_00520e50 -> nr2003::server::any_switch_activity_00520960(void*) */
.globl vs_raw_00520e50
.type vs_raw_00520e50, @function
.p2align 4
vs_raw_00520e50:
    jmp _ZN6nr20036server28any_switch_activity_00520960EPv@PLT
.size vs_raw_00520e50, .-vs_raw_00520e50
/* vs_raw_00520f40 -> nr2003::core::VehicleAuxiliarySwitches::active_00520f40() */
.globl vs_raw_00520f40
.type vs_raw_00520f40, @function
.p2align 4
vs_raw_00520f40:
    jmp _ZN6nr20034core24VehicleAuxiliarySwitches15active_00520f40Ev@PLT
.size vs_raw_00520f40, .-vs_raw_00520f40
/* vs_raw_00520fb0 -> nr2003::server::sum_switch_value_loss_00520ac0(void const*) */
.globl vs_raw_00520fb0
.type vs_raw_00520fb0, @function
.p2align 4
vs_raw_00520fb0:
    jmp _ZN6nr20036server30sum_switch_value_loss_00520ac0EPKv@PLT
.size vs_raw_00520fb0, .-vs_raw_00520fb0
/* vs_raw_005215c0 -> nr2003::core::VehicleAuxiliaryControl::update_contact_flags_005215c0() */
.globl vs_raw_005215c0
.type vs_raw_005215c0, @function
.p2align 4
vs_raw_005215c0:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl29update_contact_flags_005215c0Ev@PLT
.size vs_raw_005215c0, .-vs_raw_005215c0
/* vs_raw_00521950 -> nr2003::core::VehicleAuxiliaryControl::refresh_binding_00521950() */
.globl vs_raw_00521950
.type vs_raw_00521950, @function
.p2align 4
vs_raw_00521950:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl24refresh_binding_00521950Ev@PLT
.size vs_raw_00521950, .-vs_raw_00521950
/* vs_raw_00521bc0 -> nr2003::server::start_garage_auxiliary_005216d0(unsigned char*) */
.globl vs_raw_00521bc0
.type vs_raw_00521bc0, @function
.p2align 4
vs_raw_00521bc0:
    jmp _ZN6nr20036server31start_garage_auxiliary_005216d0EPh@PLT
.size vs_raw_00521bc0, .-vs_raw_00521bc0
/* vs_raw_00521ee0 -> nr2003::core::VehicleAuxiliaryControl::set_enabled_00521ee0(unsigned char) */
.globl vs_raw_00521ee0
.type vs_raw_00521ee0, @function
.p2align 4
vs_raw_00521ee0:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl20set_enabled_00521ee0Eh@PLT
.size vs_raw_00521ee0, .-vs_raw_00521ee0
/* vs_raw_00521fe0 -> nr2003::server::reset_stage_auxiliary_mode_00521af0(void*) */
.globl vs_raw_00521fe0
.type vs_raw_00521fe0, @function
.p2align 4
vs_raw_00521fe0:
    jmp _ZN6nr20036server35reset_stage_auxiliary_mode_00521af0EPv@PLT
.size vs_raw_00521fe0, .-vs_raw_00521fe0
/* vs_raw_00522320 -> nr2003::core::VehicleAuxiliaryControl::finish_mode_00522320() */
.globl vs_raw_00522320
.type vs_raw_00522320, @function
.p2align 4
vs_raw_00522320:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl20finish_mode_00522320Ev@PLT
.size vs_raw_00522320, .-vs_raw_00522320
/* vs_raw_005234b0 -> nr2003::core::VehicleAuxiliaryControl::set_first_005234b0(unsigned char, unsigned char) */
.globl vs_raw_005234b0
.type vs_raw_005234b0, @function
.p2align 4
vs_raw_005234b0:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl18set_first_005234b0Ehh@PLT
.size vs_raw_005234b0, .-vs_raw_005234b0
/* vs_raw_00523520 -> nr2003::core::VehicleAuxiliaryControl::set_second_00523520(unsigned char, unsigned char) */
.globl vs_raw_00523520
.type vs_raw_00523520, @function
.p2align 4
vs_raw_00523520:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl19set_second_00523520Ehh@PLT
.size vs_raw_00523520, .-vs_raw_00523520
/* vs_raw_005237b0 -> nr2003::core::VehicleAuxiliaryControl::activate_005237b0(unsigned char) */
.globl vs_raw_005237b0
.type vs_raw_005237b0, @function
.p2align 4
vs_raw_005237b0:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl17activate_005237b0Eh@PLT
.size vs_raw_005237b0, .-vs_raw_005237b0
/* vs_raw_00523ac0 -> nr2003::core::VehicleAuxiliaryControl::snapshot_mode_00523ac0(void*) */
.globl vs_raw_00523ac0
.type vs_raw_00523ac0, @function
.p2align 4
vs_raw_00523ac0:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl22snapshot_mode_00523ac0EPv@PLT
.size vs_raw_00523ac0, .-vs_raw_00523ac0
/* vs_raw_00523b00 -> nr2003::server::StageAuxiliaryControl::write_group_00523610(void*, unsigned int, unsigned char) */
.globl vs_raw_00523b00
.type vs_raw_00523b00, @function
.p2align 4
vs_raw_00523b00:
    jmp _ZN6nr20036server21StageAuxiliaryControl20write_group_00523610EPvjh@PLT
.size vs_raw_00523b00, .-vs_raw_00523b00
/* vs_raw_00527560 -> nr2003::server::path_segment_speed_00527070(unsigned char*, unsigned char*, unsigned int) */
.globl vs_raw_00527560
.type vs_raw_00527560, @function
.p2align 4
vs_raw_00527560:
    jmp _ZN6nr20036server27path_segment_speed_00527070EPhS1_j@PLT
.size vs_raw_00527560, .-vs_raw_00527560
/* vs_raw_0052b4c0 -> nr2003::server::reset_garage_neighbor_events_0052afd0(unsigned char*) */
.globl vs_raw_0052b4c0
.type vs_raw_0052b4c0, @function
.p2align 4
vs_raw_0052b4c0:
    jmp _ZN6nr20036server37reset_garage_neighbor_events_0052afd0EPh@PLT
.size vs_raw_0052b4c0, .-vs_raw_0052b4c0
/* vs_raw_0052b930 -> nr2003::core::SessionTrackModel::update_0052b930() */
.globl vs_raw_0052b930
.type vs_raw_0052b930, @function
.p2align 4
vs_raw_0052b930:
    jmp _ZN6nr20034core17SessionTrackModel15update_0052b930Ev@PLT
.size vs_raw_0052b930, .-vs_raw_0052b930
/* vs_raw_0052e0a0 -> nr2003::server::CrashTrackModel::activate_bank_0052dbb0(unsigned int) */
.globl vs_raw_0052e0a0
.type vs_raw_0052e0a0, @function
.p2align 4
vs_raw_0052e0a0:
    jmp _ZN6nr20036server15CrashTrackModel22activate_bank_0052dbb0Ej@PLT
.size vs_raw_0052e0a0, .-vs_raw_0052e0a0
/* vs_raw_0052f2c0 -> nr2003::server::compare_track_path_range_0052edd0(float, float, float) */
.globl vs_raw_0052f2c0
.type vs_raw_0052f2c0, @function
.p2align 4
vs_raw_0052f2c0:
    jmp _ZN6nr20036server33compare_track_path_range_0052edd0Efff@PLT
.size vs_raw_0052f2c0, .-vs_raw_0052f2c0
/* vs_raw_0052f7d0 -> nr2003::server::refresh_pace_car_garage_0052f2e0(unsigned char*) */
.globl vs_raw_0052f7d0
.type vs_raw_0052f7d0, @function
.p2align 4
vs_raw_0052f7d0:
    jmp _ZN6nr20036server32refresh_pace_car_garage_0052f2e0EPh@PLT
.size vs_raw_0052f7d0, .-vs_raw_0052f7d0
/* vs_raw_00535c90 -> nr2003::server::select_track_range_segment_00535c90(nr2003::server::TrackRangeDirectory*, int, int*) */
.globl vs_raw_00535c90
.type vs_raw_00535c90, @function
.p2align 4
vs_raw_00535c90:
    jmp _ZN6nr20036server35select_track_range_segment_00535c90EPNS0_19TrackRangeDirectoryEiPi@PLT
.size vs_raw_00535c90, .-vs_raw_00535c90
/* vs_raw_00536270 -> nr2003::server::test_track_range_point_00536270(nr2003::server::TrackRangeDirectory*, void const*, nr2003::server::TrackRangePoint const*, int, unsigned char*) */
.globl vs_raw_00536270
.type vs_raw_00536270, @function
.p2align 4
vs_raw_00536270:
    jmp _ZN6nr20036server31test_track_range_point_00536270EPNS0_19TrackRangeDirectoryEPKvPKNS0_15TrackRangePointEiPh@PLT
.size vs_raw_00536270, .-vs_raw_00536270
/* vs_raw_00536280 -> nr2003::server::resolve_stage_range_point_00535d90(nr2003::server::TrackRangeDirectory*, void*, int) */
.globl vs_raw_00536280
.type vs_raw_00536280, @function
.p2align 4
vs_raw_00536280:
    jmp _ZN6nr20036server34resolve_stage_range_point_00535d90EPNS0_19TrackRangeDirectoryEPvi@PLT
.size vs_raw_00536280, .-vs_raw_00536280
/* vs_raw_00538ab0 -> nr2003::server::model_interface_005385c0() */
.globl vs_raw_00538ab0
.type vs_raw_00538ab0, @function
.p2align 4
vs_raw_00538ab0:
    jmp _ZN6nr20036server24model_interface_005385c0Ev@PLT
.size vs_raw_00538ab0, .-vs_raw_00538ab0
/* vs_raw_00538ac0 -> nr2003::server::server_session_interface_005385d0() */
.globl vs_raw_00538ac0
.type vs_raw_00538ac0, @function
.p2align 4
vs_raw_00538ac0:
    jmp _ZN6nr20036server33server_session_interface_005385d0Ev@PLT
.size vs_raw_00538ac0, .-vs_raw_00538ac0
/* vs_raw_00538ae0 -> nr2003::server::race_interface_005385f0() */
.globl vs_raw_00538ae0
.type vs_raw_00538ae0, @function
.p2align 4
vs_raw_00538ae0:
    jmp _ZN6nr20036server23race_interface_005385f0Ev@PLT
.size vs_raw_00538ae0, .-vs_raw_00538ae0
/* vs_raw_00538b20 -> nr2003::server::background_recorder_00538630() */
.globl vs_raw_00538b20
.type vs_raw_00538b20, @function
.p2align 4
vs_raw_00538b20:
    jmp _ZN6nr20036server28background_recorder_00538630Ev@PLT
.size vs_raw_00538b20, .-vs_raw_00538b20
/* vs_raw_00538b40 -> nr2003::core::background_model_interface_00538b40() */
.globl vs_raw_00538b40
.type vs_raw_00538b40, @function
.p2align 4
vs_raw_00538b40:
    jmp _ZN6nr20034core35background_model_interface_00538b40Ev@PLT
.size vs_raw_00538b40, .-vs_raw_00538b40
/* vs_raw_0053b6a0 -> nr2003::server::query_session_lane_0053b1b0(nr2003::server::StartupSession*, void*, unsigned int) */
.globl vs_raw_0053b6a0
.type vs_raw_0053b6a0, @function
.p2align 4
vs_raw_0053b6a0:
    jmp _ZN6nr20036server27query_session_lane_0053b1b0EPNS0_14StartupSessionEPvj@PLT
.size vs_raw_0053b6a0, .-vs_raw_0053b6a0
/* vs_raw_005443c0 -> nr2003::server::lap_count_00543ed0(nr2003::server::StartupLapRecords const*, int) */
.globl vs_raw_005443c0
.type vs_raw_005443c0, @function
.p2align 4
vs_raw_005443c0:
    jmp _ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi@PLT
.size vs_raw_005443c0, .-vs_raw_005443c0
/* vs_raw_00544bf0 -> nr2003::server::race_configuration_00544700() */
.globl vs_raw_00544bf0
.type vs_raw_00544bf0, @function
.p2align 4
vs_raw_00544bf0:
    jmp _ZN6nr20036server27race_configuration_00544700Ev@PLT
.size vs_raw_00544bf0, .-vs_raw_00544bf0
/* vs_raw_00546840 -> nr2003::server::server_simulation_tick_00546350() */
.globl vs_raw_00546840
.type vs_raw_00546840, @function
.p2align 4
vs_raw_00546840:
    jmp _ZN6nr20036server31server_simulation_tick_00546350Ev@PLT
.size vs_raw_00546840, .-vs_raw_00546840
/* vs_raw_005500b0 -> nr2003::server::set_control_pair_override_0054fbc0(unsigned char) */
.globl vs_raw_005500b0
.type vs_raw_005500b0, @function
.p2align 4
vs_raw_005500b0:
    jmp _ZN6nr20036server34set_control_pair_override_0054fbc0Eh@PLT
.size vs_raw_005500b0, .-vs_raw_005500b0
/* vs_raw_00567280 -> nr2003::network::selected_session_kind_00567280() */
.globl vs_raw_00567280
.type vs_raw_00567280, @function
.p2align 4
vs_raw_00567280:
    jmp _ZN6nr20037network30selected_session_kind_00567280Ev@PLT
.size vs_raw_00567280, .-vs_raw_00567280
/* vs_raw_005672e0 -> nr2003::network::controller_stage_thunk_005672e0() */
.globl vs_raw_005672e0
.type vs_raw_005672e0, @function
.p2align 4
vs_raw_005672e0:
    jmp _ZN6nr20037network31controller_stage_thunk_005672e0Ev@PLT
.size vs_raw_005672e0, .-vs_raw_005672e0
/* vs_raw_00567610 -> nr2003::server::get_model_damage_00567120(int) */
.globl vs_raw_00567610
.type vs_raw_00567610, @function
.p2align 4
vs_raw_00567610:
    jmp _ZN6nr20036server25get_model_damage_00567120Ei@PLT
.size vs_raw_00567610, .-vs_raw_00567610
/* vs_raw_005a02b0 -> nr2003::server::CrashFrameAuxiliary::capture_0059fdc0(unsigned int, void const*, unsigned int, unsigned int) */
.globl vs_raw_005a02b0
.type vs_raw_005a02b0, @function
.p2align 4
vs_raw_005a02b0:
    jmp _ZN6nr20036server19CrashFrameAuxiliary16capture_0059fdc0EjPKvjj@PLT
.size vs_raw_005a02b0, .-vs_raw_005a02b0
/* vs_raw_005f56b0 -> nr2003::core::server_random_uniform_005f51c0(unsigned int) */
.globl vs_raw_005f56b0
.type vs_raw_005f56b0, @function
.p2align 4
vs_raw_005f56b0:
    jmp _ZN6nr20034core30server_random_uniform_005f51c0Ej@PLT
.size vs_raw_005f56b0, .-vs_raw_005f56b0
/* vs_raw_005f5890 -> nr2003::server::lock_protected_005f53a0(void*) */
.globl vs_raw_005f5890
.type vs_raw_005f5890, @function
.p2align 4
vs_raw_005f5890:
    jmp _ZN6nr20036server23lock_protected_005f53a0EPv@PLT
.size vs_raw_005f5890, .-vs_raw_005f5890
/* vs_raw_005f58a0 -> nr2003::server::unlock_protected_005f53b0(void*) */
.globl vs_raw_005f58a0
.type vs_raw_005f58a0, @function
.p2align 4
vs_raw_005f58a0:
    jmp _ZN6nr20036server25unlock_protected_005f53b0EPv@PLT
.size vs_raw_005f58a0, .-vs_raw_005f58a0
/* vs_raw_005f5a30 -> nr2003::core::forward_track_position_005f5a30(void*, void const*) */
.globl vs_raw_005f5a30
.type vs_raw_005f5a30, @function
.p2align 4
vs_raw_005f5a30:
    jmp _ZN6nr20034core31forward_track_position_005f5a30EPvPKv@PLT
.size vs_raw_005f5a30, .-vs_raw_005f5a30
/* vs_raw_005f5a60 -> nr2003::core::write_track_quaternion_005f5a60(void*, void const*) */
.globl vs_raw_005f5a60
.type vs_raw_005f5a60, @function
.p2align 4
vs_raw_005f5a60:
    jmp _ZN6nr20034core31write_track_quaternion_005f5a60EPvPKv@PLT
.size vs_raw_005f5a60, .-vs_raw_005f5a60
/* vs_raw_005f5ac0 -> nr2003::server::set_track_velocity_005f55d0(unsigned int, void const*, void const*) */
.globl vs_raw_005f5ac0
.type vs_raw_005f5ac0, @function
.p2align 4
vs_raw_005f5ac0:
    jmp _ZN6nr20036server27set_track_velocity_005f55d0EjPKvS2_@PLT
.size vs_raw_005f5ac0, .-vs_raw_005f5ac0
/* vs_raw_005f60c0 -> nr2003::core::advance_car_samples_005f60c0(void*, unsigned int) */
.globl vs_raw_005f60c0
.type vs_raw_005f60c0, @function
.p2align 4
vs_raw_005f60c0:
    jmp _ZN6nr20034core28advance_car_samples_005f60c0EPvj@PLT
.size vs_raw_005f60c0, .-vs_raw_005f60c0
/* vs_raw_005f6320 -> nr2003::core::apply_car_samples_005f6320(void*, unsigned int) */
.globl vs_raw_005f6320
.type vs_raw_005f6320, @function
.p2align 4
vs_raw_005f6320:
    jmp _ZN6nr20034core26apply_car_samples_005f6320EPvj@PLT
.size vs_raw_005f6320, .-vs_raw_005f6320
/* vs_raw_005f74c0 -> nr2003::server::extract_track_frame_angles_005f6fd0(void*, void*, void*, void const*) */
.globl vs_raw_005f74c0
.type vs_raw_005f74c0, @function
.p2align 4
vs_raw_005f74c0:
    jmp _ZN6nr20036server35extract_track_frame_angles_005f6fd0EPvS1_S1_PKv@PLT
.size vs_raw_005f74c0, .-vs_raw_005f74c0
/* vs_raw_005f7c50 -> nr2003::server::task_get_rate_005f7760() */
.globl vs_raw_005f7c50
.type vs_raw_005f7c50, @function
.p2align 4
vs_raw_005f7c50:
    jmp _ZN6nr20036server22task_get_rate_005f7760Ev@PLT
.size vs_raw_005f7c50, .-vs_raw_005f7c50
/* vs_raw_006c4f81 -> nr2003::server::format_006c4a91(char*, char const*, ...) */
.globl vs_raw_006c4f81
.type vs_raw_006c4f81, @function
.p2align 4
vs_raw_006c4f81:
    jmp _ZN6nr20036server15format_006c4a91EPcPKcz@PLT
.size vs_raw_006c4f81, .-vs_raw_006c4f81

.section .note.GNU-stack,"",@progbits
#elif defined(__aarch64__)
.section .text.nr_unix_aliases,"ax",@progbits
.globl _Z10fileCreatePP8PapyFilePKc
.type _Z10fileCreatePP8PapyFilePKc, @function
.p2align 2
_Z10fileCreatePP8PapyFilePKc:
    b _ZN2nr7physics34rts_archive_create_report_10005c60EPPvPKc
.size _Z10fileCreatePP8PapyFilePKc, .-_Z10fileCreatePP8PapyFilePKc
.globl _Z10fileDeletePKc
.type _Z10fileDeletePKc, @function
.p2align 2
_Z10fileDeletePKc:
    b _ZN2nr7physics24rts_file_delete_10005d60Ej
.size _Z10fileDeletePKc, .-_Z10fileDeletePKc
.globl _Z11memFreeTempPv
.type _Z11memFreeTempPv, @function
.p2align 2
_Z11memFreeTempPv:
    b _ZN2nr7physics29rts_memory_free_temp_1000c640EPv
.size _Z11memFreeTempPv, .-_Z11memFreeTempPv
.globl _Z12fileFindNextPc
.type _Z12fileFindNextPc, @function
.p2align 2
_Z12fileFindNextPc:
    b _ZN2nr7physics27rts_file_find_next_10005ff0Ej
.size _Z12fileFindNextPc, .-_Z12fileFindNextPc
.globl _Z12fileOpenReadPP8PapyFilePKc
.type _Z12fileOpenReadPP8PapyFilePKc, @function
.p2align 2
_Z12fileOpenReadPP8PapyFilePKc:
    b _ZN2nr7physics26rts_file_open_raw_100064c0EPPvPKc
.size _Z12fileOpenReadPP8PapyFilePKc, .-_Z12fileOpenReadPP8PapyFilePKc
.globl _Z12piffEndChunkP8PapyFileP9piffChunk
.type _Z12piffEndChunkP8PapyFileP9piffChunk, @function
.p2align 2
_Z12piffEndChunkP8PapyFileP9piffChunk:
    b _ZN2nr7physics21rts_piff_end_1000d3f0EPvPKv
.size _Z12piffEndChunkP8PapyFileP9piffChunk, .-_Z12piffEndChunkP8PapyFileP9piffChunk
.globl _Z12warn_GeneraliPKcS0_m
.type _Z12warn_GeneraliPKcS0_m, @function
.p2align 2
_Z12warn_GeneraliPKcS0_m:
    b _Z25rts_warn_general_10014bd0iPKcS0_m
.size _Z12warn_GeneraliPKcS0_m, .-_Z12warn_GeneraliPKcS0_m
.globl _Z13_memAllocTempPPvm
.type _Z13_memAllocTempPPvm, @function
.p2align 2
_Z13_memAllocTempPPvm:
    b _ZN2nr7physics33rts_memory_allocate_temp_1000c6b0EPPvj
.size _Z13_memAllocTempPPvm, .-_Z13_memAllocTempPPvm
.globl _Z13fileFindFirstPcPKc
.type _Z13fileFindFirstPcPKc, @function
.p2align 2
_Z13fileFindFirstPcPKc:
    b _ZN2nr7physics28rts_file_find_first_10005ef0Ejj
.size _Z13fileFindFirstPcPKc, .-_Z13fileFindFirstPcPKc
.globl _Z13libfileExistsPKc
.type _Z13libfileExistsPKc, @function
.p2align 2
_Z13libfileExistsPKc:
    b _ZN2nr7physics27rts_archive_exists_10008350EPKc
.size _Z13libfileExistsPKc, .-_Z13libfileExistsPKc
.globl _Z14fileReadAtMostP8PapyFilePmPvm
.type _Z14fileReadAtMostP8PapyFilePmPvm, @function
.p2align 2
_Z14fileReadAtMostP8PapyFilePmPvm:
    b _ZN2nr7physics33rts_archive_read_at_most_10006600EPvPjS1_j
.size _Z14fileReadAtMostP8PapyFilePmPvm, .-_Z14fileReadAtMostP8PapyFilePmPvm
.globl _Z14fileWriteInt32P8PapyFilel
.type _Z14fileWriteInt32P8PapyFilel, @function
.p2align 2
_Z14fileWriteInt32P8PapyFilel:
    b _ZN2nr7physics29rts_file_write_int32_10006c70EPvi
.size _Z14fileWriteInt32P8PapyFilel, .-_Z14fileWriteInt32P8PapyFilel
.globl _Z14piffStartChunkP8PapyFileP9piffChunkmm
.type _Z14piffStartChunkP8PapyFileP9piffChunkmm, @function
.p2align 2
_Z14piffStartChunkP8PapyFileP9piffChunkmm:
    b _ZN2nr7physics23rts_piff_start_1000d3c0EPvS1_jj
.size _Z14piffStartChunkP8PapyFileP9piffChunkmm, .-_Z14piffStartChunkP8PapyFileP9piffChunkmm
.globl _Z14piffWriteChunkP8PapyFilemmlPv
.type _Z14piffWriteChunkP8PapyFilemmlPv, @function
.p2align 2
_Z14piffWriteChunkP8PapyFilemmlPv:
    b _ZN2nr7physics23rts_piff_write_1000d460EPvjjiPKv
.size _Z14piffWriteChunkP8PapyFilemmlPv, .-_Z14piffWriteChunkP8PapyFilemmlPv
.globl _Z15fileFlushCachesv
.type _Z15fileFlushCachesv, @function
.p2align 2
_Z15fileFlushCachesv:
    b _ZN2nr7physics26rts_archive_flush_10006b00Ev
.size _Z15fileFlushCachesv, .-_Z15fileFlushCachesv
.globl _Z20piffWriteChunkHeaderP8PapyFilemml
.type _Z20piffWriteChunkHeaderP8PapyFilemml, @function
.p2align 2
_Z20piffWriteChunkHeaderP8PapyFilemml:
    b _ZN2nr7physics24rts_piff_header_1000d370EPvjji
.size _Z20piffWriteChunkHeaderP8PapyFilemml, .-_Z20piffWriteChunkHeaderP8PapyFilemml
.globl _Z9fileMkDirPKc
.type _Z9fileMkDirPKc, @function
.p2align 2
_Z9fileMkDirPKc:
    b _ZN2nr7physics23rts_file_mkdir_100061b0Ej
.size _Z9fileMkDirPKc, .-_Z9fileMkDirPKc
.globl _ZN2nr7physics10PitLaneMap14entry_00536280Ei
.type _ZN2nr7physics10PitLaneMap14entry_00536280Ei, @function
.p2align 2
_ZN2nr7physics10PitLaneMap14entry_00536280Ei:
    b _ZN2nr7physics23pit_lane_entry_00536280EPvi
.size _ZN2nr7physics10PitLaneMap14entry_00536280Ei, .-_ZN2nr7physics10PitLaneMap14entry_00536280Ei
.globl _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj
.type _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj, @function
.p2align 2
_ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj:
    b _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
.size _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj, .-_ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj
.globl _ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj
.type _ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj, @function
.p2align 2
_ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj:
    b _ZN2nr7physics36calculate_track_coordinates_005150faEPfS1_S1_S1_S1_S1_S1_S1_S1_S1_S1_ffj
.size _ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj, .-_ZN2nr7physics15track_frame_abi42calculate_track_coordinates_words_005150faEPfS2_S2_S2_S2_S2_S2_S2_S2_S2_S2_jjj
.globl _ZN2nr7physics16build_polynomialEPKvPv
.type _ZN2nr7physics16build_polynomialEPKvPv, @function
.p2align 2
_ZN2nr7physics16build_polynomialEPKvPv:
    b _ZN2nr7physics26build_track_field_005113baEPKvPvf
.size _ZN2nr7physics16build_polynomialEPKvPv, .-_ZN2nr7physics16build_polynomialEPKvPv
.globl _ZN2nr7physics19model_time_00509a20Ev
.type _ZN2nr7physics19model_time_00509a20Ev, @function
.p2align 2
_ZN2nr7physics19model_time_00509a20Ev:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size _ZN2nr7physics19model_time_00509a20Ev, .-_ZN2nr7physics19model_time_00509a20Ev
.globl _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
.type _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE, @function
.p2align 2
_ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE:
    b _ZN2nr7physics10PitLaneMap14count_00536160Ev
.size _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE, .-_ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
.globl _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
.type _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj, @function
.p2align 2
_ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj:
    b _ZN2nr7physics33track_segments_intersect_005124eaEffffffff
.size _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj, .-_ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
.globl _ZN6nr20034core10search_abi13wrap_positionEj
.type _ZN6nr20034core10search_abi13wrap_positionEj, @function
.p2align 2
_ZN6nr20034core10search_abi13wrap_positionEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core10search_abi13wrap_positionEj, .-_ZN6nr20034core10search_abi13wrap_positionEj
.globl _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
.type _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_, @function
.p2align 2
_ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_:
    b _ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_
.size _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_, .-_ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
.globl _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.type _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, @function
.p2align 2
_ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    b _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
.size _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, .-_ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.globl _ZN6nr20034core14stop_pair_wrapEjj
.type _ZN6nr20034core14stop_pair_wrapEjj, @function
.p2align 2
_ZN6nr20034core14stop_pair_wrapEjj:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size _ZN6nr20034core14stop_pair_wrapEjj, .-_ZN6nr20034core14stop_pair_wrapEjj
.globl _ZN6nr20034core16pit_stall_randomEj
.type _ZN6nr20034core16pit_stall_randomEj, @function
.p2align 2
_ZN6nr20034core16pit_stall_randomEj:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size _ZN6nr20034core16pit_stall_randomEj, .-_ZN6nr20034core16pit_stall_randomEj
.globl _ZN6nr20034core17stall_signed_wrapEjj
.type _ZN6nr20034core17stall_signed_wrapEjj, @function
.p2align 2
_ZN6nr20034core17stall_signed_wrapEjj:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size _ZN6nr20034core17stall_signed_wrapEjj, .-_ZN6nr20034core17stall_signed_wrapEjj
.globl _ZN6nr20034core17track_convert_abi13wrap_positionEj
.type _ZN6nr20034core17track_convert_abi13wrap_positionEj, @function
.p2align 2
_ZN6nr20034core17track_convert_abi13wrap_positionEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core17track_convert_abi13wrap_positionEj, .-_ZN6nr20034core17track_convert_abi13wrap_positionEj
.globl _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
.type _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_, @function
.p2align 2
_ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_:
    b _ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_
.size _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_, .-_ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
.globl _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
.type _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj, @function
.p2align 2
_ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj:
    b _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
.size _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj, .-_ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
.globl _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev
.type _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev, @function
.p2align 2
_ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev:
    b destroy_single_stream_100134d0
.size _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev, .-_ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev
.globl _ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii
.type _ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii, @function
.p2align 2
_ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii:
    b _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
.size _ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii, .-_ZN6nr20034core18SeriesProfileValue19initialize_005cfcc6EiPKcS3_S3_ii
.globl _ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev
.type _ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev, @function
.p2align 2
_ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev:
    b _ZN12ProfileValue12UninitializeEv
.size _ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev, .-_ZN6nr20034core18SeriesProfileValue21uninitialize_005cfcc0Ev
.globl _ZN6nr20034core18pacing_signed_wrapEjj
.type _ZN6nr20034core18pacing_signed_wrapEjj, @function
.p2align 2
_ZN6nr20034core18pacing_signed_wrapEjj:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size _ZN6nr20034core18pacing_signed_wrapEjj, .-_ZN6nr20034core18pacing_signed_wrapEjj
.globl _ZN6nr20034core18stall_forward_wrapEjj
.type _ZN6nr20034core18stall_forward_wrapEjj, @function
.p2align 2
_ZN6nr20034core18stall_forward_wrapEjj:
    b _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
.size _ZN6nr20034core18stall_forward_wrapEjj, .-_ZN6nr20034core18stall_forward_wrapEjj
.globl _ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi
.type _ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi, @function
.p2align 2
_ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi:
    b _ZN2nr7physics10PitLaneMap16segment_00536260Ei
.size _ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi, .-_ZN6nr20034core18stall_lane_segmentEPN2nr7physics10PitLaneMapEi
.globl _ZN6nr20034core19pacing_forward_wrapEjj
.type _ZN6nr20034core19pacing_forward_wrapEjj, @function
.p2align 2
_ZN6nr20034core19pacing_forward_wrapEjj:
    b _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
.size _ZN6nr20034core19pacing_forward_wrapEjj, .-_ZN6nr20034core19pacing_forward_wrapEjj
.globl _ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE
.type _ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE, @function
.p2align 2
_ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE:
    b destroy_single_stream_100134d0
.size _ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE, .-_ZN6nr20034core19single_base_destroyEPNS0_18SeriesProfileValueE
.globl _ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi
.type _ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi, @function
.p2align 2
_ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi:
    b _ZN2nr7physics26pit_lane_distance_00536210EPvi
.size _ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi, .-_ZN6nr20034core20vehicle_extended_abi26pit_lane_distance_00536210EPN2nr7physics10PitLaneMapEi
.globl _ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh
.type _ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh, @function
.p2align 2
_ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh:
    b _ZN2nr7physics10PitLaneMap18rectangle_005368c0EPvPKvfffffPh
.size _ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh, .-_ZN6nr20034core20vehicle_extended_abi33pit_lane_rectangle_words_005368c0EPN2nr7physics10PitLaneMapEPvPKvjjjjjPh
.globl _ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj
.type _ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj, @function
.p2align 2
_ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj:
    b _ZN2nr7physics30calculate_track_frame_005f5960EPvfff
.size _ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj, .-_ZN6nr20034core20vehicle_extended_abi36calculate_track_frame_words_005f5960EPvjjj
.globl _ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi
.type _ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi, @function
.p2align 2
_ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi:
    b _ZN2nr7physics10PitLaneMap16segment_00536260Ei
.size _ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi, .-_ZN6nr20034core21pit_exit_lane_segmentEPN2nr7physics10PitLaneMapEi
.globl _ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE
.type _ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE, @function
.p2align 2
_ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE:
    b _ZN6nr20034core17TrackPitSelection14speed_004fff80Ev
.size _ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE, .-_ZN6nr20034core21stall_selection_speedEPNS0_17TrackPitSelectionE
.globl _ZN6nr20034core22pit_path_wrap_0051700aEj
.type _ZN6nr20034core22pit_path_wrap_0051700aEj, @function
.p2align 2
_ZN6nr20034core22pit_path_wrap_0051700aEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core22pit_path_wrap_0051700aEj, .-_ZN6nr20034core22pit_path_wrap_0051700aEj
.globl _ZN6nr20034core22random_normal_005f56e0Ej
.type _ZN6nr20034core22random_normal_005f56e0Ej, @function
.p2align 2
_ZN6nr20034core22random_normal_005f56e0Ej:
    b _ZN6nr20034core18sample_main_normalEj
.size _ZN6nr20034core22random_normal_005f56e0Ej, .-_ZN6nr20034core22random_normal_005f56e0Ej
.globl _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
.type _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii, @function
.p2align 2
_ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii:
    b _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
.size _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii, .-_ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
.globl _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
.type _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE, @function
.p2align 2
_ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE:
    b _ZN6nr20034core17TrackPitSelection14speed_004fff80Ev
.size _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE, .-_ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
.globl _ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE
.type _ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE, @function
.p2align 2
_ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE:
    b _ZN12ProfileValue12UninitializeEv
.size _ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE, .-_ZN6nr20034core24single_base_uninitializeEPNS0_18SeriesProfileValueE
.globl _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
.type _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv, @function
.p2align 2
_ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv:
    b _ZN6nr20034core24VehicleAuxiliarySwitches15sample_00520910EjPKv
.size _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv, .-_ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
.globl _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
.type _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii, @function
.p2align 2
_ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii:
    b construct_single_stream_10013470
.size _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii, .-_ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
.globl _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
.type _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev, @function
.p2align 2
_ZN6nr20034core31main_auxiliary_damage_scale_st0Ev:
    b _ZN2nr7physics25get_damage_scale_00547ec0Ev
.size _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev, .-_ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
.globl _ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE
.type _ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE, @function
.p2align 2
_ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE:
    b _ZN6nr20035menus29compressed_voice_position_x87EPNS0_9WaveVoiceE
.size _ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE, .-_ZN6nr20035menus34compressed_voice_position_004f11e0EPNS0_9WaveVoiceE
.globl _ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE
.type _ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE, @function
.p2align 2
_ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE:
    b _ZN6nr20035menus25stereo_voice_position_x87EPNS0_9WaveVoiceE
.size _ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE, .-_ZN6nr20035menus39stereo_22050_16_voice_position_004f1590EPNS0_9WaveVoiceE
.globl _ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_
.type _ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_, @function
.p2align 2
_ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_:
    b _ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_
.size _ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_, .-_ZN6nr20036server10search_abi14adjust_surfaceEPvjjjjPfS3_
.globl _ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.type _ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, @function
.p2align 2
_ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    b _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
.size _ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, .-_ZN6nr20036server10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.globl _ZN6nr20036server11draw_detail10mix_curvesEPVjS3_
.type _ZN6nr20036server11draw_detail10mix_curvesEPVjS3_, @function
.p2align 2
_ZN6nr20036server11draw_detail10mix_curvesEPVjS3_:
    b _ZN6nr20036server31mix_model_sound_curves_in_frameEPVjS2_
.size _ZN6nr20036server11draw_detail10mix_curvesEPVjS3_, .-_ZN6nr20036server11draw_detail10mix_curvesEPVjS3_
.globl _ZN6nr20036server11draw_detail11attenuationEjjjj
.type _ZN6nr20036server11draw_detail11attenuationEjjjj, @function
.p2align 2
_ZN6nr20036server11draw_detail11attenuationEjjjj:
    b _ZN6nr20036server41model_track_attenuation_callback_005645e0Ejjjj
.size _ZN6nr20036server11draw_detail11attenuationEjjjj, .-_ZN6nr20036server11draw_detail11attenuationEjjjj
.globl _ZN6nr20036server11draw_detail13random_sampleEj
.type _ZN6nr20036server11draw_detail13random_sampleEj, @function
.p2align 2
_ZN6nr20036server11draw_detail13random_sampleEj:
    b _ZN6nr20034core30server_random_uniform_005f51c0Ej
.size _ZN6nr20036server11draw_detail13random_sampleEj, .-_ZN6nr20036server11draw_detail13random_sampleEj
.globl _ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE
.type _ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE, @function
.p2align 2
_ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE:
    b _ZN6nr20036server39sample_model_track_attenuation_0051609aEPvPFejjjjE
.size _ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE, .-_ZN6nr20036server11draw_detail18sample_attenuationEPvPFejjjjE
.globl _ZN6nr20036server13ServerResults19race_clock_00539180Ev
.type _ZN6nr20036server13ServerResults19race_clock_00539180Ev, @function
.p2align 2
_ZN6nr20036server13ServerResults19race_clock_00539180Ev:
    b server_results_race_clock_00539180_impl
.size _ZN6nr20036server13ServerResults19race_clock_00539180Ev, .-_ZN6nr20036server13ServerResults19race_clock_00539180Ev
.globl _ZN6nr20036server13ServerResults24session_seconds_00539170Ev
.type _ZN6nr20036server13ServerResults24session_seconds_00539170Ev, @function
.p2align 2
_ZN6nr20036server13ServerResults24session_seconds_00539170Ev:
    b server_results_session_seconds_00539170_impl
.size _ZN6nr20036server13ServerResults24session_seconds_00539170Ev, .-_ZN6nr20036server13ServerResults24session_seconds_00539170Ev
.globl _ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj
.type _ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj, @function
.p2align 2
_ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj:
    b _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
.size _ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj, .-_ZN6nr20036server14boundary_wordsEPN2nr7physics13TrackBoundaryEjjjjj
.globl _ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_
.type _ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_, @function
.p2align 2
_ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_:
    b _ZN6nr20036server29adjust_track_surface_005139baEPvjfffPfS2_
.size _ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_, .-_ZN6nr20036server17track_convert_abi6adjustEPvjjjjPfS3_
.globl _ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj
.type _ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj, @function
.p2align 2
_ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj:
    b _ZN6nr20036server35track_boundary_nonnegative_005190e0EPN2nr7physics13TrackBoundaryEffff
.size _ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj, .-_ZN6nr20036server17track_convert_abi8boundaryEPvjjjjj
.globl _ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE
.type _ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE, @function
.p2align 2
_ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE:
    b destroy_single_stream_100134d0
.size _ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE, .-_ZN6nr20036server20destroy_profile_baseEPNS_4core18SeriesProfileValueE
.globl _ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj
.type _ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj, @function
.p2align 2
_ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj:
    b _ZN6nr20036server24set_weight_body_004f7530EPNS0_21AuxiliarySetupWeightsEjjj
.size _ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj, .-_ZN6nr20036server21AuxiliarySetupWeights19set_weight_004f7530Ejjj
.globl _ZN6nr20036server21garage_random_uniformEj
.type _ZN6nr20036server21garage_random_uniformEj, @function
.p2align 2
_ZN6nr20036server21garage_random_uniformEj:
    b _ZN6nr20034core30server_random_uniform_005f51c0Ej
.size _ZN6nr20036server21garage_random_uniformEj, .-_ZN6nr20036server21garage_random_uniformEj
.globl _ZN6nr20036server21read_track_length_st0Ev
.type _ZN6nr20036server21read_track_length_st0Ev, @function
.p2align 2
_ZN6nr20036server21read_track_length_st0Ev:
    b _ZN6nr20036server21track_length_0051692aEv
.size _ZN6nr20036server21read_track_length_st0Ev, .-_ZN6nr20036server21read_track_length_st0Ev
.globl _ZN6nr20036server24initialize_segment_wordsEPKvji
.type _ZN6nr20036server24initialize_segment_wordsEPKvji, @function
.p2align 2
_ZN6nr20036server24initialize_segment_wordsEPKvji:
    b _ZN6nr20036server22initialize_segment_st0EPKvji
.size _ZN6nr20036server24initialize_segment_wordsEPKvji, .-_ZN6nr20036server24initialize_segment_wordsEPKvji
.globl _ZN6nr20036server24penalty_track_length_st0Ev
.type _ZN6nr20036server24penalty_track_length_st0Ev, @function
.p2align 2
_ZN6nr20036server24penalty_track_length_st0Ev:
    b _ZN6nr20036server21track_length_0051692aEv
.size _ZN6nr20036server24penalty_track_length_st0Ev, .-_ZN6nr20036server24penalty_track_length_st0Ev
.globl _ZN6nr20036server25mechanical_random_uniformEj
.type _ZN6nr20036server25mechanical_random_uniformEj, @function
.p2align 2
_ZN6nr20036server25mechanical_random_uniformEj:
    b _ZN6nr20034core30server_random_uniform_005f51c0Ej
.size _ZN6nr20036server25mechanical_random_uniformEj, .-_ZN6nr20036server25mechanical_random_uniformEj
.globl _ZN6nr20036server26build_surface_sample_wordsEPvPKvjji
.type _ZN6nr20036server26build_surface_sample_wordsEPvPKvjji, @function
.p2align 2
_ZN6nr20036server26build_surface_sample_wordsEPvPKvjji:
    b _ZN6nr20036server36build_surface_sample_values_0050fc10EPvPKvffi
.size _ZN6nr20036server26build_surface_sample_wordsEPvPKvjji, .-_ZN6nr20036server26build_surface_sample_wordsEPvPKvjji
.globl _ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii
.type _ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii, @function
.p2align 2
_ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii:
    b _ZN6nr20034core12construct_80EPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
.size _ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii, .-_ZN6nr20036server26construct_autochat_profileEPNS_4core20BoundedStringProfileILm80EEEiPKcS6_S6_Pcii
.globl _ZN6nr20036server27model_frame_height_005513a0Ej
.type _ZN6nr20036server27model_frame_height_005513a0Ej, @function
.p2align 2
_ZN6nr20036server27model_frame_height_005513a0Ej:
    b nr2003_server_model_frame_height_005513a0_impl
.size _ZN6nr20036server27model_frame_height_005513a0Ej, .-_ZN6nr20036server27model_frame_height_005513a0Ej
.globl _ZN6nr20036server27model_frame_motion_00551460Ej
.type _ZN6nr20036server27model_frame_motion_00551460Ej, @function
.p2align 2
_ZN6nr20036server27model_frame_motion_00551460Ej:
    b nr2003_server_model_frame_motion_00551460_impl
.size _ZN6nr20036server27model_frame_motion_00551460Ej, .-_ZN6nr20036server27model_frame_motion_00551460Ej
.globl _ZN6nr20036server28model_frame_lateral_00551430Ej
.type _ZN6nr20036server28model_frame_lateral_00551430Ej, @function
.p2align 2
_ZN6nr20036server28model_frame_lateral_00551430Ej:
    b nr2003_server_model_frame_lateral_00551430_impl
.size _ZN6nr20036server28model_frame_lateral_00551430Ej, .-_ZN6nr20036server28model_frame_lateral_00551430Ej
.globl _ZN6nr20036server33track_material_auxiliary_0050fbf0Ej
.type _ZN6nr20036server33track_material_auxiliary_0050fbf0Ej, @function
.p2align 2
_ZN6nr20036server33track_material_auxiliary_0050fbf0Ej:
    b nr2003_server_track_material_auxiliary_0050fbf0_impl
.size _ZN6nr20036server33track_material_auxiliary_0050fbf0Ej, .-_ZN6nr20036server33track_material_auxiliary_0050fbf0Ej
.globl _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
.type _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj, @function
.p2align 2
_ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj:
    b _ZN6nr20037network8grid_abi18cell_time_00543880EPNS0_16RecordedGridViewEjj
.size _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj, .-_ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
.globl _ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj
.type _ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj, @function
.p2align 2
_ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj:
    b _ZN6nr20037network16RecordedGridView24last_row_before_00543e80Ed
.size _ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj, .-_ZN6nr20037network8grid_abi23last_row_words_00543e80EPNS0_16RecordedGridViewEjj
.globl _ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj
.type _ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj, @function
.p2align 2
_ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj:
    b _ZN6nr20037network16RecordedGridView24gap_to_earliest_00543be0Ejj
.size _ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj, .-_ZN6nr20037network8grid_abi24gap_to_earliest_00543be0EPNS0_16RecordedGridViewEjj
.globl _ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj
.type _ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj, @function
.p2align 2
_ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj:
    b _ZN6nr20037network16RecordedGridView25row_count_before_00543ec0Ed
.size _ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj, .-_ZN6nr20037network8grid_abi24row_count_words_00543ec0EPNS0_16RecordedGridViewEjj
.globl _ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj
.type _ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj, @function
.p2align 2
_ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj:
    b _ZN6nr20037network16RecordedGridView27last_column_before_00543f10Edj
.size _ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj, .-_ZN6nr20037network8grid_abi26last_column_words_00543f10EPNS0_16RecordedGridViewEjjj
.globl _ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_
.type _ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_, @function
.p2align 2
_ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_:
    b _ZN6nr20037network16RecordedGridView28best_overall_before_00544150EdPiS2_
.size _ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_, .-_ZN6nr20037network8grid_abi27best_overall_words_00544150EPNS0_16RecordedGridViewEjjPiS4_
.globl _ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij
.type _ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij, @function
.p2align 2
_ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij:
    b _ZN6nr20037network16RecordedGridView29best_interval_before_00544030EdjPij
.size _ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij, .-_ZN6nr20037network8grid_abi28best_interval_words_00544030EPNS0_16RecordedGridViewEjjjPij
.globl _ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_
.type _ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_, @function
.p2align 2
_ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_:
    b _ZN6nr20037network16RecordedGridView28cached_best_overall_00544410EPiS2_
.size _ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_, .-_ZN6nr20037network8grid_abi28cached_best_overall_00544410EPNS0_16RecordedGridViewEPiS4_
.globl _ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi
.type _ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi, @function
.p2align 2
_ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi:
    b _ZN6nr20037network16RecordedGridView29cached_best_interval_005443f0EjPi
.size _ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi, .-_ZN6nr20037network8grid_abi29cached_best_interval_005443f0EPNS0_16RecordedGridViewEjPi
.globl _ZN6nr20037physics22contact_random_uniformEj
.type _ZN6nr20037physics22contact_random_uniformEj, @function
.p2align 2
_ZN6nr20037physics22contact_random_uniformEj:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size _ZN6nr20037physics22contact_random_uniformEj, .-_ZN6nr20037physics22contact_random_uniformEj
.globl buffered_audio_stream_construct
.type buffered_audio_stream_construct, @function
.p2align 2
buffered_audio_stream_construct:
    b construct_single_stream_10013470
.size buffered_audio_stream_construct, .-buffered_audio_stream_construct
.globl buffered_audio_stream_destroy
.type buffered_audio_stream_destroy, @function
.p2align 2
buffered_audio_stream_destroy:
    b destroy_single_stream_100134d0
.size buffered_audio_stream_destroy, .-buffered_audio_stream_destroy
.globl car_profile_load_from_memory_005cf9d4
.type car_profile_load_from_memory_005cf9d4, @function
.p2align 2
car_profile_load_from_memory_005cf9d4:
    b _ZN2nr7physics37rts_profile_load_from_memory_10010bc0EiPKc
.size car_profile_load_from_memory_005cf9d4, .-car_profile_load_from_memory_005cf9d4
.globl class_model_rts_file_change_dir
.type class_model_rts_file_change_dir, @function
.p2align 2
class_model_rts_file_change_dir:
    b _Z9fileChDirPKc
.size class_model_rts_file_change_dir, .-class_model_rts_file_change_dir
.globl class_model_rts_file_get_home_dir
.type class_model_rts_file_get_home_dir, @function
.p2align 2
class_model_rts_file_get_home_dir:
    b _Z14fileGetHomeDirv
.size class_model_rts_file_get_home_dir, .-class_model_rts_file_get_home_dir
.globl construct_player_defaults
.type construct_player_defaults, @function
.p2align 2
construct_player_defaults:
    b construct_single_stream_10013470
.size construct_player_defaults, .-construct_player_defaults
.globl destroy_player_defaults
.type destroy_player_defaults, @function
.p2align 2
destroy_player_defaults:
    b destroy_single_stream_100134d0
.size destroy_player_defaults, .-destroy_player_defaults
.globl nr_cstring_main_equals_16
.type nr_cstring_main_equals_16, @function
.p2align 2
nr_cstring_main_equals_16:
    b nr_cstring_server_equals_16
.size nr_cstring_main_equals_16, .-nr_cstring_main_equals_16
.globl nr_cstring_main_equals_52
.type nr_cstring_main_equals_52, @function
.p2align 2
nr_cstring_main_equals_52:
    b nr_cstring_server_equals_52
.size nr_cstring_main_equals_52, .-nr_cstring_main_equals_52
.globl nr_cstring_main_equals_68
.type nr_cstring_main_equals_68, @function
.p2align 2
nr_cstring_main_equals_68:
    b nr_cstring_server_equals_68
.size nr_cstring_main_equals_68, .-nr_cstring_main_equals_68
.globl nr_cstring_main_initialize_16
.type nr_cstring_main_initialize_16, @function
.p2align 2
nr_cstring_main_initialize_16:
    b nr_cstring_server_initialize_16
.size nr_cstring_main_initialize_16, .-nr_cstring_main_initialize_16
.globl nr_cstring_main_initialize_52
.type nr_cstring_main_initialize_52, @function
.p2align 2
nr_cstring_main_initialize_52:
    b nr_cstring_server_initialize_52
.size nr_cstring_main_initialize_52, .-nr_cstring_main_initialize_52
.globl nr_cstring_main_initialize_68
.type nr_cstring_main_initialize_68, @function
.p2align 2
nr_cstring_main_initialize_68:
    b nr_cstring_server_initialize_68
.size nr_cstring_main_initialize_68, .-nr_cstring_main_initialize_68
.globl nr_cstring_main_live_16
.type nr_cstring_main_live_16, @function
.p2align 2
nr_cstring_main_live_16:
    b nr_cstring_server_live_16
.size nr_cstring_main_live_16, .-nr_cstring_main_live_16
.globl nr_cstring_main_live_52
.type nr_cstring_main_live_52, @function
.p2align 2
nr_cstring_main_live_52:
    b nr_cstring_server_live_52
.size nr_cstring_main_live_52, .-nr_cstring_main_live_52
.globl nr_cstring_main_live_68
.type nr_cstring_main_live_68, @function
.p2align 2
nr_cstring_main_live_68:
    b nr_cstring_server_live_68
.size nr_cstring_main_live_68, .-nr_cstring_main_live_68
.globl nr_cstring_main_parsed_16
.type nr_cstring_main_parsed_16, @function
.p2align 2
nr_cstring_main_parsed_16:
    b nr_cstring_server_parsed_16
.size nr_cstring_main_parsed_16, .-nr_cstring_main_parsed_16
.globl nr_cstring_main_parsed_52
.type nr_cstring_main_parsed_52, @function
.p2align 2
nr_cstring_main_parsed_52:
    b nr_cstring_server_parsed_52
.size nr_cstring_main_parsed_52, .-nr_cstring_main_parsed_52
.globl nr_cstring_main_parsed_68
.type nr_cstring_main_parsed_68, @function
.p2align 2
nr_cstring_main_parsed_68:
    b nr_cstring_server_parsed_68
.size nr_cstring_main_parsed_68, .-nr_cstring_main_parsed_68
.globl nr_cstring_main_reset_16
.type nr_cstring_main_reset_16, @function
.p2align 2
nr_cstring_main_reset_16:
    b nr_cstring_server_reset_16
.size nr_cstring_main_reset_16, .-nr_cstring_main_reset_16
.globl nr_cstring_main_reset_52
.type nr_cstring_main_reset_52, @function
.p2align 2
nr_cstring_main_reset_52:
    b nr_cstring_server_reset_52
.size nr_cstring_main_reset_52, .-nr_cstring_main_reset_52
.globl nr_cstring_main_reset_68
.type nr_cstring_main_reset_68, @function
.p2align 2
nr_cstring_main_reset_68:
    b nr_cstring_server_reset_68
.size nr_cstring_main_reset_68, .-nr_cstring_main_reset_68
.globl nr_cstring_main_restore_16
.type nr_cstring_main_restore_16, @function
.p2align 2
nr_cstring_main_restore_16:
    b nr_cstring_server_restore_16
.size nr_cstring_main_restore_16, .-nr_cstring_main_restore_16
.globl nr_cstring_main_restore_52
.type nr_cstring_main_restore_52, @function
.p2align 2
nr_cstring_main_restore_52:
    b nr_cstring_server_restore_52
.size nr_cstring_main_restore_52, .-nr_cstring_main_restore_52
.globl nr_cstring_main_restore_68
.type nr_cstring_main_restore_68, @function
.p2align 2
nr_cstring_main_restore_68:
    b nr_cstring_server_restore_68
.size nr_cstring_main_restore_68, .-nr_cstring_main_restore_68
.globl nr_cstring_main_saved_16
.type nr_cstring_main_saved_16, @function
.p2align 2
nr_cstring_main_saved_16:
    b nr_cstring_server_saved_16
.size nr_cstring_main_saved_16, .-nr_cstring_main_saved_16
.globl nr_cstring_main_saved_52
.type nr_cstring_main_saved_52, @function
.p2align 2
nr_cstring_main_saved_52:
    b nr_cstring_server_saved_52
.size nr_cstring_main_saved_52, .-nr_cstring_main_saved_52
.globl nr_cstring_main_saved_68
.type nr_cstring_main_saved_68, @function
.p2align 2
nr_cstring_main_saved_68:
    b nr_cstring_server_saved_68
.size nr_cstring_main_saved_68, .-nr_cstring_main_saved_68
.globl nr_cstring_main_set_16
.type nr_cstring_main_set_16, @function
.p2align 2
nr_cstring_main_set_16:
    b nr_cstring_server_set_16
.size nr_cstring_main_set_16, .-nr_cstring_main_set_16
.globl nr_cstring_main_set_52
.type nr_cstring_main_set_52, @function
.p2align 2
nr_cstring_main_set_52:
    b nr_cstring_server_set_52
.size nr_cstring_main_set_52, .-nr_cstring_main_set_52
.globl nr_cstring_main_set_68
.type nr_cstring_main_set_68, @function
.p2align 2
nr_cstring_main_set_68:
    b nr_cstring_server_set_68
.size nr_cstring_main_set_68, .-nr_cstring_main_set_68
.globl pit_motion_capture_abi
.type pit_motion_capture_abi, @function
.p2align 2
pit_motion_capture_abi:
    b _ZN6nr20036server19CrashFrameAuxiliary16capture_0059fdc0EjPKvjj
.size pit_motion_capture_abi, .-pit_motion_capture_abi
.globl reflap_rts_file_change_dir
.type reflap_rts_file_change_dir, @function
.p2align 2
reflap_rts_file_change_dir:
    b _Z9fileChDirPKc
.size reflap_rts_file_change_dir, .-reflap_rts_file_change_dir
.globl reflap_rts_file_close
.type reflap_rts_file_close, @function
.p2align 2
reflap_rts_file_close:
    b _Z9fileCloseP8PapyFile
.size reflap_rts_file_close, .-reflap_rts_file_close
.globl reflap_rts_file_create
.type reflap_rts_file_create, @function
.p2align 2
reflap_rts_file_create:
    b _ZN2nr7physics34rts_archive_create_report_10005c60EPPvPKc
.size reflap_rts_file_create, .-reflap_rts_file_create
.globl reflap_rts_file_delete
.type reflap_rts_file_delete, @function
.p2align 2
reflap_rts_file_delete:
    b _ZN2nr7physics24rts_file_delete_10005d60Ej
.size reflap_rts_file_delete, .-reflap_rts_file_delete
.globl reflap_rts_file_exists
.type reflap_rts_file_exists, @function
.p2align 2
reflap_rts_file_exists:
    b _Z10fileExistsPKc
.size reflap_rts_file_exists, .-reflap_rts_file_exists
.globl reflap_rts_file_get_home_dir
.type reflap_rts_file_get_home_dir, @function
.p2align 2
reflap_rts_file_get_home_dir:
    b _Z14fileGetHomeDirv
.size reflap_rts_file_get_home_dir, .-reflap_rts_file_get_home_dir
.globl reflap_rts_file_write
.type reflap_rts_file_write, @function
.p2align 2
reflap_rts_file_write:
    b _Z9fileWriteP8PapyFilePKvm
.size reflap_rts_file_write, .-reflap_rts_file_write
.globl reflap_rts_file_write_int32
.type reflap_rts_file_write_int32, @function
.p2align 2
reflap_rts_file_write_int32:
    b _ZN2nr7physics29rts_file_write_int32_10006c70EPvi
.size reflap_rts_file_write_int32, .-reflap_rts_file_write_int32
.globl renderer_callback_release_005cfa22
.type renderer_callback_release_005cfa22, @function
.p2align 2
renderer_callback_release_005cfa22:
    b _ZN16PersistentObject7releaseEPS_
.size renderer_callback_release_005cfa22, .-renderer_callback_release_005cfa22
.globl server_apply_summary_grid_words
.type server_apply_summary_grid_words, @function
.p2align 2
server_apply_summary_grid_words:
    b _ZN6nr20036server33apply_summary_grid_entry_00543240EPNS_7network16RecordedGridViewEPviidjjjj
.size server_apply_summary_grid_words, .-server_apply_summary_grid_words
.globl server_construct_profile_005cf812
.type server_construct_profile_005cf812, @function
.p2align 2
server_construct_profile_005cf812:
    b construct_single_stream_10013470
.size server_construct_profile_005cf812, .-server_construct_profile_005cf812
.globl server_get_active_window_import
.type server_get_active_window_import, @function
.p2align 2
server_get_active_window_import:
    b _Z15GetActiveWindowv
.size server_get_active_window_import, .-server_get_active_window_import
.globl server_get_desktop_window_import
.type server_get_desktop_window_import, @function
.p2align 2
server_get_desktop_window_import:
    b _Z16GetDesktopWindowv
.size server_get_desktop_window_import, .-server_get_desktop_window_import
.globl server_get_parent_import
.type server_get_parent_import, @function
.p2align 2
server_get_parent_import:
    b _Z9GetParentPv
.size server_get_parent_import, .-server_get_parent_import
.globl server_get_window_rect_import
.type server_get_window_rect_import, @function
.p2align 2
server_get_window_rect_import:
    b _Z13GetWindowRectPvP4RECT
.size server_get_window_rect_import, .-server_get_window_rect_import
.globl server_pcm_rts_mem_free
.type server_pcm_rts_mem_free, @function
.p2align 2
server_pcm_rts_mem_free:
    b _Z8_memFreePv
.size server_pcm_rts_mem_free, .-server_pcm_rts_mem_free
.globl server_product_version_006e8670
.type server_product_version_006e8670, @function
.p2align 2
server_product_version_006e8670:
    b _Z20productVersionStringv
.size server_product_version_006e8670, .-server_product_version_006e8670
.globl server_read_lane_race_flags
.type server_read_lane_race_flags, @function
.p2align 2
server_read_lane_race_flags:
    b _ZN6nr20036server29read_lane_race_flags_0053d100EPKNS0_17StartupTrackRulesEPhj
.size server_read_lane_race_flags, .-server_read_lane_race_flags
.globl server_remaining_lap_count
.type server_remaining_lap_count, @function
.p2align 2
server_remaining_lap_count:
    b _ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi
.size server_remaining_lap_count, .-server_remaining_lap_count
.globl server_restore_profile_defaults_005cf8fc
.type server_restore_profile_defaults_005cf8fc, @function
.p2align 2
server_restore_profile_defaults_005cf8fc:
    b _ZN2nr7physics37rts_restore_profile_defaults_10010ee0Ei
.size server_restore_profile_defaults_005cf8fc, .-server_restore_profile_defaults_005cf8fc
.globl server_result_lap_count
.type server_result_lap_count, @function
.p2align 2
server_result_lap_count:
    b _ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi
.size server_result_lap_count, .-server_result_lap_count
.globl server_result_test_slow_range
.type server_result_test_slow_range, @function
.p2align 2
server_result_test_slow_range:
    b _ZN6nr20036server24test_slow_range_00536470EPNS0_19TrackRangeDirectoryEPKvi
.size server_result_test_slow_range, .-server_result_test_slow_range
.globl server_season_destroy_005cf7e2
.type server_season_destroy_005cf7e2, @function
.p2align 2
server_season_destroy_005cf7e2:
    b destroy_single_stream_100134d0
.size server_season_destroy_005cf7e2, .-server_season_destroy_005cf7e2
.globl server_season_initialize_005cf7d6
.type server_season_initialize_005cf7d6, @function
.p2align 2
server_season_initialize_005cf7d6:
    b _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
.size server_season_initialize_005cf7d6, .-server_season_initialize_005cf7d6
.globl server_season_uninitialize_005cf7d0
.type server_season_uninitialize_005cf7d0, @function
.p2align 2
server_season_uninitialize_005cf7d0:
    b _ZN12ProfileValue12UninitializeEv
.size server_season_uninitialize_005cf7d0, .-server_season_uninitialize_005cf7d0
.globl server_set_window_pos_import
.type server_set_window_pos_import, @function
.p2align 2
server_set_window_pos_import:
    b _Z12SetWindowPosPvS_iiiij
.size server_set_window_pos_import, .-server_set_window_pos_import
.globl server_show_window_import
.type server_show_window_import, @function
.p2align 2
server_show_window_import:
    b _Z10ShowWindowPvi
.size server_show_window_import, .-server_show_window_import
.globl server_stream_construct_006e862c
.type server_stream_construct_006e862c, @function
.p2align 2
server_stream_construct_006e862c:
    b construct_single_stream_10013470
.size server_stream_construct_006e862c, .-server_stream_construct_006e862c
.globl server_stream_destroy_006e8628
.type server_stream_destroy_006e8628, @function
.p2align 2
server_stream_destroy_006e8628:
    b destroy_single_stream_100134d0
.size server_stream_destroy_006e8628, .-server_stream_destroy_006e8628
.globl server_update_window_import
.type server_update_window_import, @function
.p2align 2
server_update_window_import:
    b _Z12UpdateWindowPv
.size server_update_window_import, .-server_update_window_import
.globl server_window_address_006e8544
.type server_window_address_006e8544, @function
.p2align 2
server_window_address_006e8544:
    b _Z12rtsGetHandlev
.size server_window_address_006e8544, .-server_window_address_006e8544
.globl server_windows_version_006e8534
.type server_windows_version_006e8534, @function
.p2align 2
server_windows_version_006e8534:
    b _Z24versionGetWindowsVersionv
.size server_windows_version_006e8534, .-server_windows_version_006e8534
.globl state_read_track_range_00536170
.type state_read_track_range_00536170, @function
.p2align 2
state_read_track_range_00536170:
    b _ZN6nr20036server25test_track_range_00536170EPNS0_19TrackRangeDirectoryEPKviPv
.size state_read_track_range_00536170, .-state_read_track_range_00536170
.globl vs_raw_0040ecf0
.type vs_raw_0040ecf0, @function
.p2align 2
vs_raw_0040ecf0:
    b _ZN2nr7physics32track_model_group_count_0040ecf0Ev
.size vs_raw_0040ecf0, .-vs_raw_0040ecf0
.globl vs_raw_00410a90
.type vs_raw_00410a90, @function
.p2align 2
vs_raw_00410a90:
    b _ZN6nr20036server37interpolate_track_path_front_00410a90EPKvf
.size vs_raw_00410a90, .-vs_raw_00410a90
.globl vs_raw_00410ae0
.type vs_raw_00410ae0, @function
.p2align 2
vs_raw_00410ae0:
    b _ZN6nr20036server36interpolate_track_path_rear_00410ae0EPKvf
.size vs_raw_00410ae0, .-vs_raw_00410ae0
.globl vs_raw_00413e20
.type vs_raw_00413e20, @function
.p2align 2
vs_raw_00413e20:
    b _ZN6nr20036server30get_track_model_rules_00413e20Ev
.size vs_raw_00413e20, .-vs_raw_00413e20
.globl vs_raw_00415210
.type vs_raw_00415210, @function
.p2align 2
vs_raw_00415210:
    b _ZN6nr20034core28track_session_rules_00415210Ev
.size vs_raw_00415210, .-vs_raw_00415210
.globl vs_raw_00415a30
.type vs_raw_00415a30, @function
.p2align 2
vs_raw_00415a30:
    b _ZN6nr20036server15StageTrackRules27restrict_lap_count_00415a30Ej
.size vs_raw_00415a30, .-vs_raw_00415a30
.globl vs_raw_00417fc0
.type vs_raw_00417fc0, @function
.p2align 2
vs_raw_00417fc0:
    b _ZN6nr20034core17TrackSessionRules13mode_00417fc0Ev
.size vs_raw_00417fc0, .-vs_raw_00417fc0
.globl vs_raw_00434780
.type vs_raw_00434780, @function
.p2align 2
vs_raw_00434780:
    b _ZN6nr20036server31activate_session_model_00434780Ejh
.size vs_raw_00434780, .-vs_raw_00434780
.globl vs_raw_004fabc0
.type vs_raw_004fabc0, @function
.p2align 2
vs_raw_004fabc0:
    b _ZN6nr20034core33write_game_server_report_004fabc0EmPKc
.size vs_raw_004fabc0, .-vs_raw_004fabc0
.globl vs_raw_004fff50
.type vs_raw_004fff50, @function
.p2align 2
vs_raw_004fff50:
    b _ZN2nr7physics24pit_lane_record_004fff50Ei
.size vs_raw_004fff50, .-vs_raw_004fff50
.globl vs_raw_004fff80
.type vs_raw_004fff80, @function
.p2align 2
vs_raw_004fff80:
    b _ZN6nr20036server23pit_lane_speed_004ffa90EPh
.size vs_raw_004fff80, .-vs_raw_004fff80
.globl vs_raw_004fffa0
.type vs_raw_004fffa0, @function
.p2align 2
vs_raw_004fffa0:
    b _ZN6nr20036server22pit_lane_flag_004ffab0EPh
.size vs_raw_004fffa0, .-vs_raw_004fffa0
.globl vs_raw_005099b0
.type vs_raw_005099b0, @function
.p2align 2
vs_raw_005099b0:
    b _ZN6nr20036server18race_mode_005094c0Ev
.size vs_raw_005099b0, .-vs_raw_005099b0
.globl vs_raw_00509a20
.type vs_raw_00509a20, @function
.p2align 2
vs_raw_00509a20:
    b _ZN6nr20036server19race_clock_00509530Ev
.size vs_raw_00509a20, .-vs_raw_00509a20
.globl vs_raw_00509b60
.type vs_raw_00509b60, @function
.p2align 2
vs_raw_00509b60:
    b _ZN6nr20036server31game_server_model_mode_00509670Ei
.size vs_raw_00509b60, .-vs_raw_00509b60
.globl vs_raw_0050a170
.type vs_raw_0050a170, @function
.p2align 2
vs_raw_0050a170:
    b _ZN6nr20036server33evaluate_track_path_drag_00509c80Ef
.size vs_raw_0050a170, .-vs_raw_0050a170
.globl vs_raw_0050a1b0
.type vs_raw_0050a1b0, @function
.p2align 2
vs_raw_0050a1b0:
    b _ZN6nr20036server33evaluate_track_path_rear_00509cc0Ef
.size vs_raw_0050a1b0, .-vs_raw_0050a1b0
.globl vs_raw_0050a1f0
.type vs_raw_0050a1f0, @function
.p2align 2
vs_raw_0050a1f0:
    b _ZN6nr20036server34evaluate_track_path_front_00509d00Ef
.size vs_raw_0050a1f0, .-vs_raw_0050a1f0
.globl vs_raw_005100c0
.type vs_raw_005100c0, @function
.p2align 2
vs_raw_005100c0:
    b _ZN6nr20036server28track_material_grip_0050fbd0Ej
.size vs_raw_005100c0, .-vs_raw_005100c0
.globl vs_raw_00516d3a
.type vs_raw_00516d3a, @function
.p2align 2
vs_raw_00516d3a:
    b _ZN6nr20036server24track_pair_wrap_0051684aEjj
.size vs_raw_00516d3a, .-vs_raw_00516d3a
.globl vs_raw_00516daa
.type vs_raw_00516daa, @function
.p2align 2
vs_raw_00516daa:
    b _ZN6nr20036server32track_pair_forward_wrap_005168baEjj
.size vs_raw_00516daa, .-vs_raw_00516daa
.globl vs_raw_00516e1a
.type vs_raw_00516e1a, @function
.p2align 2
vs_raw_00516e1a:
    b _ZN6nr20036server21track_length_0051692aEv
.size vs_raw_00516e1a, .-vs_raw_00516e1a
.globl vs_raw_0051700a
.type vs_raw_0051700a, @function
.p2align 2
vs_raw_0051700a:
    b _ZN6nr20036server28track_position_wrap_00516b1aEj
.size vs_raw_0051700a, .-vs_raw_0051700a
.globl vs_raw_0051a870
.type vs_raw_0051a870, @function
.p2align 2
vs_raw_0051a870:
    b _ZN6nr20034core20TrackFrameController14query_0051a870EPvjj
.size vs_raw_0051a870, .-vs_raw_0051a870
.globl vs_raw_0051ce70
.type vs_raw_0051ce70, @function
.p2align 2
vs_raw_0051ce70:
    b _ZN6nr20036server39update_track_surface_pose_slot_0051c980EPvPh
.size vs_raw_0051ce70, .-vs_raw_0051ce70
.globl vs_raw_0051ce80
.type vs_raw_0051ce80, @function
.p2align 2
vs_raw_0051ce80:
    b _ZN6nr20036server26neighbor_priority_0051c990EPvPhS2_
.size vs_raw_0051ce80, .-vs_raw_0051ce80
.globl vs_raw_0051cf70
.type vs_raw_0051cf70, @function
.p2align 2
vs_raw_0051cf70:
    b _ZN6nr20036server24report_neighbor_0051ca80EPvPhS2_
.size vs_raw_0051cf70, .-vs_raw_0051cf70
.globl vs_raw_0051cfa0
.type vs_raw_0051cfa0, @function
.p2align 2
vs_raw_0051cfa0:
    b _ZN6nr20036server26classify_neighbor_0051cab0EPvPhS2_
.size vs_raw_0051cfa0, .-vs_raw_0051cfa0
.globl vs_raw_0051d080
.type vs_raw_0051d080, @function
.p2align 2
vs_raw_0051d080:
    b _ZN6nr20036server30report_short_neighbor_0051cb90EPvPhS2_
.size vs_raw_0051d080, .-vs_raw_0051d080
.globl vs_raw_0051d0d0
.type vs_raw_0051d0d0, @function
.p2align 2
vs_raw_0051d0d0:
    b _ZN6nr20036server29report_neighbor_pair_0051cbe0EPvPhS2_
.size vs_raw_0051d0d0, .-vs_raw_0051d0d0
.globl vs_raw_0051db70
.type vs_raw_0051db70, @function
.p2align 2
vs_raw_0051db70:
    b _ZN6nr20036server36apply_pit_motion_correction_0051d680EPh
.size vs_raw_0051db70, .-vs_raw_0051db70
.globl vs_raw_0051dc10
.type vs_raw_0051dc10, @function
.p2align 2
vs_raw_0051dc10:
    b _ZN6nr20036server38counter_rotate_pit_car_motion_0051d720EPh
.size vs_raw_0051dc10, .-vs_raw_0051dc10
.globl vs_raw_0051dd90
.type vs_raw_0051dd90, @function
.p2align 2
vs_raw_0051dd90:
    b _ZN6nr20036server31update_pit_motion_tail_0051d8a0EPhj
.size vs_raw_0051dd90, .-vs_raw_0051dd90
.globl vs_raw_0051f7f0
.type vs_raw_0051f7f0, @function
.p2align 2
vs_raw_0051f7f0:
    b _ZN6nr20036server53dispatch_crash_if_pit_motion_cannot_continue_0051f300EPh
.size vs_raw_0051f7f0, .-vs_raw_0051f7f0
.globl vs_raw_0051fe40
.type vs_raw_0051fe40, @function
.p2align 2
vs_raw_0051fe40:
    b _ZN6nr20036server26activate_switches_0051fe40EPvS1_h
.size vs_raw_0051fe40, .-vs_raw_0051fe40
.globl vs_raw_00520170
.type vs_raw_00520170, @function
.p2align 2
vs_raw_00520170:
    b _ZN6nr20034core24VehicleAuxiliarySwitches15update_00520170Ev
.size vs_raw_00520170, .-vs_raw_00520170
.globl vs_raw_00520260
.type vs_raw_00520260, @function
.p2align 2
vs_raw_00520260:
    b _ZN6nr20034core24VehicleAuxiliarySwitches14start_00520260Ev
.size vs_raw_00520260, .-vs_raw_00520260
.globl vs_raw_00520a50
.type vs_raw_00520a50, @function
.p2align 2
vs_raw_00520a50:
    b _ZN6nr20036server34auxiliary_switches_active_00520a50EPv
.size vs_raw_00520a50, .-vs_raw_00520a50
.globl vs_raw_00520e50
.type vs_raw_00520e50, @function
.p2align 2
vs_raw_00520e50:
    b _ZN6nr20036server28any_switch_activity_00520960EPv
.size vs_raw_00520e50, .-vs_raw_00520e50
.globl vs_raw_00520f40
.type vs_raw_00520f40, @function
.p2align 2
vs_raw_00520f40:
    b _ZN6nr20034core24VehicleAuxiliarySwitches15active_00520f40Ev
.size vs_raw_00520f40, .-vs_raw_00520f40
.globl vs_raw_00520fb0
.type vs_raw_00520fb0, @function
.p2align 2
vs_raw_00520fb0:
    b _ZN6nr20036server30sum_switch_value_loss_00520ac0EPKv
.size vs_raw_00520fb0, .-vs_raw_00520fb0
.globl vs_raw_005215c0
.type vs_raw_005215c0, @function
.p2align 2
vs_raw_005215c0:
    b _ZN6nr20034core23VehicleAuxiliaryControl29update_contact_flags_005215c0Ev
.size vs_raw_005215c0, .-vs_raw_005215c0
.globl vs_raw_00521950
.type vs_raw_00521950, @function
.p2align 2
vs_raw_00521950:
    b _ZN6nr20034core23VehicleAuxiliaryControl24refresh_binding_00521950Ev
.size vs_raw_00521950, .-vs_raw_00521950
.globl vs_raw_00521bc0
.type vs_raw_00521bc0, @function
.p2align 2
vs_raw_00521bc0:
    b _ZN6nr20036server31start_garage_auxiliary_005216d0EPh
.size vs_raw_00521bc0, .-vs_raw_00521bc0
.globl vs_raw_00521ee0
.type vs_raw_00521ee0, @function
.p2align 2
vs_raw_00521ee0:
    b _ZN6nr20034core23VehicleAuxiliaryControl20set_enabled_00521ee0Eh
.size vs_raw_00521ee0, .-vs_raw_00521ee0
.globl vs_raw_00521fe0
.type vs_raw_00521fe0, @function
.p2align 2
vs_raw_00521fe0:
    b _ZN6nr20036server35reset_stage_auxiliary_mode_00521af0EPv
.size vs_raw_00521fe0, .-vs_raw_00521fe0
.globl vs_raw_00522320
.type vs_raw_00522320, @function
.p2align 2
vs_raw_00522320:
    b _ZN6nr20034core23VehicleAuxiliaryControl20finish_mode_00522320Ev
.size vs_raw_00522320, .-vs_raw_00522320
.globl vs_raw_005234b0
.type vs_raw_005234b0, @function
.p2align 2
vs_raw_005234b0:
    b _ZN6nr20034core23VehicleAuxiliaryControl18set_first_005234b0Ehh
.size vs_raw_005234b0, .-vs_raw_005234b0
.globl vs_raw_00523520
.type vs_raw_00523520, @function
.p2align 2
vs_raw_00523520:
    b _ZN6nr20034core23VehicleAuxiliaryControl19set_second_00523520Ehh
.size vs_raw_00523520, .-vs_raw_00523520
.globl vs_raw_005237b0
.type vs_raw_005237b0, @function
.p2align 2
vs_raw_005237b0:
    b _ZN6nr20034core23VehicleAuxiliaryControl17activate_005237b0Eh
.size vs_raw_005237b0, .-vs_raw_005237b0
.globl vs_raw_00523ac0
.type vs_raw_00523ac0, @function
.p2align 2
vs_raw_00523ac0:
    b _ZN6nr20034core23VehicleAuxiliaryControl22snapshot_mode_00523ac0EPv
.size vs_raw_00523ac0, .-vs_raw_00523ac0
.globl vs_raw_00523b00
.type vs_raw_00523b00, @function
.p2align 2
vs_raw_00523b00:
    b _ZN6nr20036server21StageAuxiliaryControl20write_group_00523610EPvjh
.size vs_raw_00523b00, .-vs_raw_00523b00
.globl vs_raw_00527560
.type vs_raw_00527560, @function
.p2align 2
vs_raw_00527560:
    b _ZN6nr20036server27path_segment_speed_00527070EPhS1_j
.size vs_raw_00527560, .-vs_raw_00527560
.globl vs_raw_0052b4c0
.type vs_raw_0052b4c0, @function
.p2align 2
vs_raw_0052b4c0:
    b _ZN6nr20036server37reset_garage_neighbor_events_0052afd0EPh
.size vs_raw_0052b4c0, .-vs_raw_0052b4c0
.globl vs_raw_0052b930
.type vs_raw_0052b930, @function
.p2align 2
vs_raw_0052b930:
    b _ZN6nr20034core17SessionTrackModel15update_0052b930Ev
.size vs_raw_0052b930, .-vs_raw_0052b930
.globl vs_raw_0052e0a0
.type vs_raw_0052e0a0, @function
.p2align 2
vs_raw_0052e0a0:
    b _ZN6nr20036server15CrashTrackModel22activate_bank_0052dbb0Ej
.size vs_raw_0052e0a0, .-vs_raw_0052e0a0
.globl vs_raw_0052f2c0
.type vs_raw_0052f2c0, @function
.p2align 2
vs_raw_0052f2c0:
    b _ZN6nr20036server33compare_track_path_range_0052edd0Efff
.size vs_raw_0052f2c0, .-vs_raw_0052f2c0
.globl vs_raw_0052f7d0
.type vs_raw_0052f7d0, @function
.p2align 2
vs_raw_0052f7d0:
    b _ZN6nr20036server32refresh_pace_car_garage_0052f2e0EPh
.size vs_raw_0052f7d0, .-vs_raw_0052f7d0
.globl vs_raw_00535c90
.type vs_raw_00535c90, @function
.p2align 2
vs_raw_00535c90:
    b _ZN6nr20036server35select_track_range_segment_00535c90EPNS0_19TrackRangeDirectoryEiPi
.size vs_raw_00535c90, .-vs_raw_00535c90
.globl vs_raw_00536270
.type vs_raw_00536270, @function
.p2align 2
vs_raw_00536270:
    b _ZN6nr20036server31test_track_range_point_00536270EPNS0_19TrackRangeDirectoryEPKvPKNS0_15TrackRangePointEiPh
.size vs_raw_00536270, .-vs_raw_00536270
.globl vs_raw_00536280
.type vs_raw_00536280, @function
.p2align 2
vs_raw_00536280:
    b _ZN6nr20036server34resolve_stage_range_point_00535d90EPNS0_19TrackRangeDirectoryEPvi
.size vs_raw_00536280, .-vs_raw_00536280
.globl vs_raw_00538ab0
.type vs_raw_00538ab0, @function
.p2align 2
vs_raw_00538ab0:
    b _ZN6nr20036server24model_interface_005385c0Ev
.size vs_raw_00538ab0, .-vs_raw_00538ab0
.globl vs_raw_00538ac0
.type vs_raw_00538ac0, @function
.p2align 2
vs_raw_00538ac0:
    b _ZN6nr20036server33server_session_interface_005385d0Ev
.size vs_raw_00538ac0, .-vs_raw_00538ac0
.globl vs_raw_00538ae0
.type vs_raw_00538ae0, @function
.p2align 2
vs_raw_00538ae0:
    b _ZN6nr20036server23race_interface_005385f0Ev
.size vs_raw_00538ae0, .-vs_raw_00538ae0
.globl vs_raw_00538b20
.type vs_raw_00538b20, @function
.p2align 2
vs_raw_00538b20:
    b _ZN6nr20036server28background_recorder_00538630Ev
.size vs_raw_00538b20, .-vs_raw_00538b20
.globl vs_raw_00538b40
.type vs_raw_00538b40, @function
.p2align 2
vs_raw_00538b40:
    b _ZN6nr20034core35background_model_interface_00538b40Ev
.size vs_raw_00538b40, .-vs_raw_00538b40
.globl vs_raw_0053b6a0
.type vs_raw_0053b6a0, @function
.p2align 2
vs_raw_0053b6a0:
    b _ZN6nr20036server27query_session_lane_0053b1b0EPNS0_14StartupSessionEPvj
.size vs_raw_0053b6a0, .-vs_raw_0053b6a0
.globl vs_raw_005443c0
.type vs_raw_005443c0, @function
.p2align 2
vs_raw_005443c0:
    b _ZN6nr20036server18lap_count_00543ed0EPKNS0_17StartupLapRecordsEi
.size vs_raw_005443c0, .-vs_raw_005443c0
.globl vs_raw_00544bf0
.type vs_raw_00544bf0, @function
.p2align 2
vs_raw_00544bf0:
    b _ZN6nr20036server27race_configuration_00544700Ev
.size vs_raw_00544bf0, .-vs_raw_00544bf0
.globl vs_raw_00546840
.type vs_raw_00546840, @function
.p2align 2
vs_raw_00546840:
    b _ZN6nr20036server31server_simulation_tick_00546350Ev
.size vs_raw_00546840, .-vs_raw_00546840
.globl vs_raw_005500b0
.type vs_raw_005500b0, @function
.p2align 2
vs_raw_005500b0:
    b _ZN6nr20036server34set_control_pair_override_0054fbc0Eh
.size vs_raw_005500b0, .-vs_raw_005500b0
.globl vs_raw_00567280
.type vs_raw_00567280, @function
.p2align 2
vs_raw_00567280:
    b _ZN6nr20037network30selected_session_kind_00567280Ev
.size vs_raw_00567280, .-vs_raw_00567280
.globl vs_raw_005672e0
.type vs_raw_005672e0, @function
.p2align 2
vs_raw_005672e0:
    b _ZN6nr20037network31controller_stage_thunk_005672e0Ev
.size vs_raw_005672e0, .-vs_raw_005672e0
.globl vs_raw_00567610
.type vs_raw_00567610, @function
.p2align 2
vs_raw_00567610:
    b _ZN6nr20036server25get_model_damage_00567120Ei
.size vs_raw_00567610, .-vs_raw_00567610
.globl vs_raw_005a02b0
.type vs_raw_005a02b0, @function
.p2align 2
vs_raw_005a02b0:
    b _ZN6nr20036server19CrashFrameAuxiliary16capture_0059fdc0EjPKvjj
.size vs_raw_005a02b0, .-vs_raw_005a02b0
.globl vs_raw_005f56b0
.type vs_raw_005f56b0, @function
.p2align 2
vs_raw_005f56b0:
    b _ZN6nr20034core30server_random_uniform_005f51c0Ej
.size vs_raw_005f56b0, .-vs_raw_005f56b0
.globl vs_raw_005f5890
.type vs_raw_005f5890, @function
.p2align 2
vs_raw_005f5890:
    b _ZN6nr20036server23lock_protected_005f53a0EPv
.size vs_raw_005f5890, .-vs_raw_005f5890
.globl vs_raw_005f58a0
.type vs_raw_005f58a0, @function
.p2align 2
vs_raw_005f58a0:
    b _ZN6nr20036server25unlock_protected_005f53b0EPv
.size vs_raw_005f58a0, .-vs_raw_005f58a0
.globl vs_raw_005f5a30
.type vs_raw_005f5a30, @function
.p2align 2
vs_raw_005f5a30:
    b _ZN6nr20034core31forward_track_position_005f5a30EPvPKv
.size vs_raw_005f5a30, .-vs_raw_005f5a30
.globl vs_raw_005f5a60
.type vs_raw_005f5a60, @function
.p2align 2
vs_raw_005f5a60:
    b _ZN6nr20034core31write_track_quaternion_005f5a60EPvPKv
.size vs_raw_005f5a60, .-vs_raw_005f5a60
.globl vs_raw_005f5ac0
.type vs_raw_005f5ac0, @function
.p2align 2
vs_raw_005f5ac0:
    b _ZN6nr20036server27set_track_velocity_005f55d0EjPKvS2_
.size vs_raw_005f5ac0, .-vs_raw_005f5ac0
.globl vs_raw_005f60c0
.type vs_raw_005f60c0, @function
.p2align 2
vs_raw_005f60c0:
    b _ZN6nr20034core28advance_car_samples_005f60c0EPvj
.size vs_raw_005f60c0, .-vs_raw_005f60c0
.globl vs_raw_005f6320
.type vs_raw_005f6320, @function
.p2align 2
vs_raw_005f6320:
    b _ZN6nr20034core26apply_car_samples_005f6320EPvj
.size vs_raw_005f6320, .-vs_raw_005f6320
.globl vs_raw_005f74c0
.type vs_raw_005f74c0, @function
.p2align 2
vs_raw_005f74c0:
    b _ZN6nr20036server35extract_track_frame_angles_005f6fd0EPvS1_S1_PKv
.size vs_raw_005f74c0, .-vs_raw_005f74c0
.globl vs_raw_005f7c50
.type vs_raw_005f7c50, @function
.p2align 2
vs_raw_005f7c50:
    b _ZN6nr20036server22task_get_rate_005f7760Ev
.size vs_raw_005f7c50, .-vs_raw_005f7c50
.globl vs_raw_006c4f81
.type vs_raw_006c4f81, @function
.p2align 2
vs_raw_006c4f81:
    b _ZN6nr20036server15format_006c4a91EPcPKcz
.size vs_raw_006c4f81, .-vs_raw_006c4f81

.section .note.GNU-stack,"",@progbits
#endif
