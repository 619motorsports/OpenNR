# Component replacement status

The target covers every original game EXE and DLL. No component currently qualifies as a source-built drop-in replacement. A drop-in replacement must preserve the required interfaces and behavior with the existing assets and other components.

## Local component inventory

The saved static inventory lists 27 bundled EXE/DLL candidates with 1,314 export records. All candidates use 32-bit x86 PE files. The inventory records 3,621 ordinary imports and seven delay imports.

| Candidate files | Export records |
| --- | ---: |
| `NR2003.exe`, `server.exe` | 287 each |
| `config.exe` | 18 |
| `rts.dll` | 333 |
| `rend_ogl.dll`, `rend_dxg.dll` | 41 each |
| `rendserv.dll` | 50 |
| `binkw32.dll` | 81 |
| `ogg.dll`, `vorbis.dll`, `vorbisfile.dll` | 43, 29, 25 |
| `SierraPt.dll` | 32 |
| `psapi.dll` | 19 |
| `dxcompiler.dll`, `dxil.dll` | 2 each |
| Eight `paintkit` DLLs | 3 each |
| `PapyRes.dll`, `oggenc.exe`, `SierraUp.exe`, `validate.exe` | 0 |

The paintkit files are `convert.dll`, `filetool.dll`, `play50.dll`, `script.dll`, `soundext.dll`, `spriteeng.dll`, `sprstuff.dll`, and `vectorgfx.dll`. Candidate names do not establish release provenance or permit exclusions. Zero exports do not remove a component from the target.

The inventory matches 579 imports to bundled exports without a missing export. Another 116 external import descriptors remain unqualified. Symbol availability does not establish signatures, behavior, or actual Windows loader selection.

Evidence stays in `.local/drop-in-components`. The interface report SHA-256 is `68a99e1453cf17c4ded729b799b82e298fed6d6965aa69e5c5c6320fb9f0953e`. The boundary report SHA-256 is `2531285f7396afa7e6187b10d3002ab8e68c3d5a30f0fe00e34ea226b888a9a0`.

## Current build and remaining requirements

The saved Release build has 25 of the 27 original EXE and DLL paths in the original folder layout. Debug has 23. The build does not copy stock binaries into missing slots.

The Release headers for PapyRes, Ogg, Vorbis, Vorbisfile, and six Paintkit DLLs now match the stock Windows subsystem. The same comparison matches their processor type and exports. It does not establish runtime compatibility.

`papyres` builds Debug and Release `PapyRes.dll` files from recovered C++ and private data/resources. Both outputs use `build/<configuration>/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll`. The DLL is not loaded or run during recovery.

`ogg` builds Debug and Release `ogg.dll` files from three C++ files. Both use `build/<configuration>/Papyrus/NASCAR Racing 2003 Season/ogg.dll`. Their 43 named exports retain the original ordinals. All eight imports retain their original providers: `MSVCRT.dll` and `KERNEL32.dll`. Static checks do not load either DLL.

`vorbisfile` builds both configurations in the same folder layout. Its 25 export names and ordinals match the original. Its 44 imports bind the original providers; the 16 Ogg imports use the preserved ordinals. Behavior checks remain incomplete.

`vorbis` builds both DLL configurations from the historical codec source and recovered startup. All 29 exports match, including four data arrays. Both builds preserve the pointer-equality relation across 61 backend callback slots. Compiler support and math lowering differ from stock; general codec behavior remains unqualified.

