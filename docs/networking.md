# Networking

The networking source contains 626 complete function bodies from `NR2003.exe`.

The source recovers the checksum function, packet writer, and packet reader in `NR2003.exe`.
A checksum is a number that detects changes in packet bytes.
This function uses CRC-32, a cyclic redundancy check, with polynomial `0xEDB88320`.
The source preserves the input seed and returns the raw CRC value without a final complement.
For zero bytes, the function returns zero regardless of the seed.

The function takes three arguments: a byte pointer, a 32-bit length, and a 32-bit seed.
For a nonzero length, the pointer must address that many readable bytes.
The original function has no pointer or length bounds check.
The source preserves that contract.

## Static evidence

The executable SHA-256 is `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`.
The image base is `0x00400000`.
The function file offset is `0x001F75C0`.
The original table starts at address `0x007555A0` and file offset `0x003555A0`.
A static comparison found that all 256 entries match the polynomial-generated table in the source.
No table bytes or original assets need to accompany the source.

| Instruction address | Evidence |
| --- | --- |
| `0x005F75C4` | Reads the length from the second stack argument. |
| `0x005F75CA` | Checks the length for zero. |
| `0x005F75CE` | Sets the return value to zero for an empty input. |
| `0x005F75D8` | Reads the byte pointer from the first stack argument. |
| `0x005F75DE` | Reads the seed from the third stack argument. |
| `0x005F75E3` | Reads one input byte. |
| `0x005F75E6` | Combines the input byte with the low seed byte through XOR. |
| `0x005F75E8` | Shifts the seed eight bits right. |
| `0x005F75EB` | Combines the shifted seed with the table entry through XOR. |
| `0x005F75F2` | Decreases the remaining length. |
| `0x005F75F3` | Repeats until the remaining length is zero. |
| `0x005F75F9` | Restores the final checksum to the return register. |

Ghidra reports an incorrect five-argument signature and a 64-bit return value.
The instructions establish three stack arguments and a 32-bit result.
The caller at `0x005C58E7` also passes exactly three arguments.
The source uses the instruction evidence for its signature.
The local decompiler output is `.local/main/exports/NR2003.exe/functions/005f75c0.c`.

## Packet writer and reader

The packet writer at `0x005C5890` calls this function with seed `0xFFFFFFFF`.
At `0x005C58F3`, the writer complements the checksum.
At `0x005C58F5`, the writer stores four checksum bytes after the payload in little-endian order.
At `0x005C58FC`, the writer increases the packet length by four.

The packet reader at `0x005C5A00` computes the raw CRC over the complete packet.
At `0x005C5A5F`, the reader compares the result with `0xDEBB20E3`.
At `0x005C5A69`, the reader removes four bytes from the accepted packet length.
The socket receive function at `0x005C5930` calls this reader.
Its socket receive call precedes the checksum reader call.
These callers establish the networking role of the recovered functions.

The writer takes a writable byte pointer and a pointer to the 32-bit packet length.
The byte buffer must contain space for the payload and four extra bytes.
The reader takes a readable byte pointer and a pointer to the 32-bit packet length.
The reader returns a Boolean value in the low byte of the return register.
The source preserves the original buffer contract and adds no bounds check.
Both functions use the C calling convention.
The writer and reader file offsets are `0x001C5890` and `0x001C5A00`.

If the reader accepts a packet, it decreases the length by four.
If the reader rejects a packet, it preserves the length and increases the rejection counter.
The reader can reject an empty input without access to its byte pointer.
An empty payload produces four `FF` bytes because the raw checksum function returns zero.
The reader rejects that four-byte packet.
The source preserves this original edge case.

| Instruction address | Evidence |
| --- | --- |
| `0x005C5894` | Reads the initial processor counter through the imported timer. |
| `0x005C58AF` | Extends the packet length as a signed 32-bit value. |
| `0x005C58B0` | Adds the length to the 64-bit writer byte counter. |
| `0x005C58D4` | Increases the 64-bit writer call counter. |
| `0x005C58E7` | Calls the raw CRC function with seed `0xFFFFFFFF`. |
| `0x005C58F0` | Adds four to the unsigned packet length. |
| `0x005C58FF` | Reads the final processor counter. |
| `0x005C590A` | Subtracts the initial counter with a 64-bit borrow. |
| `0x005C590E` | Adds the elapsed cycles to the 64-bit writer cycle counter. |
| `0x005C5A1F` | Extends the received length as a signed 32-bit value. |
| `0x005C5A20` | Adds the received length to the 64-bit reader byte counter. |
| `0x005C5A44` | Increases the 64-bit reader call counter. |
| `0x005C5A57` | Calls the raw CRC function over the full packet. |
| `0x005C5A64` | Selects the rejected branch after a checksum mismatch. |
| `0x005C5A6C` | Reads the final processor counter for an accepted packet. |
| `0x005C5A92` | Returns true in `AL`. |
| `0x005C5A96` | Reads the final processor counter for a rejected packet. |
| `0x005C5AC0` | Increases the 64-bit rejection counter. |
| `0x005C5ADA` | Returns false in `AL`. |

The source retains the counters in `packet_crc_stats_00f53fc0`.
The following fields preserve the original contiguous layout.

| Original address | Field |
| --- | --- |
| `0x00F53FC0` | `writer_calls` |
| `0x00F53FC8` | `writer_bytes` |
| `0x00F53FD0` | `writer_cycles` |
| `0x00F53FD8` | `reader_calls` |
| `0x00F53FE0` | `reader_bytes` |
| `0x00F53FE8` | `reader_cycles` |
| `0x00F53FF0` | `rejected_packets` |

Each counter has 64 bits and uses unsigned arithmetic that wraps on overflow.
The byte counters receive the sign extension of the 32-bit packet length.
The packet length itself retains unsigned 32-bit arithmetic.
The source does not make the original counters atomic or safe for concurrent calls.

## Processor timer

The executable import at `0x005CFCFC` jumps through the import slot at `0x006E96D4`.
This slot names `rdtsc` in `rts.dll`.
The DLL exports `rdtsc` at image address `0x10012F00`, ordinal 316, and file offset `0x00012F00`.
At `0x10012F04`, the function executes the `RDTSC` processor instruction.
At `0x10012F0F` and `0x10012F13`, it returns the low and high halves through `EAX` and `EDX`.
The source uses the MSVC `__rdtsc` intrinsic for the same instruction and 64-bit result.
The source adds no timer serialization or clock conversion.
Each wrapper subtracts the initial counter and accumulates the result modulo `2^64`.
The DLL SHA-256 is `2e75405b927c9c34f21f489d5250cef0098f0b64ba9a5d137f9eedff1127c623`.

## Scope and check

The assertion check covers zero length, the standard nine-byte vector, a split input, and a packet with its checksum trailer.
It also covers every one-byte value with three different seeds through an independent bitwise calculation.
The check uses synthetic bytes.
It covers accepted and rejected packets, the stored trailer, unchanged rejection lengths, and unaligned byte buffers.
It covers call counters, byte counters, rejection counters, counter overflow, and the empty-payload edge case.
Cycle checks compare accumulated cycles with a surrounding processor-counter interval.
The checks do not require a fixed cycle count.
The sign extension for lengths greater than `INT32_MAX` follows the assembly evidence.
The assertion check does not allocate a multi-gigabyte packet to exercise that case.
It does not run the original executable.
The source does not yet recover sessions, complete packet layouts, or the complete network protocol.

## Socket packet functions

The source recovers the complete send function at `0x005C5770`.
This function appends the checksum before it selects the socket operation.
For state 1 and phase 1, it calls `sendto` with a 16-byte destination address.
For other states and phases, it calls `send`.
For a nonzero mode, the `sendto` branch selects a socket from the original socket table.
The source retains this table as the shared symbol `sockets_00f48b60`.

The send function accepts only a result equal to the complete packet length.
A short send reports an error and returns false.
The original function does not retry a short send or `WSAEWOULDBLOCK`.
The source preserves this behavior.
The checksum writer updates the existing shared counters before the socket call.

The source also recovers the complete receive functions at `0x005C5930` and `0x005C5AE0`.
The upper function calls the original receive selector, whose initial target is `0x005C5AE0`.
The lower function first calls the socket service at `0x005C5CC0`.
The source recovers the complete socket service.
This function polls socket errors and processes packets from a separate ICMP socket.

The lower receive function uses `FIONREAD` before `recv`.
For no available bytes, it returns false without a `recv` call or a length update.
After `recv`, it stores the result in the caller length, including `0xFFFFFFFF` for `SOCKET_ERROR`.
For a positive result and no last error, it returns true.
For zero bytes, it returns false.
For an error, it preserves the original error reports and state updates.

The upper receive function rejects state 4 before it calls the selector.
After a successful socket receive, it calls the recovered checksum reader.
This call updates the shared reader counters and removes the checksum from an accepted packet length.
For a nonzero mode, state 2, and phase 0, it compares the packet with `I am a Papyrus MP Client`.
The original comparison uses 25 bytes, including the final null byte.
An equal comparison returns false, and a different comparison sets phase 1.
The original comparison function at `0x006D8090` uses case conversion and locale state.
The source recovers both branches of this comparison function.
Its locale conversion and lock helpers remain unresolved dependencies.

The source recovers the state setter at `0x005C6B70` and both phase accessors at `0x005C6B90` and `0x005C6BA0`.
The state setter resets the phase to zero.
The phase setter preserves the state.
All six functions use the C calling convention.
Each packet function returns its Boolean result in `AL`.
Compile-time assertions preserve the original 32-bit object offsets.

| Instruction address | Evidence |
| --- | --- |
| `0x005C5787` | Calls the checksum writer with the packet buffer and length pointer. |
| `0x005C5790` | Calls the state function at dispatch offset `0x0C`. |
| `0x005C57BC` | Reads a socket from `0x00F48B60` with the index at data offset `0xE8`. |
| `0x005C57DF` | Calls `sendto` with the address at data offset `0xC8`. |
| `0x005C57FB` | Calls `send` for the other branch. |
| `0x005C5805` | Compares the socket result with the complete packet length. |
| `0x005C5834` | Reads the send error flag at `0x00753195`. |
| `0x005C595F` | Calls the receive selector at `0x007530D8` with capacity `0x308`. |
| `0x005C597B` | Calls the checksum reader after the socket operation. |
| `0x005C59BE` | Calls the original text comparison with length `0x19`. |
| `0x005C59C8` | Returns false for an equal client message. |
| `0x005C5AEB` | Calls the periodic socket service before it reads the socket field. |
| `0x005C5B04` | Calls `ioctlsocket` with `FIONREAD`. |
| `0x005C5B32` | Calls `recv` with flags zero and the caller capacity. |
| `0x005C5B40` | Stores the socket result through the caller length pointer. |
| `0x005C5B62` | Compares the last error with `WSAEMSGSIZE` (`0x2738`). |
| `0x005C5BF6` | Selects the receive error state update from flag `0x00753194`. |
| `0x005C6B7B` | Stores the state at data offset zero. |
| `0x005C6B7D` | Resets the phase at data offset four. |
| `0x005C6B9B` | Stores the phase at data offset four. |
| `0x005C6BA7` | Reads the phase at data offset four. |

The five error formats at `0x0075364C` through `0x0075365C` contain `%d`.
The source uses the C runtime to format the numeric error in the original 32-byte buffer.
Both error flags have an initial value of one in the executable.
The source retains their mutable state.
The source also recovers the report function, error setter, socket service, socket table, and log flags.
The locale conversion and lock helpers remain unresolved.
These dependencies prevent a complete network executable link.
No replacement callback or simulated protocol supplies these dependencies.

The local instruction and decompiler evidence is `.local/network/socket`.
The function file offsets equal their image addresses minus `0x00400000`.
The recovered socket code receives a 32-bit compilation check and object-layout assertions.
It does not receive a live network check.
No original game executable or function ran for these checks.

## Socket service and initialization

The service at `0x005C5CC0` decreases the signed countdown at socket data offset `0xF0`.
For a negative countdown, it stores half of the task rate and polls `SO_ERROR`.
The service reports a nonzero socket error or a failed socket query.
Then it polls the separate ICMP socket at socket data offset `0x0C`.
ICMP means Internet Control Message Protocol.
For available bytes, it calls `recvfrom` with capacity `0x200` and flags zero.

The service applies the recovered checksum reader to an ICMP packet before it reads its type.
For type 3, it compares the original address and port fields with the socket data.
For types 4 and 12, it skips these comparisons.
For other types, it returns without an ICMP report.
After an accepted type, it calls the original ICMP report function and stores twice the task rate at offset `0xB4`.
The source preserves the original fixed field reads without a minimum packet length check.

The task rate getter at `0x005F7C50` reads two mutable globals.
For a nonzero value at `0x00755A18`, it returns 36.
For zero, it returns the signed value at `0x007559B4`.
Both globals have an initial value of zero in the executable.
This getter is an executable function, not a timer import from `rts.dll`.

The report function at `0x005C2FF0` uses a 128-byte local message buffer.
It calls the recovered formatter at `0x00619640` and the report wrapper at `0x005C3030`.
The formatter emits `@#`, a decimal message code, an optional space, and the detail string.
Only a detail string that starts with a decimal digit receives the space.
A null detail produces no detail text.
The original formatter ignores its capacity argument.
The source preserves this contract.

The error setter at `0x005C3170` calls the original context search.
For a context, it stores the error code at context offset `0x1289`.
For no context, it returns without a store.
The source recovers the context search and report queue wrapper.

The socket list initializer at `0x005C6D40` calls the socket creator at `0x005C6DD0` for each address.
Each address entry has 18 bytes, and the list starts its entries at offset eight.
The creator selects UDP for address family zero and IPX for address family one.
It enables broadcast for UDP, constructs the local address, binds the socket, and selects nonblocking mode.
For a failure, it closes the socket and stores `INVALID_SOCKET`.
For a list failure, the initializer closes earlier sockets in reverse order and resets the socket count.

The address constructor at `0x005C6BB0` preserves the original IPv4 and IPX field stores.
It uses `htons` for the port and `htonl` for the IPv4 address.
It preserves the other output bytes.
The list close function at `0x005C6ED0` closes each active socket and resets the count.
Its close helper at `0x005C6F20` ignores the socket close result.

The socket table starts at `0x00F48B60`.
The separate receive address starts at `0x00F48B80`, which bounds the table to eight 32-bit socket entries.
The socket count at `0x00F48B58`, socket table, and two log flags start with zero values.
The initializer stores real socket handles in this table.
The source adds no count limit to the original initializer.
The original address list contract must limit the count to the available table entries.

| Instruction address | Evidence |
| --- | --- |
| `0x005C5CD8` | Decreases the signed countdown with 32-bit wraparound. |
| `0x005C5CDF` | Returns for a nonnegative countdown. |
| `0x005C5CE5` | Calls the executable task rate getter. |
| `0x005C5CEA` | Uses an arithmetic shift to divide the task rate by two. |
| `0x005C5D1A` | Calls `getsockopt` with `SO_ERROR` and a four-byte result. |
| `0x005C5D85` | Reads the separate ICMP socket from data offset `0x0C`. |
| `0x005C5DDF` | Receives at most `0x200` bytes through `recvfrom`. |
| `0x005C5E36` | Applies the checksum reader to the ICMP packet. |
| `0x005C5E72` | Reads the packet type at byte offset `0x14`. |
| `0x005C5F17` | Calls the original ICMP report function. |
| `0x005C5F2B` | Stores twice the task rate at data offset `0xB4`. |
| `0x005C300A` | Calls the formatter with capacity `0x80`. |
| `0x005C3183` | Searches for the context before the error store. |
| `0x005C3197` | Stores the error code at context offset `0x1289`. |
| `0x00619653` | Compares the first detail byte with decimal digit zero. |
| `0x00619659` | Compares the first detail byte with decimal digit nine. |
| `0x00619676` | Formats the message with `@#%d%s%s`. |
| `0x005F7C50` | Reads the task rate override at `0x00755A18`. |
| `0x005F7C5E` | Reads the signed task rate at `0x007559B4`. |
| `0x005C6D59` | Creates a socket for the current address entry. |
| `0x005C6D6B` | Advances the address pointer by `0x12` bytes. |
| `0x005C6D9C` | Closes earlier sockets after a creation failure. |
| `0x005C6E1E` | Enables `SO_BROADCAST` on the UDP socket. |
| `0x005C6E43` | Binds the socket to the constructed local address. |
| `0x005C6E5F` | Selects nonblocking mode with `FIONBIO`. |
| `0x005C6BCA` | Converts the IPv4 port to network byte order. |
| `0x005C6BD7` | Converts the IPv4 address to network byte order. |
| `0x005C6C0D` | Converts the IPX port to network byte order. |
| `0x005C6F0E` | Resets the socket count after the list close. |

The local instruction evidence is `.local/network/service`.
The assertion check covers numeric message details, text details, null details, negative codes, and both task rate branches.
It also covers the primary context, final alternative context, empty context pool, and unmatched context search.
It restores the task rate globals and context storage after its checks.
These checks use only new source and synthetic values.
They do not open a socket or call the original executable.
The socket service and creator receive compilation checks and object layout assertions only.

## Socket report contexts

The source recovers the iterator at `0x005C2D60` and context search at `0x005C3060`.
Each context has `0x128D` bytes and an active flag at byte offset zero.
The primary context starts at `0x00F0D698`.
The alternative pool starts at `0x00F0E925` and contains 43 records.
The final alternative record starts at `0x00F3F447`.
Each context stores its socket object pointer at byte offset nine.
The source uses byte copies for this unaligned pointer field.

The search first checks the primary context.
Then it compares the socket object pointer in each active alternative context.
For no matching context, the original function resets the iterator and returns the first active alternative context.
For no active alternative context, it returns a null pointer.
The source preserves this fallback, including its effect on error stores and reports.

The report wrapper at `0x005C3130` calls the original `messageQueue::write` method in `rts.dll`.
The queue object starts at context offset `0x86`.
The wrapper passes zero and the message pointer as its two arguments.
It ignores the Boolean result.
The source uses the original method through its native DLL import.
It does not construct a replacement queue.
The context initialization chain remains incomplete.

| Instruction address | Evidence |
| --- | --- |
| `0x005C2D6A` | Selects the first alternative record for a null iterator. |
| `0x005C2D72` | Advances the record pointer by `0x128D`. |
| `0x005C2D78` | Compares the next pointer with the final record address. |
| `0x005C2D84` | Reads the active flag at record offset zero. |
| `0x005C306E` | Compares the primary socket object pointer with the requested object. |
| `0x005C309B` | Compares an alternative socket object pointer at offset nine. |
| `0x005C30AE` | Resets the iterator after an unmatched search. |
| `0x005C30B4` | Restarts the iterator and retains its first active record. |
| `0x005C313B` | Adds `0x86` to the context pointer for the queue object. |
| `0x005C3141` | Calls the native `messageQueue::write` import. |

## ICMP reports and socket port

The source recovers the ICMP report at `0x005C5F70` and its six text helper functions.
The report respects the original socket mode and communication log flag.
It converts the sender address to host byte order and reports the packet type and code.
For type 3, it also reports the original protocol, length, source address, destination address, and ports.
The source preserves the original field offsets and fixed 256-byte message buffer.
The original function has no packet length argument or field bounds check.

The type helper at `0x005CF740` selects labels for the original 15 ICMP types.
For an unknown type or code, the helpers format the low byte as a decimal number.
The destination-unreachable helper at `0x005CFA90` selects 16 original code labels.
The redirect helper at `0x005CFB60` selects four original code labels.
The time helper at `0x005CFBC0` and parameter helper at `0x005CFC00` each select two original labels.
The protocol helper at `0x005CFC40` selects `ICMP`, `IGMP`, `TCP`, or `UDP`.

The source preserves the original mutable text buffers.
The seven buffers at `0x00F5C94C` through `0x00F5C97C` each have eight bytes.
The 11 numeric code buffers start at `0x00FAE580` and also have eight bytes each.
Calls for the same numeric buffer replace the earlier text in that buffer.
Calls for different ICMP types retain separate numeric code buffers.
The source does not make these buffers safe for concurrent calls.

The source recovers the socket port initializer at `0x005C7CC0` and getter at `0x005C7FF0`.
For a ready port, the initializer returns success without a service lookup.
For a disabled port, it returns failure.
For other states, it calls the native `getservbyname` with `papy_mpy_ip` and `udp`.
For no service entry, it selects port `0x7FFE`.
For a service entry, it converts the service port to host byte order.
Then it sets the ready flag.

The port getter returns the port only when the network started flag and port ready flag are both nonzero.
Otherwise it returns zero.
The network started flag at `0x00F542CC`, ready flag at `0x00F542DC`, and port at `0x00F542DE` start with zero values.
The disabled flag at `0x00F542E2` also starts with zero.
The network startup chain still needs recovery before the getter can supply a complete game initialization path.

| Instruction address | Evidence |
| --- | --- |
| `0x005C5FA5` | Converts the sender address at packet offset `0x0C` with `ntohl`. |
| `0x005C5FC2` | Calls the ICMP type and code helper. |
| `0x005C5FF4` | Formats the first report with the original text at `0x0075373C`. |
| `0x005C600A` | Selects the second report only for packet type 3. |
| `0x005C6033` | Converts the destination port at packet offset `0x32`. |
| `0x005C6060` | Converts the source port at packet offset `0x30`. |
| `0x005C6095` | Subtracts `0x14` from the length at packet offset `0x1E`. |
| `0x005C60AD` | Formats the second report with the original text at `0x0075375C`. |
| `0x005CF744` | Masks the type argument to its low byte. |
| `0x005CF761` | Masks a numeric code to its low byte. |
| `0x005CFA99` | Selects destination-unreachable code labels zero through 15. |
| `0x005CFB69` | Selects redirect code labels zero through three. |
| `0x005CFBC4` | Masks the time code to its low byte before the label selection. |
| `0x005CFC04` | Masks the parameter code to its low byte before the label selection. |
| `0x005CFC44` | Masks the protocol value to its low byte before the label selection. |
| `0x005C7CE2` | Calls the native service lookup. |
| `0x005C7CF0` | Stores the default port `0x7FFE` after a failed lookup. |
| `0x005C7D04` | Converts a service port with `ntohs`. |
| `0x005C8002` | Returns the ready port in `AX` after both flag checks. |

The local instruction evidence is `.local/network/icmp`.
The assertion check covers the label categories, unknown values, low byte arguments, and shared buffer replacement.
It also covers the port getter and initializer branches that do not call the service lookup.
The check restores the text buffers and port state after its checks.
It does not call the ICMP report, service lookup, or a live socket operation.

## Packet text comparison

The source recovers the complete case-insensitive comparison at `0x006D8090`.
For zero length, it returns zero without access to either byte pointer.
For the default locale, it converts only ASCII uppercase letters to lowercase.
It compares bytes as unsigned values and returns exactly -1, zero, or 1.
It stops at the requested length, unequal bytes, or a null byte.
If either byte is null, it compares the original bytes before case conversion.

For a nonzero locale at `0x00F9F3A8`, the function uses the original locale conversion helper at `0x006C62C3`.
It converts the right byte before the left byte.
It preserves the original locale reader and writer counters at `0x00FAEC90` and `0x00FAEC8C`.
It increases the reader counter with an atomic operation.
For a positive writer counter, it decreases the reader counter and obtains locale lock 19.
After the comparison, it releases this lock or decreases the reader counter.
The source uses native Windows atomic operations for the original locked increment and decrement instructions.

The locale conversion helper and lock functions at `0x006D0236` and `0x006D0297` remain unresolved.
The source does not replace this branch with the current C runtime string comparison.
The new comparison body receives a 32-bit compilation check.
It has no runtime check because its true locale dependencies still prevent a complete link.

| Instruction address | Evidence |
| --- | --- |
| `0x006D809B` | Returns zero for a zero length. |
| `0x006D80AD` | Reads the locale selector at `0x00F9F3A8`. |
| `0x006D80BE` | Detects a null left byte before case conversion. |
| `0x006D80D2` | Adds `0x20` to an ASCII uppercase left byte. |
| `0x006D80DC` | Adds `0x20` to an ASCII uppercase right byte. |
| `0x006D8101` | Atomically increases the locale reader count. |
| `0x006D8108` | Compares the signed locale writer count with zero. |
| `0x006D8120` | Obtains locale lock 19 after a positive writer count. |
| `0x006D8145` | Converts the right byte through the original locale helper. |
| `0x006D814F` | Converts the left byte through the original locale helper. |
| `0x006D8173` | Atomically decreases the reader count for the unlocked branch. |
| `0x006D8180` | Releases locale lock 19 for the locked branch. |

The local instruction evidence is `.local/network/text`.
The locale selector and both counters start with zero values.

## Network and context startup

This batch adds 12 original function bodies and increases the network source count to 46.
The source files are `socket_startup.cpp`, `socket_startup_primitives.cpp`, and `socket_startup.h`.
The instruction evidence is `.local/network/startup`.

| Address | Recovered behavior |
| --- | --- |
| `0x005C4A80` | Normalizes the configuration, loads RAS, starts WinSock, obtains addresses and a port, and resets shared counters. |
| `0x005C4B40` | Bounds four packet configurations and applies the original port override. |
| `0x005C4C20` | Loads `rasapi32` and obtains its two original function addresses. |
| `0x005C4C80` | Clears the RAS function pointers and frees the loaded module. |
| `0x005C4CB0` | Calls `WSACleanup` under the original flag conditions and releases RAS. |
| `0x005C2560` | Bounds the channel limit, clears all 44 contexts, and registers the original communication table. |
| `0x005C25D0` | Clears the communication registration and all 44 contexts. |
| `0x005C3480` | Stores a context state at offset one and clears the counter at offset five. |
| `0x005C2DB0` | Returns the next alternative context with a nonzero state field. |
| `0x005C2E00` | Compares a context pointer with the primary context through unsigned address arithmetic. |
| `0x005C2E10` | Returns the signed context index from its offset and record size. |
| `0x005F7CD0` | Reads the actual shared task interrupt count at `0x007559C4`. |

RAS means Remote Access Service.
The RAS loader obtains `RasEnumConnectionsA` and `RasGetProjectionInfoA` through native Windows functions.
It preserves the original success result even if the module or either function is absent.
The module release preserves the original null-module branch without further pointer changes.

The packet configuration starts at `0x0075316C` and contains four eight-byte entries.
Each entry contains a signed count and an unsigned byte limit.
The count has a minimum of one and no upper bound in this function.
The byte limit has a minimum of `0x14` and a maximum of `0x304`.
A byte limit of `0xFFFFFFFF` therefore becomes `0x304`, not the minimum.
The source follows the unsigned instruction branches for this field.

The initial entries are `{2, 0x304}`, `{2, 0x104}`, `{3, 0x74}`, and `{3, 0x74}`.
The original channel limit starts at four and has bounds of one and 48.
The port override at `0x00F542E8` starts at zero.
For a nonzero override, the configuration function sets the port ready flag and stores the low 16 bits.
For zero, it clears the ready flag and preserves the previous port value.

The network startup requests WinSock version `0x0002`.
It reads the low version byte and the original disable flag at `0x00753196`.
This flag starts at one and disables the WinSock 2 path after a successful startup.
For a failed address or port step, the function calls `WSACleanup` before it releases RAS.
For successful steps, it clears all seven shared checksum counters and sets the network started flag.
The interrupt getter reads the same task signal that the recovered core scheduler uses.
The source does not create a separate interrupt counter.

The contexts now occupy one contiguous array of 44 records, each with `0x128D` bytes.
The existing primary and alternative pool names refer to the same array.
The first alternative record starts exactly `0x128D` bytes after the primary record.
This layout preserves the original pointer arithmetic for context indices and both iterators.
The startup and shutdown functions clear only the state, counter, active flag, and socket object pointer.
They preserve the remaining record bytes.

The original communication table at `0x00753024` contains five function pointers.
Its targets are `0x005C3220`, `0x005CD4B0`, `0x005CD620`, `0x005CD590`, and `0x005CD520`.
The source now recovers these callbacks and the actual five-pointer table.
It also recovers the complete address enumeration function at `0x005C7390`.
Their direct protocol and adapter dependencies still need source.
Per-context ring buffer and message queue initialization still need source.

| Instruction address | Evidence |
| --- | --- |
| `0x005C4AAF` | Calls `WSAStartup` with version `0x0002`. |
| `0x005C4AD7` | Calls the original address enumeration function. |
| `0x005C4AF0` | Calls the shared task interrupt getter. |
| `0x005C4B0D` | Clears 14 words at the checksum counter block. |
| `0x005C4B66` | Uses an unsigned branch for the first byte-limit minimum. |
| `0x005C4B72` | Uses an unsigned branch for the first byte-limit maximum. |
| `0x005C4C18` | Stores the low word of the port override. |
| `0x005C258E` | Clears state and counter fields through the recovered setter. |
| `0x005C259D` | Advances the context pointer by `0x128D`. |
| `0x005C25A6` | Compares the pointer with the end of the 44-record block. |
| `0x005C25BA` | Registers the original five-pointer communication table. |
| `0x005C2DD4` | Reads the unaligned context state at offset one. |
| `0x005C2E00` | Compares the input pointer with the primary context address. |
| `0x005C2E19` | Subtracts the primary context address with 32-bit arithmetic. |
| `0x005C2E23` | Applies the original signed division sequence for the context index. |

The task interrupt getter evidence also appears in `.local/main/exports/NR2003.exe/functions/005f7cd0.c`.
Its original body has six bytes and reads `0x007559C4`.
The assertion check covers signed count limits, unsigned byte limits, port truncation, and flag changes.
It also covers contiguous context storage, index arithmetic, unaligned state stores, and the final alternative context.
The check restores the configuration and context state afterward.
It does not start WinSock, load RAS, register callbacks, or call a live network operation.
The startup functions receive compilation checks and static evidence only.

## Context validation for damage restore

The physics restore chain adds the genuine network function at `0x005C2CF0`.
The network source count is now 47 original bodies.
The source uses the same relocated 44-record context storage as the startup functions.
It accepts record starts from the primary context through alternative context 43.
It rejects pointers outside this unsigned address range and pointers with a nonzero remainder after division by `0x128D`.

At `0x005C2CF4` and `0x005C2CFB`, the original instructions check both range limits.
At `0x005C2D0E`, they divide the pointer offset by the record size.
At `0x005C2D10`, they reject a nonzero remainder.
The decompiler evidence is `.local/main/exports/NR2003.exe/functions/005c2cf0.c`.
Read-only LLVM disassembly confirms these instruction addresses.
The physics input check covers the primary record, final record, and an interior pointer.
It does not call a network operation.

## Communication callbacks and address enumeration

This batch adds 17 original bodies and increases the network source count from 47 to 64.
The source now defines the actual communication table at `0x00753024`.
The table retains all five original targets in their original order.
It uses the same core task communication type and registration function as the existing scheduler.

| Table offset | Target | Behavior |
| --- | --- | --- |
| `0x00` | `0x005C3220` | Returns the original wrapped count difference for the primary context. |
| `0x04` | `0x005CD4B0` | Calls the first primary socket action, then the state handler. |
| `0x08` | `0x005CD620` | Polls the second action and processes each alternative context with a nonzero state. |
| `0x0C` | `0x005CD590` | Polls the first action and processes each alternative context with a nonzero state. |
| `0x10` | `0x005CD520` | Calls the second primary socket action, then the state handler. |

Both socket actions use the C calling convention and receive the actual socket object pointer.
The first action occupies dispatch offset `0x48`, and the second action occupies offset `0x4C`.
Each callback reads the context state after the socket action.
The state handlers retain the original targets for states one through four.
The poll functions and state handlers remain real unresolved dependencies.
The source does not supply replacement protocol actions.

The query callback returns zero for inactive context registration or a primary state other than two.
The primary getter at `0x005C2D50` reads only the low byte of the state at context offset one.
The complete state getter at `0x005C2D40` reads all four bytes.
A state value of 256 therefore produces no primary context.
The source preserves this distinction.

The query uses context fields at offsets `0x19`, `0x1D`, and `0x22` and the actual shared task counters.
The background count getter at `0x005F7CB0` reads `0x007559BC` from the existing core task data.
It does not define a second counter.
The four helpers at `0x005CEB90`, `0x005CEBB0`, `0x005CEBC0`, and `0x005CEBE0` preserve the 10-bit and 16-bit arithmetic.
The difference helpers return signed results after the original wraparound.
The 16-bit count helper returns a complete 32-bit value masked with `0xFFFF`.
Its instructions correct the incomplete return type in the decompiler output.

The source recovers the complete address enumeration function at `0x005C7390` through `0x005C7714`.
It first calls the original IPv4 and IPX discovery functions under their original disable flags.
Then it obtains RAS connection and projection data through the actual native function pointers.
It retains the original 16-entry connection buffer and its `0x19C`-byte entry size.
The IPv4 projection buffer contains `0x28` bytes, and the IPX projection buffer contains `0x20` bytes.
The source clears every buffer byte, including structure padding, before each native call.

The shared IPv4 array at `0x00F48490` contains six `0x119`-byte records.
The shared IPX array at `0x00F48B98` contains two `0x12B`-byte records.
The records retain the original addresses, RAS flags, address text, and connection names.
An existing address receives an updated RAS flag and connection name.
For a new address, the function uses the original parser and checks the original array capacity.
The final counts set the original ready flags and determine the result.
The IPv4 and IPX discovery functions at `0x005C7720` and `0x005C7B90` remain unresolved.

The four parser bodies at `0x005C8050`, `0x005C8160`, `0x005C81B0`, and `0x005C8220` also have source.
The IPv4 parser preserves empty earlier octets, decimal wraparound, and 16-bit port wraparound.
It requires digits in the final octet but does not reject text after a parsed port.
For a disabled network, it clears the address and preserves the caller port.
The hexadecimal parser preserves partial output after an error and accepts a colon after the requested byte count.
The IPX parser clears ten bytes before it reads the four-byte network and six-byte node.
These contracts come from the original instructions and do not define a new address format.

| Instruction address | Evidence |
| --- | --- |
| `0x005C3236` | Reads the complete primary context state before the query. |
| `0x005C324D` | Masks the current interrupt count through the 16-bit helper. |
| `0x005C3271` | Reads the actual shared background count. |
| `0x005C3281` | Returns the signed 10-bit count difference. |
| `0x005CD4C3` | Calls the first socket action at dispatch offset `0x48`. |
| `0x005CD533` | Calls the second socket action at dispatch offset `0x4C`. |
| `0x005CD5A3` | Selects the first alternative context with a nonzero state. |
| `0x005CD64A` | Calls the second action for an alternative context. |
| `0x005CEB9A` | Reads sign bit nine before the 10-bit result extension. |
| `0x005CEBCA` | Reads sign bit 15 before the 16-bit result extension. |
| `0x005CEBE4` | Masks the complete return value with `0xFFFF`. |
| `0x005C7403` | Clears the `0x19C0`-byte RAS connection buffer. |
| `0x005C7420` | Calls the original RAS connection function pointer. |
| `0x005C7470` | Calls the projection function with the IPv4 selector `0x8021`. |
| `0x005C7519` | Applies the six-entry IPv4 capacity check. |
| `0x005C75AD` | Calls the projection function with the IPX selector `0x802B`. |
| `0x005C7637` | Applies the two-entry IPX capacity check. |

The selected instruction evidence is `.local/network/communication`.
The seven helpers and four parsers also have complete decompiler output in `.local/main/exports/NR2003.exe/functions`.
Read-only LLVM disassembly confirms the count helper signatures and bit operations.
The assertion check covers count boundaries, all 1024 signed 10-bit results, query guards, and shared task state.
It also covers address parser errors, partial hexadecimal output, empty octets, and the original wraparound cases.
The checks use real recovered functions and temporary synthetic values in the actual shared state.
They restore all changed globals afterward.
They do not execute socket actions, state handlers, RAS functions, or adapter discovery.
All new source bodies receive a Win32 compilation check.
The integrated pure checks still need their final run.

## Context protocol handlers

This batch adds 17 complete bodies. The networking total is 81 bodies.
The source uses the existing 44 context records and the original socket dispatch table.
It does not create socket objects for runtime use or replace the protocol state.

| Address | Recovered body |
| --- | --- |
| `0x005CD6B0` | First action for state one. |
| `0x005CD910` | Second action for state one. |
| `0x005CDAC0` | First action for state two. |
| `0x005CDBE0` | Second action for state two. |
| `0x005CE210` | First action for state three. |
| `0x005CE3B0` | Second action for state three. |
| `0x005CE400` | Action for state four. |
| `0x005C2D20` | Read the socket mode through the context association. |
| `0x005F7CC0` | Read the original shared server count. |
| `0x005C34A0` | Store the context phase. |
| `0x005C3160` | Store the context error. |
| `0x005C3670` | Store the packet count bits. |
| `0x005C4090` | Original three-byte false result for the send fault predicate. |
| `0x005C40A0` | Original three-byte false result for the receive fault predicate. |
| `0x005C30F0` | Format and append a context report. |
| `0x005CE4D0` | Reset the original rate counters. |
| `0x005CE510` | Compare socket intervals and check the original rate counters. |

The selected evidence is `.local/network/protocol`. Each selected body has instruction and decompiler output.
Read-only LLVM disassembly confirms the server count getter at `0x005F7CC0`.
The getter reads the existing counter at `0x007559C0`.
The socket actions use the original `__cdecl` calls and table offsets from `0x08` through `0x44`.
The source retains cached socket pointers and reloads the association where the instructions reload it.

State one preserves the version string copy, count adjustment, timeout errors, and send countdown.
State two preserves packet construction, ring buffer changes, rate checks, and protected-value calls.
State three preserves the close packet, receive drain, close phase, and timeout reports.
State four preserves forced closure and the final context state change.
The signed countdown branch at `0x005CE560` uses `JG` after a wrapping decrement.
Both false predicates contain only `XOR AL,AL` and `RET`. They are original bodies, not substitute checks.

The receive handler retains the original protected record at context offset `0x5A` and lock at offset `0x66`.
The protected helper declarations retain their actual stack arguments and the original object register.
The handler preserves timestamp calls, key relocation, and the DWORD integrity comparison at `0x005CDD0B`.
Its x87 fragments preserve extended-precision multiplication, unordered comparison rejection, and the rate accumulator update.
The float constants retain the original bits at `0x006EA454` and `0x006EA67C`.
The globals at `0x00F72118` and `0x00F7212C` occupy virtual-only zero data in the original image.
The source defines those original DWORDs once. It does not initialize replacement protected objects.

The pure assertion check covers the mode getter, phase store, error store, packet count masks, and signed decrement boundaries.
It checks all 256 low-byte values for packet counts from one through 256.
It also checks both original false predicates and restores the shared server count after its getter check.
The check does not call any socket action, state handler, protected helper, or native DLL function.
All eight new source files pass the MSVC Win32 compilation check.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

Packet decoding, packet construction, packet processing, and protected-value helpers remain unresolved real dependencies.
The native ring buffer calls use the canonical imports in `src/runtime/rts.h`.
No original executable, original DLL, or live network operation ran for this batch.

The bounded text comparison now shares the canonical core locale identifier, reader counter, and writer counter.
Its lowercase and lock calls also use the recovered core declarations.
This change removes duplicate state at the same original addresses without adding a recovered-body count.


## Packet construction and processing

This batch adds 12 complete bodies. The networking total is 93 bodies.
The packet builder, decoder, and processor now use the original buffer and context fields.

| Address | Recovered body |
| --- | --- |
| `0x005CDED0` | Construct the context packet. |
| `0x005CE720` | Decode the packet header and update the count state. |
| `0x005CEA70` | Process packet records through the original ring buffers. |
| `0x005C31A0` | Read and limit the socket send capacity. |
| `0x005C31E0` | Read and limit the socket receive size. |
| `0x005C34B0` | Convert the packet byte count to record slots. |
| `0x005C3650` | Read the packet record type. |
| `0x005C3EC0` | Reserve record slots for the original transfer state. |
| `0x005C3F00` | Count the pending transfer slots. |
| `0x005C40B0` | Read the original pending-copy byte. |
| `0x005C3410` | Dispatch the original address record action. |
| `0x005F7D00` | Set the shared background count and increment its original signal. |

The selected evidence is `.local/network/packet-chain`.
Each selected function has instruction and decompiler output.
Read-only LLVM disassembly confirms the background setter and its tail call at `0x005F7D11`.
The setter changes the existing count at `0x007559BC` and signal at `0x00755A00`.
The source reuses the recovered core signal function. It does not define duplicate task data.

The builder preserves partial record consumption, ring tail changes, and the original transfer header fields.
It retains the encoded transfer length and the forward DWORD and byte copies.
The send capacity and receive size retain the unsigned `0x404` limit.
The processor retains unsigned pointer comparisons, grouped-record checks, address actions, and transfer dispatch.
The address helper retains the second stack argument that the decompiler omitted from its indirect tail call.

The decoder preserves version string parsing, product version checks, close packets, and count acceptance rules.
After a version error, it preserves the original continuation through the remaining header checks.
The decoder retains the separate server and interrupt count paths and the original background correction delay.
Its x87 fragments preserve the query accumulator update and the recovered `__ftol` calls.
The correction constants retain the original bits at `0x006EFE50` and `0x006EA494`.
The source calls the canonical native product and ring buffer imports.

The pure assertion check covers slot boundaries and all 65,536 packet header values.
It also checks the pending-copy byte and the actual background setter's signal increment.
The check restores both shared task fields afterward.
It does not construct replacement ring buffers, socket dispatch tables, or protocol callbacks.
The packet builder, decoder, and processor remain unexecuted.
All seven new source files pass their MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

The transfer timeout helper at `0x005C3F60` remains a real unresolved dependency.
The transfer receiver at `0x005C3B30` also remains unresolved.
No original executable, original DLL, or live network operation ran for this batch.

## Transfer receive and timeout chain

This batch adds nine complete bodies. The networking total is 102 bodies.
It resolves the transfer timeout and receive dependencies from the packet functions.

| Address | Recovered body |
| --- | --- |
| `0x005C32D0` | Read the original context latency. |
| `0x005C3F60` | Check the original transfer timeout. |
| `0x005C3B30` | Dispatch the received transfer records. |
| `0x005C3BB0` | Receive transfer bytes into the original copy state. |
| `0x005C3DE0` | Process the original transfer acknowledgment. |
| `0x005C3E60` | Copy buffered bytes to the original destination. |
| `0x005C3FF0` | Rewind the transfer position and increment its retry count. |
| `0x005C4010` | Store the acknowledged position and its timestamp. |
| `0x005C4040` | Advance the original received-byte count and count timestamp. |

The selected evidence is `.local/network/transfers`.
Each recovered body has instruction and decompiler output.
The source uses the existing context records, transfer records, native ring buffer function, and shared task counters.
It does not create replacement buffers or protocol handlers.

The latency getter preserves its first float store and its second extended-precision quotient on the x87 stack.
The timeout function preserves its float latency store before the rate calculation and the original integer conversion.
Its correction uses the original constants at `0x006E97D8` and `0x006F794C`.
The timeout threshold and elapsed count retain 32-bit wraparound and the signed comparison.
The function retains the cached socket pointer and the original send and receive interval calls.

The transfer receiver preserves its acknowledgment record before the optional data record.
The data receiver retains the original states zero through three and the original invalid-state return.
The buffered path retains the `0xC00` capacity and its signed remaining-space check.
The direct path retains the original destination pointer and the low 16 bits of the byte count.
The source retains cancellation, changed tags, pending-copy flags, and forward DWORD and byte copies.
The acknowledgment path retains unsigned position limits, completion flags, and the original rewind behavior.

The pure check uses the actual primary context record and genuine recovered functions.
It covers fragment initialization, buffered copy, direct completion, cancellation, capacity clipping, and the invalid-state guard.
It also covers rewind wraparound, acknowledgment timestamps, count wraparound, and the latency getter.
The check restores the complete context record and all changed task counters and rate values.
It does not call socket dispatch, the native ring buffer function, or the timeout action.
All five new source files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

These nine bodies introduce no new unresolved dependencies.
The original socket dispatch targets and native buffer implementation still need runtime equivalence checks.
No original executable, original DLL, or live network operation ran for this batch.

## IPX adapter discovery

This batch adds four complete bodies. The networking total is 106 bodies.
IPX means Internetwork Packet Exchange, the original socket address family six.

| Address | Recovered body |
| --- | --- |
| `0x005C7B90` | Discover the original IPX adapter address. |
| `0x005C8320` | Format the IPX network and node fields. |
| `0x005C8370` | Format bytes as hexadecimal text. |
| `0x005C83D0` | Format one hexadecimal digit. |

The complete instruction evidence is `.local/network/adapters`.
Read-only LLVM disassembly supplies all four instruction listings.
The full decompiler bodies remain in `.local/main/exports/NR2003.exe/functions`.

The discovery function retains its ready flag and both disable flags.
It calls the native socket function with family six, type two, and protocol 1000.
It initializes only the first 14 address bytes and passes that same size to `bind` and `getsockname`.
After a successful address query, it updates the existing first IPX record and clears its RAS field.
It uses the recovered bounded copy for the original 257-byte name field and the original `<lan>` text.
The function closes each created socket on success and failure.
After failure, it clears the original adapter count. It does not invent an adapter or a fallback address.

The formatters retain uppercase hexadecimal digits, separate network and node fields, and the original terminating zero bytes.
The digit function leaves the output unchanged for invalid values, including 16.
The byte formatter retains the original count decrement and both digit result checks.
The IPX formatter clears both output prefixes before it processes the original four-byte network and six-byte node.

The pure assertion check covers all 16 digits and all 256 byte values.
It covers invalid digit values, an empty byte sequence, output terminators, and unchanged surrounding bytes.
It also checks the IPX fields through the existing recovered parser.
The check does not call adapter discovery or any native socket function.
All three new source files pass their MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

The IPX discovery chain introduces no new unresolved dependencies.
The next section records the IPv4 registry and hostname discovery recovery.
No original executable, original DLL, or live network operation ran for this batch.

## IPv4 adapter and hostname discovery

This batch adds three complete bodies. The networking total is 109 bodies.

| Address | Recovered body |
| --- | --- |
| `0x005C7720` | Original IPv4 adapter discovery through registry or hostname data. |
| `0x005C7AE0` | Start the original hostname worker and wait for its result. |
| `0x005C7B30` | Resolve the original hostname and publish up to six addresses. |

The selected instruction and decompiler evidence is `.local/network/ipv4-discovery`.
The discovery function uses the existing IPv4 records, ready flag, and disable flags.
It preserves the two registry paths and their original access masks.
It preserves the first ignored key enumeration and the 32-key limit.
It clears the original 128-byte buffers before each later enumeration and value query.
The function retains the exact `IPAddress` query and both full-byte address filters, including their terminating zero bytes.
It uses the existing recovered parser and bounded copy for accepted registry values.
It closes every opened registry subkey and the opened parent key.

The registry key limit is not a six-record capacity limit.
The original loop advances accepted-record writes without a capacity check.
The source retains this unchecked path against the existing record storage.
More than six accepted registry addresses can exceed that storage.
The source does not add a cap or invent larger backing storage.
The registry path did not run.

The hostname path uses the original CRT thread entry and its original callback address.
The worker calls native `gethostname`, `gethostbyname`, and `ntohl` functions.
It reads at most six address pointers and stops before a seventh pointer read.
The worker publishes its count once at `0x005C7B7E`, after the address stores.
Failure before the address-list loop leaves the count unchanged.
The caller clears the count before thread creation and ignores the native wait result.
The wait duration retains the original 32-bit multiplication by 1000.
The worker can continue after the wait timeout. Its original shared result remains alive.

The shared result at `0x00F48E9C` contains a count followed by six address DWORDs.
The hostname buffer at `0x00F54030` contains 64 bytes.
The original hostname mode and both buffers start at zero in virtual-only image data.
The forced-modem byte at `0x0075318C` starts at one, and the timeout at `0x00753190` starts at eight.
The source retains these original values and the original `<lan>` and `core.ini says mdm` labels.
The hostname address text uses the existing original formatter declaration at `0x006C4F81`.

The pure assertion check covers only the original data layout and startup values.
It does not run registry calls, hostname resolution, thread creation, native version imports, or adapter discovery.
All four new source files pass their MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.

The next section records the recovery of the CRT thread function at `0x006C737B`.
The original decimal formatter at `0x006C4F81` also remains unresolved.
The source does not substitute host CRT threads, formatters, or socket callbacks.
No original executable, original DLL, or live network operation ran for this batch.

## Original CRT thread lifecycle

This batch adds eleven complete bodies. The networking total is 120 bodies.
These CRT bodies use the `nr2003::core` namespace in networking-owned files.

| Address | Recovered body |
| --- | --- |
| `0x006C737B` | Allocate the original record and start a suspended native thread. |
| `0x006C73F2` | Install thread data, call the original callback, and preserve the exception path. |
| `0x006C7485` | Call the exit hook, close the handle, free thread data, and exit. |
| `0x006CFA74` | Initialize CRT locks and the TLS index for the initial thread. |
| `0x006CFAE6` | Set the default action table and random seed in the thread record. |
| `0x006CFAF9` | Get or allocate the record without changing the caller's last-error value. |
| `0x006CFB60` | Free the original owned fields and clear the TLS slot. |
| `0x006D0513` | Store the native error and map it to the original CRT error number. |
| `0x006D0586` | Return the address of the thread's CRT error number. |
| `0x006D058F` | Return the address of the thread's native error number. |
| `0x006C4E79` | Return immediately through the original default thread hook. |

The instruction and decompiler evidence is `.local/network/crt-thread`.
The data evidence is `thread-data-evidence.json` in that directory.
LLVM instruction output also covers the exception filter and handler outside the selected entry body.

The original allocation size is `0x74`, or 116 bytes.
The source records each known field at its original offset and leaves unknown fields unnamed beyond their offsets.
The initializer writes only the action pointer at `0x50` and the random seed at `0x14`.
It does not clear the record or allocate a substitute TLS pool.
The two original hook pointers both start at the genuine one-byte `RET` body at `0x006C4E79`.

The thread start function uses native `CreateThread` with flag four and a `WINAPI` entry.
It stores the original handle before `ResumeThread` and returns the saved handle without another record read.
The worker can free the record before the creator returns.
On a resume failure, the original path frees the record without closing the created handle.
The source preserves that handle leak instead of adding cleanup.

The entry installs TLS and calls the start hook before the protected callback region.
The original scope record at `0x006FFAC0` contains `-1`, filter `0x006C7466`, and handler `0x006C747A`.
The filter passes the exception code and native exception pointers to the original helper at `0x006D0598`.
The handler passes the saved exception code to the existing immediate-exit body.
The source uses native structured exception handling, not C++ exceptions or a replacement worker.

The TLS startup path preserves the original allocation failures without rollback.
The record getter preserves `GetLastError` across TLS calls and allocation.
The free function retains the six owned-pointer frees in their original order.
It frees a non-default action table, frees the record, and clears the TLS slot.
It does not release the TLS index.

The original error table contains 45 pairs at `0x0075D870`.
The source preserves both entries for native error six and the original first-match order.
The default action table contains ten 12-byte records at `0x0075D9D8`.
The TLS index at `0x0075D74C` starts at `0xFFFFFFFF`.

The isolated assertion check covers startup data, record offsets, and the initializer's two writes.
It does not call TLS, create a thread, run a worker, or replace an original callback.
All seven new source files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.
The core heap batch supplies the original zero-allocation body at `0x006D2A92`.
The next section records the recovery of the exception helper at `0x006D0598`.
No original executable, original DLL, or live network operation ran for this batch.

## Original CRT exception filter

This batch adds two complete bodies. The networking total is 122 bodies.

| Address | Recovered body |
| --- | --- |
| `0x006D0598` | Apply the original exception action and restore the thread's exception state. |
| `0x006D06D6` | Find the exception code in the original action table. |

The selected instruction and decompiler evidence is `.local/network/crt-exception`.
The data evidence is `action-data-evidence.json` in that directory.
The filter contains 318 bytes, and the lookup contains 58 bytes.
Both bodies use the existing original TLS record and action table.
The source does not add a signal model or a replacement handler.

The action lookup preserves its first record read before the count-limit comparison.
A zero count still rejects a matching first record after that read.
The lookup uses unsigned address comparisons and 32-bit address arithmetic.
It returns the original table entry, not a copied record.

The filter calls native `UnhandledExceptionFilter` for a missing entry or action zero.
Action five clears the entry and returns one.
Action one returns minus one without a callback or thread-state stores.
For a real handler address, the filter stores the native exception pointers at record offset `0x54`.
It calls that existing handler address with the original `__cdecl` argument count.
It does not construct a handler, replace the action table, or run a callback during checks.

Signal eight clears the seven floating-point actions from table index three.
The original range globals at `0x0075DA50` and `0x0075DA54` start at three and seven.
The table count at `0x0075DA5C` starts at ten.
The range loop retains signed comparisons and wrapping 32-bit addition.
The filter stores the floating-point subcode at record offset `0x58` before the two-argument handler call.
It restores the previous subcode after the handler and then restores the previous exception pointers.

| Exception code | Original subcode |
| --- | --- |
| `0xC000008E` | `0x83` |
| `0xC0000090` | `0x81` |
| `0xC0000091` | `0x84` |
| `0xC0000093` | `0x85` |
| `0xC000008D` | `0x82` |
| `0xC000008F` | `0x86` |
| `0xC0000092` | `0x8A` |

Other signal handlers receive one argument after the filter clears that entry's action.
If a handler does not return, the original state-restoration stores do not occur.
The source preserves that behavior without extra exception cleanup.

The isolated assertion check covers all ten real table entries, missing codes, the zero-count boundary, and the original range globals.
It uses the real lookup body and restores the table count after the boundary check.
It does not run the filter, TLS, a native exception path, or a handler.
All three new source files and the three touched implementation files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.
No original executable, original DLL, or live network operation ran for this batch.

## Original session-context acquisition and close requests

This batch adds seven complete bodies. The networking total is 129 bodies.

| Address | Recovered body |
| --- | --- |
| `0x005C2940` | Acquire the first free alternative context and initialize its native message queue. |
| `0x005C28C0` | Release a primary context without changing its protocol state. |
| `0x005C29D0` | Release an alternative context without changing its protocol state. |
| `0x005C2CE0` | Set the close-request byte at context offset `0x24`. |
| `0x005C2910` | Report the first primary close request before setting its flag. |
| `0x005C2A20` | Set an alternative close flag and conditionally report the request. |
| `0x005C40C0` | Initialize the native transfer queue and reset the original transfer fields. |

The instruction and decompiler evidence is `.local/network/session-contexts`.
The backing-storage evidence is `storage-evidence.json` in that directory.
The source reuses the existing 44 context records at `0x00F0D698` with stride `0x128D`.
It does not create a replacement session or socket object.

The acquisition scan starts at record one and includes record 43 at `0x00F3F447`.
It selects the first record whose active byte is zero.
It calls the original protected initializer at `0x005C2610` before setting the active byte.
Then it clears the socket pointer, sets protocol state zero, and publishes the selected context.
It initializes the existing native message queue at context offset `0x86` after that publication.
On exhaustion, it stores a null context and returns zero.

The message backing begins at `0x00F406D8`, with a 512-byte stride for the original context index.
Its 44-record extent ends at `0x00F45ED8`, the existing context-startup flag.
The transfer backing begins at `0x00F45EF0`, with stride `0xD8` for the original context index.
Its 44-record extent ends at `0x00F48410`.
Both regions occupy virtual-only image data and start at zero.
The source retains these backing regions instead of allocating substitute buffers.

The native message initializer matches the original export `?init@messageQueue@@QAEXHPAE@Z`.
It uses `__thiscall` with an integer capacity and an existing byte-buffer address.
The transfer reset calls native `ringbufInit` with six cells, cell width `0x24`, and the indexed backing address.
It preserves the five reset stores at `0x1CA`, with stride `0x104`.
It also resets the original receive destination, receive state, and six single-byte transfer flags.
The source does not initialize unrelated context bytes.

Both release bodies clear only the active byte and the socket pointer at offset nine.
They do not reset protocol state, free a socket, or run a virtual method.
The primary close wrapper reports `0x403` only before the first close flag.
The alternative wrapper sets the flag first and reports each request when the original logging flag is nonzero.
The existing communication callbacks consume the same close byte during their state transitions.

The pure assertion check preserves and restores actual context record 43.
It covers every changed and unchanged byte in both release bodies and the repeated close-flag setter.
It also covers both backing extents and their startup zero bytes.
It does not call acquisition, reporting, native queue initialization, socket methods, or a worker.
All six new implementation and check files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.

The next section records the full protected initializer at `0x005C2610`.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Full protected context initializer and primary acquisition

This batch adds five complete bodies. The networking total is 134 bodies.

| Address | Recovered body |
| --- | --- |
| `0x005C2610` | Initialize the original context fields and preserve the protected-cell relocation paths. |
| `0x005C2860` | Acquire the original primary context and initialize its existing native message queue. |
| `0x004F68C0` | Fill the original key bytes from native timestamp reads. |
| `0x005F5890` | Enter the existing native critical section. |
| `0x005F58A0` | Leave the existing native critical section. |

The existing full decompiler evidence is `.local/main/exports/NR2003.exe/functions`.
LLVM instruction inspection covers `0x005C2610` through `0x005C28B9`, `0x004F68C0` through `0x004F68FD`, and both lock wrappers.
The recorded layout and instruction bounds are `.local/network/context-protected-evidence.json`.
The context initializer contains 580 bytes, and primary acquisition contains 90 bytes.
The key refill contains 62 bytes. Each lock wrapper contains 12 bytes.

The initializer retains the original `ECX` context receiver and uses the existing native lock at offset `0x66`.
It clears only the original header fields before the lock call.
It does not clear counters at `0x3A` and `0x3E`, the protected pointers, the critical section, or the message queue.
It compares the masked cell at `0x5E` against the plain cell at `0x5A`.
On mismatch, it retains the timestamp loop that publishes a nonzero fault value.
It preserves the raw-cell update condition and all three relocation conditions.

The initializer reads each relocated cell before the original provider releases it.
It stores the replacement pointer before restoring the saved cell value.
The raw, plain, and masked cells remain at offsets `0x62`, `0x5A`, and `0x5E`.
The source does not supply local replacement cells or change the original allocation failure behavior.
After the unlock, it retains the original DWORD, WORD, and byte clear sequence through offset `0x128C`.

The original pool object at `0x00F6EAFC` contains three DWORDs.
They hold the cell width, bucket count, and bucket pointer.
Each bucket contains an atomic lock word, a free-cell count, and a free-cell pointer, with stride 12.
The backing region begins at `0x00F70918` and spans `0x1800` bytes to the existing mask at `0x00F72118`.
The ready byte is the original byte at `0x00F7212A`.
These three globals occupy virtual-only image data and start at zero.

The pool initializer receives the actual object in `ECX` and three callee-cleaned stack arguments.
The allocator receives the actual object in `ECX` with no stack arguments.
The free provider receives that object and one callee-cleaned stack argument.
The source retains real declarations for these original providers instead of a host heap or a substitute pool.
The timestamp refill preserves its signed DWORD-loop threshold, remaining byte loop, and eight-byte stack cleanup.
The lock wrappers call native `EnterCriticalSection` and `LeaveCriticalSection` without extra synchronization or validation.

The primary acquisition body rejects an active primary record and stores a null output on that path.
On success, it calls the full initializer, sets the active byte, sets protocol state zero, and publishes the original record.
Then it initializes the existing native message queue with the original first 512-byte backing record.
It does not create a second primary context or change the communication callback table.

The isolated assertion check covers only the actual pool layout, backing extent, ready byte, and startup zero values.
All six new implementation and check files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.
The next section records all four protected-cell providers at their original addresses.
The original static producer at `0x005C2060` still supplies the initial protected cells and native critical sections.
The initializer, primary acquisition, timestamp refill, and native lock calls did not run.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Original protected-pool providers

This batch adds four complete bodies. The networking total is 138 bodies.

| Address | Bytes | Recovered body |
| --- | --- | --- |
| `0x004F6A80` | 168 | Initialize the original bucket records and cell lists in the supplied backing region. |
| `0x004F6900` | 156 | Acquire a cell through the original atomic bucket scan. |
| `0x004F69A0` | 224 | Return a cell through the original bucket selection and retry loop. |
| `0x004F67D0` | 226 | Initialize the canonical backing region once and publish the timestamp mask. |

The full decompiler evidence is `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers each complete body.
The static comparison script is `.local/network/protected-pool-static.ps1`.
The recorded layout and results are `.local/network/protected-pool-evidence.json`.
Comparison matches all 774 instruction bytes and all 21 relocated targets.
The three allocation providers have no relocations. The startup body uses only the existing globals and timestamp callee.

The initializer retains its `ECX` pool receiver and twelve-byte stack cleanup.
It sets the cell width to four and clears the bucket count and pointer before the remaining-byte comparison.
It subtracts twelve bytes per requested bucket without extra range checks.
For a nonpositive remainder, it leaves the backing bytes unchanged and returns an empty pool.
Otherwise, it sets each bucket lock to minus one, clears its count and head, and assigns cells in round-robin order.
It preserves the signed division and the unused byte tail after the last complete cell.

The canonical `0x1800`-byte region contains five 12-byte bucket records and 1521 four-byte cells.
The first cell starts at `0x00F70954`.
The initial free counts are 305 for bucket zero and 304 for each other bucket.
Each list uses the cell's own first DWORD as its next pointer.
The source does not supply substitute cells, allocate a second pool, or use a host heap.

Allocation preserves each original `LOCK INC` and `LOCK DEC` instruction.
It uses the zero flag from the increment to identify an acquired bucket.
It does not replace that flag with a later memory read or an atomic-library return value.
It scans each bucket once and returns null when no acquired bucket has a cell.
On success, it removes the first cell, decreases the free count, releases the bucket, and returns the actual cell pointer.

The return body scans acquired buckets for the smallest signed free count, with the original initial score of `0x600`.
It retains the strict comparison and first selected index.
If the selected bucket is busy, its retry loop uses the original signed-division remainder to advance the index.
It links the cell through the selected head, increases the free count, and releases the bucket.
It preserves the unchecked cell pointer and bucket-count assumptions without new validation or a fallback handler.

The startup body initializes the existing pool at `0x00F6EAFC` and backing at `0x00F70918` only when the ready byte is zero.
It preserves all original field stores, the 60-byte header boundary, and the five-bucket cell distribution.
It sets the original ready byte before the timestamp call.
It calls the existing original thunk binding at `0x005CFCFC` and stores the low timestamp DWORD in the canonical mask.
The startup body did not run during checks.

The independent fixture borrows and restores the actual pool object and its complete backing region.
It calls the real initializer, allocator, and return bodies without replacement callbacks or pool objects.
It covers the 59-byte and 60-byte empty cases, unused tail bytes, exact initial heads and counts, and a busy bucket.
It exhausts all 1521 cells, checks unique aligned addresses, returns every cell, and exhausts the restored lists again.
It preserves the ready byte and restores the previous backing bytes and pool fields.
The contended return retry and native timestamp path remain static-only checks.
All five new implementation and check files pass MSVC Win32 compilation checks.
The shared Win32 build and both focused assertion checks pass with the actual-pool fixture.
Import inspection finds only Windows and development DLLs in those check executables.
The next section records the full context producer at `0x005C2060` and its original teardown.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Static protected-context production and teardown

This batch adds six complete bodies. The networking total is 144 bodies.

| Address | Bytes | Recovered body |
| --- | --- | --- |
| `0x005C2060` | 314 | Supply original protected cells and native locks for all 44 contexts. |
| `0x005C21B0` | 683 | Return the original cells and delete the native locks in reverse context order. |
| `0x005C21A0` | 12 | Register the actual teardown through the original CRT exit function. |
| `0x00425E80` | 88 | Apply the original DWORD and byte XOR loops. |
| `0x005F5870` | 12 | Call native `InitializeCriticalSection` on the supplied address. |
| `0x005F5880` | 12 | Call native `DeleteCriticalSection` on the supplied address. |

The full decompiler evidence is `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers every complete body.
The static comparison script is `.local/network/protected-producer-static.ps1`.
The recorded bounds, offsets, and results are `.local/network/protected-producer-evidence.json`.
Comparison matches all 1121 instruction bytes and all 50 relocated targets.
This comparison also covers both original native import slots and the actual exit callback address.

The producer starts at the protected group at `0x00F0D6F2` and advances through 44 records with stride `0x128D`.
It uses the existing context storage, pool object, backing bytes, ready byte, and mask.
It initializes the actual pool only when the ready byte is zero.
It preserves the original timestamp refill of the mask before the first cell assignment.
The raw-cell allocation remains the original inline atomic scan, including the zero flag from `LOCK INC`.
The following plain and masked cell allocations call the existing actual provider at `0x004F6900`.

The producer stores the raw pointer at `0x62`, plain pointer at `0x5A`, and masked pointer at `0x5E`.
It writes a timestamp to the raw cell, copies that value to the plain cell, and XORs the plain cell with the original mask.
It initializes the native critical section at context offset `0x66`.
The original caller pushes an extra `0x20` argument, and the native wrapper ignores that argument.
The source does not interpret it as a spin count or replace the native API.
The producer clears the two DWORDs at `0x86` and `0x8A` without clearing other context fields.

The teardown preserves its original end pointer at `0x00F4072E` and traverses the same 44 contexts in reverse order.
The relocated end expression uses the existing context storage, not an additional record or backing region.
For each context, it returns the raw cell first, then the plain cell, then the masked cell.
Each return retains the original inline bucket scan, atomic acquire and release, signed retry division, and free-count update.
It calls the actual lock-deletion wrapper after the three cell returns.
It does not clear the original pointer fields or add allocation-failure guards.

The exit-registration body passes the actual teardown address to the existing CRT method at `0x006C4F40`.
It does not substitute host `atexit` or a replacement cleanup callback.
The native lock wrappers retain the original import slots at `0x006E92EC` and `0x006E92F0`.
They preserve their original stack calls and returns without new synchronization logic.

The XOR body retains its unused register arguments and sixteen-byte stack cleanup.
It uses the original signed DWORD-loop threshold and then processes the remaining bytes in forward order.
It does not replace those loops with a new buffer operation or overlap policy.
The independent fixture covers lengths zero through 17, unaligned byte buffers, untouched guards, and either input as the output buffer.
It also covers the original zero-length call with null addresses.
This fixture calls only the real XOR body and supplies no context, cell, lock, or callback substitutes.

All six new implementation and check files pass MSVC Win32 compilation checks.
The shared Win32 build and both focused assertion checks pass with the isolated XOR fixture.
Import inspection finds only Windows and development DLLs in those check executables.
The producer, teardown, exit registration, timestamp paths, and native lock-lifecycle calls did not run.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Session startup and native queue callers

This batch adds eleven complete bodies. The networking total is 155 bodies.

| Address | Bytes | Recovered body |
| --- | --- | --- |
| `0x005C2A50` | 653 | Associate the actual socket, set timeouts, update protected cells, and initialize the original queues. |
| `0x005C28D0` | 49 | Start a primary session, reset task-rate adjustment, and report the start. |
| `0x005C29E0` | 56 | Start an alternative session and conditionally report the start. |
| `0x005C2E30` | 8 | Return the original socket pointer at context offset nine. |
| `0x005C2E40` | 85 | Compute the original available send slots from protocol state, queued cells, and reserved slots. |
| `0x005C2EC0` | 165 | Enqueue the original packet records through the native queue. |
| `0x005C2EA0` | 18 | Return the native receive-queue count through the original tail-call path. |
| `0x005C2F70` | 29 | Read receive cells through the original native argument order. |
| `0x005C2F90` | 25 | Store the native receive-head pointer in the supplied output address. |
| `0x005C2FB0` | 29 | Clear the used receive cells through the native tail-advance call. |
| `0x005C2FD0` | 31 | Read the existing native message queue with its original stack overwrite. |

The existing decompiler evidence is `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all eleven complete bodies.
The static comparison script is `.local/network/session-queue-static.ps1`.
The recorded bounds, backing extents, and results are `.local/network/session-queue-evidence.json`.
Comparison matches all 1148 instruction bytes and all 74 relocated targets.
These callers use the actual native queue imports. They do not supply a queue implementation or a replacement worker.

The shared startup body stores the supplied socket pointer before its three task-rate reads.
It preserves the original x87 integer loads, float multiplications, and calls to `0x006C5018`.
The first timeout argument sets fields `0x0D` and `0x15`. The second sets field `0x11`.
The body retains the original state bytes, counter stores, and protected critical-section calls.
It preserves the fault loop and all three timestamp-dependent cell relocations through the existing actual pool providers.
It does not initialize substitute cells or change allocation-failure behavior.

After the unlock, startup clears the context error word and initializes both original packet queues.
The send queue starts at context offset `0xA2`, with 65 cells of 16 bytes.
The receive queue starts at `0x11F9`, with 193 cells of 16 bytes.
Startup calls the existing transfer reset and then sets protocol state one.
The primary wrapper resets the actual task-rate adjustment and reports `0x401` after startup.
The alternative wrapper reports that code only when the original connection logging byte is nonzero.

The send backing at `0x00F023C8` contains 44 records with stride `0x410` and ends at `0x00F0D688`.
The receive backing at `0x00EE10B8` contains 44 records with stride `0xC10` and ends at `0x00F02378`.
The original context index selects both backing records.
Both regions occupy virtual-only image data and start at zero.
The source retains these extents without larger buffers, a substitute context, or a queue model.

Send availability requires protocol state two and a nonpositive send countdown.
It subtracts the queued and reserved slot counts through the original signed comparisons and wrapping arithmetic.
The enqueue body preserves type `0x20`, its extra-cell count, and the strict available-slot comparison.
It skips type one and retains the original second type read for other records.
It advances the input index by the original number of 16-byte records even when no write occurs.
The native write results remain ignored as in the original body.

Receive count preserves the stack argument rewrite before the tail jump.
The read wrapper preserves destination, count, and queue arguments in the original native order.
The head wrapper stores the returned pointer without copying a cell.
The clear wrapper uses the current receive count as the native tail-advance amount.
None of these callers adds a queue-capacity guard or changes native queue semantics.

The report reader uses the actual message queue at context offset `0x86`.
The native export is `?read@messageQueue@@QAE_NPAKPADH@Z`, with an unsigned-long output pointer, character buffer, and signed integer capacity.
Its tag output points to the original capacity argument's stack slot.
The body preserves this overwrite instead of introducing a separate output value.
The native read result returns through the original call and return path.

The isolated fixture checks only the real backing startup bytes and the socket-pointer getter across all 44 existing contexts.
It checks unchanged context bytes without constructing a socket or a replacement queue.
All eight new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build and both focused checks pass.
The isolated session-queue data fixture runs without original game DLL imports.
The native import bindings receive a link-only check. No original DLL runs for that check.
Session startup, native queue operations, reporting, workers, and socket calls did not run.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Native socket lifecycle callers

This batch adds five complete bodies. The networking total is 160.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C5410` | 55 | Return the original progress predicate through the actual socket state callback and phase getter. |
| `0x005C55C0` | 178 | Begin socket state, clear the original counters, and open the existing socket list when necessary. |
| `0x005C5680` | 112 | Close the native handle and preserve the original success and failure states. |
| `0x005C56F0` | 89 | Force the original close path and discard the native close result. |
| `0x005C6EC0` | 14 | Return whether the actual socket count is a positive signed integer. |

Direct LLVM instruction inspection covers all five complete spans.
The existing decompiler files are in `.local/main/exports/NR2003.exe/functions`.
The force-close body also has direct instruction evidence despite its missing initial decompiler export.
The script `.local/network/socket-lifecycle-static.ps1` matches all 448 instruction bytes and all 21 relocated targets.
The original dispatch table at `0x00753118` identifies progress, begin, close, and force-close at offsets `0x08`, `0x30`, `0x34`, and `0x38`.
These offsets contain the corresponding four recovered addresses in the original image.
The source does not supply a substitute dispatch table or construct a socket object.

The progress body skips the state callback when the original mode byte at `0xF5` is zero.
Otherwise, it calls the actual state entry and returns false only for state one with phase zero.
It preserves the native object argument and the original caller stack cleanup.

Begin first sets state one through the existing state helper and clears the ICMP cooldown at `0xB4`.
The zero-mode path clears `0xEC`, sets phase one, and reports `0x408` without a new logging guard.
The nonzero-mode path retains an existing positive socket count or opens the original address list at data offset `0x10`.
Open failure sets error `0x40C`, sets state four, reports that error, and returns through the original path.
The successful nonzero-mode path clears `0xEC` and reports `0x408` only when the original connection logging byte is nonzero.

Normal close sets state zero when the native handle already equals `INVALID_SOCKET`.
That path retains the existing handle-index field and runs no native close call.
For a valid handle, native failure selects state four and native success selects state zero.
The body then clears the handle and socket index to `INVALID_SOCKET` even after native failure.
It reports `0x40A` for zero mode or a nonzero connection logging byte.
The source adds no retry or replacement error result.

Forced close ignores the native result, clears the handle and index, and retains the original report guard.
It then sets state zero, including the already-invalid handle path.
The report occurs before that final state store, as in the original instructions.
The normal and forced paths preserve their different data-pointer reloads and call order.

The original close import thunk at `0x006C3776` jumps to import slot `0x006E9404`.
The original image imports that slot from `wsock32.dll`, ordinal three.
Static inspection of the current 32-bit Windows DLL identifies that ordinal as `closesocket`, forwarded to `ws2_32.closesocket`.
The native binding retains the WinSock `__stdcall` argument cleanup and four-byte socket handle.
No original game DLL supplies a substitute close routine.

The socket-count definition moves from `socket_service.cpp` to `socket_lifecycle_data.cpp` without new state or initialization changes.
The isolated fixture saves and restores that actual count.
It covers zero, positive and negative counts, and both signed integer extremes.
It checks unchanged count values after every predicate call.
It constructs no socket, dispatch table, callback, or replacement context.
All six new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 build and both focused checks pass with the actual-count fixture.
Import inspection finds no original game DLLs in those check executables.
The native close binding matches the original six-byte import-jump shape and receives no runtime socket call.
The lifecycle callbacks, reporting, socket opening, and native socket closing remain unexecuted.
No original executable, original game DLL, worker, or live network operation ran.

## Protected receive-value dependencies

This batch adds two complete bodies. The networking total is 162.
Both bodies close existing calls in the state-two receive handler at `0x005CDBE0`.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x0051C3F0` | 476 | Store the original protected float, retain its integrity check, and perform sampled cell moves. |
| `0x0051C5D0` | 634 | Allocate a replacement cell, return the previous cell to the actual pool, and preserve its value. |

Direct LLVM instruction inspection covers both complete spans.
The original decompiler files are in `.local/main/exports/NR2003.exe/functions`.
The script `.local/network/protected-values-static.ps1` matches all 1110 instruction bytes and all 82 relocated targets.
The source reuses the canonical pool, backing, mask, fault word, ready byte, locks, and counter binding.
It adds no protected-object model, allocator, callback, or socket implementation.

The protected record contains encoded, masked, and key pointers at offsets zero, four, and eight.
Its native critical section starts at offset `0x0C`.
The actual context contains that record at `0x5A`, with its critical section at `0x66`.
The store body first checks that the masked value XOR the global mask equals the encoded value.
A mismatch writes the counter's low word to the existing fault word and repeats only while that word remains zero.
The mismatch path raises no exception and starts no callback, worker, or socket operation.

The body stores the input float's original bits XOR the key, then stores the encoded bits XOR the global mask.
It retains the original sampled key refresh and three independent counter conditions for cell moves.
The source preserves the distinct lazy initialization paths, including the masked-cell path's direct counter assignment to the mask.
It unlocks before loading the original input float into x87 `ST0`.
The return path adds no floating-point adapter or host math replacement.

Relocation retains the original inlined pool initialization and five buckets over the existing `0x1800`-byte backing.
It removes a free cell under the original `LOCK INC` and `LOCK DEC` operations.
It selects a return bucket through the original signed free-count comparison, threshold `0x600`, and retry loop.
It returns the old cell to that bucket before copying its saved value to the replacement cell.
The caller receives the new pointer through `EAX` and retains responsibility for updating its actual record field.
The body preserves exhaustion behavior rather than adding a null-allocation guard.

The original game counter thunk at `0x005CFCFC` is `FF 25 D4 96 6E 00`.
Its import slot resolves to the original `rts.dll` export `rdtsc`, ordinal 316, at `0x10012F00`.
Static instruction inspection covers that export's complete 27-byte body through `0x10012F1A`.
It contains one `0F 31` counter instruction and returns the counter through `EDX:EAX` with a plain `RET`.
It contains no fence, `CPUID`, `RDTSCP`, or context-switch operation.

The existing refill, context initializer, and receive callers now use the canonical `__rdtsc` binding instead of importing the original DLL.
The refill's original calls at `0x004F68DC` and `0x004F68EE` already target the same game counter thunk.
The initializer's six calls at `0x005C269C`, `0x005C26AA`, `0x005C26B8`, `0x005C26E3`, `0x005C2759`, and `0x005C27CE` target that thunk.
The receive handler's five calls at `0x005CDD0F`, `0x005CDD1D`, `0x005CDD62`, `0x005CDD80`, and `0x005CDD9C` also target that thunk.
These caller changes add no recovered body or replacement clock.

The mask and fault definitions now occupy a separate data-only file, with the same zero initial values.
This split keeps their genuine storage from pulling unrelated protocol imports into the fixture.

The fixture runs inside the existing genuine heap and thread-data scope.
It uses the actual producer at `0x005C2060` to initialize all 44 canonical contexts and their native critical sections.
It checks the three original cell pointers, initial encoded zero, unlocked records, and the actual free-cell count.
It stores finite values and signed zero, relocates all three primary record cells, and exercises an owned checksum mismatch and repair.
The actual destructor at `0x005C21B0` deletes the native locks and returns the cells.
The fixture then exhausts and refills the real pool to check all 1521 distinct cell addresses.
It restores all context bytes, pool metadata, backing bytes, mask, fault, ready byte, thread data, last error, and native x87 state.
The fixture supplies no fake protected object, virtual table, callback, worker, or socket.

Both new implementations, the check file, and the updated refill caller pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the actual PE SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual producer, store, relocation, checksum repair, destructor, and pool exhaustion checks pass.

Counter-dependent branch selection uses the real processor counter. The fixture does not force those sampled branches.
Full protocol receive and native socket paths remain unexecuted.
No original executable, original game DLL, worker, or live network operation ran.

## Original socket pool acquisition and release

This batch adds four complete bodies. The networking total is 166.
The protected-value callee chain already has complete source, so this batch closes the next genuine session dependency.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C6CA0` | 69 | Find the first unoccupied socket record and connect its matching original object. |
| `0x005C6CF0` | 47 | Find an occupied record with nonzero mode and state one. |
| `0x005C6D20` | 28 | Find any occupied socket record. |
| `0x005C53B0` | 47 | Release a record and close the shared socket list only after the last record. |

The original socket factory at `0x005C51F0` calls acquisition.
The original communication tick at `0x005C6340` calls the state-one predicate at `0x005C6360`.
The original type-two release dispatcher at `0x005C3600` jumps to release at `0x005C3620`.
These caller bodies remain genuine unresolved dependencies, not substitute handlers.
The script `.local/network/socket-pool-static.ps1` matches all 191 instruction bytes and all 12 relocated targets.
Direct LLVM instruction inspection also covers the caller targets and complete return paths.

The data array starts at `0x00F48EB8` and contains 42 records with stride `0x42F`.
Its exact extent is `0xAFB6` bytes, through the exclusive end at `0x00F53E6E`.
The matching object array starts at `0x00F540C8` and contains 42 twelve-byte objects.
Its exact extent is `0x1F8` bytes, through the exclusive end at `0x00F542C0`.
Both arrays occupy the original `.data` section's virtual-only zero area, which starts at `0x00761000`.
The source defines only those arrays, with no copied address gap or additional pool state.

The existing shared native-handle array and two log flags move unchanged from `socket_service.cpp` to `socket_service_data.cpp`.
This data-only split keeps the close-list dependency from pulling unrelated reporting imports into the fixture.
It adds no body, handle, callback, or initialization change.

Acquisition scans the occupancy byte at record offset `0xF4`.
The original endpoint comparisons use `0x00F53F62` and `0x00F53F63` for occupancy and mode scans.
Those addresses terminate the scans without reading a forty-third record.
Acquisition writes only the matching object's data pointer at offset eight and returns its address.
It does not claim the record, install a dispatch table, initialize a native socket, or alter the remaining object fields.
The predicates retain the original low-byte Boolean return and treat every nonzero occupancy or mode byte as true.

Release clears the occupancy byte before the any-active predicate call.
If another record remains occupied, release returns without querying the shared socket count.
If no record remains occupied and the shared count is nonzero, release passes the original list at record offset `0x10` to native closing.
The source preserves those calls and their original order, with no replacement socket operation.

The actual-data fixture saves and restores both canonical arrays and the shared socket count.
It checks initial zero storage, all 42 matching addresses, repeated acquisition without a claim, and exhaustion.
It covers occupancy, mode, and state conditions at every actual record, including nonzero high-bit flags.
The release checks retain either a zero socket count or another occupied actual record, so native closing cannot run.
The fixture supplies no fake record, dispatch table, callback, or native handle.

All new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the linked SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual socket-pool fixture passes all acquisition, predicate, release-guard, and state-restoration checks.
The factory, full communication tick, native close branch, workers, and live sockets remain unexecuted.
No original executable or original game DLL ran.

## Original socket factory and adapter availability

This batch adds three complete bodies. The networking total is 169.
It connects the original factory to the actual 42-slot pool without a replacement object or callback.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C51F0` | 442 | Check adapter availability, claim an actual pool record, install its original dispatch table, and initialize its packet header. |
| `0x005C7D30` | 36 | Require started networking, ready IPv4 discovery, and a positive signed IPv4 count. |
| `0x005C7E70` | 36 | Require started networking, ready IPX discovery, and a positive signed IPX count. |

Direct LLVM instruction inspection covers all three complete return paths.
The original factory and availability decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
The script `.local/network/socket-factory-static.ps1` matches all 514 instruction bytes and all 16 relocated code targets.
It also checks the exact 80-byte dispatch table at `0x00753118` and all 20 original pointer targets.
The table contains the original functions below, with no synthetic callback or placeholder entry.

| Table offset | Original target | Source status |
| --- | --- | --- |
| `0x00` | `0x005C53F0` | Genuine forward dependency |
| `0x04` | `0x005C5400` | Genuine forward dependency |
| `0x08` | `0x005C5410` | Existing complete body |
| `0x0C` | `0x005C5450` | Genuine forward dependency |
| `0x10` | `0x005C5460` | Genuine forward dependency |
| `0x14` | `0x005C5480` | Genuine forward dependency |
| `0x18` | `0x005C54A0` | Genuine forward dependency |
| `0x1C` | `0x005C54C0` | Genuine forward dependency |
| `0x20` | `0x005C54E0` | Genuine forward dependency |
| `0x24` | `0x005C5510` | Genuine forward dependency |
| `0x28` | `0x005C55A0` | Genuine forward dependency |
| `0x2C` | `0x005C55B0` | Genuine forward dependency |
| `0x30` | `0x005C55C0` | Existing complete body |
| `0x34` | `0x005C5680` | Existing complete body |
| `0x38` | `0x005C56F0` | Existing complete body |
| `0x3C` | `0x005C5750` | Genuine forward dependency |
| `0x40` | `0x005C5770` | Existing complete body |
| `0x44` | `0x005C5930` | Existing complete body |
| `0x48` | `0x005C60D0` | Genuine forward dependency |
| `0x4C` | `0x005C6340` | Genuine forward dependency |

The source retains fourteen unresolved table functions as real declarations with their original calling convention.
They add no recovered body and supply no substitute execution path.
The factory and table remain archive-only until those genuine dependencies have complete source.

The factory clears the output pointer before checking the original address list.
It checks family zero through IPv4 availability and family one through IPX availability, with the original `0x12`-byte entry stride.
Other family values retain the original unchecked acceptance path.
The source adds no list-count limit or replacement validation.
It preserves the original zero-count acceptance and negative-count rejection paths.

After acquisition, the factory sets the occupancy and mode bytes and installs the original type-two table.
It sets the socket and index fields to minus one without inventing other native-handle initialization.
It uses the existing packet-count setter and the original configuration words at `0x0075317C` through `0x00753188`.
Those words remain fields of the canonical `packet_config_0075316c` array, not duplicate globals.
The original packet thresholds remain `0x304`.

The factory copies exactly 37 four-byte values, or `0x94` bytes, from the original list to record offset `0x10`.
It then calls the existing state setter and clears the original `0xB8` through `0xE7` fields in their original order.
It publishes the actual object pointer before the final three zero stores, as the original body does.
The body adds no constructor, allocator, worker, socket opening, or dispatch call.

The two count definitions move unchanged from `address_enumeration.cpp` to a data-only file.
Their zero values and canonical ownership remain unchanged.
This split keeps availability checks separate from unrelated native discovery dependencies.
The fixture saves and restores the actual started byte, both ready bytes, and both signed counts.
It covers zero and high-bit flags, zero and positive counts, negative counts, and both signed integer extremes.
It checks unchanged state after each call and supplies no adapter record or native discovery result.

All new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the linked SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual-state availability fixture and the shared Release library build pass.
Factory success, dispatch callbacks, adapter discovery, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original socket dispatch leaves

This batch adds twelve complete bodies. The networking total is 181.
It closes the factory table's parameter, state, header, buffer, and readiness leaves.
The two communication ticks at `0x005C60D0` and `0x005C6340` remain genuine unresolved dependencies.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C53F0` | 7 | Load the original shared float into x87 `ST0`. |
| `0x005C5400` | 7 | Load the same original shared float into x87 `ST0`. |
| `0x005C5450` | 10 | Read the actual four-byte socket state. |
| `0x005C5460` | 19 | Read and mask the send-capacity word. |
| `0x005C5480` | 17 | Read the unsigned receive-size word. |
| `0x005C54A0` | 17 | Read the send-interval nibble. |
| `0x005C54C0` | 22 | Read the receive-interval nibble. |
| `0x005C54E0` | 40 | Copy the original sixteen-byte header. |
| `0x005C5510` | 144 | Apply the original header negotiation limits. |
| `0x005C55A0` | 13 | Return the original packet buffer address. |
| `0x005C55B0` | 13 | Return the same original packet buffer address. |
| `0x005C5750` | 19 | Check that the signed ICMP cooldown is zero or negative. |

Direct LLVM instruction inspection covers all twelve complete spans and their return paths.
The script `.local/network/socket-dispatch-static.ps1` matches all 428 instruction bytes and both relocated constant targets.
It also checks the original four constant bytes at `0x006EA514`, which represent `5.0f`.
Both parameter functions reuse the existing `nr::physics::track_five_006ea514` definition, with no duplicate constant or adapter.
The original calling conventions and existing table declarations remain unchanged.

The state getter reads the four-byte value at record offset zero.
The capacity getter masks the low word at `0xA8`, and the receive-size getter reads the word at `0xAA`.
The interval getters retain their original nibble masks at `0xA5` and `0xA4`.
Both buffer getters return record offset `0x127` without allocating or accessing a native socket.
The readiness getter retains the signed comparison at `0xB4` and its low-byte Boolean return.

The header writer copies exactly four four-byte values from record offset `0xA4` to the caller's buffer.
The header reader takes the proposed interval from the high nibble of input byte two.
It leaves an equal interval unchanged and rejects a value below the low nibble of record byte `0xA7`.
Otherwise, it updates only bits eight through eleven of the word at `0xA4`.
The size check reads input word `0x0A`, retains equal sizes, and rejects values above the low word at record offset `0xB0`.
An accepted size updates only the word at record offset `0xA8`, including the original zero-size acceptance path.

The fixture saves and restores both canonical arrays and the complete native x87 state.
It uses real acquisition for all 42 matching records and supplies no substitute object or dispatch entry.
It covers states zero through four, masked capacity and interval fields, exact header export, and both actual packet-buffer addresses.
Each record receives 25 header cases for equal, rejected, boundary, and accepted intervals and sizes.
The cooldown cases include zero, positive and negative values, and both signed integer extremes.
The fixture leaves the shared socket count and each object's dispatch pointer unchanged.

All three new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the linked SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual 42-record dispatch-leaf fixture passes all getter, header, buffer, cooldown, and state-restoration checks.
The shared MSVC Win32 Release library build passes with these leaf bodies.

Factory success, communication ticks, dispatch callbacks, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original socket communication ticks

This batch adds five complete bodies. The networking total is 186.
Both original communication ticks now have complete source, which closes all twenty factory-table target bodies.
The receive, shared polling, and formatting graph still has genuine unresolved dependencies.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C60D0` | 201 | Flush pending replies, decrement the ICMP cooldown, and run the state-one sender. |
| `0x005C6340` | 91 | Poll shared handshake input once per interrupt and run state-one receive. |
| `0x005C61A0` | 404 | Retain the original phase-dependent identity message and retry countdown. |
| `0x005C6B30` | 27 | Add the configured port, object index, and original bias. |
| `0x005C6B50` | 29 | Compute the original object index with signed reciprocal division. |

Direct LLVM instruction inspection covers all five complete spans and all original return paths.
The script `.local/network/socket-tick-static.ps1` matches all 752 instruction bytes and all 34 relocated targets.
It also checks 74 initialized data bytes for the original identities, formats, and last-interrupt value.
The last-interrupt value at `0x00753198` starts at minus one, not zero.
The existing pending-reply count moves unchanged from `socket_startup.cpp` to the data-only tick file.
This move adds no body or replacement state.

The original queue producer at `0x005C7330` compares the count with four at `0x005C7336`.
It uses twenty-byte entries at `0x00F48418`, with a socket index followed by a sixteen-byte native address.
The source defines exactly four entries, or 80 bytes, in the original virtual-only zero area.
It does not infer six entries from the next nearby object or copy the intervening address gap.
The producer remains a genuine unresolved function, not a fixture or substitute queue.

The first tick flushes pending replies only when the original mode byte is nonzero.
It uses the existing port getter, original full-reply format, original CRC append body, shared native handles, and original native `sendto` dependency.
The reply length includes the original terminating zero before the CRC append operation.
The tick retains the original count reset and signed loop, without a new count clamp.
It decrements the cooldown through the original 32-bit instruction and runs the sender only in state one.

The second tick retains two separate interrupt-count reads and the original last-interrupt store order.
It skips shared polling when an occupied, mode-enabled state-one record exists.
Otherwise, it retains the original polling and queue loop through `0x005C6F30` and `0x005C7330`.
It calls the original receive dependency at `0x005C63A0` only when the actual record state is one.
No replacement polling result, callback, or receive handler supplies those unresolved calls.

The sender retains both original phase branches and the original countdown at record offset `0xEC`.
It calls the actual readiness and send entries at table offsets `0x3C` and `0x40`.
The server-mode branches retain the original token formatting and identity choices.
The other branches copy the original client identity and retain the fixed twenty-five-byte send length.
Only a successful send resets the countdown from the low nibble of record byte `0xA5`.
The source keeps the actual formatted messages and native calls unexecuted.

The original native-send thunk at `0x006C37A0` is `FF 25 28 94 6E 00`.
Its import slot at `0x006E9428` belongs to original `wsock32.dll` ordinal twenty.
Static inspection of the current 32-bit Windows DLL identifies `sendto`, forwarded to `ws2_32.sendto`.
The runtime binding retains the original six-byte jump to the real `__stdcall` import with six arguments.
Static import-bridge checks cover its original slot and MSVC `__imp__sendto@24` target.
The binding adds no recovered body, and no datagram ran.
The original formatting dependency remains the canonical `core::format_006c4f81` declaration.

The token helper retains the original addition of the port, valid object index, and bias two.
The object helper retains the original signed arithmetic over the twelve-byte canonical object stride.
The fixture supplies only addresses of the actual 42 objects, including both endpoints.
It saves and restores the actual started byte, port-ready byte, and port value, and checks unchanged object storage.
It covers zero and high-bit flags, zero and positive ports, and port `0xFFFF` without an extra token truncation.
The fixture constructs no socket, dispatch table, callback, or queue and calls neither communication tick.

All six new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the linked SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual-object token fixture and the shared Release library build pass.
Factory success, communication ticks, phase sending, receive, polling, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original socket receive and handshake chain

This batch adds five complete bodies. The networking total is 191.
It closes the receive and polling calls from the original communication ticks.
Address decoding, address formatting, adapter lookup, and the canonical formatting backend remain genuine unresolved dependencies.
Eleven additional native WinSock import declarations also remain unresolved in this batch, without substitute bindings.

The later native import recovery supplies those eleven bridges and corrects two declarations against the original ordinal table.
The bridge at `0x006C3782` is three-argument `bind`, not five-argument `getsockopt`.
The bridge at `0x006C37D6` is one-argument `htonl`, not three-argument `bind`.
The original caller pushes match both corrected declarations. The body instructions remain unchanged.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C63A0` | 1917 | Retain the original receive phases, native calls, packet checks, state updates, and error paths. |
| `0x005C6F30` | 286 | Scan actual shared handles, receive native datagrams, check their CRC, and reject known sources. |
| `0x005C7050` | 95 | Match a bounded address prefix against eligible actual socket records. |
| `0x005C70B0` | 639 | Retain the original capacity check, queue fallback, native socket setup, and failure cleanup. |
| `0x005C7330` | 83 | Append the actual socket index and native address to the four-entry reply queue. |

Direct LLVM inspection covers all five complete spans and every original return path.
The polling range contains three separate functions, not one combined body.
The source excludes their three alignment bytes from the recovered instruction count.
The script `.local/network/socket-handshake-static.ps1` matches all 3020 instruction bytes and all 147 relocated targets.
It also checks all 17 original initialized string bytes and the exact zero-storage ranges.
Eight accumulator-form `CMP AX` instructions retain their original encodings where MSVC selects a different encoding.

The handshake setup function takes one original `SocketObject*` argument on the stack and returns a full integer through `EAX`.
Its caller pushes the object at `0x005C689A` and removes its four-byte argument at `0x005C68A0`.
The source retains the original six-byte import targets, callback fields, signed comparisons, and store order.
No replacement decoder, native provider, or virtual object supplies a missing function.

The receive body retains phases zero, one, and two, including both original identity strings and the full-reply check.
It uses the existing CRC acceptance, packet comparison, state setters, error setters, reporting, and configuration records.
It retains native availability queries, datagram reads, connection attempts, address conversion, and option-related error handling.
The original `WSAEWOULDBLOCK` checks and failure cleanup paths remain unchanged.
The complete receive body remains unexecuted.

Shared polling retains the original last-interrupt gate, current native-handle index, and shared socket-count bound.
It stores the native source address at `0x00F48B80` and its size at `0x00F48B90`.
The source defines exactly sixteen address bytes and four size bytes in the original virtual-only zero area.
The existing last-interrupt and current-index definitions move unchanged from `socket_startup.cpp` to the data-only handshake file.
Both moved values still start at zero.
The actual handle array and existing 42-record socket pool keep their canonical owners.

The address matcher requires nonzero occupancy and mode, then accepts state above one or state one with positive phase.
It compares the caller's trusted prefix length against destination bytes at record offset `0xC8`.
The source retains the original 42-record stride and endpoint, without an extra length clamp.
The queue producer retains its four-entry limit and twenty-byte stride.
It publishes the increased count before copying the native address, as the original body does.
It returns one even when the queue is full, without overwriting those four entries.

The handshake setup retains IPv4 and IPX socket creation, the original port token, native options, and nonblocking setup.
Its native calls retain their exact WinSock argument counts and `__stdcall` cleanup.
The additional native declarations and remaining native paths receive no fixture call.
The source also preserves the real address-helper declarations at `0x005C84B0`, `0x005C8410`, and `0x005C5130`.
String comparison reuses the existing `core::compare_strings_006c6530` body instead of a host string replacement.

The fixture saves and restores the actual queue, source address, size, native-handle index, pending count, and both canonical socket arrays.
It runs only the complete queue producer and address matcher, with valid two-byte and sixteen-byte prefix bounds.
It checks all four queue entries, full-queue behavior, all 42 records, and occupancy, mode, state, phase, and address-mismatch branches.
It leaves native handles and the shared socket count unchanged.
It supplies no fake queue, adapter, frame, handle, dispatch table, callback, or received datagram.
Receive, polling, native setup, and both communication ticks receive no fixture call.

All seven new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build and the actual queue/address fixture pass.
Factory success, receive, polling, handshake setup, communication ticks, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original socket address dependencies

This batch adds three complete bodies. The networking total is 194.
It closes the receive chain's address decoder, address formatter, and adapter lookup.
The formatter still calls the genuine unresolved `core::format_006c4f81` backend, without a host formatting replacement.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C5130` | 164 | Find the first matching actual IPv4 or IPX adapter and return its index. |
| `0x005C8410` | 157 | Retain the original IPv4 and IPX address formats and argument order. |
| `0x005C84B0` | 114 | Decode the original native address families and port byte order. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all three complete spans and every return path.
The script `.local/network/socket-address-static.ps1` matches all 435 instruction bytes and all 12 relocated targets.
It checks the current primary Debug objects in `build/nr2003_recovered.dir/Debug`.
It also checks the original fifteen-byte IPv4 format and nine-byte IPX format.
The IPX format retains the original hyphen between its network and node fields.
The source preserves the original `CMPSW` prefix order and accumulator-form `CMP AX` encodings.

Adapter lookup returns a Boolean through `AL`, not a full integer through `EAX`.
The original success and failure paths retain unspecified upper `EAX` bits, including pointer bits in the IPX branch.
The existing receive caller already tests `AL`, and its declaration now matches that original contract.
The source retains first-match behavior, signed count checks, and original strides `0x119` and `0x12B`.
IPv4 lookup compares the address value, while IPX lookup compares exactly five two-byte values.
An absent adapter clears the caller's index to zero.

The two canonical adapter arrays move unchanged from `address_enumeration.cpp` to the data-only address file.
Their exact extents remain six IPv4 records, or `0x696` bytes, and two IPX records, or `0x256` bytes.
Both original ranges occupy the virtual-only zero area.
The source adds no duplicate adapter record, count, readiness flag, or discovery provider.

The decoder maps native IPv4 family two to the original family-zero representation.
It retains native host-order conversion for the port and IPv4 address, and leaves unrelated output bytes unchanged.
It maps native IPX family six to family one and copies the original ten address bytes without a new interpretation.
A null input or another family leaves the output unchanged.
The formatter retains the original native integer argument widths and existing IPX hexadecimal formatter.
It clears only the first output byte for null or unsupported input.

The decoder's short-conversion call targets the original thunk at `0x006C37BE`.
That thunk jumps through import slot `0x006E9470`, original `wsock32.dll` ordinal fifteen, for `ntohs`.
The remaining long conversion reuses the canonical native binding at `0x006C37C4`.
Neither conversion adds a socket, protocol provider, or replacement bit-swap routine.

The fixture saves and restores the actual adapter arrays, counts, and received-address storage.
It checks both address families and ports zero, one, `0x7FFE`, and `0xFFFF` with the genuine native byte-order imports.
Guard bytes cover the complete output and the IPv4 fields that the original decoder leaves unchanged.
The fixture covers all six IPv4 entries, both IPX entries, absent values, duplicate first matches, and zero counts.
It checks the original low-byte return on IPX failure, where upper pointer bits remain nonzero.
The fixture uses only actual storage and performs no discovery, socket setup, callback, or live network operation.

All five new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build and both focused executables pass, including the actual adapter and decoder fixture.
The native import proof, original-DLL import gates, linked SafeSEH proof, and Release library build pass.
Address formatting, discovery, factory success, receive, polling, native socket setup, communication ticks, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original TAPI lifecycle and address-format coverage

This batch adds two complete bodies. The networking total is 196.
The existing three IPX hexadecimal bodies receive no additional count.
The original core formatter now supplies the genuine backend for the existing socket address formatter.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C8730` | 52 | Initialize the original TAPI application unless its disable flag is nonzero. |
| `0x005C8770` | 51 | Shut down the initialized TAPI application and clear its handle and initialization flag. |

TAPI is the Windows telephony interface.
The begin body retains the original application-instance getter at `0x005F50C0`.
It passes the original callback target `0x005C95E0`, application name, application-handle address, and device-count address to `0x006C0FD2`.
The five-argument initialize wrapper retains its original `__stdcall` contract.
The end body calls the original one-argument shutdown wrapper at `0x006C2325` only for a nonzero application handle.
It retains the exact initialized-flag comparison with one, and ignores the native shutdown result.

The callback and dynamic TAPI wrappers remain genuine unresolved dependencies.
The source adds no callback body, substitute telephony provider, native bridge, worker, or hidden window.
The new canonical state definitions cover only the original bytes at `0x00F57599`, `0x00F5759C`, `0x00F575A0`, and `0x00F575AC`.
Their respective sizes are one, four, four, and one bytes.
The original executable places all four ranges in its virtual-only zero area.

The decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all 103 bytes and every return path.
The script `.local/network/tapi-lifecycle-static.ps1` checks every instruction byte and all thirteen relocated operands.
It also checks the four original zero-storage ranges.
The current primary Debug objects pass this proof, including their four typed zero-data symbols.
The shared Debug build, both focused executables, and linked six-handler SafeSEH proof pass.
The expanded address fixture passes inside the genuine heap and thread-data lifetime.

The existing actual address fixture now calls the complete socket address formatter and its IPX hexadecimal dependencies.
It covers ports zero, one, `0x7FFE`, and `0xFFFF`, plus all-zero and all-255 IPv4 addresses.
It covers null and unsupported input, uppercase IPX digits, the original hyphen, complete output guards, and untouched bytes after the terminator.
It retains the existing save and restoration of actual adapter arrays, counts, and received-address storage.
It also saves and restores the actual thread error values, Windows last-error value, and complete x87 state.
The shared heap fixture supplies the genuine recovered heap and thread-data lifetime before this address fixture runs.
These integer and string paths require no float-entry replacement or fake formatter.

TAPI startup, TAPI shutdown, callback paths, discovery, native sockets, communication ticks, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original TAPI dynamic loader

This batch adds three complete bodies. The networking total is 199.
It closes the original initialize and shutdown wrappers called by the previous TAPI lifecycle bodies.
The actual TAPI callback at `0x005C95E0` remains a genuine unresolved dependency.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x006BF2E8` | 75 | Load the original TAPI module and resolve the requested function. |
| `0x006C0FD2` | 78 | Resolve, cache, and call the five-argument initialization function. |
| `0x006C2325` | 63 | Resolve, cache, and call the one-argument shutdown function. |

The loader retains the original `TAPI32.DLL` name and native `LoadLibraryA` and `GetProcAddress` calls.
It calls `LoadLibraryA` only while the canonical module value is zero.
A failed module load stores the original `-1` sentinel and prevents subsequent loads.
The loader stores the actual `GetProcAddress` result through the caller's pointer, including a null result.
It returns zero for a resolved function and `0x80000049` for a failed module or function lookup.
It retains the original absence of locks, module release, and error translation.

Both wrappers retain their own canonical cached function values and original names `lineInitialize` and `lineShutdown`.
A failed lookup stores `-1` in that wrapper's cache and preserves the loader's error result.
A cached `-1` returns `0x80000049` without another loader call.
Successful paths call the actual resolved function with the original argument order.
The loader and wrappers retain `__stdcall` cleanup of eight, twenty, and four bytes, respectively.
The source adds no direct TAPI import, host replacement, callable placeholder, or synthetic callback.

The three canonical four-byte globals occupy original addresses `0x00F9DA04`, `0x00F9DB9C`, and `0x00F9DCA4`.
Each original range occupies the virtual-only zero area.
The source owns only these three values, without an invented shared table or adjacent storage.
The three original strings occupy `0x006FE80C`, `0x006FEF88`, and `0x006FF4A0`, with eleven, fifteen, and thirteen bytes, respectively.

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM inspection covers every complete span and return path, without an omitted private fragment.
The script `.local/network/tapi-loader-static.ps1` checks all 216 code bytes, eighteen relocated operands, and 39 string bytes.
It checks all three original zero-data ranges and the typed zero-data symbols in the compiled object.
An independent instruction inventory requires a relocation at every original address operand and rejects extra address relocations.
It also reads the original PE import table to identify both native import slots.
Slot `0x006E9264` names `KERNEL32.dll:LoadLibraryA`, and slot `0x006E9260` names `KERNEL32.dll:GetProcAddress`.

The current primary Debug objects pass the complete code, data, address-relocation, and native-import proofs.
The script reads objects from `build/nr2003_recovered.dir/Debug`.
The shared Debug archive, both focused checks, original-DLL import gates, and linked six-handler SafeSEH proof pass.
The Release archive also passes.
This batch adds no runtime fixture because the requested loader paths call native TAPI modules or resolved functions.
TAPI module loads, initialization, shutdown, callbacks, hidden windows, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Readable TAPI callback and complete call dispatcher

This batch translates three complete original functions into readable C++.
It does not claim new assembly recovery or instruction-byte equality.
The earlier networking count refers to mixed legacy sources, not the new readable-code goal.

| Original function | Original bytes | Readable role |
| --- | --- | --- |
| `0x005C95E0` | 97 | Handle the original six-argument TAPI callback. |
| `0x005C9650` | 1057 | Dispatch the original call states and preserve all modem setup and error paths. |
| `0x005CA1F0` | 21 | Store the original state value and clear its phase. |

The descriptive function names retain their original addresses because original internal symbol names remain unknown.
The local Windows SDK supplies the original TAPI message, call-state, and disconnect-mode names.
The callback retains its six-word `__stdcall` interface.
`LINE_CALLSTATE` forwards all original callback words to the dispatcher.
`LINE_CLOSE` retains its nonzero-state condition, error report, state transition, and terminal flag.
Other messages return without a new action.

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection supplies the branch, field, and call-order evidence.
The original dispatcher code ends at `0x005C9A70`, before three alignment bytes.
Its five-entry table at `0x005C9A74` and sixteen-byte index table at `0x005C9A88` establish the C++ switch cases.
The translated source removes the old relocated tables because C++ instruction offsets differ.

| Original branch | Original state | C++ branch and preserved action |
| --- | --- | --- |
| `0x005C968C` | 1 | `LINECALLSTATE_IDLE`: require nonzero state, store four, and set the terminal flag. |
| `0x005C96BB` | 2 | `LINECALLSTATE_OFFERING`: store the call handle, set parameters, compute the deadline, and store phase one. |
| `0x005C970F` | 4 | `LINECALLSTATE_ACCEPTED`: retain conditional report `0x41A`. |
| `0x005C974B` | 16 | `LINECALLSTATE_DIALING`: retain conditional report `0x416`. |
| `0x005C9787` | 64 | `LINECALLSTATE_BUSY`: retain report, error, state transition, and terminal flag. |
| `0x005C98DA` | 256 | `LINECALLSTATE_CONNECTED`: retain device lookup, handle replacement, setup, and original rollback order. |
| `0x005C982D` | 16384 | `LINECALLSTATE_DISCONNECTED`: retain reason reports and the nonzero-state condition. |
| `0x005C9801` | 32768 | `LINECALLSTATE_UNKNOWN`: retain the state transition and terminal flag. |

The packed modem record remains incomplete.
Small field-access helpers use `memcpy` instead of unaligned typed dereferences or an invented record layout.
Both translated functions use the actual callback-instance object's state pointer at offset eight.
The state setter writes the original four-byte fields at offsets zero and four.
The source preserves fresh state-pointer reads after callees where the original reloads that pointer.

Named offsets retain the original call handle, maximum rate, deadline, reporting flag, and communication handle.
The deadline calculation retains explicit unsigned 32-bit wraparound.
The connected branch retains a sixteen-byte report buffer and a `0x1000`-byte native device buffer.
It preserves the original clearing and size initialization before the native device lookup.
It trusts the returned `VARSTRING` offset at `0x14`, without a new bounds check or a replacement native provider.
The compiler controls stack layout and stack probes for the readable translation.

The original timeout failure performs no rollback.
A mask failure restores only timeouts.
A rate failure restores the mask and then timeouts.
A successful setup retains two separate transfer-window calls, phase three, and conditional rate reporting.
Failure retains report `0x41F`, the error call, state four, and the terminal flag.

The canonical connection-log flag at `0x00F45ED9` remains the only global state reference.
The original modem-class and rate strings remain at `0x007539E4` and `0x007539F4`.
The actual lazy-load wrappers at `0x006C1C67` and `0x006C09BA` remain genuine unresolved dependencies.
The modem timeout, mask, rate, phase, and transfer-window helpers also remain genuine unresolved dependencies.
The source adds no direct SDK substitute, synthetic callback, object, state record, handle, or worker.

All four translated implementation and data files pass MSVC Win32 compilation with warnings enabled.
The small state-setter fixture acquires an actual record through the genuine pool provider.
It saves and restores both complete canonical arrays and compares the complete record and object after each call.
It covers state zero, four, and `UINT32_MAX`, with a nonzero initial phase.
It changes no native handle, dispatch table, callback, or provider.
The standalone own-source compilation command includes `/std:c++17 /EHsc /W4 /DWIN32=1 /Isrc` and all five implementation and check files.
The shared Debug build and actual-record state check pass.
The callback and dispatcher retain static behavior evidence only.
No native callback or dispatcher fixture runs.
TAPI callbacks, modem setup, hidden windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI modem setup and rollback helpers

This batch supplies eight complete original functions as readable C++.
It closes the dispatcher's phase, timeout, communication-mask, call-rate, and transfer-window helper chain.
The native call-info wrapper retains the original lazy loader, without a direct TAPI substitute.

| Original function | Original bytes | Readable role |
| --- | --- | --- |
| `0x005CA210` | 15 | Store the original phase field at offset four. |
| `0x005CA520` | 97 | Save native communication timeouts and set the original replacement values. |
| `0x005CA590` | 28 | Restore saved communication timeouts and ignore the native result. |
| `0x005CA5B0` | 63 | Save the native communication mask and set it to zero. |
| `0x005CA5F0` | 28 | Restore the saved mask and ignore the native result. |
| `0x005CA610` | 151 | Read actual call information and select the original connection rate. |
| `0x005CAF80` | 53 | Retain the original unsigned transfer-window arithmetic. |
| `0x006C0470` | 67 | Resolve and call the actual `lineGetCallInfo` function. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM inspection covers all 602 original code bytes and every return path.
These byte counts describe the original evidence, not instruction equality with the readable translation.
The functions retain their original calling conventions and actual callees.
Original internal names remain unknown, so descriptive names retain the original addresses.

The timeout setter passes the actual packed record's twenty-byte storage at `0x81` directly to `GetCommTimeouts`.
The mask setter passes the actual four-byte storage at `0x95` directly to `GetCommMask`.
Both preserve native partial writes, including writes before a failed native result.
Only a successful getter permits the corresponding setter call.
The communication handle remains the actual four-byte field at `0xA7`.
Neither helper adds validation, rollback, or error translation.

The replacement timeouts retain `MAXDWORD` for the read interval and zero for the four other fields.
The replacement mask remains zero.
Restore helpers ignore the native setter result, as the originals do.
The complete dispatcher still restores no settings after a timeout failure.
It restores only timeouts after a mask failure, and restores the mask before timeouts after a rate failure.

The call-rate reader retains a zeroed `0x1000`-byte buffer with its original total-size word.
It calls the genuine call-info wrapper with the actual handle at offset `0x9D`.
A failed call leaves the rate field unchanged and returns zero.
A successful call reads `LINECALLINFO.dwRate` at offset `0x1C`, without a buffer-growth retry.
A nonzero assumed rate takes priority over the native rate and maximum rate.
Otherwise, a nonzero maximum caps the native rate through the original unsigned comparison.

The assumed rate's canonical four-byte owner remains `0x00F575A8`.
Original initializer `0x005C86C0` identifies this backing value as the `assumedModemConnectSpeed` profile entry.
The source does not invent or run that profile initializer.
The call-info cache's canonical four-byte owner remains `0x00F9DAF8`.
Both original ranges occupy the virtual-only zero area.
The original sixteen-byte name at `0x006FEC9C` remains `lineGetCallInfo`.

The call-info wrapper retains cache-zero lookup, the cached `-1` failure sentinel, and error `0x80000049`.
It preserves the original loader error and calls only the actual resolved function.
Its two-word `__stdcall` interface remains unchanged.
The original lazy loader retains its canonical source owner.
Other unresolved TAPI parameter and device-ID wrappers remain genuine dependencies.

The transfer-window calculation performs three unsigned 32-bit divisions in the original order.
It first divides the actual task rate by the caller's divisor, then shifts the quotient left by three.
The numerator multiplication, denominator addition, shift, and final subtraction retain 32-bit wraparound.
The original divisions have no zero-divisor fallback.
The source does not use the decompiler's misleading 64-bit expression or add a substitute result.

The evidence command `.local/network/tapi-modem-evidence.ps1` checks both original zero-data ranges and the call-info name.
It reads the original PE import table for all four communication functions.
Slots `0x006E92B8`, `0x006E92BC`, `0x006E92C0`, and `0x006E92C4` identify the actual `KERNEL32.dll` setters and getters.
The source uses those real native APIs and their original two-word calling conventions.

The existing actual-record fixture now covers the phase setter and preserves every other record and object byte.
It saves and restores both complete canonical arrays, without a fake object or provider.
The transfer-window fixture saves and restores the actual task-rate globals.
Its eleven valid-domain cases cover truncation, wrapping arithmetic, unsigned inputs, and the actual task-rate override.
It does not run a native callback, communication API, TAPI loader, or zero-divisor case.

All five new implementation and data files and both focused check files pass MSVC Win32 compilation with warnings enabled.
The shared Debug build and both focused behavior checks pass.
Native modem setup, rollback, TAPI calls, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI dispatcher APIs and handle release

This batch supplies seven complete original functions as readable C++.
It closes both remaining TAPI wrappers used by the dispatcher and the immediate handle-release helper chain.
The full teardown controller at `0x005C8FE0` remains a genuine unresolved frontier.
This batch does not claim a partial controller or a new networking model.

| Original function | Original bytes | Role |
| --- | --- | --- |
| `0x006C1C67` | 78 | Resolve and call the actual `lineSetCallParams` provider. |
| `0x006C09BA` | 81 | Resolve and call the actual `lineGetID` provider. |
| `0x006BF8DC` | 63 | Resolve and call the actual `lineDeallocateCall` provider. |
| `0x006BF5FC` | 63 | Resolve and call the actual `lineClose` provider. |
| `0x005CA070` | 53 | Close the actual communication handle and retain its original sentinel update. |
| `0x005CA130` | 43 | Deallocate the actual call and clear its stored handle even after failure. |
| `0x005CA160` | 55 | Close a nonzero line and clear its original handle and flag. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all 436 original code bytes and every return path.
These counts describe source evidence, not instruction equality with the readable translation.
The four wrapper interfaces retain their original `__stdcall` argument counts of five, six, one, and one.
Their successful paths call only the actual function pointers from the canonical lazy loader.
The source adds no direct TAPI import, synthetic provider, or callback replacement.

Each wrapper retains its actual cached function word and original export name.
A zero cache calls the original loader at `0x006BF2E8`.
A failed lookup stores the original `-1` sentinel and preserves the loader's error result.
A cached failure returns `0x80000049` without another load attempt.
The original module cache and loader retain their canonical source owners.

The four new cache owners occupy original addresses `0x00F9DC48`, `0x00F9DB44`, `0x00F9DA5C`, and `0x00F9DA34`.
Each owner contains exactly four original zero-data bytes, without an invented shared API table.
The original names occupy `0x006FF2BC`, `0x006FEDF0`, `0x006FE99C`, and `0x006FE8CC`.
Their respective sizes are eighteen, ten, nineteen, and ten bytes.
The evidence command `.local/network/tapi-release-evidence.ps1` checks all four names, extents, zero-data ranges, and the original `CloseHandle` import.

Communication-handle release skips only `INVALID_HANDLE_VALUE`, not a null handle.
After any native close attempt, it stores `INVALID_HANDLE_VALUE`, including after a failed attempt.
Call release always attempts native deallocation, then clears the call-handle field at `0x9D`, including after failure.
Line release skips a zero handle without changing the byte flag at `0xA`.
After a nonzero line-close attempt, it clears the handle at `0x99` and that flag, including after failure.
All three helpers retain full 32-bit zero-or-one results, rather than an ambiguous low-byte Boolean declaration.

Original teardown controller `0x005C8FE0` supplies the immediate caller evidence for these three helpers.
Its separate call-status, asynchronous-drop, purge, reporting, and phase branches remain unrecovered, not replaced.
The source retains the incomplete packed modem record and its actual state pointer, without a fabricated complete layout.
It adds no native fixture or fake handle to reach a cleanup branch.
The small cached-failure check saves and restores the four actual cache words and the Windows last-error value.
It sets only the original `-1` failure sentinel and checks all four existing error returns.
It supplies no callable provider, loads no DLL, and runs no teardown helper.

All four implementation and data files and the cached-failure check pass MSVC Win32 compilation with warnings enabled.
The original data and native-import evidence checks pass.
The shared Debug build, cached-failure check, original-DLL import gate, and linked SafeSEH checks pass.
Native dispatcher APIs, handle release, TAPI calls, windows, sockets, workers, and original binaries remain unexecuted.

## Readable complete TAPI teardown controller

This batch supplies five complete original functions as readable C++.
It closes the full teardown controller and every remaining direct status and drop dependency.
It reuses the actual communication, call, and line-release bodies, without a substitute cleanup provider.

| Original function | Original bytes | Role |
| --- | --- | --- |
| `0x005C8FE0` | 428 | Perform the complete phase-dependent teardown and preserve all original error paths. |
| `0x005CA220` | 11 | Read the actual phase field at offset four. |
| `0x005CA0B0` | 115 | Read native call status and return its original idle bit. |
| `0x006C0539` | 67 | Resolve and call the actual `lineGetCallStatus` provider. |
| `0x006BFA89` | 71 | Resolve and call the actual asynchronous `lineDrop` provider. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all 692 original code bytes and every return path.
These counts describe source evidence, not byte equality with the readable translation.
The controller includes both original success fragments and the complete failure fragment through `0x005C918B`.
The misleading decompiler signature for the status reader does not change its actual two-argument `__cdecl` interface.

The controller calls native `PurgeComm` only for a nonzero flag at offset `0xAC`.
It uses the original transmit-abort and receive-abort flags, ignores the native result, and always clears that stored flag.
This step occurs before phase selection, including for phases that later return without cleanup.
The phase getter then reads the actual record through the current object pointer.

| Actual phase | Preserved behavior |
| --- | --- |
| Zero | Close the communication handle, inspect a nonzero call, request asynchronous drop if needed, or release the call and line. |
| One | Wait for an idle call, then release the call and line. |
| Other values | Return after the initial purge-flag step. |

A phase-zero call handle of zero skips status and call deallocation but still attempts line release.
An accepted asynchronous drop includes any nonnegative original return, not only zero.
It stores phase one and returns without premature call or line release.
Phase one returns unchanged while the call is not idle.
Each status or release failure reaches the original conditional error report and state-four transition.
That failure path does not add a terminal-flag write.

Successful cleanup retains conditional report `0x41E`, state zero, and terminal-flag clearing.
Failure retains conditional report `0x41F`, the original error call, and state four.
The source preserves fresh record-pointer reads after callees where the original reloads that pointer.
It adds no new validation, retry, native handle, callback, record layout, or worker.

The idle reader retains a zeroed `0x1000`-byte buffer and its original total-size word.
It reads the actual call handle at `0x9D` and calls the genuine status wrapper.
A failed status call returns zero without changing the caller's output byte.
On success, it writes only the low bit of `LINECALLSTATUS.dwCallState` at offset `0xC` and returns one.
It does not replace that original bit operation with a whole-word state comparison or a buffer-growth retry.

The two wrappers retain cache-zero lookup, the cached `-1` sentinel, original loader errors, and error `0x80000049`.
Their actual native interfaces retain two-word and three-word `__stdcall` argument lists.
The caches occupy exactly four zero-data bytes each at `0x00F9DB04` and `0x00F9DA74`.
The original names remain at `0x006FECD4` and `0x006FE9FC`, with eighteen and nine bytes, respectively.
The evidence command `.local/network/tapi-teardown-evidence.ps1` checks both names, zero-data extents, and native `PurgeComm` slot `0x006E92A4`.

The existing actual-cache check now includes both new cached-failure paths, without a DLL load or callable replacement.
The actual-record check now covers the phase getter for zero, one, two, three, and `UINT32_MAX`.
It also checks the idle reader's cached-failure path and complete guarded output preservation.
Both checks save and restore their real cache words, full canonical arrays, and affected Windows error state.
Neither check calls the teardown controller, native TAPI, or native communication APIs.

All five implementation and data files and both updated checks pass MSVC Win32 compilation with warnings enabled.
The original data and native-import evidence checks pass.
The shared Debug checks, Release archive, original-DLL import gate, and linked SafeSEH checks pass.
Native teardown, TAPI calls, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI phase service and asynchronous answer

This batch supplies two complete original functions as readable C++.
The networking total is 224, including the existing mixed legacy source.
It retains the original phase service and closes its genuine asynchronous-answer dependency.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C8E70` | 348 | Service the original answer deadline and phase-dependent identity sends. |
| `0x006BF4E0` | 71 | Resolve and call the actual `lineAnswer` provider. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM inspection covers all 419 original code bytes and every return path.
The separate twenty-byte switch table at `0x005C8FCC` establishes the original phase mapping, without an additional function count.
Phases zero and two return without action, phase one services the answer deadline, and phases three and four retain their identity branches.
Values outside the original switch range also return without action.
The readable C++ switch does not reuse stale instruction-offset pointers from the original executable.

Phase one retains the original signed comparison between the actual interrupt count and the stored deadline at `0xA1`.
The captured record pointer remains the same across the counter call, as in the original instructions.
A nonnegative native answer result includes asynchronous request identifiers and stores phase two.
A failed answer conditionally reports `0x41F` through the global log flag, then sets the error, state four, and terminal flag.
This error report does not use the separate record-level reporting condition.

Phase three requires a zero byte at `0xA6` and a successful actual ready call.
It copies the original seventeen-byte `Not an ID string` text and sends seventeen bytes.
Phase four retains the nonzero-`0xA6` server branch and the zero-`0xA6`, nonzero-`0xB` client branch.
Those branches copy the original twenty-one-byte server text or twenty-five-byte client text, including their terminators.
All identity writes use the original opaque record offset `0x8F2`.
The source does not invent the full modem record extent or replace these original texts with a new protocol.

All ready and send calls use the actual object's dispatch slots at `0x3C` and `0x40`.
The existing canonical interface and static offset assertions preserve their original argument contracts.
The source adds no dispatch table, callback, ready provider, native handle, or fabricated record.
It refreshes the record pointer after the actual ready call before copying, as the original does.

The answer wrapper retains its three-word `__stdcall` interface, canonical lazy loader, and original error paths.
Its cached function word occupies four original zero-data bytes at `0x00F9DA24`.
The original eleven-byte `lineAnswer` name remains at `0x006FE884`.
The identity texts remain at `0x007538E0`, `0x007538F8`, and `0x00753914`.
The evidence command `.local/network/tapi-phase-service-evidence.ps1` checks all four strings, their 74 bytes, the cache extent, and all switch targets.

The existing cached-failure check saves and restores the actual answer cache and covers only its original `-1` sentinel branch.
It loads no DLL and calls no native answer function, phase service, or virtual ready/send path.
All three implementation and data files and the updated check pass MSVC Win32 compilation with warnings enabled.
Original data and switch evidence checks pass.
The shared Debug checks, Release archive, original-DLL import gate, and linked SafeSEH checks pass.
Native answers, identity sends, TAPI services, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI lifecycle service and completion poll

This batch supplies six complete original functions as readable C++.
The networking total is 230, including the existing mixed legacy source.
The service connects the recovered phase controller and teardown controller through the original state branches.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C8D00` | 39 | Request shutdown without replacing an existing error state. |
| `0x005C8D30` | 96 | Release the communication handle, call, and line immediately. |
| `0x005C8DE0` | 22 | Poll the original completion subrecord at `0xA5`. |
| `0x005C8E30` | 60 | Poll active records and service their actual states. |
| `0x005C9AF0` | 10 | Read the original state word. |
| `0x005CB510` | 72 | Poll the actual native overlapped operation without a wait. |

Direct LLVM inspection covers all 299 original code bytes, including both completion-poll returns and its native error transfer.
The original decompiler files provide additional branch evidence.
The evidence command `.local/network/tapi-service-evidence.ps1` records all six span hashes and checks eleven direct targets.
It also checks both original native-import operands and their provider names.
Readable C++ does not claim instruction-byte equivalence with the original machine code.

The shutdown request first writes one to the terminal flag at `0xC`.
State four preserves its state and phase.
Every other state becomes three through the existing setter, which clears the phase.
The immediate release ignores the original cleanup return values and skips call release only when the call handle is zero.
It conditionally reports `0x41E`, then stores state zero without clearing the terminal flag.

The service first polls every nonzero state, including states outside its dispatch branches.
It then reads the actual state again.
State one calls the existing phase service, while states three and four call the existing teardown controller.
Other states perform no additional action.
The source adds no dispatch table, callback, storage owner, or replacement native handle.

The completion subrecord retains its handle at offset two and its `OVERLAPPED` structure at offset eight.
The source does not declare a new record extent or a modem layout.
Pending byte seven must equal one before the native poll branch runs.
An internal status of `0x103` returns without record changes.
Otherwise, the original `GetOverlappedResult` call uses a zero wait argument and a local transfer count.
The original writes zero to that local count before the call.
Failure calls `GetLastError` and leaves both flag bytes unchanged.

Success clears pending byte seven and writes one to completion byte six.
A pending byte other than one skips the native call and writes completion byte six.
The original imports use `kernel32.dll`, with IAT words at `0x006E92D8` and `0x006E9278`.
MSVC object relocations identify the actual sixteen-byte and zero-byte `__stdcall` import contracts.
Static assertions retain the Win32 twenty-byte `OVERLAPPED` layout and its internal-status offset.
Both original poll adapters lead to callers that discard the error return and read actual record fields instead.

The existing state check uses the actual forty-two-slot arrays and their original acquisition function.
It covers shutdown from states zero, one, two, three, four, and `UINT32_MAX`.
It compares the complete record and object after each request, then restores the actual arrays.
The request and getter occupy a separate source file, so this check does not pull the service or native cleanup graph.
The identity-receive controller at `0x005C91B0` remains a genuine dependency frontier.

All three implementation files and the updated check pass standalone MSVC Win32 compilation with warnings enabled.
The original span, target, and native-import evidence checks pass.
The shared Debug archive, both own-source checks, and original-DLL import gates pass.
Native completion polls, cleanup, TAPI services, windows, sockets, workers, and original binaries remain unexecuted.

## Readable complete TAPI identity receive chain

This batch supplies six complete original functions as readable C++.
The networking total is 236, including the existing mixed legacy source.
The receive controller retains the original identity exchange and its direct native-read dependencies.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C9190` | 22 | Service identity reception only in state one. |
| `0x005C91B0` | 320 | Service the complete identity receive phase controller. |
| `0x005C8E00` | 40 | Read a frame into the original identity buffer. |
| `0x005C9310` | 34 | Read raw bytes through the original communication subrecord. |
| `0x005CB590` | 595 | Read and decode a communication frame with its original transport branches. |
| `0x005CB7F0` | 193 | Read raw communication bytes and retain the original failure paths. |

The controller captures the identity buffer at opaque modem offset `0x8F2` before its phase call.
Phase three reads up to `0x200` raw bytes and advances to phase four only after a nonempty successful read.
Phase four retains separate server and client branches selected by the original byte at `0xA6`.
Other phases return without action.
The separate twenty-byte switch table at `0x005C92F0` establishes all five original targets.

The server branch accepts the original client identity, sets the identity flag, and stores state two.
Its success report depends only on the global log flag.
The client branch first accepts the server identity and sets the identity flag without changing its state.
After that flag is nonzero, another server identity leaves the state unchanged.
A different decoded frame stores state two and phase one after the original conditional report.
The source preserves captured pointers and flag values across the text comparisons.

Both adapters use the original communication subrecord at modem offset `0xA5`.
The raw reader uses the actual handle at subrecord offset two and the existing `OVERLAPPED` structure at `0x424`.
It does not clear that structure before the raw read.
The framed reader calls `ClearCommError`, ignores its result, then clears the twenty-byte structure before `ReadFile`.
It appends bytes at `0x438` plus the stored count at `0x838`, with the original unsigned remaining-capacity subtraction.
The source adds no record extent, buffer owner, synthetic handle, or socket table.

The framed reader passes its actual frame object at `0x438` to the original advance and decode helpers.
Those genuine dependencies remain declarations at `0x005CC0B0` and `0x005CBF50`.
Their register object and stack cleanup contracts remain explicit through the `__fastcall` declarations with an ignored EDX argument.
The original helpers consume one and three stack arguments, respectively.
The source calls the actual state dispatch slot at offset `0xC`, without a replacement callback.

The framed reader retains both original transport branches, not only the modem branch.
Read failure stores error `0x413` for the other transport or `0x41F` for the modem, then stores state four.
The report condition reads the actual subrecord flag and the canonical global log flag.
A successful decoder writes the output size before the identity branches.
A matching client identity can return false instead of advancing the phase.
The original machine branches establish this result, despite the inaccurate decompiler return in the modem path.

The other transport also retains its unexpected-server failure branch and its separate phase setter.
Its genuine state and phase dependencies remain at `0x005CBB90`, `0x005CBBB0`, and `0x005CBBC0`.
The framed reader uses distinct original identity texts at `0x00753A08` and `0x00753A20`.
Their exact extents are twenty-one and twenty-five bytes, including terminators.
The controller reuses the existing canonical texts at `0x007538E0` and `0x007538F8`.

The evidence command `.local/network/tapi-identity-evidence.ps1` covers all 1204 original instruction bytes and their terminal boundaries.
It checks every decoded byte, direct callee, virtual-address operand, switch target, and native-import name.
It checks current Debug objects and the archive for six unique function owners and two unique identity-data owners.
It also checks canonical COFF relocations and the actual compiled identity bytes.
Readable C++ does not claim instruction-byte equivalence with the original machine code.

All three implementation files pass standalone MSVC Win32 compilation with warnings enabled.
The shared Debug archive and both own-source check executables compile and link successfully.
The complete original-span and current-object evidence checks pass.
Runtime gates remain pending at this handoff.
No runtime fixture fabricates the unresolved modem record, frame parser, or dispatch provider.
Native reads, communication services, TAPI calls, windows, sockets, workers, and original binaries remain unexecuted.

## Readable communication frame parser and buffer advance

This batch supplies eight complete networking functions as readable C++.
The networking total is 244, including the existing mixed legacy source.
One additional generic core function supplies the actual byte search, with a separate core count.
Together, these functions close the frame and transport-helper dependencies from the identity receive chain.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005CBF00` | 80 | Discard bytes through an actual buffer pointer and retain the remaining bytes. |
| `0x005CBF50` | 330 | Decode the selected escaped frame and check its original CRC16 residue. |
| `0x005CC0B0` | 231 | Advance the input count and locate complete frames. |
| `0x005CC1A0` | 125 | Select the last complete frame from the actual input buffer. |
| `0x005F7610` | 61 | Calculate the original sixteen-bit CRC from its actual table. |
| `0x005CBB90` | 21 | Store the other transport's state and clear its phase. |
| `0x005CBBB0` | 15 | Store the other transport's phase. |
| `0x005CBBC0` | 11 | Read the other transport's phase. |
| `0x006C7500` (core) | 165 | Search bounded bytes with the original alignment and word-probe branches. |

The eight networking bodies cover 874 original instruction bytes.
The core search covers another 165 bytes, including all private branches and return fragments.
No host `memchr` replaces the original search.
The discard helper calls the existing recovered core move at `0x006C5390`.
The frame helpers retain their register-object and stack-argument contracts through the existing `__fastcall` interface.
The CRC return uses AX, because the original zero-length path leaves the upper EAX bits undefined.

The original input buffer spans `0x400` bytes from the frame pointer.
The observed fields are the used count at `0x400`, payload pointers at `0x404` and `0x408`, and ready byte at `0x40C`.
The byte counters occupy `0x40D` and `0x411`.
The source uses these packed fields without declaring a full native modem extent or a new storage owner.
The ordinary parser fixture supplies only this proven field footprint and bounded input bytes.

The advance helper adds the received count, clears readiness, and locates delimiter byte `0x7E`.
It discards leading noise, clears a delimiter-free buffer, and retains one delimiter from a delimiter-only buffer.
The boundary selector scans all complete frames and stores the last payload range.
An incomplete tail does not replace that selected range.
The decoder later discards bytes up to the closing delimiter, which remains in the buffer.

The decoder first fills the caller's output range with `0xFF`.
It uses escape byte `0x7D` and XOR value `0x20`, as the original instructions establish.
It checks the decoded bytes, including their two checksum bytes, against CRC residue `0xF0B8`.
Success copies the payload without those checksum bytes.
Invalid CRC, short frames, output-capacity failure, and a full decoded work buffer return zero and clear the output size.
The decoder consumes a selected frame even after these failures.

A trailing escape does not automatically reject an otherwise valid decoded checksum.
The original branch stops decoding that escape before the checksum check.
The source retains this behavior rather than adding a new packet rule.
The advance and decode helpers do not validate arbitrary stored pointer ranges or appended capacity.
An empty used range with a delimiter in the first buffer byte can reach the original unsafe discard calculation.
The fixture does not run invalid pointer ranges, buffer overflow, or that unsafe case.

The CRC16 table occupies 512 original read-only bytes at `0x006F8B90`.
The source retains all 256 original words, rather than generating a guessed replacement table.
The core search retains the original low-byte argument conversion, alignment reads, word probe, and first-match return.
Volatile byte and aligned word reads preserve the original candidate-word read count under optimization.
Its declaration remains in the canonical core string header.
It reads no input for a zero byte count.
It uses no native import or replacement provider.

The ordinary frame check covers fixed valid CRC vectors, escaped payload and checksum bytes, corruption, and output-capacity failure.
It also covers fragmented input, empty payload, short frames, trailing escapes, noise, repeated delimiters, and last-complete-frame selection.
It checks output guards and the actual retained-buffer and byte-counter results.
The search check covers all byte values across four alignments and bounded counts.
The existing state check also covers the three actual transport helpers with complete record comparisons and state restoration.
Neither check supplies a callback, dispatch table, native handle, worker, or communication provider.

The evidence command `.local/network/comm-frame-evidence.ps1` covers all nine decoded spans and their 1039 original instruction bytes.
It checks all direct targets, original address operands, stack cleanup, current Debug definition owners, and canonical relocations.
It also checks the actual compiled CRC table against all 512 original bytes.
Readable C++ does not claim instruction-byte equivalence with the original machine code.
Standalone MSVC Win32 compilation passes with warnings enabled.
The shared Debug archive builds successfully, and complete current-object evidence checks pass.
The optimized standalone search object retains both the original probe-word read and the conditional candidate-word reread.
The shared Debug behavior checks, original-DLL import gates, and six linked SafeSEH checks pass.
Native communication, malformed storage, and unchecked counter or pointer overflow remain unexecuted.

## Readable actual modem pool producer and event lifetime

This batch supplies three complete original networking functions as readable C++.
The networking total is 247, including the existing mixed legacy source.
The actual modem pool is separate from the forty-two-slot socket pool.
The source now owns the proven modem storage instead of assuming that the smaller socket record fits.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005CA1A0` | 67 | Acquire an available actual modem object without reserving it. |
| `0x005C8990` | 303 | Create its event and initialize the original record and dispatch fields. |
| `0x005C8AC0` | 47 | Clear occupation and release the actual event handle. |

The original allocator scans four records at `0x00F54908`, each with a `0xB02` stride.
Their full storage extent is `0x2C08` bytes, ending at `0x00F57510`.
The four common twelve-byte objects occupy 48 bytes at `0x00F57568`, ending at `0x00F57598`.
The adjacent discovery flag at `0x00F57598` is not part of that owner.
PE section evidence establishes zero startup values for both storage owners.
The relocated source retains both exact extents and the original packed stride.

The allocator selects the first record with a zero occupation byte at offset eight.
It stores that record's pointer in the corresponding object's data field, then returns the object.
It does not change occupation, state, dispatch, or any record byte.
Repeated acquisition can return the same object until the original producer marks it occupied.
All occupied records return a null object.

The constructor first compares the configuration's device word with the actual TAPI device count.
An invalid device returns zero without changing the caller's output pointer.
For a valid device, it clears that pointer before acquisition.
It calls the original `CreateEventA` contract with manual reset, false initial state, and no event name.
The event handle goes into the acquired record at `0xC1` before the failure branch.
Event failure returns zero without occupation, additional initialization, or rollback of the allocator's pointer write.

Successful creation preserves every original selected store and buffer fill.
It writes the device at `0x5D`, protocol words `0x44`, occupation, the modem subrecord selector, and the observed state flags.
The common object's tag word becomes four and its dispatch pointer selects the actual table at `0x00753928`.
The original sixty-byte configuration copy goes into offset `0x21` through forward DWORD reads and writes.
The source does not add configuration validation, clear the entire record, or initialize untouched handle fields.
It returns the acquired object only after those stores.

The outgoing frame buffer starts at `0xC5`, while its used count occupies `0x4C5`.
The initializer retains its original DWORD stores through `0x4D9`, including the bytes between that frame object and the incoming buffer.
The incoming frame buffer starts at `0x4DD`, with its used count at `0x8DD`.
Its ready byte and counters occupy `0x8E9`, `0x8EA`, and `0x8EE`.
The initializer leaves its payload pointers at `0x8E1` and `0x8E5` untouched.
Both buffers receive the original `0xFF` fill over exactly `0x400` bytes.

The incoming parser's observed field footprint ends at `0x8F2`, which is the identity buffer's original start.
That identity buffer spans `0x200` bytes through `0xAF2`.
The original sixteen-byte protocol header then occupies `0xAF2` through the record's `0xB02` end.
These boundaries come from the producer stride and the existing original field and capacity instructions.
The source keeps the record as raw bytes rather than inventing a modem class layout.

The destructor clears occupation and the line handle before the native close.
It calls `CloseHandle` even for a null event and ignores the native result, as the original does.
It then clears the stored event handle.
It does not clear the record, dispatch, common tag, call handle, or communication handle.
The existing native-handle and TAPI teardown functions remain separate parts of the original lifetime graph.

The actual dispatch table contains twenty pointer words over eighty original bytes.
Each relocated slot names its genuine original function, including the recovered shutdown, release, receive, and service functions.
Fourteen targets remain genuine forward declarations, including native setup, header operations, and send/readiness adapters.
The source supplies no substitute callback, callable stub, or fabricated transport table.
The two destructor tail adapters at `0x005C88F0` and `0x005C8980` remain outside this three-body count.

The evidence command `.local/network/tapi-pool-evidence.ps1` covers all 417 decoded original instruction bytes and their return boundaries.
It checks every original address operand, both original BSS extents, native IAT identities, and all twenty original table targets.
It also checks six unique definition owners, canonical references, BSS allocation extents, and all table relocations in each build configuration.
The event APIs retain their original `kernel32.dll` providers and sixteen-byte and four-byte `__stdcall` contracts.
Readable C++ does not claim instruction-byte equivalence with the original machine code.

The pure allocator check saves and restores all four actual records and objects.
It covers exhaustion, each available slot, unchanged record bytes, exact data-pointer writes, and repeated acquisition without implicit occupation.
It calls no constructor, dispatch entry, destructor, TAPI function, or native event API.
Standalone MSVC Win32 compilation and the complete current-object evidence checks pass.
The shared Debug and Release archives, allocator behavior check, original-DLL import gate, and six-handler SafeSEH checks pass.
Native creation, destruction, setup, communication services, windows, sockets, workers, and original binaries remain unexecuted.

## Readable modem send, readiness, and frame encoding

This batch supplies six complete original networking functions as readable C++.
The networking total is 253, including the existing mixed legacy source.
Four more genuine targets in the actual modem dispatch table now have complete bodies.
The encoder and native writer close their direct source dependencies without a substitute communication provider.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C8D90` | 25 | Poll actual completion and read the current readiness byte. |
| `0x005C8DB0` | 35 | Send the original identity buffer through its communication subrecord. |
| `0x005CB390` | 346 | Encode and write a frame through the actual native event and handle. |
| `0x005CBE30` | 194 | Encode payload and checksum bytes into the original bounded frame buffer. |
| `0x005C9C40` | 13 | Return the original shared send buffer. |
| `0x005C9C50` | 13 | Return the same original receive buffer. |

Both buffer getters return the actual modem record plus `0x8F2`.
The send adapter passes that buffer and the communication subrecord at `0xA5` to the original writer interface.
The readiness method first calls the actual completion poll, then reads the current record's byte at `0xAB`.
Native completion success and pending branches produce its original boolean values zero and one.
No fixture installs a replacement dispatch table, callback, event, or native handle.

The encoder clears its stored byte count and fills the original `0x400`-byte output buffer with `0xFF`.
It uses the existing recovered CRC16 with seed `0xFFFF`, then complements the low sixteen bits.
It writes delimiter `0x7E`, escapes payload bytes `0x7E` and `0x7D`, and escapes either checksum byte when necessary.
The two checksum bytes retain their original low-byte-first order.
Success writes the closing delimiter and stores the encoded count.
Failure retains the partial output bytes and leaves the encoded count zero.

The original final-space condition reserves five bytes even when fewer checksum bytes need escaping.
The source retains this conservative condition instead of widening the original capacity.
For zero payload bytes, the original CRC returns the seed in AX.
The encoder therefore writes checksum bytes `00 00`, not a different empty-frame rule.
Stored input ranges and lengths retain their original caller contracts without new pointer validation.

The writer preserves the original identity comparisons, including the third comparison whose result does not select a branch.
Those actual text functions retain their real locale side effects.
It stores the zero-extended payload word at offset two in the original DWORD at `0x00F5A224` before encoding.
An encoder failure clears only the pending byte at subrecord offset seven.
It does not call a native API or change the completion byte on that branch.

After encoding, the writer captures the event at subrecord offset `0x1C` and clears four original overlapped words in their original order.
It preserves the separate overlapped event word at `0x18`.
It calls the actual `ResetEvent`, ignores its result, and stores the encoded byte count at `0x00F5A210`.
The actual `WriteFile` call uses the stored handle, encoded buffer, encoded count, and existing overlapped structure.
Its local transfer-count word retains the original initial payload-pointer bits before the native output write.
The source does not invent retries, synchronous waits, short-write checks, or event ownership.

A successful write stores completion one and pending zero.
Error `IO_PENDING` stores completion zero and pending one, then returns success for the asynchronous operation.
Other write errors retain completion and pending bytes while they set the original transport error and state four.
The other transport uses error `0x413`, while the modem uses `0x41F`.
The original conditional report reads the actual subrecord flag and the canonical global log flag after the state store.

The two diagnostic DWORD owners have exact four-byte zero startup extents at `0x00F5A210` and `0x00F5A224`.
The writer reuses the actual client and server texts at `0x00753A20` and `0x00753A08`.
Its separate seventeen-byte `Not an ID string` text remains at `0x00753A3C`, including its terminator.
Native IAT evidence establishes `kernel32.dll` providers for `ResetEvent`, `WriteFile`, and `GetLastError`.
Their current COFF references retain the original four-byte, twenty-byte, and zero-byte `__stdcall` argument contracts.

The existing frame check compares encoded bytes with fixed original-format vectors and then calls the real parser.
It covers empty payloads, escaped payload and checksum bytes, a large valid frame, final-space failure, and escaped-buffer exhaustion.
Guard bytes cover the full encoder buffer and its stored count.
The actual modem-pool check covers both buffer pointers and only the completion poll's non-native branches.
It covers pending zero and the original `0x103` internal-status guard with completion zero and one.
It compares complete records and restores all actual pool state.

The unchanged completion adapter at `0x005C8DE0` now occupies its own source file, without an additional body count.
This source split lets the readiness check call the genuine poll without pulling unrelated report and TAPI service objects.
The archive still contains those original service bodies and native dependencies.
Ten original modem-table targets remain genuine dependencies, including header negotiation, metadata, and native connection setup.
No native readiness completion, event reset, write, or transport failure path runs in these checks.

The evidence command `.local/network/tapi-send-evidence.ps1` covers all 626 decoded original instruction bytes and thirteen direct callee targets.
It checks original address operands, encoder stack cleanup, CRC seed and zero-length return instructions, native IAT names, and provider modules.
It also checks current Debug and Release definition owners, nineteen canonical references, four actual dispatch slots, and original data extents.
The earlier lifecycle owner proof also tracks the unchanged completion adapter's new source owner.
Standalone MSVC Win32 compilation and both primary-object proofs pass.
The shared Debug and Release archives, encoder and actual-pool checks, original-DLL import gate, and six-handler SafeSEH checks pass.
All native communication paths remain unexecuted.

## Readable modem configuration and header negotiation

This batch supplies eight complete original networking functions as readable C++.
The networking total is 261, including the existing mixed legacy source.
The two actual configuration producers and six dispatch methods form the original header negotiation chain.
Four genuine targets remain in the modem table: its two float parameters, progress predicate, and native setup method.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C8870` | 128 | Create a client and initialize its direction-dependent header. |
| `0x005C8900` | 127 | Create a server and initialize the opposite header mapping. |
| `0x005C9B00` | 19 | Read the low sixteen bits of the send-capacity DWORD. |
| `0x005C9B20` | 17 | Read and zero-extend the receive-size word. |
| `0x005C9B40` | 17 | Read the send-interval nibble. |
| `0x005C9B60` | 22 | Read the receive-interval nibble. |
| `0x005C9B80` | 40 | Export the header through four ordered DWORD copies. |
| `0x005C9BB0` | 144 | Negotiate the original interval and capacity fields from a peer header. |

Both factories call the genuine recovered constructor and return its failure value without additional writes.
Success sets the actual role byte at `0xA6`, then calls the existing packet-count helper with `0x11`.
The client writes zero to the role byte, while the server retains the successful return byte one.
Both preserve the resulting low header byte, set its high byte to `0x22`, and store `0x2222` in the next word.
The source retains the original header-write order and does not clear the rest of the record.

The client copies the record's word at `0x1D` into header offsets four and eight.
It copies the word at `0x19` into offsets six and ten.
The server uses the opposite mapping for those four fields.
Both factories store `0x200` in header offsets twelve and fourteen.
Their native constructor and event paths remain unexecuted.
No fixture installs a substitute constructor or callable table target.

The actual sixteen-byte header starts at record offset `0xAF2` and ends at the proven `0xB02` record boundary.
The send-capacity getter retains the original four-byte read at `0xAF6`, then masks its low word.
The receive-size getter retains the original two-byte read at `0xAF8`.
The interval getters use the low nibble at `0xAF3` and the high nibble of the word at `0xAF2`.
No new data owner, record class, or header extent replaces the actual modem pool.

The negotiator takes the requested interval from bits four through seven of the peer word at offset two.
It compares that value with the current interval and the minimum nibble at `0xAF5`.
A different value that meets the minimum replaces only bits eight through eleven of the local header's first word.
The other twelve bits remain unchanged.
The original unsigned lower-bound branch and masks establish this rule.

The requested capacity comes from the peer word at offset ten.
The negotiator compares it with the current low word at `0xAF6` and the maximum low word at `0xAFE`.
A different value that does not exceed the maximum replaces only the word at `0xAF6`.
The original `JA` branch establishes an unsigned upper bound, including values with bit fifteen set.
Capacity negotiation remains independent of the interval branch.
The source adds no minimum capacity, peer-length validation, clamping, or new protocol rule.

The header writer alternates each original DWORD read with its corresponding output write at offsets zero, four, eight, and twelve.
It does not stage all sixteen bytes or replace the original forward-copy behavior with an overlapping move.
The caller retains the original output-capacity contract.
The pure check covers normal export with guard bytes and a bounded overlap inside the actual complete pool allocation.
The overlap includes the next record's first word, writes zero there, and restores all pool state afterward.

The existing actual-pool check covers 315 interval and capacity combinations through the real record methods.
The cases include equality, minimum rejection, unsigned high-bit capacities, zero capacity, and maximum acceptance or rejection.
Complete record comparisons establish that only the original fields change.
Getter checks cover the original widths and masks.
The fixture calls no factory, constructor, dispatch callback, TAPI provider, native event API, or communication service.

The evidence command `.local/network/tapi-header-evidence.ps1` covers all 514 original instruction bytes and four direct factory calls.
It checks complete return boundaries, original address operands, direction-dependent word mappings, nibble bounds, unsigned capacity branches, and ordered header copies.
It also checks eight unique current archive definitions, canonical constructor and packet-count references, and six actual modem-table slots.
The existing pool proof retains the actual storage, table, and native event-provider evidence.
Standalone MSVC Win32 compilation and the primary Debug and Release object proofs pass.
The shared Debug checks, original-DLL import gates, linked SafeSEH gate, and Release archive pass.

## Readable modem metadata and native connection entry

This batch supplies four complete original networking functions as readable C++.
The networking total is 265, including the existing mixed legacy source.
All twenty original modem dispatch methods now have genuine function definitions.
Their native dependencies do not yet form a complete runnable graph.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C9AA0` | 7 | Return the original sixty-valued float parameter. |
| `0x005C9AB0` | 7 | Return the original ten-valued float parameter. |
| `0x005C9AC0` | 35 | Read the original direction, state, and phase predicate. |
| `0x005C8B20` | 310 | Enter native modem setup and retain the original success and failure branches. |

The two float owners occupy original addresses `0x006F796C` and `0x006F7970`.
Their four-byte representations are `0x42700000` and `0x41200000`.
The compiler retains their readonly storage and x87 return loads.
These owners contain eight original data bytes, not additional recovered functions.

The progress predicate returns false only for nonzero direction, state one, and phase zero.
It reads the direction byte at `0xA6` before the state DWORD and phase DWORD.
Short-circuit conditions retain that read order.
The existing actual-pool fixture covers thirty-six combinations and restores the complete pool afterward.
The fixture checks both float values and compares complete records and objects after each predicate call.
It installs no provider, callback, dispatch substitute, or native handle.

The connection entry first sets state one through the actual recovered setter.
It reads a device index at `0x5D` and computes the original wrapped `0xC0` stride.
The genuine device-storage base remains an unsized external declaration at `0x00F54300`.
Its full extent remains unresolved, so this batch supplies no inferred or clipped storage array.
The original device fields at offsets zero and `0xBC` supply the line identifier and API version.

The native `lineOpen` call retains all nine original arguments and its zero-only success condition.
Success sets the line flag before the native status-message request.
A failed status-message request closes the captured line and clears the captured record's line handle and flag.
Other setup failures retain the original dependencies and do not add cleanup that the original branch omits.

The entry then retains the line-availability check, communication-handle lookup, and native communication configuration.
Client success requires the genuine dial method to return one.
A failed dial calls the genuine configuration-restore method before the common failure path.
Server success skips dialing and reports only when the actual log flag is nonzero.
Client success retains the original unconditional success report.

Failure retains the conditional report, error store, state-four transition, and terminal-byte store in that order.
The source reloads the actual record pointer at the original call boundaries.
The five communication helpers remain genuine unresolved declarations, without host replacements.
The dynamic `lineOpen` and `lineSetStatusMessages` wrappers also remain genuine unresolved dependencies.
Their original caches, function-name bytes, and stack cleanup establish their native identities and argument counts.

The local exports are `.local/network/tapi-frontier`.
The evidence command is `.local/network/tapi-frontier/check.ps1` with `-ObjectRoot` for the selected build configuration.
It covers all 359 raw instruction bytes, thirteen direct calls, complete return boundaries, and original address operands.
It also checks four actual table slots, current unique archive owners, canonical references, and both readonly float representations.
The native connection entry receives no fixture call.
The current primary Debug and Release object proofs pass.
The shared Debug checks, original-DLL import gates, six linked SafeSEH entries, and Release archive pass.
Original binaries, TAPI calls, modem setup, sockets, windows, and workers remain unexecuted.

## Readable native modem setup dependencies

This batch supplies six complete original functions as readable C++ with small native stack-probe entries.
The networking total is 271, including the existing mixed legacy source.
The native graph still has unresolved device storage and TAPI wrappers.
No replacement provider or device array makes this graph appear runnable.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C9C60` | 125 | Request the actual communication handle through `lineGetID`. |
| `0x005C9CE0` | 104 | Read address availability through `lineGetAddressStatus`. |
| `0x005C9D50` | 356 | Save and change the actual native communication configuration. |
| `0x005C9EC0` | 148 | Restore the original saved configuration fields. |
| `0x005C8C60` | 146 | Create the actual outgoing call through `lineMakeCall`. |
| `0x005C9F60` | 266 | Change the original DCB fields and retain partial writes on failure. |

The five native entries call the actual recovered stack probe at `0x006C5AF0`.
Their original allocation sizes are `0x1000`, `0x1000`, `0x100C`, `0x1004`, and `0x1000`.
The configuration and dial entries retain eight-byte stack alignment.
Private C++ bodies supply their readable control flow and add no recovered-function count.
No host stack probe, heap buffer, substitute TAPI provider, or native-path fixture replaces these entries.

The handle request uses the original fifteen-byte communication-class owner at `0x007539F8`.
Its bytes are `comm/datamodem` plus the terminating zero.
Success reads the returned VARSTRING offset, then stores the DWORD handle at record offset `0xA7`.
The address helper returns false only for a successful request with mask `0x02` set at result offset `0x1C`.
Native errors return true without an additional record change.

The configuration helper requires native success and provider subtype six.
It saves all seven DCB DWORDs and the provider DWORD before the actual DCB updater.
The provider DWORD uses the returned provider offset plus `0x20`.
The original flag mapping and separate writes remain unchanged.
Both configuration paths pass the size returned by `GetCommConfig` to `SetCommConfig`.

Failed `SetCommConfig` rejects setup only when the genuine Windows-version helper returns less than three.
Accepted setup stores the original stop-bit and parity predicates at record offsets `0x11` and `0x15`.
Restore copies the seven saved DCB DWORDs and writes the saved provider DWORD at fixed buffer offset `0x50`.
This fixed restore offset differs from the variable configuration offset in the original instructions.
The source retains this difference without a corrective interpretation.

The dial helper retains the original 4096-byte call-parameter buffer and eight DWORD writes.
It passes the actual line handle, call-handle output, destination bytes, zero country code, and parameter pointer.
A nonnegative native return produces success one.
The helper does not wait for asynchronous completion or add a new cleanup branch.

The DCB updater always stores byte size eight before baud validation.
Nine accepted input rates all select the original output rate `0x9600`.
Flow, parity, and stop-bit validation retain their original masks, mappings, and preceding partial stores.
The pure fixture covers 1,980 combinations, three initial flag patterns, complete guarded records, and unchanged input bytes.
It calls only the genuine DCB updater with ordinary independent buffers.
It supplies no native handle, record pool, callback, or provider.

The private exports are `.local/network/tapi-setup` and the existing `.local/network/tapi-frontier`.
The evidence command is `.local/network/tapi-setup/check.ps1` with `-ObjectRoot` for the selected build configuration.
It covers all 1,145 original instruction bytes, ten direct calls, complete return boundaries, and original address operands.
It checks the actual TAPI wrapper caches, function-name bytes, and native stack cleanup.
It also checks the original `KERNEL32.dll` import identities, current canonical references, five probe entries, and the readonly class owner.
The current primary Debug and Release builds and static object proofs pass.
The shared Debug checks pass after the original-DLL import gates.
Original binaries and all five native setup paths remain unexecuted.

## Readable TAPI connection and dialing wrappers

This batch closes four actual dynamic dependencies of the native modem setup chain.
The networking total is 275, including the existing mixed legacy source.
Device storage and its startup producer remain unresolved.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x006C1321` | 90 | Resolve and call the original nine-argument `lineOpen` provider. |
| `0x006C1FE1` | 71 | Resolve and call the original three-argument `lineSetStatusMessages` provider. |
| `0x006BFFD4` | 71 | Resolve and call the original three-argument `lineGetAddressStatus` provider. |
| `0x006C10C8` | 78 | Resolve and call the original five-argument `lineMakeCall` provider. |

All four bodies use the canonical loader at `0x006BF2E8`.
A zero cache requests the original export name.
A lookup failure stores the original minus-one sentinel and returns the loader error unchanged.
A cached sentinel returns `0x80000049`, without a loader or provider call.
A valid cache receives every original argument through its actual `__stdcall` interface.
The source adds no direct TAPI import or substitute provider.

The actual four cache words start at `0x00F9DBC8`, `0x00F9DC78`, `0x00F9DAB8`, and `0x00F9DBA8`.
Each cache owns four original zero bytes.
The exact export names start at `0x006FF05C`, `0x006FF3C0`, `0x006FEB38`, and `0x006FEFC0`.
Their complete null-terminated extents total 65 readonly bytes.
The source owns these data values once and reuses the existing setup declarations.

The existing cached-failure check covers all four new sentinel branches.
It saves and restores the actual cache values and leaves the native last error unchanged.
It supplies no callable address, native handle, device record, or replacement provider.
It loads no module and runs no native TAPI function.

The evidence command is `.local/network/tapi-setup-apis/check.ps1`.
It checks all 310 raw instruction bytes, four actual loader calls, every original address operand, and all eight complete data owners.
It also checks original and compiled argument cleanup, unique archive ownership, canonical dependency references, and readonly name bytes.
The local and primary Debug and Release objects pass these static checks.
Release retains the real provider arguments through a tail jump and preserves cleanup on both failure branches.
The shared Debug checks and original-DLL import gates pass, including all four restored sentinel-cache cases.
Native TAPI calls, modem setup, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI device enumeration and capabilities

This batch adds thirteen actual bodies and 1,656 original instruction bytes.
The networking total is 288, including the existing mixed legacy source.
The source now connects the native capability producer to enumeration and the existing modem setup chain.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005C87D0` | 116 | Enumerate hardware devices and retain only accepted capability records. |
| `0x005C8850` | 23 | Reset the accepted count and readiness flag unless TAPI is disabled. |
| `0x005CA230` | 20 | Read the accepted count and apply the original disabled mask. |
| `0x005CA250` | 49 | Copy sixteen words from the selected device name. |
| `0x005CA290` | 49 | Copy thirty words from the selected device configuration. |
| `0x005C9340` | 672 | Negotiate the version, inspect capabilities, open the communication handle, and build the actual configuration. |
| `0x005CA2D0` | 174 | Write the supported rates and original default rates. |
| `0x005CA380` | 94 | Write the supported and selected flow-control values. |
| `0x005CA3E0` | 144 | Write the supported and selected parity values. |
| `0x005CA470` | 100 | Write the supported and selected stop-bit values. |
| `0x005CA4E0` | 56 | Write the original provider flags and clear the last configuration word. |
| `0x006C127F` | 81 | Resolve and call the actual six-argument `lineNegotiateAPIVersion` provider. |
| `0x006C0694` | 78 | Resolve and call the actual five-argument `lineGetDevCaps` provider. |

The hardware count comes from the original TAPI initializer.
The producer uses a `0xC0` stride and increments the accepted count only after a return value of one.
It reloads the hardware count after each native query.
It retains the original zero first-slot register and reloads the accepted count only between iterations.
After enumeration, it clears the four real modem occupation bytes and sets the readiness byte.

The producer contains no capacity check.
The complete device-storage extent at `0x00F54300` remains unresolved, so the source retains its genuine unsized external declaration.
The nearby operand `0x00F54900` belongs to a float initializer, not an array boundary or device constructor.
The source defines no inferred eight-record array, replacement allocation, or substitute provider.

The query keeps the original aligned `0x307C` stack probe.
A small native entry supplies the readable C++ body with the actual scratch regions.
The three native buffers each occupy `0x1000` bytes.
The local DCB, extension identifier, and name remain partially uninitialized until their original providers write them.
The extension identifier starts at frame offset `0x2C`, before the name at `0x3C`.
The result, native line output, and saved communication handle retain frame offsets `0x04`, `0x08`, and `0x0C`.
The query writes the device identifier before negotiation and preserves all exact-zero TAPI success checks.

The query requires the original capability bits at offsets `0x34`, `0x3C`, and `0xEC`.
It reads the actual string-format word at capability offset `0x28`.
It uses the genuine line-open, device-ID, line-close, Windows-version, and parameter-builder functions.
It accepts provider subtype six or Windows version three or later before it requests the native DCB.
The name copy accepts string format one, limits the original length to 63, and preserves the forward copy order.
It closes the native communication handle and line on their original branches.
The source adds no bounds checks or initialization that changes the original native contract.

The five builders write the actual thirty-word configuration at device offset `0x44`.
They retain unused words, partial lists, defaults, unknown-selection zeros, and the original provider-bit mapping.
The rate builder still writes 38,400 as its first rate even when the reported maximum is smaller.
The parity and stop-bit builders preserve their original selected-value mappings.
The flow-control and flag builders receive the provider subrecord at native property offset `0x3C`.
Ordered volatile output accesses preserve the observed read and write sequence.

The new readiness byte starts at `0x00F57598`, and the accepted-count word starts at `0x00F575A4`.
The two actual cache words start at `0x00F9DBC0` and `0x00F9DB18`.
The full export names start at `0x006FF02C` and `0x006FED30`.
The distinct class text at `0x007539D4` contains `comm/datamodem` and its terminating zero.
These seven complete owners total 67 bytes and have one definition each.

The parameter check supplies ordinary independent scratch buffers and one guarded thirty-word configuration.
It covers rate boundaries, untouched list slots, all selected parity and stop-bit bytes, and provider-flag combinations.
The existing cached-failure check also covers both new wrapper sentinels and restores the real cache words.
Neither check supplies a callable replacement provider, native handle, device pool, or fake native record.

The private complete exports are in `.local/network/tapi-devices`.
The evidence command is `.local/network/tapi-devices/check.ps1` with `-ObjectRoot` for the selected configuration.
It checks complete raw instruction spans, seventeen direct calls, original address operands, typed current owners, and all 67 data bytes.
It also checks genuine dependencies, original and current native cleanup, SDK import identities, the stack probe, and the unresolved storage declaration.
The primary Debug and Release archive builds and current-object evidence commands pass.
The shared Debug checks pass after the original-DLL import gate, including the parameter fixture and both new cached-failure branches.
Native TAPI calls, hardware setup, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI static timing, record, and profile startup

This batch adds nine actual bodies and 258 original instruction bytes.
The networking total is 297, including the existing mixed legacy source.
Five pure tail-jump entries add 25 bytes of glue but receive no recovered-body count.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005C8590` | 19 | Divide the actual phase numerator by its denominator and store the float result. |
| `0x005C85C0` | 19 | Store the reciprocal of the phase scale. |
| `0x005C85F0` | 19 | Divide the actual frame numerator by its denominator and store the float result. |
| `0x005C8620` | 19 | Store the reciprocal of the frame scale. |
| `0x005C8650` | 83 | Initialize the two actual buffers and selected fields in all four modem records. |
| `0x005C86C0` | 67 | Construct the actual assumed-rate profile and set its destination, defaults, and table. |
| `0x005C86B0` | 10 | Initialize the profile and return its exit-registration result. |
| `0x005C8710` | 12 | Register the actual profile destructor and return the original registration result. |
| `0x005C8720` | 10 | Destroy the actual native profile through its existing RTS boundary. |

The five uncounted tail-jump entries start at `0x005C8580`, `0x005C85B0`, `0x005C85E0`, `0x005C8610`, and `0x005C8640`.
Each entry calls its genuine initializer through readable C++ glue.
The four small arithmetic kernels retain their actual x87 load, divide, and float-store operations.
They do not use host division, replacement constants, or SSE arithmetic.

The phase numerator at `0x006E97D4` has bits `0x48FFFFE0`, and its denominator at `0x006F7964` has bits `0x43960000`.
The frame numerator at `0x006E97DC` has bits `0x43FF8000`, and its denominator at `0x006F7968` has bits `0x40490FDB`.
Both reciprocals reuse the existing canonical one at `0x006E97D8`.
The four mutable results start at `0x00F57514`, `0x00F542F8`, `0x00F57510`, and `0x00F54900`.
The last result is a separate float, not evidence for the unresolved device-storage extent.

The record initializer reuses the proven four-record modem pool at `0x00F54908`.
It first clears the word at `0x4C5`, then fills the `0x400` bytes at `0xC5` with minus-one words.
It clears the word at `0x8DD` and the byte at `0x8E9` before it fills the second buffer at `0x4DD`.
It then clears the word at `0x8EE` before the word at `0x8EA`.
Ordered volatile accesses retain those original widths and the partial untouched record contents.
The source adds no substitute record pool or native field initialization.

The actual assumed-rate profile starts at `0x00F57538` and owns 46 original zero bytes.
The existing packed `SeriesIntegerProfile` supplies its complete base and three derived fields.
The initializer retains the original constructor arguments and writes the actual rate destination at offset `0x22`.
It writes the captured default and current values at offsets `0x26` and `0x2A` before it replaces the table pointer.
It reuses the existing complete thirteen-slot integer table at `0x006EC710`.

The constructor at `0x005CFD02` remains a genuine typed unresolved import boundary.
The original import names the six-argument native `ProfileValue` constructor in `rts.dll`.
The source does not redirect that boundary to a different constructor or count a new constructor body.
The destructor reuses `SeriesProfileValue::destroy_005CFCD2`, and exit registration reuses the actual CRT function at `0x006C4F40`.

The complete description at `0x0075397C` occupies 34 bytes, including its terminating zero.
The key at `0x007539A0` occupies 25 bytes, and the section at `0x007539BC` occupies 15 bytes.
The twelve new full data owners total 152 bytes.
Four constants are readonly, four result floats and the profile are writable, and the three texts are readonly.

The focused check snapshots and restores the real modem pool and all four timing results.
It inspects every byte after the initializer, including untouched fields and buffer endpoints.
It saves and restores all 108 x87 state bytes and compares the timing results with four literal bit patterns.
It supplies no native profile, callable replacement provider, window, handle, or device-storage model.
Native profile construction and exit registration remain unexecuted.

The private complete exports are in `.local/network/tapi-static-startup`.
The evidence command is `.local/network/tapi-static-startup/check.ps1` with `-ObjectRoot` for the selected configuration.
It checks all 283 original code and glue bytes, three direct calls, current typed owners, and all 152 data bytes.
It also checks the exact 76 x87 opcode bytes, twelve actual operand relocations, the native constructor identity, and all thirteen canonical profile-table targets.
Debug uses its existing compiler-generated initializer, with thirteen exact table-store addends and full 52-byte storage.
Release uses thirteen direct data relocations to the same actual targets.
The primary Debug and Release archive builds and complete current-object proofs pass.
The shared Debug checks pass after the original-DLL import gate, including the restored pool and x87-state fixture.
Native TAPI calls, profile construction, hardware setup, windows, sockets, workers, and original binaries remain unexecuted.

## Readable native discovery ticks and address decoding

This batch adds six actual bodies and 1,851 original instruction bytes.
The networking total is 303, including the existing mixed legacy source.
Both previously unresolved discovery ticks now have actual function definitions.
Native discovery startup and hardware behavior remain incomplete.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CCB40` | 910 | Send queued replies, broadcast server data, and process native ping requests. |
| `0x005CCED0` | 806 | Receive native datagrams and preserve all four discovery packet branches. |
| `0x005CC7B0` | 6 | Return the original enabled byte without Boolean normalization. |
| `0x005CC7C0` | 7 | Return the actual mutable interval through the x87 register. |
| `0x005CC7E0` | 6 | Return the original signed socket count. |
| `0x005C6C20` | 116 | Decode an IPv4 or IPX address through two separate output pointers. |

The send tick retains both enabled checks and the native request-queue discard branch.
Its eight-entry reply queue uses the original packed 27-byte records.
It retains the seven-byte ping reply and the actual server-payload length.
A successful server reply adds the current shared payload length after the native send returns.
The queued server branch reads its send length once before the original greater-than-one condition.

After the replies, the tick clears their count and applies the original signed 256-byte threshold.
Its countdown decreases with DWORD wraparound.
The broadcast path preserves the target flag, both address families, and the original broadcast-disable byte.
It retains the actual task-rate call, x87 integer load, interval call, multiply, and native float-to-integer conversion.
The other path reads actual 34-byte queue records and retains the original source-address matching and seven-byte ping layout.

The receive tick retains nonblocking native polling, the 256-byte receive capacity, and the signed positive-result condition.
The dispatch reads the original DWORD and masks its low byte.
The complete original five-target table and 36-byte index table establish `P`, `S`, `p`, `s`, and default branches.
Both request branches retain the signed eight-entry limit and their different count-store positions.
The source adds no negative-count guard, payload clamp, or replacement network provider.

Ping reception retains the 10-bit timestamp difference and original intermediate float rounding.
A small x87 section performs the integer load, float store, integer rate load, reverse divide, and final float store.
The resulting actual queue item occupies 22 bytes.
Server reception retains two separate decoded addresses, the payload length, and the native queue-capacity condition.
Its three native writes retain their original counts: 32 address bytes, four length bytes, and the payload bytes.

The decoder at `0x005C6C20` differs from the existing decoder at `0x005C84B0`.
It has separate address and port output pointers and no null-input guard.
IPv4 writes only the type and four address bytes, so the remaining six address bytes retain their previous contents.
IPX writes all fourteen address bytes.
An unsupported address family writes neither output.
The source retains the original native conversion calls and the observed read and write order.

The twenty new data owners contain 1,024 original bytes.
Nineteen owners contain original zero data, and the writable interval at `0x00753B54` starts with bits `0x40800000`.
The two socket producers at `0x005CC7F0` and `0x005CC870` prove the complete eight-record, twenty-byte socket table.
The receive tick proves the complete eight-record reply queue and its 27-byte stride.
The actual queue initializer at RTS address `0x10012BF0` writes exactly five DWORD fields.
The producer at `0x005CC630` supplies the three actual descriptors and queue item widths of 34, 22, and one byte.

The source defines the actual descriptors, buffers, flags, counters, and native addresses once.
It supplies no replacement queue implementation or fabricated initialized queue state.
The unresolved TAPI device-storage declaration remains unsized and unchanged.
The nearby timing float supplies no device-storage bound.

The focused metadata check uses ordinary guarded buffers and the three real getter owners.
It covers raw enabled bytes, a negative socket count, the interval, both address families, and an unsupported family.
It retains the unused IPv4 output bytes and guard bytes.
It restores all changed owners, the native last error, and the complete x87 state.
It runs no tick, native queue, discovery startup, callback, socket, or hardware operation.

The private exports and evidence command are in `.local/network/discovery-ticks`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 1,851 raw instruction bytes, 53 direct calls, complete return boundaries, and every original address operand.
It also checks all twenty complete current owners, original table mappings, real provider identities, canonical dependencies, and x87 operations.
The three supporting producer exports and native descriptor proof receive no additional recovered-body count.
The current primary Debug and Release object and archive proofs pass.
The shared Debug recovery and pixel checks pass after both original-DLL import gates and the six-handler SafeSEH gate.
These checks include the metadata fixture and its restored real getter owners.
Discovery ticks, native queues, hardware operations, and original binaries remain unexecuted.

## Readable discovery startup, socket producers, and cleanup

This batch adds seven actual bodies and 908 original instruction bytes.
The networking total is 310, including the existing mixed legacy source.
The three startup producers previously supplied evidence only and received no earlier recovered-body count.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CC630` | 340 | Apply native startup guards, build both broadcast addresses, and initialize the three actual queues. |
| `0x005CC7F0` | 125 | Fill an available IPv4 record and create its actual native socket. |
| `0x005CC870` | 138 | Fill an available IPX record and create its actual native socket. |
| `0x005CC940` | 213 | Create, configure, and bind the native socket, with the original failure cleanup. |
| `0x005CC900` | 63 | Close actual sockets in reverse order and reset the count. |
| `0x005CC790` | 22 | Close enabled discovery and clear its original enabled byte. |
| `0x005C6B20` | 7 | Return the original service port plus one through its low-word contract. |

Startup calls the genuine configuration producer only when its actual readiness byte is zero.
It retains the original combined disable condition and both real network-availability calls.
Success builds the original IPv4 and IPX broadcast addresses through the actual parser and native byte-order functions.
It resets both counts before the first native queue initializer.
It then clears the full 256-byte payload, resets its size and countdown, and sets the enabled byte.

The three actual backing buffers occupy 1,088 bytes, 704 bytes, and 3,072 bytes.
The original initializer passes 32 items of 34 bytes, 32 items of 22 bytes, and 3,072 one-byte items.
The source reuses the existing complete twenty-byte queue descriptors.
It calls the genuine native queue initializer and supplies no replacement ring implementation.
No fixture initializes or services these queues.

Both socket producers retain their original signed eight-record limit.
They set the selected handle to minus one before they write its native address.
The IPv4 producer clears all sixteen address bytes.
The IPX producer clears only fourteen bytes, so the final two bytes remain unchanged.
Its network and node copies retain the original forward read and write order.
Both producers increment the current shared count only after the real socket creator returns nonzero.

The native creator selects protocol 17 for IPv4 and protocol 1,000 for every other family.
IPX skips the first socket option; other families retain the original `0x10` option.
The creator retains the sixteen-byte bind, native nonblocking request, and final `0x20` option.
The last option succeeds for every result other than minus one, as in the original branch.
Failures close the current stored handle and restore its minus-one sentinel.
The source adds no extra native error report, rollback, callback, or substitute handle.

Cleanup computes the original wrapped count minus one and retains its signed negative branch.
The active branch walks the real table backward, skips minus-one handles, and ignores native close results.
It resets the count after the loop.
The end function clears the enabled byte only after the actual cleanup call.
The derived port wraps `0xFFFF` to zero.
The original UI caller explicitly masks that result to sixteen bits before it formats the value.

Eight new complete data owners total 4,901 bytes.
They contain the three backing buffers, the ten-byte IPX broadcast value, two complete texts, and the original readiness and IPv4 fields.
The node text at `0x00753CE8` occupies thirteen bytes, including its terminating zero.
The network text at `0x00753CF8` occupies nine bytes.
All new mutable owners contain the original zero data before startup.

Configuration at `0x005CCA20` remains a genuine typed unresolved dependency.
Its supporting export receives no recovered-body count and supplies no replacement configuration.
The TAPI device-storage declaration remains unsized and unchanged.

The focused guard check covers empty and negative-count cleanup without a native close.
It also covers the zero-count end paths and sixteen combinations of the three actual service-port owners.
It restores every changed owner and compares the real socket table with its saved bytes.
It supplies no fake handle, queue, callback, configuration producer, or network provider.

The complete exports and evidence command are in `.local/network/discovery-startup`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 908 raw instruction bytes, thirty direct calls, complete return boundaries, and all original address operands.
It also checks eight full data owners, unique current archive owners, canonical dependencies, native import identities, and original socket options.
Native startup, socket creation, queue initialization, hardware operations, and original binaries remain unexecuted.
The current primary Debug and Release object and archive proofs pass.
The shared Debug recovery and pixel checks pass after their original-DLL import checks and all six linked SafeSEH entries.
The guard fixture runs no native close, queue initialization, or socket creation.

## Readable discovery configuration and native port-profile lifetime

This batch adds six actual bodies and 433 original instruction bytes.
The networking total is 316, including the existing mixed legacy source.
Discovery startup now calls the actual configuration body instead of an unresolved declaration.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CCA20` | 274 | Select the target port and address, retain native fallback, and apply the original timing rules. |
| `0x005C8120` | 60 | Read the first native hostname result and retain all three null checks. |
| `0x005CC4B0` | 10 | Initialize the port profile and return its actual exit-registration result. |
| `0x005CC4C0` | 67 | Construct the actual native integer profile and retain its destination, defaults, and complete table. |
| `0x005CC510` | 12 | Register the actual profile destructor. |
| `0x005CC520` | 10 | Destroy the actual native profile through the existing RTS boundary. |

Configuration first writes the derived service port.
Only a signed override from one through 65,535 replaces that word.
It captures the first target-text byte before it clears the actual target address word.
An empty target leaves the native address structure unchanged.
A nonempty target uses the existing numeric parser before the original hostname fallback.
Success retains the original address clear, family store, and native port and address conversions.

The hostname fallback retains the native result, address-list pointer, and first-address null checks.
It copies four native address bytes, calls the canonical byte-order function, and returns one.
Failure writes zero and returns zero.
The source adds no new family check, address-length check, resolver, or provider.

The configuration suffix retains 108 exact instruction bytes before the original return.
Thirteen operand relocations identify the actual float inputs, outputs, readiness byte, and canonical constants.
The original x87 comparisons, status masks, raw DWORD copies, branch bytes, and store order remain unchanged.
The compiler supplies the surrounding C++ function entry and return.

The send interval uses four only when its input compares less than four.
The request interval uses ten only when its input compares greater than zero and less than ten.
Both rules retain unordered comparisons and original NaN representations.
They do not use host floating-point comparisons or normalize the input bits.
The readiness store retains its original position between the request comparison and status read.

The eleven new complete data owners total 262 bytes.
The target text at `0x00F5BB58` owns 128 bytes, as the original string-profile producer establishes.
The port profile at `0x00F5A384` owns the complete existing 46-byte `SeriesIntegerProfile` layout.
The source reuses the actual thirteen-slot table at `0x006EC710` without a substitute or shortened table.
The three complete profile texts occupy 31, twenty, and fifteen bytes, including their terminating zeros.
The actual timing inputs, outputs, port fields, and four-valued minimum retain their original representations.

The native profile initializer reuses the existing `ProfileValue` constructor boundary at `0x005CFD02`.
It retains constructor arguments two and two, then captures the actual port override.
It writes the destination, default, and current value before it replaces the table pointer.
The destructor and registration functions reuse the actual RTS destructor and CRT exit-registration boundaries.
Their native bodies receive no additional count in this batch.

The original string and float profile producers supply supporting evidence only.
They establish the complete input extents and destinations without additional recovered-body counts.
The source defines no inferred string or float profile table.
The TAPI device-storage declaration remains unsized and unchanged.

The focused check calls configuration only with an empty actual target.
Eleven timing cases cover signed zeros, a subnormal, finite limits, infinities, and both quiet and signaling NaNs.
Five port cases cover the original signed range and fallback.
The check compares literal result bits and retains the native address structure.
It returns a Boolean result with precise diagnostics instead of an assertion dialog.
It restores every changed owner, the complete x87 state, and the native last error before it returns.

The complete exports and evidence command are in `.local/network/discovery-configuration`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 433 raw instruction bytes against the original image and Ghidra instruction boundaries.
It also checks ten direct calls, two original tails, full current calling signatures, and actual stack cleanup.
The data proof covers all eleven complete owners, canonical native dependencies, and the exact x87 suffix and operand owners.
Native profile construction, hostname resolution, queues, sockets, hardware operations, and original binaries remain unexecuted.

## Readable discovery timing-profile startup and lifetime

This batch adds eight actual bodies and 204 original instruction bytes.
The networking total is 324, including the existing mixed legacy source.
The two complete lifetime chains now supply the original profiles for the configuration body's timing inputs.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CC530` | 10 | Initialize the send-frequency profile and return its exit-registration result. |
| `0x005CC540` | 70 | Construct the actual send-frequency profile and preserve its raw default bits. |
| `0x005CC590` | 12 | Register the actual send-profile destructor. |
| `0x005CC5A0` | 10 | Destroy the actual send-frequency profile. |
| `0x005CC5B0` | 10 | Initialize the request-frequency profile and return its exit-registration result. |
| `0x005CC5C0` | 70 | Construct the actual request-frequency profile and preserve its raw default bits. |
| `0x005CC610` | 12 | Register the actual request-profile destructor. |
| `0x005CC620` | 10 | Destroy the actual request-frequency profile. |

Both initializers reuse the existing native `ProfileValue` constructor boundary at `0x005CFD02`.
They retain file zero, their original description and key, the original section, and both save arguments of two.
Each initializer captures the actual input word after the native constructor returns.
It then writes the destination, default word, current word, and canonical table pointer in that order.
The source uses raw DWORD copies rather than float assignments for the two value words.
These copies retain all input representations without an extra floating-point load or NaN conversion.

The send profile retains the actual input at `0x00753B5C`, whose initial representation is `0x40800000`.
The request profile retains the actual input at `0x00F5BB50`, whose initial representation is zero.
Both input owners already exist and receive no new data count.
The two native profile owners occupy `0x00F5A22C` and `0x00F5A3B4`.
Each complete owner occupies 46 bytes, including the final current-value word.

The source reuses the existing `PhysicsFloatProfile` layout and all thirteen canonical targets at `0x006ED6E8`.
It does not define a replacement profile class, shortened table, or substitute callback.
Raw aligned storage retains the original zero bytes without an automatic C++ global constructor.
Only the actual recovered startup entries construct these native instances.
The compiler supplies no additional host initializer for either storage owner.

Each registration function passes the corresponding actual destructor to the existing CRT exit-registration function.
Each startup function returns that original registration result.
Both destructors call the existing native RTS destructor boundary on the correct instance.
The native constructor, destructor, and CRT boundaries receive no additional recovered-body count here.

The eight new complete data owners total 220 bytes.
The two profile owners supply 92 zero bytes, and six complete texts supply 128 bytes.
The send description, key, and section occupy thirty, sixteen, and fifteen bytes.
The request description, key, and section occupy twenty-eight, twenty-four, and fifteen bytes.
These text extents include their terminating zeros.
The unresolved TAPI device-storage declaration remains unsized and unchanged.

The complete exports and evidence command are in `.local/network/discovery-timing-profiles`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 204 raw instruction bytes against the original image and every Ghidra instruction boundary.
It also checks six original calls, four original tails, full current calling signatures, actual stack cleanup, and unique archive ownership.
The data proof covers every complete owner and all thirteen original and current float-table targets.
It also checks that neither the raw storage nor its lifetime functions introduce an automatic host profile constructor.
The final shared Debug and Release builds pass this complete static proof.
Native profile construction, registration, destruction, queues, sockets, hardware operations, and original binaries remain unexecuted.

## Readable discovery target-profile startup and lifetime

This batch adds thirteen actual bodies and 489 original instruction bytes.
The networking total is 337, including the existing mixed legacy source.
The complete native string profile now supplies the configuration body's 128-byte target input.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CC420` | 10 | Initialize the target profile and return its exit-registration result. |
| `0x005CC430` | 95 | Construct the actual target profile and copy both complete 128-byte values. |
| `0x005CC490` | 12 | Register the actual target-profile destructor. |
| `0x005CC4A0` | 10 | Destroy the actual target profile. |
| `0x00422E30` | 89 | Initialize the base profile, destination, default value, and current value. |
| `0x00422E90` | 22 | Copy the complete destination into the default value. |
| `0x00422EB0` | 147 | Trim whitespace, retain at most 127 characters, and optionally copy the parsed value. |
| `0x00422F50` | 22 | Restore the complete default value. |
| `0x00422F70` | 27 | Compare the destination and default value across the full 128-byte limit. |
| `0x00422F90` | 6 | Return the actual destination pointer. |
| `0x00422FA0` | 6 | Return the actual default-value pointer. |
| `0x00422FB0` | 9 | Return the actual current-value pointer. |
| `0x00423020` | 34 | Destroy the native base and conditionally free the instance. |

The producer proves the complete 294-byte instance at `0x00F5A5E8`.
The native base occupies 34 bytes, and the destination pointer occupies four bytes.
The default buffer starts at offset `0x26`, and the current buffer starts at offset `0xA6`.
Both buffers occupy 128 bytes.
The source defines this full layout instead of the existing, smaller 32-byte string profile.
The trivial aggregate retains the original zero bytes without an automatic host profile constructor.

The startup initializer uses the actual native constructor at `0x005CFD02`.
It retains file zero, both save arguments of two, and the original description, key, and section.
It writes the actual destination pointer and canonical table pointer before both bounded copies.
The existing target owner at `0x00F5BB58` remains unchanged and receives no new data count.
The lifecycle entries retain the actual destructor and CRT exit-registration boundaries.

The value method retains the original signed-character whitespace classification.
It forces byte 127 to zero after the bounded copy.
It does not change the parsed value unless the parsed argument is true.
A null input still permits a parsed copy from the existing destination.
The three string methods ignore their output buffers and capacities and return the original internal pointers.
The initializer and default methods retain full bounded copies without an additional forced terminator.

The five complete data owners total 407 bytes.
The instance supplies 294 zero bytes, and the complete thirteen-slot table supplies 52 bytes.
The description, key, and section at `0x00753BE0`, `0x00753C00`, and `0x00753C10` supply 31, 15, and 15 bytes.
These text extents include their terminating zeros.
The table retains all nine actual string methods and four existing native base methods.
The unresolved TAPI device-storage declaration remains unsized and unchanged.

The ordinary-buffer check calls seven string methods on a local aggregate and a guarded 128-byte destination.
It covers trimming, blank input, truncation, parsed copies, null input, null destination, and exact pointer identities.
It also covers complete nonterminated default copies and a mismatch in the final byte.
It changes no native profile, global input, callback, queue, socket, or hardware owner.
It returns a Boolean result with a precise diagnostic instead of an assertion dialog.

The complete exports and evidence command are in `.local/network/discovery-target-profile`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 489 original raw bytes against the image and every Ghidra instruction boundary.
It also checks seventeen original calls, two original tails, complete current signatures, stack cleanup, and unique archive ownership.
The data proof covers all five complete owners and all thirteen original and current table targets.
The final shared Debug and Release builds pass this complete static proof.
The lifecycle methods occupy a separate source file, so the buffer fixture does not link their unresolved native imports.
The shared Debug checks pass after the original-DLL import check.
Native profile construction, registration, destruction, allocation, queues, sockets, hardware operations, and original binaries remain unexecuted.

## Readable native ring providers for discovery and session queues

This batch adds eleven actual RTS bodies and 556 original instruction bytes.
The networking total is 348, including the existing mixed legacy source.
These bodies supply the native ring operations that discovery startup, discovery ticks, and session queues already call.
They add no global data owners.

| RTS address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x10012BF0` | 39 | Initialize all five fields of the actual descriptor. |
| `0x10012C20` | 85 | Copy complete input items and advance the head with the original wrap loop. |
| `0x10012C80` | 89 | Copy complete output items and advance the tail with the original wrap loop. |
| `0x10012CE0` | 37 | Return the actual head pointer or zero when no space remains. |
| `0x10012D30` | 36 | Return the actual tail pointer or zero when no items remain. |
| `0x10012D60` | 32 | Advance the tail with the original signed wrap conditions. |
| `0x10012DD0` | 24 | Read the descriptor fields and return the actual used count. |
| `0x10012DF0` | 24 | Calculate the used count from the signed head, tail, and capacity. |
| `0x10012E10` | 24 | Read the descriptor fields and return the actual available count. |
| `0x10012E30` | 27 | Calculate the available count with the original reserved slot. |
| `0x10012E50` | 139 | Copy both wrapped spans with the original forward DWORD and byte order. |

Eight bodies retain their actual native C export names and calling signatures.
The existing EXE import adapters now bind directly to those actual bodies.
The source adds no forwarding body and gives these existing adapters no new recovered-body count.
The two arithmetic functions and wrapped-copy function retain address-based internal names.
The unused head-advance and peek methods remain outside this batch.

The original EXE thunk at `0x005CFF66` imports `ringbufHead`, not `ringbufTail`.
The source corrects that existing adapter and the caller name at `0x005C2F90` to retain the actual head behavior.
This correction adds no recovered-body count.

The descriptor still occupies twenty bytes.
Its head, tail, capacity, item width, and storage pointer occupy offsets zero, four, eight, twelve, and sixteen.
The initializer proves all five fields and retains the original store order.
The source reuses the existing discovery descriptors and backing arrays without replacement owners or inferred capacities.
The unresolved TAPI device-storage declaration remains unsized and unchanged.

The read function retains its output-first signature: output pointer, item count, then descriptor pointer.
The write function retains the descriptor-first signature.
Nonpositive read and write counts return before either function reads a descriptor.

Positive capacities use the original repeated-subtraction wrap loop.
Nonpositive capacities skip that loop, and negative indices remain negative.
The source retains the original 32-bit arithmetic wrap without additional range or capacity checks.

Both copy operations reload their index after the copy but retain the original capacity from before the copy.
The source also retains the original discarded descriptor read before each item-width read.

Used and available read capacity, tail, then head, including capacity when the arithmetic does not need it.
After the used-count call, tail reloads tail, storage, then item width.
After the available-count call, head reloads head, item width, then storage.
Tail advance reads tail before capacity.

Every descriptor access retains its native DWORD width without a new atomic operation or synchronization barrier.
Runtime thread interleavings remain unchecked.

The copy function selects the next span from the destination boundary, source boundary, and remaining byte count.
It copies forward DWORDs first, then the remaining bytes.
It wraps each pointer independently and retains the original overlap behavior.
It uses neither a host queue nor a replacement `memcpy` or `memmove` algorithm.
The complete provider graph calls no allocator, native DLL import, callback, socket, or hardware operation.

The ordinary-buffer check initializes a local descriptor with the actual recovered initializer.
Guarded local storage covers complete fields, the reserved slot, output-first reads, wrapped writes and reads, and exact tail pointers.
The check also covers repeated wrap, negative indices, zero counts, nonpositive capacity, literal overflow results, and independent span boundaries.
An overlap case checks the original DWORD-then-byte copy order.
Two alias cases overwrite descriptor fields during the actual copy and check the index reload and retained capacity.

The check changes no global descriptor, backing array, callback, or native state.
It returns a Boolean result with a precise diagnostic instead of an assertion dialog.

The complete exports and evidence command are in `.local/network/rts-ring-providers`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 556 original raw bytes against the RTS image and every Ghidra instruction boundary.
It also checks six original calls, all eight native export identities, actual EXE import identities, current signatures, and stack cleanup.
The current proof checks unique archive owners, direct adapter bindings, forward copy order, and the closed provider graph.
It also checks every current descriptor read sequence, post-copy reload, retained capacity, and complete initializer store order.
The final shared Debug and Release archives pass this complete static proof and the existing session-caller byte proof.

Discovery startup, discovery ticks, global queues, profile lifecycle, sockets, hardware operations, and original binaries remain unexecuted.

## Server session parameter dispatch

Two complete dispatch entries add 27 original bytes and eight instructions.
The networking total is now 350.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005C34D0` | 13 | Tail-dispatch through socket table slot zero with the caller's live stack arguments. |
| `005C34E0` | 14 | Tail-dispatch through socket table slot one with the caller's live stack arguments. |

Both bodies retain the native first-argument rewrite and zero-cleanup ABI.
The real server caller supplies the socket twice for the second entry.
It then supplies the socket and rounded second result for the first entry.
The source claims no additional dispatch-table owner or replacement backend.
The private core `server-context-updates/check.ps1` checks all 27 instruction bytes in both current objects.
It also checks the typed signatures, unique archive owners, complete native boundaries, and actual server-call bindings.
Debug and Release static proofs pass.
The native session and backend dispatch graph remains unrun.

## Server socket release and serial restoration

Six complete bodies add 260 original bytes and 88 instructions.
The networking total is now 356.
They close the actual socket-release dispatcher and its serial-restoration dependencies.
The batch adds no global data owner.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005C3600` | 56 | Dispatch socket types one through four to the actual release providers. |
| `0x005CF2C0` | 15 | Clear the local record's byte at offset `0x631`. |
| `0x005CAA80` | 5 | Tail-jump to the actual serial destructor. |
| `0x005C8980` | 5 | Tail-jump to the existing TAPI destructor. |
| `0x005CAEC0` | 46 | Restore the serial connection, clear its active byte, and close its captured event. |
| `0x005CAEF0` | 133 | Restore native port parameters, close the port, and retain the original failure reporting. |

Four bodies use readable C++.
The two five-byte tail entries remain literal native jumps with their actual separate entry identities.
The dispatcher reads the actual first DWORD and returns without a release for other type values.
Type two reuses the existing complete release provider at `0x005C53B0`.
Type four reuses the existing complete TAPI destructor at `0x005C8AC0` through its actual tail entry.
Neither existing provider receives another recovered-body count.

The original analysis joined the dispatcher to a discontiguous core caller at `0x00547250`.
A narrowly scoped private Ghidra script checks that exact 78-byte body and the complete four-entry switch before it separates the entries.
The corrected core caller occupies 22 bytes, and the separate dispatcher occupies 56 bytes.
The core caller uses the canonical socket getter and the new release entry.
Its separate core count does not enter the six networking bodies.
The read-only analysis run changes no persistent project or original image.

The original sixteen-byte jump table supplies control evidence for all four actual case targets.
The current proof decodes the complete function section, including local labels and all four compiled table entries.
It permits the local byte-clear body to inline into the first case.
It checks every remaining case's actual provider and the compiled table's full extent, targets, addends, and readonly storage.
The source adds no replacement provider table or inferred global record array.
The C++ bodies do not claim identical generated instruction encodings.

Serial restoration captures the actual record pointer for both native parameter calls.
It calls `SetCommTimeouts` with the saved timeouts at offset `0x5C` and ignores that result, as the original does.
It reloads the packed handle at offset `0x72` before `SetCommState` uses the saved DCB at offset `0x40`.
The actual SDK layouts retain twenty-byte timeouts and a twenty-eight-byte DCB.
The source supplies no substitute communications provider.

A failed state restore records state four, but the port-close attempt still occurs.
The close path reloads the socket's record pointer and its packed handle.
A successful close returns one.
On failure, the function records state four again, then reloads the record pointer and the quiet-reporting byte at offset `0x71`.
It retains the existing log flag and the exact report arguments: socket, `0x413`, and null.
The original port-handle field remains unchanged.

The destructor reloads the record after restoration, regardless of the restoration result.
It clears byte eight and captures the event at offset `0x8C`.
It calls the actual `CloseHandle` import and then clears that event field on the captured record, regardless of the close result.
Volatile BYTE and DWORD accesses retain the original field widths and pointer reloads without new guards or host synchronization.
These field accesses do not establish a complete serial-record or local-record extent.
The TAPI device-storage declaration at `0x00F54300` remains unsized and unchanged.

The private evidence directory is `.local/network/socket-release`.
Its check accepts `-ObjectRoot` for the current build configuration.
It checks all 260 original bytes and Ghidra instruction boundaries, four direct calls, four SDK calls, and six direct tails.
It also checks the corrected 22-byte caller and both complete existing providers as supporting evidence without additional networking counts.
The current checks cover full calling signatures, stack cleanup, unique archive owners, SDK identities, complete switch cases, and actual caller bindings.
The Release check also covers native SDK argument offsets, ordered calls, record reloads, conditional reporting, and event-field stores.

The final shared Debug and Release archives pass the complete static proof.
No new runtime fixture enters the public source or shared driver.
The existing import-gated Debug checks and SafeSEH checks pass with the integrated sources.
Serial restoration, native releases, callbacks, global pools, sockets, hardware operations, and original binaries remain unexecuted.

## Server transfer queries

Four complete functions add 317 original bytes without new data owners.
The networking total is now 360.
These functions supply the actual transfer and close-reason queries used by the server phase coordinator.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005C39B0` | 161 | Retire a completed queued transfer and report states two or three |
| `005C3A60` | 80 | Read an eligible pending transfer's identifier and word |
| `005C3AE0` | 65 | Take a state-three transfer's identifier, word, and size |
| `005C3150` | 11 | Read the context's close-reason word |

All four bodies use readable C++.
They reuse the existing queue descriptor at context offset `0xB6`.
The original import at `005CFF7E` names `rts.dll!ringbufTail`, whose actual native entry is `10012D30`.
The source calls that existing recovered export directly, as the existing packet and acknowledgement providers do.
Queue advancement uses the existing `005CFF6C` binding to `ringbufAdvanceTail`, whose native entry is `10012D60`.

The completed-transfer query compares the captured count with the completed count before it tests the completion byte.
One path clears the matching buffer's active word.
The native loop proves five candidates with a `0x104` stride; it does not define a new buffer owner.
The other path calls the actual stored callback with four DWORD arguments.
The callback's flag word retains the captured count's upper three bytes and takes only its low byte from record offset `0x21`.
The separate count argument retains all four original bytes.

The eligible-transfer query retains the complete native return word, not only a Boolean result.
On success, it replaces the captured word's low byte with one.
On failure, it clears the word output before the identifier output and returns the word-output pointer with its low byte cleared.
The state-three query retains the context pointer's upper three bytes and changes only its result byte.
Its failure path writes no outputs.

The state-three query captures the identifier before it clears the state.
It stores that identifier before it reads the word, then stores the word before it reads the size.
These ordered accesses preserve ordinary output-buffer aliases with later context fields.
Volatile BYTE and DWORD accesses retain native widths and reloads without new locks, host atomics, or replacement callbacks.
The final state read follows any callback and queue advancement.

The private evidence directory is `.local/network/transfer-queries`.
Its static check covers all 317 original bytes, 107 Ghidra instruction boundaries, two direct calls, and the actual indirect callback.
It checks complete signatures, cdecl stack cleanup, native import identities, full return words, callback arguments, and compiled alias-sensitive accesses.
It also checks unique archive definitions and the existing recovered ring providers.
The readable bodies do not claim identical generated instruction encodings.

Private Debug and Release compilations and checks pass.
The final shared Debug and Release archives pass the complete static check.
The existing import-gated Debug checks and SafeSEH checks also pass with these integrated sources.
No new runtime fixture is necessary for this bounded static batch.
Native queues, callbacks, server integration, sockets, and original binaries remain unrun.
The TAPI storage at `00F54300` remains unsized and unchanged.

## Transfer submission and native message formatting

Three complete providers add 306 original bytes.
The networking total is now 363.
The existing message formatter receives a full native repair without another recovered-body count.
This batch adds two complete writable literal owners with eleven bytes in total.

| Native address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005C38B0` | 255 | Reserve a transfer buffer, copy the input, initialize the record, and advance the queue head |
| `005C4140` | 21 | Increment the transfer tag byte and retain the upper return bytes |
| `10012D10` | 30 | Advance the actual RTS ring head with native wrap arithmetic |
| `00619640` | 63 | Format a network message through the actual core formatter (existing count) |

All bodies use readable C++.
Submission rejects byte counts greater than 256 before it reads a queue entry.
It uses the existing `ringbufHead` provider and searches exactly five buffer flags with a `0x104` stride.
It marks the selected buffer before it stores and reloads the record's payload pointer.
No replacement queue, buffer owner, or callback provider enters this path.

The copy retains the native forward order: complete DWORDs, then the remaining bytes.
Each read immediately precedes its matching write.
This behavior is not a host `memcpy` or an overlap-safe `memmove` replacement.
A zero-byte transfer still reloads the payload pointer and initializes the record without a buffer copy.
Failure to obtain a queue entry or a required buffer returns zero without queue advancement.

The source retains the payload reload after its preceding store.
A volatile local address capture prevents MSVC from forwarding that store into the later read.
This capture adds no synchronization, no host callback, and no assembly island.
The source also captures the flag byte after the interrupt-count call and before the timestamp store.
The timestamp, completion byte, and flag byte retain their native store order.

The tag increments as a BYTE and wraps at 256.
The standalone tag function retains the context pointer's upper three return bytes.
Submission consumes only the tag's low byte, as the native caller does.
It reads the pending count before it marks the record active.
It then updates a nonpositive pending count and calls the actual head-advance export with count one.

The new `ringbufAdvanceHead` body uses the existing complete ring descriptor and arithmetic helpers.
It reads the head before the capacity and performs signed repeated subtraction only for a positive capacity.
The original import at `005CFF72` names `rts.dll!ringbufAdvanceHead`, whose actual entry is `10012D10`.
The public declaration has the ordinary native C ABI without a DLL import or a forwarding wrapper.

The existing formatter no longer calls host `sprintf` or uses pooled substitute strings.
It calls the canonical core formatter at `006C4F81` with all five original stack arguments.
Its capacity argument remains unused.
The digit test reads one signed BYTE before the formatter call.
Null detail and an empty separator retain their two distinct native addresses.

The space string at `00756654` contains two bytes, and the format string at `00756658` contains nine bytes.
Both complete strings include their terminating zeros.
The original PE section flags are `C0000040`, so both source owners remain writable.
The initial readonly assumption was incorrect and is not part of the final proof.

The empty-string views at `00F7293C` and `00F7293D` remain undefined and unsized.
The available references prove their addresses, not complete enclosing owners.
The source adds no one-byte stand-in for either view.
The four existing formatter assertions remain unchanged in a separate, unlinked source file.
They remain unrun until the actual empty-string owners close this dependency graph.
The other service primitive checks remain in the existing linked fixture.

The private evidence directory is `.local/network/transfer-startup`.
Its original check covers all 306 new bytes and 108 Ghidra instruction boundaries against LLVM and the native images.
It also checks all 63 existing formatter bytes and 23 instruction boundaries without another recovered count.
Current checks cover complete signatures, return cleanup, native import identities, unique archive owners, and both literal owners' bytes and permissions.
The compiled Release checks include the payload reload, flag capture, copy widths, tag update, record stores, and head advancement.

The existing ring proof now covers twelve bodies, 586 original bytes, nine native exports, and nine import identities.
It retains all earlier descriptor-read, two-span copy, alias, and session-queue checks.
Private Debug and Release compilation passes, including the unlinked formatter assertion source.
The final shared Debug and Release archives pass the corrected writable-literal and submission checks.
The final import-gated Debug checks and all six SafeSEH checks also pass.
No new runtime fixture enters this batch.
Native submission, queues, callbacks, formatter empty views, SDK paths, and original binaries remain unrun.

## Transfer match queries and indexed ring access

Three complete bodies add 194 original bytes without new data owners.
The networking total is now 366.
These providers close the actual transfer-query dependencies of the server status packet path.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `005C37F0` | 88 | Search queued transfers by identifier and the actual payload filter |
| `005C3850` | 28 | Read the queue count and replace AL with the signed positive-count predicate |
| `10012D80` | 78 | Return the indexed tail pointer with the native signed comparison and single wrap subtraction |

The two query bodies use `session_transfer_match.cpp` and its canonical header.
The existing `rts_ring.cpp` owns the actual exported `ringbufPeekNFromTail` body directly.
The ordinary C declarations in `rts_ring.h` and `runtime/rts.h` do not add forwarding wrappers.
The header includes a complete function-type assertion for the new export.

The match query calls the real peek provider before it captures its filter and identifier arguments.
It retains the complete filter pointer word and the identifier byte.
Each iteration reads the identifier field before the internal-buffer flag.
Only the remaining filter path reads the payload pointer.
The loop increments its DWORD index with native wrap and stops when the real peek result is null.

Both native query results change only AL.
A successful match retains the record pointer's upper 24 bits and writes one into the low byte.
The failed match returns zero because the last peek returns null.
The queue-count predicate retains the count's upper 24 bits, including a negative count's upper bytes.
Both canonical declarations therefore return a full DWORD.
The three recovered server caller sites explicitly consume only the low byte.

The peek provider first obtains the real used count.
Its signed comparison accepts the original negative-index behavior without a new guard.
It reads the tail before the capacity.
It adds the requested index to the first tail value with DWORD wrap.
It compares that sum with the captured capacity.
The wrap path subtracts the capacity exactly once, without a replacement modulo loop.
Both address paths reload the tail before the item-size and storage reads.
The source retains the original DWORD arithmetic and reuses the canonical descriptor and arithmetic providers.

The private evidence directory is `.local/network/transfer-match`.
The proof covers all 194 bytes and 87 complete Ghidra and LLVM instruction boundaries against the native images.
It checks four actual calls, all branch targets, complete signatures, cdecl return cleanup, and every current instruction byte.
The six-byte main import tail at `005CFF78` remains evidence only, without another recovered-body count.
Its native import name resolves to the actual `ringbufPeekNFromTail` export at `10012D80`.
The written Ghidra exports contain complete instruction bounds and script completion markers.
Their launchers return exit code one, so this record does not claim successful launcher termination.

Private Debug and Release compilations and static proofs pass.
The final shared Debug and Release archives pass the complete match and peek proof.
The expanded ring proof also passes in both configurations.
It covers thirteen bodies, 664 original bytes, seven actual calls, ten native exports, and ten import identities.
It retains all previous descriptor-read, copy-order, alias, and session-queue checks.
No new runtime fixture enters this batch.

The native queue paths and thread interleavings remain unrun.
The corrected formatter, its writable literal owners, and both undefined empty views remain unchanged.
`F54300` remains unsized and undefined.

## Receive transfer acceptance setters

Two complete network bodies add 34 original bytes and eight native instructions.
The networking total is now 368.
Their source is `session_transfer_accept.cpp` with its canonical header.
They supply the actual receive-state providers for the recovered server acceptance policy.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `005C3AB0` | 22 | Store the destination pointer and then set the accepted byte |
| `005C3AD0` | 12 | Set the rejection byte without another context-field store |

The acceptance provider writes a DWORD at context offset `0x5E7` before the byte at `0x5EB`.
The rejection provider writes only the byte at `0x5EC`.
Both original bodies retain the captured context pointer in EAX.
Their pointer-return declarations expose that actual word to the policy without a register adapter.
The source adds no state guard, substitute buffer, callback, or data owner.

The private evidence directory is `.local/network/transfer-accept`.
Its combined proof covers these 34 bytes and all 330 bytes of the actual core policy at `005A7290`.
It covers 139 complete Ghidra and LLVM instruction boundaries and fourteen native calls.
It checks the native policy's complete control tables and all 256 identifier outcomes against current compiled code.
Current checks also cover complete signatures, cdecl cleanup, pointer returns, field-store order, and unique archive owners.
The written Ghidra exports contain complete bounds and the script's completion marker.
Their launcher returns exit code one, without a claim of successful termination.

Private Debug and Release compilations and static checks pass.
The final shared Debug and Release archives pass the complete acceptance proof.
No new runtime fixture enters this batch.
The actual receive-state and queue paths remain unrun.
Both destination storage views remain unsized and undefined.
The earlier formatter, empty views, and unsized TAPI storage remain unchanged.

## Native message queue initialization, write, and read

This batch adds three complete RTS bodies, 283 original bytes, and 121 native instructions.
The networking total is now 371.
Their source is `rts_message_queue.cpp`.
The existing `runtime/rts.h` declarations bind directly to these actual exported class methods.
There are no new forwarding bodies or data owners.

| Native address | Bytes | Method |
| --- | ---: | --- |
| `1000CDC0` | 32 | `messageQueue::init(int, unsigned char*)` |
| `1000CE00` | 90 | `messageQueue::write(unsigned long, const char*)` |
| `1000CEA0` | 161 | `messageQueue::read(unsigned long*, char*, int)` |

The complete initializer proves an eight-byte prefix followed by the existing twenty-byte ring descriptor.
It writes the capacity at offset zero and storage pointer at offset four before it initializes the ring at offset eight.
The canonical ring initializer writes all five descriptor DWORD fields.
The complete context producer at `005C2610` starts the next field at context offset `0xA2`.
The complete context acquisition caller at `005C2940` passes the message object at offset `0x86`.
These boundaries support the full 28-byte class layout without a partial replacement class.
The caller reuses the existing 512-byte context message buffers.
Both actual constructors remain genuine imports; this batch does not recover or execute their bodies.

The writer reads the storage pointer before it reads the text argument.
It scans bytes with the native unsigned counter and includes the zero terminator in the payload length.
It preserves DWORD wrap in the length-plus-four calculation and the signed comparison against available ring space.
It writes the four-byte type from the actual argument slot before it writes the captured text pointer and length.
The actual Boolean result uses AL, the low byte of EAX.
Neither writer return requires a value in the upper three EAX bytes.

The reader first applies the native unsigned used-count comparison against four.
After it reads the type, it reloads the size argument before it reloads the destination argument.
This order preserves aliases with the type output.
Its payload loop tests `ringbufAvail`, not `ringbufUsed`.
It uses the actual one-byte scratch value, initially `0x61`.
It retains the native truncation store at destination minus one and the subsequent drain through the zero terminator.
For a non-null destination, zero and negative sizes also reach that preceding-byte store.
The source adds no size guard, storage guard, queue replacement, or drain limit.
Both Boolean methods preserve the native AL-only return contract.

The private evidence directory is `.local/network/message-queue`.
Its proof compares every original byte with the stock image and checks every Ghidra and LLVM instruction boundary.
It also checks eleven complete supporting functions: 915 original bytes and 293 instructions, with no recovered-body count.
Those functions establish the constructors, layout consumers, native import thunks, context producer, and actual report caller.
The three native import entries resolve to the exact RTS export names and addresses.
The original methods contain nine calls to the five existing canonical ring providers.
The written Support and Main exports contain complete bounds and completion markers.
Both final launchers return exit code one; this record does not claim successful launcher termination.

Private Debug and Release compilations and complete static proofs pass.
Current checks cover whole compiled bytes, branch targets, full method signatures, and `RET 8`, `RET 8`, and `RET 12` cleanup.
They check operation order, native comparisons, buffer truncation, drain behavior, and the unchanged full ring descriptor.
Final shared Debug and Release archive checks pass, including all four canonical caller bindings.
The complete ring and session-queue regression checks also pass in both configurations.
Their older table check now verifies the exact 22 static linker aliases and canonical method owners in the shared read-only profile tables.
It rejects a dynamic table initializer or substitute alias body.
No new runtime fixture enters this batch.
The SDK, global message queues, and thread interleavings remain unrun.
The corrected formatter, both undefined empty views, and unsized `F54300` remain unchanged.

## Message queue lifetime and numeric reports

This batch adds six complete RTS bodies, 236 original bytes, and 93 native instructions.
The networking total is now 377.
The sources are `rts_message_queue_lifetime.cpp` and `rts_message_format.cpp` with the canonical formatter header.
The existing `runtime/rts.h` class now declares all eight recovered native class entries without original DLL imports.
The source reuses the complete 28-byte queue and its canonical ring descriptor.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `1000CD70` | 16 | Construct an uninitialized queue with a zero prefix |
| `1000CD80` | 26 | Construct a queue through the actual initializer |
| `1000CDA0` | 32 | Check the actual empty-queue result |
| `1000CDE0` | 27 | Drain queued messages through the actual reader |
| `1000CE60` | 53 | Format a numeric report and call the text writer |
| `100166E0` | 82 | Format text through the native RTS stream providers |

The default constructor writes only the capacity and storage fields.
It leaves the embedded ring untouched, as the original does.
The other constructor reads storage before capacity, calls the existing initializer, and returns the receiver in EAX.
The empty query reads the storage DWORD before it calls the actual used-count provider.
Its exported Boolean signature exposes the result in AL.
The clear method repeatedly passes a type output, null text, and zero size to the existing reader.
It retains that reader's actual drain behavior and Boolean loop condition.

The numeric writer retains its 24-byte local buffer.
It reads the numeric value before the formatter and reloads the type argument after the formatter.
It then calls the existing text-write method without another result conversion.
The actual format is `@#%d`, not a bare decimal format.
Its complete owner at `1002B610` contains five writable bytes, including the zero terminator.
The original PE section has flags `C0000040`, and the new `char[5]` owner retains write permission.
The source does not absorb the three subsequent padding bytes into this owner.

The formatter reuses the actual 32-byte `RtsFile` type from the physics runtime code.
It initializes only four fields: base, cursor, flags, and count, in that native order.
The other stream fields remain uninitialized.
It retains the actual variable-argument address and calls the genuine RTS provider at `10018459`.
It decrements the count with DWORD wrap before its signed branch.
The nonnegative path reads the cursor byte before it writes zero.
The negative path calls the genuine RTS character-flush provider at `10018341`.
Both paths return the complete original formatter result.
Neither deeper provider has a new body in this batch, and neither is a host CRT substitute.

The private evidence directory is `.local/network/message-queue-lifetime`.
The proof checks all 236 original bytes, complete Ghidra and LLVM boundaries, seven native calls, and all current body bytes.
It checks full constructor, method, and variable-argument signatures with their actual stack cleanup.
It also checks seven complete supporting functions: 5,517 bytes and 1,805 instructions, with no recovered-body count.
Those exports include both deeper formatter providers and complete Main caller ranges.
Both Main import thunks retain their exact native RTS export identities.
One additional clear call at `004CECEC` has no Ghidra function owner.
The proof checks its five-byte call without a clipped-function claim.
Both final Ghidra exports complete with their markers and launcher exit code zero.

Private Debug and Release compilations and complete static checks pass.
The checks also enforce the four stream-field stores, writable literal extent, constructor order, and late type reload.
The earlier queue proof now requires the exact five new method owners instead of imported constructors.
Final shared Debug and Release archive checks and the earlier queue proof pass.
The complete ring and session-queue regression checks also pass in both configurations.
No new runtime fixture enters this batch.
The native global queues and RTS formatter path remain unrun.
The existing formatter repair, both undefined empty views, and unsized TAPI storage remain unchanged.

## Native formatter character output

Three complete RTS bodies add 422 original bytes and 153 native instructions.
The networking total is now 380.
The sources are `rts_formatter_output.cpp` and `rts_formatter_descriptor.cpp`.
The canonical declarations remain in `rts_message_format.h`.
These bodies supply the actual final-character path of the recovered message formatter.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `10018341` | 280 | Write one character through the actual RTS stream |
| `1001CC9F` | 41 | Return the native descriptor terminal flag |
| `1001AFF2` | 101 | Lock, seek, and unlock the actual descriptor |

This batch adds no data owner.
It reuses the complete 32-byte `RtsFile`, the twenty canonical streams, and the 64 canonical low-level I/O page pointers.
The two standard-output comparisons retain their actual array offsets, 32 and 64 bytes.
The bad-descriptor anchor at `1002CD08` remains undefined and unsized.
Its flag-byte read does not prove a complete enclosing object.

The character writer reads the stream flags before it captures the descriptor.
It retains both read-and-zero operations on the count DWORD.
The incoming stream-argument slot also holds the write result, as in the native body.
The source retains that slot's read-and-zero, result stores, and final comparison.
It does not replace the slot with an independent initialized result.

The buffer selection reads the actual flag WORD, not a full DWORD.
The buffered path reads the base before the cursor and writes the new cursor before it reads the buffer size.
The stream fields and low-level I/O page pointers remain volatile.
The append path calls the actual seek wrapper without replacing the saved write result.
After a write or seek, the character writer reloads the base pointer and input character byte.
The unbuffered path passes the actual character argument address to the existing native writer.
The success path reads the complete character DWORD before it masks the result to eight bits.

The terminal query returns a complete DWORD: zero or `0x40`.
It retains the unsigned descriptor-limit comparison, signed page shift, page-pointer read, and actual flag-byte read.
The seek wrapper checks the native open flag before the actual handle lock.
After the lock, it reads the origin argument before the distance argument.
It saves the full seek result across the actual unlock.
The invalid path stores errno nine before it reads and clears the doserrno DWORD.
No host stream, host seek, callback substitute, or memory owner enters these paths.

The private evidence directory is `.local/network/formatter-output`.
The original proof covers every byte, complete Ghidra and LLVM instruction boundaries, and ten actual calls.
Three complete existing dependencies contribute 284 evidence bytes and 94 instructions without another recovered-body count.
The Support export reaches its completion marker and terminates with exit code zero.
The Support project lease is released.

Private Debug and Release compilations and static checks pass.
The checks cover whole current bodies, exact cdecl signatures, return cleanup, branch targets, and unique archive ownership.
They also cover native argument-slot reuse, WORD and BYTE reads, full return words, post-call reloads, and error-store order.
The prior message-queue proof accepts only the exact canonical character-output owner instead of an undefined symbol.
Final shared Debug and Release archive checks and the refreshed message-queue regression checks pass.

The complete stream formatter at `10018459` remains a genuine typed unresolved provider.
No runtime fixture enters this batch.
Native formatting, streams, file handles, and thread interleavings remain unrun.
Both undefined empty views and the unsized TAPI storage remain unchanged.

## Complete native stream formatter

Eleven complete RTS bodies add 2,441 original instruction bytes and 849 native instructions.
The networking total is now 391.
These bodies close the previously unresolved formatter at `10018459` and its direct character, argument, wide-conversion, and integer-division helpers.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `10018459` | 1,825 | Parse the native format and write through the actual stream |
| `10018B9A` | 53 | Write one character and update the actual result counter |
| `10018BCF` | 49 | Repeat a character with the native full-word result |
| `10018C00` | 56 | Write signed source bytes with the native full-word result |
| `10018C38` | 13 | Advance and read one DWORD argument |
| `10018C45` | 16 | Advance and read one 64-bit argument |
| `10018C55` | 14 | Read one WORD argument and retain the upper return bits |
| `1001CCC8` | 89 | Apply the actual locale lock protocol to wide conversion |
| `1001CD21` | 105 | Convert one wide character through the actual Windows API |
| `1001CA00` | 104 | Divide unsigned 64-bit values with the native fault behavior |
| `1001CA70` | 117 | Calculate the unsigned 64-bit remainder with the native fault behavior |

The six source units use the `rts_stream_formatter` prefix.
Their suffixes are empty, `_arguments`, `_output`, `_wide`, `_divide`, and `_data`.
The canonical declarations are in `rts_stream_formatter.h` and `rts_message_format.h`.
No forwarding wrapper or host formatter enters this graph.

Four complete data owners add 29 bytes.
The read-only narrow literal at `10025560` contains all seven bytes of `"(null)"`, including its terminator.
The read-only wide literal at `10025550` contains all fourteen bytes of the same terminated text.
The writable DWORD slots at `1002C610` and `1002C614` contain the actual pointers to those literals.
The proof covers complete terminated sequences, native pointer values, all exported references, current relocation targets, and section permissions.

The packed classification and state lookup at `100254F4` remains undefined and unsized.
The proof covers 89 readable bytes, both native lookup views, and all actual state transitions.
Those reads do not prove the complete enclosing owner.
No lookup initializer, guessed array, or partial owner enters the source.

The formatter retains its actual 584-byte local frame without a synthetic zero-fill.
The 512-byte buffer shares that frame with the adjacent float words, as in the native body.
The source preserves signed characters, BYTE and WORD flag accesses, wrapped width and precision arithmetic, and partial-register results.
It preserves argument-cursor stores and reloads, low-then-high double reads, and the actual floating-vector slots at offsets zero, twelve, and four.
The wide-output loop retains the upper register bits when it replaces AX.
The `%n` case retains the actual WORD or DWORD output store.

The three output helpers retain full pointer or count return words, including error exits.
The locale wrapper retains all three atomic reader-counter operations and the actual lock number nineteen.
Wide conversion uses the original `WideCharToMultiByte` arguments and reuses the actual output-pointer argument slot for the API result flag.
The two integer helpers retain 221 native instruction bytes because hardware DIV faults and EDX:EAX results are observable behavior.
Their current Debug and Release bytes match the complete originals, including stack cleanup.
The remaining bodies use readable C++ without proof-only inlining restrictions.

The private evidence directory is `.local/network/stream-formatter`.
Its original proof covers all 2,441 code bytes, complete Ghidra and LLVM instruction boundaries, and 39 actual calls.
The physical envelope also contains a complete 32-byte state table and eight INT3 padding bytes.
Those forty bytes do not increase instruction-byte or data-owner totals.
Both Support exports reach their completion markers and terminate with exit code zero.
The Support lease is released.

Private and final shared Debug and Release static checks pass.
The current proof covers complete function sections, exact typed signatures, native return cleanup, branch targets, and unique archive owners.
It covers both compiled switch tables, all 54 conversion-selector bytes, compiler frame metadata, and exact canonical provider relocations.
The earlier formatter-output, message-queue lifetime, and physics startup checks require only the exact new canonical formatter owner.
They retain all other unresolved-storage exclusions.

No runtime fixture enters this batch.
Native formatting, stream faults, Windows conversion, locale changes, and thread interleavings remain unrun.
The two undefined empty views, the bad-descriptor anchor, and the unsized TAPI storage remain unchanged.

## Native product-version dependencies

Four complete RTS bodies add 380 original instruction bytes and 136 native instructions.
The networking total is now 395.
These providers supply the actual version parser and version queries used by packet validation and connection setup.
The sources are `rts_product_version.cpp` and `rts_product_version_parse.cpp`.
They define the original exported global names directly, without forwarding wrappers.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `10014980` | 64 | Return the version text and retain its actual formatting fallback |
| `100149C0` | 6 | Return the complete major-version DWORD |
| `100149D0` | 6 | Return the complete minor-version DWORD |
| `10014A30` | 304 | Parse the product name and four version numbers |

The Windows-version query at `10014B60` already has a canonical physics provider.
The global exported name now selects that provider through a symbol alias.
This binding adds no wrapper body or recovered-function count.
The five existing Main thunks retain their original identities at `005CFD92`, `005CFF3C`, `005CFF36`, `005CFF42`, and `005CFEB2`.
The proof checks each complete six-byte thunk, import slot, exported name, and actual RTS entry address.

Three complete writable owners add 95 bytes.
The version text at `1002BBA8` contains 64 bytes, including the original `"unknown"` text and all zero bytes.
The four-DWORD array at `10058B30` contains sixteen loader-zero bytes.
The format literal at `1002BC94` contains all fifteen bytes of `"%s.%d.%d.%d.%d"`, including its terminator.
The proof checks native and current permissions, exact initial bytes, complete current extents, and unique archive owners.

The complete native producer at `100146D0` supplies 400 evidence bytes and 138 instructions.
Its destination-end comparison and final terminator store prove the full 64-byte version buffer.
Its four-byte index step and sixteen-byte limit prove the full version-number array.
This producer remains evidence only and adds no recovered-body count.
The product-name view at `1002BBE8` remains undefined and unsized.
Its bounded copy does not prove a complete enclosing owner.

The text query retains the micro, mini, minor, and major DWORD reads in their actual order.
Its fallback calls the canonical RTS formatter, not a host formatter.
The parser captures its input and output pointers before it writes output bytes.
It reads the first input byte before it clears the product name and the four output DWORDs.
Each decimal loop reads the next input byte before it stores the updated output DWORD.
The source preserves signed character comparisons, empty numeric fields, wrapped DWORD arithmetic, partial outputs on failure, and full zero-or-one return words.
No bounds check or numeric-range clamp changes the native contract.

The private evidence directory is `.local/network/product-version`.
Both Support exports reach their completion markers and terminate with exit code zero.
The Support lease is released.
Private Debug and Release compilations and static checks pass with frame pointers enabled.
The checks cover complete original and current instruction spans, exact global signatures, return cleanup, branch targets, and alias-sensitive memory order.
Final shared Debug and Release archive and caller checks pass.
They require unique actual providers, exact native alias directives, direct caller relocations, and no old imports for these five APIs.
The existing physics lifetime checks also pass in both configurations with the canonical Windows provider unchanged.
The complete stream-formatter regression checks pass in both configurations.

No runtime fixture enters this batch.
The native resource loader, version fallback, Windows query, and network connection paths remain unrun.
The packed formatter lookup, both empty views, bad-descriptor anchor, and TAPI device storage remain undefined and unsized.

## Native product startup

Five complete RTS bodies add 665 original instruction bytes and 204 native instructions.
The networking total is now 400.
The product-version producer at `100146D0` now has a complete source body, not only evidence.
The sources are `rts_product_initialize.cpp`, `rts_product_startup.cpp`, and `rts_product_number.cpp`.
Their canonical declarations are in `rts_product_startup.h`.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `100146D0` | 400 | Read the native executable version resource and update the version fields |
| `10014870` | 10 | Supply the actual startup receiver and call the producer |
| `10014860` | 5 | Select the actual static startup entry |
| `10016DB7` | 11 | Call the native decimal converter and return its complete result |
| `10016D2C` | 139 | Convert the native unsigned character sequence with locale classification |

Three complete writable literals add 79 bytes.
The query paths at `1002BC28` and `1002BC50` contain 37 and 40 bytes, including their terminators.
The separator at `1002BC4E` contains the period byte and its zero terminator.
The producer loads and stores this separator as one WORD.
The proof covers every literal byte, all exported references, complete current extents, alignment bytes, and native and current permissions.

The producer reuses the canonical 64-byte version text and four-DWORD number array.
The product-name storage at `1002BBE8` remains undefined and unsized.
The startup receiver at `10058B2C` also remains undefined and unsized.
The native body returns that receiver without a field access, so it does not prove an enclosing object size.
No partial name buffer or receiver object enters the source.

The source retains the actual 272-byte frame: three output DWORDs followed by a 260-byte path.
Only the final path byte has an explicit initial value.
The original version APIs receive the actual frame fields, not independent initialized replacements.
The source retains the source-pointer reload between both bounded copies and after each decimal-conversion call.
It retains the 63-byte name copy, 62-byte version copy, native byte scans, and WORD separator insertion.
The normalization loop removes spaces, converts commas to periods, and retains the original destination limit.
It reads the source byte before it writes the final terminator.
The numeric loop retains four-byte offsets and its sixteen-byte limit.

The producer calls `GlobalFree` even when `GlobalAlloc` returns null.
The proof checks the compiled null-allocation branch into that cleanup call.
The converter retains unsigned input bytes, locale-width reads, byte classification, sign handling, and wrapped DWORD arithmetic.
It reuses the actual character table and `rts_isctype` provider.
It does not call a host decimal parser or add a numeric-range clamp.

The actual CRT slot at `1002B0D8` points to `10014860`.
The source exposes both original startup entries but does not install an automatic host constructor.
Three complete six-byte VERSION import thunks supply eighteen evidence bytes without another recovered-body count.
The proof checks their actual import slots and SDK identities.
The source retains the actual VERSION and KERNEL32 API boundaries.
The shared target links the SDK `version` import library for the three original version-resource API calls.

The private evidence directory is `.local/network/product-startup`.
The Support export reaches its completion marker and terminates with exit code zero.
The Support lease is released.
The original proof covers all five complete Ghidra and LLVM spans and thirteen actual calls.
Private Debug and Release compilations and static checks pass with frame pointers enabled.
The current proof covers whole instruction spans, typed ABI, return cleanup, branch targets, native frame fields, and alias-sensitive reloads.
It accepts actual compiler inlining without proof-only source restrictions.
Final shared Debug and Release archive checks pass.
The earlier product-version and complete stream-formatter regression checks pass in both configurations.
The physics file-operation, startup-provider, and command-line checks also pass against both shared archives.

No runtime fixture enters this batch.
Native resource queries, allocation failures, startup dispatch, and network paths remain unrun.
The earlier undefined formatter, descriptor, and TAPI storage views remain unchanged.

## Canonical profile startup bindings

Four existing Main profile boundaries now select their exact recovered RTS providers through linker aliases.
The networking total remains 400. This change adds no recovered body or data owner.
The three deleted forwarding functions were uncounted runtime bindings, as the earlier runtime documentation states.
The four canonical RTS bodies already belong to the physics count.

| Main boundary | Original import slot | Canonical RTS provider | Existing bytes |
| --- | --- | --- | ---: |
| `005CFD02` | `006E96D0` | `10012760` constructor | 77 |
| `005CFCC6` | `006E96F8` | `100127B0` initializer | 72 |
| `005CFCC0` | `006E96FC` | `10012800` uninitializer | 8 |
| `005CFCD2` | `006E96F0` | `10012810` destructor | 14 |

The shared edits add four exact aliases to `series_profiles.h` and remove three forwarding functions from `rts_bindings.cpp`.
No duplicate global class method, constructor adapter, or replacement profile object enters the source.
The original constructor returns the same object pointer through EAX and receives the object through ECX.
Its six stack arguments occupy 24 bytes, which the callee removes.
The initializer retains the same receiver and stack cleanup.
The uninitializer and destructor use ECX and remove no stack arguments.
The unused fastcall EDX parameter does not add a stack argument or replace a native input.

These aliases reuse the complete 34-byte native base record.
The field stores extend through the DWORD at offset `0x1E`.
The integer and float profiles retain their complete 46-byte layouts.
The target profile retains both 128-byte text fields and its complete 294-byte layout.
No 32-byte text profile replaces that target profile.
The existing read-only tables retain their original slot order and their exact native method identities.
Their two-stage base aliases now end at the canonical RTS initializer and uninitializer.

The private evidence directory is `.local/network/profile-bindings`.
The original proof covers four complete Main thunks, their import slots, exact decorated exports, and all four complete RTS bodies.
Those existing providers contain 171 bytes and 58 native instructions.
The four thunks contribute 24 evidence bytes and four instructions, without a recovered-body count.
Five complete supporting callers contribute 363 evidence bytes and 76 instructions.
The proof also checks all five actual compiled network constructor callers and their canonical alias destinations.
Both Main and Support exports terminate with exit code zero after their completion markers and successful saves.
Both project leases are released.

Private Debug and Release compilations and static checks pass with frame pointers enabled.
Thirteen existing source units compile against the exact alias declarations.
The checks cover whole current providers, typed signatures, native cleanup, object layouts, and both stages of table-alias resolution.
They reject forwarding bodies, duplicate providers, and the old scoped `ProfileValue` imports.
The earlier table checks require the original 22 table aliases plus these four exact canonical aliases.
Final shared Debug and Release archive checks pass.
The canonical profile-table and TAPI startup regression checks pass in both configurations.
The existing constructor's compiled-readable checks pass against both shared object directories.
The profile-file-open, file-operation, startup-provider, and command-line regression checks also pass against both shared archives.

This change closes only these four profile boundaries.
Other RTS imports remain. The full native registry still requires three undefined and unsized pool anchors.
No runtime fixture or native profile-registration path runs for this change.
All other unresolved networking storage views remain unchanged.

## Native task callback registration

The networking total is now 404. Four complete RTS functions add 64 instruction bytes and sixteen native instructions.
This change adds no data owner.

| RTS address | Bytes | Actual exported function | Existing pointer owner |
| --- | ---: | --- | --- |
| `10014690` | 16 | `replaceInServerFct` | `1002BB94` |
| `100146A0` | 16 | `replaceInBackgroundFct` | `1002BB98` |
| `100146B0` | 16 | `replaceInForegroundFct` | `1002BB9C` |
| `100146C0` | 16 | `replaceBgRequestFGActionFct` | `1002BBA0` |

The actual global export names now have source bodies in `rts_task_callbacks.cpp`.
Four ordinary declarations replace their import declarations in `runtime/rts.h`.
The existing runtime adapters remain unchanged and uncounted.
The task scheduler uses these adapters to install callbacks and restore the previous callbacks.

Each function first reads the incoming pointer from its argument slot.
Then it reads the old pointer, stores the incoming pointer, and returns the old pointer through EAX.
Each pointer occupies a complete DWORD. No function calls a callback or converts a callback result to a Boolean value.
The source uses volatile accesses for the native argument and pointer-slot memory order.
Function-pointer casts retain all pointer bits between the existing callback declarations.
Four compile-time size checks require the native four-byte pointer ABI.
These accesses add no host atomics or memory barriers.

The four writable pointer owners already belong to `physics/rts_custom_memory_data.cpp`.
Their native initial values reference the existing three predicate defaults and the existing empty dispatcher.
This change adds no replacement default callback, duplicate pointer object, or host constructor.
The existing heap and file consumers retain those same canonical owners.

The evidence directory is `.local/network/task-callbacks`.
Fresh Main and Support Ghidra exports terminate with exit code zero, complete markers, and successful saves.
Both project leases are released.
The original proof covers every instruction byte, all four decorated export identities, and all four Main import-slot identities.
Four complete Main thunks add 24 evidence bytes.
Two complete scheduler callers add 179 evidence bytes.
Together, these supporting functions contain 45 instructions and add no recovered-body count.

Private Debug and Release compilations pass with frame pointers enabled.
The current proofs cover complete function bytes, pointer widths, memory order, caller cleanup, and the unchanged old-pointer return.
They also cover all four complete runtime adapters and eight actual scheduler call relocations.
The proofs require the existing canonical pointer owners and reject the four old scoped import references.
The shared Debug and Release archive checks pass.
The canonical memory-data, default-callback, release-path, and profile-binding regressions pass in both configurations.
The prior Release proof now checks complete native-mapped inline paths instead of requiring calls that the compiler removes.
That bounded check covers sixteen complete current function sections, 664 instructions, and their exact canonical relocation graph.

No runtime fixture runs. Native callbacks, thread interleavings, heap dispatch, and hardware paths remain unrun.
All other unresolved native providers and unsized storage views remain unchanged.

## Native runtime startup and shutdown

The networking total is now 410.
Six complete RTS bodies add 893 instruction bytes, 296 native instructions, and 25 native calls.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `10012F70` | 6 | `rtsGetHandle` |
| `10012F80` | 408 | `rtsBegin` |
| `10013120` | 72 | CPU feature detection |
| `10013170` | 327 | Native startup options |
| `10013300` | 39 | Remove one command argument |
| `10013330` | 41 | `rtsEnd` |

The startup frame contains one DWORD count, 64 pointers, 128 token bytes, and 1024 command bytes.
Its complete size is 1412 bytes. The source does not initialize the unused frame fields.
The parser retains the native signed-byte comparison, quote state, separators, pointer stores, and final count store.
The original parser has no token-count or token-buffer limit. The source adds no replacement limit.
The argument-removal body writes the count before it reads the index and array argument slots.
Its forward DWORD copies retain the native overlap behavior and full EAX index result.

The option processor reuses the canonical profile-prefix comparator at `10018240`.
It retains the four error-device choices, both debug-memory destinations, the default options filename, and the actual profile loader boundary.
Error-device calls supply complete native DWORD constants. The unresolved callee consumes their low byte.
The original option body has 66 metadata bytes and seven padding bytes after its 327 instruction bytes.
The metadata contains five code pointers and 46 selector bytes. These bytes add no data-owner count.
The original physical envelope is 400 bytes.

Startup retains the real executable-path API and the native current-directory boundary.
It preserves each failure path and its original cleanup calls.
The memory argument reload uses the complete incoming DWORD slot after file startup.
The handle reload uses the incoming pointer slot after the canonical `rts_ProfileManager_Begin` call.
Both current configurations retain these reads with normal stack protection.
Shutdown clears the handle only after all five native cleanup calls.

CPU detection clears three BYTE flags before the actual `CPUID` instruction with EAX equal to one.
It sets only the native MMX, SSE, and SSE2 bits, then returns the original CPUID EAX result.
A small assembly block retains this instruction order. The compiler intrinsic moved one flag clear after CPUID during private inspection.
The remaining CPU logic uses C++.

Ten complete writable owners add 87 bytes.
The loader-zero handle DWORD and three feature BYTEs occupy seven bytes.
Six terminated literals occupy 80 bytes: `.`, `-ke`, `-km`, `-kp`, `OPTIONS.INI`, and the original options message.
Complete native reads, writes, references, bytes, and section permissions support these owners.
The command, executable-path, directory, debug-memory, and `ProgramProfile` storage views remain undefined and unsized.
No partial buffer or replacement profile object enters the source.

The Main startup and shutdown names select their canonical RTS bodies through two exact linker aliases.
Both aliases preserve the cdecl argument slots and DWORD return layout.
They replace two documented uncounted forwarding functions and add no recovered-body count.
This also removes the inherited Debug bridge's BYTE narrowing of the third argument.
The six-byte handle getter import thunk supplies identity evidence without another forwarding body.

The evidence directory is `.local/network/runtime-startup`.
Fresh Main and Support Ghidra exports terminate with exit code zero, complete markers, and successful saves.
Both project leases are released.
The original check covers every instruction byte, the complete option metadata, exact Main import slots, and actual RTS export identities.
Complete supporting functions add 2265 evidence bytes and 677 instructions without another recovered-body count.
Private Debug and Release compilations and whole-function static checks pass with frame pointers enabled.
The checks cover exact signatures, caller cleanup, branch bounds, canonical relocations, incoming argument slots, and complete data owners.
Shared Debug and Release archive checks pass with six unique function providers and ten unique data owners.
The prior profile-binding and task-callback checks pass in both configurations.
The application import-bridge check also passes for all fifteen scoped native import entries.

Thirteen native startup backends remain genuine unresolved providers.
No runtime fixture, CPUID call, native startup call, file operation, profile operation, or hardware path runs for this change.

## Native memory startup and shutdown dispatch

The networking total is now 414.
Four complete RTS bodies add 200 instruction bytes, 56 native instructions, six calls, and four tail branches.
This change adds no data owner or unresolved dependency.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `1000C3C0` | 41 | `memBegin` |
| `1000C3F0` | 31 | `memEnd` |
| `1000C330` | 66 | Memory startup through the dispatcher |
| `1000C380` | 62 | Memory shutdown through the dispatcher |

The direct predicate runs before the dispatch predicate.
Both predicates use their low-byte nonzero result, not equality with one.
The direct startup path reads the complete incoming DWORD argument after the predicate call.
It preserves the complete result from the canonical direct heap initializer at `1000BF10`.
The direct shutdown path uses the canonical heap shutdown body at `1000BF40`.

Each dispatched path supplies a complete 32-byte frame.
The first DWORD remains undefined until the callback writes it.
Six DWORD zero stores precede the operation store, which selects operation one or two.
The dispatcher receives the canonical callback at `1000C110`, the output address, and the operation address.
Startup returns the complete output DWORD. Shutdown does not read that word.
The source retains the existing predicate pointers and dispatcher pointer at `1002BB9C`, `1002BB98`, and `1002BBA0`.

The evidence directory is `.local/network/memory-startup`.
The fresh Support Ghidra export terminates with exit code zero, a complete marker, and a successful save.
The Support project lease is released.
The static proof covers every native instruction byte and three complete canonical dependencies.
Private Debug and Release compilations and whole-function checks pass with frame pointers enabled and normal stack protection.
The checks cover complete signatures, caller cleanup, branch bounds, canonical relocations, predicate order, argument width, and both complete operation frames.
The Release check also covers both complete inline dispatcher paths.
Shared Debug and Release archive checks pass with four unique lifecycle providers.
The checks require the three existing callback and heap providers and all three existing pointer owners.
The prior runtime-startup checks pass in both configurations with the two new canonical lifecycle providers.

These bodies close two actual dependencies of runtime startup and shutdown.
Eleven native startup backends and all five unsized storage views remain unresolved.
No runtime fixture, native memory call, callback, heap operation, or original binary runs for this change.

## Native file startup and shutdown

The networking total is now 422.
Eight complete RTS bodies add 283 instruction bytes, 83 native instructions, and nine calls.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `10005B60` | 144 | `fileBegin` |
| `10005DD0` | 82 | `fileEnd` |
| `10007A00` | 19 | Clear the open-file pool |
| `10007A20` | 27 | Read all open-file pool flags |
| `10007A60` | 1 | Stop the native file log |
| `10007A70` | 3 | Read the native file-log predicate |
| `10007A80` | 1 | Write the native file log |
| `10012EE0` | 6 | `GetMainCommandString` |

Startup rejects a nonzero started flag before it clears the pool.
It copies the executable-path bytes, including the terminator, into the existing start-directory view.
The backward character search retains a separator at offsets zero, one, or two.
Only a larger signed offset causes a terminator store.
The directory-change result does not determine success. The complete drive-query result must equal one.
Startup reads the drive BYTE after that query.
Then it writes the colon, the terminator, the drive letter, and the started flag in native order.

Shutdown requires the started flag to equal one.
The original log call receives the existing log-name view and the complete closing-message literal.
Shutdown reloads the handle after the original log and stop-log calls.
It closes that handle through the existing canonical file provider before it clears the handle.
Then it scans the pool and clears the started flag.
The source adds no failure cleanup that the original lacks.

The pool helpers process twenty packed slots, each with one DWORD pointer and one BYTE flag.
Pool clearing writes each flag before its pointer.
The release predicate reads all twenty flags, even after it finds a flag equal to one.
The native log and stop-log bodies each contain only `RET`.
The native log predicate clears AL and returns.
These complete native bodies are not placeholder implementations. The private proof covers their complete bytes.

The RTS backward-search body at `100171E0` exactly matches the existing Main body at `006C5B20`.
All 39 bytes match, including both scans, the late BYTE argument read, direction-flag restoration, and caller cleanup.
An exact cdecl alias reuses the existing canonical provider without another body or recovered-body count.
The executable-path getter returns the existing undefined and unsized native buffer.

Three complete writable owners add 22 bytes.
The loader-zero started BYTE and log-handle DWORD occupy five bytes.
The terminated `CLOSING_LOG_FILE` literal occupies seventeen bytes.
Native widths, references, initial bytes, and section permissions support these complete owners.
The pool, log name, drive prefix, start directory, primary drive, and executable-path views remain undefined and unsized.
The source creates no host pool object, path buffer, filesystem substitute, or original asset copy.

The evidence directory is `.local/network/file-lifecycle`.
The fresh Support Ghidra export terminates with exit code zero, a complete marker, and a successful save.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover exact typed providers, caller cleanup, complete branches, native call order, data widths, and late handle and drive reads.
They cover both complete pool loops, the actual RET-only log bodies, and the complete shared CRT body.
Shared Debug and Release archive builds and whole-function static checks pass.
The existing runtime-startup and profile-file-open regression checks pass in both configurations.

These bodies close the file-startup and file-shutdown dependencies of runtime startup.
The separate CRT directory change also closes the current-directory dependency.
Eight native startup backends and all five original startup storage views remain unresolved.
No runtime fixture, original binary, file operation, callback, or native startup path runs for this change.

## Native profile shutdown

The networking total is now 424.
Two complete RTS bodies add 404 instruction bytes, 146 native instructions, and fifteen calls.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `100103F0` | 265 | End the profile manager |
| `100125F0` | 139 | Erase the profile tree nodes |

Shutdown clears the existing initialized BYTE before it reads the canonical file tree.
The first pass visits the values in tree order.
Each nonnull value receives its actual virtual destructor call with the complete DWORD argument one.
Shutdown reads the next node links after that call.
It calls the canonical tree getter for each end-node comparison.

The second pass erases node storage through the recovered recursive helper.
Each erase visits the left child before it reads the right child and clears the left link.
It reads the existing node-pool guard before it clears the right link.
If bit zero is clear, it sets that bit and registers the existing native exit callback.
It reads the guard again after registration and retains the original second registration path.
The actual memory-free call precedes the count read and decrement.
Shutdown clears the root after the storage pass, including the empty-tree path.

The helper retains the captured tree and node identities across calls.
Both compiled configurations use distinct negative local slots for these captured pointers.
No new tree, node pool, callback registry, allocation provider, scalar owner, or storage view supplies this graph.
The existing canonical tree getter, guard BYTE, initialized BYTE, exit callback, exit-registration provider, and memory-free provider remain unique.

The evidence directory is `.local/network/profile-shutdown`.
The fresh Support Ghidra export terminates with exit code zero, a complete marker, and a successful save.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover all fifteen complete call argument, receiver, and target tuples.
They cover caller cleanup, every compiled branch target, the exact typed field helpers, and late guard and count reads.
Bounded operand checks supplement the complete source and native instruction review. They do not claim a general integer-control-flow equivalence proof.
Shared Debug and Release archive builds and whole-function static checks pass.
The runtime-startup, canonical tree-lifecycle, and profile-binding regression checks pass in both configurations.

This graph closes the profile-shutdown dependency of runtime startup.
Seven native startup backends and all five original startup storage views remain unresolved.
No original binary, virtual destructor, callback, memory-free operation, or native shutdown path runs for this change.

## Native error-console primitives

The networking total is now 432.
Eight complete RTS bodies add 235 instruction bytes and 94 native instructions. None contains a native call.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `10004CB0` | 1 | End the error subsystem |
| `10004CC0` | 10 | Set the error-device BYTE |
| `10014FE5` | 44 | Set and clear debug memory |
| `10015011` | 6 | Read the debug-memory address |
| `100153BA` | 32 | Write attributes at a byte offset |
| `100153DA` | 46 | Write attributes at a cell coordinate |
| `10015408` | 45 | Write characters at a cell coordinate |
| `10015435` | 51 | Write characters and attributes at a cell coordinate |

Error shutdown is the actual one-byte `RET` body, not a placeholder implementation.
The device setter reads only the low BYTE of its complete incoming DWORD argument.
Its larger device-string view remains undefined and unsized.

The debug-memory setter writes the base, writes the end, and adds 4,000 to the end in native order.
It then writes 2,000 words with the native `0720h` cell value.
The entry direction flag selects a positive or negative two-byte step.
The getter returns the complete base DWORD.
Two complete writable DWORD owners retain the original `000B0000h` and `000B0FA0h` initial values.
These owners add eight bytes. The source creates no console buffer or host console substitute.

The coordinate writers retain the wrapped byte address `base + 160*y + 2*x`.
The attribute-only coordinate writer adds one byte.
The raw-offset writer uses its byte offset without that increment.
Character and attribute arguments consume only the original low BYTEs of complete caller words.
The combined writer packs the character and attribute into one WORD store.
Each writer stores before it decrements the full DWORD count. A zero count retains the original unsigned underflow path.

Five native bodies preserve every general-purpose register with `PUSHAD` and `POPAD`.
Minimal assembly shells retain that contract around readable C++ operations.
Each shell passes the actual incoming-word address and saved direction flag to its helper.
It clears the direction flag before the C++ call and restores the original direction flag afterward.
The other four writers retain their forward `MOV` store direction for both entry flag values.
The shells do not promise preservation or native equivalence of arithmetic flags.
The private proof covers both direction values, all shell instructions, complete caller cleanup, and exact helper targets.

The evidence directory is `.local/network/error-console`.
The fresh Support Ghidra export terminates with exit code zero, a complete marker, and a successful save.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover the complete composed bodies, actual argument widths and read order, wrapped addresses, store widths, and loop backedges.
They cover the complete scalar initial values and permissions. The device view remains undefined and unsized.
Shared Debug and Release archive builds and whole-function static checks pass.
The runtime-startup regression checks pass in both configurations.

The actual error-startup callback assignments identify the four recovered cell writers and the debug-memory setter and getter.
The error-startup body remains unresolved. No host formatter or callback table supplies that boundary.
Four native startup backends and all five original startup storage views remain unresolved.
No original binary, console write, native callback, or startup path runs for this change.

## Native startup option-profile storage

This batch adds seven complete RTS bodies, 927 instruction bytes, and 351 native instructions.
The networking total is now 439.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `1000D850` | 36 | Construct an option entry |
| `1000D930` | 38 | Load an option profile |
| `1000D960` | 182 | Save an option profile |
| `1000DDE0` | 323 | Read entries into the profile list |
| `1000DF30` | 195 | Release the profile list |
| `1000E170` | 55 | Read a line and remove its first LF |
| `10017AA2` | 98 | Read a bounded line from a native stream |

Load retains the captured profile pointer and reads the actual incoming filename word after release.
The filename copy retains its native unbounded BYTE loop.
The entry constructor captures its source before it clears the first BYTE and the flag at offset `65h`.
It copies at most 100 bytes without an added terminator.

The parser retains the native 112-byte scratch layout.
Its entry pointer, link pointer, success word, and 100-byte line buffer remain adjacent in native order.
Each entry allocation requests 102 bytes. Each link allocation requests eight bytes.
The parser appends each new entry through the original linked-list rotation.
The original link-allocation failure path remains unchanged, including its possible null-head access.
No added cleanup, bounds guard, or host profile model changes that path.

Save reloads the list head after it opens the native stream.
It reloads the live cursor after each formatter call and clears the dirty BYTE only after close.
Release retains the captured entry while it frees the link and then the entry.
It reloads the profile head after those allocator calls.
The canonical native allocator, string functions, formatter, stream providers, locks, and refill provider remain unique.

The line reader removes only the first LF. It does not remove CR bytes.
The native stream reader changes the actual incoming count word after lock and on each loop.
Its EOF path compares the output cursor with a late read of the actual incoming buffer word.
The terminating zero retains the original BYTE read before the zero store.
Explicit call boundaries and negative local captures prevent compiler reuse of observable incoming words.

Three complete writable strings retain `wt`, `%s\n`, and `rt`, including their terminating zero bytes.
These owners add ten bytes. The program-profile view remains undefined and unsized.
No complete profile object extent or new stream buffer supplies this graph.

The evidence directory is `.local/network/options-profile`.
Both fresh Support exports terminate with exit code zero, complete markers, and successful saves.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover full native bytes, full compiled bodies, branch targets, typed calls, argument words, captures, and scratch adjacency.
Bounded operand checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.
Negative self-checks reject a changed copy count and a changed receiver identity.
Shared Debug and Release builds and whole-function static checks pass.
The shared checks retain 809 Debug instructions and 466 Release instructions across the nine composed functions.
The runtime-startup, error-console, profile-shutdown, and canonical profile-binding regression checks pass in both configurations.

This graph closes two native startup dependencies. Error startup and the native `printf` provider remain unresolved.
All five original startup storage views remain unresolved.
No original binary, native file operation, formatter, allocator callback, or startup path runs for this change.

## Native stdout formatter boundary

Three complete RTS bodies add 248 instruction bytes and 96 native instructions.
The networking total after integration is 442.
These bodies add no data owner.

| Address | Complete body | Bytes | Native instructions |
| --- | --- | ---: | ---: |
| `10017BEE..10017C2E` | Native stdout formatter | 65 | 28 |
| `1001A87A..1001A906` | Temporary stream buffer setup | 141 | 53 |
| `1001A907..1001A930` | Temporary stream buffer restore | 42 | 15 |

The function locks stream index one and uses the second record of the canonical native stream array.
It retains that stream pointer across all five calls.
It reads the actual incoming format word after the lock and temporary-buffer calls.
The formatter receives the actual variadic argument block, not a copied argument list.
The function restores the temporary buffer and unlocks the same stream before it returns the full formatter result.
Three distinct negative local slots retain the stream, temporary-buffer result, and formatter result.
No host stream, formatter, lock, or console provider replaces a native call.

Buffer setup retains the stream and buffer-slot pointers across allocator calls.
It accepts only the canonical stdout and stderr records after the native terminal check.
It updates the existing request counter before it tests the stream flags.
It stores the allocator result before it tests that result, then reads the live buffer slot again on success.
Allocation failure retains the native two-byte fallback inside the stream record.
Allocation success retains the 4096-byte buffer, field-store order, and WORD flag update.

Buffer restore reads the actual incoming enable word before it reads the stream word.
It tests the high flag BYTE, calls the canonical flush provider, and clears that BYTE with the original mask.
It retains the native DWORD reads before it clears buffer size, cursor, and base, in that order.
The temporary-buffer slot array remains an undefined, unsized view. No invented buffer allocation or array owner supplies it.
The terminal check, allocator, flush provider, stream array, and request counter remain unique canonical dependencies.

The evidence directory is `.local/network/error-startup`.
The fresh Support export terminates with exit code zero, a complete marker, and a successful save.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover all 248 native bytes, all 96 native instructions, and each complete compiled body.
They cover 254 Debug instructions and 144 Release instructions.
Complete straight-line abstract traces bind the five calls and all ten DWORD arguments.
They also cover the late format read, actual argument-block pointer, captured identities, result retention, and caller cleanup.
Bounded buffer operand checks bind all three dependency calls, stream indexes, captures, allocation size, flag widths, and field-store order.
These checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.
Negative self-checks reject a changed stream index, argument-block address, and allocation size.
Shared Debug and Release builds and whole-function static checks pass.
The shared archive contains one exact definition of each new body and each existing canonical dependency.
Runtime-startup, options-profile, console, profile-shutdown, canonical profile-binding, and complete stream-formatter regression checks pass in both configurations.

Error startup remains the only unresolved native startup backend.
Its custom callback and formatter graph remains under inspection and adds no recovered count here.
All five original startup storage views remain unresolved.
No original binary, native stream operation, formatter, lock, or startup path runs for this change.

## Native error-startup closure

This graph adds 37 complete RTS bodies, 1,786 instruction bytes, and 604 native instructions.
The networking total after integration is 479.
Fourteen bodies are genuine one-byte RET callbacks. No approximate callback supplies a recovered count.

| Native range | Complete body | Bytes |
| --- | --- | ---: |
| `10004CD0..10004E84` | Error startup | 437 |
| `10014E90..10014FE4` | Custom register formatter | 341 |
| `10015018..1001503A` | Console formatter front | 35 |
| `1001503B..10015055` | Offset formatter front | 27 |
| `10015056..1001507F` | Coordinate formatter front | 42 |
| `10015080..100150BA` | Coordinate and attribute formatter front | 59 |
| `100150BB..100150D5` | Buffer formatter front | 27 |
| `10015345..10015376` | Window setup | 50 |
| `10015377..100153B9` | Window clear | 67 |
| `10015325..10015344` | Cursor and legacy register setup | 32 |
| `10004ED0..10004F0C` | Debugger formatter | 61 |
| `10016E7C..10016ECC` | Argument-block buffer formatter | 81 |
| `100150D6..1001510B` | Console output handler | 54 |
| `1001510C..10015126` | Offset output handler | 27 |
| `10015127..10015142` | Attribute output handler | 28 |
| `10015143..10015148` | Raw output handler | 6 |
| `10015149..10015162` | Uppercase hexadecimal converter | 26 |
| `10015163..1001517E` | Lowercase hexadecimal converter | 28 |
| `1001517F..100151AC` | Unsigned decimal converter | 46 |
| `100151AD..100151E6` | Signed decimal converter | 58 |
| `100151E7..10015240` | Signed wide decimal converter | 90 |
| `10015241..10015288` | Unsigned wide decimal converter | 72 |
| `10015289..100152D6` | Character and line output | 78 |

The fourteen RET addresses are `10015017`, `10004F10`, `10004F20`, `10004F30`, `10004F40`, `10004F50`, and `10004F60`.
They also include `10004F70`, `10004F80`, `10004F90`, `10004FA0`, `10004FB0`, `10004FC0`, and `10004FD0`.
Each current body retains the exact single `C3` byte.

Startup writes the sixteen real callback slots in native order.
It retains the unbounded device copy into the actual four-byte stack scratch and the final ECX pop.
The `A`, `C`, `F`, and `N` selectors retain modes one, three, two, and zero, including lowercase forms.
The full physical envelope contains 437 code bytes, 66 selector bytes, and nine padding bytes.
The canonical Windows-version provider and the late callback getter control the original fourteen debugger substitutions.

This public startup path uses the normal x86 cdecl requirement that the direction flag (DF) is clear.
The native caller at `10012F80` already uses `REPNE SCASB` without `CLD` before its error-startup call at `100130B9`.
The recovery does not claim arbitrary DF-set behavior for that normal cdecl entry or its canonical version dependency.

The custom formatter retains its actual 192-byte buffer and adjacent four-byte argument cursor in the native `0xC4` frame.
Unbounded output can overwrite that cursor. No added bound or copied argument list changes this behavior.
Each argument path retains the cursor update before the argument read.
The handler and context words remain late reads after the output length check.
The wide converters retain the native high-word and low-word order through the indirect argument pointer.

Register-save shells connect readable C++ operations to the actual custom register interfaces.
The bridge retains the real formatter EBP, all specified general-register outputs, and each supported DF transition.
Its callback domain contains the actual numeric, character, cursor, and four output handlers. Those handlers have no native stack arguments.
The saved ESP word is bookkeeping. `POPAD` does not restore it.
No arbitrary callback-stack, arithmetic-FLAGS, or SIMD-register equivalence is claimed.
The uppercase converter retains the actual `DAA`, `ADD`, and `ADC` instructions and partial EAX writes.
The raw output handler retains the complete six-byte `CLD` and `REP MOVSB` body.

Window setup reads all three incoming low BYTEs before its first global store.
Window clear retains the eight-bit row-count wrap and its original zero-count case.
It clears DF on entry and exit, then reloads the start row before the cursor call.
Character output retains LF, CR, unsigned column bounds, row wrap, and the reverse order of the eighty WORD clears.
The cursor body retains its legacy partial-register setup. The native body contains no `OUT` instruction.

Debugger output retains the actual 256-byte native stack buffer and actual variadic argument-block address.
It captures the actual Windows import once after formatting and uses that same pointer for both output calls.
The argument-block formatter initializes only four fields of the canonical 32-byte stream.
It retains the BYTE read before the terminating zero and the original flush fallback.
A negative local slot retains its full result across that fallback call.
No host formatter, host console, or replacement callback supplies this graph.

Seventeen complete DWORD scalars and one two-byte line ending add eighteen owners and seventy bytes.
The callback hole at `1003BD54` remains outside this ownership scope.
The window fields, hexadecimal lookup, and suppression flag remain undefined, unsized views.
The five original startup storage views also remain unresolved.

The evidence directory is `.local/network/error-startup`.
The fresh Support exports terminate with exit code zero, complete markers, and successful saves.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover every native byte and instruction boundary and each complete compiled body, including composed helper bodies.
They cover 1,762 Debug instructions and 1,200 Release instructions.
Exact operand checks cover the register bridge, native arithmetic islands, variadic fronts, thirty callback stores, and full selector tables.
Bounded helper checks cover argument words, captures, cursor adjacency, decimal modes, field widths, and result retention.
These checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.
A negative self-check rejects a changed bridge offset after the extra flag save.
Shared Debug and Release builds and whole-function static checks pass.
The shared archive retains one exact definition of each new body, each scalar owner, and each canonical dependency.
The previous stdout formatter and both temporary-buffer checks pass in both configurations.
Runtime-startup, console, options-profile, product-version, profile-shutdown, and complete stream-formatter regression checks also pass in both configurations.

This graph closes the last unresolved native startup body backend. Unresolved storage does not gain a fabricated owner.
No original binary, native output, callback, formatter, or startup path runs for this change.

## Native external transfers and discovery APIs

Five complete Main bodies add 511 instruction bytes and 178 native instructions.
The networking total after integration is 484.
These bodies add no data owner.
All nineteen undefined networking views retain their unsized declarations.

| Native range | Complete body | Bytes | Native instructions |
| --- | --- | ---: | ---: |
| `005C3760..005C37EE` | External-payload transfer submission | 143 | 52 |
| `005C3870..005C38A3` | Transfer-tag availability query | 52 | 22 |
| `005CD240..005CD281` | Discovery payload setter | 66 | 25 |
| `005CD2C0..005CD33E` | Discovery request producer | 127 | 38 |
| `005CD370..005CD3EA` | Discovery response reader | 123 | 41 |

The transfer submitter captures the original context before its first call.
It replaces the actual incoming context word with the descriptor pointer before the head call.
Its final head advance reloads that actual word after the counter and tag calls.
The record pointer remains a separate captured identity.
The function reads all three payload words before its first record store.
It reads the flag BYTE after the counter call and retains the native field-store order.

The availability query retains its captured context across the head call.
A small assembly call preserves the complete incoming identifier DWORD for the canonical BYTE consumer.
The query requires a nonnull head and the absence of a matching tag.
It does not dequeue a transfer.
The query and response reader return only AL. They make no additional upper-EAX promise.

The payload setter rejects unsigned counts of 255 or more.
It copies forward DWORDs, then bytes, before it stores the discriminator and payload size.
Its public cdecl entry requires a clear direction flag, as the native copy does.
The request producer retains a 36-byte scratch frame around the 34-byte ring element.
It reads both input records after the availability call and stores the final port as a WORD.
No copied argument block or host queue replaces the native storage.

The response reader requires more than 36 queued bytes under the original signed comparison.
It reads two 16-byte address records, then captures the live length pointer for the four-byte read.
It reads the length through that captured pointer after the third call.
The maximum count remains a late incoming DWORD read.
An accepted length selects the late payload pointer and the final read.
An excessive length advances the native tail instead, without an added bounds rule.

The canonical ring providers, context tag provider, transfer matcher, and interrupt counter remain the actual dependencies.
Existing complete context records, discovery descriptors, request storage, and payload storage supply all data.
No duplicate provider, host transport, or inferred owner supplies this graph.

The evidence directory is `.local/network/session-frontier`.
The fresh Main export terminates with exit code zero, a complete marker, and a successful save.
The Main project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover all 511 native bytes, all 178 instruction boundaries, and each complete compiled body.
They retain 431 Debug instructions and 257 Release instructions, including four address helpers.

Bounded native and compiled instruction traces bind the real call arguments, memory reads, stores, captures, and return values.
Five scenarios per body include empty queues, accepted and excessive lengths, zero copies, rejected counts, and signed-negative inputs.
Seven actual Main import thunks retain their RTS export identities.
Negative checks reject a stale descriptor capture, a changed copy mask, and a changed response span.
These checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.

All nine actual callers retain the complete DWORD argument cleanup and consume only AL.
The private checks bind those call targets and the following native `TEST AL,AL` instructions.

Shared Debug and Release builds and whole-function checks pass.
Each new body and each canonical dependency retains one exact archive definition.
Ring, session-queue, transfer-submission, transfer-matcher, discovery-startup, and discovery-tick regression checks pass in both configurations.
No original executable, native queue operation, transfer, discovery path, or recovered function runs for this change.

## Native loopback transport

This batch adds 29 complete Main bodies, 1,960 instruction bytes, and 502 native instructions.
The networking total becomes 513 after integration.
The complete native dispatch table has 21 slots and occupies 84 bytes.
Its final name slot follows the existing 80-byte common prefix.
No other transport table changes its type or extent.

| Native entry or ranges | Complete body | Bytes |
| --- | --- | ---: |
| `005CEEB0` | Parameter validation and startup flags | 148 |
| `005CEF50` | Stop flag | 8 |
| `005CEF60` | Client construction | 422 |
| `005CF110` | Client release | 15 |
| `005CF120` | Canonical core server-channel construction | 405 |
| `005CF2C0` | Server release | 15 |
| `005CF2D0` | Name getter | 6 |
| `005CF2E0` | First floating parameter | 7 |
| `005CF2F0` | Second floating parameter | 7 |
| `005CF300` | Progress predicate | 28 |
| `005CF320` | State getter | 10 |
| `005CF330` | Send capacity | 19 |
| `005CF350` | Receive size | 17 |
| `005CF370` | Send interval | 17 |
| `005CF390` | Receive interval | 22 |
| `005CF3B0` | Header writer | 40 |
| `005CF3E0` | Header reader | 144 |
| `005CF470` | Send-buffer getter | 24 |
| `005CF490` | Receive-buffer getter | 24 |
| `005CF4B0` | Begin state | 14 |
| `005CF4C0` | Close state | 14 |
| `005CF4D0` | Forced close state | 14 |
| `005CF4E0` | Readiness predicate | 87 |
| `005CF540` | Send submission | 27 |
| `005CF560` | Receive transfer | 153 |
| `005CF600..005CF615`, `005CF620..005CF6C8` | First tick | 191 |
| `005CF6D0` | Genuine return-only second tick | 1 |
| `005CF6E0` | Alternative-context search | 61 |
| `005CF720` | Primary-context filter | 20 |

The first tick has two code ranges, not one contiguous 191-byte range.
Ten native NOP bytes at `005CF616..005CF61F` remain excluded from its code count.
The checks bind every selected instruction boundary and every internal branch target.
The existing core declaration and actual callback bind directly to `005CF120`.
No alias, proxy, or second server constructor supplies that dependency.

Nine complete data owners occupy 129 bytes.
Both socket objects use the existing 12-byte native object layout and complete three-word constructor writes.
The four parameter cells retain their actual typed producers and references.
The checks compare complete native and compiled initial images, writable storage, owner extents, and dispatch relocations.

| Native owner range | Storage | Bytes |
| --- | --- | ---: |
| `00F5C234..00F5C23F` | Server socket object | 12 |
| `00F5C240..00F5C24B` | Client socket object | 12 |
| `00753E38..00753E8B` | Complete dispatch table | 84 |
| `00753E8C..00753E8F` | Signed server frequency | 4 |
| `00753E90..00753E93` | Server packet size | 4 |
| `00753E94..00753E97` | Signed client frequency | 4 |
| `00753E98..00753E9B` | Client packet size | 4 |
| `00F5C94A` | Started BYTE | 1 |
| `00753FBC..00753FBF` | Complete terminated `MEM` string | 4 |

The backing records at `00F5BC00` and `00F5C288` remain undefined, unsized views.
Observed accesses establish only a `0x633`-byte lower bound for each record.
They do not establish complete allocation extents, array strides, or new owners.
The nineteen prior undefined networking views remain unchanged.

The receive path captures both buffers before the actual peer-state virtual call.
It reloads the pending record after that call and copies forward DWORDs, then bytes.
It reads the actual incoming output-pointer word between these two copy stages.
It reloads the live length before it clears the pending BYTE and stores the output length.
The public cdecl copy entry requires a clear direction flag, as the native entry does.

The readiness predicate keeps signed division, including zero-divisor and signed-overflow faults.
The first tick retains its actual incoming-word rewrite and independent receiver identity.
Its server and client branches preserve their different descriptor reload positions around the peer-flag clear.
Both constructors retain late output-word reads and repeated live descriptor loads.
The header reader retains complete DWORD reads before its 16-bit masks.

The evidence directory is `.local/network/loopback`.
The fresh Main export completes with exit code zero and a successful save.
Private Debug and Release compilation and complete native/compiled static checks pass.
Bounded instruction traces compare 652 native and compiled scenario pairs in each configuration.
Four receive scenarios overwrite the actual incoming output-pointer word during the DWORD copy.
The checks also compare actual incoming words, ordered memory events, exact call arguments, and AL or DWORD results.

Negative checks reject a changed field byte, copy operation, and branch direction.
These checks supplement the complete source and native instruction review.
They do not claim general integer-control-flow equivalence or arbitrary direction-flag inputs.

Shared Debug and Release builds and complete static checks pass.
Every new body, complete owner, and canonical dependency retains one exact archive definition.
Five affected regression pairs pass for session APIs, transfer startup, transfer matching, discovery startup, and ring providers.
The discovery chain also checks its tick providers.
No original executable, loopback transfer, callback, or recovered runtime path runs for this change.

## Serial transport and server selection

This batch adds thirty-seven complete bodies, with 3,559 native code bytes, 1,164 instructions, and sixty-four calls.
The networking total becomes 550 bodies.
Each source body records its original address. Complete native boundaries and instruction evidence remain in `.local/network/serial-frontier`.

| Source unit | Bodies | Native bytes |
| --- | ---: | ---: |
| `serial_selector.cpp` | 1 | 72 |
| `serial_dispatch.cpp` | 17 | 487 |
| `serial_startup.cpp` | 2 | 353 |
| `serial_create.cpp` | 3 | 541 |
| `serial_open.cpp` | 2 | 715 |
| `serial_exchange.cpp` | 11 | 941 |
| `serial_probe.cpp` | 1 | 450 |

The server selector at `005C35A0` retains its four native branches and actual incoming configuration-word replacement before each tail jump.
The serial path retains device probing, configuration, pool acquisition, event creation, opening, connection phases, identity exchange, header updates, and dispatch.
Configuration failures retain their partial structure writes, timeout restoration, and handle cleanup.
The source adds no bounds repair, cleanup substitute, or replacement transport behavior.

The probe replaces its actual first incoming word with the handle, then reloads that word after output stores.
Opening reloads its actual receiver and configuration words after the corresponding callbacks.
Creation reads its actual output word between the DWORD copy and final byte copy.
The receive tick preserves a separate receiver capture while its actual incoming word becomes the receive-length output.
Explicit slot access prevents optimized stack protection from redirecting these operations into hidden parameter copies.

The second tick contains `005CB9D0..005CB9E5` and `005CB9F0..005CBB13`.
Ten intervening NOP bytes remain excluded from its 314 code bytes.
The completion forwarder retains its native tail frame and actual argument-word replacement.
Both parameter getters retain their full x87 returns.
Their separate native literals at `006F797C` and `006F7980` reuse the canonical `5.0f` owner only after read-only, byte, and reference checks.
Each original literal has one read reference and no exposed address identity.

Sixteen complete logical owners add 401 bytes.
They include four twelve-byte objects at `00F575B4`, four forty-nine-byte device records at `00F5A120`, and the twenty-one-slot table at `00753A50`.
The remaining owners are the started byte, disabled and count DWORDs, eight terminated COM names, identity text, and format text.
Complete images, writable permissions, producer bounds, references, and all twenty-one callback identities pass their private checks.
The backing view at `00F575E8` and name-cache view at `00F5A1EC` remain undefined and unsized.
No backing allocation follows merely from the observed record stride.

Complete source and native instruction review passes. Private Debug and Release compilation and whole PE, Ghidra, COFF, and ABI checks pass.
Each configuration passes 560 bounded native/compiled trace pairs and four real compiled-row mutation checks.
The traces cover incoming words, copy-driven aliases, callback arguments, field widths, branches, configuration failures, and cleanup order.
The mutation checks reject a changed buffer byte, callback slot, disabled branch, and window argument.
These checks do not prove general integer equivalence, arbitrary direction-flag inputs, or runtime success.
No original executable, serial device, callback, or recovered runtime path runs.
Shared Debug and Release builds and complete serial proofs pass, with one exact body, owner, and canonical dependency definition per archive.
Nine affected Debug and Release regression pairs pass, including the loopback, session, transfer, discovery, ring, and TAPI paths.
The existing Debug communications-frame identity and phase guards also pass.

### Internet client construction and transport selection

Seven complete bodies add 1,257 native bytes and 371 instructions. The networking total becomes 557 bodies.

| Address | Function | Bytes |
| --- | --- | ---: |
| `005C4CE0` | Internet client construction | 1098 |
| `005C7D20` | Internet started-byte view | 6 |
| `005C51E0` | Internet client release | 15 |
| `005C34F0` | Client transport selector | 72 |
| `005C3550` | Client release selector | 56 |
| `005CA9F0` | Serial release tail | 5 |
| `005C88F0` | TAPI release tail | 5 |

The constructor retains both socket families, configuration copies, RAS fields, option packets, failure paths, and cleanup order.
The selectors retain all four transport routes and reuse existing canonical providers.
New tables, configuration records, and state views remain undefined and unsized. No new data owner enters the count.

Two existing bodies also receive evidence-backed corrections, without added body counts.
The 105-byte address builder at `005C6BB0` retains native overlapping reads, stores, and late port capture.
The 226-byte socket opener at `005C6DD0` retains option `10h`, late output capture, and its overwritten incoming address word.
Both functions retain separate frames when optimized. Their actual incoming words remain available through explicit stack views.

Private evidence remains in `.local/network/internet-frontier`.
Complete source and native instruction review passes. Private Debug and Release PE, Ghidra, COFF, provider, and calling-convention checks pass.
Each configuration passes 576 bounded native/current instruction comparisons and six changed-instruction rejection checks.
Seven existing WinSock fronts retain their original import ordinals and argument cleanup.
Port comparisons cover the consumed low sixteen bits. Unspecified local socket-address padding is excluded, but initialized bytes remain checked.
These checks do not prove arbitrary stack aliases, general integer equivalence, or runtime success.
No original executable, socket provider, device, or recovered runtime path runs.
Shared Debug and Release builds and complete primary proofs pass, including unique canonical archive providers.
The serial, loopback, release, discovery, lifecycle, factory, address, handshake, and pool regression pairs also pass.

### Client session activation

Eleven complete bodies add 746 native bytes and 228 instructions. The networking total becomes 568 bodies.

| Address | Function | Bytes |
| --- | --- | ---: |
| `005BADB0` | Activate a client session | 208 |
| `0055AAD0` | Copy the client config | 23 |
| `00574000` | Reset the client view | 29 |
| `00563100` | Initialize client records | 188 |
| `005AA340` | Initialize remote client records | 31 |
| `0055AC30` | Reset client transitions | 17 |
| `0055A5B0` | Set the background request | 10 |
| `0055A4F0` | Set the background phase | 167 |
| `0061F420` | Read the active-view state | 15 |
| `00624730` | Start a view phase | 28 |
| `00624750` | End a view phase | 30 |

The activation body includes both `005BADB0..005BAE6E` and `006262D0..006262E0`. The gap adds no code bytes.
Native event row 56 at `00752530` contains mask one and the activation callback.
The registered dispatcher at `005BAD80` reads this indexed mask and callback. The dispatcher remains evidence only, not another recovered body.

The activation body retains transport selection, context acquisition, failure cleanup, record initialization, task startup, phase changes, and revision updates.
Its actual incoming config word becomes the transport pointer. A separate capture retains the original config pointer.
The two task getters share a five-word pending argument packet with session startup and the phase setter.
The packet retains both FLOAT output overwrites and late input and context reads.
The phase setter captures its actual input word only after the first view callback.

Client initialization retains all forty-eight sparse records and the existing canonical auxiliary initializer at `0059FA90`.
It retains all five floating-point instructions for the task rate and reciprocal step.
Eighteen new address views remain undefined. No new data owner enters the count.

Private evidence remains in `.local/network/session-activation`.
Complete source and native instruction review passes. Private Debug and Release PE, Ghidra, COFF, and typed-interface checks pass.
Each configuration passes 253 bounded native/current instruction comparisons, including 121 phase cases, full record writes, input aliases, and callback changes.
Seven changed compiled instructions fail the same comparisons. They affect a late read, input word, FLOAT slot, stride, result, branch, and request word.
Numeric initializer comparisons use only exact reciprocal rates one and minus one. Separate checks retain the complete floating-point instruction stream and operands.
Public cdecl copy entries require the standard clear direction flag.
These checks do not prove general integer or floating-point equivalence, arbitrary physical frame identity, or unspecified returns from void functions.
No original binary, socket provider, device, or new runtime fixture runs.
Shared Debug and Release builds and complete activation proofs pass, with one exact canonical body and dependency provider per archive.
The Internet, serial, loopback, socket-release, and discovery-startup regression pairs also pass.

### Server transport attachment and discovery activation

Ten complete bodies add 700 native bytes and 246 instructions. The networking total becomes 578 bodies.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `004FA790..004FA88A` | Attach server transports | 251 |
| `004FA760..004FA78B` | Reset the server context record | 44 |
| `005BAEA0..005BAF10` | Activate discovery adapters | 113 |
| `005C7D80..005C7D9A` | Read the IPv4 adapter count | 27 |
| `005C7E20..005C7E63` | Copy an IPv4 adapter address | 68 |
| `005C7EA0..005C7EBA` | Read the IPX adapter count | 27 |
| `005C7F80..005C7FE7` | Copy an IPX adapter address | 104 |
| `005BAE70..005BAE8B` | Submit a client activation packet | 28 |
| `005BAE90..005BAE9D` | Close the client activation context | 14 |
| `005BAF20..005BAF37` | Stop activation discovery | 24 |

Message kind five reaches attachment through the native dispatcher at `005A74F0`, with the call at `005A75FF`.
Native event rows 57 through 60 select the four lifecycle and discovery callbacks.
The dispatcher and larger server-start event remain evidence only, not recovered bodies in this batch.
The source reuses canonical context, selector, option-copy, transfer, discovery, and adapter providers.
One unsized read-only address view at `006F7958` remains undefined. No new data owner enters the count.

Attachment retains acquisition through the actual incoming context word and reads the config word after the mode callback.
Its index call leaves the config pointer pending for the server selector.
Discovery getters leave both arguments pending for the subsequent address-add calls.
Adapter copies retain signed bounds, wrapped address arithmetic, ordered overlapping DWORD and WORD copies, and the native fallback record.
Lifecycle bodies retain the actual-word close tail, complete submit packet, and raw or partial return paths.
The context reset requires the standard clear direction flag.

Private evidence remains in `.local/network/server-activation`.
Complete source review and whole PE, Ghidra, COFF, and typed-interface checks pass in both configurations.
Each shared configuration passes 700 bounded native/current instruction comparisons and nine changed-instruction checks.
The comparisons cover observed call packets, memory accesses, access widths, incoming words, typed results, stack cleanup, and preserved registers.
Separate guards cover negative captures, late reads, linked packets, event rows, actual caller sites, and unwanted argument-word stores.
The native caller audit limits unspecified void results to paths that discard those results.

The checks model external providers. They do not prove general integer equivalence, arbitrary physical frame identity, operating-system faults, or runtime equivalence.
No original binary, socket provider, device, or new runtime fixture runs.
Shared Debug and Release builds and complete new-body proofs pass, with unique canonical body and dependency providers.

## Client control submission

Five complete callback bodies add 159 native bytes and 59 instructions.
The networking total becomes 583 bodies. No new data owner or import enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005BB1C0..005BB1DB` | `submit_client_report_005bb1c0` | 28 |
| `005BB1E0..005BB21B` | `submit_client_external_005bb1e0` | 60 |
| `005BB220..005BB238` | `submit_client_phase_step_005bb220` | 25 |
| `005BB240..005BB258` | `submit_client_phase_select_005bb240` | 25 |
| `005BB260..005BB274` | `submit_client_close_request_005bb260` | 21 |

Native event rows 88 through 92 select these callbacks.
Their mask fields at `00752630..00752650` contain `200h`, `200h`, `1000h`, `1000h`, and `9000h`.
The dispatcher at `005BAD80` reads each mask at `005BAD94` and calls the matching target at `005BADA2`.
These observations add no event-table owner or dispatcher body count.

The report, phase, and close callbacks call the canonical transfer provider at `005C38B0`.
The external callback calls the canonical external-transfer provider at `005C3760`.
All five retain complete DWORD results and the native C calling convention.
The source adds no substitute transport.

The external callback reads the input length, adds eight with unsigned wrap, and captures the context before any payload store.
Separate forward DWORD and BYTE loops retain native overlapping-copy behavior and access widths.
The final packet uses the captured context, both zero fields, complete wrapped length, and actual destination address.
The standard calling convention requires a clear direction flag.
The destination view at `00EBBDC8` remains undefined and unsized, without a guessed capacity or extra bounds check.

Private evidence remains in `.local/network/session-control` and the fresh exports in `.local/menus/multiline-draw`.
Complete native PE and Ghidra spans, public-body COFF instructions, code relocations, typed interfaces, branches, and dependency checks pass.
The checks retain exactly four undefined canonical function and address dependencies and reject incoming-word stores.
Each shared configuration passes 1,920 bounded instruction comparisons and rejects four changed instructions.
The cases cover overlap, context aliases, wrapped lengths zero through seven, ordered accesses, call packets, full results, saved registers, and cleanup.

The two canonical providers rewrite their first outgoing argument word before their plain RET.
The bounded provider models retain that write. Neither callback exposes it through its own incoming word.
Provider internals and results remain explicit assumptions, not recovered callback substitutes.
The checks do not establish all integer states, arbitrary frame identity, operating-system faults, or runtime equivalence.

Both shared builds, unique archive-provider checks, existing import-gated Debug checks, and all six SafeSEH entries pass.
No original binary, socket provider, device, or new runtime fixture runs.

## Client text submission

Eight complete bodies add 594 native bytes, 197 instructions, and fourteen calls.
The networking total becomes 591 bodies. No new data owner or import enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005BB380..005BB398` | `submit_client_kind_0d_005bb380` | 25 |
| `005BB3A0..005BB3B8` | `submit_client_kind_02_005bb3a0` | 25 |
| `005BB3C0..005BB3DB` | `submit_client_kind_05_005bb3c0` | 28 |
| `005BB420..005BB52D` | `submit_client_timed_text_005bb420` | 270 |
| `005BB530..005BB580` | `submit_client_local_text_005bb530` | 81 |
| `005B5FC0..005B602C` | `format_client_text_005b5fc0` | 109 |
| `00574370..005743A1` | `client_model_record_00574370` | 50 |
| `0055C800..0055C805` | `client_local_queue_0055c800` | 6 |

Native event rows 99, 100, 101, 104, and 105 select the five submission callbacks.
Their masks are `200h`, `200h`, `1200h`, `9200h`, and `9200h` at `00752688`, `00752690`, `00752698`, `007526B0`, and `007526B8`.
The dispatcher and imported queue thunk remain supporting evidence, not additional recovered bodies.
The local-text packet calls the canonical RTS string queue writer through its exact member-function interface.

The source retains complete results, late input reads, wrapped model indices, conditional flag reads, and signed capacity gates.
The timestamp prefix shares its native 280-byte scratch record with the timestamp and output buffer.
The formatter can write across that prefix into the timestamp bytes. The recovery retains this overlap.
The text helper trims spaces only and reads its remaining actual arguments after the first formatter call.
Seven format, model, and queue views remain undefined and unsized.

Private evidence remains in `.local/network/session-chat`, including complete exports, `audit.py`, and `review-audit.md`.
Both shared configurations pass complete native and public-body checks, typed interfaces, late-read guards, and canonical archive-provider checks.
Each shared configuration passes 384 bounded decoded comparisons and rejects nine changed instructions.
The comparisons retain ordered physical writes, external accesses, raw call words, complete results, saved registers, and cleanup.

Four disjoint format-pointer reads are excluded from the internal read trace. Their words cannot overlap the bounded prefix writes.
The formatter, context, transfer, and queue internals remain explicit provider boundaries.
Synthetic 32-byte scratch writes do not prove actual formatter output. Compiler runtime sections and final padding remain outside the public-body audit.
The checks do not establish arbitrary frames, all integer states, faults, or runtime equivalence.
Both shared builds, import-gated Debug checks, and all six SafeSEH entries pass.
No original binary, provider, or new runtime fixture runs.

## Session state transitions

Eleven complete bodies add 1,271 native bytes and 376 instructions.
The networking total becomes 602 bodies. No new storage owner, global view, import, or substitute provider enters this batch.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `00568E20..005691E0` | `SessionTransition::set_00568e20` | 961 |
| `00568C60..00568D04` | `reset_session_snapshot_00568c60` | 165 |
| `00568D10..00568D2A` | `SessionTransition::set_linked_00568d10` | 27 |
| `004ED0C0..004ED0C8` | `clear_session_object_holder_004ed0c0` | 9 |
| `004ED160..004ED175` | `release_session_object_holder_004ed160` | 22 |
| `006C4980..006C4988` | `clear_session_audio_holder_006c4980` | 9 |
| `006C4A00..006C4A15` | `release_session_audio_holder_006c4a00` | 22 |
| `00569210..00569224` | `session_square_complement_00569210` | 21 |
| `00569230..00569242` | `session_root_complement_00569230` | 19 |
| `00569250..00569258` | `session_square_00569250` | 9 |
| `00569260..00569266` | `session_root_00569260` | 7 |

The actual activation callback calls the transition at `005BB2B9`. The deactivation callback calls the linked wrapper at `005BB323`.
Those event callbacks remain unrecovered and uncounted. The transition does not replace them with a model.
C++ retains record copies, reference handling, branches, state changes, and late actual-word reads.
The copies require the standard clear direction flag. The source adds no new CLD or bounds guard.

Constructors clear and return the actual holder cell. The snapshot reuses its actual input word for both temporary references.
The release leaves retain incoming EAX on null paths and the actual result on every other path.
The snapshot's final null release returns its holder address, not an invented zero.
The duration wrapper copies raw bits without numeric conversion. The four scalar leaves retain their exact live-ST0 instruction streams.
The transition retains callback changes, repeated rate reads, actual duration words, full EAX, and native return cleanup.

Private evidence remains in `.local/network/session-events/transition`, with the native plan and exports in its parent directory.
Both shared configurations pass complete native/public/helper code, relocation, branch, typed-interface, cleanup, and native switch-data checks.
Compiler runtime sections and final padding remain excluded. The switch bytes remain in native readable, executable, non-writable storage.
Each configuration passes 374 composed comparisons and rejects eighteen decoded-instruction mutations.
Fourteen mutations change native decoded instructions. Four change decoded COFF instructions, not physical object bytes.

The comparisons compose the actual new bodies and canonical retain, release, task-rate, and integer-conversion bodies from the selected shared directory.
Fifteen function providers and the existing readonly FLOAT-one owner remain unique in both shared archives.
The trace retains ordered public accesses, access widths, argument cells, call packets, full EAX, and the x87 stack.
Only public reads of the exact immutable native switch bytes receive a read exclusion.
Returned stack-cell addresses use logical names, without an arbitrary physical-frame identity claim.

The virtual destructor remains an explicit callback boundary. Its supplied writes and raw return do not recover its implementation.
Task-rate cases use zero override and external changes between getter calls, not concurrent changes within a call.
FP cases use exact binary values and bounded integer conversion, not general x87 arithmetic, exceptions, NaNs, or rounding behavior.
Mutation rejection includes explicit stack, saved-register, or step-limit failures. Unknown-instruction errors do not count as rejection.
Arbitrary frames, all state combinations, general termination, faults, and runtime equivalence remain unproven.

Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
The codec objects and scripts retain their saved hashes after this build.
The complete game remains unlinked. No original binary, provider, or new runtime fixture runs.

## Protected-double initialization and relocation

Six complete bodies add 1,427 native bytes, 461 instructions, and 37 direct calls.
The networking total becomes 608 bodies. The larger activation, recording, scene, input, and deactivation graphs remain incomplete.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `00550C60..00550F04` | `initialize_selected_double_00550c60` | 677 |
| `0051C850..0051CAD5` | `relocate_double_cell_0051c850` | 646 |
| `0040C050..0040C08D` | `fill_double_cycles_0040c050` | 62 |
| `0051A000..0051A011` | `selected_double_controller_0051a000` | 18 |
| `0055A690..0055A69D` | `selected_double_mode_0055a690` | 14 |
| `00557D60..00557D69` | `ProtectedDoubleConfiguration::field_00557d60` | 10 |

The real activation path calls `00550930`, which calls the new initializer at `00550951`.
Both initializer branches retain six physical scratch words, separate read orders, and actual FLOAT loads followed by DOUBLE stores.
The graph retains full two-word integrity checks, fault-counter updates, key refresh, XOR operations, and all three cell-relocation decisions.
The controller-word reload precedes cleanup of the pending unlock argument.
The final low-zero and high-minus-one stores remain ordered.

The pool reuses the canonical twelve-byte pool and bucket types without cloning the existing four-byte-cell pool.
It writes the actual incoming pointer word before each atomic operation and retains failed acquisition releases, live pool-base reads, and signed retry division.
Its replacement high-word store precedes the low-word store.
Native null replacement can fault after the preceding list insertion. The source adds no successful null fallback.
The cycle filler retains incoming EDX:EAX on zero length through a narrow entry capsule and readable loop worker.
Negative lengths retain the native signed branch and unsigned byte-loop count, not an invented early return or instruction cap.

Five writable zero-initialized owners add 6,169 bytes:

| Native range | Owner | Bytes |
| --- | --- | ---: |
| `00F6F108..00F6F113` | `protected_double_pool_00f6f108` | 12 |
| `00F6F118..00F70917` | `protected_double_storage_00f6f118` | 6144 |
| `00F72120..00F72127` | `protected_double_mask_00f72120` | 8 |
| `00F7212B` | `protected_double_ready_00f7212b` | 1 |
| `00C067D8..00C067DB` | `protected_double_selector_00c067d8` | 4 |

The complete caller at `0040BDE0` supplies three exact constructor packets with the storage base and `1800h` length.
The native pool constructor at `0040C1F0..0040C27C` writes receiver fields only at offsets zero, four, and eight.
The complete writer at `0055A6C0` supplies the actual selector DWORD store.
These support bodies add no recovered-function count.
The pool gap, unused cell tail, native neighboring owners, and COFF alignment padding do not enlarge another owner.
Views at `00C06995` and `00C055C0` remain undefined and unsized. The existing fault-counter owner remains canonical.

Private evidence remains in `.local/network/session-events/double-proposal`, including the plan, full native exports, `audit.md`, and shared commands.
The native audit checks complete PE bytes, Ghidra boundaries, normalized mnemonics, and direct targets, not every Ghidra operand spelling.
Both shared configurations pass complete public/worker/address-helper code, typed interfaces, cleanup, relocations, and reachable-flow checks.
All 461 native instructions and 1,134 Debug instructions are statically reachable.
Release reaches 660 of 661 byte-checked instructions. The remaining alignment NOP is not excluded from the byte check.
Separate compiler runtime sections and final padding remain outside this code claim.

Each shared configuration passes 180 native/current comparisons across the six new and three actual canonical bodies.
The canonical model getters and XOR body add 123 checked native bytes without new counts.
Observations retain ordered public reads and writes, widths, call packets, required results, actual incoming words, and all six scratch words.
Every interpreted return checks four distinct nonvolatile-register values against that invocation's incoming values.
The raw cycle capsule and four physical x87 conversion instructions retain exact structural guards.

Cases cover both branches, word mismatches, zero-then-nonzero fault counters, all relocations, callback changes, five buckets, contention, retries, and full lazy initialization.
Three cases compare the specified null-replacement write fault after earlier list changes. All other pairs must return normally.
Finite float cases include signed zero and the smallest positive single-precision subnormal.
Eleven decoded mutations all return normally and change observations. Nine change native rows and two change COFF rows, not physical images.

Locks and cycle values remain controlled proof boundaries, not production replacements.
The atomic schedules cover selected interference points, not arbitrary concurrency or memory-model equivalence.
FP flags, NaN payloads, general extended precision, arbitrary private-frame aliases, negative-length completion, and general termination remain unproven.
The comparisons require the normal clear-direction-flag ABI boundary.

Twelve native function providers and all five exact typed zero owners remain unique in both shared archives.
The prior transition graph retains 374 comparisons, eighteen mutations, fifteen canonical providers, and its existing readonly FLOAT-one owner per configuration.
Both codec structural checks and the unchanged-input snapshot pass after the build.
Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
No original executable, DLL, provider, or new runtime fixture runs. The complete game remains unlinked.

## Selected session mode

Four complete bodies add 51 native bytes, sixteen instructions, and three direct calls.
The networking total becomes 612 bodies. The project total becomes 3,842.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `0055A6A0..0055A6A5` | `selected_session_mode_index_0055a6a0` | 6 |
| `0055A6C0..0055A6C9` | `set_selected_session_mode_index_0055a6c0` | 10 |
| `0055A700..0055A719` | `selected_session_mode_record_0055a700` | 26 |
| `00567280..00567288` | `selected_session_kind_00567280` | 9 |

The source extends the existing selected-double unit and header. It adds no assembly, source unit, CMake entry, owner, import, or state view.
The selector retains its existing writable DWORD owner at `00C067D8`.
The mode table at `00C06995` remains an undefined unsized view.

The record getter checks the first selector read for `FFFFFFFFh`, then performs a separate second read.
The second index retains wrapped 32-bit multiplication by eight, including a second value of `FFFFFFFFh`.
The kind getter performs a signed WORD read. Its null path retains the native read fault, not a successful zero result.
The setter returns the input captured before its store, including partial overlap with its actual incoming word.
The earlier partial-EAX mode getter remains a separate, unchanged body.

The fresh PE audit binds all four complete streams to existing Ghidra address lists and physical bytes.
It records 41, two, 25, and three direct incoming edges for kind, record, index, and setter, respectively.
The actual jump at `005396C0` takes precedence over the older Ghidra call classification.
Activation event row 106 points to callback `005BB280`, which calls the kind getter at `005BB2C3` and `005BB2CD`.
That callback remains unrecovered. The two jump thunks do not enter this batch's count.

Both shared configurations pass 676 normal comparisons and twelve specified null WORD-read fault comparisons.
The nine-body graph includes the four new bodies, three unchanged selected-double bodies, and two actual canonical model getters.
Cases visit all 39 native instructions before mutations.
They retain ordered public reads and writes, access widths, full EAX, selector-read epochs, public memory, and per-call stack cleanup.
Forty setter cases cover exact and one-, two-, and three-byte overlap with five inputs and two preserved-register seed sets.

Eight native-row mutations return normally and change observations in each configuration.
Debug also passes one normal-return COFF-row mutation for a late input reload after an overlapping store.
These change decoded rows, not physical images. A separate corrupt-return assertion receives no normal-return credit.
Each return checks its actual continuation word and four distinct preserved registers.
Local instruction offsets can overlap. These checks do not establish general unique-token return provenance or arbitrary frame identity.

The full selected source unit retains complete COFF instruction, helper, compiler-code, padding, ABI, and physical relocation-field checks.
Debug covers 358 code bytes. Release covers 152.
Only the two required canonical bodies enter this code claim, with 48 Debug bytes and 23 Release bytes.
Recursive source freshness and exact selected source/header hashes also pass. No private canonical fallback supplies shared code.
The earlier six-body regression retains 180 comparisons and eleven normal-return mutations per configuration.
Its separate adapter permits only the two new canonical call names. The original proof scripts remain unchanged.

Private evidence remains in `.local/network/session-events/selected-mode-plan` and the separate `selected-mode-shared` review directory.
Before integration, all 75 frozen files retain their hashes. Afterwards, only the two planned production inputs differ and match the frozen drafts.
Both archives retain four unique new providers, the twelve earlier providers, five exact typed owners, and both ownerless views.
Both builds, import-gated Debug checks, six SafeSEH entries, codec structure, preserved codec inputs, and repository privacy pass.

The read fault is an interpreted observation, not execution of an operating-system fault or original machine code.
Controlled selector changes do not prove arbitrary concurrency. Unspecified fixture memory contains zero, not a general memory guarantee.
Private-frame aliases, general faults, all integer states, the larger model-reset pair, full activation, and runtime equivalence remain unproven.

## Default transition address

`default_session_transition_0055a610` recovers the complete body at `0055A610..0055A615`.
Its two native instructions return address `00C069D7` in EAX, then return without argument cleanup.
It does not read a pointer from that address.
The C++ body returns the address of an undefined unsized byte view as a `SessionTransition*`.
That view establishes no storage owner, initialization, or object extent.
The networking total becomes 613 bodies. The project total becomes 3,878.

Both shared library builds pass.
Static qualification binds all six original bytes, both exact compiled bodies, and their canonical address relocations.
Both archives retain one new provider and one preceding background-request getter provider.
Debug adds a balanced EBP frame. Release retains the immediate-address load and RET.
Neither form changes flags or other registers. No assembly, import, source unit, or CMake entry enters this body.
Private evidence remains in `.local/network/session-events/transition-address-v1` and the existing event exports.

Activation and deactivation retain their real pending packets across this no-argument getter.
Those callbacks remain unrecovered. Transition behavior, complete state ownership, protected frame aliases, faults, and runtime compatibility remain unproven.
No behavioral test or original code runs for this address-only body.

## Event dependency frontier

Static captures cover four complete bodies at `00504F30`, `00501A40`, `00501B00`, and `005AE3F0`.
They contain 225 bytes and 69 instruction rows. Independent inspection checks every byte and eight unchanged input fingerprints.
The scene hook tail-jumps through virtual slot eight with its original return packet.
The recycle helper reads one pointer argument and performs two ordered stores. It does not read the caller's pending `0x68` word.
Recording paths retain the actual mode reads, real allocation providers, direction-flag-dependent fills, and callback-scan tail.
Private addresses, evidence, and limits remain in `.local/network/session-events/event-provider-frontier-v1/PLAN.md`.
These bodies remain unrecovered. Compiled equivalence, ownership, provider effects, and full event behavior remain open.

### Native scene hook contract

The missing hook `00504F30..00504F3F` contains sixteen bytes and six instructions.
Four bounded CALL witnesses establish paths from activation through `00502B50` and deactivation through `005024A0`.
They do not qualify the complete caller bodies.

The hook reads the full unaligned receiver DWORD at `00B8E91D` into ECX, then tests that captured value.
The null route retains incoming EAX and EDX, zero ECX, and zero-TEST flags through plain RET.
The nonnull route reads the receiver's table into EAX, then jumps through memory at table offset eight.
That tail adds no return word.
At provider entry, the original stack packet, table EAX, receiver ECX, incoming EDX, and nonzero-TEST flags remain.
The table read and slot read remain separate fault stages.

The receipt is `.local/network/scene-hook-00504f30-contract-v1/audit-01.json`.
Its SHA-256 is `848f0215a6f81ea124135f1853cc4c5e14507dbb0189d27914b8b542d4ae23e0`.
All 24 input identities match. Thirty-four changed-input controls fail.
The fixed annotations establish neither an independent x86-semantics proof nor the unknown provider's effects.
No source, original class layout, receiver owner, slot target, normal build, runtime execution, or recovery credit follows.

### First private scene-hook match

The first readable C++ proposal emits the complete sixteen-byte hook in private Debug and Release objects.
Both instruction sections contain `8b0d0000000085c974058b01ff6008c3`.
Their sole `DIR32+2` relocation selects the undefined receiver word at `00B8E91D`.
Binding that operand reproduces the native body at `00504F30..00504F3F`.

The null route preserves ambient EAX. The nonnull route retains table EAX and receiver ECX through the memory tail jump.
The emitted instructions also retain the separate read-fault states, TEST flags, and original return packet.
Neither object adds a helper, storage owner, virtual-table definition, frame, or extra return word.
Each complete object has five sections, nine primary symbol records, and ten contiguous physical regions with combined file and section headers.
The Release `.debug$F` section and its relocation remain part of the retained object.

The compiler receipt is `.local/network/scene-hook-00504f30-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `157d9cec7e86dc840654d353f6499837cfb24359176091466224afb8a13a69bd`.
All 46 compiler inputs and fourteen outputs retain their recorded identities.
Both fixed compiler commands return zero without a link or runtime execution.
The separate full-object qualification receipt is `.local/network/scene-hook-00504f30-compile-v1/inspection-01.json`.
Its SHA-256 is `0dff558fbbc91976842a571913c001cc8bd39498a4399c5e1ee2e9d3b054443e`.
All 66 input identities remain unchanged. Thirty-eight changed-input controls fail in each configuration.
An independent static review checks the receipt, all input identities, complete objects, and retained native contract without a mismatch.

The virtual class and void declaration describe only an ABI source view, not recovered original types.
Receiver ownership, lifetime, table contents, slot implementation, complete callers, normal adoption, and final component compatibility remain unqualified.
No normal adoption or recovery count changes follow from this private qualification.

### First normal scene-hook trial stopped

The exact private source and header enter a normal trial through one new CMake source item.
Both library builds finish with zero warnings and errors.
The strict qualifier stops at the unexpected old `game_main.obj` payload change. No normal qualification receipt exists.

Both hook objects retain the complete sixteen-byte native body and genuine receiver-word binding.
Separate read-only checks cover both complete objects and the unchanged house metadata policy.
The original qualifier stopped during Debug archive comparison, before its Release object checks.
Those separate checks do not convert the failed trial into a qualification.

Both old callers retain all 984 executable bytes, all 91 relocation records, raw symbols, and exact data layouts.
Debug changes its COFF timestamp, two `.debug$T` bytes, and eight `.chks64` bytes.
Release changes only its COFF timestamp. This non-MASM member has no timestamp allowance in the frozen gate.
Both logs compile `game_main.cpp` alongside the new hook source.
The unchanged restored source has a newer timestamp than the accepted objects, consistent with that recompilation.

Each archive contains 1,728 members, including the new hook, eleven allowed MASM timestamp changes, and the unexpected caller change.
The other 1,715 old member payloads remain exact, with unchanged old names and order.
All 66 private and 173 protected input identities remain current.
The accepted 4,005-file baseline remains preserved in root34.

The local trial evidence is `.local/network/scene-hook-00504f30-normal-gate-v1`.
Its scripts, manifests, logs, objects, and archives remain unchanged after the failed qualifier.
The two added canonical files and CMake entry remain an uncommitted, unqualified trial.
No compiler retry, weaker gate, source-body credit, or component qualification follows.

### Native scene-receiver publication and clear

Publication `00504E90..00504ED5` contains seventy bytes and twenty instructions.
Two bounded caller prefixes reach it at `00504F8D` and `0050539D`.
They do not establish complete caller equivalence.

The body samples `00B8E59E` before it saves ESI, then samples `00B8E5A2` after that stack write.
A zero first sample reaches the genuine provider `00501F20`, with provider-entry ESP eight bytes below entry ESP.
After an ordinary provider return, the body samples `00B8E586` before it tests returned EAX, even for zero.
The receiver then comes from actual post-provider ESI, not an independently guaranteed saved receiver.
The provider's nested `00501EE0` route remains unresolved.

Successful publication interleaves its two public-word reads with receiver stores at offsets eight and twelve.
It then stores one at offset four and the captured public words at offsets sixteen and twenty.
Only then does it publish the receiver through `00B8E91D`.
The final POP and `RET 8` read the actual saved and return slots, including any earlier alias effects.
The raw EAX result and final TEST flags describe different captured values.

Clear `00504EE0..00504EEA` contains eleven bytes and four instructions.
It clears full EAX before either store, then writes zero through receiver offset four before it clears `00B8E91D`.
The two DWORD stores remain separate even when their addresses coincide.
The function does not check whether its supplied receiver equals the published receiver.
Its actual incoming reach remains unresolved. It has a plain return and retains the XOR flags.

The audit receipt is `.local/network/scene-hook-lifecycle-frontier-v1/audit-01.json`.
Its SHA-256 is `25382f22b113db32a0cc17d422e2c4f391ddde6ad7f8254ca856bc2df2b73d3d`.
All 58 input identities match. Ninety-eight changed-input controls fail, and independent inspection agrees with the retained bytes and contract.
The fixed annotations are not an independent x86 emulator or proof of provider effects.
No source recovery, receiver owner, lifetime protocol, original prototype, or component qualification follows.

### Native scene recycle contract

The missing helper `005AE3F0..005AE3FF` now has a checked sixteen-byte contract with six instructions.
It captures the pointer at `00E7D0B0`, then the first public word, then the old link through the captured pointer.
It stores that link through the captured node before it stores the node through the captured pointer.
Both DWORD stores remain separate, including alias and fault cases.
The final EAX, ECX, and EDX retain the captured cell, node, and old link respectively.
Incoming arithmetic flags survive the actual plain return.

The helper neither reads nor consumes the pending second word `68h`.
The retained callers remove both public words themselves.
Actual calls `005AE453` and `005AE623` reach this body. Thunk `005BB370` reaches the former caller through `005AE400`.
The separate event-table witnesses do not establish a direct activation-to-scene or deactivation-to-scene call path.

The receipt is `.local/network/scene-recycle-005ae3f0-contract-v1/audit-01.json`.
Its SHA-256 is `71f8c602ec5e963e338cc6ce98bb21364e0f52f5c3883cc2998a2227f1d84aec`.
All 26 input identities match. Thirty changed-input controls fail.
Independent inspection agrees with the original bytes, both caller packets, thunk, event cells, ordered accesses, registers, and flags.
The fixed ledger is not an independent x86-semantics proof or complete lifecycle model.

Both earlier private drafts remain rejected or unqualified. This audit neither retries nor requalifies them.
No source implementation, storage owner, normal build, runtime execution, or recovery credit follows.

## Scene free-cell initializer

`initialize_scene_free_cell_005ae3c0` recovers the complete eleven-byte leaf at `005AE3C0..005AE3CA`.
It stores address `00E7B688` in word `00E7D0B0`, then returns without changing registers or flags.
It does not read that address's contents or initialize the pool nodes.
The original table slot at `0071E1DC` names `005AE3B0`, whose direct jump reaches this complete store/RET path.
Five following padding bytes precede the next known entry. Ghidra has no typed function owner for this leaf.
The boundary comes from that explicit entry/path evidence, not a guessed window or a new function annotation.

The readable body uses one volatile uintptr_t assignment and two undefined, unsized byte views.
It defines no storage owner. The networking total becomes 614 bodies and the project total becomes 3,885.
Both normal library builds pass without warnings or errors.
Static qualification checks the complete fifteen-byte Debug body, eleven-byte Release body, both indexed address fields, and unique archive providers.
Debug adds only a balanced EBP frame under normal valid, disjoint private-stack conditions.
All sixteen previous compiled bodies per configuration in the three rebuilt units retain their bytes and relocation contracts.
Both complete archive symbol inventories retain every previous non-section definition and add only this initializer.
Private evidence remains in `.local/network/session-events/free-cell-adoption-v1` and the preceding initializer frontier captures.

The larger pool provider, startup registration chain, allocation/recycle bodies, and complete event behavior remain unrecovered.
Private-frame aliases, faults, asynchronous effects, complete ownership, and runtime compatibility remain unproven.
No behavioral fixture or original code runs.

## Formatted queue getter

`client_formatted_queue_0055c810` recovers the complete six-byte body at `0055C810..0055C815`.
It loads address `00C06808` into EAX and returns, without a data read or a change to other registers or flags.
Direct PE byte checks establish that operand and boundary. The original executable has stripped relocations.
Retained callers connect this queue with formatted client text writes and menu text reads.
The source name describes that role. It is not an original symbol name.

The readable source reuses the existing client-text unit and messageQueue declaration.
Its new unsized external view defines no storage, object size, initializer, or data owner.
No assembly, import, source unit, or CMake entry changes.
The networking total becomes 615 bodies. The project total becomes 3,886.

Both normal library builds pass without warnings or errors.
The complete compiled bodies contain ten Debug bytes and six Release bytes, with one exact address relocation each.
Debug adds only a balanced EBP frame. Neither executable body calls a helper.
Static checks bind unique physical archive providers and preserve all eight earlier bodies per configuration in both rebuilt units.
Private evidence remains in `.local/network/formatted-queue-getter-v1`.

The final snapshot preserves all 3,522 selected build files, with unchanged excluded-directory identities.
The queue owner, startup composition, RTC lifecycle, arbitrary aliases, faults, and complete component compatibility remain unproven.
No behavioral fixture, original code, or recovered runtime runs for this getter.

## Earlier static queue initializer probe

The complete native body at `00559DC0..00559E07` contains 72 bytes.
Six ordered DWORD stores clear capacity and storage fields for queues at `00C067EC`, `00C06808`, and `00C06824`.
The body does not clear their ring descriptors.
Three direct calls precede a tail jump, which the decompiler hides.
Both nine-byte native holder-clear providers preserve the flags from the initial XOR.

Two isolated private C++ probes compile. Complete instruction and relocation inspection rejects both as fully recovered bodies.
Release retains the call/tail-jump sequence but omits the flag-setting XOR.
A later exact COFF check binds all 100 Release bytes, fourteen relocation fields, and both nine-byte shared providers.
With incoming carry equal to one, those compiled bodies preserve one while the original returns zero under normal completed accesses.
Debug adds a frame, stack comparison, and RTC call, and replaces the tail jump with a call/return sequence.
Private evidence remains in `.local/network/queue-static-initializer-v1`.
The source draft remains private and uncounted. No queue owner or complete startup contract is established.
No link, original code, or recovered runtime runs.

## Static queue initializer

`initialize_static_queues_00559dc0` now recovers the complete 72-byte body at `00559DC0..00559E07`.
The descriptive source name is not an original symbol name.
Scoped compiler controls retain the initial XOR, six ordered DWORD stores, three calls, and final tail jump in readable C++.
Both normal library configurations match every native byte after the fourteen exact symbol relocations receive their recorded native addresses.
Neither body adds a frame, runtime-check call, or extra executable instruction.

The existing client-text unit contains the body. Its header adds the function declaration and one unsized queue view.
No storage, inferred object extent, assembly, import, source unit, or CMake entry enters this change.
The networking total becomes 616 bodies. The project total becomes 3,889.

Both normal library builds pass with zero warnings and errors.
Static checks retain all nine previous bodies and their relocations across the two rebuilt units per configuration.
Each archive contains one physical initializer provider. All 1,697 other member payloads per archive remain byte-identical.
Independent inspection covers every executable byte, including 24 and 35 Debug alignment bytes in the two units.
The CodeView inventory reports no unreviewed record. Complete metadata semantics and external PDB graphs remain outside this gate.

The first archive check fails on LLVM's member-name delimiter after its Debug code and payload checks pass.
The failed source and receipt remain unchanged. A separate correction accepts the observed `archive[member]:` format and uses fresh output paths.
The later report SHA-256 is `abbe43bdb5e3b0c29418fe35be4556a5b4dae2f875bdf95919b8ba01405729ee`.
Private evidence remains in `.local/network/queue-static-initializer-shared-v1` and the preceding size-optimized probe.

The final snapshot preserves all 3,524 selected build files. Independent inspection matches 7,048 source/copy identities and 24 qualification inputs.
The earlier CRT table and wrapper observations establish selected startup links, not complete startup execution or registration success.
The holder providers still need separate fault and intermediate-state composition evidence.
Queue ownership, complete startup and shutdown, arbitrary aliases, faults, asynchronous events, and component compatibility remain unproved.
No behavioral fixture, original executable, DLL, provider, or recovered runtime runs for this change.

### Queue storage frontier

Static inspection binds three actual calls at `0055D174`, `0055D188`, and `0055D19C` to the real messageQueue initialization import.
Their receivers are `00C067EC`, `00C06808`, and `00C06824`. Each call passes capacity 512 and its distinct native buffer address.
All three reach import tail `005CFCD8` and IAT cell `006E96EC`, which names `rts.dll:?init@messageQueue@@QAEXHPAE@Z`.

The selected queue and buffer windows lie entirely in the virtual-only part of `.data`, without file-backed payloads.
These observations do not prove logical storage extents, earlier callback effects, ownership, or complete initialization of the containing 647-byte function.
Private evidence remains in `.local/network/queue-storage-frontier-v1`, with report SHA-256 `a61a36ecc3cde957adaf8d89663e8b5eede9eaa00167b886aa732e5559168c58`.
No storage definition or recovery count enters this packet.

### Private queue lifetime paths

Three readable C++ candidates cover the CRT entry at `00559DB0`, registration at `00559E10`, and callback at `00559E20`.
Both isolated configurations reproduce all 62 selected native bytes after twelve relocation fields receive their recorded native addresses.
The objects contain only the three expected code bodies, without extra executable bytes. Seventeen compile inputs and ten qualification inputs remain unchanged.
Private evidence remains in `.local/network/queue-static-lifetime-v1`, with report SHA-256 `c2dfa9debd61f0d5e400ced42e50852503ff5ca00c9eec1957d71f423d453df3`.

The typed catalog lacks separate owners for the wrapper and callback. Their entry evidence comes from the CRT slot and callback pointer.
Shared builds, archive providers, provider composition, complete ownership, and full startup/exit behavior remain unqualified.
The candidates remain private and uncounted. No original code or recovered runtime runs.

### Canonical client queue reference

The native background callback pushes `00C067EC` at `0055CF09`, then calls through `0074DAF8`.
The queue getter at `0055C800` and initializer at `00559DC0` also use `00C067EC`.
Shared source previously gave this one native address two unresolved linker names in the core and network namespaces.
The background callback now uses `network::client_message_queue_00c067ec`, and the duplicate core declaration is gone.
This two-file correction adds no array, pointer owner, import, export, adapter, CMake entry, or recovered body.

The preceding static census retains nine native byte ranges and twenty unchanged selected inputs.
Its report SHA-256 is `e80bbc32109b6b4c5c51a7253f329fa01cce78a4398931bdd37b27153e00495f`.
That source census describes the state before the intentional correction. Its historical expectations remain unchanged.

Both normal library builds pass with zero warnings and errors. Each archive contains 1,699 members.
All 1,560 unaffected member payloads remain byte-identical in each configuration.
The 139 rebuilt members retain all 713 function byte sequences, executable padding, runtime data, directives, and RTC data.
Only the background callback's queue relocation changes, at Debug offset `33` and Release offset `1F` (hexadecimal).
Both new relocations select the same unresolved queue symbol already used by the getter and initializer.
There is no new queue definition or common allocation.

The first code/data audit stops on an uninitialized section with no raw payload. Its failed receipt remains unchanged.
A separate bounded reader accepts only four pinned before/current objects with the same 176-byte section and nine existing symbol extents.
It records the payload as absent, not as file-header bytes or synthetic zeros. All other unsupported forms still fail.
The checksum metadata retains every byte and changed offset, without a claim about its algorithm or meaning.
The final code/data report SHA-256 is `e44b281bed1d00f7aa83ee56dcdafa43901db196f6b6b7412cfbdf286df12e1c`.
This result does not accept whole objects or complete metadata semantics.

Independent inspection matches all 581 current qualification inputs and all 7,048 final source/copy identities.
The final snapshot preserves 3,524 selected files. All six excluded top-directory identities remain unchanged.
Private evidence remains in `.local/network/queue-alias-shared-v1`. No original executable, provider, or recovered runtime runs.
Storage ownership, archive-index semantics, final address mapping, and drop-in compatibility remain unproved. The project total remains 3,890.

### Third static queue getter

`message_queue_0055c820` recovers the complete six-byte body at `0055C820..0055C825`.
The descriptive source name is not an original symbol name.
The body returns address `00C06824` without a queue-content read or a flag change.
It uses the existing unsized queue declaration and the existing frame-free source block.
The change adds one declaration and one return, without assembly, storage, imports, exports, or a CMake entry.

Both isolated objects and both normal library objects contain `B8 00 00 00 00 C3`.
Their single `DIR32` relocation starts at byte one and targets `message_queue_00c06824`, with width four and addend zero.
Assigning that symbol its recorded native address reproduces all six original bytes, `B8 24 68 C0 00 C3`.
This comparison does not prove an original PE relocation record or a final replacement address map.

Both normal builds pass with zero warnings and errors. Each archive contains one external getter definition.
The three changed members retain all sixteen previous bodies and their code relocations in each configuration.
Full executable sections retain the old gaps. Debug adds ten alignment bytes and shifts only the existing initializer.
Runtime data and directives retain their previous bytes and relocations.
All 1,696 other member payloads remain byte-identical in each archive.
One copied-object opcode change fails the exact getter check. It changes no file and supplies no broad test coverage.

Private evidence remains in `.local/network/third-message-queue-getter-v1` and `.local/network/third-message-queue-getter-shared-v1`.
The shared report SHA-256 is `1f3a81ac415c17fd760d938e79c2e0e56ab564a257e72cf6788b747b01bef0d9`.
Independent inspection matches all 38 current qualification inputs and 7,048 final source/copy byte identities.
The final snapshot preserves 3,524 selected files. All six excluded directory identities remain unchanged.

Metadata semantics, archive indexes, storage ownership, final address mapping, and whole-component compatibility remain unqualified.
No behavioral fixture, original executable, DLL, provider, or recovered runtime runs.
The networking total becomes 617 bodies. The project total becomes 3,891.

### Static queue lifetime entry and exit

Three complete bodies now surround the existing static queue initializer in the client-text unit.
Their descriptive source names are not original symbol names.

| Native range | Bytes | Source function |
| --- | ---: | --- |
| `00559DB0..00559DB9` | 10 | `initialize_static_queue_lifetime_00559db0` |
| `00559E10..00559E1B` | 12 | `register_static_queue_exit_00559e10` |
| `00559E20..00559E47` | 40 | `release_static_queue_holders_00559e20` |

The original CRT slot at `0071D780` contains `00559DB0`. The wrapper calls initialization, then tail-jumps to exit registration.
Registration supplies callback `00559E20` to the existing native CRT registration interface.
The callback releases four existing holders in reverse initialization order, with the native final tail jump.
The typed catalog lacks separate wrapper and callback entries. The actual slot and callback pointer establish their selected entry paths.

Both normal builds pass with zero warnings and errors.
All 62 body bytes match the original file after twelve exact relocation fields receive their recorded native addresses.
Each archive contains one external definition for each new function.
The existing initializer has an explicit noinline attribute to retain its native call edge. Its 72-byte body remains unchanged.
All seventeen previous bodies in the three changed members retain their bytes and code relocations per configuration.
Complete executable checks also retain the old gaps and account for twenty new Debug alignment bytes.
Runtime data, directives, and significant symbols retain their expected values, apart from the three required provider references.
All 1,696 other member payloads remain byte-identical in each archive.

Source review corrects a tuple/list comparison before the qualifier runs. The frozen earlier version remains unrun, not failed.
One in-memory wrapper opcode change fails the exact body check without a file mutation or broad test claim.
The shared report SHA-256 is `9d8046ada4e8f6882d27155066dabd76c9ed032648eb2916126284fb2f54a404`.
Independent inspection matches all 47 current qualification inputs and 7,048 final source/copy byte identities.
The final snapshot preserves 3,524 selected files, with all six excluded directory identities unchanged.
Private evidence remains in `.local/network/queue-static-lifetime-v1` and `.local/network/queue-static-lifetime-shared-v1`.

The change adds no assembly, storage, import, export, source unit, or CMake entry.
It adds no CRT table definition and does not prove successful registration or complete startup and shutdown.
Metadata semantics, archive indexes, holder composition, ownership, final mapping, and component compatibility remain unqualified.
No original executable, DLL, provider, behavioral fixture, or recovered runtime runs.
The networking total becomes 620 bodies. The project total becomes 3,894.

## Record move provider boundary

The private record move at `00540F00..00540F20` remains unqualified and uncounted.
It calls the existing Main move provider at `006C5390`, not host `memmove` or a timestamp helper.
Its source retains the provider's actual returned EAX before the destination-field update.

Both captured CRT objects match the complete native interval `006C5390..006C56C4` after 46 DIR32 fields receive their native bindings.
That interval contains 821 bytes, including inline tables and padding. The 664-byte function-index entry alone does not cover it.
Both captured archives contain one move provider, with member payload identical to its standalone object.
The later menu relay build leaves those member payloads unchanged.
These checks qualify neither the private caller's emitted state nor object metadata or component compatibility.

Evidence remains in `.local/network/record-move-current-provider-v1/REVIEW.md` and `build-boundary.md`.
The review SHA-256 is `ec11d7f93f2b5047ab1536522b132329e20a4ad8fbfc8488bccf939ec2c2bfea`.
Preservation `root-50` retains the captured inputs without changes to historical expectations.
No new recovered body, original runtime, or recovered runtime follows from this audit.

## Private double-pool initializer check

The initializer at `0040C1F0..0040C27C` has a new private candidate with narrow dependencies and direct volatile field accesses.
Both configurations compile once and emit the same 235-byte body, compared with 141 native bytes.
Top-level volatile parameters do not prevent scratch reuse: the code privately overwrites the actual storage, byte-budget, and count argument words.
Its early byte-budget/count reads and late storage read retain their original slots, but that fact does not repair the later writes.
The source remains private and unqualified, without recovery credit.
The inspection receipt is `.local/network/double-pool-initializer-readable-v1/inspection-01/result.json`.
Its SHA-256 is `ee6d74edeba3586fe93ff75361a3f8e48afd592a32744838a2a0c8c828bed969`.
Independent inspection matches all 49 current inputs. No original component or recovered runtime runs.

## Recording backlink leaf

`previous_record_00501ee0` supplies Main `00501EE0..00501F11`, fifty bytes and eighteen instructions.
The source name describes the observed operation, not an original symbol name.
The leaf returns zero for a null address or zero WORD at address plus two.
Otherwise, it subtracts that unsigned WORD before it reads the base at `00B70DB0`.
An unsigned result below the base receives the wrap adjustment from `00B70DB8` minus the captured base.
The source retains raw DWORD arithmetic, conditional reads, register state, flags, and native fault stages without extra memory writes.

The first readable C++ candidate compiles to forty-eight bytes in both configurations.
It changes EDX, moves the base read before the subtraction, and changes register state at fault boundaries.
That candidate remains private and rejected despite its matching numeric expression.
The adopted body uses the existing MSVC x86 native-ABI mechanism only for this leaf.
It adds no helper, state definition, initializer, or absolute-address fallback.

The base reuses `nr::physics::default_model_word_00b70db0` in unchanged `model_select.obj`.
The end-address declaration remains undefined. Numerical proximity does not establish a shared C++ allocation.
Native stores at `00501D6E` and `00501DB2` establish mutable DWORD state at `00B70DB8`.
Those stores establish neither complete storage ownership nor initialization and shutdown guarantees.

Eight original CALL sites reach this leaf: `00501637`, `00501F4F`, `00502225`, `005026E1`, `00502934`, `0050350C`, `00504E0F`, and `0050728C`.
The retained deactivation route reaches it through `005BB2F0`, `005024A0`, and `00502690`.
These edges establish real consumers, not recovery of the complete callers.

Both private configurations compile once, and both normal library builds pass.
All four native-ABI objects match the complete original body after two exact DIR32 bindings at offsets 28 and 38.
The original Main image strips relocations and has no base-relocation directory. This check claims no original HIGHLOW records.
The combined check retains all six complete physical objects, including the failed readable pair.
Their linker directives contain only the expected CRT and OLDNAMES defaults.

Each normal archive contains 1,707 members and one new leaf provider.
All 1,695 old non-MASM payloads remain byte-identical, in their prior order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The base retains one provider at BSS offset twelve. The end-address symbol has no provider and one undefined reference.
Private-to-normal differences affect only the recorded debug/checksum metadata and associated section auxiliary records.

The combined receipt is `.local/network/record-backlink-combined-gate-v1/qualification-01.json`.
Its SHA-256 is `5a82ec7db0a6a25a4b646ccad636b836e7554527d76de11c1e12cb02a652c42c`.
Independent inspection matched all 96 input identities after the check.
The pre-build snapshot retained 3,957 files. Independent inspection matched all 7,914 source/copy identities before the shared edit.
The snapshot receipt SHA-256 is `1a83b7e818a4b3cbb3fbc6d8bca193a1b5a87d10943d44b10c37ecab6d4bf43c`.
This bounded evidence does not establish complete metadata semantics, archive indexes, or external-write coverage.

The networking total becomes 621 bodies. The project total becomes 3,916.
End-address storage, recording lifecycle, complete callers, final linking, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

## Private recording-selector check

The next recording dependency is `00501F20..00501F5D`, a complete 62-byte selector with one call to the recovered backlink.
Independent inspection reads all seventeen direct CALL instructions from the original file and resolves each target to this selector.
Its deactivation caller sometimes leaves two pending traversal arguments on the stack before this no-argument call.
The native selector preserves that packet and creates only its own backlink argument below it.

One readable C++ candidate compiles once per configuration. Both objects contain the same 63-byte body.
The candidate retains the volatile DWORD read order, signed phase comparison, incoming EDX, and lack of private scratch writes.
Its boundary/base comparison also produces the same comparison flags.

However, it puts the boundary in ECX and the base in EAX, opposite the native register roles.
A base-read fault therefore retains zero in EAX instead of the boundary address.
The later phase load replaces ECX, which must retain the base on direct returns and at the backlink call.
These state differences reject the candidate, not the one-byte size difference alone.

The candidate remains private. The four new state declarations remain undefined and add no shared storage.
The existing backlink's end-address dependency also remains unresolved.
The source already sequences the reads, so equivalent expression rewrites do not supply the missing physical-register constraints.
No syntax sweep or assembly fallback follows from this check.

The complete-object receipt is `.local/network/record-selector-readable-inspection-v1/inspection-01.json`.
Its SHA-256 is `f90e4202ff87fbde4e3c4d15eaf1d056e89e553f3c6fa23a124a8c21f836a3df`.
Independent inspection matched all 69 input identities afterward, including the compile receipt's 47 rows across 45 distinct paths.
The receipt retains fourteen compiler outputs, both full physical objects, seven exact relocation bindings, and the seventeen original caller instructions.

The networking total stays 621 bodies. The project total stays 3,916.
No normal build, original component, or recovered runtime runs for this private check.

## Mini and micro version exports

`productMiniVersion` supplies RTS `100149E0..100149E5`, six bytes and two instructions.
Its original export name is `?productMiniVersion@@YAHXZ`, ordinal 259.
`productMicroVersion` supplies RTS `100149F0..100149F5`, also six bytes and two instructions.
Its original export name is `?productMicroVersion@@YAHXZ`, ordinal 258.
Original PE checks match both complete bodies, names, ordinals, and HIGHLOW operand relocations.

Each query loads one signed DWORD into EAX, then returns without argument cleanup.
The load preserves every other general register and all flags. It precedes the return-slot read.
No helper, frame, scratch write, conversion, or new data definition occurs.
The readable functions use the existing four-DWORD `rts_product_version_numbers_10058b30` array at indices two and three.
Its sole provider remains `rts_product_version.obj`, with a sixteen-byte BSS extent at offset zero.
The existing major and minor queries read indices zero and one.

The narrow header repeats the canonical array declaration without changing the broad runtime header.
The version-owner and initializer members retain their complete prior payloads.
All old array symbols and relocation records remain exact. Only the new query member adds references.
Each new body has one DIR32 binding to the array, with addends eight and twelve respectively.
Final array placement, producer behavior, initialization, and complete lifetime remain separate checks.

The private unit compiles once per configuration. Both normal library builds also pass without warnings or errors.
All four complete physical objects retain the exact six-byte bodies and original C++ function identities.
Debug contains one ten-byte CC padding gap. Release uses two separate six-byte COMDAT sections.
The physical checks cover ten regions per Debug object and fourteen per Release object.
Private-to-normal differences stay within recorded debug/checksum metadata and associated section auxiliary fields.
Changed-instruction and changed-addend checks reject both mutations in each configuration.

Each normal archive grows from 1,711 to 1,712 members, with one provider for each new function.
All 1,700 old non-MASM payloads remain byte-identical and retain their names and order.
Eleven named MASM members differ only in their four-byte timestamps.

The combined receipt is `.local/network/product-version-queries-combined-gate-v1/qualification-01.json`.
Its SHA-256 is `f9739734b05a8673d82f10df0e36f8de3c6fb3a3f5de2bd3e57814c034f63397`.
Independent inspection matches all 79 current input identities, including fourteen compiler outputs.
The compile receipt retains 44 input rows across 42 distinct paths. Its wrapper and proposal each retain one duplicate row.

The pre-edit snapshot retains 3,967 build files. Independent inspection matches all 7,934 source/copy byte identities before the edit.
Its receipt SHA-256 is `d875d68a1f0a2e5a7fe3ba259ae90956d0cb2ceceb306e05593e2efdbc383309`.
These bounded checks do not establish complete metadata semantics, archive indexes, external-write coverage, or all callers.
The networking total becomes 623 bodies. The project total becomes 3,926.
Final export publication and drop-in compatibility remain unqualified. No original component or recovered runtime runs.
Original files and private evidence remain local and untracked.

## Record-bank initializer: native route and rejected candidates

The original initializer at `00415050..00415070` supplies the missing nonzero free-byte setup before record insertion.
Its complete 33-byte body clears EAX before four ordered DWORD stores.
It writes `8000h` to `007A67B1`, zero to `0079CFA9` and `0079CFAD`, then table address `006ECE00` to `0079C5B8`.
The stores preserve the XOR flags and the other registers. Each store can fault after the preceding instructions complete.
The existing `startup_background_0079c5b8[]` declaration remains an unresolved address view, not a bank allocation or complete owner.

CRT cell `0071B364`, index 217 in the retained table, contains wrapper address `00415040`, not the initializer address.
That wrapper calls the initializer, then tail-jumps to `00415080` for exit registration.
Independent original-byte reads match the initializer, table cell, and wrapper transfers.
This conditional route does not prove successful earlier callbacks, runtime traversal, or complete CRT lifetime.

A later complete byte check resolves the exit callback at `00415090`: its entire body is one near `RET` instruction.
It performs no bank cleanup. It reads the return word and advances ESP by four, without changing arithmetic flags or non-stack general registers.
The twelve-byte registrar at `00415080` pushes this callback, calls `006C4F40`, pops ECX, then returns.
This exit registration supplies no additional bank owner or resource lifetime evidence.
The capture remains in `.local/network/record-bank-exit-contract-v1/evidence-01.json`, with SHA-256 `3c56765bbc2a11a964b70c46ddc6c160d61de99416fd5800eba2cd3f3a4e7967`.
Its five input pins match. The accompanying assessment explicitly excludes ESP and EIP from the non-stack register count.

Two isolated readable candidates compile in both configurations but fail complete native-body checks.
The first uses a void callback view. Its 41-byte output never clears EAX or changes the incoming arithmetic flags.
The second uses the observed DWORD return value and adds `return 0`, without another store or compiler-control change.

Its 43-byte output clears EAX only after the first store. At a first-store fault, its EAX and flags can differ from native state.
Both candidates use immediate zero stores instead of the two native stores from EAX.
Matching source objects require DIR32 fields at offsets 4, 13, 18, 24, and 28 with the five original address bindings.

Both full-object inspections retain raw bytes, sections, metadata, physical regions, symbols, auxiliary records, strings, and relocations.
Each object has nine contiguous physical regions, without a state definition, helper, frame, padding, or runtime instrumentation.

The first inspection retains 72 unchanged input identities. Its receipt SHA-256 is `a5a0c5ceb80b45c14a21e86c212f9719c10bfe4be9c8854a9e19274653872a4c`.
The second retains 102 unchanged input identities. Its receipt SHA-256 is `299a941a0687819e787d11a127f82ce53ce55d00ca8c7b985d9af79a1174744e`.
The receipts remain in `.local/network/record-bank-initializer-00415050-v1/inspection-v1` and the corresponding `v2` directory.

Both candidates remain private and rejected. No further variant, new owner, shared source, or recovered-function credit follows from these results.
Complete metadata semantics, unaligned typed access, source lifetime, final mapping, and component behavior remain unqualified.
The project total stays 3,926. No original component or recovered runtime runs.

## Private session callback-scan check

Main `005AB3C0..005AB3E3` and `005AB3F0..005AB413` each contain 36 bytes and seventeen instructions.
The real recording tails at `00501B28` and `00501B72` reach these scans with their original return packets.
Each scan reads a fresh target from its callback column, passes one cdecl index argument, and advances by 36 bytes.
The native signed address comparison covers 256 slots under the ordinary callback convention.
The source declares four undefined address views, not an owned registry or immutable callback snapshot.

One fixed private compile pair succeeds. Each emitted function contains 43 bytes rather than 36.
The compiler moves the initial slot-address load before the index clear and inserts a seven-byte NOP before the loop.
The complete callback-loop suffix matches the native bytes after address binding.
Under recognized NOP behavior, the first target read has the same registers, arithmetic flags, saved words, and stack depth.
The changed initialization order alone does not establish a register or target-read fault mismatch.
Instruction-fetch behavior, CPU support, asynchronous observations, address mapping, and final PE placement remain unproved.

The unchanged byte gate fails for both functions in both configurations. The source remains private and unqualified.
Debug also contains five CC padding bytes between its two functions. Release uses two separate executable sections.
The full-object receipt is `.local/network/session-events/callback-scans-compile-v1/inspection-01.json`.
Its SHA-256 is `ca80e55ba0a2b0cdd53c5bf45c162e9a117eb560ddf8172f1d61677eed924edf`.
Independent inspection matches all 56 inputs, including 39 compile inputs and fourteen outputs.
Complete physical objects, metadata, symbols, auxiliary records, strings, bindings, and mutation controls remain retained.
No variant, state owner, normal build, recovery credit, or runtime execution follows from this check.

## Empty recording exit: byte check and instruction semantics

The actual callback at `00415090` contains only `C3`, a near RET. It is not a missing-cleanup placeholder.
One ordinary empty C++ callback compiles once per configuration, but both objects contain `C2 00 00`, or RET with zero argument cleanup.
The unchanged one-byte gate therefore fails. Both complete objects have no executable relocation, helper, or data owner.

The separate instruction-semantics review compares these two complete near returns, not arbitrary code sequences.
Both pop the same four-byte return word. The candidate's additional zero stack adjustment does not change the stack result or arithmetic flags.
This argument requires matching 32-bit stack and control state, accessible immutable instruction bytes within the code-segment limit, and a checked entry-address relation.
It does not establish identical code bytes, instruction-fetch boundaries, interior entries, code inspection, timing, or final PE mapping.
The review also distinguishes instruction-local arithmetic flags from common system effects such as resume-flag clearing.
The primary operation reference is the [Intel instruction manual](https://www.intel.com/content/dam/www/public/us/en/documents/manuals/64-ia-32-architectures-software-developer-vol-2b-manual.pdf), pages `4-553`, `4-554`, and `4-561`.

The complete-object receipt is `.local/network/record-bank-exit-readable-v1/inspection-01.json`.
Its SHA-256 is `e1afe8af40deaef199e0a222d826c533d3cf13f9d9c128d99baa373228211470`.
It retains 35 unchanged inputs, nineteen compile inputs, fourteen outputs, and both complete physical objects.
The independent assessment and system-flag addendum remain in `.local/menus/ret-zero-semantic-review-v1`.
Their separate capture SHA-256 is `c6bb60d0ce3eff554c42a16228e5ffe20096552ceaced20ec61a2ad09f7eef51`.

The byte-exact result remains false, while the conditional instruction-semantics comparison passes.
Deployment premises, complete metadata semantics, source adoption, and recovery credit remain unqualified.
No variant, normal build, original component, or recovered runtime follows from this private callback check.

## Private record-interface wrapper check

The native wrapper at `00540B80..00540B92` contains nineteen bytes and four instructions.
It reads the fourth public DWORD, adds `9F1h` to ECX, rewrites that DWORD, then jumps to `00540BD0`.
The target receives the original return word and four arguments. Its `RET 10h` owns the cleanup.

One readable C++ candidate uses two non-owning `__thiscall` views and preserves the complete fourth DWORD.
Both fixed compiler commands succeed. Both objects contain nineteen bytes and one REL32 binding to the actual insertion dependency.
However, both objects rewrite the public DWORD before the receiver adjustment.
At a store fault, ECX and arithmetic flags therefore differ from the native state.
Equal body size and the correct tail target do not qualify this changed order.

The complete-object receipt remains in `.local/network/record-interface-wrapper-readable-v1/inspection-01.json`.
Its SHA-256 is `540a58fc8ce2e6a4569291c452ae6d573bc27b5105b450a2c5359b39758aa42a`.
Independent inspection matches all 47 current input identities and the original nineteen-byte span.
The receipt retains both complete physical objects, symbols, auxiliary records, metadata, and relocation bindings.
Complete metadata semantics and the compiler's complete include closure remain unqualified.

The candidate remains private and rejected. No new source, state owner, normal build, or recovery credit follows.
The project total stays 3,926. No original component or recovered runtime runs.

## Record-bank physical return routes

The complete insertion body `00540BD0..00540D11` contains 322 bytes and 123 instructions.
A manual register review distinguishes five completed return routes, rather than a fixed success or CRC result.
These results require intact saved words and the established callee cleanup.

| Completed route | Full EAX result | Final arithmetic flags |
| --- | --- | --- |
| Count rejects an unmatched record | Cached count | Count comparison with 256 |
| Count rejects a match with update byte zero | Matching index with its low byte cleared | Count comparison with 256 |
| Free-byte comparison rejects the request | Sampled free-byte word | Comparison of that word and request length |
| Existing descriptor reaches the writer | Actual writer result | Actual writer residue |
| New descriptor reaches the final stores | Fresh count plus one, modulo 32 bits | CF from subtraction, other defined arithmetic flags from INC |

The matching path loads only AL from the fourth public word at `00540C08`.
That write explains the cleared low byte on its count-rejection route. Neither capacity rejection supplies a normalized Boolean.
After writer call `00540CF2`, the new-record route reloads free bytes and count before subtraction and increment.
It stores free bytes before count. A source implementation must retain these post-provider reads and its distinct return value.

Both epilogues restore ECX from the initial private stack word. This slot evidence does not prove arbitrary providers or aliases preserve it.
The shift loop overwrites the fourth public DWORD with its remaining count.
At `00540CAF`, it rereads that public word after the move-provider call, before decrement and the next store.
Its six-DWORD REP MOVSD has no local CLD. A forward C++ loop still needs separate direction-state and fault-stage evidence.

The receipt is `.local/network/record-bank-return-contract-v1/evidence-02.json`.
Its SHA-256 is `3ad14675e8da479802e7c0d924d94b996e2a8b0ee36043b451d6211779e58476`.
It retains 39 current identities, including all 33 unchanged historical native inputs, and checks every instruction byte against the original PE.
The earlier receipt remains superseded after a report-wording correction. The original native bytes and historical pins remain unchanged.

This manual path contract is not a symbolic proof, executable model, source adoption, or recovered-function credit.
No compiler, decoder, original component, or recovered runtime runs.

## Private record destination-move check

The complete native method at `00540F00..00540F20` contains 33 bytes and fifteen instructions.
One fixed readable candidate compiles in both configurations. Each object also contains 33 bytes and one REL32 field at offset `12h`.
Both call the genuine CRT move provider at `006C5390`, with the captured output, old destination, and length as ordinary arguments.

However, the candidate samples the public output word after only the first register push, rather than after both native pushes.
At that read fault, its stack depth and register state differ. The distinct ordinary stack words do not overlap.
The candidate keeps the output in ESI and the receiver in EDI, opposite the native assignments.
At provider entry, native ECX contains the old destination and native EDX retains its incoming value.
The candidate instead retains the receiver in ECX and loads the old destination into EDX.

Both bodies add twelve to ESP before the late destination write and preserve the provider's full EAX through the ordinary return.
Those matching effects and arguments do not remove the earlier register and fault-state differences.
The strict native-body check fails in both configurations. The candidate remains private, without a source variant or normal build.

The full-object receipt is `.local/network/record-move-00540f00-readable-v1/inspection-01.json`.
Its SHA-256 is `3b488fd55ef9aabc2ce157d5f1f7b04c995cc48ee973e6cd5f3d438e87f651d3`.
Independent inspection matches all 82 evidence inputs and two inspector inputs.
Both complete objects reconstruct from ten contiguous physical regions, with metadata, symbols, auxiliary records, strings, and relocations retained.
The receipt includes fifteen rejected mutation controls and no source-adoption or recovered-function credit.
Complete metadata semantics, include closure, final mapping, and drop-in compatibility remain unqualified. No original component or recovered runtime runs.

## Record writer: complete native contract

The unrecovered writer at `00540E70..00540EF0` contains 129 bytes and 56 instructions.
The complete insertion body reaches it at `00540C51` and `00540CF2`.
Initializer `00415050` supplies the bank's nonzero free-byte state. Its conditional startup route does not prove complete storage ownership or lifetime.

The writer tests each timestamp before its nonce store and repeats until the low timestamp DWORD is nonzero.
It samples priority, source, and length before the priority store, then samples output after that store.
Its DWORD loop rereads nonce for each source word and advances the source register before the output store.
Signed-negative lengths bypass that loop but retain their full nonzero count for the byte loop.
After copying, it rereads descriptor length and destination for CRC, then preserves full CRC EAX across the final descriptor store.

The actual timestamp call reaches Main boundary `005CFCFC`, import slot `006E96D4`, and `rts.dll!rdtsc` at `10012F00`, ordinal 316.
The old private writer instead calls the network intrinsic counter. That source binding remains unqualified.
The existing Main-only timestamp object target supplies the separate import boundary, not a complete replacement Main or RTS component.

The native receipt is `.local/network/record-writer-00540e70-contract-v1/evidence-01.json`.
Its SHA-256 is `a12b10f4d10875c0cc0d216207dc1419bcd6d6c078c58c979479125ba4de18df`.
Independent inspection matches 27 evidence inputs and two capture inputs, ten complete spans (1,613 bytes and 497 instructions), and the 1,024-byte CRC table.
It also checks the initializer route, timestamp import and export, and three rejected mutation controls.
This contract adds no implementation or recovered-function credit. No compiler, decoder, original component, or recovered runtime runs.

## Private record-writer compile check

One fixed Debug and Release pair checks the first readable proposal for `00540E70..00540EF0`.
It calls the genuine Main timestamp boundary and CRC provider, without new implementations or storage owners.
Both compiles succeed. Both emitted bodies contain 138 bytes, not the native 129 bytes.
Their REL32 fields occur at offsets six and 122, not native offsets five and 114.

The candidate unconditionally saves EBX before the timestamp call, in addition to ESI and EDI.
The provider's return word therefore occupies `S-16`, not native `S-12`, where `S` is the writer's entry ESP.
The candidate also stores the nonce before its TEST, while the native body tests EAX before that store.
Thus, a nonce-store fault retains different arithmetic flags. These differences already prevent qualification.

The full-object receipt is `.local/network/record-write-00540e70-readable-v1/inspection-01.json`.
Its SHA-256 is `6907db98800983ba9baf51e08025614c9a2eaea67fac89b6501430e129c4a4f1`.
Independent checks match all 76 input rows and reconstruct both complete objects from ten contiguous physical regions.
The objects contain 6,104 and 1,087 bytes, respectively, with one public body and two genuine undefined provider bindings.
The receipt retains metadata, symbols, auxiliary records, strings, relocations, a native positive control, and three rejected mutation controls.

The unchanged native check rejects both bodies. No source variant, compiler retry, canonical adoption, normal build, or recovery credit follows.
Complete metadata semantics, source-language edge cases, final component linkage, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs.

## Packed record-bank layout views

`src/network/record_bank.h` now supplies non-owning descriptor and bank layouts, without storage definitions or functions.
The descriptor has six DWORD fields and a 24-byte stride.
The bank has count at zero, `field_04` at four, and 256 descriptors at offset eight.
Its `8000h`-byte payload starts at `1808h`. The free-byte DWORD occupies `9808h`, and the complete view occupies `980Ch` bytes.
The header retains `field_04` because its meaning remains unproved.

Insertion body `00540BD0` supplies the slot limit, descriptor stride, payload start, and free-word accesses.
Constructor `005BFDD0..005BFED0` supplies a second embedded instance, not another reference to the static bank.
Its three initialization stores match the bank offsets relative to embedded interface `+ACA92h`.
The subsequent call can overwrite those initial values.

Body `005BFEE0..005C0262` calls actual getter `00538B20` and retains its returned source interface.
At `005C018C..005C019D`, it forms both bank addresses at interface `+9F1h` and copies `2603h` DWORDs with REP MOVSD.
With DF clear, that count covers all `980Ch` bytes. No local CLD establishes that condition.
With DF set, the instruction visits descending addresses outside the positive-offset view.
The raw copy does not rebase descriptor pointers or encoded source words.
The new header does not implement this copy or claim its general behavior.

The native capture is `.local/network/record-bank-storage-frontier-v1/capture-01/result.json`.
Its SHA-256 is `018692d8d6600918c57868e928d4ec317ddc9d4c8ca9b45d8351a2cd72d6fbe3`.
The pure layout audit checks 23 input identities and 23 rejected instruction mutations.
Its receipt SHA-256 is `65a24ebc7e34a0530ae6d8cde7cbd6836d709d97dbaae9797e18610f46142915`.
The canonical header matches the private proposal byte for byte.

One Win32 syntax-only compile passes all sixteen size, offset, and alignment assertions without warnings or an object file.
Its receipt is `.local/network/record-bank-layout-compile-v1/check-01/result.json`.
Its SHA-256 is `395ccd990dee97960c23426df61da56c2d2a74480b8e3e8bd42ea4709f2b0dc5`, with 67 unchanged input identities.
No normal build, storage owner, recovered function, runtime execution, or recovery-count change follows.
Complete outer-object layout, initialization, lifetime, aliasing, and component replacement remain unqualified.

### Record-bank suffix-removal contract

Three static reads cover bank method `00540E30..00540E68`, bridge `00540BC0..00540BCA`, and dispatch target `00540740..00540758`.
An independent audit checks all 93 bytes, 33 instructions, and 41 evidence inputs.
Its receipt is `.local/network/record-bank-trim-frontier-v1/audit-01.json`.
Its SHA-256 is `1533866e436ab1eae37d0cb2c7e883bce1cf5c30f14dad19db072be402e1bb84`.
All 33 changed-instruction controls fail the unchanged native check.

The bank method reads count before its register saves. A nonpositive signed count skips the public priority read and every write.
The positive route captures priority once, then reads count again at each loop entry.
It stops at a lower signed entry priority. Otherwise, it adds entry size to free space and decrements count with DWORD wraparound.
The final TEST precedes the free-space write and the later count write. No payload clear, compaction, count clamp, or pointer repair occurs.

The bridge adds `9F1h` to its receiver before the tail jump.
Original table cell `006ECE04` points to the captured dispatch target, which calls the method with priority one.
That target clears outer byte `43Eh` only after the bank call.
These routes establish neither the complete outer layout nor its owner.

An uncompiled private C++ proposal uses the existing packed view without another owner, helper, or assembly block.
Its generated registers, flags, and fault stages remain unchecked. No canonical implementation or recovery credit follows.

### Private suffix-removal compile check

One fixed Debug and Release pair compiles the unchanged `00540E30` proposal through the canonical packed bank view.
Both complete bodies contain 77 bytes rather than native 57 bytes. Neither body qualifies.
The emitted entry compares count in memory and returns early without loading EAX or saving registers.
The native nonpositive route instead retains count in EAX after its register saves and TEST.
This difference does not establish a public scalar return contract.

The emitted decrement precedes the free-space read. A read fault therefore exposes decrement flags instead of native priority-comparison flags.
The emitted free-space and count writes retain ADD flags. Native code applies TEST to decremented count before either write.
Both bodies still write free space before count.
The five-byte alignment NOP occurs once. The backward branch targets the later size read, not the NOP.

The complete-object receipt is `.local/network/record-bank-trim-00540e30-compile-v1/inspection-01.json`.
Its SHA-256 is `104421723e1a419fd1f3eb75d3748768ffe1dab9cc2b2a143bb986b9e12d5f15`.
Independent inspection matches all 91 input identities and both complete physical objects, with 4,615 and 906 bytes.
Each object contains nine contiguous physical regions, one public body, no undefined external symbol, and no code relocation.
The native positive control passes. Eleven changed-input controls fail the unchanged native check.
No source variant, compiler retry, normal build, canonical adoption, runtime execution, or recovery credit follows.
Complete metadata semantics and final component mapping remain unqualified.

### Record-bank caller adoption

The canonical source supplies bridge `00540BC0..00540BCA` and caller `00540740..00540758`, with eleven and 25 native bytes.
The bridge adds `9F1h` to ECX and tail-jumps to actual bank method `00540E30` with the original priority word.
The caller captures its outer receiver, passes priority one, and clears outer byte `43Eh` only after that bank call.
Both retain incoming EDX at the bank boundary. This carrier does not represent another native stack argument.
The bank method remains declaration-only. Its rejected private implementation does not enter either archive.

All four private objects match both complete native bodies and their actual REL32 bindings.
The bridge emits the native ADD, not the possible LEA noted before compilation.
The private receipt is `.local/network/record-bank-trim-callers-compile-v1/inspection-01.json`.
Its SHA-256 is `c515d181368a5492a4dc92390b45a0975c33468b57af35e06a2c639e07120213`.
It retains 108 input identities and complete physical objects. Eleven bridge mutations and seventeen caller mutations fail per configuration.

Both fixed normal library builds pass without warnings or errors.
The normal objects match all eleven bridge bytes and 25 caller bytes after binding their single REL32 fields at offsets seven and twelve.
The Debug objects contain 3,731 and 3,820 bytes. The Release objects contain 906 and 927 bytes.
Independent reconstruction matches all ten physical regions in each object.
The unchanged house policy permits only debug and checksum metadata differences from the private objects.

The normal receipt is `.local/network/record-bank-trim-callers-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `c1c27ea83d5b579682b8973b32d40661a7aa1da0e24ab35f4ed8ba474fe8a304`.
Independent inspection matches all 290 current input identities.
Each archive grows from 1,719 to 1,721 members, with one provider for each caller and no bank-method provider.

All 1,708 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The generated project pair changes only through the two source items.

The original CMake identity remains historical in the unchanged private manifest.
A separate frozen baseline preserves its bytes. Removing exactly the two new source lines must reproduce that baseline.
The normal gate pins the new CMake identity separately, without a metadata exception or refreshed private pin.

The protected checks retain 121 historical files and four explicit Main output-root counts.
The fresh `root-18` snapshot retains 3,989 files. Root independently matches all 7,978 source/copy identities before the edit.
Its receipt SHA-256 is `0198a6196ac25c6444c64ef45688a4ba61965ab9e1f1283bcde7a75d40c039aa`.

The networking total becomes 625 bodies. The project total becomes 3,936.
Complete bank behavior, metadata semantics, external-write coverage, archive-index semantics, state lifetime, and final component mapping remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

### Further record-bank caller contracts

Three more complete callers have a manual byte ledger, with 36 bytes and eight instructions.
Caller `00540870..0054087D` pushes priority four before adjusting ECX by `9F1h` and calling actual trim target `00540E30`.
The target receives incoming EAX and EDX, the ADD flags, and the priority at entry ESP plus four.
The native target's RET 4 removes that priority before the caller's plain RET.

Callers `00540BA0..00540BAA` and `00540BB0..00540BBA` adjust ECX by the same offset.
They tail-jump to distinct actual targets `00540DA0` and `00540DF0` without another stack operation.
The targets receive the original return word, public words, and direction state, with the ADD arithmetic flags.
No caller loads a bank pointer, checks an object size, or supplies a success result.

The pure capture checks fifteen current inputs, all three relative targets, and eleven rejected mutation controls.
Its receipt is `.local/network/record-bank-next-callers-frontier-v1/capture-01.json`.
Its SHA-256 is `331bc530e505781a2de025d04d1577ab8ea904c11130d4b3dad5fb317847a6af`.
The Main image has no base relocation directory. These address bindings use its preferred base.
Target implementations, complete caller reachability, receiver ownership, and drop-in behavior remain unqualified.
No decoder, compiler, recovered implementation, runtime execution, or function credit follows from this capture.

### Private priority-four caller check

The first ordinary C++ proposal for `00540870` reuses the existing bank view and actual trim declaration.
Its fastcall carrier forwards incoming EDX without another native stack argument.
Both fixed private compiles pass. Both complete objects match all fourteen native bytes and the sole REL32 binding at offset nine.
The output retains PUSH four before ADD ECX, then the genuine call and plain RET.
No provider, state owner, helper, or extra executable body enters either object.

The complete-object receipt is `.local/network/record-bank-priority-four-compile-v1/inspection-01.json`.
Its SHA-256 is `a2ace672e5707a748832d6ee7df1b925454baaf1d815c5d31e6955967f868846`.
Independent checks match all 67 current identities and both complete objects, with ten physical regions per object.
The Debug object contains 3,893 bytes. The Release object contains 940 bytes.

Twenty-five mutation controls fail per object, including the reversed PUSH and ADD sequence.
No source adoption, normal archive qualification, runtime execution, or recovery credit follows from the private result.

### Priority-four caller normal adoption

The canonical source now supplies complete caller `00540870..0054087D` through the existing trim declaration.
Only the private source's first include changes for its canonical filename. The existing bank headers remain unchanged.
Both fixed normal library builds pass without warnings or errors.
The normal objects match all fourteen native bytes, including PUSH four before ADD ECX and the actual REL32 target at offset nine.
The trim implementation remains undefined and adds no bank provider.

The normal receipt is `.local/network/record-bank-priority-four-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `c6893be9099b45fa65028214c9f40993fb9501bd87d0b29ffda000b8ce8fc3bb`.
The gate retains 258 current input identities and both complete normal objects, with ten physical regions per object.
The Debug object contains 3,765 bytes. The Release object contains 916 bytes.
Private-to-normal differences remain within the unchanged house rule for debug and checksum metadata.

Each archive grows from 1,722 to 1,723 members, with one unique priority-four caller provider.
All 1,711 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The generated project pair changes only through the new source item.
The protected checks retain 127 historical files, ten source proofs, twelve accumulated proof identities, and four explicit output-root counts.

The fresh `root-22` snapshot retains 3,995 files. Independent inspection matches all 7,990 source/copy byte and timestamp identities before adoption.
Its receipt SHA-256 is `2e50f07f6f52674495d3edbbe2769d1107a4e83a4c701e952c572072d9ec53f4`.

The networking total becomes 626 bodies. The project total becomes 3,938.
The bank implementation, complete metadata semantics, archive-index semantics, external-write coverage, state lifetime, and final component mapping remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

### Native bank queries and record check

Three bounded reads capture `00540DA0..00540DE1`, `00540DF0..00540E24`, and `00540F30..00540F9F`.
The complete spans contain 231 bytes and 117 instructions.
The pure manual audit checks all instructions, branches, calls, six return sites, and 133 rejected mutations.
Its receipt is `.local/network/record-bank-query-targets-frontier-v1/audit-01.json`.
Its SHA-256 is `5c20616a57c04fda3bfca3b5facae91d28e2c8acec7f97e88915443775a66136`.
All 34 current input identities match.

Both queries use RET 8, although the retained C declarations show one public word.
The second word receives no explicit read here, but its meaning remains unknown.
Each query captures count once and reads nonce before encoded source in every iteration.
Their AL results retain native high EAX bits rather than a normalized full-EAX Boolean.
The first query calls actual validator `00540F30` for a matching descriptor. The second query calls no provider.

The validator reads destination DWORDs before source DWORDs and XORs each destination word with the captured nonce.
Both word cursors advance before the comparison. Tail-byte reads use source before destination, without nonce XOR.
A negative size skips those comparisons but does not prevent the later CRC call.
The CRC packet uses fresh size and destination fields with seed `FFFFFFFF`.
The stored CRC receives another fresh read before cleanup of the three argument words.

The CRC equality result changes only AL and retains the provider's high EAX bits and comparison flags.
Early mismatches clear only AL. Native signed counts, unchecked pointers, field reads, and fault stages remain explicit obligations.
The existing CRC implementation remains a dependency, not a new provider qualification.
No source implementation, owner, compiler run, runtime execution, or recovery credit follows from these contracts.

### Query callers normal adoption

Readable C++ now supplies callers `00540BA0..00540BAA` and `00540BB0..00540BBA`.
Each complete eleven-byte body adds `9F1h` to ECX and jumps to its actual query target.
Both callers retain EDX, EAX, and the two public stack words.
The DWORD return views retain native EAX rather than a normalized Boolean.
The real targets remain undefined at `00540DA0` and `00540DF0`.

The private complete-object check passes for both callers in Debug and Release.
Its receipt is `.local/network/record-bank-query-callers-compile-v1/inspection-01.json`.
Its SHA-256 is `1dae383b423c6511fe5a3821ab588d3d8381dddc6d4a1b3fd2c4d8cd1f1a1816`.
The normal Debug and Release library builds also pass.
Their complete-object and archive receipt is `.local/network/record-bank-query-callers-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `9d4b0c1ef39c033256f8d1b554a8b7e017376223467aafb75123c98c60a73b2e`.
All 296 current input identities match.

Each new Debug object contains 3,847 bytes. Each Release object contains 910 bytes.
All four objects retain ten physical regions and the exact native body after relocation binding.
Only the established compiler-metadata differences occur between private and normal objects.
Both archives grow from 1,723 to 1,725 members and retain all 1,712 old non-MASM payloads unchanged.
Eleven existing MASM members differ only in their four-byte timestamps.
Each caller has one physical provider. Neither query target has a provider.

The networking total becomes 628 bodies. The project total becomes 3,940.
Complete query behavior, metadata semantics, archive-index semantics, and final component mapping remain unqualified.
No original executable or recovered runtime runs. All original files and private evidence remain local.

### Private record-validator check

The first readable proposal for `00540F30..00540F9F` uses the existing packed record view and genuine CRC declaration.
One fixed Debug and Release compiler pair passes. Both emitted bodies contain 138 bytes rather than the native 112 bytes.
The native CRC relocation starts at offset `55h`. Both objects place it at `5Dh` instead.

The emitted word loop advances its destination cursor before the source-word read.
The native body reads both words before either cursor advances.
Both bodies retain destination-before-source word reads and source-before-destination byte reads.
Those matching read orders do not repair their different register assignments and fault states.

Before the CRC call, the emitted body reads the fresh destination before either argument push.
The native body pushes seed and size before that fresh read.
Both bodies read stored CRC before cleanup of the twelve argument bytes.
The emitted early return uses a full-width AND instead of the native XOR AL clear.
The emitted equality return ends with OR flags instead of the native comparison flags.

The receipt is `.local/network/record-validator-00540f30-compile-v1/inspection-01.json`.
Its SHA-256 is `2ba371337d209bda1458ecdbe205a31fefa3319c56cf867963a2e68321a82e19`.
It retains 88 input identities and both complete objects, with ten physical regions each.
The objects contain 5,814 bytes in Debug and 1,037 bytes in Release.
The native positive fixture passes, and seven changed-input controls fail per configuration.
Each object declares only its public validator and actual undefined CRC dependency as external symbols.

No source variant, compiler retry, canonical validator, normal build, runtime execution, or recovery credit follows.
The source-body count remains 3,940. Both record-bank query implementations also remain undefined.

### Private validating bank-query check

The first readable proposal for `00540DA0..00540DE1` uses the canonical query declaration and the private validator declaration only.
It does not compile or substitute the rejected validator body.
Both fixed compiler runs pass, but each emitted body contains 82 bytes instead of native 66 bytes.
The genuine validator relocation moves from native offset 55 to emitted offset 71.

The native count read occurs at ESP S-12 before XOR EAX,EAX.
The emitted count read occurs at ESP S-16 after XOR EAX,EAX.
The changed save and zeroing order changes fault states even when the captured count agrees.
The emitted no-match return uses AND EAX,FFFFFF00 instead of native XOR AL,AL.
Their defined flags can match for small counts, but do not match universally.

Both bodies retain nonce-before-source reads, the matching record address, the encoded-field address in EDX, and two-word RET 8 exits.
The provider stack depth also remains S-20.
However, the emitted match path uses ADD ECX,EBP before the validator call.
The native two-LEA sequence retains the equality-comparison flags instead.
Matching argument values do not repair those provider-entry differences.

The receipt is `.local/network/record-bank-query-validate-compile-v1/rejection-01.json`.
Its SHA-256 is `7960e10c3fa997d164b993b0d953022a42d6b8304f4972fa08514f465248ede9`.
All 88 input identities match. Both complete objects retain ten physical regions and all metadata without normalization.
The objects contain 5,191 bytes in Debug and 1,018 bytes in Release.
Seven native-body controls and eleven object controls reject changes, with a positive native-body control.
No source variant, compiler retry, canonical query, normal build, runtime execution, or function credit follows.
