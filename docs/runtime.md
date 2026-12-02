# Runtime bindings and support DLLs

`src/runtime` builds the core runtime library (`rts.dll`), audio codec DLLs, video playback DLL, Windows process helper, and Sierra updater components.
See [component status](components.md) for export counts and build boundaries.

## Shared RTS DLL

`rts.dll` builds from C++ with all 333 matching export names and ordinals, including 19 data exports.
Its private image data keeps original offsets and 325 pointer relocation sites under `.local`.
Isolated tests load the DLL, query version and shared profile pointers, and run a stream lifecycle.

Key recovered RTS subsystems include:

- Import forwarding: 14 selected Winsock ordinal jumps (`0x006C3776..0x006C37DB`), failed-load jump (`0x005CFF24`), and RTS start, stop, and version forwards (`0x006C3938`, `0x006C3932`, `0x005CFD92`).
- File and stream exports: `fileShortName` (`0x10006A70`), typed readers (`0x10006720`, `0x100067A0`, `0x100067C0`), stream table (`0x10025430`), PIFF reader (`0x1000D630`), and tokenizer (`0x100145E0`, `0x10017B04`).
- Profile and tree operations: `ProfileCString<64>` getters (`0x10010100..0x10010125`), `CString192` (`0x1000FD60..0x1000FDC0`), tree insert and remove (`0x10012010`, `0x10012260`, `0x10003F70`, `0x10012AF0`), and tables (`0x100251DC..0x10025420`).
- Exit and cleanup: exit registration (`0x1001673B`, `0x100167B9`), profile destructor (`0x10012810`), and scalar deleting destructors (`0x10004190`, `0x1000CD10`, `0x1000CD40`).

## PSAPI DLL

`psapi.dll` builds from `psapi.cpp` with all 19 matching exports, its version resource, and seven delay imports from `IMAGEHLP.dll`.
It forwards process, module, and memory queries to native Windows routines.
Isolated tests cover process and module lists, names, and memory counters.
Hardware profiling remains untested.

## Audio codec DLLs

`ogg.dll`, `vorbis.dll`, and `vorbisfile.dll` build from C++ in the original game folder layout:

- `ogg.dll` builds from `ogg_bitpack.cpp`, `ogg_framing.cpp`, and `ogg_module.cpp` with all 43 exports, original ordinals, and eight imports from `MSVCRT.dll` and `KERNEL32.dll`.
- `vorbisfile.dll` builds with all 25 matching export names and ordinals and 44 imports bound to original providers and Ogg ordinals.
- `vorbis.dll` builds from the historical codec source and recovered startup with all 29 matching exports, including four data arrays and 61 backend callback slots. Compiler math lowering differs from stock.

## Bink and Sierra components

`binkw32.dll` builds from C++ with all 81 matching exports and seven local resources.
Isolated tests cover loading, generated video and PCM audio, and Win32 bitmap output.
Full in-game movie playback remains untested.

`SierraPt.dll` (32 exports, 54 resources) and `SierraUp.exe` (nine resources) build from C++ with local resource payloads.
Isolated tests cover patch inspection, loopback HTTP and passive FTP downloads, checksum dialogs, and wizard flows.
Live remote update servers remain untested.

## Main and Server startup support

`src/runtime` also supplies CRT heap selection, timestamp compatibility, and startup data tables for `NR2003.exe` and `server.exe`.
Main (`0x00761000`) and Server (`0x00760000`) publish their zero-filled ranges and startup tables independently so Server links with zero Main object dependencies.

## Known limits

Isolated DLL load tests and loopback tests do not prove full-game runtime compatibility.
Original game DLLs and executables never run during recovery.
