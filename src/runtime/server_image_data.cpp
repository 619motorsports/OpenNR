static_assert(sizeof(void*) == 4);

#pragma bss_seg(push, server_image_zeroes, ".bss$ServerZero")
namespace nr2003::server {
// Server .data zero tail: 00760000..00FAEFFF.
alignas(4096) unsigned char server_zero_state_00760000[0x84f000];
}
#pragma bss_seg(pop, server_image_zeroes)

#pragma bss_seg(push, server_early_zeroes, ".bss$ServerEarly")
namespace nr2003::server {
// Server file-backed zeroes at 0075FBA0..0075FFFF.
alignas(4) unsigned char server_zero_prefix_0075fba0[0x460];
}
#pragma bss_seg(pop, server_early_zeroes)
