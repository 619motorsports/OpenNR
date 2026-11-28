# Recovery status

The complete game remains unrecovered. The target is source-built replacements for every original EXE and DLL in the original folder structure. A compiled function collection does not meet that target.

## Component builds

The saved Release build has 25 of the 27 original images at `build/Release/Papyrus/NASCAR Racing 2003 Season`. It does not contain `NR2003.exe` or `server.exe`.
A static comparison found matching image types, processor types, and export names and numbers for all 25 Release files. It does not prove that they can replace the original files.
Debug has 23 images. It also lacks `SierraPt.dll` and `SierraUp.exe`. See [component status](components.md).

The latest Release entry probes found 914 unresolved symbols for Main and 550 for Server. See `.local/startup-integration-check/next-entry-main.log` and `next-entry-server.log`. Neither probe links an EXE. Each leaves out all 287 named export roots.
The probes use the rebuilt RTS, Bink, and Vorbisfile import libraries and the Windows SDK Winsock library. Do not compare these counts with earlier probes that used different inputs.

The default build does not produce a playable game. The recovered library contains partial code for separate checks, not a game executable.
The compiled Config EXE does not establish complete initialization, shutdown, or compatibility with other components.

## Current source work

Graphics supplies bounded renderer records and the auxiliary-vector entry at `1001E4A0` in C++.
The two OpenGL light registration entries use C++. The Win32 Release object keeps both original jumps to the registration functions.
Physics supplies the material initializer at `00579CD0` and force solver at `00579F10`, with its native helper operations and extended return.
Core supplies the model-tree and pool functions in C++.
Main and server have the same instruction layout at their CRT entries and `WinMain` boundaries. Their 287 named exports have the same names and numbers. The local address maps record where the bodies start; they do not show that the two EXEs link or run.
The staged archive has exact-name or address-label candidates for 115 Main exports and 101 Server exports. These are candidates, not verified bindings.
Tests check Main axis rounding in 1,200 cases and drain a real Win32 queue. The recovered input code dispatches each window message and skips key translation only for listed keys.
Tests cover the order of pointer, key, and gameplay events through rebuilt RTS rings, including a full output ring.
Main draw queries share the recording flag used by playback. Both builds check every flag byte and selector, including the full result for invalid selectors.
Main and Server share five race message handlers. The handlers use their existing phase state and keep the original reads and writes.
Static instruction listings for these handlers are in `.local/main-race-value-callbacks-native.txt` and `.local/server-race-value-callbacks-native.txt`.
Server also has ten state-read callbacks and three lap-table initializers. Win32 object checks found all 13 functions and all 12 shared storage references.
Server startup slot 3082 constructs the engine that the weather callback reads. It registers cleanup only after construction finishes. The entry and cleanup addresses are `005A2EF0` and `005A2F20`.
Main and Server set up the `UI.replaceMissingText` option and the text catalog in startup slots 3482 and 3483. They share the text conversion code.
Main and Server have rule tables for slots 239, 240, 241, and 259 at `0041B740`, `0041B7A0`, `0041B800`, and `0041C030`. Slots 242 through 258 still need full rule tables.
The cut-course rule in slot 239 keeps the original calls through the live lap and flag tables. The Server results constructor at `00414E30` and the Main flag constructor at `0041C090` still need recovery.
The Main rule list at `00721B40` keeps all 21 stock rule pointers in order and ends with a null pointer. Main slot 260 still needs the flag methods table and its initializer.
The pit lane comparison keeps x87 instructions. A C++ comparison does not guarantee the same floating-point status and exception behavior.
The rebuilt OpenGL renderer linked against the recovery archive. A static check matched all 41 original export names and numbers.

Config links its initializer and exit tables, descriptors, stamp parser, and floating-point formatter. Both builds match the 18 stock exports and nine resource payloads.
Networking supplies all 42 mandatory recording callback bodies in both archives. This does not establish playback compatibility.
RTS keeps all 333 named exports and their ordinals. PSAPI keeps its version resource and export table.
Paintkit Script runs synthetic integer and float bytecode in a test host. No original script ran.
Paintkit FileTool reads and writes test files with the rebuilt Script and Convert DLLs.
Play50 keeps its three exports and 20 resource payloads. A test host uses rebuilt Script, SpriteEngine, Convert, and FileTool to render text and read and write a sprite file.

RenderServer keeps all 50 exports and its version resource. A host builds a named world and Scene with the rebuilt DLL and RTS.
OpenGL keeps all 41 exports and its version resource. A host uses the rebuilt DLL and RTS to open a drawable and check Scene record handling and teardown.
DirectX keeps all 41 exports and its version resource. The rebuilt DLL parses effect source and compiles a generated effect. Real Direct3D drawing remains untested.
Bink keeps all 81 exports and seven resources. Both DLLs decode generated video and audio, draw through a Win32 bitmap, and unload cleanly.
The rebuilt SpriteEngine checks all 386 Paintkit bitmaps against reference output.
VectorGfx keeps its three exports. An isolated host checks fill and stroke pixels, path sampling, vector file replay, and bitmap release.
SpriteStuff keeps its three exports and 20 resources. An isolated host checks raster, affine, and BMP, TGA, and JPEG paths.
Static instruction comparisons pass for the changed Core, Physics, and Networking bodies and the runtime import jumps.
Data checks retain the original bytes, symbolic targets, shared owners, and both library indexes.
These checks cover declared finite cases, not complete component behavior.

Main and Server use `tools/main-data-views.json` and `tools/server-data-views.json`. Each recipe gives typed addresses in one zero-filled owner. A view does not define a class or array size.

## Evidence and limits

The [graphics](graphics.md), [physics](physics.md), [menus](menus.md), [core](core.md), [networking](networking.md), and [runtime](runtime.md) pages record addresses, evidence, and unresolved behavior. Native data and saved analysis stay in `.local` and `analysis-local`. Original game files stay unchanged in `NR_stock`.

Recovery uses static analysis. No original game executable or DLL runs during this work. Static checks do not establish full-game runtime compatibility.
