#if !defined(NR2003_EXTENDED_X87)
#error This function requires the extended x87 compiler rule.
#endif
static_assert(__LDBL_MANT_DIG__==64&&__LDBL_MAX_EXP__==16384,"x87 extended format required");

namespace nr2003::core {
extern const unsigned random_scale_006f8b68[2];
int __cdecl random_integer_005f5670(unsigned);

// Main 005F56B0, 35 bytes. Publish and reload the actual argument before conversion.
// shortcut: EDX needs this compiler rule. Recheck before compiler upgrades.
__declspec(noinline) long double __cdecl random_uniform_005f56b0(unsigned)
    __asm__("?random_uniform_005f56b0@core@nr2003@@YAXI@Z");
long double __cdecl random_uniform_005f56b0(unsigned) {
    auto* home=reinterpret_cast<volatile unsigned*>(static_cast<unsigned char*>(__builtin_frame_address(0))+8);
    const unsigned index=home[0];
    const unsigned value=(static_cast<unsigned>(random_integer_005f5670(index))&0x7ffffffeu)|1u;
    home[0]=value;
    const int decoded=*reinterpret_cast<const volatile int*>(home);
    const auto* scale=reinterpret_cast<const double*>(random_scale_006f8b68);
    return static_cast<long double>(decoded)*scale[0];
}

}
