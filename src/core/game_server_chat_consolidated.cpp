#include "game_server_chat_target.h"
#include "crt_formatted_output.h"
#include "game_server_track_input.h"
#include "game_server_track_updates.h"
#include "task_thread.h"
#include "../network/packet_text.h"
#include "../network/session_chat.h"
#include "../physics/model_wear.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game_server_chat.h"
#include "crt_scan.h"
#include "crt_locale.h"
#include "network/session_chat.h"
#include "network/session_transfer_submit.h"
#include "network/socket_service.h"
#include <intrin.h>

// === src/core/game_server_chat_target_data.cpp ===
namespace nr2003::core {
// Main 006F71E8..006F71EB, followed by the independent stop token.
const char server_chat_intercept_token_006f71e8[4] = "!!!";

// Main 004FB0A0.
std::uint32_t __cdecl find_server_chat_target_004fb0a0(void* out_model,
                                                       void* out_text,
                                                       void* out_error,
                                                       char* text,
                                                       std::uint32_t require_context) {
    char first_name[16] = {};
    char last_name[20] = {};
    first_name[0] = static_cast<char>(server_chat_first_initial_00b6e954[0]);
    last_name[0] = static_cast<char>(server_chat_last_initial_00b6e955[0]);

    *static_cast<void**>(out_model) = nullptr;
    *static_cast<char**>(out_text) = nullptr;
    *static_cast<std::uint32_t*>(out_error) = 0x3eeu;

    char* name_start = nullptr;
    std::int32_t car_number = -1;
    char* cursor = text;

    while (*cursor == ' ' || *cursor == '\t') {
        ++cursor;
    }

    if (*cursor == '#') {
        do {
            ++cursor;
        } while (*cursor == ' ' || *cursor == '\t');

        char digits[8] = {};
        std::size_t count = 0;
        while (*cursor >= '0' && *cursor <= '9' && count < 7) {
            digits[count++] = *cursor++;
        }
        digits[count] = '\0';

        const char* const formats[4] = {
            network::client_timestamp_format_00723544,
            network::client_timestamp_format_0072353c,
            network::client_timestamp_format_00723534,
            network::client_timestamp_format_0072352c,
        };

        const char* scan = digits;
        while (*scan != '\0' && (*scan < '0' || *scan > '9')) {
            ++scan;
        }

        std::int32_t value = 0;
        std::int32_t digit_count = 0;
        while (*scan >= '0' && *scan <= '9') {
            value = value * 10 + (*scan - '0');
            ++digit_count;
            ++scan;
        }

        if (*scan == '\0' && digit_count >= 1 && digit_count <= 3) {
            if (digit_count == 1 || (value > 9 && digit_count == 2) ||
                (value > 99 && digit_count == 3)) {
                digit_count = 0;
            }
            const std::int32_t encoded = digit_count * 1000 + value;
            char formatted[8] = {};
            format_006c4f81(formatted, formats[digit_count], value);
            car_number = encoded;
        } else {
            car_number = -1;
        }
    } else {
        name_start = cursor;
        char* dst = first_name;
        while (*cursor != '\0' && *cursor != '.' && *cursor != ' ' && *cursor != '\t' &&
               dst < first_name + 15) {
            *dst++ = *cursor++;
        }
        *dst = '\0';

        if (*cursor != '.') {
            copy_n_006c4b00(last_name, first_name, sizeof(last_name));
            last_name[19] = '\0';
            first_name[0] = '\0';
        } else {
            ++cursor;
            dst = last_name;
            while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
                   dst < last_name + 19) {
                *dst++ = *cursor++;
            }
            *dst = '\0';
        }
    }

