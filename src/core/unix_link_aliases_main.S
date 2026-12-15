/* Auto-generated portable ELF (x86_64/aarch64) + Mach-O (arm64) link-alias trampolines for NR2003. */
/* 250 function branch trampolines. */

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
/* getToken(char const*, char*, char**) -> nr::physics::rts_get_token_100145e0(char const*, char*, char**) */
.globl __Z8getTokenPKcPcPS1_
.p2align 2
__Z8getTokenPKcPcPS1_:
    b __ZN2nr7physics22rts_get_token_100145e0EPKcPcPS3_
/* fileMkDir(char const*) -> nr::physics::rts_file_mkdir_100061b0(unsigned int) */
.globl __Z9fileMkDirPKc
.p2align 2
__Z9fileMkDirPKc:
    b __ZN2nr7physics23rts_file_mkdir_100061b0Ej
/* main_game_rules_ext::ModelPrepareAccess::rank_0053a580(unsigned int) -> nr2003::core::ModelPrepareInterface::rank_0053a580(unsigned int) */
.globl __ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej
.p2align 2
__ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej:
    b __ZN6nr20034core21ModelPrepareInterface13rank_0053a580Ej
/* main_game_rules_ext::ModelPrepareAccess::find_row_0053a590(unsigned int) -> nr2003::core::ModelPrepareInterface::find_row_0053a590(unsigned int) */
.globl __ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej
.p2align 2
__ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej:
    b __ZN6nr20034core21ModelPrepareInterface17find_row_0053a590Ej
/* main_game_rules_ext::SessionResetTimerRow::reset_timing_0053c5c0() -> nr2003::network::MainNamedResultRow::reset_timing_0053c5c0() */
.globl __ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev
.p2align 2
__ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev:
    b __ZN6nr20037network18MainNamedResultRow21reset_timing_0053c5c0Ev
/* main_track_rules_external::TrackRuleSessionGate::pit_ready_0053a660(int) -> nr2003::core::SessionResultGate::pit_ready_0053a660(int) */
.globl __ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei
.p2align 2
__ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei:
    b __ZN6nr20034core17SessionResultGate18pit_ready_0053a660Ei
/* nr::physics::PitLaneMap::entry_00536280(int) -> nr::physics::pit_lane_entry_00536280(void*, int) */
.globl __ZN2nr7physics10PitLaneMap14entry_00536280Ei
.p2align 2
__ZN2nr7physics10PitLaneMap14entry_00536280Ei:
    b __ZN2nr7physics23pit_lane_entry_00536280EPvi
/* nr::physics::PitLaneMap::contains_range_00536510(float, int) -> nr::physics::contains_range_00536510(nr::physics::PitLaneMap*, float, int) */
.globl __ZN2nr7physics10PitLaneMap23contains_range_00536510Efi
.p2align 2
__ZN2nr7physics10PitLaneMap23contains_range_00536510Efi:
    b __ZN2nr7physics23contains_range_00536510EPNS0_10PitLaneMapEfi
/* nr::physics::PitLaneMap::find_directional_segment_005365c0(void const*, int*) -> nr::physics::find_directional_segment_005365c0(nr::physics::PitLaneMap*, void const*, int*) */
.globl __ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi
.p2align 2
__ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi:
    b __ZN2nr7physics33find_directional_segment_005365c0EPNS0_10PitLaneMapEPKvPi
/* nr::physics::boundary_words(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_boundary_nonnegative_005195d0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj
.p2align 2
__ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj:
    b __ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff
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
/* nr::physics::read_track_length_st0() -> nr::physics::track_length_00516e1a() */
.globl __ZN2nr7physics21read_track_length_st0Ev
.p2align 2
__ZN2nr7physics21read_track_length_st0Ev:
    b __ZN2nr7physics21track_length_00516e1aEv
/* nr::physics::pit_lane_count_00536160(nr::physics::PitLaneMap*) -> nr::physics::PitLaneMap::count_00536160() */
.globl __ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
.p2align 2
__ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE:
    b __ZN2nr7physics10PitLaneMap14count_00536160Ev
/* nr::physics::initialize_segment_words(void const*, unsigned int, int) -> nr::physics::initialize_segment_st0(void const*, unsigned int, int) */
.globl __ZN2nr7physics24initialize_segment_wordsEPKvji
.p2align 2
__ZN2nr7physics24initialize_segment_wordsEPKvji:
    b __ZN2nr7physics22initialize_segment_st0EPKvji
/* nr::physics::build_surface_sample_words(void*, void const*, unsigned int, unsigned int, int) -> nr::physics::build_surface_sample_values_00510100(void*, void const*, float, float, int) */
.globl __ZN2nr7physics26build_surface_sample_wordsEPvPKvjji
.p2align 2
__ZN2nr7physics26build_surface_sample_wordsEPvPKvjji:
    b __ZN2nr7physics36build_surface_sample_values_00510100EPvPKvffi
/* nr::physics::track_material_grip_005100c0(unsigned int) -> track_material_grip_005100c0 */
.globl __ZN2nr7physics28track_material_grip_005100c0Ej
.p2align 2
__ZN2nr7physics28track_material_grip_005100c0Ej:
    b _track_material_grip_005100c0
/* nr::physics::track_material_auxiliary_005100e0(unsigned int) -> track_material_auxiliary_005100e0_impl */
.globl __ZN2nr7physics33track_material_auxiliary_005100e0Ej
.p2align 2
__ZN2nr7physics33track_material_auxiliary_005100e0Ej:
    b _track_material_auxiliary_005100e0_impl
/* nr::physics::track_segments_intersect_words_005124ea(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_segments_intersect_005124ea(float, float, float, float, float, float, float, float) */
.globl __ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
.p2align 2
__ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj:
    b __ZN2nr7physics33track_segments_intersect_005124eaEffffffff
/* nr::physics::wear_abi::model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl __ZN2nr7physics8wear_abi10model_timeEv
.p2align 2
__ZN2nr7physics8wear_abi10model_timeEv:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
/* nr::physics::wear_abi::random_uniform(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl __ZN2nr7physics8wear_abi14random_uniformEj
.p2align 2
__ZN2nr7physics8wear_abi14random_uniformEj:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
/* nr::physics::wear_abi::baseline_weight(void*, int) -> nr2003::core::ModelPreparationWeights::baseline_004f7690(int) */
.globl __ZN2nr7physics8wear_abi15baseline_weightEPvi
.p2align 2
__ZN2nr7physics8wear_abi15baseline_weightEPvi:
    b __ZN6nr20034core23ModelPreparationWeights17baseline_004f7690Ei
/* nr2003::core::search_abi::wrap_position(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core10search_abi13wrap_positionEj
.p2align 2
__ZN6nr20034core10search_abi13wrap_positionEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::search_abi::adjust_surface(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr::physics::adjust_track_surface_00513eaa(void*, unsigned int, float, float, float, float*, float*) */
.globl __ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
.p2align 2
__ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_:
    b __ZN2nr7physics29adjust_track_surface_00513eaaEPvjfffPfS2_
/* nr2003::core::search_abi::boundary_nonnegative(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_boundary_nonnegative_005195d0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.p2align 2
__ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    b __ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff
/* nr2003::core::pit_model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl __ZN6nr20034core14pit_model_timeEv
.p2align 2
__ZN6nr20034core14pit_model_timeEv:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
/* nr2003::core::stop_pair_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl __ZN6nr20034core14stop_pair_wrapEjj
.p2align 2
__ZN6nr20034core14stop_pair_wrapEjj:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* nr2003::core::raw_main_normal(unsigned int) -> nr2003::core::sample_main_normal(unsigned int) */
.globl __ZN6nr20034core15raw_main_normalEj
.p2align 2
__ZN6nr20034core15raw_main_normalEj:
    b __ZN6nr20034core18sample_main_normalEj
/* nr2003::core::stage_pair_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl __ZN6nr20034core15stage_pair_wrapEjj
.p2align 2
__ZN6nr20034core15stage_pair_wrapEjj:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* nr2003::core::TrackFrameDamage::total_0054ba90() -> nr2003::core::track_frame_damage_total_0054ba90(nr2003::core::TrackFrameDamage*, void*) */
.globl __ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev
.p2align 2
__ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev:
    b __ZN6nr20034core33track_frame_damage_total_0054ba90EPNS0_16TrackFrameDamageEPv
/* nr2003::core::pit_stall_random(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl __ZN6nr20034core16pit_stall_randomEj
.p2align 2
__ZN6nr20034core16pit_stall_randomEj:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
/* nr2003::core::stage_track_wrap(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core16stage_track_wrapEj
.p2align 2
__ZN6nr20034core16stage_track_wrapEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::pit_random_normal(unsigned int) -> nr2003::core::sample_main_normal(unsigned int) */
.globl __ZN6nr20034core17pit_random_normalEj
.p2align 2
__ZN6nr20034core17pit_random_normalEj:
    b __ZN6nr20034core18sample_main_normalEj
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
/* nr2003::core::track_convert_abi::adjust(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr::physics::adjust_track_surface_00513eaa(void*, unsigned int, float, float, float, float*, float*) */
.globl __ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
.p2align 2
__ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_:
    b __ZN2nr7physics29adjust_track_surface_00513eaaEPvjfffPfS2_
/* nr2003::core::track_convert_abi::boundary(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_boundary_nonnegative_005195d0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl __ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
.p2align 2
__ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj:
    b __ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff
/* nr2003::core::SeriesProfileValue::destroy_005cfcd2() -> nr2003::core::SeriesProfileValue::destroy_rts_10012810() */
.globl __ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev
.p2align 2
__ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev:
    b __ZN6nr20034core18SeriesProfileValue20destroy_rts_10012810Ev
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
/* nr2003::core::initial_model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl __ZN6nr20034core18initial_model_timeEv
.p2align 2
__ZN6nr20034core18initial_model_timeEv:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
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
/* nr2003::core::track_velocity_abi::calculate_track_frame_words(unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_frame_005f5960(void*, float, float, float) */
.globl __ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj
.p2align 2
__ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj:
    b __ZN2nr7physics30calculate_track_frame_005f5960EPvfff
/* nr2003::core::incident_track_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl __ZN6nr20034core19incident_track_wrapEjj
.p2align 2
__ZN6nr20034core19incident_track_wrapEjj:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* nr2003::core::pacing_forward_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl __ZN6nr20034core19pacing_forward_wrapEjj
.p2align 2
__ZN6nr20034core19pacing_forward_wrapEjj:
    b __ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
/* nr2003::core::wrap_reset_position(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core19wrap_reset_positionEj
.p2align 2
__ZN6nr20034core19wrap_reset_positionEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::derive_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core20derive_wrap_0051700aEj
.p2align 2
__ZN6nr20034core20derive_wrap_0051700aEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::destroy_profile_base(nr2003::core::SeriesProfileValue*) -> nr2003::core::SeriesProfileValue::destroy_rts_10012810() */
.globl __ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE
.p2align 2
__ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE:
    b __ZN6nr20034core18SeriesProfileValue20destroy_rts_10012810Ev
/* nr2003::core::spline_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core20spline_wrap_0051700aEj
.p2align 2
__ZN6nr20034core20spline_wrap_0051700aEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::vehicle_extended_abi::random_uniform_005f56b0(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl __ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej
.p2align 2
__ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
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
/* nr2003::core::controls_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core22controls_wrap_0051700aEj
.p2align 2
__ZN6nr20034core22controls_wrap_0051700aEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::distance_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core22distance_wrap_0051700aEj
.p2align 2
__ZN6nr20034core22distance_wrap_0051700aEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::penalty_race_clock_st0() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl __ZN6nr20034core22penalty_race_clock_st0Ev
.p2align 2
__ZN6nr20034core22penalty_race_clock_st0Ev:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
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
/* nr2003::core::remaining_track_length() -> nr::physics::track_length_00516e1a() */
.globl __ZN6nr20034core22remaining_track_lengthEv
.p2align 2
__ZN6nr20034core22remaining_track_lengthEv:
    b __ZN2nr7physics21track_length_00516e1aEv
/* nr2003::core::single_base_initialize(nr2003::core::SeriesProfileValue*, int, char const*, char const*, char const*, int, int) -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl __ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
.p2align 2
__ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii:
    b __ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
/* nr2003::core::race_neighbor_pair_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl __ZN6nr20034core23race_neighbor_pair_wrapEjj
.p2align 2
__ZN6nr20034core23race_neighbor_pair_wrapEjj:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* nr2003::core::MainSessionResultsBridge::refresh_005398f0() -> nr2003::network::SessionResults::refresh_005398f0() */
.globl __ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev
.p2align 2
__ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev:
    b __ZN6nr20037network14SessionResults16refresh_005398f0Ev
/* nr2003::core::MainSessionResultsBridge::reset_clocks_005397e0() -> nr2003::network::SessionResults::reset_clocks_005397e0() */
.globl __ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev
.p2align 2
__ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev:
    b __ZN6nr20037network14SessionResults21reset_clocks_005397e0Ev
/* nr2003::core::MainSessionResultsBridge::reset_results_00539730() -> nr2003::network::SessionResults::reset_results_00539730() */
.globl __ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev
.p2align 2
__ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev:
    b __ZN6nr20037network14SessionResults22reset_results_00539730Ev
/* nr2003::core::MainSessionResultsBridge::clear_mode_flags_005397d0() -> nr2003::network::SessionResultTransport::clear_mode_flags_005397d0() */
.globl __ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev
.p2align 2
__ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev:
    b __ZN6nr20037network22SessionResultTransport25clear_mode_flags_005397d0Ev
/* nr2003::core::penalty_track_length_st0() -> nr::physics::track_length_00516e1a() */
.globl __ZN6nr20034core24penalty_track_length_st0Ev
.p2align 2
__ZN6nr20034core24penalty_track_length_st0Ev:
    b __ZN2nr7physics21track_length_00516e1aEv
/* nr2003::core::pit_exit_selection_speed(nr2003::core::TrackPitSelection*) -> nr2003::core::TrackPitSelection::speed_004fff80() */
.globl __ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
.p2align 2
__ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE:
    b __ZN6nr20034core17TrackPitSelection14speed_004fff80Ev
/* nr2003::core::session_seconds_005099e0() -> session_seconds_005099e0_impl */
.globl __ZN6nr20034core24session_seconds_005099e0Ev
.p2align 2
__ZN6nr20034core24session_seconds_005099e0Ev:
    b _session_seconds_005099e0_impl
/* nr2003::core::main_auxiliary_sample_st0(nr2003::core::VehicleAuxiliarySwitches*, unsigned int, void const*) -> nr2003::core::VehicleAuxiliarySwitches::sample_00520910(unsigned int, void const*) */
.globl __ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
.p2align 2
__ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv:
    b __ZN6nr20034core24VehicleAuxiliarySwitches15sample_00520910EjPKv
/* nr2003::core::read_cut_course_lap_count(nr::physics::ModelLapRecords const*, int) -> nr::physics::ModelLapRecords::lap_count_005443c0(int) */
.globl __ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi
.p2align 2
__ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi:
    b __ZN2nr7physics15ModelLapRecords18lap_count_005443c0Ei
/* nr2003::core::stage_begin_bank_00578610(void*) -> nr2003::core::ServerModelBank::begin_session_00578610() */
.globl __ZN6nr20034core25stage_begin_bank_00578610EPv
.p2align 2
__ZN6nr20034core25stage_begin_bank_00578610EPv:
    b __ZN6nr20034core15ServerModelBank22begin_session_00578610Ev
/* nr2003::core::construct_autochat_profile(nr2003::core::BoundedStringProfile<80ul>*, int, char const*, char const*, char const*, char*, int, int) -> nr2003::core::construct_80(nr2003::core::BoundedStringProfile<80ul>*, int, char const*, char const*, char const*, char*, int, int) */
.globl __ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
.p2align 2
__ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii:
    b __ZN6nr20034core12construct_80EPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
/* nr2003::core::construct_profile_005cfd02(nr2003::core::SeriesProfileValue*, void*, int, char const*, char const*, char const*, int, int) -> nr::physics::rts_ProfileValue_construct(nr2003::core::SeriesProfileValue*, void*, int, char const*, char const*, char const*, int, int) */
.globl __ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
.p2align 2
__ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii:
    b __ZN2nr7physics26rts_ProfileValue_constructEPN6nr20034core18SeriesProfileValueEPviPKcS7_S7_ii
/* nr2003::core::remaining_rules_model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl __ZN6nr20034core26remaining_rules_model_timeEv
.p2align 2
__ZN6nr20034core26remaining_rules_model_timeEv:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
/* nr2003::core::remaining_rules_track_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl __ZN6nr20034core26remaining_rules_track_wrapEjj
.p2align 2
__ZN6nr20034core26remaining_rules_track_wrapEjj:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* nr2003::core::random_uniform_x87_005f56b0(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl __ZN6nr20034core27random_uniform_x87_005f56b0Ej
.p2align 2
__ZN6nr20034core27random_uniform_x87_005f56b0Ej:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
/* nr2003::core::stage_begin_engine_005a4100(void*, unsigned int, unsigned int, void*) -> nr2003::core::ServerSessionEngine::begin_session_005a4100(unsigned int, unsigned int, void*) */
.globl __ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_
.p2align 2
__ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_:
    b __ZN6nr20034core19ServerSessionEngine22begin_session_005a4100EjjPv
/* nr2003::core::track_pair_forward_wrap_x87(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl __ZN6nr20034core27track_pair_forward_wrap_x87Ejj
.p2align 2
__ZN6nr20034core27track_pair_forward_wrap_x87Ejj:
    b __ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
/* nr2003::core::main_selected_model_0055ab00() -> nr2003::core::selected_server_model_0055ab00() */
.globl __ZN6nr20034core28main_selected_model_0055ab00Ev
.p2align 2
__ZN6nr20034core28main_selected_model_0055ab00Ev:
    b __ZN6nr20034core30selected_server_model_0055ab00Ev
/* nr2003::core::remaining_track_forward_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl __ZN6nr20034core28remaining_track_forward_wrapEjj
.p2align 2
__ZN6nr20034core28remaining_track_forward_wrapEjj:
    b __ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
/* nr2003::core::remaining_track_position_wrap(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20034core29remaining_track_position_wrapEj
.p2align 2
__ZN6nr20034core29remaining_track_position_wrapEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::core::main_auxiliary_damage_scale_st0() -> nr::physics::get_damage_scale_00547ec0() */
.globl __ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
.p2align 2
__ZN6nr20034core31main_auxiliary_damage_scale_st0Ev:
    b __ZN2nr7physics25get_damage_scale_00547ec0Ev
/* nr2003::core::race_neighbor_default_path_limit(void*, void*, unsigned int) -> nr2003::core::TrackPairDefault::limit_00527560(void*, unsigned int) */
.globl __ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j
.p2align 2
__ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j:
    b __ZN6nr20034core16TrackPairDefault14limit_00527560EPvj
/* nr2003::core::race_neighbor_default_path_scale(void*, void*) -> nr2003::core::TrackPairDefault::scale_00527970(void*) */
.globl __ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_
.p2align 2
__ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_:
    b __ZN6nr20034core16TrackPairDefault14scale_00527970EPv
/* nr2003::core::calculate_stage_track_frame_words(void*, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_frame_005f5960(void*, float, float, float) */
.globl __ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj
.p2align 2
__ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj:
    b __ZN2nr7physics30calculate_track_frame_005f5960EPvfff
/* nr2003::core::main_track_rules_model_time_00509a20() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl __ZN6nr20034core36main_track_rules_model_time_00509a20Ev
.p2align 2
__ZN6nr20034core36main_track_rules_model_time_00509a20Ev:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
/* nr2003::core::update_stage_protected_double_0040bde0(void*, double const*) -> nr2003::core::TrackStepProtected::replace_0040bde0(void const*) */
.globl __ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd
.p2align 2
__ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd:
    b __ZN6nr20034core18TrackStepProtected16replace_0040bde0EPKv
/* nr2003::core::main_track_rules_random_uniform_005f56b0(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl __ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej
.p2align 2
__ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
/* nr2003::core::main_track_rules_session_seconds_005099e0() -> session_seconds_005099e0_impl */
.globl __ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev
.p2align 2
__ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev:
    b _session_seconds_005099e0_impl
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
/* nr2003::network::draw_detail::mix_curves(unsigned int volatile*, unsigned int volatile*) -> nr2003::graphics::mix_model_sound_curves_in_frame(unsigned int volatile*, unsigned int volatile*) */
.globl __ZN6nr20037network11draw_detail10mix_curvesEPVjS3_
.p2align 2
__ZN6nr20037network11draw_detail10mix_curvesEPVjS3_:
    b __ZN6nr20038graphics31mix_model_sound_curves_in_frameEPVjS2_
/* nr2003::network::draw_detail::attenuation(unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::graphics::model_track_attenuation_callback_00564ad0(unsigned int, unsigned int, unsigned int, unsigned int) */
.globl __ZN6nr20037network11draw_detail11attenuationEjjjj
.p2align 2
__ZN6nr20037network11draw_detail11attenuationEjjjj:
    b __ZN6nr20038graphics41model_track_attenuation_callback_00564ad0Ejjjj
