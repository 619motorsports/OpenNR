#include "sound_dispatch_source.h"

// Bind the counted Main IAT entries to their actual RTS implementations.
#pragma comment(linker, "/alternatename:?construct_buffered_stream_source_005cfdf8@menus@nr2003@@YIPAXPAX0I_N1@Z=?construct_stream_source_10013b90@menus@nr2003@@YIPAXPAX0IEE@Z")
#pragma comment(linker, "/alternatename:?destroy_buffered_stream_source_005cfdfe@menus@nr2003@@YIXPAX@Z=?destroy_stream_source_10013c20@menus@nr2003@@YIXPAX@Z")
