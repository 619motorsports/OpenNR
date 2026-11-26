# Server discovery limits

The stock `NR2003.exe` formats server limits at `0x00546EA0`. It reads four bytes from each input array. It writes each pair with `%02x%02x`.

It then writes the low byte of the limit with `%02x`. It does not read the capacity argument.

Assembly evidence `ev_0f7b8434da6beb3ed4886729cd3518ba63ecd77f92a85009a36d13ff6d6c753c` shows four iterations and the `0xff` mask. Entry evidence `ev_3e78a060a080d6b20f7b346fd93edd8583c3d013719883d4210cc3b42524d52f` shows a call from `0x00547570`.

The stock executable SHA-256 is `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`.

The `server_discovery_limits_check` target makes sure that the output has 18 characters, a zero-byte terminator, and unchanged bytes after it. Build it with `cmake --build build --target server_discovery_limits_check --config Release`.

The check exited with code 0. We did not run original game code.
