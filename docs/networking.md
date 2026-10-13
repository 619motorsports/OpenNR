# Networking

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
The source does not yet recover sockets, sessions, packet layouts, or the complete network protocol.