/* nr2003::network::draw_detail::random_sample(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl __ZN6nr20037network11draw_detail13random_sampleEj
.p2align 2
__ZN6nr20037network11draw_detail13random_sampleEj:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
/* nr2003::network::draw_detail::sample_attenuation(void*, long double (*)(unsigned int, unsigned int, unsigned int, unsigned int)) -> nr2003::graphics::sample_model_track_attenuation_0051658a(void*, long double (*)(unsigned int, unsigned int, unsigned int, unsigned int)) */
.globl __ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE
.p2align 2
__ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE:
    b __ZN6nr20038graphics39sample_model_track_attenuation_0051658aEPvPFejjjjE
/* nr2003::network::frame_event_abi::calculate_track_frame_words(void*, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_frame_005f5960(void*, float, float, float) */
.globl __ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj
.p2align 2
__ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj:
    b __ZN2nr7physics30calculate_track_frame_005f5960EPvfff
/* nr2003::network::RecordedGridView::cell_time_00543880(unsigned int, unsigned int) -> nr2003::network::grid_abi::cell_time_00543880(nr2003::network::RecordedGridView*, unsigned int, unsigned int) */
.globl __ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
.p2align 2
__ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj:
    b __ZN6nr20037network8grid_abi18cell_time_00543880EPNS0_16RecordedGridViewEjj
/* nr2003::network::result_model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl __ZN6nr20037network17result_model_timeEv
.p2align 2
__ZN6nr20037network17result_model_timeEv:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
/* nr2003::network::render_transform_abi::wrap(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl __ZN6nr20037network20render_transform_abi4wrapEj
.p2align 2
__ZN6nr20037network20render_transform_abi4wrapEj:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* nr2003::network::named_forward_distance(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl __ZN6nr20037network22named_forward_distanceEjj
.p2align 2
__ZN6nr20037network22named_forward_distanceEjj:
    b __ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
/* nr2003::network::context_latency_005c32d0(unsigned char*) -> nr2003::core::vehicle_extended_abi::context_latency_005c32d0(unsigned char*) */
.globl __ZN6nr20037network24context_latency_005c32d0EPh
.p2align 2
__ZN6nr20037network24context_latency_005c32d0EPh:
    b __ZN6nr20034core20vehicle_extended_abi24context_latency_005c32d0EPh
/* nr2003::network::model_frame_height_00551890(unsigned int) -> nr2003_network_model_frame_height_00551890_impl */
.globl __ZN6nr20037network27model_frame_height_00551890Ej
.p2align 2
__ZN6nr20037network27model_frame_height_00551890Ej:
    b _nr2003_network_model_frame_height_00551890_impl
/* nr2003::network::model_frame_lateral_00551920(unsigned int) -> nr2003::network::selection_extended_abi::model_frame_lateral_00551920(unsigned int) */
.globl __ZN6nr20037network28model_frame_lateral_00551920Ej
.p2align 2
__ZN6nr20037network28model_frame_lateral_00551920Ej:
    b __ZN6nr20037network22selection_extended_abi28model_frame_lateral_00551920Ej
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
/* car_profile_load_from_memory_005cfec4 -> nr::physics::rts_profile_load_from_memory_10010bc0(int, char const*) */
.globl _car_profile_load_from_memory_005cfec4
.p2align 2
_car_profile_load_from_memory_005cfec4:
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
/* construct_player_defaults -> nr::physics::rts_construct_default_set_10012820(nr::physics::RtsProfileDefaultSet*, void*) */
.globl _construct_player_defaults
.p2align 2
_construct_player_defaults:
    b __ZN2nr7physics34rts_construct_default_set_10012820EPNS0_20RtsProfileDefaultSetEPv
/* destroy_player_defaults -> nr::physics::rts_destroy_default_set_10012840(nr::physics::RtsProfileDefaultSet*, void*) */
.globl _destroy_player_defaults
.p2align 2
_destroy_player_defaults:
    b __ZN2nr7physics32rts_destroy_default_set_10012840EPNS0_20RtsProfileDefaultSetEPv
/* discovery_target_base_found_command -> nr2003::core::SeriesProfileValue::set_found_on_command_line_00401180(bool) */
.globl _discovery_target_base_found_command
.p2align 2
_discovery_target_base_found_command:
    b __ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb
/* discovery_target_base_found_file -> nr2003::core::SeriesProfileValue::set_found_in_file_00401170(bool) */
.globl _discovery_target_base_found_file
.p2align 2
_discovery_target_base_found_file:
    b __ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb
/* discovery_target_base_initialize -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl _discovery_target_base_initialize
.p2align 2
_discovery_target_base_initialize:
    b __ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
/* discovery_target_base_uninitialize -> ProfileValue::Uninitialize() */
.globl _discovery_target_base_uninitialize
.p2align 2
_discovery_target_base_uninitialize:
    b __ZN12ProfileValue12UninitializeEv
/* discovery_target_delete -> nr2003::network::DiscoveryTargetProfile::delete_00423020(unsigned char) */
.globl _discovery_target_delete
.p2align 2
_discovery_target_delete:
    b __ZN6nr20037network22DiscoveryTargetProfile15delete_00423020Eh
/* input_apply_mechanical_fault -> nr::physics::apply_mechanical_fault_0052e8a0(nr::physics::MechanicalFaultTarget*, int, int, int, unsigned char, float) */
.globl _input_apply_mechanical_fault
.p2align 2
_input_apply_mechanical_fault:
    b __ZN2nr7physics31apply_mechanical_fault_0052e8a0EPNS0_21MechanicalFaultTargetEiiihf
/* lap_class_provider_005438c0 -> nr2003::network::RecordedGridView::flag_28_005438c0(unsigned int, unsigned int) */
.globl _lap_class_provider_005438c0
.p2align 2
_lap_class_provider_005438c0:
    b __ZN6nr20037network16RecordedGridView16flag_28_005438c0Ejj
/* lap_crt_provider_006cc08f -> nr2003::core::crt_reallocate_006cc08f(void*, unsigned int) */
.globl _lap_crt_provider_006cc08f
.p2align 2
_lap_crt_provider_006cc08f:
    b __ZN6nr20034core23crt_reallocate_006cc08fEPvj
/* pit_motion_capture_abi -> nr2003::core::CrashFrameAuxiliary::capture_005a02b0(unsigned int, void const*, unsigned int, unsigned int) */
.globl _pit_motion_capture_abi
.p2align 2
_pit_motion_capture_abi:
    b __ZN6nr20034core19CrashFrameAuxiliary16capture_005a02b0EjPKvjj
/* profile_base_found_command -> nr2003::core::SeriesProfileValue::set_found_on_command_line_00401180(bool) */
.globl _profile_base_found_command
.p2align 2
_profile_base_found_command:
    b __ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb
/* profile_base_found_file -> nr2003::core::SeriesProfileValue::set_found_in_file_00401170(bool) */
.globl _profile_base_found_file
.p2align 2
_profile_base_found_file:
    b __ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb
/* profile_base_initialize -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl _profile_base_initialize
.p2align 2
_profile_base_initialize:
    b __ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
/* profile_base_uninitialize -> ProfileValue::Uninitialize() */
.globl _profile_base_uninitialize
.p2align 2
_profile_base_uninitialize:
    b __ZN12ProfileValue12UninitializeEv
/* profile_integer_delete -> nr2003::core::SeriesIntegerProfile::delete_00411220(unsigned char) */
.globl _profile_integer_delete
.p2align 2
_profile_integer_delete:
    b __ZN6nr20034core20SeriesIntegerProfile15delete_00411220Eh
/* profile_name_delete -> nr2003::core::SeriesNameProfile::delete_00446110(unsigned char) */
.globl _profile_name_delete
.p2align 2
_profile_name_delete:
    b __ZN6nr20034core17SeriesNameProfile15delete_00446110Eh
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
/* root_profile_value_constructor -> nr::physics::rts_ProfileValue_construct(nr2003::core::SeriesProfileValue*, void*, int, char const*, char const*, char const*, int, int) */
.globl _root_profile_value_constructor
.p2align 2
_root_profile_value_constructor:
    b __ZN2nr7physics26rts_ProfileValue_constructEPN6nr20034core18SeriesProfileValueEPviPKcS7_S7_ii
/* season_base_found_command -> nr2003::core::SeriesProfileValue::set_found_on_command_line_00401180(bool) */
.globl _season_base_found_command
.p2align 2
_season_base_found_command:
    b __ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb
/* season_base_found_file -> nr2003::core::SeriesProfileValue::set_found_in_file_00401170(bool) */
.globl _season_base_found_file
.p2align 2
_season_base_found_file:
    b __ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb
/* season_base_initialize -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl _season_base_initialize
.p2align 2
_season_base_initialize:
    b __ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
/* season_base_uninitialize -> ProfileValue::Uninitialize() */
.globl _season_base_uninitialize
.p2align 2
_season_base_uninitialize:
    b __ZN12ProfileValue12UninitializeEv
/* track_profile_base_found_command -> nr2003::core::SeriesProfileValue::set_found_on_command_line_00401180(bool) */
.globl _track_profile_base_found_command
.p2align 2
_track_profile_base_found_command:
    b __ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb
/* track_profile_base_found_file -> nr2003::core::SeriesProfileValue::set_found_in_file_00401170(bool) */
.globl _track_profile_base_found_file
.p2align 2
_track_profile_base_found_file:
    b __ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb
/* track_profile_base_initialize -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl _track_profile_base_initialize
.p2align 2
_track_profile_base_initialize:
    b __ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
/* track_profile_base_uninitialize -> ProfileValue::Uninitialize() */
.globl _track_profile_base_uninitialize
.p2align 2
_track_profile_base_uninitialize:
    b __ZN12ProfileValue12UninitializeEv
/* vs_raw_0040ecf0 -> nr::physics::track_model_group_count_0040ecf0() */
.globl _vs_raw_0040ecf0
.p2align 2
_vs_raw_0040ecf0:
    b __ZN2nr7physics32track_model_group_count_0040ecf0Ev
/* vs_raw_00410a90 -> nr::physics::interpolate_track_path_front_00410a90(void const*, float) */
.globl _vs_raw_00410a90
.p2align 2
_vs_raw_00410a90:
    b __ZN2nr7physics37interpolate_track_path_front_00410a90EPKvf
/* vs_raw_00410ae0 -> nr::physics::interpolate_track_path_rear_00410ae0(void const*, float) */
.globl _vs_raw_00410ae0
.p2align 2
_vs_raw_00410ae0:
    b __ZN2nr7physics36interpolate_track_path_rear_00410ae0EPKvf
/* vs_raw_00413e20 -> nr2003::core::get_track_model_rules_00413e20() */
.globl _vs_raw_00413e20
.p2align 2
_vs_raw_00413e20:
    b __ZN6nr20034core30get_track_model_rules_00413e20Ev
/* vs_raw_00415210 -> nr2003::core::track_session_rules_00415210() */
.globl _vs_raw_00415210
.p2align 2
_vs_raw_00415210:
    b __ZN6nr20034core28track_session_rules_00415210Ev
/* vs_raw_00415a30 -> nr2003::core::StageTrackRules::restrict_lap_count_00415a30(unsigned int) */
.globl _vs_raw_00415a30
.p2align 2
_vs_raw_00415a30:
    b __ZN6nr20034core15StageTrackRules27restrict_lap_count_00415a30Ej
/* vs_raw_00417fc0 -> nr2003::core::TrackSessionRules::mode_00417fc0() */
.globl _vs_raw_00417fc0
.p2align 2
_vs_raw_00417fc0:
    b __ZN6nr20034core17TrackSessionRules13mode_00417fc0Ev
/* vs_raw_00434780 -> nr2003::core::activate_session_model_00434780(unsigned int, unsigned char) */
.globl _vs_raw_00434780
.p2align 2
_vs_raw_00434780:
    b __ZN6nr20034core31activate_session_model_00434780Ejh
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
/* vs_raw_004fff80 -> nr2003::core::TrackPitSelection::speed_004fff80() */
.globl _vs_raw_004fff80
.p2align 2
_vs_raw_004fff80:
    b __ZN6nr20034core17TrackPitSelection14speed_004fff80Ev
/* vs_raw_004fffa0 -> nr2003::core::TrackPitSelection::flag_004fffa0() */
.globl _vs_raw_004fffa0
.p2align 2
_vs_raw_004fffa0:
    b __ZN6nr20034core17TrackPitSelection13flag_004fffa0Ev
/* vs_raw_005099b0 -> nr::physics::race_mode_005099b0() */
.globl _vs_raw_005099b0
.p2align 2
_vs_raw_005099b0:
    b __ZN2nr7physics18race_mode_005099b0Ev
/* vs_raw_00509a20 -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _vs_raw_00509a20
.p2align 2
_vs_raw_00509a20:
    b __ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
/* vs_raw_00509b60 -> nr2003::core::game_server_model_mode_00509b60(int) */
.globl _vs_raw_00509b60
.p2align 2
_vs_raw_00509b60:
    b __ZN6nr20034core31game_server_model_mode_00509b60Ei
/* vs_raw_0050a170 -> nr::physics::evaluate_track_path_drag_0050a170(float) */
.globl _vs_raw_0050a170
.p2align 2
_vs_raw_0050a170:
    b __ZN2nr7physics33evaluate_track_path_drag_0050a170Ef
/* vs_raw_0050a1b0 -> nr::physics::evaluate_track_path_rear_0050a1b0(float) */
.globl _vs_raw_0050a1b0
.p2align 2
_vs_raw_0050a1b0:
    b __ZN2nr7physics33evaluate_track_path_rear_0050a1b0Ef
/* vs_raw_0050a1f0 -> nr::physics::evaluate_track_path_front_0050a1f0(float) */
.globl _vs_raw_0050a1f0
.p2align 2
_vs_raw_0050a1f0:
    b __ZN2nr7physics34evaluate_track_path_front_0050a1f0Ef
/* vs_raw_005100c0 -> track_material_grip_005100c0 */
.globl _vs_raw_005100c0
.p2align 2
_vs_raw_005100c0:
    b _track_material_grip_005100c0
/* vs_raw_00516d3a -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _vs_raw_00516d3a
.p2align 2
_vs_raw_00516d3a:
    b __ZN6nr20034core24track_pair_wrap_00516d3aEjj
/* vs_raw_00516daa -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl _vs_raw_00516daa
.p2align 2
_vs_raw_00516daa:
    b __ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
/* vs_raw_00516e1a -> nr::physics::track_length_00516e1a() */
.globl _vs_raw_00516e1a
.p2align 2
_vs_raw_00516e1a:
    b __ZN2nr7physics21track_length_00516e1aEv
/* vs_raw_0051700a -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _vs_raw_0051700a
.p2align 2
_vs_raw_0051700a:
    b __ZN6nr20034core28track_position_wrap_0051700aEj
/* vs_raw_0051a870 -> nr2003::core::TrackFrameController::query_0051a870(void*, unsigned int, unsigned int) */
.globl _vs_raw_0051a870
.p2align 2
_vs_raw_0051a870:
    b __ZN6nr20034core20TrackFrameController14query_0051a870EPvjj
/* vs_raw_0051ce70 -> nr2003::core::update_track_surface_pose_slot_0051ce70(void*, unsigned char*) */
.globl _vs_raw_0051ce70
.p2align 2
_vs_raw_0051ce70:
    b __ZN6nr20034core39update_track_surface_pose_slot_0051ce70EPvPh
/* vs_raw_0051db70 -> nr2003::core::apply_pit_motion_correction_0051db70(unsigned char*) */
.globl _vs_raw_0051db70
.p2align 2
_vs_raw_0051db70:
    b __ZN6nr20034core36apply_pit_motion_correction_0051db70EPh
/* vs_raw_0051dc10 -> nr2003::core::counter_rotate_pit_car_motion_0051dc10(unsigned char*) */
.globl _vs_raw_0051dc10
.p2align 2
_vs_raw_0051dc10:
    b __ZN6nr20034core38counter_rotate_pit_car_motion_0051dc10EPh
/* vs_raw_0051dd90 -> nr2003::core::update_pit_motion_tail_0051dd90(unsigned char*, unsigned int) */
.globl _vs_raw_0051dd90
.p2align 2
_vs_raw_0051dd90:
    b __ZN6nr20034core31update_pit_motion_tail_0051dd90EPhj
/* vs_raw_0051f7f0 -> nr2003::core::dispatch_crash_if_pit_motion_cannot_continue_0051f7f0(unsigned char*) */
.globl _vs_raw_0051f7f0
.p2align 2
_vs_raw_0051f7f0:
    b __ZN6nr20034core53dispatch_crash_if_pit_motion_cannot_continue_0051f7f0EPh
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
/* vs_raw_00520e50 -> nr2003::core::VehicleAuxiliarySwitches::any_active_00520e50() */
.globl _vs_raw_00520e50
.p2align 2
_vs_raw_00520e50:
    b __ZN6nr20034core24VehicleAuxiliarySwitches19any_active_00520e50Ev
/* vs_raw_00520f40 -> nr2003::core::VehicleAuxiliarySwitches::active_00520f40() */
.globl _vs_raw_00520f40
.p2align 2
_vs_raw_00520f40:
    b __ZN6nr20034core24VehicleAuxiliarySwitches15active_00520f40Ev
/* vs_raw_00520fb0 -> nr2003::core::VehicleAuxiliarySwitches::sum_switch_value_loss_00520fb0() */
.globl _vs_raw_00520fb0
.p2align 2
_vs_raw_00520fb0:
    b __ZN6nr20034core24VehicleAuxiliarySwitches30sum_switch_value_loss_00520fb0Ev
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
/* vs_raw_00521bc0 -> nr2003::core::VehicleAuxiliaryControl::start_auxiliary_00521bc0() */
.globl _vs_raw_00521bc0
.p2align 2
_vs_raw_00521bc0:
    b __ZN6nr20034core23VehicleAuxiliaryControl24start_auxiliary_00521bc0Ev
/* vs_raw_00521ee0 -> nr2003::core::VehicleAuxiliaryControl::set_enabled_00521ee0(unsigned char) */
.globl _vs_raw_00521ee0
.p2align 2
_vs_raw_00521ee0:
    b __ZN6nr20034core23VehicleAuxiliaryControl20set_enabled_00521ee0Eh
/* vs_raw_00521fe0 -> nr2003::core::VehicleAuxiliaryControl::reset_mode_00521fe0() */
.globl _vs_raw_00521fe0
.p2align 2
_vs_raw_00521fe0:
    b __ZN6nr20034core23VehicleAuxiliaryControl19reset_mode_00521fe0Ev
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
/* vs_raw_00523b00 -> nr2003::core::VehicleAuxiliaryControl::write_group_00523b00(void*, unsigned int, unsigned char) */
.globl _vs_raw_00523b00
.p2align 2
_vs_raw_00523b00:
    b __ZN6nr20034core23VehicleAuxiliaryControl20write_group_00523b00EPvjh
/* vs_raw_00527560 -> nr2003::core::TrackPairDefault::limit_00527560(void*, unsigned int) */
.globl _vs_raw_00527560
.p2align 2
_vs_raw_00527560:
    b __ZN6nr20034core16TrackPairDefault14limit_00527560EPvj
/* vs_raw_0052b4c0 -> nr2003::core::ModelPreparation::reset_children_0052b4c0() */
.globl _vs_raw_0052b4c0
.p2align 2
_vs_raw_0052b4c0:
    b __ZN6nr20034core16ModelPreparation23reset_children_0052b4c0Ev
/* vs_raw_0052b930 -> nr2003::core::SessionTrackModel::update_0052b930() */
.globl _vs_raw_0052b930
.p2align 2
_vs_raw_0052b930:
    b __ZN6nr20034core17SessionTrackModel15update_0052b930Ev
/* vs_raw_0052e0a0 -> nr2003::core::TrackFrameModel::activate_bank_0052e0a0(unsigned int) */
.globl _vs_raw_0052e0a0
.p2align 2
_vs_raw_0052e0a0:
    b __ZN6nr20034core15TrackFrameModel22activate_bank_0052e0a0Ej
/* vs_raw_0052f2c0 -> nr::physics::compare_track_path_range_0052f2c0(float, float, float) */
.globl _vs_raw_0052f2c0
.p2align 2
_vs_raw_0052f2c0:
    b __ZN2nr7physics33compare_track_path_range_0052f2c0Efff
/* vs_raw_0052f7d0 -> nr2003::core::VehicleGarageModel::refresh_0052f7d0() */
.globl _vs_raw_0052f7d0
.p2align 2
_vs_raw_0052f7d0:
    b __ZN6nr20034core18VehicleGarageModel16refresh_0052f7d0Ev
/* vs_raw_00536280 -> nr::physics::pit_lane_entry_00536280(void*, int) */
.globl _vs_raw_00536280
.p2align 2
_vs_raw_00536280:
    b __ZN2nr7physics23pit_lane_entry_00536280EPvi
