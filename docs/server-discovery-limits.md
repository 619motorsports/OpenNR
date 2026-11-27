# Server discovery limits

The stock `NR2003.exe` formats server limits at `0x00546EA0`. It reads four bytes from each input array. It writes each pair with `%02x%02x`.

It then writes the low byte of the limit with `%02x`. It does not read the capacity argument.

Assembly evidence `ev_0f7b8434da6beb3ed4886729cd3518ba63ecd77f92a85009a36d13ff6d6c753c` shows four iterations and the `0xff` mask. Entry evidence `ev_3e78a060a080d6b20f7b346fd93edd8583c3d013719883d4210cc3b42524d52f` shows a call from `0x00547570`.

The stock executable SHA-256 is `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`.

The `server_discovery_limits_check` target makes sure that the output has 18 characters, a zero-byte terminator, and unchanged bytes after it. Build it with `cmake --build build --target server_discovery_limits_check --config Release`.

The check exited with code 0. We did not run original game code.

## View shutdown

`end_game_server_view_006248e0` at `0x006248E0` spans 84 bytes and 20 instructions in the stock executable. It clears the 16-byte snapshot, payload size, mode, and pending/message flags. It sets the initial flag and sets the deadline to `interrupt_count + 8 * task_rate`, with 32-bit wrap. The helpers are at `0x005F7CD0` and `0x005F7C50`.

The disassembly is `.local/network/transport-discovery-storage-v1/owner-span-006248e0.txt`. The stock executable SHA-256 is `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`. Original game code was not run.

The Release `nr2003_recovered` archive builds. Its object exports the same decorated function symbol and retains the native reset store order. No original executable ran.

## Snapshot release

`release_server_discovery_00625e20` reads only the low byte of its 32-bit argument. A nonzero low byte clears the snapshot-pending flag; the startup task signal is released on every call. Evidence: `.local/network/transport-discovery-storage-v1/00625e20.txt`, from the stock executable hash recorded above.

The Release `nr2003_recovered` archive builds. `game_server.obj` has the low-byte test, pending-flag byte store, startup-signal relocation, and task-signal tail jump. No original executable ran.

## Snapshot acquire

`acquire_server_discovery_00625dc0` first checks the messages-enabled byte, then acquires the startup task signal. It reads the signed payload size; a nonpositive size releases the signal and returns false. A positive size is returned with the payload address and snapshot-pending byte. Evidence: `.local/network/transport-discovery-storage-v1/00625dc0.txt`, from the stock executable hash recorded above.

The Release `nr2003_recovered` archive builds. The emitted object retains the messages gate, signal acquire/release path, signed-positive size test, and three output stores. The archive no longer contains the storage assembly object. Original game code was not run.

## Snapshot publish

`publish_server_discovery_00624940` acquires the startup task signal. Once acquired, it accepts sizes whose signed interpretation is at most `0x180`; an oversize positive value skips all updates, releases the signal, and returns false. For accepted sizes it copies the payload, stores its size, and compares the first 16 bytes of the input snapshot with the stored snapshot. A difference copies those bytes and sets the pending flag; an equal snapshot leaves the flag unchanged. It stores the mode's low byte, releases the signal, and returns true. Evidence: `.local/network/transport-discovery-storage-v1/owner-span-00624940.txt`, from the stock executable hash recorded above.

The Release `nr2003_recovered` archive builds. `game_server.obj` defines the decorated publisher symbol and retains the native signed bound check, signal paths, payload-size store, four-word snapshot compare, pending update, and low-byte mode store. The assembly caller now references the C++ definition. Original game code was not run.

## Session formatting

`format_server_discovery_sessions_005469c0` formats the count with `%d`, then reads `count` 8-byte records; the capacity argument is unused. Record types 2–7 map to `T`, `C`, `P`, `Q`, `O`, `R`, with `?` as the fallback. Values other than `0x7fff` use the signed 16-bit field and `%c%dL`. The sentinel uses the float at offset 4, passes it through `crt_ftol_double` (the original x87 `_ftol` 64-bit truncation wrapper), and formats the low 32 bits with `%c%dS`. Each entry is appended to the output. Evidence: `.local/network/transport-discovery-storage-v1/owner-span-005469c0.txt`, from the stock executable hash recorded above.

The Release `nr2003_recovered` archive builds. The archive defines both the decorated formatter and `crt_ftol_double`; `game_server.obj` calls the conversion and formatting helpers, and retains the count format, type mapping, sentinel branch, and append loop. The assembly caller imports the C++ definition; the obsolete assembly switch table was removed. Original game code was not run.

## Option formatting

`format_server_discovery_options_00546c20` at `0x00546C20` writes one integer and eleven characters. It does not read the capacity argument.

The integer uses bits 22–23 of the dword at offset 8. The characters describe bits at offsets 8, `0x0b`, `0x0c`, `0x10`, `0x20`, and `0x22`.

The character order is `Y`, `F`, `A`, `I`, `S`, `D`, a conditional value, `M`, `L`, `W`, and `1` through `4`. The first ten markers use `-` when their test is false. The seventh marker is `B` when bits 19 and 29 are set, `V` when only bit 19 is set, and `D` when only bit 29 is set. It is `-` when both bits are clear.

Evidence: `.local/network/transport-discovery-storage-v1/owner-span-00546c20.txt`, from the stock executable hash recorded above. The Release `nr2003_recovered` archive builds. `game_server.obj` defines the C++ function and calls the format helper. The assembly caller references the C++ function. Original game code was not run.

## Ready-state byte

`server_ready_blocked_0056e290` returns the byte at `0x74EEA0` in AL. The caller tests only that byte. Its C++ declaration and definition now use `std::uint8_t`, and the generated object retains the native `mov al, [byte]` and `ret`.

Evidence and Release object details: `.local/core/server-ready-byte-0056e290-evidence.txt`. The original game was not run.


## Selected-model clear entry

`clear_selected_server_model_0050f1b0` is a five-byte jump to `clear_selected_server_model_004018b0` in the stock executable. Its C++ wrapper calls the recovered clear routine. The Release object inlines that routine's null check and clear store, so it does not keep the native jump instruction.

Evidence and object details: `.local/core/clear-selected-model-0050f1b0-evidence.txt`. The original game was not run.

