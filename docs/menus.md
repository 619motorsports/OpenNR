# Menus and Config

`nr2003_config` links a Config EXE in the original game layout. `nr2003_config_recovered_objects` builds the same code and data without linking the EXE.
The build reads nine resources from the local original EXE. It keeps the resource bundle under `.local` and does not include original code.
Both builds match the original export names and ordinals. Full Windows exception handling and runtime compatibility remain open. See [component status](components.md).
The 42 named RTS imports bind to the rebuilt `rts.dll`. The checks do not launch Config.
The random seed function at `004246A0` writes only the selected stream. Indices outside zero and one select stream zero.

## Checked Config storage

One source owner supplies the native zero tail `00437000..00448598`, with an exclusive end. Its address views add no storage or object bounds.
Two file-backed zero windows at `00436618..00436C8C` and `00436D98..00437000` supply 36 views for renderer and Config state. The descriptor nodes between them keep their own storage.

The source supplies all 39 descriptor names, the 16-byte C initializer table, the 184-byte C++ initializer table, and the 640-byte stream window at `00433370..004335F0`. The stream pointers bind the existing zero owner.
The C++ table starts with a null slot. Both builds bind all 45 non-null slots to compiled source functions, in stock order. The final slot at `004320B4` targets `00423B30`.
Both builds also match 29 startup values and pointer targets, including the default profile name and display settings. Evidence is `.local/menus/config-startup-hooks/default-data-proof.json`.

## Checked startup division

Cell `004320AC` targets the tail entry `00419AD0`, then body `00419AE0`. The body reads two independent readonly float32 owners at `0042F850` and `0042F858`, divides at runtime, and stores to the existing zero view at `00446C98`.

The coefficients are external `const float` objects in a separate translation unit. There is no precomputed quotient. The selected compiler retains x87 arithmetic and the native one-slot stack limit.

Debug and Release each pass 49,152 finite comparisons: all three precision modes, four rounding modes, 64 masked sticky states, pending depths zero through seven, and eight TOP values. The comparison includes C1, the real tail, access order, and unchanged prior storage.

Stock Config uses fixed-base pointer literals and stripped base relocations. The emitted initializer still requires its real typed COFF DIR32 fixup. These are different facts.

## Checked heap resize kernels

The in-place resize bodies at `0042A1E5` and `0042AAFF` cover 927 native bytes. Debug and Release each pass 21,655 finite native/current/scalar comparisons, covering all 328 native instructions and 256 reachable emitted instructions. Six alignment bytes remain unreachable and separately accounted.

The checks cover boundary tags, free lists, bin clamps, bitmaps, page counts, old-heap descriptors, aliases, and bounded memory prefixes. Equal old-heap units return zero. The selected source adds no static storage; prior ordinary and startup-division runtime graphs remain unchanged.

Evidence is `.local/menus/config-heap-resize-readable-v1/{Debug,Release}-result-v6.json`. These two kernels do not supply the full allocator, realloc wrappers, locks, SEH, exit registration, or final Config image.

## Evidence and limits

Snapshot evidence is `.local/menus/config-cpp-final-initializer-v1`. Division evidence is `.local/menus/config-float-initializer-v1/{Debug,Release}-proof-v4.json`.

Native addresses and detailed function evidence remain in source comments and `.local/function-evidence-reference/menus.md`.

Each of the 39 descriptor callbacks sets the name and factory, then adds the descriptor to the shared RTS list. Two initialized node windows stay separate from the neighboring geometry callback.
The table and factory evidence is `.local/menus/config-factory-snapshot/verified.json`. The Empty descriptor and its two base tables match all 15 stock slots.

## Exit registration

The four startup hooks at `00416A10`, `00417890`, `00418DE0`, and `0041C600` build as C++ and have slots in the compiled table.
The hooks use the exit vector at `00448590` and `0044858C`. The append routine at `00424A07` keeps the previous vector if growth fails. Heap size and resize use the two native heap modes or the Win32 heap.
The static evidence is `.local/menus/config-startup-hooks/verified.json`. It does not establish exception delivery.