/* vs_raw_00538ab0 -> nr::physics::model_interface_00538ab0() */
.globl _vs_raw_00538ab0
.p2align 2
_vs_raw_00538ab0:
    b __ZN2nr7physics24model_interface_00538ab0Ev
/* vs_raw_00538ac0 -> nr2003::core::server_session_interface_00538ac0() */
.globl _vs_raw_00538ac0
.p2align 2
_vs_raw_00538ac0:
    b __ZN6nr20034core33server_session_interface_00538ac0Ev
/* vs_raw_00538ae0 -> nr::physics::race_interface_00538ae0() */
.globl _vs_raw_00538ae0
.p2align 2
_vs_raw_00538ae0:
    b __ZN2nr7physics23race_interface_00538ae0Ev
/* vs_raw_00538b20 -> nr2003::core::server_background_interface_00538b20() */
.globl _vs_raw_00538b20
.p2align 2
_vs_raw_00538b20:
    b __ZN6nr20034core36server_background_interface_00538b20Ev
/* vs_raw_00538b40 -> nr2003::core::background_model_interface_00538b40() */
.globl _vs_raw_00538b40
.p2align 2
_vs_raw_00538b40:
    b __ZN6nr20034core35background_model_interface_00538b40Ev
/* vs_raw_0053b6a0 -> nr2003::core::SessionResetAccess::query_0053b6a0(unsigned int) */
.globl _vs_raw_0053b6a0
.p2align 2
_vs_raw_0053b6a0:
    b __ZN6nr20034core18SessionResetAccess14query_0053b6a0Ej
/* vs_raw_005443c0 -> nr::physics::ModelLapRecords::lap_count_005443c0(int) */
.globl _vs_raw_005443c0
.p2align 2
_vs_raw_005443c0:
    b __ZN2nr7physics15ModelLapRecords18lap_count_005443c0Ei
/* vs_raw_00544bf0 -> nr::physics::race_configuration_00544bf0() */
.globl _vs_raw_00544bf0
.p2align 2
_vs_raw_00544bf0:
    b __ZN2nr7physics27race_configuration_00544bf0Ev
/* vs_raw_00546840 -> nr2003::core::server_simulation_tick_00546840() */
.globl _vs_raw_00546840
.p2align 2
_vs_raw_00546840:
    b __ZN6nr20034core31server_simulation_tick_00546840Ev
/* vs_raw_005500b0 -> nr2003::core::set_control_pair_override_005500b0(unsigned char) */
.globl _vs_raw_005500b0
.p2align 2
_vs_raw_005500b0:
    b __ZN6nr20034core34set_control_pair_override_005500b0Eh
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
/* vs_raw_00567610 -> nr::physics::get_model_damage_00567610(int) */
.globl _vs_raw_00567610
.p2align 2
_vs_raw_00567610:
    b __ZN2nr7physics25get_model_damage_00567610Ei
/* vs_raw_005a02b0 -> nr2003::core::CrashFrameAuxiliary::capture_005a02b0(unsigned int, void const*, unsigned int, unsigned int) */
.globl _vs_raw_005a02b0
.p2align 2
_vs_raw_005a02b0:
    b __ZN6nr20034core19CrashFrameAuxiliary16capture_005a02b0EjPKvjj
/* vs_raw_005f56b0 -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _vs_raw_005f56b0
.p2align 2
_vs_raw_005f56b0:
    b __ZN6nr20034core23random_uniform_005f56b0Ej
/* vs_raw_005f5890 -> nr2003::network::lock_protected_005f5890(void*) */
.globl _vs_raw_005f5890
.p2align 2
_vs_raw_005f5890:
    b __ZN6nr20037network23lock_protected_005f5890EPv
/* vs_raw_005f58a0 -> nr2003::network::unlock_protected_005f58a0(void*) */
.globl _vs_raw_005f58a0
.p2align 2
_vs_raw_005f58a0:
    b __ZN6nr20037network25unlock_protected_005f58a0EPv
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
/* vs_raw_005f5ac0 -> nr2003::core::set_track_velocity_005f5ac0(unsigned int, void const*, void const*) */
.globl _vs_raw_005f5ac0
.p2align 2
_vs_raw_005f5ac0:
    b __ZN6nr20034core27set_track_velocity_005f5ac0EjPKvS2_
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
/* vs_raw_005f74c0 -> nr2003::core::extract_track_frame_angles_005f74c0(void*, void*, void*, void const*) */
.globl _vs_raw_005f74c0
.p2align 2
_vs_raw_005f74c0:
    b __ZN6nr20034core35extract_track_frame_angles_005f74c0EPvS1_S1_PKv
/* vs_raw_005f7c50 -> nr2003::network::task_rate_005f7c50() */
.globl _vs_raw_005f7c50
.p2align 2
_vs_raw_005f7c50:
    b __ZN6nr20037network18task_rate_005f7c50Ev
/* vs_raw_006c4f81 -> nr2003::core::format_006c4f81(char*, char const*, ...) */
.globl _vs_raw_006c4f81
.p2align 2
_vs_raw_006c4f81:
    b __ZN6nr20034core15format_006c4f81EPcPKcz


/* IAT function-pointer slots (data, not trampolines) */
.section __DATA,__const
.globl _buffered_audio_stream_construct
.p2align 3
_buffered_audio_stream_construct:
    .quad _construct_single_stream_10013470
.globl _buffered_audio_stream_destroy
.p2align 3
_buffered_audio_stream_destroy:
    .quad _destroy_single_stream_100134d0
.globl _main_stream_construct_006e962c
.p2align 3
_main_stream_construct_006e962c:
    .quad _construct_single_stream_10013470
.globl _main_stream_destroy_006e9628
.p2align 3
_main_stream_destroy_006e9628:
    .quad _destroy_single_stream_100134d0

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
/* getToken(char const*, char*, char**) -> nr::physics::rts_get_token_100145e0(char const*, char*, char**) */
.globl _Z8getTokenPKcPcPS1_
.type _Z8getTokenPKcPcPS1_, @function
.p2align 4
_Z8getTokenPKcPcPS1_:
    jmp _ZN2nr7physics22rts_get_token_100145e0EPKcPcPS3_@PLT
.size _Z8getTokenPKcPcPS1_, .-_Z8getTokenPKcPcPS1_
/* fileMkDir(char const*) -> nr::physics::rts_file_mkdir_100061b0(unsigned int) */
.globl _Z9fileMkDirPKc
.type _Z9fileMkDirPKc, @function
.p2align 4
_Z9fileMkDirPKc:
    jmp _ZN2nr7physics23rts_file_mkdir_100061b0Ej@PLT
.size _Z9fileMkDirPKc, .-_Z9fileMkDirPKc
/* main_game_rules_ext::ModelPrepareAccess::rank_0053a580(unsigned int) -> nr2003::core::ModelPrepareInterface::rank_0053a580(unsigned int) */
.globl _ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej
.type _ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej, @function
.p2align 4
_ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej:
    jmp _ZN6nr20034core21ModelPrepareInterface13rank_0053a580Ej@PLT
.size _ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej, .-_ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej
/* main_game_rules_ext::ModelPrepareAccess::find_row_0053a590(unsigned int) -> nr2003::core::ModelPrepareInterface::find_row_0053a590(unsigned int) */
.globl _ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej
.type _ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej, @function
.p2align 4
_ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej:
    jmp _ZN6nr20034core21ModelPrepareInterface17find_row_0053a590Ej@PLT
.size _ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej, .-_ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej
/* main_game_rules_ext::SessionResetTimerRow::reset_timing_0053c5c0() -> nr2003::network::MainNamedResultRow::reset_timing_0053c5c0() */
.globl _ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev
.type _ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev, @function
.p2align 4
_ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev:
    jmp _ZN6nr20037network18MainNamedResultRow21reset_timing_0053c5c0Ev@PLT
.size _ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev, .-_ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev
/* main_track_rules_external::TrackRuleSessionGate::pit_ready_0053a660(int) -> nr2003::core::SessionResultGate::pit_ready_0053a660(int) */
.globl _ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei
.type _ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei, @function
.p2align 4
_ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei:
    jmp _ZN6nr20034core17SessionResultGate18pit_ready_0053a660Ei@PLT
.size _ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei, .-_ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei
/* nr::physics::PitLaneMap::entry_00536280(int) -> nr::physics::pit_lane_entry_00536280(void*, int) */
.globl _ZN2nr7physics10PitLaneMap14entry_00536280Ei
.type _ZN2nr7physics10PitLaneMap14entry_00536280Ei, @function
.p2align 4
_ZN2nr7physics10PitLaneMap14entry_00536280Ei:
    jmp _ZN2nr7physics23pit_lane_entry_00536280EPvi@PLT
.size _ZN2nr7physics10PitLaneMap14entry_00536280Ei, .-_ZN2nr7physics10PitLaneMap14entry_00536280Ei
/* nr::physics::PitLaneMap::contains_range_00536510(float, int) -> nr::physics::contains_range_00536510(nr::physics::PitLaneMap*, float, int) */
.globl _ZN2nr7physics10PitLaneMap23contains_range_00536510Efi
.type _ZN2nr7physics10PitLaneMap23contains_range_00536510Efi, @function
.p2align 4
_ZN2nr7physics10PitLaneMap23contains_range_00536510Efi:
    jmp _ZN2nr7physics23contains_range_00536510EPNS0_10PitLaneMapEfi@PLT
.size _ZN2nr7physics10PitLaneMap23contains_range_00536510Efi, .-_ZN2nr7physics10PitLaneMap23contains_range_00536510Efi
/* nr::physics::PitLaneMap::find_directional_segment_005365c0(void const*, int*) -> nr::physics::find_directional_segment_005365c0(nr::physics::PitLaneMap*, void const*, int*) */
.globl _ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi
.type _ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi, @function
.p2align 4
_ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi:
    jmp _ZN2nr7physics33find_directional_segment_005365c0EPNS0_10PitLaneMapEPKvPi@PLT
.size _ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi, .-_ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi
/* nr::physics::boundary_words(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_boundary_nonnegative_005195d0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj
.type _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj, @function
.p2align 4
_ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj:
    jmp _ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff@PLT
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
/* nr::physics::read_track_length_st0() -> nr::physics::track_length_00516e1a() */
.globl _ZN2nr7physics21read_track_length_st0Ev
.type _ZN2nr7physics21read_track_length_st0Ev, @function
.p2align 4
_ZN2nr7physics21read_track_length_st0Ev:
    jmp _ZN2nr7physics21track_length_00516e1aEv@PLT
.size _ZN2nr7physics21read_track_length_st0Ev, .-_ZN2nr7physics21read_track_length_st0Ev
/* nr::physics::pit_lane_count_00536160(nr::physics::PitLaneMap*) -> nr::physics::PitLaneMap::count_00536160() */
.globl _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
.type _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE, @function
.p2align 4
_ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE:
    jmp _ZN2nr7physics10PitLaneMap14count_00536160Ev@PLT
.size _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE, .-_ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
/* nr::physics::initialize_segment_words(void const*, unsigned int, int) -> nr::physics::initialize_segment_st0(void const*, unsigned int, int) */
.globl _ZN2nr7physics24initialize_segment_wordsEPKvji
.type _ZN2nr7physics24initialize_segment_wordsEPKvji, @function
.p2align 4
_ZN2nr7physics24initialize_segment_wordsEPKvji:
    jmp _ZN2nr7physics22initialize_segment_st0EPKvji@PLT
.size _ZN2nr7physics24initialize_segment_wordsEPKvji, .-_ZN2nr7physics24initialize_segment_wordsEPKvji
/* nr::physics::build_surface_sample_words(void*, void const*, unsigned int, unsigned int, int) -> nr::physics::build_surface_sample_values_00510100(void*, void const*, float, float, int) */
.globl _ZN2nr7physics26build_surface_sample_wordsEPvPKvjji
.type _ZN2nr7physics26build_surface_sample_wordsEPvPKvjji, @function
.p2align 4
_ZN2nr7physics26build_surface_sample_wordsEPvPKvjji:
    jmp _ZN2nr7physics36build_surface_sample_values_00510100EPvPKvffi@PLT
.size _ZN2nr7physics26build_surface_sample_wordsEPvPKvjji, .-_ZN2nr7physics26build_surface_sample_wordsEPvPKvjji
/* nr::physics::track_material_grip_005100c0(unsigned int) -> track_material_grip_005100c0 */
.globl _ZN2nr7physics28track_material_grip_005100c0Ej
.type _ZN2nr7physics28track_material_grip_005100c0Ej, @function
.p2align 4
_ZN2nr7physics28track_material_grip_005100c0Ej:
    jmp track_material_grip_005100c0@PLT
.size _ZN2nr7physics28track_material_grip_005100c0Ej, .-_ZN2nr7physics28track_material_grip_005100c0Ej
/* nr::physics::track_material_auxiliary_005100e0(unsigned int) -> track_material_auxiliary_005100e0_impl */
.globl _ZN2nr7physics33track_material_auxiliary_005100e0Ej
.type _ZN2nr7physics33track_material_auxiliary_005100e0Ej, @function
.p2align 4
_ZN2nr7physics33track_material_auxiliary_005100e0Ej:
    jmp track_material_auxiliary_005100e0_impl@PLT
.size _ZN2nr7physics33track_material_auxiliary_005100e0Ej, .-_ZN2nr7physics33track_material_auxiliary_005100e0Ej
/* nr::physics::track_segments_intersect_words_005124ea(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_segments_intersect_005124ea(float, float, float, float, float, float, float, float) */
.globl _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
.type _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj, @function
.p2align 4
_ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj:
    jmp _ZN2nr7physics33track_segments_intersect_005124eaEffffffff@PLT
.size _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj, .-_ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
/* nr::physics::wear_abi::model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _ZN2nr7physics8wear_abi10model_timeEv
.type _ZN2nr7physics8wear_abi10model_timeEv, @function
.p2align 4
_ZN2nr7physics8wear_abi10model_timeEv:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size _ZN2nr7physics8wear_abi10model_timeEv, .-_ZN2nr7physics8wear_abi10model_timeEv
/* nr::physics::wear_abi::random_uniform(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _ZN2nr7physics8wear_abi14random_uniformEj
.type _ZN2nr7physics8wear_abi14random_uniformEj, @function
.p2align 4
_ZN2nr7physics8wear_abi14random_uniformEj:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size _ZN2nr7physics8wear_abi14random_uniformEj, .-_ZN2nr7physics8wear_abi14random_uniformEj
/* nr::physics::wear_abi::baseline_weight(void*, int) -> nr2003::core::ModelPreparationWeights::baseline_004f7690(int) */
.globl _ZN2nr7physics8wear_abi15baseline_weightEPvi
.type _ZN2nr7physics8wear_abi15baseline_weightEPvi, @function
.p2align 4
_ZN2nr7physics8wear_abi15baseline_weightEPvi:
    jmp _ZN6nr20034core23ModelPreparationWeights17baseline_004f7690Ei@PLT
.size _ZN2nr7physics8wear_abi15baseline_weightEPvi, .-_ZN2nr7physics8wear_abi15baseline_weightEPvi
/* nr2003::core::search_abi::wrap_position(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core10search_abi13wrap_positionEj
.type _ZN6nr20034core10search_abi13wrap_positionEj, @function
.p2align 4
_ZN6nr20034core10search_abi13wrap_positionEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core10search_abi13wrap_positionEj, .-_ZN6nr20034core10search_abi13wrap_positionEj
/* nr2003::core::search_abi::adjust_surface(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr::physics::adjust_track_surface_00513eaa(void*, unsigned int, float, float, float, float*, float*) */
.globl _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
.type _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_, @function
.p2align 4
_ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_:
    jmp _ZN2nr7physics29adjust_track_surface_00513eaaEPvjfffPfS2_@PLT
.size _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_, .-_ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
/* nr2003::core::search_abi::boundary_nonnegative(nr::physics::TrackBoundary*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_boundary_nonnegative_005195d0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.type _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, @function
.p2align 4
_ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    jmp _ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff@PLT
.size _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, .-_ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
/* nr2003::core::pit_model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _ZN6nr20034core14pit_model_timeEv
.type _ZN6nr20034core14pit_model_timeEv, @function
.p2align 4
_ZN6nr20034core14pit_model_timeEv:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size _ZN6nr20034core14pit_model_timeEv, .-_ZN6nr20034core14pit_model_timeEv
/* nr2003::core::stop_pair_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _ZN6nr20034core14stop_pair_wrapEjj
.type _ZN6nr20034core14stop_pair_wrapEjj, @function
.p2align 4
_ZN6nr20034core14stop_pair_wrapEjj:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size _ZN6nr20034core14stop_pair_wrapEjj, .-_ZN6nr20034core14stop_pair_wrapEjj
/* nr2003::core::raw_main_normal(unsigned int) -> nr2003::core::sample_main_normal(unsigned int) */
.globl _ZN6nr20034core15raw_main_normalEj
.type _ZN6nr20034core15raw_main_normalEj, @function
.p2align 4
_ZN6nr20034core15raw_main_normalEj:
    jmp _ZN6nr20034core18sample_main_normalEj@PLT
.size _ZN6nr20034core15raw_main_normalEj, .-_ZN6nr20034core15raw_main_normalEj
/* nr2003::core::stage_pair_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _ZN6nr20034core15stage_pair_wrapEjj
.type _ZN6nr20034core15stage_pair_wrapEjj, @function
.p2align 4
_ZN6nr20034core15stage_pair_wrapEjj:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size _ZN6nr20034core15stage_pair_wrapEjj, .-_ZN6nr20034core15stage_pair_wrapEjj
/* nr2003::core::TrackFrameDamage::total_0054ba90() -> nr2003::core::track_frame_damage_total_0054ba90(nr2003::core::TrackFrameDamage*, void*) */
.globl _ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev
.type _ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev, @function
.p2align 4
_ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev:
    jmp _ZN6nr20034core33track_frame_damage_total_0054ba90EPNS0_16TrackFrameDamageEPv@PLT
.size _ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev, .-_ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev
/* nr2003::core::pit_stall_random(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _ZN6nr20034core16pit_stall_randomEj
.type _ZN6nr20034core16pit_stall_randomEj, @function
.p2align 4
_ZN6nr20034core16pit_stall_randomEj:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size _ZN6nr20034core16pit_stall_randomEj, .-_ZN6nr20034core16pit_stall_randomEj
/* nr2003::core::stage_track_wrap(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core16stage_track_wrapEj
.type _ZN6nr20034core16stage_track_wrapEj, @function
.p2align 4
_ZN6nr20034core16stage_track_wrapEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core16stage_track_wrapEj, .-_ZN6nr20034core16stage_track_wrapEj
/* nr2003::core::pit_random_normal(unsigned int) -> nr2003::core::sample_main_normal(unsigned int) */
.globl _ZN6nr20034core17pit_random_normalEj
.type _ZN6nr20034core17pit_random_normalEj, @function
.p2align 4
_ZN6nr20034core17pit_random_normalEj:
    jmp _ZN6nr20034core18sample_main_normalEj@PLT
.size _ZN6nr20034core17pit_random_normalEj, .-_ZN6nr20034core17pit_random_normalEj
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
/* nr2003::core::track_convert_abi::adjust(void*, unsigned int, unsigned int, unsigned int, unsigned int, float*, float*) -> nr::physics::adjust_track_surface_00513eaa(void*, unsigned int, float, float, float, float*, float*) */
.globl _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
.type _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_, @function
.p2align 4
_ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_:
    jmp _ZN2nr7physics29adjust_track_surface_00513eaaEPvjfffPfS2_@PLT
.size _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_, .-_ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
/* nr2003::core::track_convert_abi::boundary(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::track_boundary_nonnegative_005195d0(nr::physics::TrackBoundary*, float, float, float, float) */
.globl _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
.type _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj, @function
.p2align 4
_ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj:
    jmp _ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff@PLT
.size _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj, .-_ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
/* nr2003::core::SeriesProfileValue::destroy_005cfcd2() -> nr2003::core::SeriesProfileValue::destroy_rts_10012810() */
.globl _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev
.type _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev, @function
.p2align 4
_ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev:
    jmp _ZN6nr20034core18SeriesProfileValue20destroy_rts_10012810Ev@PLT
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
/* nr2003::core::initial_model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _ZN6nr20034core18initial_model_timeEv
.type _ZN6nr20034core18initial_model_timeEv, @function
.p2align 4
_ZN6nr20034core18initial_model_timeEv:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size _ZN6nr20034core18initial_model_timeEv, .-_ZN6nr20034core18initial_model_timeEv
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
/* nr2003::core::track_velocity_abi::calculate_track_frame_words(unsigned int, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_frame_005f5960(void*, float, float, float) */
.globl _ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj
.type _ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj, @function
.p2align 4
_ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj:
    jmp _ZN2nr7physics30calculate_track_frame_005f5960EPvfff@PLT
