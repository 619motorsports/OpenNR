#pragma once

#include <cstddef>
#include <cstdint>

namespace nr::graphics {
struct RendservRefCounted {
    const void* const* volatile table;
    volatile std::uint32_t references;
};

struct RendservControlEmbedded {
    volatile std::uint32_t words[6];
    volatile std::uint8_t flag;
    std::byte untouched[3];
};

struct RendservControlRate {
    const void* const* volatile table;
    volatile std::uint32_t word_04;
    volatile std::uint32_t word_08;
};

struct RendservControlService {
    RendservRefCounted root;
    const void* const* volatile secondary_table;
    volatile std::uint32_t word_0c;
    RendservControlEmbedded embedded;
    RendservRefCounted inner;
    RendservControlRate rate;
};

extern "C" {
std::int32_t __cdecl rendserv_subservices_init_10013810();
void __cdecl rendserv_subservices_drop_100139b0();
void __cdecl rendserv_subservices_scale_10013a10(std::uint32_t rate_bits);

bool __cdecl rendserv_ref_release_10005260(RendservRefCounted*);
void __fastcall rendserv_ref_retain_10005290(RendservRefCounted*);
RendservControlEmbedded* __fastcall rendserv_control_embedded_init_1000f810(RendservControlEmbedded*);

extern RendservControlService* volatile rendserv_control_service_10042adc;
extern RendservControlService* volatile rendserv_control_service_10042ae0;
extern RendservControlService* volatile rendserv_control_service_10042ae4;

extern const void* const rendserv_control_table_10034a00[2];
extern const void* const rendserv_control_table_10034a70[2];
extern const void* const rendserv_control_table_10034b54[1];
extern const void* const rendserv_control_table_10034df4[2];
extern const void* const rendserv_control_table_10034dfc[1];
extern const void* const rendserv_control_table_10034e00[2];
extern const void* const rendserv_control_table_10034e08[8];
extern const void* const rendserv_control_table_10034e28[2];
}
} // namespace nr::graphics