The exit tables now bind the quick exit at `0042548B` and the stream shutdown at `00425651`. The shutdown flushes streams and closes nonstandard streams on returning exit.
Both builds match the native table words and bind 16 imported pointer slots. Evidence is `.local/menus/config-crt-statics/integration.json`.

## Descriptor output

The Empty descriptor uses the standard output routine at `0042519B`. It locks the stream, formats output, and flushes a temporary buffer when needed. The stdout, stderr, and buffer cache views use existing storage.
Both object builds match the native table slots and bind the output provider. The check does not run Config. Evidence is `.local/menus/config-stdout/verified.json`.

## Track descriptors

Both builds bind ten track factories to source constructors and match 78 native table slots. The TSO loader at `00404520` binds the RTS archive calls and uses two views of the existing Config storage.
All ten track transfer routines now have source bodies. The Segment routine at `004078A0` uses the native angle bounds and extended floating-point math.
Both builds pass 288 isolated angle and chord cases. The test does not cover Windows floating-point exception handlers. Evidence is `.local/menus/config-track-descriptors/current-bindings.json`.

## Scene and material descriptors

Both builds bind seven scene and nine material constructors to their factories. Their tables match 112 native slots, including the two scene bases.
The table evidence is `.local/menus/config-material-descriptors/scene-material-bindings.json`.

## Vertex and primitive descriptors

Both builds bind 36 descriptor constructor providers. The vertex tables match 78 native slots. The TriList and Geometry tables match 13 more.
The vertex archive, copy, and remap functions link. Both builds pass 48 isolated position and normal cases.
The copyright loader binds three parser callbacks and two deleting functions. Its bitmap table uses the second entry of the same table.
The formatter uses the same number routines as `rend_ogl.dll`, with Config state. Both builds pass 18 isolated format and parse cases.

## Vector graphics

VectorGfx stages closed and open paths and builds cubic curves at `10002C31` and `10002E6D`. It splits curves at `10007530` and rasterizes draw records at `10004BA0`.
The rebuilt DLL passes Draw, bounds, sample, named replay, thumbnail, and release checks in both configurations. It uses a test host and synthetic vector data. Full game playback remains unverified.
Evidence stays in `.local/paintkit-vectorgfx-component-verified.json`.

SpriteStuff registers and removes 21 messages in native order. Both builds pass isolated raster, affine, outline, and image file checks. Its JPEG path uses the public IJG 6a release.

Evidence stays in `.local/paintkit-sprstuff-build/verified-sprstuff.json`.

## Main layout controls

The repeat group at `005FF7E0` clamps signed values before it updates the label. The repeat button at `005FF4F0` keeps the native step sign rules. Both builds check the signed values, child calls, and label output through the rebuilt formatter.

Text lookup at `005F9730` reads Windows string resources and uses `(!)` only when the missing-text option is set. Both builds check a generated string resource and the output limit. Main now binds the layout, sound, font, and sprite names to their native bytes; the full EXE still does not link.


## Streaming source count

The RTS routine at `10014360` increments the source reference count at offset `4`. Release output matches the stock `inc` and `ret`.
Evidence is `.local/core/stream-source-retain-10014360-evidence.txt`.

The callback setter at `10013D80` stores the third argument at offset `0x9C1` and returns with `ret 4`.
Evidence is `.local/core/stream-callback-setter-10013d80-evidence.txt`.
The total setter at `100143F0` sets the presence byte at `0x2C`. It stores the supplied total at `0x2D` and returns with `ret 4`.
Release output matches all 14 stock instruction bytes.
Evidence is `.local/core/stream-total-setter-100143f0-evidence.txt`.
At `10013D60`, a null source leaves the object unchanged. Otherwise, the routine clears byte `0x2C` and copies `0x132` dwords to offset `0x4F9`.
Release output matches all 32 stock instruction bytes.
Evidence is `.local/core/stream-pending-copy-10013d60-evidence.txt`.