.size _ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj, .-_ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj
/* nr2003::core::incident_track_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _ZN6nr20034core19incident_track_wrapEjj
.type _ZN6nr20034core19incident_track_wrapEjj, @function
.p2align 4
_ZN6nr20034core19incident_track_wrapEjj:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size _ZN6nr20034core19incident_track_wrapEjj, .-_ZN6nr20034core19incident_track_wrapEjj
/* nr2003::core::pacing_forward_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl _ZN6nr20034core19pacing_forward_wrapEjj
.type _ZN6nr20034core19pacing_forward_wrapEjj, @function
.p2align 4
_ZN6nr20034core19pacing_forward_wrapEjj:
    jmp _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj@PLT
.size _ZN6nr20034core19pacing_forward_wrapEjj, .-_ZN6nr20034core19pacing_forward_wrapEjj
/* nr2003::core::wrap_reset_position(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core19wrap_reset_positionEj
.type _ZN6nr20034core19wrap_reset_positionEj, @function
.p2align 4
_ZN6nr20034core19wrap_reset_positionEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core19wrap_reset_positionEj, .-_ZN6nr20034core19wrap_reset_positionEj
/* nr2003::core::derive_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core20derive_wrap_0051700aEj
.type _ZN6nr20034core20derive_wrap_0051700aEj, @function
.p2align 4
_ZN6nr20034core20derive_wrap_0051700aEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core20derive_wrap_0051700aEj, .-_ZN6nr20034core20derive_wrap_0051700aEj
/* nr2003::core::destroy_profile_base(nr2003::core::SeriesProfileValue*) -> nr2003::core::SeriesProfileValue::destroy_rts_10012810() */
.globl _ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE
.type _ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE, @function
.p2align 4
_ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE:
    jmp _ZN6nr20034core18SeriesProfileValue20destroy_rts_10012810Ev@PLT
.size _ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE, .-_ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE
/* nr2003::core::spline_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core20spline_wrap_0051700aEj
.type _ZN6nr20034core20spline_wrap_0051700aEj, @function
.p2align 4
_ZN6nr20034core20spline_wrap_0051700aEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core20spline_wrap_0051700aEj, .-_ZN6nr20034core20spline_wrap_0051700aEj
/* nr2003::core::vehicle_extended_abi::random_uniform_005f56b0(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej
.type _ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej, @function
.p2align 4
_ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size _ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej, .-_ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej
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
/* nr2003::core::controls_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core22controls_wrap_0051700aEj
.type _ZN6nr20034core22controls_wrap_0051700aEj, @function
.p2align 4
_ZN6nr20034core22controls_wrap_0051700aEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core22controls_wrap_0051700aEj, .-_ZN6nr20034core22controls_wrap_0051700aEj
/* nr2003::core::distance_wrap_0051700a(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core22distance_wrap_0051700aEj
.type _ZN6nr20034core22distance_wrap_0051700aEj, @function
.p2align 4
_ZN6nr20034core22distance_wrap_0051700aEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core22distance_wrap_0051700aEj, .-_ZN6nr20034core22distance_wrap_0051700aEj
/* nr2003::core::penalty_race_clock_st0() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _ZN6nr20034core22penalty_race_clock_st0Ev
.type _ZN6nr20034core22penalty_race_clock_st0Ev, @function
.p2align 4
_ZN6nr20034core22penalty_race_clock_st0Ev:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size _ZN6nr20034core22penalty_race_clock_st0Ev, .-_ZN6nr20034core22penalty_race_clock_st0Ev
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
/* nr2003::core::remaining_track_length() -> nr::physics::track_length_00516e1a() */
.globl _ZN6nr20034core22remaining_track_lengthEv
.type _ZN6nr20034core22remaining_track_lengthEv, @function
.p2align 4
_ZN6nr20034core22remaining_track_lengthEv:
    jmp _ZN2nr7physics21track_length_00516e1aEv@PLT
.size _ZN6nr20034core22remaining_track_lengthEv, .-_ZN6nr20034core22remaining_track_lengthEv
/* nr2003::core::single_base_initialize(nr2003::core::SeriesProfileValue*, int, char const*, char const*, char const*, int, int) -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
.type _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii, @function
.p2align 4
_ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii:
    jmp _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_@PLT
.size _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii, .-_ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
/* nr2003::core::race_neighbor_pair_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _ZN6nr20034core23race_neighbor_pair_wrapEjj
.type _ZN6nr20034core23race_neighbor_pair_wrapEjj, @function
.p2align 4
_ZN6nr20034core23race_neighbor_pair_wrapEjj:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size _ZN6nr20034core23race_neighbor_pair_wrapEjj, .-_ZN6nr20034core23race_neighbor_pair_wrapEjj
/* nr2003::core::MainSessionResultsBridge::refresh_005398f0() -> nr2003::network::SessionResults::refresh_005398f0() */
.globl _ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev
.type _ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev, @function
.p2align 4
_ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev:
    jmp _ZN6nr20037network14SessionResults16refresh_005398f0Ev@PLT
.size _ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev, .-_ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev
/* nr2003::core::MainSessionResultsBridge::reset_clocks_005397e0() -> nr2003::network::SessionResults::reset_clocks_005397e0() */
.globl _ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev
.type _ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev, @function
.p2align 4
_ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev:
    jmp _ZN6nr20037network14SessionResults21reset_clocks_005397e0Ev@PLT
.size _ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev, .-_ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev
/* nr2003::core::MainSessionResultsBridge::reset_results_00539730() -> nr2003::network::SessionResults::reset_results_00539730() */
.globl _ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev
.type _ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev, @function
.p2align 4
_ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev:
    jmp _ZN6nr20037network14SessionResults22reset_results_00539730Ev@PLT
.size _ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev, .-_ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev
/* nr2003::core::MainSessionResultsBridge::clear_mode_flags_005397d0() -> nr2003::network::SessionResultTransport::clear_mode_flags_005397d0() */
.globl _ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev
.type _ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev, @function
.p2align 4
_ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev:
    jmp _ZN6nr20037network22SessionResultTransport25clear_mode_flags_005397d0Ev@PLT
.size _ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev, .-_ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev
/* nr2003::core::penalty_track_length_st0() -> nr::physics::track_length_00516e1a() */
.globl _ZN6nr20034core24penalty_track_length_st0Ev
.type _ZN6nr20034core24penalty_track_length_st0Ev, @function
.p2align 4
_ZN6nr20034core24penalty_track_length_st0Ev:
    jmp _ZN2nr7physics21track_length_00516e1aEv@PLT
.size _ZN6nr20034core24penalty_track_length_st0Ev, .-_ZN6nr20034core24penalty_track_length_st0Ev
/* nr2003::core::pit_exit_selection_speed(nr2003::core::TrackPitSelection*) -> nr2003::core::TrackPitSelection::speed_004fff80() */
.globl _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
.type _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE, @function
.p2align 4
_ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE:
    jmp _ZN6nr20034core17TrackPitSelection14speed_004fff80Ev@PLT
.size _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE, .-_ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
/* nr2003::core::session_seconds_005099e0() -> session_seconds_005099e0_impl */
.globl _ZN6nr20034core24session_seconds_005099e0Ev
.type _ZN6nr20034core24session_seconds_005099e0Ev, @function
.p2align 4
_ZN6nr20034core24session_seconds_005099e0Ev:
    jmp session_seconds_005099e0_impl@PLT
.size _ZN6nr20034core24session_seconds_005099e0Ev, .-_ZN6nr20034core24session_seconds_005099e0Ev
/* nr2003::core::main_auxiliary_sample_st0(nr2003::core::VehicleAuxiliarySwitches*, unsigned int, void const*) -> nr2003::core::VehicleAuxiliarySwitches::sample_00520910(unsigned int, void const*) */
.globl _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
.type _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv, @function
.p2align 4
_ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv:
    jmp _ZN6nr20034core24VehicleAuxiliarySwitches15sample_00520910EjPKv@PLT
.size _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv, .-_ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
/* nr2003::core::read_cut_course_lap_count(nr::physics::ModelLapRecords const*, int) -> nr::physics::ModelLapRecords::lap_count_005443c0(int) */
.globl _ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi
.type _ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi, @function
.p2align 4
_ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi:
    jmp _ZN2nr7physics15ModelLapRecords18lap_count_005443c0Ei@PLT
.size _ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi, .-_ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi
/* nr2003::core::stage_begin_bank_00578610(void*) -> nr2003::core::ServerModelBank::begin_session_00578610() */
.globl _ZN6nr20034core25stage_begin_bank_00578610EPv
.type _ZN6nr20034core25stage_begin_bank_00578610EPv, @function
.p2align 4
_ZN6nr20034core25stage_begin_bank_00578610EPv:
    jmp _ZN6nr20034core15ServerModelBank22begin_session_00578610Ev@PLT
.size _ZN6nr20034core25stage_begin_bank_00578610EPv, .-_ZN6nr20034core25stage_begin_bank_00578610EPv
/* nr2003::core::construct_autochat_profile(nr2003::core::BoundedStringProfile<80ul>*, int, char const*, char const*, char const*, char*, int, int) -> nr2003::core::construct_80(nr2003::core::BoundedStringProfile<80ul>*, int, char const*, char const*, char const*, char*, int, int) */
.globl _ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
.type _ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii, @function
.p2align 4
_ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii:
    jmp _ZN6nr20034core12construct_80EPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii@PLT
.size _ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii, .-_ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
/* nr2003::core::construct_profile_005cfd02(nr2003::core::SeriesProfileValue*, void*, int, char const*, char const*, char const*, int, int) -> nr::physics::rts_ProfileValue_construct(nr2003::core::SeriesProfileValue*, void*, int, char const*, char const*, char const*, int, int) */
.globl _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
.type _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii, @function
.p2align 4
_ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii:
    jmp _ZN2nr7physics26rts_ProfileValue_constructEPN6nr20034core18SeriesProfileValueEPviPKcS7_S7_ii@PLT
.size _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii, .-_ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
/* nr2003::core::remaining_rules_model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _ZN6nr20034core26remaining_rules_model_timeEv
.type _ZN6nr20034core26remaining_rules_model_timeEv, @function
.p2align 4
_ZN6nr20034core26remaining_rules_model_timeEv:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size _ZN6nr20034core26remaining_rules_model_timeEv, .-_ZN6nr20034core26remaining_rules_model_timeEv
/* nr2003::core::remaining_rules_track_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl _ZN6nr20034core26remaining_rules_track_wrapEjj
.type _ZN6nr20034core26remaining_rules_track_wrapEjj, @function
.p2align 4
_ZN6nr20034core26remaining_rules_track_wrapEjj:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size _ZN6nr20034core26remaining_rules_track_wrapEjj, .-_ZN6nr20034core26remaining_rules_track_wrapEjj
/* nr2003::core::random_uniform_x87_005f56b0(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _ZN6nr20034core27random_uniform_x87_005f56b0Ej
.type _ZN6nr20034core27random_uniform_x87_005f56b0Ej, @function
.p2align 4
_ZN6nr20034core27random_uniform_x87_005f56b0Ej:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size _ZN6nr20034core27random_uniform_x87_005f56b0Ej, .-_ZN6nr20034core27random_uniform_x87_005f56b0Ej
/* nr2003::core::stage_begin_engine_005a4100(void*, unsigned int, unsigned int, void*) -> nr2003::core::ServerSessionEngine::begin_session_005a4100(unsigned int, unsigned int, void*) */
.globl _ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_
.type _ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_, @function
.p2align 4
_ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_:
    jmp _ZN6nr20034core19ServerSessionEngine22begin_session_005a4100EjjPv@PLT
.size _ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_, .-_ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_
/* nr2003::core::track_pair_forward_wrap_x87(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl _ZN6nr20034core27track_pair_forward_wrap_x87Ejj
.type _ZN6nr20034core27track_pair_forward_wrap_x87Ejj, @function
.p2align 4
_ZN6nr20034core27track_pair_forward_wrap_x87Ejj:
    jmp _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj@PLT
.size _ZN6nr20034core27track_pair_forward_wrap_x87Ejj, .-_ZN6nr20034core27track_pair_forward_wrap_x87Ejj
/* nr2003::core::main_selected_model_0055ab00() -> nr2003::core::selected_server_model_0055ab00() */
.globl _ZN6nr20034core28main_selected_model_0055ab00Ev
.type _ZN6nr20034core28main_selected_model_0055ab00Ev, @function
.p2align 4
_ZN6nr20034core28main_selected_model_0055ab00Ev:
    jmp _ZN6nr20034core30selected_server_model_0055ab00Ev@PLT
.size _ZN6nr20034core28main_selected_model_0055ab00Ev, .-_ZN6nr20034core28main_selected_model_0055ab00Ev
/* nr2003::core::remaining_track_forward_wrap(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl _ZN6nr20034core28remaining_track_forward_wrapEjj
.type _ZN6nr20034core28remaining_track_forward_wrapEjj, @function
.p2align 4
_ZN6nr20034core28remaining_track_forward_wrapEjj:
    jmp _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj@PLT
.size _ZN6nr20034core28remaining_track_forward_wrapEjj, .-_ZN6nr20034core28remaining_track_forward_wrapEjj
/* nr2003::core::remaining_track_position_wrap(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20034core29remaining_track_position_wrapEj
.type _ZN6nr20034core29remaining_track_position_wrapEj, @function
.p2align 4
_ZN6nr20034core29remaining_track_position_wrapEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20034core29remaining_track_position_wrapEj, .-_ZN6nr20034core29remaining_track_position_wrapEj
/* nr2003::core::main_auxiliary_damage_scale_st0() -> nr::physics::get_damage_scale_00547ec0() */
.globl _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
.type _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev, @function
.p2align 4
_ZN6nr20034core31main_auxiliary_damage_scale_st0Ev:
    jmp _ZN2nr7physics25get_damage_scale_00547ec0Ev@PLT
.size _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev, .-_ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
/* nr2003::core::race_neighbor_default_path_limit(void*, void*, unsigned int) -> nr2003::core::TrackPairDefault::limit_00527560(void*, unsigned int) */
.globl _ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j
.type _ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j, @function
.p2align 4
_ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j:
    jmp _ZN6nr20034core16TrackPairDefault14limit_00527560EPvj@PLT
.size _ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j, .-_ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j
/* nr2003::core::race_neighbor_default_path_scale(void*, void*) -> nr2003::core::TrackPairDefault::scale_00527970(void*) */
.globl _ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_
.type _ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_, @function
.p2align 4
_ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_:
    jmp _ZN6nr20034core16TrackPairDefault14scale_00527970EPv@PLT
.size _ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_, .-_ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_
/* nr2003::core::calculate_stage_track_frame_words(void*, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_frame_005f5960(void*, float, float, float) */
.globl _ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj
.type _ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj, @function
.p2align 4
_ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj:
    jmp _ZN2nr7physics30calculate_track_frame_005f5960EPvfff@PLT
.size _ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj, .-_ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj
/* nr2003::core::main_track_rules_model_time_00509a20() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _ZN6nr20034core36main_track_rules_model_time_00509a20Ev
.type _ZN6nr20034core36main_track_rules_model_time_00509a20Ev, @function
.p2align 4
_ZN6nr20034core36main_track_rules_model_time_00509a20Ev:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size _ZN6nr20034core36main_track_rules_model_time_00509a20Ev, .-_ZN6nr20034core36main_track_rules_model_time_00509a20Ev
/* nr2003::core::update_stage_protected_double_0040bde0(void*, double const*) -> nr2003::core::TrackStepProtected::replace_0040bde0(void const*) */
.globl _ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd
.type _ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd, @function
.p2align 4
_ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd:
    jmp _ZN6nr20034core18TrackStepProtected16replace_0040bde0EPKv@PLT
.size _ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd, .-_ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd
/* nr2003::core::main_track_rules_random_uniform_005f56b0(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej
.type _ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej, @function
.p2align 4
_ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size _ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej, .-_ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej
/* nr2003::core::main_track_rules_session_seconds_005099e0() -> session_seconds_005099e0_impl */
.globl _ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev
.type _ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev, @function
.p2align 4
_ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev:
    jmp session_seconds_005099e0_impl@PLT
.size _ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev, .-_ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev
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
/* nr2003::network::draw_detail::mix_curves(unsigned int volatile*, unsigned int volatile*) -> nr2003::graphics::mix_model_sound_curves_in_frame(unsigned int volatile*, unsigned int volatile*) */
.globl _ZN6nr20037network11draw_detail10mix_curvesEPVjS3_
.type _ZN6nr20037network11draw_detail10mix_curvesEPVjS3_, @function
.p2align 4
_ZN6nr20037network11draw_detail10mix_curvesEPVjS3_:
    jmp _ZN6nr20038graphics31mix_model_sound_curves_in_frameEPVjS2_@PLT
.size _ZN6nr20037network11draw_detail10mix_curvesEPVjS3_, .-_ZN6nr20037network11draw_detail10mix_curvesEPVjS3_
/* nr2003::network::draw_detail::attenuation(unsigned int, unsigned int, unsigned int, unsigned int) -> nr2003::graphics::model_track_attenuation_callback_00564ad0(unsigned int, unsigned int, unsigned int, unsigned int) */
.globl _ZN6nr20037network11draw_detail11attenuationEjjjj
.type _ZN6nr20037network11draw_detail11attenuationEjjjj, @function
.p2align 4
_ZN6nr20037network11draw_detail11attenuationEjjjj:
    jmp _ZN6nr20038graphics41model_track_attenuation_callback_00564ad0Ejjjj@PLT
.size _ZN6nr20037network11draw_detail11attenuationEjjjj, .-_ZN6nr20037network11draw_detail11attenuationEjjjj
/* nr2003::network::draw_detail::random_sample(unsigned int) -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl _ZN6nr20037network11draw_detail13random_sampleEj
.type _ZN6nr20037network11draw_detail13random_sampleEj, @function
.p2align 4
_ZN6nr20037network11draw_detail13random_sampleEj:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size _ZN6nr20037network11draw_detail13random_sampleEj, .-_ZN6nr20037network11draw_detail13random_sampleEj
/* nr2003::network::draw_detail::sample_attenuation(void*, long double (*)(unsigned int, unsigned int, unsigned int, unsigned int)) -> nr2003::graphics::sample_model_track_attenuation_0051658a(void*, long double (*)(unsigned int, unsigned int, unsigned int, unsigned int)) */
.globl _ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE
.type _ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE, @function
.p2align 4
_ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE:
    jmp _ZN6nr20038graphics39sample_model_track_attenuation_0051658aEPvPFejjjjE@PLT
.size _ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE, .-_ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE
/* nr2003::network::frame_event_abi::calculate_track_frame_words(void*, unsigned int, unsigned int, unsigned int) -> nr::physics::calculate_track_frame_005f5960(void*, float, float, float) */
.globl _ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj
.type _ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj, @function
.p2align 4
_ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj:
    jmp _ZN2nr7physics30calculate_track_frame_005f5960EPvfff@PLT
.size _ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj, .-_ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj
/* nr2003::network::RecordedGridView::cell_time_00543880(unsigned int, unsigned int) -> nr2003::network::grid_abi::cell_time_00543880(nr2003::network::RecordedGridView*, unsigned int, unsigned int) */
.globl _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
.type _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj, @function
.p2align 4
_ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj:
    jmp _ZN6nr20037network8grid_abi18cell_time_00543880EPNS0_16RecordedGridViewEjj@PLT
.size _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj, .-_ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
/* nr2003::network::result_model_time() -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl _ZN6nr20037network17result_model_timeEv
.type _ZN6nr20037network17result_model_timeEv, @function
.p2align 4
_ZN6nr20037network17result_model_timeEv:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size _ZN6nr20037network17result_model_timeEv, .-_ZN6nr20037network17result_model_timeEv
/* nr2003::network::render_transform_abi::wrap(unsigned int) -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl _ZN6nr20037network20render_transform_abi4wrapEj
.type _ZN6nr20037network20render_transform_abi4wrapEj, @function
.p2align 4
_ZN6nr20037network20render_transform_abi4wrapEj:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size _ZN6nr20037network20render_transform_abi4wrapEj, .-_ZN6nr20037network20render_transform_abi4wrapEj
/* nr2003::network::named_forward_distance(unsigned int, unsigned int) -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl _ZN6nr20037network22named_forward_distanceEjj
.type _ZN6nr20037network22named_forward_distanceEjj, @function
.p2align 4
_ZN6nr20037network22named_forward_distanceEjj:
    jmp _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj@PLT
.size _ZN6nr20037network22named_forward_distanceEjj, .-_ZN6nr20037network22named_forward_distanceEjj
/* nr2003::network::context_latency_005c32d0(unsigned char*) -> nr2003::core::vehicle_extended_abi::context_latency_005c32d0(unsigned char*) */
.globl _ZN6nr20037network24context_latency_005c32d0EPh
.type _ZN6nr20037network24context_latency_005c32d0EPh, @function
.p2align 4
_ZN6nr20037network24context_latency_005c32d0EPh:
    jmp _ZN6nr20034core20vehicle_extended_abi24context_latency_005c32d0EPh@PLT
