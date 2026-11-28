#pragma once
#include <cstdint>
namespace nr2003::network {
// Method-only views; native owner sizes remain unknown.
class WorkerChannelManagerView {
public:
    // Main 00664AF0, 80 bytes; ECX receiver, one stack word, RET4.
    void* acquire_worker_channel_00664af0(void*);
};

class WorkerConnectionView {
public:
    // Main 0066BED0, 145 bytes; ECX receiver, two stack words, RET8.
    void replace_worker_connection_0066bed0(void*, std::uint32_t);
};
}
