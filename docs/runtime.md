# Runtime bindings

`src/runtime/rts.h` declares native exports from the local `rts.dll`.
`src/runtime/rts_bindings.cpp` connects recovered address-named calls to those exports.
The original executable import thunks and DLL export table supply the evidence.
These bindings do not count as new recovered function bodies.

`tools/make-rts-import-library.ps1` reads named exports with LLVM and creates a Win32 import library.
The generated files stay in `.local/runtime`.
No original DLL loads during this command.

The file-open thunk at `0x005CFD0E` calls `libfileOpenRead`, not plain `fileOpenRead`.
The archive behavior remains in the original runtime.
The directory-search cleanup at `0x005CFD32` returns no value.
The version thunk at `0x005CFD92` returns `productVersionString`.
The timestamp thunk returns both words of the original 64-bit value.
The game seed explicitly uses only its low word.
The scheduler uses the complete timestamp.
The filename and PIFF container imports also passed the link-only symbol check.
The file field readers and scheduler callback replacements passed the same check.
The four-byte native device object stores an implementation pointer, not a Windows device handle.
Its constructor, destructor, open, close, and control methods passed the import symbol check.
The Windows version and image file imports also passed that check.
No device access or original library code ran.
The BMP byte, word, and seek imports passed the same link-only check.
The private `_fileReadUint32` and `_fileReadInt32` names retain their original underscores.
The ring-buffer exports and `PersistentObject::release` also passed the link-only symbol check.
Static call sites supply their argument and calling conventions.
The packet read, tail, available-space, and write exports passed the same symbol check.
The product version parser and major/minor getters also passed that check.
The four archive transfer methods passed a link-only check against their exact decorated exports.
These methods transfer bytes, persistent objects, strings, and pointers.
The check did not run native archive code.
The unsigned `fileSize` export passed the same link-only symbol check.
The current-position export and existing home-directory export passed the same link-only check.
They retain the native unsigned-long position and const character-pointer return types.
The directory push/pop exports and failed-load callback getter passed the same link-only symbol check.
The callback getter uses the actual `eFailedLoadReturnFlags` return type and one integer argument.
The message-queue initializer and four-argument `ringbufInit` export passed the same link-only symbol check.
Original DLL instructions prove the ring-buffer initializer's four stack arguments and unchanged caller cleanup.
The wave loader interprets its returned bits as a signed count before it allocates the input block.
Profile bindings call the imported methods directly on existing native-layout object addresses.
They do not construct replacement profile objects.

The compiled binding object linked against the generated import library on October 13, 2026.
This link-only check proves that the declared symbol names exist.
It does not prove runtime behavior or full object-layout compatibility.
The check executable did not run.
The focused recovery executables contain no original DLL imports.

The full runtime library still needs source recovery.

The session callers reuse the actual ring-buffer exports through the canonical runtime bindings.
The message reader uses the exact `?read@messageQueue@@QAE_NPAKPADH@Z` export.
Its declaration retains the unsigned-long output pointer, character buffer, signed capacity, and native member calling convention.
The complete binding object and the new read declaration pass the local link-only check.
These import bridges add no recovered-body count and provide no replacement queue implementation.
The check executable did not run, and no original DLL loaded.

The graphics caller now uses the exact native `fileShortName` export with a const character-pointer return.
Its `PapyFile*` argument and decorated name pass the local link-only check.
No original runtime code or native file operation runs for this check.

The track startup uses the exact native `fileSetFailedLoadCallback` export and its original callback enum type.
Its decorated export passes the local link-only probe. That executable remains unexecuted.
The bridge at `0x005CFF24` retains the original six-byte jump through import entry `0x006E950C`.

The socket close bridge at `0x006C3776` retains the original six-byte import jump.
The original `wsock32.dll` import at `0x006E9404` uses ordinal three.
The installed 32-bit Windows module forwards that ordinal to the actual WinSock2 `closesocket` provider.
The source retains the native socket argument and `__stdcall` convention.
Neither bridge adds a recovered-body count or supplies a substitute implementation.
The byte and target comparison is `.local/core/application-startup/check-import-bridges.ps1`.

The existing CPU-counter binding now resides in `src/runtime/cpu_counter.cpp`.
This separation prevents a counter call from pulling unrelated original DLL imports into a focused check.
The binding retains its existing `__rdtsc()` implementation and 64-bit return value.
The original game bridge at `0x005CFCFC` jumps through import entry `0x006E96D4`.
The original RTS export at `0x10012F00` contains 27 bytes and one `RDTSC` instruction.
It returns the timestamp in EDX:EAX without serialization or a context switch.
The separation and caller updates add no recovered-body count.

The socket datagram bridge at `0x006C37A0` retains the original six-byte import jump through `0x006E9428`.
The original `wsock32.dll` import uses ordinal twenty, which the installed 32-bit provider forwards to `WS2_32.sendto`.
The source retains the six arguments and original `__stdcall` convention through the native `sendto` import.
The byte and symbol comparison is `.local/core/application-startup/check-import-bridges.ps1`.
This bridge adds no recovered-body count. No datagram operation ran.