    void* matched_model = nullptr;
    void* model_cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&model_cursor)) {
        auto* const model = static_cast<std::uint8_t*>(model_cursor);
        char* match_end = cursor;
        bool matched = false;

        if (car_number != -1 &&
            car_number == *reinterpret_cast<const std::int32_t*>(model + 0x1222)) {
            matched = true;
        }

        if (!matched && last_name[0] != '\0') {
            if (network::compare_packet_text_006d8090(
                    reinterpret_cast<const std::uint8_t*>(first_name),
                    reinterpret_cast<const char*>(model + 0x1186),
                    std::strlen(first_name)) == 0 &&
                network::compare_packet_text_006d8090(
                    reinterpret_cast<const std::uint8_t*>(last_name),
                    reinterpret_cast<const char*>(model + 0x1196),
                    std::strlen(last_name)) == 0) {
                matched = true;
            }
        }

        if (!matched) {
            const auto* const alias = reinterpret_cast<const char*>(model + 0x11aa);
            if (alias[0] != '\0' && name_start != nullptr) {
                const std::size_t alias_len = std::strlen(alias);
                if (network::compare_packet_text_006d8090(
                        reinterpret_cast<const std::uint8_t*>(name_start),
                        alias,
                        alias_len) == 0) {
                    match_end = name_start + alias_len;
                    if (match_end != nullptr) {
                        matched = true;
                    }
                }
            }
        }

        if (matched) {
            if (matched_model != nullptr) {
                *static_cast<std::uint32_t*>(out_error) = 0x82bu;
                return 0u;
            }
            cursor = match_end;
            matched_model = model;
        }
    }

    if (matched_model == nullptr) {
        *static_cast<std::uint32_t*>(out_error) = 0x82eu;
        return 0u;
    }

    if (static_cast<std::uint8_t>(require_context) != 0 &&
        *reinterpret_cast<void* const*>(static_cast<std::uint8_t*>(matched_model) + 0x138f) == nullptr) {
        *static_cast<std::uint32_t*>(out_error) = 0x82eu;
        return 0u;
    }

    *static_cast<void**>(out_model) = matched_model;
    while (*cursor == ' ' || *cursor == '\t') {
        ++cursor;
    }
    *static_cast<char**>(out_text) = cursor;
    return 1u;
}

// Main 005AF770.
std::uint32_t __cdecl intercept_server_chat_005af770(std::uint32_t size, const void* payload) {
    if (size > 0x50u || session_input_text_00e7d100[0] != '\0') {
        return 0u;
    }

    std::strcpy(session_input_text_00e7d100, static_cast<const char*>(payload));
    char* remaining = session_input_text_00e7d100;
    char* token = nullptr;
    for (int i = 0; i < 2; ++i) {
        token = session_input_token_005cff54(session_input_delimiters_006f71f0, remaining, &remaining);
    }

    if (token != nullptr && std::strcmp(token, server_chat_intercept_token_006f71e8) == 0) {
        const std::size_t length = std::strlen(remaining) + 1;
        std::memmove(session_input_text_00e7d100, remaining, length);
        *reinterpret_cast<std::uint32_t*>(track_input_mode_00751fe0) = 0xffffff80u;
        return 1u;
    }

    session_input_text_00e7d100[0] = '\0';
    return 0u;
}
}

