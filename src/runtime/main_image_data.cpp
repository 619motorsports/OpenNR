static_assert(sizeof(void*) == 4);

#pragma bss_seg(push, main_image_zeroes, ".bss$MainZero")
namespace nr2003::core {
// NR2003.exe .data zero tail: 00761000..00FAFFFF. No source class size is inferred.
// Evidence: .local/core/main-data-section-v1/sections.json.
alignas(4096) unsigned char main_zero_state_00761000[0x84f000];
}
#pragma bss_seg(pop, main_image_zeroes)

#pragma bss_seg(push, main_early_zeroes, ".bss$MainEarly")
namespace nr2003::core {
// NR2003.exe file-backed zeroes at 00760B30..00760FFF.
alignas(4) unsigned char main_zero_prefix_00760b30[0x4d0];
}
#pragma bss_seg(pop, main_early_zeroes)