.size _ZN6nr20037network24context_latency_005c32d0EPh, .-_ZN6nr20037network24context_latency_005c32d0EPh
/* nr2003::network::model_frame_height_00551890(unsigned int) -> nr2003_network_model_frame_height_00551890_impl */
.globl _ZN6nr20037network27model_frame_height_00551890Ej
.type _ZN6nr20037network27model_frame_height_00551890Ej, @function
.p2align 4
_ZN6nr20037network27model_frame_height_00551890Ej:
    jmp nr2003_network_model_frame_height_00551890_impl@PLT
.size _ZN6nr20037network27model_frame_height_00551890Ej, .-_ZN6nr20037network27model_frame_height_00551890Ej
/* nr2003::network::model_frame_lateral_00551920(unsigned int) -> nr2003::network::selection_extended_abi::model_frame_lateral_00551920(unsigned int) */
.globl _ZN6nr20037network28model_frame_lateral_00551920Ej
.type _ZN6nr20037network28model_frame_lateral_00551920Ej, @function
.p2align 4
_ZN6nr20037network28model_frame_lateral_00551920Ej:
    jmp _ZN6nr20037network22selection_extended_abi28model_frame_lateral_00551920Ej@PLT
.size _ZN6nr20037network28model_frame_lateral_00551920Ej, .-_ZN6nr20037network28model_frame_lateral_00551920Ej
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
/* car_profile_load_from_memory_005cfec4 -> nr::physics::rts_profile_load_from_memory_10010bc0(int, char const*) */
.globl car_profile_load_from_memory_005cfec4
.type car_profile_load_from_memory_005cfec4, @function
.p2align 4
car_profile_load_from_memory_005cfec4:
    jmp _ZN2nr7physics37rts_profile_load_from_memory_10010bc0EiPKc@PLT
.size car_profile_load_from_memory_005cfec4, .-car_profile_load_from_memory_005cfec4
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
/* construct_player_defaults -> nr::physics::rts_construct_default_set_10012820(nr::physics::RtsProfileDefaultSet*, void*) */
.globl construct_player_defaults
.type construct_player_defaults, @function
.p2align 4
construct_player_defaults:
    jmp _ZN2nr7physics34rts_construct_default_set_10012820EPNS0_20RtsProfileDefaultSetEPv@PLT
.size construct_player_defaults, .-construct_player_defaults
/* destroy_player_defaults -> nr::physics::rts_destroy_default_set_10012840(nr::physics::RtsProfileDefaultSet*, void*) */
.globl destroy_player_defaults
.type destroy_player_defaults, @function
.p2align 4
destroy_player_defaults:
    jmp _ZN2nr7physics32rts_destroy_default_set_10012840EPNS0_20RtsProfileDefaultSetEPv@PLT
.size destroy_player_defaults, .-destroy_player_defaults
/* discovery_target_base_found_command -> nr2003::core::SeriesProfileValue::set_found_on_command_line_00401180(bool) */
.globl discovery_target_base_found_command
.type discovery_target_base_found_command, @function
.p2align 4
discovery_target_base_found_command:
    jmp _ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb@PLT
.size discovery_target_base_found_command, .-discovery_target_base_found_command
/* discovery_target_base_found_file -> nr2003::core::SeriesProfileValue::set_found_in_file_00401170(bool) */
.globl discovery_target_base_found_file
.type discovery_target_base_found_file, @function
.p2align 4
discovery_target_base_found_file:
    jmp _ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb@PLT
.size discovery_target_base_found_file, .-discovery_target_base_found_file
/* discovery_target_base_initialize -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl discovery_target_base_initialize
.type discovery_target_base_initialize, @function
.p2align 4
discovery_target_base_initialize:
    jmp _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_@PLT
.size discovery_target_base_initialize, .-discovery_target_base_initialize
/* discovery_target_base_uninitialize -> ProfileValue::Uninitialize() */
.globl discovery_target_base_uninitialize
.type discovery_target_base_uninitialize, @function
.p2align 4
discovery_target_base_uninitialize:
    jmp _ZN12ProfileValue12UninitializeEv@PLT
.size discovery_target_base_uninitialize, .-discovery_target_base_uninitialize
/* discovery_target_delete -> nr2003::network::DiscoveryTargetProfile::delete_00423020(unsigned char) */
.globl discovery_target_delete
.type discovery_target_delete, @function
.p2align 4
discovery_target_delete:
    jmp _ZN6nr20037network22DiscoveryTargetProfile15delete_00423020Eh@PLT
.size discovery_target_delete, .-discovery_target_delete
/* input_apply_mechanical_fault -> nr::physics::apply_mechanical_fault_0052e8a0(nr::physics::MechanicalFaultTarget*, int, int, int, unsigned char, float) */
.globl input_apply_mechanical_fault
.type input_apply_mechanical_fault, @function
.p2align 4
input_apply_mechanical_fault:
    jmp _ZN2nr7physics31apply_mechanical_fault_0052e8a0EPNS0_21MechanicalFaultTargetEiiihf@PLT
.size input_apply_mechanical_fault, .-input_apply_mechanical_fault
/* lap_class_provider_005438c0 -> nr2003::network::RecordedGridView::flag_28_005438c0(unsigned int, unsigned int) */
.globl lap_class_provider_005438c0
.type lap_class_provider_005438c0, @function
.p2align 4
lap_class_provider_005438c0:
    jmp _ZN6nr20037network16RecordedGridView16flag_28_005438c0Ejj@PLT
.size lap_class_provider_005438c0, .-lap_class_provider_005438c0
/* lap_crt_provider_006cc08f -> nr2003::core::crt_reallocate_006cc08f(void*, unsigned int) */
.globl lap_crt_provider_006cc08f
.type lap_crt_provider_006cc08f, @function
.p2align 4
lap_crt_provider_006cc08f:
    jmp _ZN6nr20034core23crt_reallocate_006cc08fEPvj@PLT
.size lap_crt_provider_006cc08f, .-lap_crt_provider_006cc08f
/* pit_motion_capture_abi -> nr2003::core::CrashFrameAuxiliary::capture_005a02b0(unsigned int, void const*, unsigned int, unsigned int) */
.globl pit_motion_capture_abi
.type pit_motion_capture_abi, @function
.p2align 4
pit_motion_capture_abi:
    jmp _ZN6nr20034core19CrashFrameAuxiliary16capture_005a02b0EjPKvjj@PLT
.size pit_motion_capture_abi, .-pit_motion_capture_abi
/* profile_base_found_command -> nr2003::core::SeriesProfileValue::set_found_on_command_line_00401180(bool) */
.globl profile_base_found_command
.type profile_base_found_command, @function
.p2align 4
profile_base_found_command:
    jmp _ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb@PLT
.size profile_base_found_command, .-profile_base_found_command
/* profile_base_found_file -> nr2003::core::SeriesProfileValue::set_found_in_file_00401170(bool) */
.globl profile_base_found_file
.type profile_base_found_file, @function
.p2align 4
profile_base_found_file:
    jmp _ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb@PLT
.size profile_base_found_file, .-profile_base_found_file
/* profile_base_initialize -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl profile_base_initialize
.type profile_base_initialize, @function
.p2align 4
profile_base_initialize:
    jmp _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_@PLT
.size profile_base_initialize, .-profile_base_initialize
/* profile_base_uninitialize -> ProfileValue::Uninitialize() */
.globl profile_base_uninitialize
.type profile_base_uninitialize, @function
.p2align 4
profile_base_uninitialize:
    jmp _ZN12ProfileValue12UninitializeEv@PLT
.size profile_base_uninitialize, .-profile_base_uninitialize
/* profile_integer_delete -> nr2003::core::SeriesIntegerProfile::delete_00411220(unsigned char) */
.globl profile_integer_delete
.type profile_integer_delete, @function
.p2align 4
profile_integer_delete:
    jmp _ZN6nr20034core20SeriesIntegerProfile15delete_00411220Eh@PLT
.size profile_integer_delete, .-profile_integer_delete
/* profile_name_delete -> nr2003::core::SeriesNameProfile::delete_00446110(unsigned char) */
.globl profile_name_delete
.type profile_name_delete, @function
.p2align 4
profile_name_delete:
    jmp _ZN6nr20034core17SeriesNameProfile15delete_00446110Eh@PLT
.size profile_name_delete, .-profile_name_delete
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
/* root_profile_value_constructor -> nr::physics::rts_ProfileValue_construct(nr2003::core::SeriesProfileValue*, void*, int, char const*, char const*, char const*, int, int) */
.globl root_profile_value_constructor
.type root_profile_value_constructor, @function
.p2align 4
root_profile_value_constructor:
    jmp _ZN2nr7physics26rts_ProfileValue_constructEPN6nr20034core18SeriesProfileValueEPviPKcS7_S7_ii@PLT
.size root_profile_value_constructor, .-root_profile_value_constructor
/* season_base_found_command -> nr2003::core::SeriesProfileValue::set_found_on_command_line_00401180(bool) */
.globl season_base_found_command
.type season_base_found_command, @function
.p2align 4
season_base_found_command:
    jmp _ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb@PLT
.size season_base_found_command, .-season_base_found_command
/* season_base_found_file -> nr2003::core::SeriesProfileValue::set_found_in_file_00401170(bool) */
.globl season_base_found_file
.type season_base_found_file, @function
.p2align 4
season_base_found_file:
    jmp _ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb@PLT
.size season_base_found_file, .-season_base_found_file
/* season_base_initialize -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl season_base_initialize
.type season_base_initialize, @function
.p2align 4
season_base_initialize:
    jmp _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_@PLT
.size season_base_initialize, .-season_base_initialize
/* season_base_uninitialize -> ProfileValue::Uninitialize() */
.globl season_base_uninitialize
.type season_base_uninitialize, @function
.p2align 4
season_base_uninitialize:
    jmp _ZN12ProfileValue12UninitializeEv@PLT
.size season_base_uninitialize, .-season_base_uninitialize
/* track_profile_base_found_command -> nr2003::core::SeriesProfileValue::set_found_on_command_line_00401180(bool) */
.globl track_profile_base_found_command
.type track_profile_base_found_command, @function
.p2align 4
track_profile_base_found_command:
    jmp _ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb@PLT
.size track_profile_base_found_command, .-track_profile_base_found_command
/* track_profile_base_found_file -> nr2003::core::SeriesProfileValue::set_found_in_file_00401170(bool) */
.globl track_profile_base_found_file
.type track_profile_base_found_file, @function
.p2align 4
track_profile_base_found_file:
    jmp _ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb@PLT
.size track_profile_base_found_file, .-track_profile_base_found_file
/* track_profile_base_initialize -> ProfileValue::Initialize(int, char const*, char const*, char const*, ProfileValue::SaveOption, ProfileValue::SaveOption) */
.globl track_profile_base_initialize
.type track_profile_base_initialize, @function
.p2align 4
track_profile_base_initialize:
    jmp _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_@PLT
.size track_profile_base_initialize, .-track_profile_base_initialize
/* track_profile_base_uninitialize -> ProfileValue::Uninitialize() */
.globl track_profile_base_uninitialize
.type track_profile_base_uninitialize, @function
.p2align 4
track_profile_base_uninitialize:
    jmp _ZN12ProfileValue12UninitializeEv@PLT
.size track_profile_base_uninitialize, .-track_profile_base_uninitialize
/* vs_raw_0040ecf0 -> nr::physics::track_model_group_count_0040ecf0() */
.globl vs_raw_0040ecf0
.type vs_raw_0040ecf0, @function
.p2align 4
vs_raw_0040ecf0:
    jmp _ZN2nr7physics32track_model_group_count_0040ecf0Ev@PLT
.size vs_raw_0040ecf0, .-vs_raw_0040ecf0
/* vs_raw_00410a90 -> nr::physics::interpolate_track_path_front_00410a90(void const*, float) */
.globl vs_raw_00410a90
.type vs_raw_00410a90, @function
.p2align 4
vs_raw_00410a90:
    jmp _ZN2nr7physics37interpolate_track_path_front_00410a90EPKvf@PLT
.size vs_raw_00410a90, .-vs_raw_00410a90
/* vs_raw_00410ae0 -> nr::physics::interpolate_track_path_rear_00410ae0(void const*, float) */
.globl vs_raw_00410ae0
.type vs_raw_00410ae0, @function
.p2align 4
vs_raw_00410ae0:
    jmp _ZN2nr7physics36interpolate_track_path_rear_00410ae0EPKvf@PLT
.size vs_raw_00410ae0, .-vs_raw_00410ae0
/* vs_raw_00413e20 -> nr2003::core::get_track_model_rules_00413e20() */
.globl vs_raw_00413e20
.type vs_raw_00413e20, @function
.p2align 4
vs_raw_00413e20:
    jmp _ZN6nr20034core30get_track_model_rules_00413e20Ev@PLT
.size vs_raw_00413e20, .-vs_raw_00413e20
/* vs_raw_00415210 -> nr2003::core::track_session_rules_00415210() */
.globl vs_raw_00415210
.type vs_raw_00415210, @function
.p2align 4
vs_raw_00415210:
    jmp _ZN6nr20034core28track_session_rules_00415210Ev@PLT
.size vs_raw_00415210, .-vs_raw_00415210
/* vs_raw_00415a30 -> nr2003::core::StageTrackRules::restrict_lap_count_00415a30(unsigned int) */
.globl vs_raw_00415a30
.type vs_raw_00415a30, @function
.p2align 4
vs_raw_00415a30:
    jmp _ZN6nr20034core15StageTrackRules27restrict_lap_count_00415a30Ej@PLT
.size vs_raw_00415a30, .-vs_raw_00415a30
/* vs_raw_00417fc0 -> nr2003::core::TrackSessionRules::mode_00417fc0() */
.globl vs_raw_00417fc0
.type vs_raw_00417fc0, @function
.p2align 4
vs_raw_00417fc0:
    jmp _ZN6nr20034core17TrackSessionRules13mode_00417fc0Ev@PLT
.size vs_raw_00417fc0, .-vs_raw_00417fc0
/* vs_raw_00434780 -> nr2003::core::activate_session_model_00434780(unsigned int, unsigned char) */
.globl vs_raw_00434780
.type vs_raw_00434780, @function
.p2align 4
vs_raw_00434780:
    jmp _ZN6nr20034core31activate_session_model_00434780Ejh@PLT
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
/* vs_raw_004fff80 -> nr2003::core::TrackPitSelection::speed_004fff80() */
.globl vs_raw_004fff80
.type vs_raw_004fff80, @function
.p2align 4
vs_raw_004fff80:
    jmp _ZN6nr20034core17TrackPitSelection14speed_004fff80Ev@PLT
.size vs_raw_004fff80, .-vs_raw_004fff80
/* vs_raw_004fffa0 -> nr2003::core::TrackPitSelection::flag_004fffa0() */
.globl vs_raw_004fffa0
.type vs_raw_004fffa0, @function
.p2align 4
vs_raw_004fffa0:
    jmp _ZN6nr20034core17TrackPitSelection13flag_004fffa0Ev@PLT
.size vs_raw_004fffa0, .-vs_raw_004fffa0
/* vs_raw_005099b0 -> nr::physics::race_mode_005099b0() */
.globl vs_raw_005099b0
.type vs_raw_005099b0, @function
.p2align 4
vs_raw_005099b0:
    jmp _ZN2nr7physics18race_mode_005099b0Ev@PLT
.size vs_raw_005099b0, .-vs_raw_005099b0
/* vs_raw_00509a20 -> nr2003::core::vehicle_extended_abi::model_time_00509a20() */
.globl vs_raw_00509a20
.type vs_raw_00509a20, @function
.p2align 4
vs_raw_00509a20:
    jmp _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev@PLT
.size vs_raw_00509a20, .-vs_raw_00509a20
/* vs_raw_00509b60 -> nr2003::core::game_server_model_mode_00509b60(int) */
.globl vs_raw_00509b60
.type vs_raw_00509b60, @function
.p2align 4
vs_raw_00509b60:
    jmp _ZN6nr20034core31game_server_model_mode_00509b60Ei@PLT
.size vs_raw_00509b60, .-vs_raw_00509b60
/* vs_raw_0050a170 -> nr::physics::evaluate_track_path_drag_0050a170(float) */
.globl vs_raw_0050a170
.type vs_raw_0050a170, @function
.p2align 4
vs_raw_0050a170:
    jmp _ZN2nr7physics33evaluate_track_path_drag_0050a170Ef@PLT
.size vs_raw_0050a170, .-vs_raw_0050a170
/* vs_raw_0050a1b0 -> nr::physics::evaluate_track_path_rear_0050a1b0(float) */
.globl vs_raw_0050a1b0
.type vs_raw_0050a1b0, @function
.p2align 4
vs_raw_0050a1b0:
    jmp _ZN2nr7physics33evaluate_track_path_rear_0050a1b0Ef@PLT
.size vs_raw_0050a1b0, .-vs_raw_0050a1b0
/* vs_raw_0050a1f0 -> nr::physics::evaluate_track_path_front_0050a1f0(float) */
.globl vs_raw_0050a1f0
.type vs_raw_0050a1f0, @function
.p2align 4
vs_raw_0050a1f0:
    jmp _ZN2nr7physics34evaluate_track_path_front_0050a1f0Ef@PLT
.size vs_raw_0050a1f0, .-vs_raw_0050a1f0
/* vs_raw_005100c0 -> track_material_grip_005100c0 */
.globl vs_raw_005100c0
.type vs_raw_005100c0, @function
.p2align 4
vs_raw_005100c0:
    jmp track_material_grip_005100c0@PLT
.size vs_raw_005100c0, .-vs_raw_005100c0
/* vs_raw_00516d3a -> nr2003::core::track_pair_wrap_00516d3a(unsigned int, unsigned int) */
.globl vs_raw_00516d3a
.type vs_raw_00516d3a, @function
.p2align 4
vs_raw_00516d3a:
    jmp _ZN6nr20034core24track_pair_wrap_00516d3aEjj@PLT
.size vs_raw_00516d3a, .-vs_raw_00516d3a
/* vs_raw_00516daa -> nr2003::core::track_pair_forward_wrap_00516daa(unsigned int, unsigned int) */
.globl vs_raw_00516daa
.type vs_raw_00516daa, @function
.p2align 4
vs_raw_00516daa:
    jmp _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj@PLT
.size vs_raw_00516daa, .-vs_raw_00516daa
/* vs_raw_00516e1a -> nr::physics::track_length_00516e1a() */
.globl vs_raw_00516e1a
.type vs_raw_00516e1a, @function
.p2align 4
vs_raw_00516e1a:
    jmp _ZN2nr7physics21track_length_00516e1aEv@PLT
.size vs_raw_00516e1a, .-vs_raw_00516e1a
/* vs_raw_0051700a -> nr2003::core::track_position_wrap_0051700a(unsigned int) */
.globl vs_raw_0051700a
.type vs_raw_0051700a, @function
.p2align 4
vs_raw_0051700a:
    jmp _ZN6nr20034core28track_position_wrap_0051700aEj@PLT
.size vs_raw_0051700a, .-vs_raw_0051700a
/* vs_raw_0051a870 -> nr2003::core::TrackFrameController::query_0051a870(void*, unsigned int, unsigned int) */
.globl vs_raw_0051a870
.type vs_raw_0051a870, @function
.p2align 4
vs_raw_0051a870:
    jmp _ZN6nr20034core20TrackFrameController14query_0051a870EPvjj@PLT
.size vs_raw_0051a870, .-vs_raw_0051a870
/* vs_raw_0051ce70 -> nr2003::core::update_track_surface_pose_slot_0051ce70(void*, unsigned char*) */
.globl vs_raw_0051ce70
.type vs_raw_0051ce70, @function
.p2align 4
vs_raw_0051ce70:
    jmp _ZN6nr20034core39update_track_surface_pose_slot_0051ce70EPvPh@PLT
.size vs_raw_0051ce70, .-vs_raw_0051ce70
/* vs_raw_0051db70 -> nr2003::core::apply_pit_motion_correction_0051db70(unsigned char*) */
.globl vs_raw_0051db70
.type vs_raw_0051db70, @function
.p2align 4
vs_raw_0051db70:
    jmp _ZN6nr20034core36apply_pit_motion_correction_0051db70EPh@PLT
.size vs_raw_0051db70, .-vs_raw_0051db70
/* vs_raw_0051dc10 -> nr2003::core::counter_rotate_pit_car_motion_0051dc10(unsigned char*) */
.globl vs_raw_0051dc10
.type vs_raw_0051dc10, @function
.p2align 4
vs_raw_0051dc10:
    jmp _ZN6nr20034core38counter_rotate_pit_car_motion_0051dc10EPh@PLT
.size vs_raw_0051dc10, .-vs_raw_0051dc10
/* vs_raw_0051dd90 -> nr2003::core::update_pit_motion_tail_0051dd90(unsigned char*, unsigned int) */
.globl vs_raw_0051dd90
.type vs_raw_0051dd90, @function
.p2align 4
vs_raw_0051dd90:
    jmp _ZN6nr20034core31update_pit_motion_tail_0051dd90EPhj@PLT