| Component | Current build boundary |
| --- | --- |
| `PapyRes.dll` | Source-built DLL. Runtime compatibility remains unqualified. |
| `ogg.dll` | Source-built DLL with checked exports and imports. Runtime compatibility remains unqualified. |
| `vorbisfile.dll` | Source-built DLL with checked exports and provider bindings. Behavior checks remain incomplete. |
| `vorbis.dll` | Source-built DLL with checked function and data exports. General codec behavior remains unqualified. |
| `psapi.dll` | Source-built DLL with 19 matching exports, one version resource, and seven delayed imports. Profiling remains untested. |
| `validate.exe` | Source-built console EXE. The file checks pass with synthetic inputs. |
| `oggenc.exe` | Source-built encoder from public Xiph releases. A stereo encoding test passes. |
| `paintkit/convert.dll`, `paintkit/soundext.dll` | Source-built DLLs. Tests cover selected commands and host calls. |
| `paintkit/script.dll` | Source-built DLL with three matching exports and one version resource. A test host runs synthetic bytecode. |
| `paintkit/filetool.dll` | Source-built DLL with three matching exports and one version resource. Tests cover file operations with rebuilt Script and Convert. |
| `paintkit/play50.dll` | Source-built DLL with three matching exports and 20 resource payloads. A host checks built-in startup and text with rebuilt Script. |
| `paintkit/spriteeng.dll` | Source-built DLL with three matching exports. Checks cover 42 message registrations, all stock Paintkit bitmaps, and drawing through rebuilt Play50. |
| `paintkit/vectorgfx.dll` | Source-built DLL with three matching exports. An isolated host checks drawing, path sampling, and asset replay. |
| `paintkit/sprstuff.dll` | Source-built DLL with three matching exports and 20 matching resources. Tests cover raster paths and BMP, TGA, and JPEG. |
| `dxcompiler.dll`, `dxil.dll` | Source-built 32-bit DLLs from the matching public revision. A shader compile and validation check passes. |
| `NR2003.exe`, `server.exe` | Both official Win32 Release links fail. Main reports 247 unresolved symbols. Server reports 165. Both targets list 287 named exports. See [recovery status](progress.md). |
| `config.exe` | Source-built EXE with 18 matching exports and nine matching resources. Its 42 named RTS imports bind to the rebuilt DLL. |
| `rts.dll` | Source-built DLL with 333 matching exports, including 19 data exports. Tests cover loading and selected calls. |
| `rend_ogl.dll` | Source-built DLL with 41 matching exports and its version resource. Both builds load with rebuilt RTS and create and release a Scene in a real OpenGL context. |
| `rendserv.dll` | Source-built DLL with 50 matching exports and one matching version resource. Tests cover module startup, named world and Scene creation, and shutdown with rebuilt RTS. |
| `rend_dxg.dll` | Source-built DLL with 41 matching exports, both aliases, and the version resource. Both builds load with rebuilt RTS, call `ParseString`, and unload. A Release check compiles a generated effect. Drawing remains untested. |
| `binkw32.dll` | Source-built DLL with 81 matching exports and seven resources. Checks cover loading, generated video and PCM, and a real Win32 bitmap. |
| `SierraPt.dll` | Source-built 32-bit Release DLL with 32 matching export names and ordinals and 54 matching resource payloads. Patch checks and downloads pass against loopback servers. |
| `SierraUp.exe` | Source-built x86 Release EXE with all nine original resources. Local checks cover its wizard, checksum dialog, and queued HTTP, passive FTP, and WON requests. Live update service behavior is unverified. |

The excluded `nr2003_recovered` library collects partial functions. `nr2003_config_recovered_objects` builds the inputs to `nr2003_config` without linking the EXE.

Each replacement needs the original interfaces and behavior. Current checks cover some imports, exports, calling conventions, data layouts, resources, and startup paths.

The source-built PapyRes output retains its private resource bundle and source-owned image data. Compiler startup, stack probes, and security support come from the current toolchain. Static image checks do not establish Windows exception delivery or runtime compatibility.

PapyRes evidence stays in `.local/papyres-component-v1/original-layout-dll-v1`. The current verification manifest is `.local/current-recovery-verification.json`; it links the native/current comparisons, actual library providers, unchanged-object transfers, data owners, and output layout. These workflows do not run original game code.
The Release interface audit is `.local/startup-integration-check/release-replay-integration-image-audit.json`. The current audit, `release-triangles-bicubic-geometry-image-digests.json` in that folder, records three changed DLLs with unchanged checked interfaces.
See [recovery status](progress.md) for the limits of the current build.
The older `.local/drop-in-components/current-build-coverage-v1.json` links the baseline component evidence. None of these reports qualifies a component as a drop-in replacement.

## Shared loading-head state

Config, Main, both renderers, rendserv, and server import RTS getter `10001AC0`, ordinal 224. It returns the address `1002FD8C`, not the stored value. The source must preserve shared storage rather than allocate a separate head for each component.

The rebuilt RTS DLL owns this state. Config and OpenGL import the getter by name. Main, DirectX, rendserv, and server still need a final check of this binding.

The observed callback slots can reach neighboring state when the signed callback count leaves its usual range. The source retains these addresses without defining a containing object or array size. See the [loading-state evidence](physics.md).

## Current recovery boundaries

Main and Server each have a separate 8,712,192-byte loader-zero range. The Main range starts at `00761000`; the Server range starts at `00760000`. Each EXE also has a separate range of file-backed startup zeroes before that address. Address views share storage and do not set object sizes.

Server uses a separate process entry at `006C6110` and `WinMain` at `005F4C90`. The compiled entry uses the native x86 exception frame and dispatcher.
Main and Server now build separate audio rate and pan objects. The latest Main probe no longer reports unresolved references from the Server startup table. The object check finds no path to that table through symbols with one known provider. This check does not prove full image isolation.
Server's model bank uses shared helpers with no image-specific data references. The normal collision query, solver, and contact routines have source in both images. The object audit covers those routines and their data, not the complete live path.
The build maps 249 Server resources. The full Server link remains open.

Config links its startup tables, descriptor functions, and 18 exports. The stock entry is `00424E82`. Both builds also retain the nine local resource payloads.
The linked images bind 42 named imports to the rebuilt RTS DLL. Some stock imports are absent. The builds use current compiler runtime libraries.
The evidence is `.local/config-build/verified-config.json`. The checks do not include launching Config or testing its dialogs.

