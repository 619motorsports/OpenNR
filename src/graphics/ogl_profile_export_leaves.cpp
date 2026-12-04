#include "ogl_profile_export_leaves.h"

// Keep the native leaf register and flag contracts in Debug builds.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr::graphics {
// rend_ogl.dll 1000A810..1000A813. FileID and getClassName share this body.
std::uint32_t __fastcall ogl_profile_FileID_1000a810(void* object) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 4);
}

// rend_ogl.dll 1000A820..1000A823. SectionName and getConstructor share this body.
std::uint32_t __fastcall ogl_profile_SectionName_1000a820(void* object) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 8);
}

// rend_ogl.dll 1000B340..1000B343. GetFileName returns the field address.
const char* __fastcall ogl_program_profile_GetFileName_1000b340(void* object) {
    return reinterpret_cast<const char*>(static_cast<std::uint8_t*>(object) + 4);
}

// rend_ogl.dll 10015580..10015583. ProfileValue::Comment.
std::uint32_t __fastcall ogl_profile_Comment_10015580(void* object) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x10);
}

// rend_ogl.dll 10015590..10015593. ProfileValue::ValueOption.
std::uint32_t __fastcall ogl_profile_ValueOption_10015590(void* object) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x14);
}

// rend_ogl.dll 100155A0..100155A3. ProfileValue::DefaultOption.
std::uint32_t __fastcall ogl_profile_DefaultOption_100155a0(void* object) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x18);
}

// rend_ogl.dll 100155B0..100155B3. FoundInFile returns the raw AL byte.
std::uint8_t __fastcall ogl_profile_FoundInFile_100155b0(void* object) {
    return *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x1c);
}

// rend_ogl.dll 100155C0..100155C3. FoundOnCommandLine returns the raw AL byte.
std::uint8_t __fastcall ogl_profile_FoundOnCommandLine_100155c0(void* object) {
    return *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x1d);
}

// rend_ogl.dll 100155D0..100155D3. NextValue reads an unaligned DWORD.
std::uint32_t __fastcall ogl_profile_NextValue_100155d0(void* object) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x1e);
}

// rend_ogl.dll 10022900..10022903. ProfileValue::KeyName.
std::uint32_t __fastcall ogl_profile_KeyName_10022900(void* object) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 0x0c);
}

#pragma optimize("y", on)
// rend_ogl.dll 10015560..10015569. ProfileValue::SetFoundInFile.
std::uint8_t __fastcall ogl_profile_SetFoundInFile_10015560(
    void* object, void*, std::uint8_t volatile value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x1c) = captured;
    return captured;
}

// rend_ogl.dll 10015570..10015579. ProfileValue::SetFoundOnCommandLine.
std::uint8_t __fastcall ogl_profile_SetFoundOnCommandLine_10015570(
    void* object, void*, std::uint8_t volatile value) {
    const auto captured = value;
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x1d) = captured;
    return captured;
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