.size vs_raw_0051dd90, .-vs_raw_0051dd90
/* vs_raw_0051f7f0 -> nr2003::core::dispatch_crash_if_pit_motion_cannot_continue_0051f7f0(unsigned char*) */
.globl vs_raw_0051f7f0
.type vs_raw_0051f7f0, @function
.p2align 4
vs_raw_0051f7f0:
    jmp _ZN6nr20034core53dispatch_crash_if_pit_motion_cannot_continue_0051f7f0EPh@PLT
.size vs_raw_0051f7f0, .-vs_raw_0051f7f0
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
/* vs_raw_00520e50 -> nr2003::core::VehicleAuxiliarySwitches::any_active_00520e50() */
.globl vs_raw_00520e50
.type vs_raw_00520e50, @function
.p2align 4
vs_raw_00520e50:
    jmp _ZN6nr20034core24VehicleAuxiliarySwitches19any_active_00520e50Ev@PLT
.size vs_raw_00520e50, .-vs_raw_00520e50
/* vs_raw_00520f40 -> nr2003::core::VehicleAuxiliarySwitches::active_00520f40() */
.globl vs_raw_00520f40
.type vs_raw_00520f40, @function
.p2align 4
vs_raw_00520f40:
    jmp _ZN6nr20034core24VehicleAuxiliarySwitches15active_00520f40Ev@PLT
.size vs_raw_00520f40, .-vs_raw_00520f40
/* vs_raw_00520fb0 -> nr2003::core::VehicleAuxiliarySwitches::sum_switch_value_loss_00520fb0() */
.globl vs_raw_00520fb0
.type vs_raw_00520fb0, @function
.p2align 4
vs_raw_00520fb0:
    jmp _ZN6nr20034core24VehicleAuxiliarySwitches30sum_switch_value_loss_00520fb0Ev@PLT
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
/* vs_raw_00521bc0 -> nr2003::core::VehicleAuxiliaryControl::start_auxiliary_00521bc0() */
.globl vs_raw_00521bc0
.type vs_raw_00521bc0, @function
.p2align 4
vs_raw_00521bc0:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl24start_auxiliary_00521bc0Ev@PLT
.size vs_raw_00521bc0, .-vs_raw_00521bc0
/* vs_raw_00521ee0 -> nr2003::core::VehicleAuxiliaryControl::set_enabled_00521ee0(unsigned char) */
.globl vs_raw_00521ee0
.type vs_raw_00521ee0, @function
.p2align 4
vs_raw_00521ee0:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl20set_enabled_00521ee0Eh@PLT
.size vs_raw_00521ee0, .-vs_raw_00521ee0
/* vs_raw_00521fe0 -> nr2003::core::VehicleAuxiliaryControl::reset_mode_00521fe0() */
.globl vs_raw_00521fe0
.type vs_raw_00521fe0, @function
.p2align 4
vs_raw_00521fe0:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl19reset_mode_00521fe0Ev@PLT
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
/* vs_raw_00523b00 -> nr2003::core::VehicleAuxiliaryControl::write_group_00523b00(void*, unsigned int, unsigned char) */
.globl vs_raw_00523b00
.type vs_raw_00523b00, @function
.p2align 4
vs_raw_00523b00:
    jmp _ZN6nr20034core23VehicleAuxiliaryControl20write_group_00523b00EPvjh@PLT
.size vs_raw_00523b00, .-vs_raw_00523b00
/* vs_raw_00527560 -> nr2003::core::TrackPairDefault::limit_00527560(void*, unsigned int) */
.globl vs_raw_00527560
.type vs_raw_00527560, @function
.p2align 4
vs_raw_00527560:
    jmp _ZN6nr20034core16TrackPairDefault14limit_00527560EPvj@PLT
.size vs_raw_00527560, .-vs_raw_00527560
/* vs_raw_0052b4c0 -> nr2003::core::ModelPreparation::reset_children_0052b4c0() */
.globl vs_raw_0052b4c0
.type vs_raw_0052b4c0, @function
.p2align 4
vs_raw_0052b4c0:
    jmp _ZN6nr20034core16ModelPreparation23reset_children_0052b4c0Ev@PLT
.size vs_raw_0052b4c0, .-vs_raw_0052b4c0
/* vs_raw_0052b930 -> nr2003::core::SessionTrackModel::update_0052b930() */
.globl vs_raw_0052b930
.type vs_raw_0052b930, @function
.p2align 4
vs_raw_0052b930:
    jmp _ZN6nr20034core17SessionTrackModel15update_0052b930Ev@PLT
.size vs_raw_0052b930, .-vs_raw_0052b930
/* vs_raw_0052e0a0 -> nr2003::core::TrackFrameModel::activate_bank_0052e0a0(unsigned int) */
.globl vs_raw_0052e0a0
.type vs_raw_0052e0a0, @function
.p2align 4
vs_raw_0052e0a0:
    jmp _ZN6nr20034core15TrackFrameModel22activate_bank_0052e0a0Ej@PLT
.size vs_raw_0052e0a0, .-vs_raw_0052e0a0
/* vs_raw_0052f2c0 -> nr::physics::compare_track_path_range_0052f2c0(float, float, float) */
.globl vs_raw_0052f2c0
.type vs_raw_0052f2c0, @function
.p2align 4
vs_raw_0052f2c0:
    jmp _ZN2nr7physics33compare_track_path_range_0052f2c0Efff@PLT
.size vs_raw_0052f2c0, .-vs_raw_0052f2c0
/* vs_raw_0052f7d0 -> nr2003::core::VehicleGarageModel::refresh_0052f7d0() */
.globl vs_raw_0052f7d0
.type vs_raw_0052f7d0, @function
.p2align 4
vs_raw_0052f7d0:
    jmp _ZN6nr20034core18VehicleGarageModel16refresh_0052f7d0Ev@PLT
.size vs_raw_0052f7d0, .-vs_raw_0052f7d0
/* vs_raw_00536280 -> nr::physics::pit_lane_entry_00536280(void*, int) */
.globl vs_raw_00536280
.type vs_raw_00536280, @function
.p2align 4
vs_raw_00536280:
    jmp _ZN2nr7physics23pit_lane_entry_00536280EPvi@PLT
.size vs_raw_00536280, .-vs_raw_00536280
/* vs_raw_00538ab0 -> nr::physics::model_interface_00538ab0() */
.globl vs_raw_00538ab0
.type vs_raw_00538ab0, @function
.p2align 4
vs_raw_00538ab0:
    jmp _ZN2nr7physics24model_interface_00538ab0Ev@PLT
.size vs_raw_00538ab0, .-vs_raw_00538ab0
/* vs_raw_00538ac0 -> nr2003::core::server_session_interface_00538ac0() */
.globl vs_raw_00538ac0
.type vs_raw_00538ac0, @function
.p2align 4
vs_raw_00538ac0:
    jmp _ZN6nr20034core33server_session_interface_00538ac0Ev@PLT
.size vs_raw_00538ac0, .-vs_raw_00538ac0
/* vs_raw_00538ae0 -> nr::physics::race_interface_00538ae0() */
.globl vs_raw_00538ae0
.type vs_raw_00538ae0, @function
.p2align 4
vs_raw_00538ae0:
    jmp _ZN2nr7physics23race_interface_00538ae0Ev@PLT
.size vs_raw_00538ae0, .-vs_raw_00538ae0
/* vs_raw_00538b20 -> nr2003::core::server_background_interface_00538b20() */
.globl vs_raw_00538b20
.type vs_raw_00538b20, @function
.p2align 4
vs_raw_00538b20:
    jmp _ZN6nr20034core36server_background_interface_00538b20Ev@PLT
.size vs_raw_00538b20, .-vs_raw_00538b20
/* vs_raw_00538b40 -> nr2003::core::background_model_interface_00538b40() */
.globl vs_raw_00538b40
.type vs_raw_00538b40, @function
.p2align 4
vs_raw_00538b40:
    jmp _ZN6nr20034core35background_model_interface_00538b40Ev@PLT
.size vs_raw_00538b40, .-vs_raw_00538b40
/* vs_raw_0053b6a0 -> nr2003::core::SessionResetAccess::query_0053b6a0(unsigned int) */
.globl vs_raw_0053b6a0
.type vs_raw_0053b6a0, @function
.p2align 4
vs_raw_0053b6a0:
    jmp _ZN6nr20034core18SessionResetAccess14query_0053b6a0Ej@PLT
.size vs_raw_0053b6a0, .-vs_raw_0053b6a0
/* vs_raw_005443c0 -> nr::physics::ModelLapRecords::lap_count_005443c0(int) */
.globl vs_raw_005443c0
.type vs_raw_005443c0, @function
.p2align 4
vs_raw_005443c0:
    jmp _ZN2nr7physics15ModelLapRecords18lap_count_005443c0Ei@PLT
.size vs_raw_005443c0, .-vs_raw_005443c0
/* vs_raw_00544bf0 -> nr::physics::race_configuration_00544bf0() */
.globl vs_raw_00544bf0
.type vs_raw_00544bf0, @function
.p2align 4
vs_raw_00544bf0:
    jmp _ZN2nr7physics27race_configuration_00544bf0Ev@PLT
.size vs_raw_00544bf0, .-vs_raw_00544bf0
/* vs_raw_00546840 -> nr2003::core::server_simulation_tick_00546840() */
.globl vs_raw_00546840
.type vs_raw_00546840, @function
.p2align 4
vs_raw_00546840:
    jmp _ZN6nr20034core31server_simulation_tick_00546840Ev@PLT
.size vs_raw_00546840, .-vs_raw_00546840
/* vs_raw_005500b0 -> nr2003::core::set_control_pair_override_005500b0(unsigned char) */
.globl vs_raw_005500b0
.type vs_raw_005500b0, @function
.p2align 4
vs_raw_005500b0:
    jmp _ZN6nr20034core34set_control_pair_override_005500b0Eh@PLT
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
/* vs_raw_00567610 -> nr::physics::get_model_damage_00567610(int) */
.globl vs_raw_00567610
.type vs_raw_00567610, @function
.p2align 4
vs_raw_00567610:
    jmp _ZN2nr7physics25get_model_damage_00567610Ei@PLT
.size vs_raw_00567610, .-vs_raw_00567610
/* vs_raw_005a02b0 -> nr2003::core::CrashFrameAuxiliary::capture_005a02b0(unsigned int, void const*, unsigned int, unsigned int) */
.globl vs_raw_005a02b0
.type vs_raw_005a02b0, @function
.p2align 4
vs_raw_005a02b0:
    jmp _ZN6nr20034core19CrashFrameAuxiliary16capture_005a02b0EjPKvjj@PLT
.size vs_raw_005a02b0, .-vs_raw_005a02b0
/* vs_raw_005f56b0 -> nr2003::core::random_uniform_005f56b0(unsigned int) */
.globl vs_raw_005f56b0
.type vs_raw_005f56b0, @function
.p2align 4
vs_raw_005f56b0:
    jmp _ZN6nr20034core23random_uniform_005f56b0Ej@PLT
.size vs_raw_005f56b0, .-vs_raw_005f56b0
/* vs_raw_005f5890 -> nr2003::network::lock_protected_005f5890(void*) */
.globl vs_raw_005f5890
.type vs_raw_005f5890, @function
.p2align 4
vs_raw_005f5890:
    jmp _ZN6nr20037network23lock_protected_005f5890EPv@PLT
.size vs_raw_005f5890, .-vs_raw_005f5890
/* vs_raw_005f58a0 -> nr2003::network::unlock_protected_005f58a0(void*) */
.globl vs_raw_005f58a0
.type vs_raw_005f58a0, @function
.p2align 4
vs_raw_005f58a0:
    jmp _ZN6nr20037network25unlock_protected_005f58a0EPv@PLT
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
/* vs_raw_005f5ac0 -> nr2003::core::set_track_velocity_005f5ac0(unsigned int, void const*, void const*) */
.globl vs_raw_005f5ac0
.type vs_raw_005f5ac0, @function
.p2align 4
vs_raw_005f5ac0:
    jmp _ZN6nr20034core27set_track_velocity_005f5ac0EjPKvS2_@PLT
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
/* vs_raw_005f74c0 -> nr2003::core::extract_track_frame_angles_005f74c0(void*, void*, void*, void const*) */
.globl vs_raw_005f74c0
.type vs_raw_005f74c0, @function
.p2align 4
vs_raw_005f74c0:
    jmp _ZN6nr20034core35extract_track_frame_angles_005f74c0EPvS1_S1_PKv@PLT
.size vs_raw_005f74c0, .-vs_raw_005f74c0
/* vs_raw_005f7c50 -> nr2003::network::task_rate_005f7c50() */
.globl vs_raw_005f7c50
.type vs_raw_005f7c50, @function
.p2align 4
vs_raw_005f7c50:
    jmp _ZN6nr20037network18task_rate_005f7c50Ev@PLT
.size vs_raw_005f7c50, .-vs_raw_005f7c50
/* vs_raw_006c4f81 -> nr2003::core::format_006c4f81(char*, char const*, ...) */
.globl vs_raw_006c4f81
.type vs_raw_006c4f81, @function
.p2align 4
vs_raw_006c4f81:
    jmp _ZN6nr20034core15format_006c4f81EPcPKcz@PLT
.size vs_raw_006c4f81, .-vs_raw_006c4f81

.section .note.GNU-stack,"",@progbits

/* IAT function-pointer slots (data, not trampolines) */
.section .data.rel.ro.nr_unix_iat,"aw",@progbits
.globl buffered_audio_stream_construct
.type buffered_audio_stream_construct, @object
.p2align 3
buffered_audio_stream_construct:
    .quad construct_single_stream_10013470
.size buffered_audio_stream_construct, 8
.globl buffered_audio_stream_destroy
.type buffered_audio_stream_destroy, @object
.p2align 3
buffered_audio_stream_destroy:
    .quad destroy_single_stream_100134d0
.size buffered_audio_stream_destroy, 8
.globl main_stream_construct_006e962c
.type main_stream_construct_006e962c, @object
.p2align 3
main_stream_construct_006e962c:
    .quad construct_single_stream_10013470
.size main_stream_construct_006e962c, 8
.globl main_stream_destroy_006e9628
.type main_stream_destroy_006e9628, @object
.p2align 3
main_stream_destroy_006e9628:
    .quad destroy_single_stream_100134d0
.size main_stream_destroy_006e9628, 8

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
.globl _Z8getTokenPKcPcPS1_
.type _Z8getTokenPKcPcPS1_, @function
.p2align 2
_Z8getTokenPKcPcPS1_:
    b _ZN2nr7physics22rts_get_token_100145e0EPKcPcPS3_
.size _Z8getTokenPKcPcPS1_, .-_Z8getTokenPKcPcPS1_
.globl _Z9fileMkDirPKc
.type _Z9fileMkDirPKc, @function
.p2align 2
_Z9fileMkDirPKc:
    b _ZN2nr7physics23rts_file_mkdir_100061b0Ej
.size _Z9fileMkDirPKc, .-_Z9fileMkDirPKc
.globl _ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej
.type _ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej, @function
.p2align 2
_ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej:
    b _ZN6nr20034core21ModelPrepareInterface13rank_0053a580Ej
.size _ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej, .-_ZN19main_game_rules_ext18ModelPrepareAccess13rank_0053a580Ej
.globl _ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej
.type _ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej, @function
.p2align 2
_ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej:
    b _ZN6nr20034core21ModelPrepareInterface17find_row_0053a590Ej
.size _ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej, .-_ZN19main_game_rules_ext18ModelPrepareAccess17find_row_0053a590Ej
.globl _ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev
.type _ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev, @function
.p2align 2
_ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev:
    b _ZN6nr20037network18MainNamedResultRow21reset_timing_0053c5c0Ev
.size _ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev, .-_ZN19main_game_rules_ext20SessionResetTimerRow21reset_timing_0053c5c0Ev
.globl _ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei
.type _ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei, @function
.p2align 2
_ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei:
    b _ZN6nr20034core17SessionResultGate18pit_ready_0053a660Ei
.size _ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei, .-_ZN25main_track_rules_external20TrackRuleSessionGate18pit_ready_0053a660Ei
.globl _ZN2nr7physics10PitLaneMap14entry_00536280Ei
.type _ZN2nr7physics10PitLaneMap14entry_00536280Ei, @function
.p2align 2
_ZN2nr7physics10PitLaneMap14entry_00536280Ei:
    b _ZN2nr7physics23pit_lane_entry_00536280EPvi
.size _ZN2nr7physics10PitLaneMap14entry_00536280Ei, .-_ZN2nr7physics10PitLaneMap14entry_00536280Ei
.globl _ZN2nr7physics10PitLaneMap23contains_range_00536510Efi
.type _ZN2nr7physics10PitLaneMap23contains_range_00536510Efi, @function
.p2align 2
_ZN2nr7physics10PitLaneMap23contains_range_00536510Efi:
    b _ZN2nr7physics23contains_range_00536510EPNS0_10PitLaneMapEfi
.size _ZN2nr7physics10PitLaneMap23contains_range_00536510Efi, .-_ZN2nr7physics10PitLaneMap23contains_range_00536510Efi
.globl _ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi
.type _ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi, @function
.p2align 2
_ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi:
    b _ZN2nr7physics33find_directional_segment_005365c0EPNS0_10PitLaneMapEPKvPi
.size _ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi, .-_ZN2nr7physics10PitLaneMap33find_directional_segment_005365c0EPKvPi
.globl _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj
.type _ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj, @function
.p2align 2
_ZN2nr7physics14boundary_wordsEPNS0_13TrackBoundaryEjjjjj:
    b _ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff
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
.globl _ZN2nr7physics21read_track_length_st0Ev
.type _ZN2nr7physics21read_track_length_st0Ev, @function
.p2align 2
_ZN2nr7physics21read_track_length_st0Ev:
    b _ZN2nr7physics21track_length_00516e1aEv
.size _ZN2nr7physics21read_track_length_st0Ev, .-_ZN2nr7physics21read_track_length_st0Ev
.globl _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
.type _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE, @function
.p2align 2
_ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE:
    b _ZN2nr7physics10PitLaneMap14count_00536160Ev
.size _ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE, .-_ZN2nr7physics23pit_lane_count_00536160EPNS0_10PitLaneMapE
.globl _ZN2nr7physics24initialize_segment_wordsEPKvji
.type _ZN2nr7physics24initialize_segment_wordsEPKvji, @function
.p2align 2
_ZN2nr7physics24initialize_segment_wordsEPKvji:
    b _ZN2nr7physics22initialize_segment_st0EPKvji
.size _ZN2nr7physics24initialize_segment_wordsEPKvji, .-_ZN2nr7physics24initialize_segment_wordsEPKvji
.globl _ZN2nr7physics26build_surface_sample_wordsEPvPKvjji
.type _ZN2nr7physics26build_surface_sample_wordsEPvPKvjji, @function
.p2align 2
_ZN2nr7physics26build_surface_sample_wordsEPvPKvjji:
    b _ZN2nr7physics36build_surface_sample_values_00510100EPvPKvffi
.size _ZN2nr7physics26build_surface_sample_wordsEPvPKvjji, .-_ZN2nr7physics26build_surface_sample_wordsEPvPKvjji
.globl _ZN2nr7physics28track_material_grip_005100c0Ej
.type _ZN2nr7physics28track_material_grip_005100c0Ej, @function
.p2align 2
_ZN2nr7physics28track_material_grip_005100c0Ej:
    b track_material_grip_005100c0
.size _ZN2nr7physics28track_material_grip_005100c0Ej, .-_ZN2nr7physics28track_material_grip_005100c0Ej
.globl _ZN2nr7physics33track_material_auxiliary_005100e0Ej
.type _ZN2nr7physics33track_material_auxiliary_005100e0Ej, @function
.p2align 2
_ZN2nr7physics33track_material_auxiliary_005100e0Ej:
    b track_material_auxiliary_005100e0_impl
.size _ZN2nr7physics33track_material_auxiliary_005100e0Ej, .-_ZN2nr7physics33track_material_auxiliary_005100e0Ej
.globl _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
.type _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj, @function
.p2align 2
_ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj:
    b _ZN2nr7physics33track_segments_intersect_005124eaEffffffff
.size _ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj, .-_ZN2nr7physics39track_segments_intersect_words_005124eaEjjjjjjjj
.globl _ZN2nr7physics8wear_abi10model_timeEv
.type _ZN2nr7physics8wear_abi10model_timeEv, @function
.p2align 2
_ZN2nr7physics8wear_abi10model_timeEv:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size _ZN2nr7physics8wear_abi10model_timeEv, .-_ZN2nr7physics8wear_abi10model_timeEv
.globl _ZN2nr7physics8wear_abi14random_uniformEj
.type _ZN2nr7physics8wear_abi14random_uniformEj, @function
.p2align 2
_ZN2nr7physics8wear_abi14random_uniformEj:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size _ZN2nr7physics8wear_abi14random_uniformEj, .-_ZN2nr7physics8wear_abi14random_uniformEj
.globl _ZN2nr7physics8wear_abi15baseline_weightEPvi
.type _ZN2nr7physics8wear_abi15baseline_weightEPvi, @function
.p2align 2
_ZN2nr7physics8wear_abi15baseline_weightEPvi:
    b _ZN6nr20034core23ModelPreparationWeights17baseline_004f7690Ei
