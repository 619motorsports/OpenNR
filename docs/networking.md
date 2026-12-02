# Networking and recording

`src/network` contains C++ source for network transport, server discovery, protocol frames, and replay recording in `NR2003.exe` and `server.exe`.
Live multiplayer sessions and full replay playback remain untested.
See [component status](components.md) for component-level build boundaries.

## Session transport and protocol

Main session startup (`0x005C28D0`, `0x005C29E0`) and the shared session body (`0x005C2A50`) run in C++ through rebuilt `rts.dll`.
Key recovered transport components include:

- Protocol tables: packet field table (`0x006F56B8`, 231 bytes), `RefCount`, `ByteBuffer`, and `OffsetByteBuffer` tables, and Blowfish key setup (`0x0069EE00`, seed `0x006FD050`).
- Socket and loopback paths: TCP shutdown (`0x005C4EC0`), loopback (`0x005CEC30`), statistics loop (`0x00547260`), reply guards (`0x005C2950`, `0x005C29D0`), and connection ratio (`0x005C3320` / `0x005C2E30`).
- Client transfer and chat: packet routing (`0x005B5CB0` / `0x005B57C0`), connection retry (`0x0055A7F0`), chat formatting (`0x005B5FC0`), and the 48-record client bank (`0x00574000`, `0x005BB420`).
- Serial and modem records: serial query (`0x005CBC60`/`0x005CB770`), CRT 3400 (`0x005CA770`/`0x005CA280`), CRT 3394 (`0x005C8640`/`0x005C8150`), and TAPI (`0x005C82E0`, `0x005C8E50`).

## Server discovery and formatting

Discovery setup (`0x005CCA20`), UDP startup and ping handling (`0x005CC140`, `0x005CC650`, `0x005CC9E0`), and payload setup (`0x00547350`) are in C++.
Discovery snapshot and formatting routines cover:

- Limits formatting (`0x00546EA0`): formats four byte pairs as `%02x%02x` and the low byte of the limit as `%02x`.
- Session formatting (`0x005469C0`): maps record types 2 through 7 to `T`, `C`, `P`, `Q`, `O`, `R` and formats lap or time entries.
- Configuration formatting (`0x00546C20`): writes one integer from bits 22 to 23 of offset 8 and eleven status characters.
- Snapshot lifecycle: view shutdown (`0x006248E0`), snapshot acquire (`0x00625DC0`), snapshot publish (`0x00624940`, max size `0x180`), snapshot release (`0x00625E20`), ready-state byte (`0x0056E290`), and selected-model clear (`0x0050F1B0`).

## Recording and replay callbacks

All 42 mandatory recording callbacks have C++ bodies in both Main and Server.
The Main record controller initializer (`0x00415050`) installs the 18-slot table at `0x006ECE00`, with phase updates (`0x00540890`), track updates (`0x00540A80`), and position setters (`0x005410A0` / `0x00540BB0`).
CRT slots 2057 and 2058 install incident and lap replay observer tables at Main `0x00B6FB38` / `0x00B6FAD0` and Server `0x00B6EBA8` / `0x00B6EB40`.

Key recovered replay and recording paths include:

- Main replay tick (`0x00503A80`), key controls (`0x00503C00`), replay effects (`0x00507C90`), observer service (`0x00504EF0`), position setter (`0x00501F70`), and phase-five transition (`0x0055C4B0`).
- Stage recording scan (`0x00501580` / `0x00501090`), scanner (`0x00504D60`), and particle event 5 writers (`0x005841D0` / `0x00583CE0`).
- State and selection callbacks: state (`0x00508870`, `0x00508A10`, `0x00508AE0`, `0x00508B40`) and selection (`0x00508930`, `0x005089A0`).
- Event callbacks: kind 3 (`0x005ABFA0`), kind 6 (`0x00557750`), kind 14 (`0x005B5760`), kind 16 (`0x00524E40`), kind 125 (`0x005ACFE0`), frame update (`0x00524EC0`), and model update (`0x005AC080`).
- Server replay decoders (`0x005A00A0`, `0x0059FEA0`, `0x005A2880`), mode-2 builder (`0x005A2040`), and background car and damage queue providers.

## Worker references and status lookup

Worker reference counting (`0x00664AF0`, `0x0066BED0`), text buffer preparation (`0x0062E490`, `0x0062E470`), narrow copy (`0x00630D50`), and cleanup (`0x0062D5B0`, `0x0062C420`) use C++.
Main status lookup (`0x00696800`) maps 319 fixed status strings and formats unknown signed codes into the shared buffer at `0x00F9D1A0`.

## Known limits

Isolated local-peer tests do not prove full multiplayer networking, modem TAPI sessions, or complete replay playback.
Original game executables never run during recovery.
