#pragma once

namespace legacy_crt {

struct ErrorMessage {
    int code;
    const char* text;
};

// Server 0075CAF8, SierraPt 1007FA60, SierraUp 004C7610.
inline constexpr ErrorMessage runtime_errors[]{
    {2, "R6002\r\n- floating point not loaded\r\n"},
    {8, "R6008\r\n- not enough space for arguments\r\n"},
    {9, "R6009\r\n- not enough space for environment\r\n"},
    {10, "\r\nabnormal program termination\r\n"},
    {16, "R6016\r\n- not enough space for thread data\r\n"},
    {17, "R6017\r\n- unexpected multithread lock error\r\n"},
    {18, "R6018\r\n- unexpected heap error\r\n"},
    {19, "R6019\r\n- unable to open console device\r\n"},
    {24, "R6024\r\n- not enough space for _onexit/atexit table\r\n"},
    {25, "R6025\r\n- pure virtual function call\r\n"},
    {26, "R6026\r\n- not enough space for stdio initialization\r\n"},
    {27, "R6027\r\n- not enough space for lowio initialization\r\n"},
    {28, "R6028\r\n- unable to initialize heap\r\n"},
    {120, "DOMAIN error\r\n"},
    {121, "SING error\r\n"},
    {122, "TLOSS error\r\n"},
    {252, "\r\n"},
    {255, "runtime error "},
};

} // namespace legacy_crt