// === src/core/game_server_chat.cpp ===
namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint32_t low(std::uint32_t value,std::uint8_t byte) {return (value&0xffffff00u)|byte;}
std::uint32_t length(const char* text) {
    std::uint32_t remaining=UINT32_MAX;
    while (remaining) {--remaining;if (!*reinterpret_cast<const volatile std::uint8_t*>(text++)) break;}
    return ~remaining-1u;
}
struct DecodeScratch {char* formats[4];char number[32],format[32];};
static_assert(sizeof(DecodeScratch)==80 && offsetof(DecodeScratch,number)==16 && offsetof(DecodeScratch,format)==48);
std::uint64_t scan_prefix(DecodeScratch* scratch,volatile std::uint32_t* arguments,const char* input) {
    format_006c4f81(scratch->format, server_chat_scan_pattern_00752310);
    auto* const output = reinterpret_cast<char*>(arguments[2]);
    const auto result = static_cast<std::uint32_t>(
        scan_006c4ac9(input, scratch->format, const_cast<std::uint32_t*>(arguments + 4), scratch->number, output));
    return (static_cast<std::uint64_t>(reinterpret_cast<std::uint32_t>(output))<<32)|result;
}
std::uint32_t __cdecl decode_body(DecodeScratch* scratch,volatile std::uint32_t* arguments) {
    auto* input=static_cast<char*>(pointer(arguments[4]));
    const auto bytes=length(input);
    const auto capacity=arguments[3];
    if (static_cast<std::int32_t>(bytes)>=static_cast<std::int32_t>(capacity)) return 0;
    const auto scanned=scan_prefix(scratch,arguments,input);
    auto* output=static_cast<char*>(pointer(static_cast<std::uint32_t>(scanned>>32)));
    if (static_cast<std::uint32_t>(scanned)!=3) return 0;
    auto byte=field<std::uint8_t>(scratch->number);
    field<std::uint8_t>(output,capacity-1)=0;
    scratch->formats[0]=network::client_timestamp_format_00723544;
    scratch->formats[1]=network::client_timestamp_format_0072353c;
    scratch->formats[2]=network::client_timestamp_format_00723534;
    scratch->formats[3]=network::client_timestamp_format_0072352c;
    auto* number=scratch->number;
    while (byte && (byte<'0' || byte>'9')) {++number;byte=field<std::uint8_t>(number);}
    byte=field<std::uint8_t>(number);
    std::uint32_t digits=0,value=0;
    while (byte) {
        if (byte<'0' || byte>'9') break;
        ++number;++digits;value=value*10u+byte-'0';byte=field<std::uint8_t>(number);
    }
    if ((!byte || !field<std::uint8_t>(number)) && static_cast<std::int32_t>(digits)>=1 && static_cast<std::int32_t>(digits)<=3) {
        if (digits==1 || (static_cast<std::int32_t>(value)>9 && digits==2) || (static_cast<std::int32_t>(value)>99 && digits==3)) digits=0;
        auto* prefix=pointer(arguments[0]);
        const auto* format=scratch->formats[digits];
        field<std::uint32_t>(prefix,4)=value+digits*1000u;
        field<std::uint32_t>(prefix)=0;
        format_006c4f81(static_cast<char*>(prefix),format,value);
        auto* flags=pointer(arguments[1]);
        const auto decoded_flags=arguments[4];
        field<std::uint32_t>(flags)=decoded_flags;
    } else {
        auto* prefix=pointer(arguments[0]);
        auto* flags=pointer(arguments[1]);
        field<std::uint32_t>(prefix,4)=UINT32_MAX;
        field<std::uint32_t>(prefix)=0;
        field<std::uint32_t>(flags)=arguments[4];
    }
    return 1;
}
using network::format_network_message_00619640;
using network::submit_context_transfer_005c38b0;
struct Reply {std::uint32_t type;char text[80];};
static_assert(sizeof(Reply)==84);
std::uint64_t __cdecl prepare_reply(Reply* reply) {
    field<std::uint32_t>(reply)=1;
    const auto bytes=length(reply->text)+5u;
    const auto context=field<std::uint32_t>(server_chat_context_00e0bed4);
    return (static_cast<std::uint64_t>(context)<<32)|bytes;
}
std::uint32_t __cdecl dispatch_command(char* text) {
    auto* const registry = static_cast<ServerCommandRegistry*>(server_command_registry_005a61a0());
    return registry->dispatch_005a6490(text);
}
std::uint32_t __cdecl accept_body(std::uint32_t raw,char* text) {
    auto* current=text;
    while (field<std::uint8_t>(current)==' ') ++current;
    if (field<std::uint8_t>(current)=='(') {
        do {
            if (!field<std::uint8_t>(current)) break;
            ++current;
        } while (field<std::uint8_t>(current)!=')');
        if (field<std::uint8_t>(current)==')') ++current;
    }
    while (field<std::uint8_t>(current)==' ') ++current;
    if (field<std::uint8_t>(current)!='!') return low(raw,0);
    do {++current;} while (field<std::uint8_t>(current)=='!');
    raw=dispatch_command(current);
    if (raw==1) {
        std::uint32_t offset=0;
        for (;;) {
            const auto byte=field<std::uint8_t>(current,offset);
            field<std::uint8_t>(server_last_command_00e0bd98,offset++)=byte;
            if (!byte) break;
        }
        report_server_chat_error_005a66c0(0x3eeu);
    }
    return low(raw,1);
}
struct Key {std::uint32_t text,metadata,bytes;};
static_assert(sizeof(Key)==12);
void lower_pair(std::int32_t initial,const char* second,std::int32_t* first_result,std::int32_t* second_result) {
    *first_result = lower_char_006c6254(initial);
    *second_result = lower_char_006c6254(static_cast<std::int8_t>(*second));
}
}

// Main 005B6030..005B6189, 346 bytes.
std::uint32_t __cdecl decode_server_chat_005b6030(void* car_out, void* flags_out, char* text_out, std::int32_t cap, const char* input) {
    DecodeScratch scratch{};
    volatile std::uint32_t arguments[5] = {
        reinterpret_cast<std::uint32_t>(car_out),
        reinterpret_cast<std::uint32_t>(flags_out),
        reinterpret_cast<std::uint32_t>(text_out),
        static_cast<std::uint32_t>(cap),
        reinterpret_cast<std::uint32_t>(input),
    };
    return decode_body(&scratch, arguments);
}

