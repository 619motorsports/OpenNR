function(extract_xiph release family hash)
    set(archive "${SOURCE_DIR}/${release}.tar.gz")
    if(NOT EXISTS "${archive}")
        file(DOWNLOAD "https://downloads.xiph.org/releases/${family}/${release}.tar.gz"
            "${archive}.download" EXPECTED_HASH "SHA256=${hash}" TLS_VERIFY ON TIMEOUT 60)
        file(RENAME "${archive}.download" "${archive}")
    else()
        file(SHA256 "${archive}" actual_hash)
        if(NOT actual_hash STREQUAL hash)
            message(FATAL_ERROR "Wrong SHA-256 for ${archive}.")
        endif()
    endif()
    file(ARCHIVE_EXTRACT INPUT "${archive}" DESTINATION "${SOURCE_DIR}" PATTERNS ${ARGN})
endfunction()

file(MAKE_DIRECTORY "${SOURCE_DIR}")
extract_xiph(vorbis-tools-1.0rc2 vorbis 2808e16eca780da40f35e58c19d46a677349b8c7d3a60ab0b3a6dac8434e9f5f
    "vorbis-tools-1.0rc2/oggenc/*" "vorbis-tools-1.0rc2/COPYING")
extract_xiph(libogg-1.0rc2 ogg c5f5924f25402a59a2586c3d037d3e79dae97de30531b8dd8b8b4abc20d5f036
    "libogg-1.0rc2/include/*" "libogg-1.0rc2/src/*" "libogg-1.0rc2/COPYING")

set(vorbis_stage "${SOURCE_DIR}/libvorbis-1.0rc2")
if(DEFINED VORBIS_SUBMODULE_DIR AND EXISTS "${VORBIS_SUBMODULE_DIR}/lib/os.h")
    file(REMOVE_RECURSE "${vorbis_stage}")
    file(MAKE_DIRECTORY "${vorbis_stage}")
    file(COPY "${VORBIS_SUBMODULE_DIR}/include" "${VORBIS_SUBMODULE_DIR}/lib"
        "${VORBIS_SUBMODULE_DIR}/COPYING" DESTINATION "${vorbis_stage}")
else()
    extract_xiph(libvorbis-1.0rc2 vorbis bc9ddf648ae79ef65cff6199f998e65fd8c8f9dbe92e96731cb52ec2cfcbe5ce
        "libvorbis-1.0rc2/include/*" "libvorbis-1.0rc2/lib/*" "libvorbis-1.0rc2/COPYING")
endif()

# The Win32 x87 store rounds to an integer in the current rounding mode.
set(header "${SOURCE_DIR}/libvorbis-1.0rc2/lib/os.h")
file(READ "${header}" source)
set(native_body [[	int i;
	__asm{
		fld f
		fistp i
	}
	return i;]])
string(FIND "${source}" "${native_body}" body_offset)
if(body_offset EQUAL -1)
    message(FATAL_ERROR "The libvorbis Win32 conversion body did not match.")
endif()
string(REPLACE "${native_body}" "    return (int)lrint(f);" source "${source}")
file(WRITE "${header}" "${source}")
