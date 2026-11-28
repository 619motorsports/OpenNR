file(MAKE_DIRECTORY "${SOURCE_DIR}")
set(archive "${SOURCE_DIR}/jpegsrc.v6a.tar.gz")
set(hash 0e963fdd29d5049f61f3dc137bdc9437473a0ad505dbcfc8925f0fcad46c5929)
if(NOT EXISTS "${archive}")
    file(DOWNLOAD "https://www.ijg.org/files/jpegsrc.v6a.tar.gz" "${archive}.download"
        EXPECTED_HASH "SHA256=${hash}" TLS_VERIFY ON TIMEOUT 60)
    file(RENAME "${archive}.download" "${archive}")
else()
    file(SHA256 "${archive}" actual_hash)
    if(NOT actual_hash STREQUAL hash)
        message(FATAL_ERROR "Wrong SHA-256 for ${archive}.")
    endif()
endif()
file(ARCHIVE_EXTRACT INPUT "${archive}" DESTINATION "${SOURCE_DIR}" PATTERNS ${SOURCE_FILES}
    "jpeg-6a/*.h" "jpeg-6a/README")
file(WRITE "${SOURCE_DIR}/jpeg-6a/jconfig.h" [=[
#define HAVE_PROTOTYPES
#define HAVE_UNSIGNED_CHAR
#define HAVE_UNSIGNED_SHORT
#define HAVE_STDDEF_H
#define HAVE_STDLIB_H
]=])