// Main 005A66C0..005A6709, 74 bytes.
void __cdecl report_server_chat_error_005a66c0(std::uint32_t message_id) {
    Reply reply{};
    format_network_message_00619640(reply.text, 0x50, message_id, nullptr);
    const auto packed = prepare_reply(&reply);
    auto* const context = reinterpret_cast<std::uint8_t*>(static_cast<std::uint32_t>(packed >> 32));
    const auto bytes = static_cast<std::uint32_t>(packed & 0xffffffffu);
    submit_context_transfer_005c38b0(context, 0x41u, bytes, &reply);
}

// Main 005A6710..005A6795, 134 bytes.
std::uint32_t __cdecl accept_server_command_005a6710(char* text) {
    return accept_body(0u, text);
}

// Main 005A6490..005A6530, 161 bytes. The handler receives the live public text after lookup callbacks.
__declspec(noinline) std::uint32_t __thiscall ServerCommandRegistry::dispatch_005a6490(char*) {
    auto* argument=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* registry=this;
    if (field<std::uint8_t>(registry,0x14)) rebuild_server_commands_005a63e0(registry);
    auto* text=static_cast<char*>(pointer(*argument));
    Key key{reinterpret_cast<std::uint32_t>(text),0,0};
    const auto bytes=length(text);
    auto* node=pointer(field<std::uint32_t>(registry,12));
    key.bytes=bytes;
    void* selected=nullptr;
    while (node) {
        auto* candidate=reinterpret_cast<ServerCommandKey*>(static_cast<char*>(node)+16);
        const auto result=candidate->less_005a6540(reinterpret_cast<ServerCommandKey*>(&key));
        if (static_cast<std::uint8_t>(result)) node=pointer(field<std::uint32_t>(node,12));
        else {selected=node;node=pointer(field<std::uint32_t>(node,8));}
    }
    if (selected) {
        const auto result=reinterpret_cast<ServerCommandKey*>(&key)->less_005a6540(reinterpret_cast<ServerCommandKey*>(static_cast<char*>(selected)+16));
        if (static_cast<std::uint8_t>(result)) selected=nullptr;
    }
    auto* sentinel=static_cast<char*>(static_cast<void*>(registry))+4;
    if (!selected) selected=sentinel;
    if (selected==sentinel) return 0;
    auto* handler=pointer(field<std::uint32_t>(selected,20));
    auto* incoming=static_cast<char*>(pointer(*argument));
    auto* table=field<void*>(handler);
    using Callback=std::uint32_t (__fastcall*)(void*,void*,char*);
    return field<Callback>(table)(handler,nullptr,incoming);
}

// Main 005A6540..005A65DB, 156 bytes. Lowercase calls keep their actual two-word pending packet.
std::uint32_t __thiscall ServerCommandKey::less_005a6540(const ServerCommandKey* right) {
    auto raw=reinterpret_cast<std::uint32_t>(right);
    const auto metadata=field<std::uint32_t>(this,4);
    auto* second=static_cast<char*>(pointer(field<std::uint32_t>(const_cast<ServerCommandKey*>(right))));
    auto* first=static_cast<char*>(pointer(field<std::uint32_t>(this)));
    auto remaining=metadata?field<std::uint32_t>(this,8):field<std::uint32_t>(const_cast<ServerCommandKey*>(right),8);
    while (remaining) {
        const auto byte=field<std::uint8_t>(second);
        raw=low(raw,byte);
        if (!byte || !field<std::uint8_t>(first)) return low(raw,field<std::uint8_t>(second)?1:0);
        if ((byte==' ' || byte=='\t') && field<std::uint8_t>(first)==' ') {
            for (;;) {
                const auto next=field<std::uint8_t>(second,1);raw=low(raw,next);
                if (next!=' ' && next!='\t') break;
                ++second;
            }
        } else {
            std::int32_t initial,comparison;
            lower_pair(static_cast<std::int8_t>(byte),first,&initial,&comparison);
            raw=static_cast<std::uint32_t>(comparison);
            if (comparison<initial) return low(raw,1);
            lower_pair(field<std::int8_t>(second),first,&initial,&comparison);
            raw=static_cast<std::uint32_t>(comparison);
            if (comparison>initial) return low(raw,0);
        }
        ++second;++first;--remaining;
    }
    return low(raw,0);
}
}

// === src/core/game_server_chat_data.cpp ===
namespace nr2003::core {
char server_chat_scan_pattern_00752310[22]="%%02x(#%%[^)]) %%[^\x01]";
}
namespace nr2003::network {
char client_timestamp_format_00723544[4]="%3d";
char client_timestamp_format_0072353c[7]="  %01d";
char client_timestamp_format_00723534[6]=" %02d";
char client_timestamp_format_0072352c[5]="%03d";
}