.size _ZN2nr7physics8wear_abi15baseline_weightEPvi, .-_ZN2nr7physics8wear_abi15baseline_weightEPvi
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
    b _ZN2nr7physics29adjust_track_surface_00513eaaEPvjfffPfS2_
.size _ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_, .-_ZN6nr20034core10search_abi14adjust_surfaceEPvjjjjPfS3_
.globl _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.type _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, @function
.p2align 2
_ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj:
    b _ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff
.size _ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj, .-_ZN6nr20034core10search_abi20boundary_nonnegativeEPN2nr7physics13TrackBoundaryEjjjjj
.globl _ZN6nr20034core14pit_model_timeEv
.type _ZN6nr20034core14pit_model_timeEv, @function
.p2align 2
_ZN6nr20034core14pit_model_timeEv:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size _ZN6nr20034core14pit_model_timeEv, .-_ZN6nr20034core14pit_model_timeEv
.globl _ZN6nr20034core14stop_pair_wrapEjj
.type _ZN6nr20034core14stop_pair_wrapEjj, @function
.p2align 2
_ZN6nr20034core14stop_pair_wrapEjj:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size _ZN6nr20034core14stop_pair_wrapEjj, .-_ZN6nr20034core14stop_pair_wrapEjj
.globl _ZN6nr20034core15raw_main_normalEj
.type _ZN6nr20034core15raw_main_normalEj, @function
.p2align 2
_ZN6nr20034core15raw_main_normalEj:
    b _ZN6nr20034core18sample_main_normalEj
.size _ZN6nr20034core15raw_main_normalEj, .-_ZN6nr20034core15raw_main_normalEj
.globl _ZN6nr20034core15stage_pair_wrapEjj
.type _ZN6nr20034core15stage_pair_wrapEjj, @function
.p2align 2
_ZN6nr20034core15stage_pair_wrapEjj:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size _ZN6nr20034core15stage_pair_wrapEjj, .-_ZN6nr20034core15stage_pair_wrapEjj
.globl _ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev
.type _ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev, @function
.p2align 2
_ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev:
    b _ZN6nr20034core33track_frame_damage_total_0054ba90EPNS0_16TrackFrameDamageEPv
.size _ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev, .-_ZN6nr20034core16TrackFrameDamage14total_0054ba90Ev
.globl _ZN6nr20034core16pit_stall_randomEj
.type _ZN6nr20034core16pit_stall_randomEj, @function
.p2align 2
_ZN6nr20034core16pit_stall_randomEj:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size _ZN6nr20034core16pit_stall_randomEj, .-_ZN6nr20034core16pit_stall_randomEj
.globl _ZN6nr20034core16stage_track_wrapEj
.type _ZN6nr20034core16stage_track_wrapEj, @function
.p2align 2
_ZN6nr20034core16stage_track_wrapEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core16stage_track_wrapEj, .-_ZN6nr20034core16stage_track_wrapEj
.globl _ZN6nr20034core17pit_random_normalEj
.type _ZN6nr20034core17pit_random_normalEj, @function
.p2align 2
_ZN6nr20034core17pit_random_normalEj:
    b _ZN6nr20034core18sample_main_normalEj
.size _ZN6nr20034core17pit_random_normalEj, .-_ZN6nr20034core17pit_random_normalEj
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
    b _ZN2nr7physics29adjust_track_surface_00513eaaEPvjfffPfS2_
.size _ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_, .-_ZN6nr20034core17track_convert_abi6adjustEPvjjjjPfS3_
.globl _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
.type _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj, @function
.p2align 2
_ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj:
    b _ZN2nr7physics35track_boundary_nonnegative_005195d0EPNS0_13TrackBoundaryEffff
.size _ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj, .-_ZN6nr20034core17track_convert_abi8boundaryEPvjjjjj
.globl _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev
.type _ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev, @function
.p2align 2
_ZN6nr20034core18SeriesProfileValue16destroy_005cfcd2Ev:
    b _ZN6nr20034core18SeriesProfileValue20destroy_rts_10012810Ev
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
.globl _ZN6nr20034core18initial_model_timeEv
.type _ZN6nr20034core18initial_model_timeEv, @function
.p2align 2
_ZN6nr20034core18initial_model_timeEv:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size _ZN6nr20034core18initial_model_timeEv, .-_ZN6nr20034core18initial_model_timeEv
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
.globl _ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj
.type _ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj, @function
.p2align 2
_ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj:
    b _ZN2nr7physics30calculate_track_frame_005f5960EPvfff
.size _ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj, .-_ZN6nr20034core18track_velocity_abi27calculate_track_frame_wordsEjjjj
.globl _ZN6nr20034core19incident_track_wrapEjj
.type _ZN6nr20034core19incident_track_wrapEjj, @function
.p2align 2
_ZN6nr20034core19incident_track_wrapEjj:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size _ZN6nr20034core19incident_track_wrapEjj, .-_ZN6nr20034core19incident_track_wrapEjj
.globl _ZN6nr20034core19pacing_forward_wrapEjj
.type _ZN6nr20034core19pacing_forward_wrapEjj, @function
.p2align 2
_ZN6nr20034core19pacing_forward_wrapEjj:
    b _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
.size _ZN6nr20034core19pacing_forward_wrapEjj, .-_ZN6nr20034core19pacing_forward_wrapEjj
.globl _ZN6nr20034core19wrap_reset_positionEj
.type _ZN6nr20034core19wrap_reset_positionEj, @function
.p2align 2
_ZN6nr20034core19wrap_reset_positionEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core19wrap_reset_positionEj, .-_ZN6nr20034core19wrap_reset_positionEj
.globl _ZN6nr20034core20derive_wrap_0051700aEj
.type _ZN6nr20034core20derive_wrap_0051700aEj, @function
.p2align 2
_ZN6nr20034core20derive_wrap_0051700aEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core20derive_wrap_0051700aEj, .-_ZN6nr20034core20derive_wrap_0051700aEj
.globl _ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE
.type _ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE, @function
.p2align 2
_ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE:
    b _ZN6nr20034core18SeriesProfileValue20destroy_rts_10012810Ev
.size _ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE, .-_ZN6nr20034core20destroy_profile_baseEPNS0_18SeriesProfileValueE
.globl _ZN6nr20034core20spline_wrap_0051700aEj
.type _ZN6nr20034core20spline_wrap_0051700aEj, @function
.p2align 2
_ZN6nr20034core20spline_wrap_0051700aEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core20spline_wrap_0051700aEj, .-_ZN6nr20034core20spline_wrap_0051700aEj
.globl _ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej
.type _ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej, @function
.p2align 2
_ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size _ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej, .-_ZN6nr20034core20vehicle_extended_abi23random_uniform_005f56b0Ej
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
.globl _ZN6nr20034core22controls_wrap_0051700aEj
.type _ZN6nr20034core22controls_wrap_0051700aEj, @function
.p2align 2
_ZN6nr20034core22controls_wrap_0051700aEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core22controls_wrap_0051700aEj, .-_ZN6nr20034core22controls_wrap_0051700aEj
.globl _ZN6nr20034core22distance_wrap_0051700aEj
.type _ZN6nr20034core22distance_wrap_0051700aEj, @function
.p2align 2
_ZN6nr20034core22distance_wrap_0051700aEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core22distance_wrap_0051700aEj, .-_ZN6nr20034core22distance_wrap_0051700aEj
.globl _ZN6nr20034core22penalty_race_clock_st0Ev
.type _ZN6nr20034core22penalty_race_clock_st0Ev, @function
.p2align 2
_ZN6nr20034core22penalty_race_clock_st0Ev:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size _ZN6nr20034core22penalty_race_clock_st0Ev, .-_ZN6nr20034core22penalty_race_clock_st0Ev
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
.globl _ZN6nr20034core22remaining_track_lengthEv
.type _ZN6nr20034core22remaining_track_lengthEv, @function
.p2align 2
_ZN6nr20034core22remaining_track_lengthEv:
    b _ZN2nr7physics21track_length_00516e1aEv
.size _ZN6nr20034core22remaining_track_lengthEv, .-_ZN6nr20034core22remaining_track_lengthEv
.globl _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
.type _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii, @function
.p2align 2
_ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii:
    b _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
.size _ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii, .-_ZN6nr20034core22single_base_initializeEPNS0_18SeriesProfileValueEiPKcS4_S4_ii
.globl _ZN6nr20034core23race_neighbor_pair_wrapEjj
.type _ZN6nr20034core23race_neighbor_pair_wrapEjj, @function
.p2align 2
_ZN6nr20034core23race_neighbor_pair_wrapEjj:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size _ZN6nr20034core23race_neighbor_pair_wrapEjj, .-_ZN6nr20034core23race_neighbor_pair_wrapEjj
.globl _ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev
.type _ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev, @function
.p2align 2
_ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev:
    b _ZN6nr20037network14SessionResults16refresh_005398f0Ev
.size _ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev, .-_ZN6nr20034core24MainSessionResultsBridge16refresh_005398f0Ev
.globl _ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev
.type _ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev, @function
.p2align 2
_ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev:
    b _ZN6nr20037network14SessionResults21reset_clocks_005397e0Ev
.size _ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev, .-_ZN6nr20034core24MainSessionResultsBridge21reset_clocks_005397e0Ev
.globl _ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev
.type _ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev, @function
.p2align 2
_ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev:
    b _ZN6nr20037network14SessionResults22reset_results_00539730Ev
.size _ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev, .-_ZN6nr20034core24MainSessionResultsBridge22reset_results_00539730Ev
.globl _ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev
.type _ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev, @function
.p2align 2
_ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev:
    b _ZN6nr20037network22SessionResultTransport25clear_mode_flags_005397d0Ev
.size _ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev, .-_ZN6nr20034core24MainSessionResultsBridge25clear_mode_flags_005397d0Ev
.globl _ZN6nr20034core24penalty_track_length_st0Ev
.type _ZN6nr20034core24penalty_track_length_st0Ev, @function
.p2align 2
_ZN6nr20034core24penalty_track_length_st0Ev:
    b _ZN2nr7physics21track_length_00516e1aEv
.size _ZN6nr20034core24penalty_track_length_st0Ev, .-_ZN6nr20034core24penalty_track_length_st0Ev
.globl _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
.type _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE, @function
.p2align 2
_ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE:
    b _ZN6nr20034core17TrackPitSelection14speed_004fff80Ev
.size _ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE, .-_ZN6nr20034core24pit_exit_selection_speedEPNS0_17TrackPitSelectionE
.globl _ZN6nr20034core24session_seconds_005099e0Ev
.type _ZN6nr20034core24session_seconds_005099e0Ev, @function
.p2align 2
_ZN6nr20034core24session_seconds_005099e0Ev:
    b session_seconds_005099e0_impl
.size _ZN6nr20034core24session_seconds_005099e0Ev, .-_ZN6nr20034core24session_seconds_005099e0Ev
.globl _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
.type _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv, @function
.p2align 2
_ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv:
    b _ZN6nr20034core24VehicleAuxiliarySwitches15sample_00520910EjPKv
.size _ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv, .-_ZN6nr20034core25main_auxiliary_sample_st0EPNS0_24VehicleAuxiliarySwitchesEjPKv
.globl _ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi
.type _ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi, @function
.p2align 2
_ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi:
    b _ZN2nr7physics15ModelLapRecords18lap_count_005443c0Ei
.size _ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi, .-_ZN6nr20034core25read_cut_course_lap_countEPKN2nr7physics15ModelLapRecordsEi
.globl _ZN6nr20034core25stage_begin_bank_00578610EPv
.type _ZN6nr20034core25stage_begin_bank_00578610EPv, @function
.p2align 2
_ZN6nr20034core25stage_begin_bank_00578610EPv:
    b _ZN6nr20034core15ServerModelBank22begin_session_00578610Ev
.size _ZN6nr20034core25stage_begin_bank_00578610EPv, .-_ZN6nr20034core25stage_begin_bank_00578610EPv
.globl _ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
.type _ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii, @function
.p2align 2
_ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii:
    b _ZN6nr20034core12construct_80EPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
.size _ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii, .-_ZN6nr20034core26construct_autochat_profileEPNS0_20BoundedStringProfileILm80EEEiPKcS5_S5_Pcii
.globl _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
.type _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii, @function
.p2align 2
_ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii:
    b _ZN2nr7physics26rts_ProfileValue_constructEPN6nr20034core18SeriesProfileValueEPviPKcS7_S7_ii
.size _ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii, .-_ZN6nr20034core26construct_profile_005cfd02EPNS0_18SeriesProfileValueEPviPKcS5_S5_ii
.globl _ZN6nr20034core26remaining_rules_model_timeEv
.type _ZN6nr20034core26remaining_rules_model_timeEv, @function
.p2align 2
_ZN6nr20034core26remaining_rules_model_timeEv:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size _ZN6nr20034core26remaining_rules_model_timeEv, .-_ZN6nr20034core26remaining_rules_model_timeEv
.globl _ZN6nr20034core26remaining_rules_track_wrapEjj
.type _ZN6nr20034core26remaining_rules_track_wrapEjj, @function
.p2align 2
_ZN6nr20034core26remaining_rules_track_wrapEjj:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size _ZN6nr20034core26remaining_rules_track_wrapEjj, .-_ZN6nr20034core26remaining_rules_track_wrapEjj
.globl _ZN6nr20034core27random_uniform_x87_005f56b0Ej
.type _ZN6nr20034core27random_uniform_x87_005f56b0Ej, @function
.p2align 2
_ZN6nr20034core27random_uniform_x87_005f56b0Ej:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size _ZN6nr20034core27random_uniform_x87_005f56b0Ej, .-_ZN6nr20034core27random_uniform_x87_005f56b0Ej
.globl _ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_
.type _ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_, @function
.p2align 2
_ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_:
    b _ZN6nr20034core19ServerSessionEngine22begin_session_005a4100EjjPv
.size _ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_, .-_ZN6nr20034core27stage_begin_engine_005a4100EPvjjS1_
.globl _ZN6nr20034core27track_pair_forward_wrap_x87Ejj
.type _ZN6nr20034core27track_pair_forward_wrap_x87Ejj, @function
.p2align 2
_ZN6nr20034core27track_pair_forward_wrap_x87Ejj:
    b _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
.size _ZN6nr20034core27track_pair_forward_wrap_x87Ejj, .-_ZN6nr20034core27track_pair_forward_wrap_x87Ejj
.globl _ZN6nr20034core28main_selected_model_0055ab00Ev
.type _ZN6nr20034core28main_selected_model_0055ab00Ev, @function
.p2align 2
_ZN6nr20034core28main_selected_model_0055ab00Ev:
    b _ZN6nr20034core30selected_server_model_0055ab00Ev
.size _ZN6nr20034core28main_selected_model_0055ab00Ev, .-_ZN6nr20034core28main_selected_model_0055ab00Ev
.globl _ZN6nr20034core28remaining_track_forward_wrapEjj
.type _ZN6nr20034core28remaining_track_forward_wrapEjj, @function
.p2align 2
_ZN6nr20034core28remaining_track_forward_wrapEjj:
    b _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
.size _ZN6nr20034core28remaining_track_forward_wrapEjj, .-_ZN6nr20034core28remaining_track_forward_wrapEjj
.globl _ZN6nr20034core29remaining_track_position_wrapEj
.type _ZN6nr20034core29remaining_track_position_wrapEj, @function
.p2align 2
_ZN6nr20034core29remaining_track_position_wrapEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20034core29remaining_track_position_wrapEj, .-_ZN6nr20034core29remaining_track_position_wrapEj
.globl _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
.type _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev, @function
.p2align 2
_ZN6nr20034core31main_auxiliary_damage_scale_st0Ev:
    b _ZN2nr7physics25get_damage_scale_00547ec0Ev
.size _ZN6nr20034core31main_auxiliary_damage_scale_st0Ev, .-_ZN6nr20034core31main_auxiliary_damage_scale_st0Ev
.globl _ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j
.type _ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j, @function
.p2align 2
_ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j:
    b _ZN6nr20034core16TrackPairDefault14limit_00527560EPvj
.size _ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j, .-_ZN6nr20034core32race_neighbor_default_path_limitEPvS1_j
.globl _ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_
.type _ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_, @function
.p2align 2
_ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_:
    b _ZN6nr20034core16TrackPairDefault14scale_00527970EPv
.size _ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_, .-_ZN6nr20034core32race_neighbor_default_path_scaleEPvS1_
.globl _ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj
.type _ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj, @function
.p2align 2
_ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj:
    b _ZN2nr7physics30calculate_track_frame_005f5960EPvfff
.size _ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj, .-_ZN6nr20034core33calculate_stage_track_frame_wordsEPvjjj
.globl _ZN6nr20034core36main_track_rules_model_time_00509a20Ev
.type _ZN6nr20034core36main_track_rules_model_time_00509a20Ev, @function
.p2align 2
_ZN6nr20034core36main_track_rules_model_time_00509a20Ev:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size _ZN6nr20034core36main_track_rules_model_time_00509a20Ev, .-_ZN6nr20034core36main_track_rules_model_time_00509a20Ev
.globl _ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd
.type _ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd, @function
.p2align 2
_ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd:
    b _ZN6nr20034core18TrackStepProtected16replace_0040bde0EPKv
.size _ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd, .-_ZN6nr20034core38update_stage_protected_double_0040bde0EPvPKd
.globl _ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej
.type _ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej, @function
.p2align 2
_ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size _ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej, .-_ZN6nr20034core40main_track_rules_random_uniform_005f56b0Ej
.globl _ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev
.type _ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev, @function
.p2align 2
_ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev:
    b session_seconds_005099e0_impl
.size _ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev, .-_ZN6nr20034core41main_track_rules_session_seconds_005099e0Ev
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
.globl _ZN6nr20037network11draw_detail10mix_curvesEPVjS3_
.type _ZN6nr20037network11draw_detail10mix_curvesEPVjS3_, @function
.p2align 2
_ZN6nr20037network11draw_detail10mix_curvesEPVjS3_:
    b _ZN6nr20038graphics31mix_model_sound_curves_in_frameEPVjS2_
.size _ZN6nr20037network11draw_detail10mix_curvesEPVjS3_, .-_ZN6nr20037network11draw_detail10mix_curvesEPVjS3_
.globl _ZN6nr20037network11draw_detail11attenuationEjjjj
.type _ZN6nr20037network11draw_detail11attenuationEjjjj, @function
.p2align 2
_ZN6nr20037network11draw_detail11attenuationEjjjj:
    b _ZN6nr20038graphics41model_track_attenuation_callback_00564ad0Ejjjj
.size _ZN6nr20037network11draw_detail11attenuationEjjjj, .-_ZN6nr20037network11draw_detail11attenuationEjjjj
.globl _ZN6nr20037network11draw_detail13random_sampleEj
.type _ZN6nr20037network11draw_detail13random_sampleEj, @function
.p2align 2
_ZN6nr20037network11draw_detail13random_sampleEj:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size _ZN6nr20037network11draw_detail13random_sampleEj, .-_ZN6nr20037network11draw_detail13random_sampleEj
.globl _ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE
.type _ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE, @function
.p2align 2
_ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE:
    b _ZN6nr20038graphics39sample_model_track_attenuation_0051658aEPvPFejjjjE
.size _ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE, .-_ZN6nr20037network11draw_detail18sample_attenuationEPvPFejjjjE
.globl _ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj
.type _ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj, @function
.p2align 2
_ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj:
    b _ZN2nr7physics30calculate_track_frame_005f5960EPvfff
.size _ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj, .-_ZN6nr20037network15frame_event_abi27calculate_track_frame_wordsEPvjjj
.globl _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
.type _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj, @function
.p2align 2
_ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj:
    b _ZN6nr20037network8grid_abi18cell_time_00543880EPNS0_16RecordedGridViewEjj
.size _ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj, .-_ZN6nr20037network16RecordedGridView18cell_time_00543880Ejj
.globl _ZN6nr20037network17result_model_timeEv
.type _ZN6nr20037network17result_model_timeEv, @function
.p2align 2
_ZN6nr20037network17result_model_timeEv:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size _ZN6nr20037network17result_model_timeEv, .-_ZN6nr20037network17result_model_timeEv
.globl _ZN6nr20037network20render_transform_abi4wrapEj
.type _ZN6nr20037network20render_transform_abi4wrapEj, @function
.p2align 2
_ZN6nr20037network20render_transform_abi4wrapEj:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
.size _ZN6nr20037network20render_transform_abi4wrapEj, .-_ZN6nr20037network20render_transform_abi4wrapEj
.globl _ZN6nr20037network22named_forward_distanceEjj
.type _ZN6nr20037network22named_forward_distanceEjj, @function
.p2align 2
_ZN6nr20037network22named_forward_distanceEjj:
    b _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
