#pragma once
#include <cstdint>
namespace nr2003::network {
// Main00664AF0/80B: ECX manager, one original output word, RET4.
void* __fastcall acquire_worker_channel_00664af0(void*,void*,void*);
// Main0066BED0/145B: ECX connection, captured object and flag word, RET8.
void __fastcall replace_worker_connection_0066bed0(void*,void*,void*,std::uint32_t);
}
