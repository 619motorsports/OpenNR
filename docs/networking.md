# Networking

The source recovers the checksum function at `0x005F75C0` in `NR2003.exe`.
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

## Packet use

The packet writer at `0x005C5890` calls this function with seed `0xFFFFFFFF`.
At `0x005C58F3`, the writer complements the checksum.
At `0x005C58F5`, the writer stores four checksum bytes after the payload in little-endian order.
At `0x005C58FC`, the writer increases the packet length by four.

The packet reader at `0x005C5A00` computes the raw CRC over the complete packet.
At `0x005C5A5F`, the reader compares the result with `0xDEBB20E3`.
At `0x005C5A69`, the reader removes four bytes from the accepted packet length.
The socket receive function at `0x005C5930` calls this reader.
Its socket receive call precedes the checksum reader call.
These callers establish the networking role of the recovered function.
The packet writer and reader remain unrecovered because they also update counters and timing state.

## Scope and check

The assertion check covers zero length, the standard nine-byte vector, a split input, and a packet with its checksum trailer.
It also covers every one-byte value with three different seeds through an independent bitwise calculation.
The check uses synthetic bytes.
It does not run the original executable.
The source does not yet recover sockets, sessions, packet layouts, or the complete network protocol.
