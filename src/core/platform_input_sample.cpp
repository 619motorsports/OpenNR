// Legacy DirectInput/x87 input sampling has been replaced by the cross-platform
// SDL3 backend in src/core/platform_input_sdl3.cpp.
// Retained as a minimal translation unit for x87_extended_units.cmake compatibility.
namespace nr2003::core {
void platform_input_sample_sdl3_compat_anchor() {}
}
