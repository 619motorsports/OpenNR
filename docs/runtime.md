# Runtime bindings

The build supplies the shared RTS DLL. Overall runtime compatibility remains incomplete. See [component status](components.md).

## Checked import forwarding

`winsock_bindings.cpp` supplies fourteen selected Main import jumps between `006C3776` and `006C37DB`. This range also contains entries outside that source.

`rts_bindings.cpp` supplies the failed-load callback jump at `005CFF24`. Both actual builds retain all fifteen six-byte native jumps without frames, argument copies, return conversions, or extra helper calls.

The C++ snapshot entries at `005CFF12` and `005CFF5A` still compile to import jumps in Release. The archive bindings keep all eight RTS names and targets. Evidence is `.local/snapshot-archive-native.txt`.

Main's RTS start, stop, and version forwards at `006C3938`, `006C3932`, and `005CFD92` each compile to one jump to the DLL import. The window and version queries also use the DLL. Both Release entry links get past duplicate RTS definitions. Evidence is `.local/runtime/main-server-rts-import-ranges.txt`.

Original socket imports use WSOCK32 ordinals. Reader-supplied function names are annotations, not import-name bytes. Evidence is `.local/runtime/winsock-readable-v1/result.json` and `raw-import-identities.json` in that directory.

RTS export 207 (`fileShortName`, stock `10006A70`) now uses C++. The Release DLL jumps through method slot `0x30` with the file in `ECX` and the original stack.
The linked Debug DLL keeps the same dispatch. Both DLLs match all 333 stock exports by name and ordinal.
Main and Server import `fileShortName` from `rts.dll` at stock addresses `006E95BC` and `006E85BC`. The build uses the named import library instead of a local assembly alias.

RTS exports 194, 198, and 197 use C++ to read a float at `10006720`, a byte at `100067A0`, and a 16-bit word at `100067C0`. They request 4, 1, and 2 bytes through `10006680` and return success only when it reports a full read.

## Checked RTS profile getters

The nine base-profile getters are described on the [core page](core.md). They retain 36 native code bytes in each actual build.

`rts_native_module_initializers.cpp` supplies `ProfileCString<64>` getters `10010100..10010105`, `10010110..10010115`, and `10010120..10010125`.

They return the stored pointer at receiver offset `22`, receiver plus `26`, and receiver plus `66`. Offsets are hexadecimal. Both caller words are unused; each entry cleans eight stack bytes.

Both actual builds match all eighteen native bytes. These are genuine thiscall entries without new storage or helper calls. The ordinary module retains its code, data, typed fixups, and strong definitions. Evidence is `.local/physics/rts-string64-getters-v1/result.json`.

This getter comparison covers only those three methods. The linked RTS interface is described below.

## Checked CString192 construction

The same source supplies constructor `1000FD60..1000FDC0`, covering 97 native bytes. It uses a real ECX receiver, seven caller words, and full-width self return.

Both profiles pass 72 finite root cases. The proof retains the native home-read order, late destination capture, destination-before-table stores, and both 192-byte copy packets. Compiler-only barriers keep the required read order without a hardware fence or copied argument frame.

The base constructor, copy function, and table bind genuine existing providers in both library indexes. Their algorithms receive no new qualification from the root's finite boundary comparison. The three getters and ordinary module retain their checked payloads and fixups.

Evidence is `.local/physics/rts-string192-constructor-v1/epoch02-result.json`. The proof does not cover private frames or faults inside callbacks.

## RTS tree operations

`rts_profile_insertion.cpp` shares balancing across profile value insertion at `10012010`, section insertion at `10012260`, and archive cache insertion at `10003F70`.
Both builds pass 36 insertion cases and three allocation failure cases with test nodes. The existing removal check passes against the Debug library.
The removal body is RTS `10012AF0`. Main `005CFE04` is the import jump, not a second implementation.
Evidence is `.local/runtime/rts-tree-insertion-verified.json`. These checks do not cover cache activation at runtime.

## Source-built RTS DLL

Both builds retain 333 export names and ordinals, including 19 data exports. The shared data keeps its original offsets and 325 pointer relocation sites.
The integer table at `10025214` keeps 13 callbacks. The persistent base table at `100251DC` keeps three. The CString64 table at `100253E8` keeps 13 in order.
The profile value table at `100251E8` and file key table at `10025420` use C++. Release checks all 12 entries in native order and finds no startup code for either table. Evidence is `.local/rts-profile-tables-native.txt`.
The unsigned table at `10025320` and Boolean table at `10025354` use read-only C++ data. The Release objects keep all 26 stock entries, use the same tables in their constructors, and need no startup code for the tables.
The four concrete file tables at `10025250`, `10025284`, `100252B8`, and `100252EC` use read-only C++ data. The staged Release link matched all 52 callback slots and all 333 exports. The table object has no startup code. See `.local/startup-integration-check/rts-file-tables-verified.json`.
The scalar deleting methods at `10004190`, `1000CD10`, and `1000CD40` use C++. The Release objects read the flag after destruction and free the receiver only when its low flag bit is set.
The section key table at `1002541C` uses one C++ member pointer. Both Win32 compiler modes bind it to the deleting method at `10011EC0`.
The constructor, destructor, and profile lookup use the same read-only table.
The single-file stream table at `10025430` keeps 18 callbacks. The constructor starts at `10013470`. The destructor at `100134D0` calls the close routine at `10013A50` as its last operation.
The exit registration routines at `1001673B` and `100167B9` use C++. The checks cover vector growth, failed allocation, and callback order.
The profile destructor at `10012810` restores the base table before unregistering the record. Both builds check it through the RenderServer SunFX profile at exit.
The PIFF reader at `1000D630` uses C++. Both builds check nested chunks, tag matching, padding, and truncated reads with generated files. Evidence is `.local/runtime/rts-piff-native.txt`.
The standalone file and PIFF bindings use nine typed C++ cells. Release checks each import name against its original RTS target. Evidence is `.local/transport-file-cells-native.txt`.
The token wrapper at `100145E0` and its private tokenizer at `10017B04` use C++. A Release check calls the rebuilt DLL and verifies empty input, high-byte separators, and the address of the next token.

An isolated program loaded and unloaded each rebuilt DLL. It read the shared profile pointer, called the version functions, and made and destroyed a stream with no open file.
Config binds 42 named imports to the rebuilt DLL. The checks do not cover Config dialogs or full file and profile behavior. The builds use current Microsoft compiler libraries.
Evidence is `.local/runtime/rts-component-verified.json`.

The track archive readers at Main `005D3720` and Server `005D3230` use the rebuilt RTS DLL. Win32 checks cover missing and empty files, null records, an unknown class, and a generated object. They also check that tree cleanup reads the right child after releasing the left. Evidence is `.local/track-persistent-archive-native.txt`.

The rebuilt RenderServer uses 11 named RTS imports. It keeps its own startup and decimal tables and does not link RTS startup into its DLL. Evidence is `.local/rendserv-component-verified.json`.

## Source-built PSAPI DLL

`psapi.cpp` supplies all 19 exports and the load and unload behavior at stock `690A10BC`. It calls the Windows native routines for process information.
Both builds match the export names, ordinals, version resource, and seven delayed imports from `IMAGEHLP.dll`. The current compiler supplies its own loader wrapper.
Both builds pass 19 cases with a small test process. The cases cover process and module lists, names, memory counters, and selected invalid output pointers.
The hardware profiling path remains untested. Evidence is `.local/psapi-build/verified-psapi.json`.

## Source-built Ogg DLL

`ogg_bitpack.cpp`, `ogg_framing.cpp`, and `ogg_module.cpp` supply the 43 exports, stream helpers, CRC data, and startup. The source uses readable C++; it does not embed native instruction bytes.

| Static comparison | Debug cases | Release cases |
| --- | ---: | ---: |
| Sixteen bit-packing exports, `10001000..1000151F` | 8,463 | 8,463 |
| CRC helpers at `10001740`, `10001780`, and `10001C00` | 1,158 | 1,162 |
| CRT and DLL startup at `100024A1`, `1000254C`, and `100025F0` | 255 | 255 |
| Twenty-seven framing exports and three stream helpers | 3,923 | 3,928 |

These checks interpret the original and actual linked instructions without loading either DLL. They retain ordered public accesses and finite provider effects. The CRC oracle uses independent polynomial division. A control-flow proof excludes the native startup rollback because the real `DllMain` always returns one.

Release framing combines an identity-bound completed run with new edge witnesses. The source retains the native zero CRC guard and the packet counter that counts only zero lacing bytes. Full runtime compatibility remains unqualified.

The accepted receipt is `.local/ogg-component-v1/accepted-current.json`. It binds source, actual DLLs, providers, and finite proofs. Decompiler output stays compressed in `qualified-current-v1.zip` in that directory.

## Source-built Vorbisfile DLL

The `vorbisfile` target supplies all 25 exports in readable C++. It keeps the original provider bindings and x87 conversion ABI. It does not embed instruction bytes or supply fake codec functions.

| Static comparison | Debug cases | Release cases |
| --- | ---: | ---: |
| Thirteen metadata exports | 420 | 420 |
| Signed 64-bit multiply and divide helpers | 1,196 | 1,196 |
| CRT and DLL startup | 255 | 255 |
| Decoded-PCM output only, `ov_read` | 587 | 587 |
| Opens, failed probes, cleanup, and stdio callbacks | 254 | 254 |
| Synthetic silent-packet decoding through EOF and cleanup | 8 | 8 |
| Completed finite seeking cases; coverage remains partial | 206 | 206 |

The metadata, integer-helper, and startup receipts account for all instructions within their finite boundaries. They do not prove full DLL behavior.

Opening checks cover synthetic one- and two-link streams through the codec functions. Chained cleanup leaves three Ogg buffers allocated, as in stock.
The packet checks use rebuilt Ogg, Vorbis, and Vorbisfile together. The evidence keeps raw bytes and calls, and maps only typed addresses to roles.
These cases cover silence only. Eight seek cases reach the static reader's callback limit before a return. No original game DLL ran.
Evidence stays in `.local/vorbisfile-component-v1`, including `metadata/accepted-current.json`, `integer-parent-01.json`, `stream-chained-accepted-current.json`, `stream-linked-codec-accepted-current.json`, the two `startup-02.json` receipts, and the two seeking `tail-01.json` receipts.

