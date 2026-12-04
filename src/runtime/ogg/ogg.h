#pragma once
#include "../ogg_native.h"
#include "os_types.h"
#include <stdlib.h>

// These aliases use the canonical Ogg buffers and imported C entry points.
using oggpack_buffer = OggPackBuffer;
using ogg_packet = OggPacket;
using ogg_page = OggPage;
using ogg_stream_state = OggStreamState;
using ogg_sync_state = OggSyncState;
#define _ogg_malloc malloc
#define _ogg_calloc calloc
#define _ogg_realloc realloc
#define _ogg_free free