OpenGL keeps both read-only interface windows and the 135-slot table at `100659F8`. Both builds use 37 named RTS imports. Eleven stock file imports are still absent. See the [graphics checks](graphics.md#opengl-renderer).

Networking supplies all 42 mandatory recording callback bodies. The [recording evidence](networking.md) lists their addresses and checks.
The complete recording lifetime and Main linkage remain open.

The [graphics](graphics.md), [physics](physics.md), [menus](menus.md), [core](core.md), [networking](networking.md), and [runtime](runtime.md) pages record exact addresses and evidence. Their checks retain explicit limits for provider assumptions, private frames, faults, floating-point state, and exceptions. No partial function count or finite comparison establishes complete game compatibility.

## File validator

`src/core/validate.cpp` implements the file validator. It opens each match by its base name, even if the search pattern names a different folder.
It reports results on standard error and returns zero. It preserves the stock search limit and the two seeded checksums.

Stock `validate.exe` SHA-256 is `3989f15cc2c74716630ae8cdd0258c38caac84476d64168a5208fb303474f779`.
The input loop starts at `00401050`, the file check at `004010E0`, and the marker search at `00401000`.
The checksum starts at `004012B0`. The table generated from its polynomial matches all 256 entries at `0040B150`.
The formatter at `00401340` writes to the standard error stream at `0040B590`.
The file search wrappers start at `004014DC`, `004015A9`, and `00401671`.
Ghidra evidence stays in `.local/validate-evidence.json`.

The rebuild uses the current Microsoft C runtime instead of the stock startup at `00402039`.
Both builds are 32-bit console EXEs. They have no exports, resources, or delayed imports. Their only DLL import is `KERNEL32.dll`.
Debug and Release pass five command-line cases with synthetic files. The tests cover normal files, error messages, wildcard matches, and folder searches.
The stock EXE never ran. The tests do not establish that the two C runtimes handle every edge case in the same way.

## Paintkit extensions

`convert.dll` handles ten Unicode and escape conversion commands. Its stock command handler starts at `10001530`.
`soundext.dll` uses SoundNone. It reads compressed WAVE ranges and tracks the time for six sound channels. It does not decode or output audio.
The stock sound command handler starts at `100012D0`, and its clock update starts at `100010A0`.

Both DLLs retain the three stock export names and numbers. The source records the stock function addresses.
The Play50 host gives both extensions a table of callable functions at `100244CC`. The table evidence stays in `.local/paintkit-dispatch-evidence.json`.
Tests with a synthetic host cover registration, selected conversions, wave start and stop, and cleanup in both builds.
The original Play50 host did not run. These tests do not establish compatibility with that host.

FileTool uses Windows file operations and the Paintkit message interface at `10002550`. The disk query at `10004670` uses C++.
The rebuilt DLL works with rebuilt Script and Convert in a test host. The test covers file reads, writes, deletion, number selection, and wildcard lists.
FileTool does not repeat the stock error that frees a name still in the list. Ownership of raw buffers returned to other subscribers remains unverified.
Evidence is `.local/paintkit-filetool-build/verified-filetool.json`.
Script keeps the string pool at `10001000..10001895`, message dispatch at `10006C10` and `10006ED0`, and the interpreter loop at `10001A10`.
Both builds retain the three stock exports and the version resource. A test host loads the DLL and runs synthetic integer and float bytecode.
The tangent instruction uses the current math library. Original Play50 behavior, all script operations, and floating-point errors remain unqualified.
Evidence is `.local/paintkit-script-build/verified-script.json`.

Play50 routes messages at `100069E0` and loads plugins at `10007120`. An isolated host loads and unloads rebuilt FileTool through this interface.
The catalog reads ordered LBRC archives, joins split reads, and frees nested ranges. The read scheduler at `10005D90` checks time and priority before reading.
PlayView handles startup, script timers, display state, palettes, and the frame loop at `1000B7C0`. Input and Button Manager feed the shared cursor and hit test.
DataTable at `10005260` reads and searches values and tags. AnimationEngine at `100027E0` passes start, pause, frame, and cleanup checks with synthetic data.
UnicodeTextOut loads AMIF fonts, wraps text, finds the caret, and draws glyphs. A test host calls the built DLL with rebuilt Script and SpriteEngine.
Evidence is in `.local/paintkit-play50-build/verified-play50.json` and `.local/paintkit-spriteeng-verified.json`. Full game startup remains unverified.

SpriteEng finds the topmost view at `1000456D`. The same depth word controls draw order and hit testing. Tests cover scaled coordinates, sprite selectors, and both direct and packed alpha.
Sprite placement at `10006710`, scaling at `10006A80`, and removal at `10006BF0` keep depth order and cache ownership. The redraw pass at `10006E00` merges the exposed areas.
The blitter at `10008DE0` draws scaled and unscaled sprites onto a clipped BGRA surface. Both builds check the alpha modes, packed commands, fixed-point sample positions, and background fills.
The frame pass at `10006C60` draws into a host buffer and sends the changed areas in display coordinates. Tests cover overlapping sprites, clean frames, and a missing display buffer.
The bitmap loader at `10007F60` decodes all 386 bitmaps in `paintkit.rsc`. Both builds match reference pixels and packed data. Generated inputs also check legacy indexed and 16-bit formats and JPEG alpha.
The JPEG decoder uses the [IJG 6a release](https://www.ijg.org/files/jpegsrc.v6a.tar.gz) and keeps its unmodified README. This software is based in part on the work of the Independent JPEG Group.
The `SPRT` commands at `1000B2A0` and `1000AF60` use FileTool's offset-before-buffer order. Stock SpriteEng sent those fields in the opposite order. The rebuilt pair passes an offset read and write check.
SpriteEngine returns a stable record pointer. The checked Play50 callers only test whether it is null. Other callers and full-game rendering remain unverified.

VectorGfx receives messages at `10001000` and draws into a locked bitmap at `10004BA0`.
Both builds keep the three exports and pass an isolated host check for fill, stroke, path sampling, vector replay, and thumbnails. The check uses synthetic assets, not full game playback.
Evidence stays in `.local/paintkit-vectorgfx-component-verified.json`.

SpriteStuff registers 21 messages at `1001EE30` and dispatches them at `1001F0F0`.
Both builds check direct and packed pixels, pair and array copies, affine rendering, and outline ownership. The image paths at `100049B0` and `100110B0` read and write BMP, TGA, and JPEG through FileTool with synthetic inputs.
Evidence stays in `.local/paintkit-sprstuff-build/verified-sprstuff.json`. These checks do not establish full Paintkit compatibility.

## OggEnc

`oggenc.exe` builds from the [Xiph Vorbis Tools 1.0rc2 release](https://downloads.xiph.org/releases/vorbis/vorbis-tools-1.0rc2.tar.gz).
It includes the public libogg and libvorbis 1.0rc2 sources. The build makes sure that each archive matches its published SHA-256.
The OggEnc source uses GPL version 2. The build keeps the license files beside the local source.

Stock starts the encoder at `00403280` and parses command options at `00403B40`.
The version text and selected command messages match the public source. Ghidra evidence stays in `.local/oggenc-evidence.json`.
The rebuild uses the current C runtime instead of the stock `MSVCRT.dll` imports. It uses `lrint` in place of the old assembly conversion.

Both builds report `OggEnc v0.8 (libvorbis rc2)` and encode a synthetic stereo WAVE file.
An independent decoder reads all 8,820 frames. It finds the two input tones in the correct channels.
The check covers one input format and does not prove that every file or option matches stock behavior.

## Shader libraries

Both stock DLLs report version `1.9.2602.17 (21d28f727)`. The build uses the [matching public Microsoft source](https://github.com/microsoft/DirectXShaderCompiler/commit/21d28f727ad395b59394815ef76012e432f7e4e5). Both Release version resources (`16/1/1033`) match the stock payloads byte for byte. The resource build does not change the separate `dxcversion.inc` used by the runtime version query. See `.local/startup-integration-check/release-dxc-version-resource-audit.json`.
`DxcCreateInstance` and `DxcCreateInstance2` keep export numbers 2 and 1. The stock factories start at `10001A00` and `10001960` in `dxcompiler.dll`, and at `100017D0` and `10001730` in `dxil.dll`.

The same Release DLLs go into both game folders. The compiler builds a synthetic shader to DXIL and SPIR-V. The rebuilt `dxil.dll` validates the DXIL output.
The local DLLs use the current compiler runtime and are not signed as Microsoft releases. The test does not cover driver validation or signature checks.
Evidence stays in `.local/dxc-build/verified-interfaces.json`.

## Sierra patch library

`SierraPt.dll` reports SierraUp version `1.4.1.0`. Its startup starts at `1004AC6C`; its 32 export names resolve to 31 addresses.
Both Win32 builds check loader paths, heap, arguments, code pages, environment, streams, thread data, and exit callbacks.
The `SierraPt` target binds all 32 exports and uses 54 resources.
The target copies the DLL into the game folder only after a successful link.
The configuration code uses native constructor slots and the SierraPt exit list. Both builds check the defaults, directory server list, and proxy file lifetime. Evidence is `.local/sierrapt-config-lifetime-native.txt`.
The transport slot at `10017420` publishes the new object at `100807D8`. The key slot at `10037050` constructs six integers and registers guarded cleanup. The Release object keeps both slots and all 817 local key bytes. A Win32 check covers the seed packet at `100483A0` and its counted storage. The seed setter, key parser, and reduction still block key startup. Evidence is `.local/sierrapt-config-lifetime-native.txt`.
The transport constructor at `10033260` uses the private socket, timer, and thread state. The AsyncSocket table at `10069EA8` and its constructor, bind, connect, send, and receive routines compile. A Win32 check covers unopened TCP and UDP owners, transfer counts, and cleanup. The socket clock at `1004AD45` uses the image's private time zone. An offline check covers the UTC minute cache and the readable wait at `1001DCE0`. Evidence is `.local/sierrapt-wonsocket-native.txt` and `.local/sierra-build/sierrapt-clock-wait-native.txt`.
The four window position records use the shared CWnd method table at `1006B868`. A Release check covers their handles and guarded reverse cleanup. Evidence is `.local/sierrapt-cwnd-provider-digests.txt`.
The lookup at `10059C23` checks the window message map before its base map. Release checks cover ID ranges and cached results.
Menu lookup uses the handle maps at `1005C291` and `1005C2A6`. The device context routines at `1005D3AF`, `1005D451`, and `1005D4CE` use the same map lifetime.
The Release linker resolves all five providers. This does not exercise window creation or message delivery.
The printer update at `1005C447` keeps the original global memory locks. The Release linker resolves it against Winspool.
Window procedure dispatch at `10058BF1` saves and restores the thread message. Dialog centering at `1005AAF8` uses the monitor work area for top-level windows.
The Release linker resolves both providers. No dialog ran.
The dialog map at `1006B288` keeps eight handlers. The button map at `10068F58` uses the base window map.
The Release object matches the original handler order and signatures.
The patch file check reads the original 32-bit length and CRC rules at `100141F0` and `10007300`. `SierraUp.exe` shares the CRC step and checks its cancel byte around reads at `00483DF0`. Both Win32 modes match a known CRC across a 32 KiB read boundary and return zero on cancellation. Evidence is `.local/sierra-checksum-cancellation-verified.json`.
The browser export at `1000E590` reads the Windows HTML association and passes the URL to its handler. An isolated Win32 check verifies the registry calls and process arguments without starting a browser. Evidence is `.local/sierrapt-browse-verified.json`.
The proxy helpers at `10029DF0` and `10029FF0` cache the first read and write or remove `_wonwebproxy.txt`.
`SP_ConfigureProxy` at `10014D60` builds dialog `0x27DC`. A real Win32 check for Init at `10015210` covers the bitmap, labels, proxy address, Help, and control states. It does not run the modal loop at `10058519`. Evidence is `.local/sierrapt-proxy-initializer.txt`.
Release checks cover text, templates, default messages, owner draw, and child forwarding. HWND lookup at `10058DB2` and attachment at `10058DF7` have separate checks.
Command routing at `1005B71A`, control exchange at `1005DDA1`, and class registration at `1005B045` use C++.
The Release linker resolves window creation at `100592F2`, the create hook at `1005906E`, and indirect dialog creation at `1005821B`.
The 31-slot WinThread table at `1006C1E8` compiles. An isolated Win32 check covers message dispatch, idle rules, quit status, and handle cleanup. It does not run the updater. Evidence is `.local/sierrapt-win-thread-table-native.txt`.
The 39-slot CWinApp and updater tables at `1006C120` and `10069B6C` match the native slot order and argument cleanup. The updater keeps three distinct entries. Evidence is `.local/sierrapt-framework-app-table-receipt.txt` and `.local/sierrapt-derived-app-table-receipt.txt`. The app did not run.
The paint callback at `10015930` uses the recovered DC and pen code. System command `100156B0` routes to About or the default handler. Win32 checks cover the version fallback and nine frame colors.
The theme loader at `10007CB0` serves both dialog paths. A Win32 check uses test text to cover all 156 color reads, bitmap fallback, brush cleanup, and private `errno` on overflow.
The text loader at `10002790` reads module resources and expands the selected patch fields. An isolated Release check covers module order, multibyte input, byte, KiB, and MiB labels, and the six text parts at `10002D00`. Patch size formatting still uses the host locale.
The download selector at `10016640` publishes and clears the selected patch. The Init check for `10016B40` covers site filtering, label order, list item data, and cleanup. Browse at `10017110` keeps the file filter, saves the selected path, and restores the working directory. The check covers both results with scripted paths and cancels a real Win32 picker. Evidence is `.local/sierrapt-download-source-native.txt`.
The Visit Host and Validate Download dialogs have source constructors, destructors, and 52-slot tables. Visit Host Init at `100183E0` resolves. A hidden Win32 check covers bitmap replacement, placement, and cleanup. The full dialog did not run. Evidence is `.local/sierrapt-visit-host-native.txt`.
The Fetch dialog at `10009220`, `10009430`, and `10009670` uses the original five slot overrides. Transfer startup at `1000A7A0` runs the banner and patch separately. The rebuilt DLL passes HTTP download, FTP resume, and stale-file replacement through the real dialogs. The checks compare file bytes and validate an FTP checksum. Evidence is `.local/sierra-build/sierrapt-download-dll-native.txt`.
Evidence is `.local/sierra-build/` in `proxy-native-digests.txt`, `modal-provider-ranges.txt`, `window-handle-ranges.txt`, `proxy-system-command-ranges.txt`, and `proxy-button-frames-ranges.txt`.
`SP_CheckMessageOfTheDay` at `1000D870` uses the operation at `10027E30`. The Release object keeps all four operation slots. A Win32 check of payload reader `10028700` covers 2,520 text bytes, the leading marker, CRLF, and empty and missing files. Evidence is `.local/sierrapt-motd-operation-receipt.txt`.
HTTP constructors at `1002A120` and `1002A4B0` keep the four native slots. A Win32 check covers the unopened stream socket at `1001E220` and its reference releases. SierraPt and RTS share the private scanner and keep separate locale state. The check covers HTTP status, numeric fields, scansets, floats, and SierraPt CP932. No HTTP service was contacted. Evidence is `.local/sierrapt-http-operation-receipt.txt` and `.local/sierra-build/sierrapt-string-scan-native.txt`.
Win32 checks cover three HTTP date formats, SierraPt's private narrow and wide environment tables, daylight cutoffs, and an end rule that crosses midnight. The full header and transfer paths did not run. Evidence is `.local/sierra-build/sierrapt-http-headers-native.txt`.
The blocking line read at `1001E670` uses the private heap and keeps the old result after errors. An offline Win32 check covers CRLF, counted zero bytes, growth, timeout, and EOF. Evidence is `.local/sierra-build/sierrapt-http-line-native.txt`.
The queued read at `1002BFA0` passes three checked child reads through the private operation pump. The Win32 check covers FIFO order, a paused read, EOF, and the close notice. Evidence is `.local/sierra-build/sierrapt-http-queue-native.txt`.
The connect path at `1002B190` uses the proxy when set. An offline check covers default and explicit ports, the socket error result, timeout, and deferred completion. Evidence is `.local/sierra-build/sierrapt-http-connect-native.txt`.
The request writer at `1002B330` keeps counted bytes and adds resume headers for an existing file. A Win32 check covers both request forms, partial sends, and the queued status read. Evidence is `.local/sierra-build/sierrapt-http-send-native.txt`.
The response body at `1002C060` passed checks for fixed-size and EOF reads, writing and appending files, and setting file time. The real operation pump also passes checks for progress and cancellation. The check supplies socket bytes in-process and makes no network connection. Evidence is `.local/sierra-build/sierrapt-http-body-native.txt`.
The FTP operation at `10026070` passed blocking and queued transfers against a loopback server. It also checks resume acceptance and refusal, exact command bytes, and three reply errors. Evidence is `.local/sierra-build/sierrapt-ftp-get-native.txt`.
Patch workers at `100116C0` and `10011AC0` use directory operations at `10029510` and `10024EC0`. Loopback checks cover paged replies, version filters, an older version with no requested optional update, a required update, and a failed reply. An isolated worker check also covers source priority and copied records. Evidence is `.local/sierra-build/sierrapt-version-check-native.txt` and `.local/sierra-build/sierrapt-download-dll-native.txt`.
`SP_MessageBox` at `1000D990` uses the shared timeout dialog and native modal loop. A generated Win32 dialog passed three calls with configured and borrowed owners. Both caller windows survived and were enabled again. Evidence is `.local/sierrapt-message-box-native.txt`.
The message scroll control at `10069880` passed a real Win32 check for clipping, page steps, thumb drag, and child cleanup. This does not run the enclosing dialog. Evidence is `.local/sierrapt-motd-scroll-text-native.txt`.
`SP_SelectOptionalPatch` at `1000E180` uses resource `0x27E3` and returns true only for `IDOK`. Init and all seven message-map entries compile. The list and scroll maps passed an isolated Win32 check. Details at `10010C60` uses the selected patch, a progress window, and native cancel and timeout rules. The full dialog has not run. Evidence is `.local/sierrapt-optional-detail-receipt.txt`.
The SierraPt open, close, and allocation routines at `10049769`, `1004967F`, and `1004ED5E` use the private CRT. Win32 checks cover append, rewind, text translation, invalid modes, and descriptor table growth. Formatted output at `100496FC` passes mixed format, buffer rollover, and pipe flush checks. The dialog still needs the private locale setter at `1004A39D`. Evidence is `.local/sierra-build/sierrapt-stream-entry-ranges.txt` and `.local/sierra-build/sierrapt-stream-format-ranges.txt`.
`SierraUp.exe` selects its handler at `0043F160` and keeps the counted URL from `0043EF90`. A separate Win32 check covers its quote rules and embedded NUL bytes without starting a browser. Evidence is `.local/sierraup-browser-verified.json`.

The rebuilt Release `SierraUp.exe` uses the private startup from `0048CC55` and `WinMain` from `00403EF0`. All nine resource keys and payloads match. The original EXE was not run.
The launcher at `00402A10` writes six restart settings and prepares a detached process. Six Win32 checks cover argument trimming, write order, handle cleanup, and both failure branches. The checks do not launch a process or write an INI.
The icon setup at `00403980` builds a mask and sends `WM_SETICON` before saving the icon. A hidden Win32 check covers the mask and both references. BMP and WIM checks cover row order and alpha. GIF frame decode at `00425770` passed five generated inputs, including interlacing, animation, and truncation. GDI display and playback were not checked. Evidence is `.local/sierraup-bmp-wim-receipt.txt` and `.local/sierraup-gif-decoder-receipt.txt`.
The Component, Container, RootContainer, Window, and MSWindow tables compile. An isolated check of the message handler at `004377A0` covers window bounds, fallback, and signed input events. The Container cast accepts the rebuilt Container tables and rejects a plain Component. Stock-only tables and full Window cleanup remain outside these checks. Evidence is `.local/sierraup-mswindow-message-receipt.txt` and `.local/sierra-build/sierraup-container-cast-native.txt`.
The transport pump at `00438E10` passes an isolated queue check. The extended scheduler at `00451660` uses one local UDP wake socket. Its Win32 check covers wake delivery, socket readiness, entry replacement, removal, and shutdown. Evidence is `.local/sierraup-transport-owner-native.txt` and `.local/sierraup-extended-socket-native.txt`.
The Dialog, MSDialog, and About tables at `004A7824`, `004A8070`, and `004A73DC` keep their native slot order. About setup at `004012B0` uses the rebuilt label and button constructors. An isolated Win32 check covers both widget tables, font ownership, button input, and bevel pixels. The full About dialog did not run. Evidence is `.local/sierra-build/msbutton-mslabel-native.txt`.
The message box at `0040E090` uses a 44-slot table at `004A83C8`. An isolated Win32 check covers one, two, and three buttons, label wrapping, centering, and release of text and fonts. The modal loop did not run. Evidence is `.local/sierra-build/sierraup-message-layout-native.txt`.
The early startup switches at `004448F0` and `00444E80` use the counted option reader at `0043AF20`. A Win32 check covers working-directory changes and failures, quoted values, comments, and counted version bytes. Evidence is `.local/sierra-build/sierraup-startup-options-native.txt`.
The section filter at `00443F60` passes checks for case, line breaks, and trailing foreign sections. The page image getter at `0042EDF0` checks both IDs in each collection before moving on. The text getter at `00430080` preserves counted text across six resource IDs. The separator at `0040DB60` paints its two lines into a real GDI bitmap.
The switch processor at `00447E40` handles nested config files and help settings. A Win32 check converts a generated resource-only DLL to WRS at `0046D7D0`. It covers bitmap fallbacks, icon and text output, timestamps, and cache reuse. The check does not load stock code or launch an editor. Evidence is `.local/sierra-build/sierraup-legacy-converter-win32.txt`.
ScrollArea at `00412550` and MSScrollContainer at `0040D4C0` pass Win32 checks for wheel input, thumb drag, linked scroll positions, and tiled drawing. Evidence is `.local/sierra-build/sierraup-scroll-providers-win32.txt`.
The Welcome page at `00466700` and TextArea at `004149C0` pass an isolated Win32 check for line breaks, wrapping after resize, focus, glyph pixels, and cleanup. The check does not drive the other pages or the event loop. Evidence is `.local/sierra-build/sierraup-welcome-win32.txt`.
Optional Patch at `00461950`, Visit Host at `00459170`, and Message of the Day at `00463D70` pass isolated Win32 checks for setup, focus, and cleanup. The checks cover the Details button and the Visit result when no patch is selected. The DNS worker at `00482AD0` passed a queued check with a numeric loopback address. MOTD file reads and all 308 status names also passed. Evidence is `.local/sierra-build/sierraup-wizard-pages-win32.txt`.
Version Check at `004626C0` passed waiting, required, optional, and failure cases from the worker list. Product completion at `00455B20` copies the patch records and detail path. Patch Details at `00460520` passed cache reuse, and the proxy file helpers passed save, reload, and removal. The checks did not start HTTP or FTP. Evidence is `.local/sierra-build/sierraup-version-details-win32.txt`.
Host Selection at `0045DB10` passes a Win32 check for column sizes, row ownership, and Next button state. Download at `00459EE0` passes setup and progress checks. The patch validator at `00457930` checks a generated file through the Win32 modal loop. The proxy editor also passed real key input and cleanup. Evidence is `.local/sierra-build/sierraup-host-download-win32.txt`.
HTTP at `0047F2C0`, passive FTP at `0047C210`, and the shared server request at `0044B340` passed blocking and queued checks against local peers. The directory and version checks compared exact request bytes and parsed replies split across frames. MOTD at `0047DF20` fetched two files and retried after HTTP 404. Evidence is `.local/sierra-build/sierraup-release-win32.txt`.
The text model at `0042AF40` retains counted text and measures it at `0042AC40`. A Win32 check uses the private heap and checks reference changes, embedded views, CRLF, and line rebuilding. Evidence is `.local/sierra-build/about-text-model-native.txt`.
The WrappedText constructor at `0042AA80` owns a shared empty string and its line list. A Win32 check covers release order, wrap width changes, and the shared control sizing at `0040C2B0`. Evidence is `.local/sierra-build/about-controls-native.txt`.
WrappedText paint at `0042B070` and shared button text paint at `0040C430` passed a GDI bitmap check. It covers centered lines, embedded views, disabled text, and focus outlines. Evidence is `.local/sierra-build/wrapped-text-paint-native.txt`.
Overlay placement at `0041FDB0` uses the manager's active Window and a borrowed view stack. Isolated checks cover bounds, nested views, and reuse of a parked popup. They do not open a new popup. Evidence is `.local/sierra-build/overlay-placement-native.txt`.
The Window font cache at `0041DA60` and manager lookup at `0041F260` passed a Win32 check with real GDI fonts. The check covers case-insensitive names, a null factory result followed by a retry, and release of the last font owner. Evidence is `.local/sierra-build/sierraup-font-lookup-native.txt`.
The manager queue at `00420470` retains the event and appends it under the manager lock. An isolated check covers ordering, null events, references, and lock release. Evidence is `.local/sierraup-enqueue-native.txt`.
The MSFont constructor at `00435370` and its eight-slot table at `004A910C` use GDI. An isolated check covers face ownership, font settings, character and text widths, metrics, and private DC cleanup. Evidence is `.local/sierraup-msfont-receipt.txt`.
The secondary view uses the layout rules at `00427010`. Release checks cover scaled resize, size clamping, callback order, and list cleanup. The UpdateControl table at `004A9374` keeps all 44 slots. The queue at `0043CF10` passes a Win32 check for cancellation gates, ordering, ownership, and event delivery. Evidence is `.local/sierraup-update-control-native.txt`.
View removal at `00420190` uses event dispatch at `00405D20` and modal stack refresh at `0041F7D0`.
View context at `00406190` walks parent views. Activation at `0041E080` checks every child before changing state.
Root selection at `00406E40` keeps flagged views at the end of the list. A Win32 check covers moving a view between parents, reference counts, and notification after it is linked.
Layout registration at `004066D0` applies the frame rules before retaining the record. The Win32 check covers combined flags, parent-relative coordinates, callback order, and cleanup. Evidence is `.local/sierra-build/updater-view-ranges.txt`.
The Release linker resolves the image factory at `004352E0`. A Win32 check covers drawing, bitmap copy, pixel readback, and cleanup. Full resize and active removal still need the root cast and window manager. Evidence is `.local/sierra-build/updater-native-image-ranges.txt`.
Validation at `00448770` checks settings in stock order. The context at `004C8B18` retains its original size. The constructor at `004317A0` and destructor at `00431E80` keep the reader and settings cleanup order. A Win32 check covers settings tree erase at `00434890`. Evidence is `.local/sierra-build/updater-view-ranges.txt`.
The resource text getter at `0042F210` checks the custom, language, and built-in collections in that order. Release checks cover counted search, shared text replacement, fallback, and patch-size number formatting. The private locale setter at `0048DEA0` uses the original category order. The qualifier at `004944CA` resolves and writes the Windows locale name and identifiers. Evidence is `.local/sierra-build/sierraup-qualifier-ranges.txt`.
The monetary initializer at `00493E8B` reads Windows locale fields and keeps the numeric fields. A Release check covers two locales, failure rollback, and reset to C. Evidence is `.local/sierra-build/sierraup-locale-state-ranges.txt` and `.local/sierra-build/sierraup-locale-fields-ranges.txt`.
The numeric initializer at `00493C7F` updates the active record and decimal cache. Release checks two Windows locales, failed lookup from the boot locale, and reset to C with a monetary record still active. Evidence is `.local/sierra-build/sierraup-numeric-locale-ranges.txt`.
The character and time initializers at `004940C6` and `00493710` keep their own tables. Release checks cover CP932 lead bytes, failure cleanup, language names, country formats, and reset to C. Evidence is `.local/sierra-build/sierraup-ctype-locale-ranges.txt` and `.local/sierra-build/sierraup-time-locale-ranges.txt`.
The SierraUp string errors at `0048C05B` and `0048C119` still need the original exception layout and unwind behavior. The current standard library exceptions do not match. Static evidence is `.local/sierraup-string-errors-native.txt`.

## Bink library

State code includes key-frame lookup at `30005CC0`, sound setup at `300039A0`, and allocator setup at `30001000`.

Isolated Win32 checks cover search order, sound callbacks, and aligned memory that keeps its original freeing callback. The error string stays within its 256-byte buffer.

`BinkSetSoundOnOff` at `30006E80` returns the sound driver's result. Debug and Release checks cover ring reset, refill, and the wait for the byte counter.

`RADTimerRead` at `3000B6A0` uses the Windows counter when available. Debug and Release checks cover startup, wraparound, and the fallback clock. Evidence for both routines is `.local/bink-timer-sound-verified.json`.

Buffer placement at `300018D0` and `30001980` preserves alignment, clipping, and overlay visibility. Checks cover both Win32 build modes without calling the real DirectDraw driver.

`BinkDDSurfaceType` at `300036D0` matches 16 pixel formats. The check uses a simulated DirectDraw surface. Evidence is `.local/bink-buffer-error-native.json`.

Buffer lock, unlock, and clear at `30002EA0`, `30002FE0`, and `30003680` preserve the drawing pointer, surface recovery, and cursor calls. Debug and Release checks cover all 16 clear formats. Evidence is `.local/bink-buffer-lock-verified.json`.

Both builds check frame advance, wait timing, pause, summaries, dirty rectangles, and the audio ring. The buffer checks cover scale flags, DirectDraw calls, and all ten descriptions. Evidence is `.local/bink-movie-timing-native.json` and `.local/bink-buffer-present-native.json`.

The DIB path at `30001B70` draws through an aligned Win32 bitmap and frees its handles at `30002DD0`. The logo stays in the private build folder. Evidence is `.local/bink-buffer-lifetime-native.json`.

The audio packet reader and split-radix transform at `3001BC20` and `300173E0` use C++. Both builds decode two generated track blocks to PCM16 and PCM8, including overlap and clipping. A Windows handler checks the inexact power record. Evidence is `.local/bink-track-native.json` and `.local/bink-audio-transform-native.json`.

`BinkOpen` at `30003A50` reads caller memory, owned files, and borrowed Windows handles. `BinkDoFrame` at `30005740` calls the plane decoder at `30008AB0`. Both builds decode generated movies and check exact packed, planar, and RGB output.

The DLL keeps all 81 export names and ordinals and seven resource payloads. The loader at `3002C325` and the private CRT heap support real load, unload, and reload. A WinMM check covers queue control and the system DirectSound factory opens a device. Miles still requires a separate driver. The DLL uses current compiler support imports; no full-game run was checked. Evidence is `.local/bink-build/verified-bink.json`.