## Source-built Vorbis DLL

`vorbis` uses the published [libVorbis 1.0rc2 source](https://downloads.xiph.org/releases/vorbis/libvorbis-1.0rc2.tar.gz), readable C++ changes, and recovered DLL startup. The source date marker matches stock; that alone does not prove source equivalence.

Both builds retain 25 function exports, four data exports, and the full pointer-equality relation across 61 backend callback slots. The time backend returns one shared writable empty object. The two residue classification entries remain distinct.

Both builds match 255 finite startup cases. The checks cover callbacks, allocation, cleanup, caller argument homes, and ordered public accesses without loading either DLL. Positive control-flow proofs account for the unreachable rollback paths.

Compiler stack and copy helpers come from the current toolchain. Compiler casts bind the native `_ftol` register contract through COFF symbols. Release retains all 27 original provider bindings; Debug also imports `_CIexp`. General codec behavior and runtime compatibility remain unqualified.

Evidence is `.local/vorbis-component-v1/actual-image-interfaces-04.json` and `startup-accepted-current.json` in that directory. Native addresses and callback tables are recorded under its `native` and `boundary` folders.


## Main heap selection

Main selects its heap at `006D0DDD`. The selector and number parser at `006C7042` use C++. Debug and Release checks cover legacy overrides, character classes, and overflow. Evidence is `.local/main-crt-heap-policy-verified.json`.

The C++ string searches at `006C5910` and `006C6190` pass the existing CRT cases and checks at the end of a memory page.
Main string length (`006CBB00`), copy (`006D3A20`), and append (`006D3A30`) share C++ word scans. A Win32 check covers all byte alignments, high bytes, a protected page, and exact writes through the terminator. Evidence is `.local/main-crt-strings-native.txt`.

Main `006C843B` raises the legacy three-word C++ exception record. A Win32 check reads the flag and all three words before unwind. It does not check catches or cleanup. Evidence is `.local/main-build/native-exception-cpp.txt`.
The exception table at `006FFAF8` links its type records and the base copy routine at `006C83AF`. An isolated Win32 check covers the slot calls, borrowed and owned messages, and release order. It does not run the full catch path. Evidence is `.local/main-build/native-protocol-base-table.txt`.

## Startup windows

Main `004E8450` and Server `004E7F60` use C++. Both builds check real window sizing, the RTS handle fallback, and `WM_QUIT`. Rebuilt RTS reads generated STP images, and GDI shows all seven splash pixel formats. The window checks do not change display modes. Evidence is `.local/server-window-native.txt`.

Server `004E79A0` plays a generated movie with rebuilt Bink. The playback check uses GDI on a private desktop. DirectDraw playback remains unqualified.

Main and Server use C++ for both input hooks. Both builds check key and pointer packets, a full ring, focus changes, and procedure restore on a private Win32 desktop. Server view removal still needs its registry callback. Evidence is `.local/main-window-native.txt` and `.local/server-window-native.txt`.

Server `0061C850` writes the startup name and home path. Both builds check byte and character limits, CP932 conversion, and the checksum byte that controls an empty path. Evidence is `.local/server-startup-text-native.txt`.

Server CRT slot 890 constructs its buffered sound source and registers an exit callback. Both builds check the source fields and close an owned file through rebuilt RTS. Evidence is `.local/server-streaming-source-native.txt`.

Server audio keeps its own channel lists, pools, and ring. Both builds check factory mode selection, channel limits, and release order. The root pool check covers seven usable entries, reuse order, and stored gain and offset values. Evidence is `.local/server-audio-native.txt`.

The Main voice scale at `004ECFC0` uses C++ and keeps the extended square root. Both builds match stored float bits in all four rounding modes.

Main and Server share the sound-bank control flow but keep separate data. Both builds check missing files, reverse release on failure, and decoder cleanup with recorded calls.

The Server reads generated version 1 and 3 sound banks through rebuilt RTS. Both builds check all 41 sound definitions, variant names, and the sample selected when the requested file fails.

Server's decoder selector at `004E9820` builds all four curve types in C++. Both builds check rejected kinds, file reads and writes through rebuilt RTS, packed samples, and x87 flags. The exponential curve reads both file versions. The neutral curve does not change the file position. Evidence is `.local/server-audio-decoder-native.txt`.

Server takes and returns both sound-bank resource kinds through one pool. Both builds check all 321 usable records, reuse order, and the untouched tail link. The resource factory still needs the Server mixer and method tables. Evidence is `.local/server-bank-resource-native.txt`.

The six PCM copy and add routines use C++ for scalar work. Small x87 and MMX blocks keep the original rounding and register behavior. Both builds check both image paths with rebuilt RTS, including unaligned samples and the live MMX lanes used by short add loops. Evidence is `.local/shared-bank-pcm-native.txt`.

Server `006C5750` shares its power code with the DirectX renderer. Each keeps its own fast-math setting and thread error value. Both builds match 2,700 stored results and check Server's error values for domain, pole, and overflow cases.

## Server startup

Server keeps its own code page, arguments, and environment. Both builds check the five tables at `0075F358`, DBCS parsing at `006D03CA`, and both environment copy paths at `006D057E`. Hidden drive entries do not reach the environment list. Evidence is `.local/server-startup-native.json` and `.local/server-crt-multibyte-native.txt`.

Both builds check the Server diagnostic writer at `006D0B73`. A child verifies stderr, the report hook, and fatal exit code 255. A private desktop verifies the runtime error message and the shortened path.

The Server filter at `006D00A8` checks ignore, one-shot signals, and all seven floating-point reasons. A separate thread checks TLS setup and last-error preservation at `006CF609`.

The descriptor startup at `006D06B0` checks real Win32 inherited handles, text and binary flags, the 2,048-descriptor limit, and allocation failure.

Main `006C7042` and Server `006C6B52` share the integer parser. Each keeps its own locale and thread errors. Both builds check signed and unsigned limits, scan position, and the Server locale lock.

Server allocation at `006C634A` and `006D25A2` uses its own heap and retry policy. Both builds check size rounding, zeroing, lock release on exceptions, and old-heap page commit, trim, and release.

Main `006D1655` and `006D132C` share the newer heap code with Server `006D1165` and `006D0E3C`. Each keeps its own heap and region table. Both builds check Main's header growth, allocation and coalescing across regions, and Server's page commit, delayed release, and exact zeroing width.

The Server stream table at `006C76E0` uses the inherited descriptors. Both builds check the default capacity, the minimum, allocation fallback, and invalid handles. The filter at `006D3620` forwards other exceptions and handles the native C++ exception record. Three isolated children in each build check termination status, diagnostic text, and handler order.

Server flush `006D2AB6` and close `006D297C` use private stream and descriptor tables. Both builds check binary and CRLF output, append, disk flush, error state, dynamic stream cleanup, and shared standard handles. The exit callback always flushes and closes streams only when exit returns to its caller. Evidence is `.local/server-stream-exit-native.txt`.

Server math startup at `006C4972` installs six callbacks and sets 53-bit x87 precision. Both builds call all six slots and check decimal text, binary32 and binary64 parsing, and the Server locale. The checks also cover the Windows processor flag and pending x87 status. Evidence is `.local/server-float-dispatch-native.txt`.

Main `006C4F81` and Server `006C4A91` share the C++ text formatter. Each keeps its own locale and float callbacks. Both builds check field widths, counted strings, and separate lead-byte rules. Server also checks real Windows code page 932. Evidence is `.local/narrow-format-native.txt`.

Server exit registration at `006C4A50` grows the callback table through its private heap. Both builds check all three heap modes, reverse callback order, null entries, and the old table after a failed resize. Evidence is `.local/server-exit-registration-native.txt`.

The C++ initializer tables start at Main `0071B000` and Server `0071A000`. Each keeps all 3,564 slots, including the first null. Both builds check the 2,412 scalar callbacks and a separate ratio in 12 x87 settings. They also match all 20 four-cell callbacks, including the order of the color bytes.
Some table entries still name stock callbacks without a source definition. The source bindings alone do not show that either EXE can start. See `.local/entry-initializers-native.json` and `.local/entry-initializer-scalars-native.json`.

Main and Server CRT slots 891 and 893 now bind the session voice holder and state callbacks. Slot 891 clears the holder at startup. Its exit callback sets a guard, then releases the voice if present. It destroys the voice only when its reference count reaches zero. Slot 893 sets the initial voice state and clears the active byte at exit. The Release object check found no other table changes. Slot 892, which sets the voice method table, remains unbound. See `.local/startup-integration-check/release-paired-voice-startup-coff.json`.

Slots 597 through 647 register 50 graphics options through rebuilt RTS. Both builds check the three profile tables, packed steering-wheel default, raw float bits, and reverse cleanup. Slot 627 sets the 65-degree field of view before its profile reads it.

Slot 648 at `00441440` in both images builds the two-method graphics defaults record. Its reset reads the selected system profile and saves 33 samples in order. Some samples read the old value, and others read the new value. The Release object check records both method pointers, the sample store targets, and the packed DWORD read used by slot 610. See `.local/startup-integration-check/release-paired-graphics-surface-transition-coff.json`.

Slots 665–668 and 672 set up braking help, traction help, stability control, steering assist, and the racing line. Slots 669 and 670 set up sequences and menu animations. The Release object audit records the original storage and exit bindings for the six Boolean slots. See `.local/startup-integration-check/release-paired-controls-collision-coff.json`.

Slots 673–687 register fifteen sound and radio settings. Both builds check the live values and cleanup through rebuilt RTS. Main also checks the channel order and volume limits through its sound getters.

Slots 688–694 register seven relative gains, which scale the volume of sound types. Each image reads and writes the same gain bank that its mixer uses. Slot 695 installs the default for the voice limit. Its reset uses the selected system profile, and its exit callback calls the RTS base destructor.

The Release object audit covers the live gain reads, registration order, and cleanup for all eight slots in both images. See `.local/startup-integration-check/paired-sound-option-startup-native.json` and `release-paired-sound-options-coff.json` in the same folder. Neither EXE links yet.

Slot 708 at `00444360` in both images initializes two car profiles in the existing storage, then registers reverse cleanup. The same Release object check covers the addresses, initialization stores, and cleanup calls.

Slots 709–711 register the player's first name, last name, and series. They use the existing name and series buffers. Slots 714, 716, 718, and 719 register the driving view and three display flags. Each profile reads the same field as its get and set functions.

The Release object audit covers all seven slots in both images. It checks the record addresses, profile text, method tables, and exit callbacks. See `.local/startup-integration-check/paired-personal-player-startup-native.json` and `release-paired-personal-player-coff.json` in the same folder.

Slot 789's record is the ninth argument to `00451110` at `0044BB4D` in both images. The registrar writes the record pointer at `+0x36` in a `0x3E`-byte slot and writes the slot pointer back at `+4` in the record. Its table has one callback; the next bytes hold a floating-point constant. Slot 856 owns the `LEADER` receiver and slot 861 owns the five-slot pool. The spotter task in slot 220 and the registration and dispatch path still need source. Slot 876 has no observed registrar call in the bounded search. See `.local/paired-crt-789-registration-lifecycle-native.json`.

Slots 906 through 931 fill the 26 track coefficient records. The Main directory at `00734368` and the Server directory at `00733368` point to their own records in the original selection order. Both builds check all record bytes under 12 x87 settings and all 52 pointers.

Slots 583, 948, and 966 register automatic shifting, the player records filter, and the last black box. The Server control loader and slot 583 use the same shift byte.

Server slot 596 registers `Graphics/lastRendererDLL` in group 10. The Release archive uses the same 256-byte name as the renderer getter and the player graphics setup. Startup copies the live name into the default buffer and then into the parsed buffer. Exit destroys the same profile record. The Main entry did not change. See `.local/startup-integration-check/release-server-renderer-name-coff.json`.

Slots 1039 and 1055 construct the buffered audio streams for the credits and the end of an event. Both use the existing stream storage and register the RTS destructor. The playback callers are not connected. See `.local/startup-integration-check/release-paired-control-records-streams-pit-transforms-coff.json`.
Slot 1173 starts the garage stream for `uigarage.pmf` at Main `0047CAE0` and Server `0047CAB0`. It calls the same RTS constructor with `0xE5B0` and both flags set. Its exit callback destroys the same stream. The playback caller is not connected. See `.local/paired-crt1173-garage-audio-stream-native.json` and `.local/startup-integration-check/release-paired-standings-garage-startup-coff.json`.

Slots 1090, 1093–1100, 1102–1104, and 1106–1107 register the rating, table sort, and chat options. The Release object check covers the shared rating flag and limit bank, the string copy order, and the base destructor calls. See `.local/startup-integration-check/release-paired-rating-rank-epoch-workers-coff.json`.

Slot 1108 uses a separate object and remains unbound. The next table starts at `+0xA8`. This limits the slot 1108 table to at most 42 entries. See `.local/paired-crt1108-table-upper-bound-native.json`.

Slot 1251 registers `Lesson/last_selected` at Main `004872C0` and Server `00487290`. It uses a zero-filled 32-byte string in group 20, the per-player `player.ini`. The Release objects copy the live string into the default buffer, then copy the default into the parsed buffer. They install the original 13-method table and register cleanup for the same record. Cleanup unregisters the record; it does not save a file. The Lesson menu read and write paths still need source. See `.local/startup-integration-check/release-paired-lesson-profile-coff.json`.

Slot 1267 registers `Player/lastPlayer` at Main `00488810` and Server `004887E0`. Each edition has one live 1,029-byte string in group 10, `app.ini`. The built-in value is `The__Player`. The shipped file uses `Player__The`. Startup copies the live value to the default buffer, then copies the default to the parsed buffer.

Exit destroys the same profile record. The Release object check covers the shared buffer, the 13-method table, and cleanup. It does not connect the player load and save wrappers. See `.local/startup-integration-check/release-paired-player-and-holder-startup-coff.json`.

Both stock foreground wrappers call the player loader at `00444BB0`. Each loader has 65 direct calls and no indirect calls in its own body. The final calls apply track targets, controls, graphics, assists, and audio, even when the requested profile fails to load. See `.local/paired-selected-player-load-core-native.json`.

Main `00445590` returns a car filename from the per-series bank. A negative index selects the active series. An explicit index at or above the series count returns a separate empty string. The Release archive checks both storage references and all four uses in the series-change function. This does not prove that the linker selects that object or that the player loader fills the bank. See `.local/startup-integration-check/release-main-profile-car-filename-coff.json`.

The stock fallback at `004453A0` calls the writer at `004455E0` in both images. The writer copies a name through its first zero byte. It clears and reloads a car only on the active-series path. The Main fallback still needs the stock car list loader and sort. See `.local/paired-player-car-fallback-and-bank-writes-native.json`.

Slot 1270 registers `Main Menu/lastRaceType` at Main `00488970` and Server `00488940`. Each edition binds its own 32-bit value with a default of `6` and registers cleanup for the same record. See `.local/startup-integration-check/release-paired-last-race-type-coff.json`.

Slots 1360 through 1394 register network and account options. Both builds check all seven string capacities, live defaults, the account reset, and 34 exit callbacks. Slot 1395 still needs the network setup view.

Slots 1503 through 1505 register three Replay editor options for standard strings, stamps, and sounds. The first two default to `1`. The sound option uses its existing zero-filled byte. The Release object check covers the three live values and exit callbacks. The editor table reader still lacks source. See `.local/startup-integration-check/release-paired-replay-editor-profiles-coff.json`.

Slots 1411, 1418, 1419, 1436, 1453, 1523, 1556, 1900, 3134, 3491, and 3492 register menu, session, server, and UI options. The Release object check covers each live value, file number, two mode values, and exit callback. The two UI slots use value mode `2` and default mode `0`. Slots 3134 and 3491 use their existing zero-filled bytes. See `.local/startup-integration-check/release-paired-menu-session-ui-profiles-coff.json`.

The stock functions at Main `004C0E00` and Server `004C0D60` limit the capture count to the range `1` through `8`. The polling handlers read the flag at Main `005A825E` and Server `005A7D6E` after the limits policy call. Neither path gained a source caller. See `.local/paired-crt1556-3134-profile-consumers-native.json`.

Slot 3135 registers `SERVER/poll_pass_percent` at Main `005A8120` and Server `005A7C30`. Each entry converts the live percentage to a fraction before it constructs the profile. It reads the percentage again after construction and registers cleanup for the same record. The later service code limits the percentage to 50 through 99. The startup entry does not limit it.

The Release objects use the same percentage cell and fraction storage in startup and the later service in each edition. The check confirms the compiled references, not their placement in a final EXE. See `.local/startup-integration-check/release-paired-poll-threshold-profile-coff.json`.

Slots 1904 and 1905 clear each receiver's peer pointer before installing its one-method table. The entries are Main `004DDCE0` and `004DDD10`, and Server `004DDB00` and `004DDB30`. The callbacks return in x87 ST0. The time callback rounds the sum to 64 bits, then reads the second time value again. The count callback divides only when the signed count is positive. Both keep the original x87 comparisons and clamp branches.

The Release object check confirms the startup table entries, the two stores per receiver, and the callback instructions. It does not connect the code that supplies the peer pointers or calls the methods. See `.local/startup-integration-check/release-paired-progress-callbacks-final-coff.json`.

Main slots 946 and 947 start the player target bank and track map at `00458840` and `004588B0`. The first sets the bank mode to `-2` and clears 128 unaligned row pointers. The second gives all 128 map entries the value `-1`. Each exit callback sets only its own bit in the guard byte. The Server definitions did not change.

Slot 2388 writes four 32-bit values of `-1` per record, for 44 records spaced `0x3EC` bytes apart. The entries are Main `00544B50` and Server `00544660`.

Slot 3189 links the empty scene sound tree sentinel to itself before it registers cleanup. The entries are Main `005AE040` and Server `005ADB50`. Cleanup clears the root and count without freeing nodes. The Release object check covers the writes, storage links, and startup table entries for these slots. It does not check final EXE placement or runtime behavior. See `.local/startup-integration-check/release-paired-target-record-scene-startup-final-coff.json`.

Slots 2862 and 2863 set the method table for 11 and 96 track-model records, respectively. The records start at Main `00D7CB68` and `00D7CCA8`, and Server `00D7BBD8` and `00D7BD18`. Each startup entry writes only the table pointer, once per `0x1C` bytes, and registers no cleanup.

The Release archive contains five methods per table. Four match their stock instruction bytes. The remaining method looks up paint and crew texture, then queries actions `-1`, `0`, and `1` in that order. The check confirms the calls and fresh reads in the compiled object. It does not connect the stock code that fills the other record fields. See `.local/startup-integration-check/release-paired-crew-texture-final-coff.json`.

Slots 3470 through 3472 register three exit callbacks. Each callback sets only its own bit in one shared byte. Slots 3542 and 3549 initialize separate Win32 critical sections and register deletion for the same sections. See `.local/startup-integration-check/release-paired-guard-and-lock-startup-coff.json`.

Slots 3479 and 3480 initialize the background and server threads in each edition's existing task scheduler. Slot 3490 writes the registry timing fields and leaves offset `+4` alone. The direct functions return the receiver address. The startup table does not use that result.

Slots 3548 and 3552 clear separate session object pointers before they register cleanup. At exit, each callback reads its pointer once. If it is not null, the callback decrements the object's reference count. If the new count is zero or negative, the callback calls the object's first method with `1`. It does not change the saved pointer. See `.local/startup-integration-check/release-paired-task-timing-and-holder-startup-coff.json`.

Slot 1902 starts a one-row, 512-column grid at Main `004DDC80` and Server `004DDAA0`. Each entry passes the existing receiver and three addresses in the same zero-filled storage to the grid constructor. The neighboring lifetime in slot 1901 remains unbound.

Slot 3547 starts at Main `006664E0` and Server `00665FF0`. Each entry reads the live pattern pointer once, counts bytes up to the first zero, and stores a 32-bit count. Neither slot registers cleanup. The Release object check covers the grid call and pattern scan, not their later users. See `.local/startup-integration-check/release-paired-grid-and-pattern-startup-coff.json`.

Slot 3553 starts at Main `00689470` and Server `00688F80`. The previous slot leaves an exit callback address in ECX. Its top byte is zero in both fixed stock images, and the table loop preserves it between calls. Slot 3553 writes that byte, clears three 32-bit fields, and registers cleanup.

Cleanup reads the data pointer before it sets the guard bit. It frees a nonnull allocation only when the count byte before the data is already zero. Otherwise it decrements that count. It then clears the pointer, length, and capacity. The Release object check covers this startup path and cleanup, not the later string users. See `.local/startup-integration-check/release-paired-byte-string-startup-coff.json`.

Slots 3557 and 3558 construct the WONAPI zero and one values. The Main entries are `0069DD70` and `0069DDC0`; the Server entries are `0069D880` and `0069D8D0`. Each edition uses its own storage and cleanup guard. The Release objects keep the inline limbs, three method slots, and the heap path for larger values. Server passes the size word itself to RTS as writable output and reads that word back even when allocation fails. This does not cover the rest of WONAPI integer arithmetic. See `.local/startup-integration-check/release-server-chat-wide-service-big-integer-coff.json`.

Slots 2571 and 2572 set the four lower and four upper wheel height limits. The entries are Main `00562910` and `00562960`, and Server `00562420` and `00562470`. Each reads the same scale twice, subtracts the two products, then subtracts or adds the margin. The x87 code stores the result three times without removing it from the stack, then stores it once more and removes it.

The Release objects use the same limit storage as the render transform. Server preparation and direction code share the startup scale. The object check covers the startup table, instructions, and data references, not final placement or runtime behavior. See `.local/startup-integration-check/release-paired-render-height-limits-coff.json`.

Startup slots 1220, 2890, 2891, and 2900 register help, client mode, device selection, and track filtering in both editions. Each exit callback reads its guard byte once. If its bit is clear, the callback sets that bit before it destroys the same record. Startup does not change the guard bytes.

Slots 2886, 2889, 2898, and 2899 construct the modem, serial, entry name, and entry address banks in both editions. Each bank contains 8 or 50 records with room for a 64-byte string. The Release objects clear the registration fields and install the 13-method table. Startup leaves the string data and exit guards alone. Exit sets only its own guard bit and destroys the records in reverse order. This work does not cover later registration of the bank entries. See `.local/startup-integration-check/release-paired-client-string-banks-coff.json`.

Slots 2892 through 2895 register `CLIENT/tcpipAddress`, `ipxSubnet`, `ipxNode`, and `phoneNumber` in both editions. The first three use 81-byte buffers. The phone number uses 64 bytes. Each entry copies the live value into the default buffer, then copies the default into the parsed buffer. The exit callback sets only its own guard bit before it destroys the record.

Slot 2880 constructs six device name records at Main `005896C0` and Server `005891D0`. The objects clear the registration fields and install the existing 64-byte string table. Exit destroys the six records in reverse order. The other device and entry banks keep their existing startup functions. See `.local/startup-integration-check/release-paired-client-history-device-names-coff.json`.

The stock menus fill four connection fields from the history strings and copy edits back with length limits. An address override bypasses copyback for the TCP/IP field. The source does not yet connect the menu fields to these strings or recover the client-session constructor. See `.local/paired-crt-client-string-consumers-native.json` and `.local/paired-client-session-receiver-constructor-native.json`.

Server slot 2931 registers `Sound/interpolationValue` in group 0. It reads the same 32-bit setting that the sound resource loader reads. The Release object uses a separate writable empty description and registers cleanup for the same record. The Main entry did not change. See `.local/startup-integration-check/release-server-sound-variant-coff.json`.

Slots 1506 and 1507 register the Replay editor extensions. Both editions use writable 16-byte buffers for `bmp` and `wav`. Each initializer copies the live value into the default buffer, then copies the default into the parsed buffer.

Server slot 889 registers `SPCC.EnableStreaming` with the existing sound byte. Server slot 3395 registers `Communications.assumedModemConnectSpeed` with the existing modem rate. Their Main entries did not change. The Release archive check covers all 14 changed rows. See `.local/startup-integration-check/release-paired-guarded-runtime-replay-profiles-coff.json`.

The Replay table lookup starts at Main `004BCE70` and Server `004BCDD0`. The three observed calls in each reader pass the reader pointer plus four bytes as the search object. The key comparison entries are `004BBB70` and `004BBAD0`. See `.local/paired-replay-standard-table-lookup-dispatch-native.json`.

Insertion at Main `004BCEE0` and Server `004BCE40` installs the same comparison method in the keys it copies into new nodes. This does not identify the method for nodes from other producers. Allocator ownership, tree setup and cleanup, and other reader calls remain open. The reader and insertion remain unbound. See `.local/paired-replay-standard-table-insert-node-native.json`.

Three other paired reader operations remain unbound. They select a recording directory, return the tree sentinel through an output pointer, and remove every row from a column. Row removal repeatedly removes index zero until no rows remain. The menu command that clears cell contents does not perform this operation. See `.local/paired-replay-standard-reader-leaves-native.json`.

Server dialog startup at `00603900` and shutdown at `006039E0` remain unresolved. The built source has space for all seven state slots. It lacks the six Server dialog factories and the shared cache, session, control, and display paths. The Main dialog code does not provide those Server functions. See `.local/server-build/window-dialog-startup-closure.txt`.

Slots 1982 through 1984 register the reserved connection count and the two settings that hide admins and bosses. Both builds check the live values and reverse cleanup. Main reads the same two flag bytes when it sends a model snapshot.

Slots 2059, 2354, 2355, 2714, 3292, 3478, 3481, and 3493 register the replay memory limit, telemetry periods, replay track detail, join and leave notices, two task settings, and missing bitmap handling. The Release objects bind each setting to its existing live value and register cleanup for the same record. See `.local/startup-integration-check/release-paired-runtime-profiles-pit-epoch-leaves-coff.json`.

Slot 2451 registers the live stereo setting. Slots 2452 through 2491 register the 40 tire sound profiles. Both builds check the shared stereo byte, the 32 contiguous defaults, the eight zero-backed values, and cleanup through rebuilt RTS.
Slots 2492 and 2493 build the tire and engine sound banks. Both builds check all 192 sample records per image and their reverse cleanup through rebuilt RTS.

Slot 2528 clears three message queues. Both builds check the startup writes and the reverse release of four holders through each program's exit list.

Slots 1925–1926 and 2529–2530 register four sound buffer settings. Both builds check the live values and reverse cleanup through rebuilt RTS. Main also checks the forced buffer size and nine read-ahead inputs, including signed zero, infinities, NaNs, and a subnormal. No audio device is used.

Slots 2531–2535 register five Communications flags. Both builds check the live modem byte, both initialized defaults, and reverse cleanup through rebuilt RTS.
Slots 2536–2541 register Replay telemetry flags, three masks, and the 32-byte telemetry ID. Both builds check the live fields and reverse cleanup.

Slot 2573 fills the four wheel points. Both builds check every word under 12 x87 settings. Slots 2574–2581 register eight vehicle sound settings at their live addresses. Both builds check the stored values and reverse cleanup through rebuilt RTS.

Slots 2642–2658 register server launch settings, two 64-byte IP address fields, and the open-server limits. Both builds check the live values, raw latency bits, and reverse cleanup. Main uses the same limit fields during the session.

Slots 3374–3389 and 3420–3423 register 20 Communications settings. They use the live Main network settings and separate Server storage. Both builds check the raw defaults, destination pointers, and reverse cleanup through rebuilt RTS.
Slots 3364–3365 and 3405–3411 set channel logging and discovery defaults. Both builds check the exact ten-byte IPX reset, live flag and timing fields, the 128-byte target name, and reverse cleanup.

Slot 3499 initializes the existing race result queue at Main `0061BCE0` and Server `0061B7F0`. Both use a 64 KiB buffer in the existing zero-filled storage. The Release object check matches the queue and buffer addresses, the `messageQueue::init` call, and the startup table entry. Stock does not register an exit callback in this entry. See `.local/startup-integration-check/release-paired-render-routes-surface-result-queue-coff.json`.

Slots 3500 through 3502 construct `/TitanServers/Auth`, `/TitanServers/DBProxy`, and `/NR2003/Patch` in existing storage. The Main entries are `0061BD10`, `0061BE50`, and `0061BF90`; the Server entries are `0061B820`, `0061B960`, and `0061BAA0`. Both keep the incoming register byte, separate exit callbacks, and the original stack word used to retry a failed string growth. The object check confirms that the retry catches a Windows access violation; it does not prove that the retry succeeds. See `.local/startup-integration-check/release-server-chat-wide-service-big-integer-coff.json`.

Slot 3503 counts the chat prefix at Main `0061C0D0` and Server `0061BBE0`. Each edition reads its writable pointer and saves the count in its own 32-bit cache. Both pointers start at separate copies of `N5_RACE_CHAT_`. The Release object check covers the table entries, pointer loads, shared length function, and cache stores. See `.local/startup-integration-check/release-paired-chat-prefix-length-coff.json`.

Slots 3504 through 3507 construct the `sv_status`, `host`, `chat_room`, and `_KeyId` strings in their existing storage. The Release objects preserve the incoming register byte, the order of the string writes, and the separate exit callbacks. The objects do not prove that either game EXE links. See `.local/startup-integration-check/release-paired-view-key-lifetimes-coff.json`.

Slots 3508, 3509, and 3531 initialize view address records in their existing storage. Main starts these records at `0061C600`, `0061C640`, and `0061CBC0`. Server starts them at `0061C110`, `0061C150`, and `0061C6D0`. Each entry constructs its record before it registers cleanup. Both editions use the same library code for construction and cleanup. See `.local/startup-integration-check/release-paired-gauge-view-address-coff.json`.

Slot 2436 registers `Control Options/steer_ratio` at Main `0054FE50` and Server `0054F960`. It binds a live byte with a default of `1` in each edition. The Release objects contain the profile setup and exit callback. They do not connect the steering calculation.

Slot 3529 clears an unaligned child pointer at Main `00F997AD` and Server `00F9881D`. At exit, it decreases the child's reference count and deletes the child if the count is zero or less. The callback leaves the pointer unchanged.

Slot 3530 starts the remote address record at Main `00F78970` and Server `00F779E0`. Exit cleanup releases the child before the text. If an exception interrupts either release, the cleanup handler releases the text. The Release object contains this handler, but no game runtime check ran. See `.local/startup-integration-check/release-paired-view-lifetimes-steering-pit-tail-coff.json`.

Slot 3534 remains unbound. The stock constructor and cleanup touch at least `0x261` bytes at Main `00F997D0` and Server `00F98840`. That range does not establish the full record size. The native records identify five child constructors and distinguish normal cleanup from cleanup after an exception. See `.local/paired-crt3534-default-view-lifetime-native.json` and `.local/paired-crt3534-default-view-children-native.json`.

Each program builds and publishes eight collision query pools in its own zero storage. Both builds check every link and the private exit list. The Main checks also take records from each rebuilt pool and return them.
Four audio decoder pools also keep a pointer to the last record. Both builds check the complete chains, including the two pools with unaligned links.
Each program also keeps 23 shared reference slots. Both builds check null startup, atomic release, and deletion in reverse exit order.
The 53 shared startup scopes keep their original flags and exit callback order. Both builds check all 116 registrations per pass, including repeats when the flags are already set.
Both builds also check the session record pools, the extra Server audio pools, and the Win32 lock for socket statistics. Main takes and returns both session record types through its model bank.

Each program keeps 138 integer profiles, 24 boolean profiles, 30 float profiles, and six short string profiles in separate banks. Both builds check the method tables and reverse cleanup through rebuilt RTS. The string and float profiles use each program's own locale settings. Repeated exits leave the records alone.

Both builds also check 204 Main and 542 Server profile records in their original startup slots. They verify which bytes change and that the real RTS destructor runs in reverse order. The Server group includes both 144-entry AI banks.

Slots 559–568 register ten Graphics settings in each program. Both builds load a generated INI file through rebuilt RTS and check that it updates the live display and window settings. Each program keeps its own records and exit list.

Both builds load and release 131 player settings through rebuilt RTS: 26 Dedicated Server, ten Testing, 50 Multiplayer, 22 Single Race, and 23 World Championship. The checks cover separate values by section and the 256-character limit for names.

Six capacity defaults in each program use its own session score. Both builds check registration through rebuilt RTS, signed limits, shared `NumAI` values, and reverse cleanup.

Main scores the system at `00454DB0` and selects one of 25 default rows. Both builds check the built-in rows and a generated `sysspecs.ini`. Main loads 25 system records but applies overrides from only the first five. The capacity default uses the same score.

The Server's game entry at `005F5110` runs its own startup. It sets dedicated mode after loading `core.ini` and queues Config through `005F4C30` when the display check fails. Both builds pass 16 isolated branch cases and the launch queue checks. The cases use recorded window, scheduler, and profile calls. Evidence is `.local/server-game-startup-native.txt`.

Server input, interface flags, and audio use ordered startup and cleanup pairs. Both builds check sparse axes, device release, flag-table counts, and audio gates with recorded providers. Evidence is `.local/server-startup-pairs-native.txt`.

The Server interrupt at `005BE510` polls input, runs the audio gate, and sends events to the view queue. Release checks cover button edges, pointer clipping, key filters, poll timing, and event order. Evidence is `.local/server-startup-pairs-native.txt`.

Server builds its track list at `00594DC0` and reads `track.ini` at `00536EA0`. Release checks cover the 128-track limit, profile registration, unit suffixes, paired values, and floating-point state. Only a loaded profile adds a row. Evidence is `.local/server-track-catalog-native.txt` and `.local/server-track-loader/sha256.txt`.

Main and Server share the series catalog logic at `0056BD60` and `0056B870`. They keep separate series records and car class tables. Release checks cover profile cleanup, invalid series, count publication, and the 16-series limit. Evidence is `.local/server-track-catalog-native.txt`.

The Server foreground task at `0057DB80` installs the interrupt, loads both catalogs, and runs the session views. Window startup and teardown use C++ at `0060DFD0` and `0060E2D0`. Release checks cover rollback, both input rings, and a real Win32 window. Some renderer, dialog, and state providers still need source.

The Server task queue at `005F8850` registers 125 request records from `0056EE90`. A Release check compares every record with the stock arguments. It also covers a full queue, bad cookies, requests added during dispatch, and detaching without draining. The game callback at `005BA890` and its background caller still need source. Evidence is `.local/server-build/session-lifecycle-native.txt`.

The Server state table at `0059D4E0` resets 64 rows and registers 30. A Release check matches all labels and checks the weekend, player, save, and newspaper readers. The other readers and two release callbacks still need source. Evidence is `.local/server-build/state-registration-native.txt`.

Main and Server use separate voice pools, audio rings, and channel lists. Both builds check all 1,536 voice links, both 64-slot rings, all 256 channel records, and cleanup through the rebuilt CRT exit tables. Evidence is `.local/server-audio-native.txt`.
The callback voice factories at Main `004EDB40` and Server `004ED650` share the PCM behavior but keep separate tables and pools. Both builds check source and sample ownership, pool exhaustion, and release order. The Server table also uses its own pure virtual call handler.

The three Server backends use separate primary pools and one secondary pool with 63 usable records. All 19 slots in each secondary table have source. Release checks cover recreation, PCM refill, listener updates, mode 3 properties, and live mode changes. The Main and Server rate functions keep separate limits and return the native 80-bit result. Evidence is `.local/server-audio-backend-factories-native.txt`.

The Server sound bank factory at `004EA4A0` shares its pool and keeps separate mode tables. Release checks cover pool reuse, clone order, metric selection, and deletion. All 45 slots match the stock order.
Main and Server use C++ for zero-mode rendering and the three mixers. Release checks cover channel conversion, scratch space, short reads, parent transitions, and the live MMX data used by short adds. Small x87 and callback bridges keep the original register behavior. Evidence is `.local/server-build/sound-bank-factory-ranges.txt` and `.local/server-build/sound-bank-primary-ranges.txt`.
The finish paths keep separate clocks. C++ handles parent and child transitions and weight updates. Release checks cover timing, callback order, gain clamps, and weight normalization.
The rate and blend functions keep the 80-bit return. Release checks cover the rate floor, NaN, and the blend step that rounds to 32 bits. Playback dispatch keeps the original frame cap and channel stride.
Main `004EF3F0` and Server `004EEF00` use C++ for audio ticks. Release checks cover separate clocks and step sizes, voice and root ownership, priority order, and the poll budget. Small x87 blocks preserve rounding and comparisons. Evidence is `.local/server-audio-backend-factories-native.txt`.

Server binds 21 rule receivers and starts 48 timers in its own storage. Both builds check race flags, timer deadlines, and rule order. The rule receiver constructors still need source.

Server range selection at `00536170` uses C++. Both builds check strict bounds, the status byte, and the frame call at `005F5470`. A generated track checks the full path through the Server coordinate solver and surface adjustment. Evidence is `.local/server-startup-flags-native.txt`.

Server season setup at `00581220` uses its own 64 events and eight sessions per event. Both builds check all 2,115 profile registrations and releases through rebuilt RTS, plus integer and string parsing. The CRT table binds the 15 lifetime callbacks in their native order. Evidence is `.local/server-season-startup-native.json`.

Server calibration at `005D0550` uses its own axis state. Both builds check 432 cases, covering x87 rounding, precision and the linear fallback. The Server input queries reuse the scheduler tick and keep a saved device state when a poll fails. Evidence is `.local/server-input-leaves-native.txt`.

Server CRT slots 3424 and 3425 start the input driver and context. Both builds check the writes and reverse cleanup with rebuilt RTS. The table links these slots to their Server callbacks. Evidence is `.local/server-input-lifetime-native.txt`.

Server view removal at `00613250` shares Main's list removal code but uses a separate registry. Both builds use rebuilt RTS memory and check the order of list removal and the resource callback. Evidence is `.local/server-window-native.txt`.

Server word-filter startup keeps a filter only if its exclusion file also loads. Both builds check the file errors, decode range, and cleanup order with recorded RTS calls. Evidence is `.local/server-filters-native.txt`.

The Server uses its own display options, renderer filename, and random seeds. Both builds check the two seed slots, exact filename bounds, and the desktop depth against a real Win32 device context.

The Server loader at `005D2C90` binds and unloads the rebuilt RenderServer DLL. Both builds check missing files and exports, repeat bind calls, and auxiliary release before unload.

Server modem startup at `005C8240` loads TAPI exports on demand. Both builds check callback arguments, reported status, and six setup failures at `005C9160` with recorded serial calls. The checks do not use a modem. Evidence is `.local/server-tapi-call-state-native.txt`.

Main `006C6530` and Server `006C6040` share case comparison code but keep their own locale locks. Both builds check all byte pairs in the C locale, CP1252 casing, and the Server's packed CP932 result.

Main's uppercase path at `006C6C02` and `006C6C71` uses C++. It and Server `006C6712` return the first mapped byte in the low byte for packed input. An isolated x86 check covers the C locale, CP1252, CP932, and Main's writer-lock path.

Main `005F8230` and Server `005F7D40` share the timer loop but keep separate state. Both builds check rate changes, wake order, and the watchdog with recorded thread calls. Server foreground service at `005F7510` checks callback reload, signal retries, and re-entry. Evidence is `.local/server-task-scheduler-native.txt` and `.local/server-task-foreground-native.txt`.

Server `0055CB70` resets the background clock and 48 model records. An isolated x86 check covers signed and zero rates, revision rollover, and untouched fields. Recorder shutdown at `00501640` preserves callback order and restores the replay buffer.

The Server event allocator at `00501690` wraps records and removes old ones to make room. An isolated x86 check covers playback rejection, changed lengths during a wrap, and callbacks that change the oldest record.

The Server playback step at `00502F90` moves in both directions and runs event handlers in order. Isolated x86 checks cover skipped records, wrapping events, and signed deadlines. The interval at `005F76E0` rounds the frequency to binary64 before dividing.

Main `005020E0` saves the rounded replay rate before taking its reciprocal. Its C++ build matches the x87 result and exception flags for 108 rate and control settings, including zero and negative rates.

Main `00568E20` reads the incoming stack words in C++. An isolated x86 check changes those words during the reference calls. Main `00568C60`, `006C4A00`, and `004ED160` also use C++ for reference release. A separate check covers the null result, final destructor result, and snapshot cleanup order.

Server `00568820`, `00568930`, and `00568770` copy transition state and release its two owners. An isolated x86 check covers late changes to the state, kind, duration, and link. It also checks 9,600 state and x87 settings against the native store order.
Session exit at `00568740` clears the shared flag before releasing both snapshots. Remote-row removal at `005A9F30` clears the active byte and unlinks any live model. An isolated x86 check covers four ordered releases, untouched snapshot bytes, and removal from a two-row ring. Evidence is `.local/server-build/background-shutdown-native.txt`.

Server `00501BF0` resets its own replay slots, grid, and results. The x86 check covers all four modes, both callback columns, and all 24,576 grid cells. It also verifies that cleanup removes the live model from the ring.
Playback stop at `00502660` notifies the observer before reading the mode. A Release check covers an observer that activates playback, the live model handoff, and a phase that blocks it. Effect flush at `005AE0E0` keeps the saved next node even if a delete callback changes the list. Both checks use Server storage.

The shared replay grid update at Main `005442C0` and Server `00543DD0` uses C++. A comparison verifies 384 complete cache records and their x87 exception flags, including updates after a new column arrives.

The frame quaternion writer at Main `005F5A60` and Server `005F5570` uses C++. An x86 comparison checks 4,608 cases, including writes into an argument slot, NaN values, and all four rounding modes.

Main `005F74C0` and Server `005F6FD0` extract angles from a frame. An x86 comparison checks 159,720 results, including overlapping outputs, near-vertical frames, and the original return bits.

The auxiliary math at Main `005F5F10`, `005F6070`, `005F6FF0`, and `005F7150` preserves the original rounding and write order. An x86 comparison checks 5,376 cases, including overlapping frames and NaN or denormal inputs.

The replay model pass at `00503210` updates 48 slots, publishes recorded time, and orders the active models by distance. Isolated x86 checks cover the clock clamp, result countdown, and link changes at `005A9F70` and `005AA080`. A separate check covers render reference release at `00562E00`, including a callback that clears a later slot. Drawing still needs source.

Server `00565280`, `005652F0`, and `00565340`–`00565385` use the Server model bank and style tables. An isolated x86 check covers all 40 style pairs, both blend limits, and a frame copy with overlap.

Main `00564BE0` and Server `005646F0` transform the replay frame. An isolated x86 comparison checks 16,128 frames, including overlapping inputs and calls to track conversion.

Main `005637E0` and Server `005632F0` share the render update. A Win32 comparison covers 9,856 results, including call order, model state, and x87 flags. It uses test providers for drawing and remainder. A separate check compares 46,464 Server remainder results and flags with Main. Server preparation `00564900` and adjustment `00564690` pass isolated checks for four wheels, edge start and release, and particle strength.

Server `005514A0` selects and updates the render frame. The selector check covers all eight modes, an invalid mode, and four wheel packets. It uses test providers for row refresh and coefficients.

Server `00501F90` checks whether to skip drawing. The Win32 check covers all 16 flag states, model index wrap, both transition addresses, and camera modes.

Server `00548510` checks feature bits through the selected model's callback. The checks cover all 256 masks, the eight sound kinds, live bank reads, and reference release. Main and Server each keep their own listener banks. The route check matches all 41 Server selections in five modes to stock data.
Main `00563BD0` and Server `005636E0` share the draw frame in C++. A Release check matches 3,960 frames to the previous rebuilt Main code with scripted leaf calls. It compares model and voice state, call order, and x87 flags. A separate check covers 48,768 wheel-point cases, including overlapping output and model words. Evidence is `.local/model-draw-frame-native.txt`.

Main and Server share the bank snapshot, restore, spatial copy, and voice completion helpers in C++. The Release check matches the prior Main code in 496 cases. It covers callback edits, overlapping buffers, raw pitch words, and reference release.
Server `005AC880` records three draw samples and the model byte. Its check uses the rebuilt event writer to verify the four-byte payload, the record length, and the stopped-writer path.
Main `0051658A` and Server `0051609A` share track attenuation in C++. The Release check matches the old Main code in 624 cases. It covers x87 results, argument writes, track wrap, and callback changes to the row range.
Main `005577D0` and Server `005572E0` share curve mixing in C++ and read their own 32-sample banks. The Release check matches the previous Main code in 612 cases. It covers the x87 result, the caller's argument and scratch writes, and curve callback order. Evidence is `.local/model-sound-mix-native.txt`.
Both images use the same C++ bank loader, key builder, and parent rules with separate storage. The loader at `004120F0` restores the working directory after the file check. An isolated check with rebuilt RTS covers the descriptor pair, cached and missing banks, key order, and parent cleanup. It uses test factories for the resources. Evidence is `.local/model-bank-pipeline-native.txt`.
Main `004ED370` and Server `004ECE80` share the waveform factory. An isolated Release check opens five WAV formats and decodes, clones, and seeks a generated Ogg stream through rebuilt RTS and Vorbis. Each image keeps its own pools and voice tables. Evidence is `.local/wave-factory-native.txt`.

Server `0051BF00` stores a protected float, and `0051C0E0` moves a protected value to another slot. The check covers the three move gates, checksum retry, and the first use of the Server pool. It also covers 80 timestamp fills and ten decoded floats. The rebuilt timestamp entry `005CF80C` jumps directly to RTS `rdtsc`.

Main `0054F260` and Server `0054ED70` share the wheel condition calculation in C++. The Main Release check matches the old assembly in 4,608 cases. It covers both caller slots, all 16 key and slot-move choices, checksum retry, and x87 control and status.

Main `0054E9F0` and Server `0054E500` share the wheel wear calculation in C++. The Main check matches the old assembly in 1,440 cases. The Server check covers packed lanes, sample rereads, lock order, and both random outcomes. Both checks use a test damage packet and timestamps.

Main `0054D610` and Server `0054D120` share the wheel row refresh. The Main check matches the old assembly in 144 cases with scripted leaf calls. It covers edge creation, edge updates, dust, and sparks. The Server check uses rebuilt wheel helpers and covers all three lane transfers, checksum retry, and the wear timer at and above `0.2`. It uses a test damage packet and timestamps.

Main `00579CD0` and Server `005797E0` share the track material calculation. Each writes its own two tables. The Win32 check compares 204 table pairs per image. The rebuilt read-only lookup table matches all 720 native bytes.

Server `0050FB50` writes the material record in its original order. The check covers all 24 words, an unaligned input, and the getters. Server `0050F6E0` loads base and series values through rebuilt RTS. The check uses a test float parser and covers overrides, cleanup, and empty or missing files.

Server `00538070` loads track settings and restores the caller's x87 state. Isolated checks with rebuilt RTS cover its weather, pit, grid, checkpoint, lap record, and rule loaders. The rule check at `0041C120` covers all five receivers, partial area text, pit gates across the track seam, and cleanup. The full root has not run. Evidence is `.local/server-track-loader/configuration-receipt.txt`.

Main `00537680` and Server `00537190` read seven weather values from `track.ini`. Each Win32 check matches the previous Server source on 1,296 cases, including failed loads, partial values, and all four x87 rounding modes.

Main `00538560` stops at the first failed track loader and restores the x87 state. The isolated check covers all five failure points. Main `00538440` reads the selected model's lap record. The check covers a live selection change, empty and failed loads, and holder name truncation.

Main `00535DB0` and Server `005358C0` share the pit lane refresh in C++. An isolated check matches the old rebuilt assembly in 228 cases with scripted frame calls. A separate Server RTS check covers both pit lanes, partial settings, wrapped bounds, and all 48 fallback stalls.

Main `0054D430` and Server `0054CF40` build model edges. A Win32 comparison checks 16,224 results, including overlapping outputs and NaN values. The Server edge update sends packed quads through `005B5310`, `005B4970`, and `005B4DA0`. An isolated check covers colors, timestamps, rejected packets, and ring wrap.

Main `0054B0D0` and Server `0054ABE0` write damage data and refresh the model bank. A Win32 comparison checks 20,736 results, including overlapping fields, NaN values, and writes to the live enable byte.

Main `00556E30` and Server `00556940` update tire sound levels in C++. Each Win32 check compares 217,728 cases with the previous source. It covers output words, caller argument slots, and x87 flags across all four rounding modes.

Server `005830C0` emits particles. An isolated check covers five paths, including forced emission, random calls, and spawn arguments. Server `00583310` spawns particles, and `00583440` selects nearby particles. The Win32 check covers four fixed random seeds, a failed allocation, and nearest-particle ties.

Main `005823F0` and Server `00581F00` initialize their own particle pools. The Server check covers all 255 links, an equal lifetime that prevents reuse, and a merge through Server `00581F60`.

Server `00593020` updates ambient voices in live and replay modes. An isolated x86 check covers fade-out, partial voice creation, gain writes, and event bytes in both the live buffer and playback scratch space.

Server `00592C90` reads `CrowdSound` through rebuilt RTS. A generated `track.ini` checks missing positions, saved text on reload, and the count limit. Replay event registration still needs source.

Server `005727C0` loads the track archive and calls the track open routine at `00572B20`. Isolated x86 checks cover both checksum passes, late argument reads, and cleanup on failure. The caller at `005726A0` checks the series and submits the load on the foreground thread. Another check covers its exact error strings and the loaded flag set at `0055A2C0`. The session caller at `0055AC50` still needs source.

Main `005A0B60` and Server `005A0670` share auxiliary replay code but keep separate model state. An isolated x86 check covers 3,240 frames per image, including both directions and the 36-tick limit.

Main `005F58D0` and Server `005F53E0` write track positions through their own solvers. Isolated x86 checks cover 5,808 cases per image, including overlapping inputs and scratch outputs in the caller's slots.

Main `0051700A` and Server `00516B1A` wrap position against separate track lengths. The same C++ source checks the boundary at Main `005195D0` and Server `005190E0`. An x86 comparison checks 42,672 results and exception flags, including the upper endpoint and NaN inputs.

The linked surface selector at Main `0051413A` and Server `00513C4A` uses C++ with separate segment tables. An x86 comparison checks 60,480 results and exception flags. It also checks a result slot that changes the next link.

Main `0051370A` and Server `0051321A` use C++ to project a position onto the track. An x86 comparison checks 42,336 cases, including the arguments sent to the fallback search. The fallback at Main `005144FA` and Server `0051400A` passes 2,400 x86 cases for both travel directions, linked rows, and clamped positions.

Server `005034A0` selects the live session and ranks results from its grid. An isolated x86 check covers best-lap and race ranking, a valid session with no grid, and the two model sources used to refresh row status at `00594AE0`.

Best-lap ranking at Main `00594150` and Server `00593C60`, and race ranking at Main `00594340` and Server `00593E50`, use C++ for the row updates. A comparison checks 2,160 result packets and their x87 exception flags. It covers time cutoffs, ties, NaNs, and all four rounding modes.

Main `005AE660` and Server `005AE170` update their own effect queues in C++. An isolated x86 check covers the wrap at slot 31, changes from a transform callback, and voice references. Server startup slots 3190 and 3191 initialize and publish all 64 free nodes.

Main `005AE210` releases the effects in key order, then frees the current tree from its leaves up. An isolated x86 check covers a callback that replaces the root and an exit registration that clears its guard before returning. The queue and its two indices share the pool's zero-filled storage.

Main voice creation at `004ED0D0` and `004F05F0` uses C++. The x86 check covers allocation failure, reference counts, and sample duration under all 12 x87 settings.

Main `00619CC0` uses the incoming gain word as the voice holder. The x86 check covers the constructor arguments and both the empty and owned holder results.

Server voice creation at `004ECBE0` uses its own pool. The x86 check covers gain limits, NaN bits, a full ring, and list insertion at `004EE630`. It also checks that deletion releases the child and returns the voice to the pool.

The queue selectors at `004FABF0` and `004FA700` keep separate image storage. An isolated x86 check calls both slots and covers the double-NUL name banks, snapshot count clamp, and header query.

Server `0055CA00` uses C++ for the background loop. A check with recorded calls covers early shutdown, wake and clock order, and changed context and interface pointers. Startup at `0055CBF0`, shutdown at `0055CF40`, and the race task at `00546A90` compile. Missing race and session providers still prevent a full link.

The Server background service at `0059B2B0` has its own cache and runs the archive action at `0059B340` in phase 5. A Win32 check writes and reads track and session snapshots through the rebuilt `rts.dll` and checks that both loaders publish to the live service. The full phase-5 path has not run.

The replay resume handlers at Main `0055C750` and Server `0055C260` shift the ticks in 48 model records, keep the subphase, and return to the live phase. A Win32 check covers ignored packets, counter wrap, and the view timer. It uses no physical input device.

The local replay view handlers at Main `00574D00` and Server `00574810` reset the selected row and schedule a foreground pass. The reset code still needs setup calibration, file loading, and recorder codecs. The foreground pass still needs the driver object loader. Evidence is `.local/background-replay-reset-native.txt`.

The profile name query at `00445E50` uses C++ in both images. A Win32 check covers separate name buffers, space trimming, the longest names, and writes to short buffers. The check uses ASCII with both CRT character modes. Evidence is `.local/server-build/player-profile-query-win32.txt`.

Main `00550C60` and Server `00550770` use C++ to initialize the selected protected double. The Win32 check covers both input branches, changed checksums, and actual pool moves with rebuilt RTS. Evidence is `.local/server-build/selected-double-win32.txt`.

The replay view update at Main `005697E0` and Server `005692F0` shares the blend, camera marker, and angle code. Both builds bind the gamma and look settings to the correct profile slots. Server Win32 checks cover input smoothing and audio holder cleanup. The snapshot rebuild and live foreground receiver setup still need source. The full update has not run. Evidence is `.local/server-build/replay-callbacks-win32.txt`.

The stage tables at Main `006EA554` and Server `006E9554` keep separate state. The 50 compiled slots in each image match the original targets, including the four stage update routines. The full race path has not run.

Main and Server also use C++ for the track interval, damage comparison, and practice timer. Win32 checks cover open and wrapped intervals, packed damage levels, and the protected timer. Race mode 7 has not run.

Win32 checks cover the wrapped event delay in both images and the Server switch thresholds. They use each image's own track length and row layout.

The auxiliary totals at Main `00521160` and Server `00520C70` use the same C++ calculation. A Win32 check covers all four rounding modes and the relative activity flag, including zero and NaN inputs. Stage bind at Main `00521850` and Server `00521360` keeps separate track banks. The check covers all 44 bank and row combinations. Evidence is `.local/server-build/auxiliary-stage-win32.txt`.

Main `00520330` and Server `0051FE40` also share the switch activation code. A Win32 check covers all 27 sampled values, both owner gates, and counter changes. Evidence is `.local/server-build/auxiliary-switch-win32.txt`.

The stage reset and event delay now use C++ in both images. A Win32 check covers 40 binding resets and 720 delay cases. It also compares 8,192 group writes per image to the prior Main implementation. Evidence is `.local/server-build/stage-auxiliary-reset-win32.txt`.

Both startup tables use C++ for 26 profile registrations. The compiled slots match the original constructors, including the two control flags that use save mode 0. Eleven other slots per image initialize seven vehicle setup records and four banks of 125 packed records. A Win32 check confirms that these slots write to the correct addresses without changing the surrounding bytes.

Two startup slots in each image publish the client and server auxiliary method tables. A Win32 check covers all 192 rows and confirms that only the table pointers change. Nine Main descriptor slots also use C++ to register their class names and existing factories with RTS. Their compiled bindings match the original slots.

Server loads the topic mask from `core.ini` at `004514D0`. A Win32 check uses the rebuilt RTS DLL and a test file. It also confirms that `00463D00` closes the file and clears the stored pointer.

Main `005F7780` and Server `005F7290` use readable C++ for task feedback. Both builds match native x87 results and exception flags across all four rounding modes. Main and Server keep their own feedback state.

The Server clock at `005F8FF0` measures 11 samples when no legacy CPU driver opens. Both builds check tick rollover, sample ranking, priority restore, and the timer period cleanup at `005F9170`.

Main and Server initialize three setup records at `00413CD0`, `00413D10`, and `00413D50`. Isolated x86 checks confirm distinct tables, the kind values, and exit callbacks that restore the base table. The delete check confirms that the base table is set before the RTS free call.

## Sierra startup and file cleanup

SierraPt uses its own Windows heap and thread records. Both builds check the heap at `10050FD3`, thread setup at `1004D85C`, environment copies at `10050EA1`, and callback order at `1004C6B6` and `1004C703`. An isolated child checks fatal error text and exit code 255. Evidence is `.local/sierrapt-rebuild-evidence.txt`.

The private SierraPt thread start at `1004A25E` gives each worker its own CRT record. A Release check covers suspended startup, one-shot SEH signal dispatch through `1004EF95`, and the exit status. The caller owns the Windows thread handle. Evidence is `.local/sierra-build/sierrapt-thread-ranges.txt`.

SierraPt's small heap allocates at `10052ED3`, frees at `10052BA8`, and resizes in place at `10053388`. Both builds check 17 regions, table moves, delayed decommit, and real Windows cleanup. The rebuild keeps references valid when the table moves. Evidence is `.local/sierrapt-small-heap-native.txt`.

SierraPt sets 53-bit x87 precision and installs six float callbacks at `100495C9`. Both builds check formatting, decimal parsing, and output at unaligned addresses. Evidence is `.local/sierrapt-float-startup-native.txt`.

SierraPt keeps 100 C++ initializer slots at `1007A000`. The source supplies 93 callbacks. Both builds check nine fixed pools, 22 ANSI text references, the message host and path strings, and the socket lock. The other six non-null slots still need source.

The framework attach and shutdown at `1005F77A` and `1005FE66` keep separate process and thread state. Both builds check a generated title resource, the app paths, real Win32 hooks and class removal, and the CTL3D cleanup paths.
Both builds check the window state at `1005E4E8` and the system cache at `1005FC1F` with real Windows calls. These checks cover dialog colors, process sharing, screen metrics, and release of owned brushes.
Four exception records keep their original message IDs and load text once. Both builds check pointer catches, the private deleting method, and error reporting through the app's message box method.

SierraPt keeps its own descriptors, streams, environment list, and arguments. Both builds check inherited handles, binary writes, CRLF append, shared handle cleanup, and argument quoting with Windows CP932. Evidence is `.local/sierrapt-crt-streams-native.txt`.

SierraPt selects its code page at `1004C890`. Both builds check all five native profiles, Windows string classification, case conversion, and sort-key limits. Evidence is `.local/sierrapt-crt-codepage-native.txt`.

The SierraPt filter at `10052A3F` forwards other exceptions to the previous Windows filter. Both builds check one-shot signal handlers and a child that reports an error and exits with code 3 after its terminate callback raises an exception.

SierraPt app construction at `1005E977` publishes the thread record before the module record. The destructor at `1005EAC1` releases handles and atoms and clears only matching pointers. Both builds check app lifetime and the private Win32 TLS at `1005F242`, including a second thread, slot growth, and reverse cleanup. Evidence is `.local/sierrapt-framework-app-native.txt` and `.local/sierrapt-framework-module-native.txt`.

The SierraPt release at `1005CB16` removes temporary handles when the last nested lock ends. Both builds check callback reentry, map order, cleanup after a throw, and reserve memory on the private heap. Evidence is `.local/sierrapt-temporary-maps-native.txt`.

The SierraPt patch check and download entries at `1000DB80` and `1000E1E0` are present. Release checks cover private text copies, CP932 path separators, nested folder creation, the no-candidate retry, and file size and CRC. Dialog and transfer providers still prevent a complete DLL link. Evidence is `.local/sierra-build/sierrapt-download-ranges.txt`.

SierraPt builds and releases the optional patch dialog at `100102A0` and `100103E0`. The layout and dialog template match the stock entries. The modal path still needs its message maps and startup handler. Evidence is `.local/sierra-build/sierrapt-optional-dialog-native.txt`.

The message-of-the-day dialogs use C++ for progress, timeout, and message body setup at `10001000`, `1000EFF0`, and `1000FE70`. Isolated Win32 checks cover their layouts, inherited message maps, shared text, and the scroll-text control at `10069880`.

The timer range erase at `10032540` moves the successor node without copying its value. An isolated x86 check covers single and full-range erasure, release order, and timer and socket tree cleanup at `10030B70` and `10020D60`.

SierraPt starts and completes queued operations at `1002FD90` and `1002FC30`. An isolated x86 check covers the queue at `10030280`, cancellation, timeouts, and reference ownership. Equal deadlines keep their insertion order. The timer pass at `10030F50` expires old entries and copies deadlines after the Windows tick counter wraps. A separate check covers that transfer and release of expired entries.

The SierraPt simple socket worker adds and removes operations at `10020FB0` and `10021070`. Isolated checks cover duplicate entries, poll order, and cancellation. The extended worker at `100212B0` compiles with all 11 stock method targets. Five shared socket calls still need source. No extended socket ran. Evidence is `.local/sierrapt-extended-socket-native.txt`.

SierraUp preterminators at `004BF260` flush files and release two separate console handles. Both builds check binary and CRLF writes, append, errors, and cleanup. Evidence is `.local/sierraup-stream-native.json`. The remaining startup paths are recorded in `.local/sierraup-startup-native.json` and `.local/sierraup-float-native.json`.

SierraUp fixed, exponential, general, and binary32 and binary64 conversions use C++. Both builds check rounding, signed zero, range errors, and the updater's own locale data. Evidence is `.local/sierraup-float-native.json` and `.local/sierraup-numeric-conversion-receipt.txt`.

SierraUp qualifies locale names at `004944CA` and keeps all five private locale category callbacks. A Release check covers aliases, default and invalid locales, code-page selection, and in-place output. The lookup tables are generated locally from the original EXE. Evidence is `.local/sierra-build/sierraup-qualifier-ranges.txt`.

SierraUp counted text uses its private heap. Both builds check byte and wide input, clone and erase, context errors at `00448630`, and the `SierraUp.cfg` path callback at `00443550`. Evidence is `.local/sierraup-counted-text-native.txt`.

The SierraUp table at `004BF000` keeps 144 slots, including all 143 callbacks. Key setup at `00488780` reads four or five fields and keeps load status separate from the returned pointer. The reader at `00489CF0` copies its input. The decoder at `0048A130` stores integers low word first.

The seed setup at `0048B2E0` combines Windows disk and time data and hashes the result. The reduction at `00486E30` uses the updater's private heap. Release checks cover the seed, complete key setup with the stock 2,048-bit input, and the divide-by-zero error. Evidence is in `.local/sierraup-startup-objects/key-state-constructor-evidence.txt` and `key-reduction-evidence.txt`.

SierraUp reads the fixed file version at `0043C350` and uses `0.0.0.0` when no version is set. The file probe at `00439E50` checks the counted path. Both builds check real Windows version data, missing files, wildcard matches, and native exit cleanup.

SierraPt and SierraUp each keep their own zero and one BigInteger records. Both builds check inline storage, release through the correct heap, and separate cleanup guards.

SierraPt's divide-by-zero branch at `10042893` throws `WONAPI::ArithmeticException` using the DLL's own heap. An isolated x86 check catches it by value and through its legacy base type, and checks the counted detail with an embedded NUL.

SierraPt `10056720` raises the legacy `length_error` record. A Win32 check covers the legacy base by reference and by value, both derived copy records, virtual raises, and private heap cleanup. Do not catch the old `length_error` or `logic_error` by value as modern standard library types: the names match, but the old records are larger. Evidence is `.local/sierra-build/sierrapt-length-error-native.txt`.

SierraPt updates its key seed at `10047FE0` with the same MD5 rounds as SierraUp. An isolated x86 check matches 36 digests, including inputs on both sides of the padding boundary and inputs that reuse a prior seed.

The SierraPt port query at `1001D5D0` returns the bound IPv4 port in host byte order. A Win32 check covers an invalid handle, a loopback bind, and a closed socket.

SierraUp parses borrowed and file-backed data at `00427F50`. Both builds check WRS headers, counted text with embedded NULs, partial records, and the file-reader exception. The private file input at `0048DB04` handles binary reads, CRLF, Ctrl-Z, and pipes with real Windows handles. Evidence is `.local/sierraup-resource-parse-native.txt` and `.local/sierraup-file-input-native.txt`.

SierraUp `004442D0` reads the startup config through the private CRT. The Win32 check covers a missing, empty, and full file. It also checks that the reader removes full-line comments without changing inline text. The switch parser at `00447E40` still needs source.

SierraUp `004301C0` reads 15 palette entries, the window size, and two flags. An isolated Win32 check covers read order, invalid colors, and shared text ownership.

SierraUp creates and frees the resource collection at `004272A0` and `00427570`. Isolated x86 checks cover both indexes, signed ID lookup, text escapes, colors, and cleanup with borrowed and file-backed data. Constructor evidence is `.local/sierra-build/resource-collection-evidence.json`.

The updater window procedure at `00403BD0` passes unhandled messages to the saved Win32 procedure. An isolated check covers forwarding and the page-8 close hook. The modal runner at `00401FE0` uses the recovered stack logic at `0041F9B0`; an isolated check covers focus, slot restore, and reference counts. The About dialog still needs its setup and window providers.

The Window helpers at `0041E210` and `0041E3A0`–`0041E4C0` handle captions, cursor flags, views, and modal entry. An isolated x86 check covers caption ownership, the full cursor word, view attachment, and modal dispatch. The Window and RootContainer tables still need source.

SierraUp `004034A0` releases its counted path before activating the window. An isolated check covers four paths through the action. Extraction at `00402650` and `00402780` writes embedded resources; a Win32 check uses two generated resources and covers a missing resource and an invalid path. The launch routine at `00402A10` still needs source.

SierraUp `00439110` selects localized button labels and a dialog background. An isolated check covers six image lookup paths and cleanup when dialog construction throws. The native dialog constructor at `0040E090` still needs source.

The updater RootView constructor at `00406210` builds three lists and a tree. An isolated x86 check verifies the empty layout and reverse release of embedded layout entries. The RootView vtable at `004A7758` is still unresolved.

The updater application at `00436AB0` builds its window manager at `0041E990`. An isolated Win32 check covers pointer publication, default window selection, and cleanup with recorded decoder and tree calls. Separate checks cover the hotspot and image release at `0041AC40`. The cursor masks come from local startup data.

The manager owns its windows and broadcast views in address order. An isolated x86 check covers insert `00479580`, erase `00421560`, and the three cleanup paths at `0041ED50`, `0041EE20`, and `0041EEF0`. It checks duplicate keys, default-window changes, delete order, and shared resource keys.

The timer pass at `00420C60` removes events under the manager lock and dispatches them after unlocking. The dispatcher at `00420790` combines pending moves and resizes, then routes input. Isolated x86 checks cover timer wrap, the one-second cap, event ownership, capture coordinates, and close callbacks. Modal type casts still need source.

The lazy loader at `004282A0` caches packet bytes. Isolated x86 checks cover a type mismatch, retained bytes, cache reuse, and a short read. The extension setter at `00426820` handles both path separators and preserves case. Evidence is `.local/sierra-build/updater-resource-lazy-native.txt`.

The registry at `004266E0` selects image decoders by extension. An isolated Win32 check covers case folding, cache ownership, and deletion. Separate checks cover source-built BMP, GIF, and WIM decoding with generated input.

The private file opener at `0048DAC3` uses the mode parser at `00492D44` and descriptor setup at `004973F4`. The x86 file check covers binary input, a missing file, and an invalid mode suffix. The logger uses the same opener; the check confirms CRLF append and removal of a final Ctrl-Z.

The SierraUp reference and worker base tables restore their own slots before release. Both builds check heap release, real Windows events, and the pure virtual call diagnostic.

SierraUp raises `length_error` at `0048C05B` and `out_of_range` at `0048C119`. Both builds check the exact messages, catches by base type, and text ownership after a copy. These are rebuilt C++ exceptions, not the stock CRT's private layout.

SierraUp logging at `00439070` uses the private stream table. Both builds check append, CRLF output, removal of a final Ctrl-Z, and file errors with temporary files. The updater's context-error callback at `00444770` returns false without reading either argument, as in the original.

RTS getter `10001AC0`, ordinal 224, returns the address `1002FD8C`, not its stored value. Components must share that state rather than create separate heads.

Native addresses and detailed function evidence remain in source comments and `.local/function-evidence-reference/runtime.md`. Current accepted build checks are indexed by `.local/current-recovery-verification.json`.

Final imports, exports, loader selection, runtime startup, Windows exception behavior, and complete game linkage remain unqualified. Original files and private analysis stay local.