.size _ZN6nr20037network22named_forward_distanceEjj, .-_ZN6nr20037network22named_forward_distanceEjj
.globl _ZN6nr20037network24context_latency_005c32d0EPh
.type _ZN6nr20037network24context_latency_005c32d0EPh, @function
.p2align 2
_ZN6nr20037network24context_latency_005c32d0EPh:
    b _ZN6nr20034core20vehicle_extended_abi24context_latency_005c32d0EPh
.size _ZN6nr20037network24context_latency_005c32d0EPh, .-_ZN6nr20037network24context_latency_005c32d0EPh
.globl _ZN6nr20037network27model_frame_height_00551890Ej
.type _ZN6nr20037network27model_frame_height_00551890Ej, @function
.p2align 2
_ZN6nr20037network27model_frame_height_00551890Ej:
    b nr2003_network_model_frame_height_00551890_impl
.size _ZN6nr20037network27model_frame_height_00551890Ej, .-_ZN6nr20037network27model_frame_height_00551890Ej
.globl _ZN6nr20037network28model_frame_lateral_00551920Ej
.type _ZN6nr20037network28model_frame_lateral_00551920Ej, @function
.p2align 2
_ZN6nr20037network28model_frame_lateral_00551920Ej:
    b _ZN6nr20037network22selection_extended_abi28model_frame_lateral_00551920Ej
.size _ZN6nr20037network28model_frame_lateral_00551920Ej, .-_ZN6nr20037network28model_frame_lateral_00551920Ej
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
.globl car_profile_load_from_memory_005cfec4
.type car_profile_load_from_memory_005cfec4, @function
.p2align 2
car_profile_load_from_memory_005cfec4:
    b _ZN2nr7physics37rts_profile_load_from_memory_10010bc0EiPKc
.size car_profile_load_from_memory_005cfec4, .-car_profile_load_from_memory_005cfec4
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
    b _ZN2nr7physics34rts_construct_default_set_10012820EPNS0_20RtsProfileDefaultSetEPv
.size construct_player_defaults, .-construct_player_defaults
.globl destroy_player_defaults
.type destroy_player_defaults, @function
.p2align 2
destroy_player_defaults:
    b _ZN2nr7physics32rts_destroy_default_set_10012840EPNS0_20RtsProfileDefaultSetEPv
.size destroy_player_defaults, .-destroy_player_defaults
.globl discovery_target_base_found_command
.type discovery_target_base_found_command, @function
.p2align 2
discovery_target_base_found_command:
    b _ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb
.size discovery_target_base_found_command, .-discovery_target_base_found_command
.globl discovery_target_base_found_file
.type discovery_target_base_found_file, @function
.p2align 2
discovery_target_base_found_file:
    b _ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb
.size discovery_target_base_found_file, .-discovery_target_base_found_file
.globl discovery_target_base_initialize
.type discovery_target_base_initialize, @function
.p2align 2
discovery_target_base_initialize:
    b _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
.size discovery_target_base_initialize, .-discovery_target_base_initialize
.globl discovery_target_base_uninitialize
.type discovery_target_base_uninitialize, @function
.p2align 2
discovery_target_base_uninitialize:
    b _ZN12ProfileValue12UninitializeEv
.size discovery_target_base_uninitialize, .-discovery_target_base_uninitialize
.globl discovery_target_delete
.type discovery_target_delete, @function
.p2align 2
discovery_target_delete:
    b _ZN6nr20037network22DiscoveryTargetProfile15delete_00423020Eh
.size discovery_target_delete, .-discovery_target_delete
.globl input_apply_mechanical_fault
.type input_apply_mechanical_fault, @function
.p2align 2
input_apply_mechanical_fault:
    b _ZN2nr7physics31apply_mechanical_fault_0052e8a0EPNS0_21MechanicalFaultTargetEiiihf
.size input_apply_mechanical_fault, .-input_apply_mechanical_fault
.globl lap_class_provider_005438c0
.type lap_class_provider_005438c0, @function
.p2align 2
lap_class_provider_005438c0:
    b _ZN6nr20037network16RecordedGridView16flag_28_005438c0Ejj
.size lap_class_provider_005438c0, .-lap_class_provider_005438c0
.globl lap_crt_provider_006cc08f
.type lap_crt_provider_006cc08f, @function
.p2align 2
lap_crt_provider_006cc08f:
    b _ZN6nr20034core23crt_reallocate_006cc08fEPvj
.size lap_crt_provider_006cc08f, .-lap_crt_provider_006cc08f
.globl pit_motion_capture_abi
.type pit_motion_capture_abi, @function
.p2align 2
pit_motion_capture_abi:
    b _ZN6nr20034core19CrashFrameAuxiliary16capture_005a02b0EjPKvjj
.size pit_motion_capture_abi, .-pit_motion_capture_abi
.globl profile_base_found_command
.type profile_base_found_command, @function
.p2align 2
profile_base_found_command:
    b _ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb
.size profile_base_found_command, .-profile_base_found_command
.globl profile_base_found_file
.type profile_base_found_file, @function
.p2align 2
profile_base_found_file:
    b _ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb
.size profile_base_found_file, .-profile_base_found_file
.globl profile_base_initialize
.type profile_base_initialize, @function
.p2align 2
profile_base_initialize:
    b _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
.size profile_base_initialize, .-profile_base_initialize
.globl profile_base_uninitialize
.type profile_base_uninitialize, @function
.p2align 2
profile_base_uninitialize:
    b _ZN12ProfileValue12UninitializeEv
.size profile_base_uninitialize, .-profile_base_uninitialize
.globl profile_integer_delete
.type profile_integer_delete, @function
.p2align 2
profile_integer_delete:
    b _ZN6nr20034core20SeriesIntegerProfile15delete_00411220Eh
.size profile_integer_delete, .-profile_integer_delete
.globl profile_name_delete
.type profile_name_delete, @function
.p2align 2
profile_name_delete:
    b _ZN6nr20034core17SeriesNameProfile15delete_00446110Eh
.size profile_name_delete, .-profile_name_delete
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
.globl root_profile_value_constructor
.type root_profile_value_constructor, @function
.p2align 2
root_profile_value_constructor:
    b _ZN2nr7physics26rts_ProfileValue_constructEPN6nr20034core18SeriesProfileValueEPviPKcS7_S7_ii
.size root_profile_value_constructor, .-root_profile_value_constructor
.globl season_base_found_command
.type season_base_found_command, @function
.p2align 2
season_base_found_command:
    b _ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb
.size season_base_found_command, .-season_base_found_command
.globl season_base_found_file
.type season_base_found_file, @function
.p2align 2
season_base_found_file:
    b _ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb
.size season_base_found_file, .-season_base_found_file
.globl season_base_initialize
.type season_base_initialize, @function
.p2align 2
season_base_initialize:
    b _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
.size season_base_initialize, .-season_base_initialize
.globl season_base_uninitialize
.type season_base_uninitialize, @function
.p2align 2
season_base_uninitialize:
    b _ZN12ProfileValue12UninitializeEv
.size season_base_uninitialize, .-season_base_uninitialize
.globl track_profile_base_found_command
.type track_profile_base_found_command, @function
.p2align 2
track_profile_base_found_command:
    b _ZN6nr20034core18SeriesProfileValue34set_found_on_command_line_00401180Eb
.size track_profile_base_found_command, .-track_profile_base_found_command
.globl track_profile_base_found_file
.type track_profile_base_found_file, @function
.p2align 2
track_profile_base_found_file:
    b _ZN6nr20034core18SeriesProfileValue26set_found_in_file_00401170Eb
.size track_profile_base_found_file, .-track_profile_base_found_file
.globl track_profile_base_initialize
.type track_profile_base_initialize, @function
.p2align 2
track_profile_base_initialize:
    b _ZN12ProfileValue10InitializeEiPKcS1_S1_NS_10SaveOptionES2_
.size track_profile_base_initialize, .-track_profile_base_initialize
.globl track_profile_base_uninitialize
.type track_profile_base_uninitialize, @function
.p2align 2
track_profile_base_uninitialize:
    b _ZN12ProfileValue12UninitializeEv
.size track_profile_base_uninitialize, .-track_profile_base_uninitialize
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
    b _ZN2nr7physics37interpolate_track_path_front_00410a90EPKvf
.size vs_raw_00410a90, .-vs_raw_00410a90
.globl vs_raw_00410ae0
.type vs_raw_00410ae0, @function
.p2align 2
vs_raw_00410ae0:
    b _ZN2nr7physics36interpolate_track_path_rear_00410ae0EPKvf
.size vs_raw_00410ae0, .-vs_raw_00410ae0
.globl vs_raw_00413e20
.type vs_raw_00413e20, @function
.p2align 2
vs_raw_00413e20:
    b _ZN6nr20034core30get_track_model_rules_00413e20Ev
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
    b _ZN6nr20034core15StageTrackRules27restrict_lap_count_00415a30Ej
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
    b _ZN6nr20034core31activate_session_model_00434780Ejh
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
    b _ZN6nr20034core17TrackPitSelection14speed_004fff80Ev
.size vs_raw_004fff80, .-vs_raw_004fff80
.globl vs_raw_004fffa0
.type vs_raw_004fffa0, @function
.p2align 2
vs_raw_004fffa0:
    b _ZN6nr20034core17TrackPitSelection13flag_004fffa0Ev
.size vs_raw_004fffa0, .-vs_raw_004fffa0
.globl vs_raw_005099b0
.type vs_raw_005099b0, @function
.p2align 2
vs_raw_005099b0:
    b _ZN2nr7physics18race_mode_005099b0Ev
.size vs_raw_005099b0, .-vs_raw_005099b0
.globl vs_raw_00509a20
.type vs_raw_00509a20, @function
.p2align 2
vs_raw_00509a20:
    b _ZN6nr20034core20vehicle_extended_abi19model_time_00509a20Ev
.size vs_raw_00509a20, .-vs_raw_00509a20
.globl vs_raw_00509b60
.type vs_raw_00509b60, @function
.p2align 2
vs_raw_00509b60:
    b _ZN6nr20034core31game_server_model_mode_00509b60Ei
.size vs_raw_00509b60, .-vs_raw_00509b60
.globl vs_raw_0050a170
.type vs_raw_0050a170, @function
.p2align 2
vs_raw_0050a170:
    b _ZN2nr7physics33evaluate_track_path_drag_0050a170Ef
.size vs_raw_0050a170, .-vs_raw_0050a170
.globl vs_raw_0050a1b0
.type vs_raw_0050a1b0, @function
.p2align 2
vs_raw_0050a1b0:
    b _ZN2nr7physics33evaluate_track_path_rear_0050a1b0Ef
.size vs_raw_0050a1b0, .-vs_raw_0050a1b0
.globl vs_raw_0050a1f0
.type vs_raw_0050a1f0, @function
.p2align 2
vs_raw_0050a1f0:
    b _ZN2nr7physics34evaluate_track_path_front_0050a1f0Ef
.size vs_raw_0050a1f0, .-vs_raw_0050a1f0
.globl vs_raw_005100c0
.type vs_raw_005100c0, @function
.p2align 2
vs_raw_005100c0:
    b track_material_grip_005100c0
.size vs_raw_005100c0, .-vs_raw_005100c0
.globl vs_raw_00516d3a
.type vs_raw_00516d3a, @function
.p2align 2
vs_raw_00516d3a:
    b _ZN6nr20034core24track_pair_wrap_00516d3aEjj
.size vs_raw_00516d3a, .-vs_raw_00516d3a
.globl vs_raw_00516daa
.type vs_raw_00516daa, @function
.p2align 2
vs_raw_00516daa:
    b _ZN6nr20034core32track_pair_forward_wrap_00516daaEjj
.size vs_raw_00516daa, .-vs_raw_00516daa
.globl vs_raw_00516e1a
.type vs_raw_00516e1a, @function
.p2align 2
vs_raw_00516e1a:
    b _ZN2nr7physics21track_length_00516e1aEv
.size vs_raw_00516e1a, .-vs_raw_00516e1a
.globl vs_raw_0051700a
.type vs_raw_0051700a, @function
.p2align 2
vs_raw_0051700a:
    b _ZN6nr20034core28track_position_wrap_0051700aEj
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
    b _ZN6nr20034core39update_track_surface_pose_slot_0051ce70EPvPh
.size vs_raw_0051ce70, .-vs_raw_0051ce70
.globl vs_raw_0051db70
.type vs_raw_0051db70, @function
.p2align 2
vs_raw_0051db70:
    b _ZN6nr20034core36apply_pit_motion_correction_0051db70EPh
.size vs_raw_0051db70, .-vs_raw_0051db70
.globl vs_raw_0051dc10
.type vs_raw_0051dc10, @function
.p2align 2
vs_raw_0051dc10:
    b _ZN6nr20034core38counter_rotate_pit_car_motion_0051dc10EPh
.size vs_raw_0051dc10, .-vs_raw_0051dc10
.globl vs_raw_0051dd90
.type vs_raw_0051dd90, @function
.p2align 2
vs_raw_0051dd90:
    b _ZN6nr20034core31update_pit_motion_tail_0051dd90EPhj
.size vs_raw_0051dd90, .-vs_raw_0051dd90
.globl vs_raw_0051f7f0
.type vs_raw_0051f7f0, @function
.p2align 2
vs_raw_0051f7f0:
    b _ZN6nr20034core53dispatch_crash_if_pit_motion_cannot_continue_0051f7f0EPh
.size vs_raw_0051f7f0, .-vs_raw_0051f7f0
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
.globl vs_raw_00520e50
.type vs_raw_00520e50, @function
.p2align 2
vs_raw_00520e50:
    b _ZN6nr20034core24VehicleAuxiliarySwitches19any_active_00520e50Ev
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
    b _ZN6nr20034core24VehicleAuxiliarySwitches30sum_switch_value_loss_00520fb0Ev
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
    b _ZN6nr20034core23VehicleAuxiliaryControl24start_auxiliary_00521bc0Ev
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
    b _ZN6nr20034core23VehicleAuxiliaryControl19reset_mode_00521fe0Ev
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
    b _ZN6nr20034core23VehicleAuxiliaryControl20write_group_00523b00EPvjh
.size vs_raw_00523b00, .-vs_raw_00523b00
.globl vs_raw_00527560
.type vs_raw_00527560, @function
.p2align 2
vs_raw_00527560:
    b _ZN6nr20034core16TrackPairDefault14limit_00527560EPvj
.size vs_raw_00527560, .-vs_raw_00527560
.globl vs_raw_0052b4c0
.type vs_raw_0052b4c0, @function
.p2align 2
vs_raw_0052b4c0:
    b _ZN6nr20034core16ModelPreparation23reset_children_0052b4c0Ev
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
    b _ZN6nr20034core15TrackFrameModel22activate_bank_0052e0a0Ej
.size vs_raw_0052e0a0, .-vs_raw_0052e0a0
.globl vs_raw_0052f2c0
.type vs_raw_0052f2c0, @function
.p2align 2
vs_raw_0052f2c0:
    b _ZN2nr7physics33compare_track_path_range_0052f2c0Efff
.size vs_raw_0052f2c0, .-vs_raw_0052f2c0
.globl vs_raw_0052f7d0
.type vs_raw_0052f7d0, @function
.p2align 2
vs_raw_0052f7d0:
    b _ZN6nr20034core18VehicleGarageModel16refresh_0052f7d0Ev
.size vs_raw_0052f7d0, .-vs_raw_0052f7d0
.globl vs_raw_00536280
.type vs_raw_00536280, @function
.p2align 2
vs_raw_00536280:
    b _ZN2nr7physics23pit_lane_entry_00536280EPvi
.size vs_raw_00536280, .-vs_raw_00536280
.globl vs_raw_00538ab0
.type vs_raw_00538ab0, @function
.p2align 2
vs_raw_00538ab0:
    b _ZN2nr7physics24model_interface_00538ab0Ev
.size vs_raw_00538ab0, .-vs_raw_00538ab0
.globl vs_raw_00538ac0
.type vs_raw_00538ac0, @function
.p2align 2
vs_raw_00538ac0:
    b _ZN6nr20034core33server_session_interface_00538ac0Ev
.size vs_raw_00538ac0, .-vs_raw_00538ac0
.globl vs_raw_00538ae0
.type vs_raw_00538ae0, @function
.p2align 2
vs_raw_00538ae0:
    b _ZN2nr7physics23race_interface_00538ae0Ev
.size vs_raw_00538ae0, .-vs_raw_00538ae0
.globl vs_raw_00538b20
.type vs_raw_00538b20, @function
.p2align 2
vs_raw_00538b20:
    b _ZN6nr20034core36server_background_interface_00538b20Ev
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
    b _ZN6nr20034core18SessionResetAccess14query_0053b6a0Ej
.size vs_raw_0053b6a0, .-vs_raw_0053b6a0
.globl vs_raw_005443c0
.type vs_raw_005443c0, @function
.p2align 2
vs_raw_005443c0:
    b _ZN2nr7physics15ModelLapRecords18lap_count_005443c0Ei
.size vs_raw_005443c0, .-vs_raw_005443c0
.globl vs_raw_00544bf0
.type vs_raw_00544bf0, @function
.p2align 2
vs_raw_00544bf0:
    b _ZN2nr7physics27race_configuration_00544bf0Ev
.size vs_raw_00544bf0, .-vs_raw_00544bf0
.globl vs_raw_00546840
.type vs_raw_00546840, @function
.p2align 2
vs_raw_00546840:
    b _ZN6nr20034core31server_simulation_tick_00546840Ev
.size vs_raw_00546840, .-vs_raw_00546840
.globl vs_raw_005500b0
.type vs_raw_005500b0, @function
.p2align 2
vs_raw_005500b0:
    b _ZN6nr20034core34set_control_pair_override_005500b0Eh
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
    b _ZN2nr7physics25get_model_damage_00567610Ei
.size vs_raw_00567610, .-vs_raw_00567610
.globl vs_raw_005a02b0
.type vs_raw_005a02b0, @function
.p2align 2
vs_raw_005a02b0:
    b _ZN6nr20034core19CrashFrameAuxiliary16capture_005a02b0EjPKvjj
.size vs_raw_005a02b0, .-vs_raw_005a02b0
.globl vs_raw_005f56b0
.type vs_raw_005f56b0, @function
.p2align 2
vs_raw_005f56b0:
    b _ZN6nr20034core23random_uniform_005f56b0Ej
.size vs_raw_005f56b0, .-vs_raw_005f56b0
.globl vs_raw_005f5890
.type vs_raw_005f5890, @function
.p2align 2
vs_raw_005f5890:
    b _ZN6nr20037network23lock_protected_005f5890EPv
.size vs_raw_005f5890, .-vs_raw_005f5890
.globl vs_raw_005f58a0
.type vs_raw_005f58a0, @function
.p2align 2
vs_raw_005f58a0:
    b _ZN6nr20037network25unlock_protected_005f58a0EPv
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
    b _ZN6nr20034core27set_track_velocity_005f5ac0EjPKvS2_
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
    b _ZN6nr20034core35extract_track_frame_angles_005f74c0EPvS1_S1_PKv
.size vs_raw_005f74c0, .-vs_raw_005f74c0
.globl vs_raw_005f7c50
.type vs_raw_005f7c50, @function
.p2align 2
vs_raw_005f7c50:
    b _ZN6nr20037network18task_rate_005f7c50Ev
.size vs_raw_005f7c50, .-vs_raw_005f7c50
.globl vs_raw_006c4f81
.type vs_raw_006c4f81, @function
.p2align 2
vs_raw_006c4f81:
    b _ZN6nr20034core15format_006c4f81EPcPKcz
.size vs_raw_006c4f81, .-vs_raw_006c4f81

.section .note.GNU-stack,"",@progbits

/* IAT function-pointer slots (data, not trampolines) */
.section .data.rel.ro.nr_unix_iat,"aw",@progbits
.globl buffered_audio_stream_construct
.type buffered_audio_stream_construct, @object
.p2align 3
buffered_audio_stream_construct:
    .quad construct_single_stream_10013470
.size buffered_audio_stream_construct, 8
.globl buffered_audio_stream_destroy
.type buffered_audio_stream_destroy, @object
.p2align 3
buffered_audio_stream_destroy:
    .quad destroy_single_stream_100134d0
.size buffered_audio_stream_destroy, 8
.globl main_stream_construct_006e962c
.type main_stream_construct_006e962c, @object
.p2align 3
main_stream_construct_006e962c:
    .quad construct_single_stream_10013470
.size main_stream_construct_006e962c, 8
.globl main_stream_destroy_006e9628
.type main_stream_destroy_006e9628, @object
.p2align 3
main_stream_destroy_006e9628:
    .quad destroy_single_stream_100134d0
.size main_stream_destroy_006e9628, 8

#endif
