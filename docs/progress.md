# Recovery status

The complete game remains unrecovered. The target is source-built replacements for every original EXE and DLL in the original folder structure. A compiled function collection does not meet that target.

## Component builds

Win32 Release has 25 of the 27 original EXE and DLL paths at `build/Release/Papyrus/NASCAR Racing 2003 Season`. `NR2003.exe` and `server.exe` are missing.
The static audit matched headers, exports, and resource payloads for all 25 files. All 168 imports checked against bundled DLLs match an export.
Since the previous Release audit, `binkw32.dll`, `rts.dll`, and `vorbisfile.dll` changed. All three kept their checked interfaces. The other 22 images stayed byte-for-byte the same.
See `.local/startup-integration-check/release-server-chat-wide-service-big-integer-image-digests.json`. These checks do not prove that the files can replace the originals.
The saved Debug build has 23 images. It also lacks `SierraPt.dll` and `SierraUp.exe`. See [component status](components.md).

Both official Win32 Release links still fail. Main reports 247 unresolved symbols, down from 252. Server reports 165, down from 171. Five paired startup entries and the Server chat decoder remove these symbols and add none. See `.local/startup-integration-check/official-release-server-chat-wide-service-big-integer-abi-link-obligations.json`.
Main defines the base, rectangle, and empty layout control tables. Their Release objects match the stock callback order. The tables remove three unresolved symbols and add none.
Five more layout tables brought Main from 299 to 295 unresolved symbols. The next build bound the integer format and the contact payload updater, removing two symbols and adding none. See [layout controls](menus.md#main-layout-controls).
Five multiline and button base tables remove five more Main link errors and add none. The Release object check covers 166 slots, 11 table stores, and eight callbacks.
The cached, session, and nine-image view tables remove three more Main link errors and add none. The Release object check covers 75 slots, six table stores, and 17 functions.
The bitmap sprite table removes one more Main link error and adds none. The Release object check covers 26 slots, two constructor stores, and 24 functions. The rectangle subtype table is still separate and unbound.
Main now defines both [garage state tables](core.md#main-garage-state-tables). This removes two unresolved symbols and adds none.
The [draw state and Main input startup routines](core.md#draw-state-and-input-startup) remove two more Main link errors and one Server link error. They add none.
The [replay holder startup routines](core.md#replay-holder-startup) remove one unresolved symbol from each link. They add none.
The [Server scoring and paired menu stream startup routines](core.md#server-scoring-and-menu-stream-startup) remove one more Main link error and two more Server link errors. They add none.
The [Main session input table and direct scales, and the Server list command](core.md#session-input-and-list-command) remove four Main link errors and one Server link error. They add none.
The [Main track-rule loader and Pit/Panic startup](core.md#main-track-rules-and-pit-paths) remove four more Main link errors. They add none and leave the Server link list unchanged.
The [Main track frame routines](core.md#main-track-frame-segments) remove three more Main link errors. They add none and leave the Server link list unchanged.
The [track descriptor startup routines](physics.md#track-descriptor-startup) remove eight link errors from each build and add none.
The paired `AppNodeDescriptor` and Server `AppearanceDescriptor` startup routines remove one more Main error and two more Server errors. They add none.
The paired light and Portal startup routines, plus Server Group and Shape, remove three more Main link errors and five more Server link errors. They add none.
The paired Progressive descriptors and Server LodSwitch and StateSwitch remove two more Main link errors and four more Server link errors. They add none.
Server Animated Transform, Transform, and Billboard remove three more Server link errors and add none. This build did not rerun the Main link.
The Main description bridge now passes the register result of the Win32 unlock call to the first child. The Main build adds no link errors. See [track descriptor startup](physics.md#track-descriptor-startup).
Eight [Server vertex descriptor startup routines](physics.md#server-vertex-descriptors) remove eight Server link errors and add none.
The [Triangle, BiCubic, and Geometry startup routines](physics.md#triangle-bicubic-and-geometry-descriptors) remove one Main link error and five Server link errors. They add none.
The Main contact payload updater at `005B2430` keeps the x87 operation and store order, reloads the model index before each lookup, and preserves the raw return value. The Release object check covers both calls through the existing visitor. It does not cover the rest of the session contact pass.
The Main worker text buffer update at `0062E490` uses C++. The Release object keeps the buffer access and release order. Its caller at `0066A6FE` still tests the low return byte. This removes one unresolved symbol and adds none.
Main's shutdown wrapper at `004F5A20` jumps to the existing model release routine at `004346F0`. The Release object calls that routine directly from the shutdown task. This removes one unresolved symbol and adds none.
Main now uses separate zero-filled pointer cells at `00F9F220` and `00F9F224` for the initial narrow and live wide environment vectors. The live narrow vector at `00F9F21C` is unchanged. The Release object check found only the two new data symbols and no changes to the calling code.
Main's environment entry lookup and string copy now use C++. The Release object still reloads the entry after a prefix match and reloads the vector base before computing the index. The copy returns the CRT copy routine's result.
Main now compares environment names at `006D3990` in C++. The Release object keeps the left byte and word alignment reads, one aligned 32-bit read per pass, and one fresh right byte read per comparison until the first difference or matching zero.
Main also looks up narrow environment values and compares their multibyte prefixes in C++ at `006D72FA` and `006D8E87`. The Release object keeps the wide-vector fallback, the fresh reads of environment entries, and the code-page read before the locale read.
Main initializes its narrow environment from the live wide vector in C++ at `006D8EC6`. The Release object keeps both converter calls and rereads the wide entry before the second call.
Main copies the environment vector in C++ at `006D9B2D`. It keeps small assembly writes for the original destination accesses, including the final instruction that reads and clears the terminator word.
Main now has the writable `playrecs.ini` pointer, two independent registry guard bytes, read-only x87 operands, and five engine polynomial coefficients. The polynomial object kept the same x87 instructions and extended return. The indexed engine table remains unbound because the profile path has no proven index limit.
The client revision and controller packet address use the existing Main zero-filled storage. The particle flags have one writable 32-bit word. The Release object check confirms that the three use sites kept their instructions. It does not check later writers or calls into the game.
The registry draw code uses the named `rts.dll` data import `mgetDebugMemory`. The Release object loads the imported word's address, passes it in ECX, and calls the current callback stored there. This check does not run the registry draw code.
Main stores the session result bound in one writable word at `0074C6F4`. The Release objects keep the mode store before the bound store. Results initialization loads the bound separately before the loop and during each pass, then compares it as a signed value. The Main reset at `00538C00` remains unrecovered.
Startup slot 861 sets up five spotter records in both builds. The Release objects keep the order and width of all 16 writes per record. The later spotter reset is separate.
Main uses one collision-link table at `006F6118` and publishes its view at offset 4 for the physical model bank. The part-base table at `006EE620` is no longer unresolved. The Release objects use one flag-byte read, one table-pointer store, and a free only when bit 0 is set in both base deletes.
Main now defines the six-slot collision bounds table at `006F6100`. Both builds share the bounds query. The Release objects keep the detach call before the fresh plane reads, the x87 operation and store order for each corner, and both chain-end reads. Their forwarding wrappers match the original instructions. These are object checks, not in-game collision tests.
Main now defines the plane table at `006EE5EC` and the holder table at `006EE608`. Both builds keep four plane callbacks followed by a zero word, six holder callbacks, and a separate 64-bit norm. The Release objects keep the wrapper, traversal, and x87 cache instructions. Each delete reads one flag byte before storing its own base table and frees only when bit 0 is set.
Main defines six four-slot contact part tables at `006F46A8` through `006F46F8`. The two builds share five x87 updates while keeping separate track state. The Release instructions match the originals outside the checked address fields.
Main also defines the two six-slot contact group tables at `006F4660` and `006F4678`. Both builds share the geometry gatherer and three group updates with separate track state. The paired Release build removed three Main link errors and left Server's list unchanged.
Main now defines the six-slot Variant B collision table at `006F60CC`. Both builds use the same solver instructions with their own addresses. The Release objects match each original 2,336-byte solver body except for 23 separately checked address fields. The Variant A tables remain unbound.
Server now links the drafting update at `005AF890` into its Release object set. Both builds use the original coefficient table and write two samples into their existing zero-filled storage. The 90-byte coefficient routines match the original instructions apart from nine checked address fields. The drafting and interpolation bodies use source helpers; these checks do not cover in-game drafting.
Server now defines race teardown at `005869C0`. Bump-map startup, insertion, and teardown use the same two tree records and allocator. The Release objects keep the unaligned 32-bit resource reads, a fresh allocator guard read after exit registration, and the 4-byte stack pop in the recursive node free. The Server free calls go through the named RTS import thunk. These checks did not run race teardown.
Main CRT row 3276 now initializes the recording history at `00E8D190`. It writes 1,024 timestamp markers, clears both cursor words, then writes the markers again. A later reset clears the cursors and writes the markers once. The Release object check confirms the order and that both paths use the same bank.
CRT row 3293 starts two more ring descriptors in both builds. It uses the same delete table as row 3218, registers one exit callback, and resets the rings in reverse order at exit. The Release objects keep the order of the 32-bit writes and leave each overflow pointer alone.
Both builds now supply the startup and exit callbacks for replay standings and the garage audio stream. The Release object check covers the standings writes and guard bit, and the stream constructor arguments and destructor binding. It does not cover standings display or audio playback.
CRT row 3400 now initializes four serial records in each build. The Release objects keep the write order and share the same records as serial startup. See [networking](networking.md).
CRT rows 1413–1415 start two Opponent Manager car records and one roster tree in both builds. The Release checks cover their shared exit guard, the order of the tree cleanup, and the Server calls through the named RTS free thunk.
CRT row 1024 clears 14 words in each of two chat-pad layout records and leaves the intervening bytes alone. Row 3008 calls the existing grid initializer once for each of six records. The Release checks cover startup only, not chat layout on screen or recording playback.
The Server source covers the session lane update, track-rule dispatcher, and transfer completion wrappers. An isolated link trace selects the two wrapper objects, but does not show that the game calls them. See `.local/startup-integration-check/local-background-preparation-comparison.json` and `.local/startup-integration-check/server-completion-wrappers-extraction.json`.
The Server foreground callback now calls the local file readers, and both selectors call that callback. The Release object check covers early failures and the two close paths. The rebuild does not connect the selectors to transfer handling or run the final driver refresh.
Main now has 28 text definitions, 26 writable and two read-only. It also has 17 local file data views and the `LPRO` parser table. The Release checks cover the bytes and storage for each definition.
Three Main controller views use the same zero-filled storage. Main also has one writable model row threshold and five bindings into the existing coefficient table. These changes resolve nine Main link names.
The Server object target includes the embedded-car builder at `005A1B50`. Both callers use the same `void` declaration. The forced archive link finds the builder and its direct providers, but unresolved names prevent a link. This change does not add a caller or connect the receive and publication paths.

The default build does not produce a playable game. The recovered library contains partial code for separate checks, not a game executable.
The compiled Config EXE does not establish complete initialization, shutdown, or compatibility with other components.

## Current source work

Graphics supplies bounded renderer records and the auxiliary-vector entry at `1001E4A0` in C++.
The two OpenGL light registration entries use C++. The Win32 Release object keeps both original jumps to the registration functions.
Physics supplies the material initializer at `00579CD0` and force solver at `00579F10`, with its native helper operations and extended return.
Core supplies the model-tree and pool functions in C++.
Main and server have the same instruction layout at their CRT entries and `WinMain` boundaries. Their 287 named exports have the same names and numbers. The local address maps record where the bodies start; they do not show that the two EXEs link or run.
The two executable targets list all 287 exports in their module definition files. These files map public names and numbers to compiled functions and data. The lists do not prove that either EXE links.
Tests check Main axis rounding in 1,200 cases and drain a real Win32 queue. The recovered input code dispatches each window message and skips key translation only for listed keys.
Tests cover the order of pointer, key, and gameplay events through rebuilt RTS rings, including a full output ring.
Main draw queries share the recording flag used by playback. Both builds check every flag byte and selector, including the full result for invalid selectors.
Main and Server share five race message handlers. The handlers use their existing phase state and keep the original reads and writes.
Static instruction listings for these handlers are in `.local/main-race-value-callbacks-native.txt` and `.local/server-race-value-callbacks-native.txt`.
Server also has ten state-read callbacks and three lap-table initializers. Win32 object checks found all 13 functions and all 12 shared storage references.
Server startup slot 3082 constructs the engine that the weather callback reads. It registers cleanup only after construction finishes. The entry and cleanup addresses are `005A2EF0` and `005A2F20`.
Main and Server set up the `UI.replaceMissingText` option and the text catalog in startup slots 3482 and 3483. They share the text conversion code.
Main and Server have rule tables for slots 239 through 242, 252, 253, 259, and 260. Main also has tables for slots 243 and 244. Server also has tables for slots 251 and 257.
Slots 252 and 253 keep their calls to each other. Three pairs of calls into these rules from other parts of the game still need source.
The cut-course rule in slot 239 uses the live lap and flag tables. Main slot 260 starts at `0041C090` and installs 15 methods from `006ED640`. It links 48 timers to `006ECCF0` without writing their deadlines.
The Main rule list at `00721B40` keeps all 21 stock rule pointers in order and ends with a null pointer. The pit lane comparison keeps x87 instructions to preserve floating-point status and exception behavior.
The Server results initializer at `00414E30` installs both results tables. The release path starts at `00538780` and uses the live model's release method at `00539680`. The initializer does not register an exit callback.
Server source also resets and initializes the race interfaces at `00538710` and `005387D0`. Some callers and the packet that signals race completion still need source.
Main race ranking at `00594340` and Server race ranking at `00593E50` use separate object files. Each uses its own cutoff, missing-time, and zero cells.
[Static object checks](../README.md#static-analysis) trace those cells and all three random draws in the Server contact reaction. These checks do not prove that either EXE links.
Startup slots 290 through 300 set up ten saved chat messages. The code uses each image's string profile table and registers the original cleanup call.
The Main game view uses source-built timer buckets. The five entry points are `00659B50`, `00659B60`, `00659D70`, `00659440`, and `0065A150`. A bucket groups timers under a shared key.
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
