

# Complete 24-bit bitmap decoder in C++

The complete decoder at `005D68A0..005D6B50` now uses C++ in `bmp_uncompressed.cpp`.
Its original span contains 689 bytes. The other three assembly decoders retain their complete code and relocation maps.
No function, helper, header, or data owner was added. The genuine bitmap caller remains unchanged.

The decoder captures the surface, width, and height before pixel processing.
Each successful color read copies four bytes into the original public surface-argument home.
The captured surface pointer survives that overwrite. The orientation flag is read as a late byte after the color read.
File homes and seek imports remain fresh. Each pixel case rereads its stride and data fields before writing.

All seven format cases preserve their byte or word stores and native channel order.
Signed row padding retains the original width remainder modulo four, including negative widths.
The format partition and loop invariants cover the complete 32-bit arithmetic domains under their stated memory assumptions.
Full zero-or-one results remain intact. The caller resets flags and tests complete EAX.

Saved instruction comparisons cover five streams and a separate scalar schedule.
Each stream completes 1879 cases, including 1596 ordinary cases and 283 completed synthetic cases.
Another 57 API or loop prefixes, 56 window-collision prefixes, and 29 null-surface or output prefixes remain incomplete.
The 56 collision cases use a conservative 64 KB window below entry, not the decoded extent of actual private frames.
These numerical results alone do not establish equivalence for every destination outside the real frames.

Independent manual review supplies a separate conditional address argument for those destinations.
It relates captured inputs, row and column counters, public memory, and two logical four-byte buffers.
It checks all seven store sequences, late field reads, aliases, and callback epochs through row and pixel induction.
Its premises require mapped writable public ranges disjoint from actual frames and control storage, immutable code, and ordinary output-only API effects.
Private pointer escape and numerical buffer-address observers remain excluded. This argument is manual reasoning, not a new model execution.

The saved polynomial checker reuses the same symbolic initial register bits across EAX, ECX, and EDX.
Its claim of 96 independent register variables is rejected.
Independent width and definition analysis establishes that inherited register bits cannot reach the stored low sixteen bits.
That manual result combines with the saved 32-color-bit polynomial proof at zero initial registers.
The record does not relabel the saved checker as an independent-register proof.

The old assembly baseline occupies 754 bytes because of its import and switch transport.
Only the documented same-import binding and seven-way flags-preserving dispatcher receive canonical normalization.
The actual decoder occupies 1066 bytes in both saved configurations. The 31-byte copy helper remains native-exact.
The color helper's fixed width of three makes its other width paths unreachable in this composition.
Whole caller and color-provider instruction and relocation maps remain unchanged.

Ten private compilations passed, producing ten final objects without historical objects or probes.
Their recorded code-generation settings and local function options remain explicit. Debug symbol metadata was not requested.
These objects do not establish future component emission or complete configured debug metadata.

An automatic security check stopped the graphics agent before final packaging.
The final record uses existing artifacts and independent read-only review. No blocked operation, compiler, or worker model was retried.

No original or recovered code ran. No project build, link, upload, or commit occurred.
Backend reachability, hidden registers, private frame identity, physical faults, runtime failure, and complete component replacements remain unqualified.
Evidence: `.local/graphics/bitmap-24-decode-readable-v1/evidence.json`.


# Renderer configuration getters

The missing viewport method at `10012C80` adds 107 native bytes in the existing framebuffer bindings.
Renderer slot `0C`, Main `005D43C0`, and the existing display analyzer at `1001A5F0` establish its consumers.
It retains four short-circuit cached comparisons and the native store/read order around the drawable's bottom coordinate.
Coordinate arithmetic retains DWORD wrapping.
The unchanged path returns the complete height word. The changed path calls the actual viewport and gamma providers, then returns the gamma result.
Private Debug/Release compilation and emitted field/call checks pass.
No storage owner or runtime result enters this batch.
Private frames, stack aliases, asynchronous changes, and hardware behavior remain unqualified.
Evidence: `.local/graphics/renderer-viewport-v1/result.json` and `audit.json` in that directory.

Four further functions supply the profile rate and capability-limit paths.
They contain 86 native bytes at `10014B55`, `10015B80`, `10014B1C`, and `10015B70`.
Renderer slot `190` supplies the rate query consumed through Main `005D4FA0` by the existing session-profile calculation at `00454DB0`.
Its float reader uses the configuration word at offset `1C`, which the existing adaptive benchmark writes.
Slot `18C` supplies the capability-limit predicate through the reader at `10015B70`.
The predicate retains its full masked return word, including unordered results.

Private Debug/Release compilation and static instruction checks pass.
Both float readers match their complete four-byte native bodies.
The wrappers retain the actual provider calls and no additional x87 store.
They add no data owner. Private frames, fault timing, and full renderer behavior remain unproved.
Evidence: `.local/graphics/renderer-profile-rate-v1/result.json` and `audit.json` in that directory.

Four OGL getters now use readable C++ in the existing configuration-filter unit.
The draw-settings getter at `1001A410` replaces its six-byte assembly body.
The three new DWORD getters at `1001A520`, `1001A530`, and `1001A570` add eighteen native bytes.
Their renderer table slots are `C8`, `CC`, and `DC`.
They read capability words at `10075D79`, `10075D7D`, and `10075D83` through the existing native view.
The draw-settings getter returns the configuration view at `10079EF0` through slot `AC`.
These functions add no data owner.

Private Debug and Release compilation pass.
All four complete Release bodies match their native six-byte spans after each named relocation resolves.
Debug uses ordinary compiler frames and helper calls.
No original or recovered function runs. Full renderer integration remains unproved.
Evidence: `.local/graphics/renderer-configuration-getters-v1/result.json` and `release-audit.json` in that directory.

Three further methods add 23 native bytes at `1001A540`, `1001A550`, and `1001A560`.
Their renderer slots are `D0`, `D4`, and `D8`.
Together with the earlier getters, they supply all six queries in Main `00454DB0` for session-profile class selection.
Native Main wrappers `005D3510..005D356D` and the renderer slots establish this chain.
The integer method calls the actual x87 truncation provider at `10059614` and retains its full EDX:EAX result.
The byte methods expose their AL results.
Private Debug/Release compilation and Release instruction checks pass.
The byte bodies match their six native bytes after each capability binding resolves.
The integer method uses a compiler frame instead of the native tail.
Fault identity, unmasked x87 exceptions, and complete renderer integration remain unproved.
Evidence: `.local/graphics/renderer-configuration-getters-v2/result.json` and `release-audit.json` in that directory.

# Material lighting and fog composition

## Main model frames

The routine at `00560550` returns a float in x87 ST0, as its caller at `00551890` expects. Index 0 reads view `00c084c0`. Index 1 reads view `00c08310`.
Indices 2 and 3 combine two view fields with the scalar at `00c0869c`. Index 2 adds the scalar, and index 3 subtracts it. Other indices load `track_zero_006ea454`.
The C++ source keeps the native x87 operations. Static evidence is in `.local/graphics/model-frame-suspension-00560550.txt`.
The Release Main archive builds. Its C++ object defines the symbol, and the assembly object references it.

Five complete OGL functions add 684 native bytes and 176 instructions. No storage receives owner credit.

| Native span | Bytes | Behavior |
| --- | ---: | --- |
| `1002A8E0..1002A9BD` | 222 | Apply fog and display-list state, invoke the optional texture-unit callback, then select lighting and texture mode |
| `1004C610..1004C637` | 40 | Capture three raw fog words, publish them in order, and return the original buffer pointer |
| `1004C7D0..1004C802` | 51 | Disable lighting when the live cache state requires it |
| `1004C810..1004C8F2` | 227 | Publish the native 32-byte color packet and apply ambient lighting through one captured import pointer |
| `1004C900..1004C98F` | 144 | Apply stored light colors or ambient fallback, then sample the live enable byte |

Four instruction bodies preserve 644 native bytes with complete named relocation checks. The 40-byte fog function uses readable C++.
The fog function captures all three input words before its first output store. It preserves raw bits and leaves the fourth buffer word unchanged.
Its only direct caller consumes the returned pointer before the ordinary two-argument `glFogfv` call. The image has no exported or absolute-address reference to this helper.

Private Debug and Release checks each pass 6,615 groups with two actual source origins. All five functions compose in the same fixture.
The fixture compares complete native instruction references against current source objects. It observes raw return values, state writes, and OpenGL argument packets.
Cases include signed cache words, nonzero byte flags, callback changes to live fields, import-pointer replacement, and writes to the original public argument word.

The ambient function exposes its original 32-byte packet at the native entry-relative addresses.
Its first color occupies `S-16..S-1`.
its zero color occupies `S-32..S-17`.
The fixture checks these numeric addresses and callback changes to the second color.

The three light calls must retain the captured `glLightfv` pointer.
The stored-light path reads the enable byte after those calls.
The material path retains its original unused public word and `RET4` cleanup.

All six OpenGL import slots resolve to the original `OPENGL32.dll` names. Reconstructed fixtures bind these slots to explicit controlled leaves.
No OpenGL implementation, window operation, or original executable runs. The import allowlist gate runs before each reconstructed fixture executes.
The bodies copy color bits without floating-point arithmetic. this packet makes no new numeric or rendering claim.

The existing capability view `10075D60` and light-registry view `1017A910` remain canonical. Their actual native addends identify the accessed fields.
The new lighting-input and color views remain unsized and unowned. This work does not infer a configuration object, enclosing manager, or complete table extent.

The bounded native table word `100667CC` points to the material method. Twelve direct calls from the unrecovered `1004D440/9288B` consumer reach the stored-light function.
These references establish a real renderer dependency. The large consumer and its three stack-manager producers remain unrecovered, with zero additional credit here.

Qualification uses the ordinary Win32 ABI with DF clear. The readable fog helper does not promise incidental ECX/EDX residue or private-frame aliases.
Fault-stack identity, arbitrary callback conventions, actual OpenGL behavior, and the whole game remain unqualified. Normal Debug and Release each pass 6,615 groups through two exact current archive origins.
All five bodies, named import bindings, published color packets, and late state reads pass within the controlled API boundary.

Evidence is in `.local/graphics/renderer-material-light-v1`.
Normal commands: `python .local/graphics/renderer-material-light-v1/check.py --normal`, then `python .local/graphics/renderer-material-light-v1/audit.py --normal`.
# Frustum stack composition

Four complete OGL functions add 606 native bytes and 201 instructions. No storage receives owner credit.

| Native span | Bytes | Behavior |
| --- | ---: | --- |
| `1004C020..1004C06E` | 79 | Push the current frame, publish its depth and pointer, then transform the copied frame |
| `1004C070..1004C08E` | 31 | Decrement the depth word, reload it as signed, and publish the resulting frame pointer |
| `1004C170..1004C2CA` | 347 | Transform frame matrices, origin, and six planes; retain original public argument writes |
| `10057F30..10057FC4` | 149 | Multiply 3-by-3 matrices, using temporary storage for exact input/output aliases |

Three instruction bodies retain 575 native bytes with complete named relocation checks. The 31-byte pop function uses readable C++.
Its unsigned 64-bit return preserves the native EDX frame pointer and EAX signed-offset bits. Thirteen original call or tail sites establish the volatile-register boundary.
Those sites reload ECX or flags before use, return, or call the ordinary zero-argument `glPopMatrix` interface. No OpenGL function runs in these checks.

Private Debug and Release checks each pass 66,988 groups with 11 actual source origins and 12 masked x87 control settings.
The checks compare actual reconstructed functions with complete native instruction references. They cover all 65,536 pop depth values.
They also cover exact and partial matrix aliases, negative frame indices, public argument writes, and a first-plane write that changes the actual global manager pointer.

The remaining plane writes must use the new manager. Actual plane, vector, normalization, and constant providers compose with the new functions.
Imports pass the allowlist gate before each reconstructed fixture runs. Original game code never runs.

The fixture provides explicit manager backing and the unowned minimum-near scalar. Extra backing permits wrapped and negative-index checks without claiming native allocation or fault equivalence.
The manager pointer `1017A914` and scalar `10065568` remain genuine unowned views. No new table or manager extent is inferred.

Three unrecovered producers, `1004C650/111B`, `1004C6C0/111B`, and `1004C730/103B`, each reserve a native `186Ch` stack frame.
They publish a temporary manager, call the unrecovered `1004D440/9288B`, and clear the global pointer afterward. This is static frontier evidence, with zero recovered-body credit.
The frame size does not prove a persistent heap owner or a complete vtable owner.

Qualification uses the ordinary Win32 ABI with DF clear and masked x87 exceptions. Added private-frame aliases, incidental volatile registers, and fault-stack identity remain unqualified.
Full rendering, the large manager consumer, and the whole game remain incomplete. Shared normal checks pass in both configurations.

Evidence and reproducible scripts are in `.local/graphics/renderer-frustum-stack-v1`.
Normal commands: `python .local/graphics/renderer-frustum-stack-v1/check.py --normal`, then `python .local/graphics/renderer-frustum-stack-v1/audit.py --normal`.

ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¾ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¾ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¾ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¾ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¯ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¾ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¾ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¾ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â»ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¾ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¾ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¾ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¾Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€šÃ‚Â¦ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬ÃƒÂ¢Ã¢â‚¬Å¾Ã‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Â ÃƒÂ¢Ã¢â€šÂ¬Ã¢â€žÂ¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã¢â‚¬Â¦Ãƒâ€šÃ‚Â¡ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¿# Frustum plane publication qualification

Six complete OGL functions add 1,309 native bytes and 421 instructions. No storage receives owner credit.

| Native span | Bytes | Behavior |
| --- | ---: | --- |
| `10004920..100049E0` | 193 | Derive the frustum corner packet, retain the native near-limit predicate, and publish planes through the actual manager |
| `1004BD80..1004C01A` | 667 | Build six planes, transform the view basis and origin, and publish all six transformed planes |
| `1004C090..1004C12E` | 159 | Derive and normalize a plane from three points, then store its signed distance |
| `1004C130..1004C168` | 57 | Transform a plane normal and derive its translated distance |
| `10057EC0..10057F2F` | 112 | Transpose nine matrix words, including the distinct self-alias x87 path |
| `100581A0..10058218` | 121 | Multiply a vector by the transposed matrix, retaining the native self-alias scratch |

All 1,309 emitted bytes match the original instructions after named bindings.
The source retains explicit instructions because the native public words, exposed packets, and extended x87 intermediates are observable.
The wrapper retains its original 32-byte packet.
Its integer branch uses the native x87 status mask, including unordered comparisons.

The builder retains its original 108-byte packet and four saved registers.
It overwrites its original third and fourth public words with floating-point intermediates.
The flag is sampled from its low byte before these writes.
Its upper bytes do not become an invented Boolean.

All six corner-plane calls retain their original adjacent pointers and pending arguments.

The three-point helper retains its 24-byte scratch and original point arguments.
The transposed-vector helper retains its twelve-byte self-alias scratch.
The matrix transpose retains its original first public word as scratch on the self-alias path.
The methods preserve raw EAX results.

They do not invent normalized success values or failure handling.
The static audit follows every native branch, stack join, public-word access, and child cleanup.
The bounded secondary-table word `10065438` names wrapper `10004920`.
This reference does not establish complete table ownership.

The original OGL normalizer `10057E50` reuses canonical Main provider `005F6A70` without an adapter or new body credit.
All 101 bytes match after two constant operands are bound to the canonical Main symbols.
Both original modules have identical constant bits at these operand pairs: `100673BC/006F8B88` and `100653D0/006E97D8`.
The audit checks both current generated normalizer objects and both actual read-only data providers.
The normalizer takes one cdecl pointer word. It reloads ECX from that word and does not consume incoming EAX or EDX.

Existing vector transform `10058100` participates as actual C++ source.
It receives no new body credit.
The composed reference uses its complete original 160-byte body instead of a substitute numeric routine.
The new graph calls the actual source provider.

The comparison checks resulting storage, raw returns, and FP state.
The builder overwrites its volatile integer results before later use.
No new hidden-register convention is assumed.

Private Debug and Release checks pass 8,640 groups through eight actual source origins per configuration.
Each of the six functions receives 1,440 groups.
These groups cover twelve x87 precision/rounding controls and four full flag words.
Ten floating-point patterns include signed zero, denormals, infinities, quiet NaNs, and signaling NaNs.

Cases cover separate buffers, self-aliases, partial overlaps, plane-output aliases, and a matrix source inside the manager's plane storage.
The checks compare complete manager and view buffers, original public words, input/output arrays, full EAX, FP status, and control words.
The DLL import gate runs before execution and pins the exact executable.
No host math or controlled numeric provider replaces this graph.

Manager pointer `1017A914` and near-limit scalar `10065568` remain genuine undefined production views.
Their fixture storage and exact scalar input do not become recovered owners.
Manager construction and lifetime remain open.
The source does not infer a complete manager extent from the fields used here.

The existing C++ vector provider's added private-frame aliases and trap/fault-stack identity remain unqualified.
The checks use the ordinary Win32 ABI, a clear direction flag, and masked x87 exceptions.
They do not establish a rendering backend or full-game linkage.
Original executables did not run.

Normal Debug and Release each pass 8,640 groups through eight exact current archive origins.
The complete native bytes, bindings, frame ledgers, and canonical math-provider proofs pass.

Commands: `python .local/graphics/renderer-frustum-planes-v1/check.py --normal`, then `python .local/graphics/renderer-frustum-planes-v1/audit.py --normal`.
New bulk fixture outputs use local D: storage through workspace junctions. Existing sealed evidence remains unchanged.
# Perspective matrix capture and region qualification

Three complete renderer methods add 910 native bytes and 264 instructions. No data receives owner credit.

| Native span | Bytes | Behavior |
| --- | ---: | --- |
| `10004750..100047F1` | 162 | Capture projection and modelview matrices, multiply them, then publish the transposed result |
| `100048B0..1000491F` | 112 | Clear clipping and restore the current projection through sampled OpenGL calls |
| `10004B00..10004D7B` | 636 | Intersect the requested viewport and bounds, adjust the frustum, and restore the clipped viewport |

All 910 native bytes match the emitted instructions after named provider and IAT bindings.
The methods retain their native instructions because their stack words and x87 operations form observable contracts.
The intersection keeps signed comparisons, wrapping additions, partial native state, and full EAX success or failure results.
It rewrites original public argument words as scratch. It does not add rollback or normalize invalid ranges.

For matrix capture, S names the original entry stack pointer.
Five adjacent 64-byte areas start at S-0x140, S-0x100, S-0xC0, S-0x80, and S-0x40.
Both `glGetFloatv` calls publish S-0x140.
The output pointer is read from S+4 after these calls.

The fixture changes that original public word during the API callback and checks the redirected output.
The getter IAT is captured once before both calls.
Matrix multiplication, floating transfers, raw transfer, and transpose use actual canonical source.

The intersection retains twenty scratch bytes at S-0x14 through S-1 and its eight public words at S+4 through S+0x20.
Its two rectangle callbacks use the actual primary-interface method `10004AD0`.
The existing frustum method `100043C0` retains its original pending float words and x87 widths.
The final stores and second rectangle call retain native ordering. Early rejection returns zero without an invented update.
The reset method captures the matrix-mode IAT before the first callback and retains that target for the final callback.

The installed secondary-table words at `1006542C`, `10065448`, and `10065458` identify these three methods.
The primary-table word `10065480` identifies the actual rectangle method.
These bounded references do not establish complete table ownership. All borrowed interface tables remain genuine undefined views.
The adjacent method `10004920` still needs genuine provider `1004BD80`; neither receives recovery credit here.

Private Debug and Release checks pass 3,024 groups through eight actual source origins per configuration.
The checks cover twelve x87 precision/rounding controls, twelve intersection arrangements, nine raw floating-point patterns, and callback mutations.
The floating-point patterns include signed zero, denormals, infinities, quiet NaNs, and signaling NaNs.
The comparison checks raw object words, output arrays, original public words, full EAX, FP status, control words, and API traces.

The reference uses the complete original instruction graph with named actual children.
Both executable imports pass the DLL gate before execution.
Receipts pin the exact executable bytes.

OpenGL calls use explicit controlled fixture leaves.
No real OpenGL context or display changes occur.
Supplied matrix responses are API inputs, not a recovered rendering backend.
These receipts do not establish rendered-image equivalence or whole-game linkage.

Default Win32 ABI with a clear direction flag is required.
Added private callee-frame aliases and hardware fault-stack identity remain unqualified.
Original executables did not run.

Normal Debug and Release each pass the same 3,024 groups through eight exact current archive origins.
The full native byte, binding, and frame audits pass. Controlled OpenGL boundaries remain unchanged.

Normal commands: `python .local/graphics/renderer-perspective-region-v1/check.py --normal`, then `python .local/graphics/renderer-perspective-region-v1/audit.py --normal`.

# Perspective apply qualification

Six complete renderer functions add 1,777 native bytes and 581 instructions.
One complete writable string adds 65 owner bytes.

| Native span | Bytes | Behavior |
| --- | ---: | --- |
| `10004430..1000474A` | 795 | Apply viewport, projection, orientation, view matrices, and optional clipping |
| `10004800..100048A3` | 164 | Apply clipping, then capture and publish the two original public words |
| `100591C7..100593DF` | 537 | Multiply two matrices with native extended x87 intermediates |
| `10058B60..10058BC6` | 103 | Transfer sixteen floats through ordered FLD/FSTP operations |
| `10058D50..10058DB6` | 103 | Transfer sixteen raw words in forward order |
| `10058DC0..10058E0A` | 75 | Transpose the matrix with the native x87 swaps |

Five bodies retain all 1,674 native bytes after named code and data bindings.
Their assembly retains x87 widths, exception effects, pending words, and published stack addresses.
Retained decompiler output describes some x87 transfers as raw assignments. Fresh native instructions show the required floating-point operations.
The raw transfer uses readable C++ for 103 native bytes. It captures the source once and retains ordered volatile reads and writes.

Let S name the original apply entry stack pointer. Let F equal `align_down(S-4,8)-0x148`.
The saved-register area starts at F-16. Five adjacent 64-byte matrix areas start at F+8, F+0x48, F+0x88, F+0xC8, and F+0x108.
Both `glGetFloatv` calls publish F+8. The fixture checks this numeric address for both valid entry alignments.

The static audit follows every native branch and stack join at both alignments.
The optional clip call retains its two public words until all OpenGL calls finish.
The matrix-mode and rotation callbacks retain their native sampling phases, including callback-driven IAT replacement.

Two bounded secondary-table words identify the actual virtual paths: `1006540C` names apply and `10065444` names clip.
These references do not prove complete table ownership. The existing unsized interface views remain undefined.
The existing frustum, zoom, drawable, error-consumer, and constant providers participate as actual source.
Three previously unowned projection scalar views remain explicit fixture inputs. They receive no owner credit.

The raw-copy audit finds nine direct native callers.
Four call transpose after restoring ECX. Two replace ECX and EDX or overwrite their results.
The other callers return or update their own state without consuming the changed volatile registers.

EAX remains the destination pointer. The fixture checks forward and backward overlap, floating-point bit patterns, and a public source-word alias.
Private-frame aliases, incidental volatile-register identity, and fault-stack identity of the readable copy remain unqualified.

The writable camera path at `1006A360..1006A3A0` is a complete terminated 65-byte string.
Its single executable reference occurs in apply. Seven following zero bytes receive no credit.
An independently referenced duplicate starts at `1006A3A8`. It receives no owner credit here.
The source alias search and immutable baseline archives contain no competing owner or payload.

Private Debug and Release checks pass 9,421 groups through twelve actual source origins per configuration.
These groups include 6,912 full apply comparisons, 1,980 unary matrix cases, 528 multiply cases, and one public-word alias case.
They cover all twelve x87 precision/rounding controls. The comparison uses complete native instruction references, object bytes, API packets, FP status, and control words.
The API trace includes late object-field mutations, optional clipping, raw error results, cached projection paths, and sampled IAT replacement.

Each executable passes the DLL import gate before execution. The receipt pins the exact executed executable.

All OpenGL imports point to explicit controlled fixture leaves. No real display or OpenGL context changes occur.
The supplied matrix responses are API inputs. They are not a recovered rendering backend.

This packet qualifies the complete source bodies and these bounded component contracts. It does not establish rendered-image equivalence or final game linkage.
Original executables did not run.
Normal Debug and Release checks pass 9,421 groups through twelve current archive origins.
Complete native and emitted audits pass against both finished archives.

Commands: `python .local/graphics/renderer-perspective-apply-v1/check.py --normal`, then `python .local/graphics/renderer-perspective-apply-v1/audit.py --normal`.

# Graphics recovery

## Perspective projection state and numeric zoom

Six complete OGL bodies add 308 native bytes and 74 instructions. No new storage receives owner credit.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| `10004D80` | 20 | Capture the original field-of-view word, invalidate the cached frustum, then publish the raw word |
| `10004DA0` | 93 | Compute the signed-width zoom, retain extended ST0 after a rounded field store, and conditionally apply renderer scaling |
| `10004E30` | 20 | Capture the original aspect word before invalidation and publication |
| `10004E50` | 30 | Capture both range words before invalidation and their ordered stores |
| `10004E70` | 115 | Publish six live frustum words, reuse the third and fourth public words, and derive field of view with FPATAN |
| `10005A10` | 30 | Capture both offsets, publish them, then invalidate the cached frustum |

The five native primary-table words at `10065484..10065494` name these writers. These bounded words do not prove the complete table extent. Actual apply method `10004430` calls the zoom function at `100044D2` and `100044E1` with low-byte flags zero and one. It stores their ST0 results separately. The complete apply method is recovered in the qualification section above.

The two numeric bodies preserve all 208 native bytes after named bindings. Zoom retains its signed width spill at original S-4 and reads the flag from its original public word. Its FST writes the rounded field without popping ST0. The later branch uses the earlier flag test even if that field overlaps the public flag. The explicit-frustum method retains all read/store epochs and the original third/fourth scratch words. FPTAN and FPATAN remain native CPU operations; no host math routine replaces them.

The four raw-word writers use readable C++ for 100 native bytes. They preserve full EAX results, input captures, byte invalidation, and ordered field stores. Offset invalidation follows both stores. Range invalidation precedes them. Public arguments remain in their original stack words.

Private Debug and Release checks pass 104,678 groups through four actual origins per configuration. Numeric cases cover all 12 x87 precision/rounding controls and compare raw ten-byte ST0, rounded fields, public scratch, status, and control words. Writer cases check raw input bits, full EAX, and output aliases confined to original public words and caller buffers. A null global renderer remains valid on the flag path that skips its use.

The existing half constant and renderer-interface owner participate as actual source. Words `100653F0`, `1006556C`, and `10065570` remain genuine unowned production views. Their exact native initial bits are fixture inputs; they are not new providers or owners. Normal Debug and Release library checks now pass the same 104,678 groups through four actual origins per configuration. The audit checks all four current archive members and six unique, image-specific provider symbols. All three production files retain their frozen hashes. These receipts qualify the bounded projection contracts; the rendering backend remains unqualified, and the full game remains unlinked.

The full apply method and its matrix helpers are recovered in the qualification section above. The older projection fixture does not execute them. Private helper-frame aliases, incidental registers, flags, and fault-stack identity of readable writers remain unqualified. Original executables did not run.

Evidence and reproduction scripts are in `.local/graphics/renderer-perspective-projection-v1`.

## Perspective-view factory and geometry setup

Six complete bodies add 739 native bytes and 220 instructions. Graphics now contains 1,026 bodies: 664 OGL and 362 Main. No new storage receives owner credit.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| OGL `10004200` | 434 | Allocate and initialize the perspective view, derive its frustum, and publish the live output |
| `100043C0` | 112 | Compute the six frustum fields with the original x87 stack and public scratch word |
| `100049F0` | 79 | Scale three live angles and call the actual rotation builder with the original pending words |
| `10004AD0` | 37 | Capture rectangle inputs, publish both horizontal fields, then read the current height |
| `10058A70` | 57 | Write the ordered 16-word identity matrix and return its address |
| Main `005D4010` | 20 | Dispatch the output pointer through actual renderer slot `94h` and retain full EAX |

The factory retains its allocation output at original entry S-8. The actual RTS allocator receives its public packet at S-24 and its operation packet at S-56. Both allocator failure and successful null output skip initialization. Final publication reads the current original output argument. Public-output aliases and callback replacement therefore retain native behavior.

The factory, frustum, orientation, and Main dispatcher retain 645 exact native bytes after named bindings. Native stack and x87 operations remain explicit where arguments become scratch or pending packets. Identity and rectangle setup use readable C++ for the remaining 94 bytes. The rectangle reads height after both horizontal stores, so an output that overlaps its public height retains the native result.

The actual native table word at `10065A8C` names the factory. Table installations retain existing base owner `10065550`, existing borrowed view `100654A8`, and genuine views `10065510`, `10065468`, and `10065400`. These views have no invented storage. The angle scale at `100653F4` also remains unowned. Its native initial bits are evidence, not an owner claim.

Private Debug and Release checks pass 11,142 groups through 13 actual origins and all 12 x87 precision/rounding controls. Actual allocation, memory-operation, default predicates, state, rotation, and existing scalar owners participate. A complete native instruction reference checks factory failures, full allocation status, public-output aliases, callback replacement, geometry fields, raw rectangle results, and original public words. Additional cases compose the actual Main caller. The native and emitted audit reaches all 220 instructions and checks every named binding.

Borrowed, nonexecuted table identities and the unowned angle scale are explicit fixture inputs. They are not production providers. `GlobalAlloc` and unentered alternate memory services remain controlled leaves. Later virtual methods, complete table extents, destruction, and full rendering integration remain open. Private helper-frame aliases, incidental registers, flags, and fault-stack identity of the readable bodies remain unqualified. Original executables did not run.

Normal Debug and Release library checks now pass the same 11,142 groups through 13 actual origins per configuration. The audit checks all 13 current archive members and the six unique, image-specific provider symbols. The five production files retain their frozen hashes. Shared validation covers these bounded factory and geometry contracts; later virtual methods and full game linkage remain open.

Evidence and reproduction scripts are in `.local/graphics/renderer-perspective-view-v1`.

## Conditional window minimization

One complete OGL body adds 98 native bytes and 33 instructions. Graphics now contains 1,020 bodies: 659 OGL and 361 Main. No new storage receives owner credit.

`10014879..100148DA` implements the actual window-state transition behind renderer slot `184h`. Existing Main callers `005D3350` and `005D3370` pass zero and one. A nonzero low input byte returns that byte in full EAX. A zero low byte permits minimization only when receiver+7C is nonzero.

The method samples actual slot `210h`, whose native target is existing getter `10015760`. Existing `1000A820` then reads the captured drawable's window at offset eight. A null drawable or window returns zero. Otherwise, the method samples native `ShowWindow` import `100652C8`, passes command six, and returns its full result.

The readable body retains the full original public input word. It captures the drawable and window before each later call. Neither native helper publishes local or formal addresses. The native 12-byte local frame remains private; added helper-frame aliases, incidental registers, flags, and fault-stack identity remain unqualified.

Private Debug and Release checks pass 110,916 groups through four actual origins per configuration. A complete native instruction reference checks input-byte masks, receiver flags, null stages, callback mutations, raw EAX, and public-word retention. Additional cases compose both existing Main callers and both actual drawable getters. `ShowWindow` remains an explicit controlled IAT leaf; the fixture does not change host windows.

The audit reaches all 33 native instructions and checks the full 98-byte reference and its two named bindings. It checks unchanged selected canonical ranges and both immutable baseline archives. Normal archive checks await the common build. Complete renderer tables, storage ownership, and the rendering backend remain open. Original executables did not run.

Evidence and reproduction scripts are in `.local/graphics/renderer-window-minimize-v1`.

## Texture dimensions and selected quantum

Four complete bodies add 522 native bytes and 150 instructions. Graphics now contains 1,019 bodies: 658 OGL and 361 Main. No new storage receives owner credit.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| OGL `100152DC` | 323 | Clamp the original width and height words, scan each live word, and bound the selected quantum |
| OGL `1001541F` | 154 | Clamp the original request against both dimensions and select its highest set bit |
| Main `005D5160` | 25 | Forward both arguments through actual renderer slot `1C8h` |
| Main `005D5180` | 20 | Forward the request through actual renderer slot `1CCh` |

Both readable OGL bodies retain the original public parameter words and ordered volatile accesses. Each scan reads its public word again on every iteration. The height scan follows width publication. Each selected-quantum comparison reads the current fields again.

The dimension method returns the receiver in full EAX. The quantum method returns the receiver for a nonzero scan. Its zero fallback stores 64 and returns EAX equal to one. Actual Main caller `004421CB` retains the high return bytes through `MOV AL` and `PUSH EAX`. The forwarding methods preserve the full result.

Fresh native table words `10065BC0` and `10065BC4` name these methods. These two words do not prove an enclosing table extent. Fields at receiver+6DA, +6DE, and +6E2 reuse actual renderer storage. No new renderer owner or backend receives credit.

Private Debug and Release checks pass 98,772 groups through two actual origins per configuration. A complete native instruction reference checks unsigned boundaries, original public homes, full object bytes, and raw EAX. Actual Main-to-OGL composition also passes. The emitted Main bodies match all 45 native bytes after their named global binding. The 477 OGL bytes use readable C++ with reviewed branches and original parameter homes.

Private helper-frame aliases, incidental registers, flags, and fault-stack identity remain unqualified. Renderer initialization, complete table ownership, the rendering backend, and full game integration remain open. Original executables did not run. Normal archive checks await the common build.

Evidence: `.local/graphics/renderer-texture-dimensions-v1` retains immutable baseline archives, four full native spans, emitted checks, and fixture receipts.

## ConvexRegion factory, methods, and allocator frame

Eight complete bodies add 346 native bytes and 100 instructions: seven OGL bodies and one Main caller. Graphics now contains 1,015 bodies: 656 OGL and 359 Main. Four owners add 115 bytes.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| Main `005D4460` | 20 | Forward the output pointer through actual renderer slot `90h` and return full EAX |
| OGL `100143D0` | 106 | Allocate and construct ConvexRegion; publish the output only after success |
| `100159E0` | 67 | Initialize the original fields and install both interfaces |
| `10015A30` | 10 | Store the full flags word |
| `10015A40` | 12 | Copy the packed color and retain the captured pointer return |
| `10015A50` | 40 | Convert four live float arguments into indexed double fields |
| `10015A80` | 33 | Capture two words, store the first, then read the third public word |
| `10015AB0` | 58 | Destroy through the secondary interface and read the deletion flag after the base store |

Seven native scaffolds match 279 original bytes after checked bindings. They retain the factory locals, five allocation words, original setter input homes, and deleting/free packets. The readable constructor retains twelve ordered volatile stores. It leaves all other allocation bytes untouched and returns the original object. Its sole native caller overwrites volatile registers and flags before use. Private helper frames and fault-stack identity remain outside that constructor qualification.

The complete secondary table at `10065F18` has three slots. The primary table at `10065F24` has six slots. Both are independently installed and restored. An independently referenced float at `10065F3C` ends the primary table. All nine entries bind actual new or existing providers. Two distinct writable strings at `10070EA8` and `10070EEC` contain 66 and 13 bytes. The audit excludes their two and seven alignment bytes. It checks native payloads, storage protection, and existing COFF owners for overlap.

The connected allocator correction adds no body or owner credit. Existing `10001000` contains 29 native bytes and eleven instructions. Its previous generated frame moved the published RTS memory argument packet by eight bytes. The corrected scaffold keeps factory size home `S-44` and actual memory formal `P=S-56`. Old saved objects fail the real-dispatcher probe with a twenty-byte delta. Both corrected configurations pass the native twelve-byte delta and complete byte/binding check.

Private Debug and Release checks pass 4,634 groups each, using fifteen actual source origins and twelve masked x87 settings. They compose Main, factory, both tables, actual reference counting, lifetime, memory bridges, allocator operations, defaults, and data. The checks cover allocation failure, raw status masks, public output aliases, late output reloads, live descriptor arguments, wrapping indices, float exceptions, and callback global replacement.

The constructor can reuse discarded allocator argument storage. No actual composed allocator retains those dead parameter addresses. The fixture observes live words and valid public outputs, rather than unused stack contents after their call lifetime. GlobalAlloc, GlobalFree, custom dispatch, and unreachable custom-heap services remain explicit controlled lower boundaries. No original image or real heap service runs.

The actual renderer table word `10065A88` binds slot `90h` to `100143D0`. The enclosing renderer table remains unowned. This packet does not establish a complete renderer, TLS runtime, or RTS heap. Earlier exception and filesystem limits remain unchanged.

Evidence is in `.local/graphics/renderer-convex-region-v1`. Private and normal Debug and Release checks pass 4,634 groups per configuration. All fifteen current archive origins, nine table targets, owners, and corrected allocator pass the audits. Independent static review passes with 76 private pins and 78 normal pins. The allocator regression remains a passing private proof; unchanged fixtures were not repeated for metadata updates.

## Renderer pow error graph and real TLS errno

Eleven complete OGL bodies add 1,861 native bytes and 713 instructions. Graphics now contains 1,007 bodies: 649 OGL and 358 Main. Three writable scalar owners add 24 bytes.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| `10061B80` | 208 | Dispatch pow records through native control masks, errno, and matherr rules |
| `1005D4AC` | 691 | Build the 88-byte exception record and reload callback-mutated public words |
| `1005D75F` | 535 | Apply masked overflow, underflow, denormal, and precision rules |
| `1005D9FE` | 40 | Select the renderer errno value |
| `1005DBEB` | 35 | Merge the x87 control word through its original stack word |
| `100626C7` | 3 | Return the native default matherr result |
| `1005DBCE` | 14 | Read x87 status |
| `1005DBDC` | 15 | Read and clear x87 status |
| `1005DB0D` | 193 | Split a double into mantissa and exponent with native public-word updates |
| `1005DC0E` | 86 | Produce the native x87 exception flags |
| `1005DA8A` | 41 | Replace the double exponent through its original argument word |

The source retains x87 widths, status flags, pending words, and original public argument addresses. Eight generated spans match 442 native bytes after checked bindings. Two spans contain three commutative register TEST encodings. The 193-byte decomposition span uses a shorter encoding of the same 16-bit AND immediate. The audit checks all affected branch displacements. These three equivalent spans contain 1,419 native bytes. All eleven instruction references match the full 1,861 original bytes after checked bindings.

The writable owners are the ten-byte values at `10072CB8` and `10072CC4`, plus the four-byte selector at `100750A8`. The audit excludes alignment bytes. Independent next references establish their boundaries. Maximum value `10072CA0` remains a genuine eight-byte view. Its enclosing storage boundary is unproved, so the fixture supplies that view without owner credit. Fast mode `1017A978` also remains unowned.

Both private configurations pass 76,680 groups across twelve masked x87 control settings, using twenty actual source origins. The graph composes all fourteen prior pow bodies, these eleven error bodies, actual gamma consumers, and actual renderer errno. Real Win32 TLS supplies an existing 74-byte renderer record. LastError is preserved. Lazy TLS allocation, its table, and fatal services remain unexecuted lower boundaries.

Each mode has 18,816 numeric pow groups and 1,536 gamma groups with zero controlled RaiseException hits. All original 28-by-28 numeric inputs remain. The old grid varied three controlled dispatcher policies; this grid varies two actual selector values, zero and native `0x2694`. Another 35,640 dispatcher groups cover all three exception callback policies. Classification adds 336 groups.

The exception fixture uses a controlled `RaiseException` import cell. It checks the complete 88-byte record, native first formal word, original third public word, result redirection, status, control, errno, and LastError. It does not qualify real Windows exception dispatch or unmasked hardware faults. Device APIs remain controlled and do not change the host display.

Evidence and commands are in `.local/graphics/renderer-pow-errors-v1`. Private return addresses, incidental saved x87 instruction pointers, arbitrary private-frame aliases, and fault-stack identity remain unqualified. Earlier RTS filesystem limits remain unchanged. This graph does not establish a complete renderer or CRT runtime.

Private and normal Debug and Release checks pass 76,680 groups per configuration. Native/emitted audits pass for all twenty current archive members. The eleven new function definitions are unique. Independent static review passes for private and normal objects, with 103 current pins per receipt.

## Renderer pow kernel and actual gamma math

Fourteen complete OGL bodies add 1,536 native bytes and 553 instructions. Graphics now contains 996 bodies: 638 OGL bodies and 358 Main bodies. Fourteen scalar owners add 112 bytes.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| `10059662` | 467 | Apply the original x87 pow decision tree and error routes |
| `10059835` | 40 | Classify the original exponent's integer parity in CL |
| `1005B3D0` | 23 | Capture the second argument and enter the shared error frame |
| `1005B3E7` | 60 | Publish the error record and original control-word pointer |
| `1005B430` | 21 | Apply the original fractional exponent and scaling sequence |
| `1005B445` | 23 | Set temporary precision through the original stack word |
| `1005B475` | 67 | Load finite, infinite, and NaN inputs with native flags |
| `1005B4CE` | 13 | Restore the original control word and remove its saved slot |
| `1005B519` | 163 | Check the result range, scale extreme results, and route errors |
| `1005B5BC` | 304 | Handle infinite arguments and preserve public exponent writes |
| `1005B6EC` | 101 | Classify special-case exponent parity |
| `1005DA78` | 18 | Round through the original QWORD local |
| `1005DAB3` | 90 | Classify infinite and NaN bit patterns |
| `10061C50` | 146 | Return the original floating-point class mask |

The source retains explicit x87 instructions and named module bindings. These intrinsic entries share ST0, integer flags, CL, and existing caller frames. Ordinary C++ calls cannot express those contracts. The existing 25-byte pow entry and 39-byte truncation provider remain canonical. Neither Main math state nor host pow replaces the renderer implementation.

All fourteen instruction references match their full native spans. Twelve generated spans match 1,046 bytes exactly after checked bindings. The 467-byte kernel has two compiler-commuted register TEST instructions. Both forms compute the same AND value and defined flags. They write no register and access no memory. The 23-byte binary error entry uses a longer generated jump to the shared entry plus nine. Its unchanged prefix, relocation addend, shared prefix, flags, registers, and stack effects are checked separately. These two equivalence proofs do not count as byte-exact spans.

The kernel retains the original pow packet, precision word, special-case arguments, and FSAVE/FRSTOR buffer. The error frame publishes its original record and control-word pointer. The special helper retains its original public exponent overwrites. Tests check raw eighty-bit results, the existing live ST0 value, status and control words, original argument words, and error-record contents.

Seven read-only QWORD owners cover `100674B4`, `100674BC`, `100674C4`, `100674CC`, `100674D4`, `100674DC`, and `100674E8`. Seven writable owners cover the half value at `100724C0`, the complete `pow` string at `100724C8`, ten-byte values at `10072810` and `10072870`, and QWORDs at `10072C90`, `10072C98`, and `10072CB0`. Native typed references, initialized payloads, and independent neighboring objects establish the spans. The next ten-byte values begin exactly at `1007281A` and `1007287A`. Four alignment bytes before `100674E8` receive no credit. COFF payloads and read/write protection match the image. The existing-object overlap scan finds no conflicting owner.

Normal Debug and Release checks pass 61,392 groups per configuration against exact current archive members. The checks cover twelve masked x87 control settings. Thirteen actual source origins supply the pow graph, gamma builder, display query, truncation, and scalar data. No original image executes. Device APIs use explicit controlled import cells and cause no host display changes.

The fast-mode word at `1017A978` remains an unowned view. Its initial PE zero-fill is evidence of the loaded word, not a complete startup contract. The fixture tests explicit mode inputs zero and one. With mode zero, 14,412 pow cases and 1,440 gamma cases never reach a controlled error dispatcher. Another 13,812 pow cases and 864 gamma cases reach that boundary. With mode one, 28,224 pow cases and 2,304 gamma cases complete without dispatcher calls. The remaining 336 groups check classification. Cases with dispatcher calls do not qualify the native error-handled numeric result.

The preceding kernel packet used a controlled renderer dispatcher at `10061B80`. The error-graph section above now recovers that dispatcher and its module-specific helpers. Its actual masked numeric composition replaces that earlier boundary within the stated TLS and controlled exception-API scope.

Evidence is in `.local/graphics/renderer-pow-kernel-v1`. Immutable baseline copies preserve the previous archives and reused objects. The packet supplies a four-file CMake fragment. Shared normal validation remains pending. Independent static review checks every native instruction, generated branch, binding, scalar payload, and protected-storage flag.

Private return-code addresses, saved x87 instruction pointers, arbitrary callback stack inspection, unmasked faults, and fault-stack identity remain unqualified. The complete renderer CRT error runtime and actual loaded startup mode remain unqualified. Prior RTS IO limits remain unchanged.


## Gamma ramp, brightness, and Main display controls

Ten complete bodies add 477 native bytes and 107 instructions. Graphics now contains 982 bodies: 624 OGL bodies and 358 Main bodies. Three read-only scalar owners add sixteen bytes.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| OGL `1001497B` | 346 | Build all three gamma-ramp planes and submit the ramp |
| OGL `100157E0` | 4 | Return the raw gamma value in ST0 |
| OGL `100157F0` | 15 | Store the original gamma word and apply the ramp |
| OGL `10015800` | 4 | Return the raw brightness value in ST0 |
| OGL `10015810` | 15 | Store the original brightness word and apply the ramp |
| OGL `10059640` | 25 | Stage the original pow packet and call its module kernel |
| Main `005D4F10` | 20 | Dispatch the gamma setter through slot 168 |
| Main `005D4F30` | 14 | Tail-call the gamma getter through slot 164 |
| Main `005D4F40` | 20 | Dispatch the brightness setter through slot 170 |
| Main `005D4F60` | 14 | Tail-call the brightness getter through slot 16C |

The four actual renderer cells target the recovered getters and setters. Existing gamma query, capture, restoration, and truncation providers remain canonical. The table extent remains unproved.

Let S be the ramp builder's entry ESP. Its original `61C`-byte frame starts at P, which equals S minus `620` hexadecimal bytes. The published 1536-byte ramp starts at P plus `14`. The reciprocal, current value, converted word, loop index, receiver, and device context retain their native slots. Each plane store reloads the current index and converted word. The final two API arguments also retain their native positions.

Readable phase helpers return before each native child call. Their argument and return words remain below P minus `20` hexadecimal bytes. The pow entry stays at P minus four. Its sixteen-byte packet and kernel-entry position remain native. The actual truncation call also retains its original output and control-word positions. No live helper frame crosses either child call.

All seventeen x87 operations retain their native order and operand widths. The initial reciprocal rounds to DWORD storage. The power input uses the native non-popping DWORD store before the exponent load. The lower and upper clamps retain their distinct status-word tests. Brightness is read after the power call. Only AX supplies each converted ramp word. The API result remains a full DWORD.

The exact scalar owners are `100653D4` (four bytes), `10065F3C` (four bytes), and `10065F40` (eight bytes). Typed references and independently used neighbors establish each boundary. Their payloads and read-only COFF sections match the original image. The eight-byte multiplier retains eight-byte alignment. No padding receives credit. The existing-object overlap scan finds no conflicting owner.

Private and normal Debug and Release checks pass 22,208 groups each across twelve masked x87 precision and rounding settings. Seven actual source objects supply the new graph, scalar data, truncation, and existing display methods. All ten reconstructed instruction references match their full 477 native bytes after checked bindings. Nine new emitted spans match 131 bytes. Tests compare raw getter results, status words, power packets, complete ramps, public-word changes, and full API results. Neither original image executes.

The pow section above now recovers kernel `10059662` and its bounded support graph. This earlier packet uses a controlled kernel to record the wrapper packet and return explicit test words. Those earlier tests alone do not establish native numeric gamma results. Main pow has distinct control, error, and helper bindings. Neither packet substitutes Main or host math.

All three device APIs use explicit controlled import cells in the fixture. No host device context or display ramp changes. Existing query, capture, and restoration methods compose at their ordinary API contracts. These API contracts do not retain the ramp pointers after return. Arbitrary callback stack inspection, added helper-frame aliases, incidental registers, and fault-stack identity remain unqualified. Unmasked floating-point faults remain unqualified. Prior RTS IO limits remain unchanged.

Evidence is in `.local/graphics/renderer-gamma-control-v1`. Immutable baseline copies preserve previous archives, provider objects, and documentation. Root integrated the three-file CMake fragment. Shared normal builds, emitted audits, and independent review pass. All seven consumed objects match their current archive members in both configurations. Each new function has one archive definition. This batch does not establish a complete renderer, pow engine, or display component.


## Texture-budget scale, queries, and Main dispatch

Seven complete bodies add 286 native bytes and 73 instructions. Graphics now contains 972 bodies: 618 OGL bodies and 354 Main bodies. Four scalar owners add 32 bytes.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| Main `005D34D0` | 25 | Copy the original double words to renderer slot B0 |
| Main `005D34F0` | 14 | Tail-call the raw scale getter at slot B4 |
| Main `005D3500` | 14 | Tail-call the virtual query at slot B8 |
| OGL `1001A420` | 155 | Store the scale and select the original or scaled texture budget |
| OGL `1001A4C0` | 58 | Apply the native scale bounds and return raw ST0 |
| OGL `1001A500` | 9 | Call the current receiver's slot B4 without rounding ST0 |
| OGL `1001A510` | 11 | Return the selected budget shifted right by ten bits |

The four actual renderer cells match those providers. Main caller `004420A9` reaches the setter. Texture-cache code at `10035F80` reads the same selected-budget view. The renderer table remains unsized. This packet does not recover the enclosing cache consumer or configuration owner.

The setter retains its original public double and eight-byte integer packet. It captures both input words before its first global store. The native write order is low word, selected-total pointer, then high word. Later comparisons reload the original public input. Three distinct status-word tests retain their native parity and unordered behavior. The stored double remains unchanged when the budget selection falls back to the total.

The scaling path converts the unsigned budget through a zero-extended QWORD. It multiplies in x87 extended precision, then calls the actual 39-byte truncation provider. The low result DWORD receives the native unsigned eight-MiB floor. The scaled word is written before its pointer is selected. Native precision and rounding quirks remain intact, including large-budget rounding beyond a DWORD.

The getter retains signed zero, NaN behavior, and its raw ST0 result. Both Main tails and the OGL virtual query preserve extended results from the actual callback contract. Five new emitted spans match 120 native bytes after verified bindings. The seven reconstructed instruction-reference functions match all 286 native bytes. The canonical truncation provider matches its complete native span.

Three read-only owners contain the exact doubles zero (`10065720`), one (`10065728`), and minus one (`10066160`). A separate writable owner at `10071008` contains the original minus-one scale. Typed references, initialized payloads, neighboring objects, and COFF storage flags establish these four eight-byte spans. The writable owner retains eight-byte alignment. Twelve adjacent alignment bytes receive no credit. The existing-object overlap scan finds no conflicting owner.

The budget words at `10079F10`, `10079F14`, and `10079F18` remain genuine unsized views. Their proximity to the unresolved configuration region does not prove a storage boundary. The fixture supplies these views; this batch defines no production storage for them.

Private and normal Debug and Release checks pass 7,872 groups each across twelve masked x87 precision and rounding settings. Four actual source objects provide the new graph and canonical truncation provider. Cases include the sentinel scale, bounds, infinities, quiet and signaling NaNs, subnormal values, and large budgets. Tests compare status words, raw eighty-bit returns, packet contents, selected pointers, and written values. They also preserve an existing live ST0 value through each operation. Main-to-OGL composition and extended callback results pass. Neither original image executes.

Evidence is in `.local/graphics/renderer-texture-budget-v1`. Immutable baseline copies preserve the previous source document, archives, and provider objects. Root integrated the three-file CMake fragment. Shared normal builds, native and emitted audits, and independent review pass. All four consumed objects match their current archive members in both configurations. Each new function has one archive definition.

Qualification excludes aliases into added helper frames, private truncation-frame addresses, and incidental registers outside the exact scaffolds. Unmasked floating-point fault-stack identity remains unqualified. The twelve tested control settings keep exceptions masked. No renderer backend or complete memory component is claimed. Prior RTS IO qualification limits remain unchanged.


## Basic display interface factory and lifetime

Five complete bodies add 188 native bytes and 62 instructions. Graphics now contains 965 bodies: 614 OGL bodies and 351 Main bodies. Two complete tables add 28 bytes.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| Main `005D3580` | 29 | Clear the output and call renderer slot 34; accept status exactly one |
| OGL `10009D50` | 88 | Allocate and publish the twelve-byte interface |
| OGL `1000A7B0` | 6 | Return the full DWORD value one |
| OGL `1000A7C0` | 18 | Return the existing OpenGL label for index zero |
| OGL `1000A7E0` | 47 | Destroy the secondary interface and conditionally free its allocation |

The real renderer cell `10065A2C` targets the factory. No renderer-table extent is inferred. The new primary table at `10065788` contains four slots. The secondary table at `1006577C` contains three slots. The next table at `10065798` is independently installed and already owned by the display-mode implementation. The existing label at `1006E58C` remains canonical. No padding or duplicate string receives credit.

The Main entry writes its pending argument before it clears the pointed output. Its complete 29-byte scaffold matches the native body after one binding. The deleting entry retains its complete 47-byte scaffold, including the late flag-byte test and free-provider register packet. Its two call bindings match the original targets.

The factory captures the original output pointer before it writes either pending allocator word. Its original public home is H. The allocator words remain at H minus sixteen and H minus twelve bytes. The seven-word operation begins at H minus forty-eight bytes. The lowest pending dispatcher word remains at H minus sixty bytes. The helper argument and return stay below that published span.

The factory reuses the actual explicit-home allocator body. It retains the status guard, fresh public-home reload, null guard, five initialization stores, and final captured-output publication. The actual original import cells resolve to RTS allocation and free exports `1000C530` and `1000C5B0`. The existing base tables, base destructor, reference-count methods, memory tails, and label remain unchanged.

Private and normal Debug and Release checks pass 101 groups each using fifteen actual source objects. The fixture composes the allocator, free provider, operation dispatcher, default predicates, state, reference methods, and Main caller. It covers failure results, output aliases, full DWORD statuses, public-home changes, label indices, and flag bytes. A reconstructed factory reference matches all 88 native bytes after five bindings. No original image executes.

The new tables retain all seven native target bindings and read-only storage. The existing-object overlap scan finds no conflicting owner. Shared normal builds and the static peer-review gate pass. All fifteen consumed objects match their current archive members in both configurations. The five new functions each have one archive definition. Evidence and the integrated three-file CMake fragment are in `.local/graphics/renderer-basic-adapter-v1`.

The fixture controls Windows allocation and free services and the dispatcher. Unused heap branches fail explicitly. The fatal purecall body uses a controlled lower diagnostic boundary and does not execute. Added private-helper aliases, arbitrary predicate or dispatcher stack inspection, and native fault-stack identity remain unqualified. This packet does not establish a complete renderer or heap component. Prior RTS IO qualification limits remain unchanged.


## Noise-texture overlay and its Main caller

Two complete bodies add 511 native bytes and 161 instructions. Graphics now contains 960 bodies: 610 OGL bodies and 350 Main bodies. Two scalar owners add 12 bytes.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| Main `005D42B0` | 141 | Adjust the viewport when required, then dispatch renderer slot 88 |
| OGL `100135E0` | 370 | Draw the randomized, rotated noise-texture quad |

The actual renderer cell `10065A80` points to `100135E0`. The constructor installs the table view at `100659F8`. This evidence does not establish the table extent.

The Main entry retains its original 12-byte packet. Its query outputs remain at entry ESP minus four, minus twelve, minus eight, and plus twelve bytes. The last address is the original third public word. The width capture survives the query and both setters. The final call reads the current renderer and public words at their native epochs. Existing bounds, viewport, and viewport-query providers remain canonical.

The OGL entry retains its original 24-byte packet and three pending RNG argument words. The actual RNG updates those words before the original combined cleanup. The first 130 emitted bytes match the native instructions after eight verified bindings. All 31 x87 operations retain their native order and operand widths. The body retains the native cosine, sine, rounded intermediates, and original public-word reuse.

The initial calls disable scissor and blending. The final calls enable both states. Each repeated import target is sampled once, at its native point. The texture name is read after the color call. The first vertex captures the original vertical coordinates. Later vertices retain the native fresh horizontal reads. The existing first-context texture initializer and last-context teardown remain unchanged.

The exact scalar owners are `10065E38` (four bytes, `3ECCCCCD`) and `10065E40` (eight bytes, `401921FB54441C5F`). Native typed references and independently used adjacent doubles establish their boundaries. Four alignment bytes at `10065E3C` receive no credit. The normal-object overlap scan finds no existing owner for either span.

Private and normal Debug and Release checks pass 1,128 groups each, across twelve x87 control settings. Seven actual source objects supply the new bodies, RNG, data, Main setters, and viewport getter. The fixture also composes the actual Main caller with the actual OGL body. Reconstructed instruction references match both full native spans after verified relocations. Controlled GL calls test raw argument words, import replacement, late reads, packet contents, public-word changes, and RNG state. Neither original image executes.

The evidence packet is `.local/graphics/renderer-noise-overlay-v1`. Current libraries and reused objects have immutable baseline snapshots. Shared normal builds pass. All seven consumed objects match their current archive members in both configurations. Each new function has one archive definition. Root integrated the two-file CMake fragment.

Qualification covers the actual fixed renderer cells and scalar GL contracts. It does not cover arbitrary replacement callbacks that inspect private GL stacks. Added helper-frame aliases, incidental registers, and fault-stack identity remain unqualified. The renderer table and Main state views remain unsized. Prior RTS callback and lower-filesystem limits remain unchanged. This batch does not establish a complete renderer backend.


## Renderer configuration and live texture filters

Five complete bodies add 501 native bytes and 148 instructions. Graphics now contains 958 bodies: 609 OGL bodies and 349 Main bodies. This batch adds no state owner.

| Native address | Bytes | Complete behavior |
| --- | ---: | --- |
| Main `005D44A0` | 20 | Apply configuration through renderer slot A8 |
| Main `005D44C0` | 14 | Return configuration through renderer slot AC |
| OGL `1001A380` | 130 | Copy seven words, update masks and refresh changed filters |
| OGL `1001A410` | 6 | Return the actual seven-word configuration view |
| OGL `10036AD0` | 331 | Update filters for the live texture-cache tree |

The setter copies DWORDs forward. It retains the initial packed filter word, then reads the current configuration bytes. The receiver byte store precedes the final filter comparison. The two Main entries preserve their complete native packets and raw results.

The filter retains its original 16-byte packet. The iterator output remains at entry ESP minus eight bytes. The actual leftmost and end providers operate on the real cache views. Tree links are read after GL calls. Texture mip counts and anisotropy flags are also read at their native epochs.

Three x87 operations retain the native order and DWORD widths: load, non-popping store, and comparison. The status-word parity test retains the native unordered behavior. Both GL imports are sampled once, in native order. Their scalar packets carry raw float bits. A Release callback test exposed compiler import reloads; explicit import reads now preserve the captured targets.

Private Debug and Release checks pass 3233 groups each, across twelve x87 control settings. They compose the actual Main entries, OGL bodies, tree providers and existing float owner. Checks cover forward overlap, receiver aliases, NaNs, live mip and flag changes, changed tree links and replaced import cells.

Configuration, mask and cache storage remain genuine unsized views. The two proven renderer cells do not establish a complete table owner. GL services are controlled fixture boundaries. Their private return-stack layout, added helper-frame aliases, fault stacks and incidental registers remain outside the proof. The preceding IO packet retains its separate callback and lower-filesystem limits.

Evidence: `.local/graphics/renderer-configuration-filter-v1`. `native.json` records all complete spans. `audit.py` checks emitted packets, x87 order and width, import bindings and canonical provider provenance. Normal Debug and Release validation passes the same 3233 groups. The five consumed origin objects match their current archive members. Each new provider has one archive definition. The normal emitted-code audit also passes.


## Main-to-RTS file frame corrections

This batch corrects 14 existing functions. It adds no function or state owner. The native spans contain 1532 instruction bytes and 463 instructions.

Main `005CFD14`, `005CFD08` and `005CFD0E` now jump to their existing RTS source providers. Both core and menus aliases retain the incoming public words.

The eight RTS dispatch entries retain their original public words, result slot and five-word request. These entries are `10007EE0`, `10005BF0`, `100062C0`, `10006980`, `100063D0`, `100064C0`, `10007F50` and `10007FC0`. The two open bridges, `10008340` and `10008720`, remain tail jumps.

The complete `10009430` open path retains its original 1060-byte local area and four saved-register words. Its readable body uses explicit native addresses for the callback, allocation output, drive and directory buffer. Nested file dispatch and allocator requests use their original public words and local packets. A 64-byte reserve protects the lowest published word at base minus 52 bytes.

Private Debug and Release checks pass 205 groups each. A second 205-group check composes the actual allocator, operation dispatcher, defaults and state. Its OS allocator remains controlled. The checks cover primary and alternate open, archive creation, failure, retry, captured filenames and live output words. Eight emitted dispatch scaffolds preserve all native operations and bindings. Short internal jumps and zero-displacement address encodings differ only in length.

The first name copy retains its native order: DWORD copy, allocator output-word publication, then final byte copy. A controlled copy-epoch check covers an overlapping source. It does not claim that an original directory callback can replace its return address with text and return.

The unknown failed-load callback remains a scalar service boundary. Its exact entry stack layout is unqualified. Direct filesystem and archive methods remain controlled lower services. This batch does not qualify the complete filesystem, renderer or runtime. Extra private helper frames, fault stacks and incidental registers remain outside the proof.

Evidence: `.local/graphics/renderer-io-home-integration-v1`. `native-ledger.json` records all 14 spans. `source-ledger.json` maps the complete 700-byte open path. Immutable baseline libraries and objects retain the previous proof. Normal Debug and Release checks now pass the same 205 groups in both modes. All six base and ten composed origin objects match their current archive members. The normal audit also passes against both current archives.


The graphics source contains 609 address-associated bodies from `rend_ogl.dll` and 349 address-associated bodies from `NR2003.exe`.
The binary supplies names for some descriptor classes. Other source names describe the observed behavior.
These functions do not provide a complete renderer.

## Complete model drawing parent and connected sound-bank providers

Twenty-four complete Main bodies add 5,344 native bytes and 1,751 instructions. Graphics now contains 953 bodies: 606 renderer bodies and 347 Main bodies.
The full drawing parent contains 3,748 bytes and 1,187 instructions. Its direct calls and published code pointers resolve to these bodies or existing providers.
This source inventory does not claim a linked or fully qualified renderer, filesystem, or runtime.

| Complete native span | Behavior | Bytes |
| --- | --- | ---: |
| `00412050..004120EA` | Query cached banks or request foreground loading | 155 |
| `004120F0..00412238` | Load samples, build banks, and restore the directory | 329 |
| `004EA9F0..004EAA56` | Collect unique matching sample keys | 103 |
| `004EAB20..004EABE5` | Build both bank kinds through the two native key arrays | 198 |
| `004ED1D0..004ED1E5` | Forward holder pitch through the original argument word | 22 |
| `004F03F0..004F040F` | Snapshot the first resource parent | 32 |
| `004F0410..004F042F` | Restore the first resource parent | 32 |
| `004F0430..004F048F` | Read both virtual metrics and five parent words | 96 |
| `004F0490..004F04E8` | Restore parent values and forward both metrics | 89 |
| `004F07E0..004F0804` | Set pitch with native nonpositive and unordered behavior | 37 |
| `004F0920..004F0970` | Set spatial flags and copy both source regions | 81 |
| `004F0AA0..004F0AAC` | Store the complete blend word | 13 |
| `00502480..0050249A` | Test drawing suppression | 27 |
| `0051C2D0..0051C2D5` | Return the existing drawing-state view | 6 |
| `00548A00..00548A72` | Read the selected feature bit and retain the invalid-selector upper EAX bits | 115 |
| `005568B0..005568D1` | Select a listener-source table | 34 |
| `00556E20..00556E2B` | Read the sample resource | 12 |
| `00557260..00557264` | Forward to the existing listener-mode provider | 5 |
| `005632C0..005632D5` | Read the voice kind with the native negative-selector fallback | 22 |
| `00563BD0..00564A73` | Draw all model sound banks, transient voices, triggered voices, and four effect voices | 3748 |
| `00564A80..00564ACD` | Complete a voice through the original model argument home | 78 |
| `0056BA70..0056BA86` | Test camera kinds one through three | 23 |
| `0056BA90..0056BA94` | Forward the camera-kind query | 5 |
| `005ACD70..005ACDC1` | Record three scaled sample bytes | 82 |

`main_model_render_draw.cpp` supplies the complete drawing parent. Five other graphics sources supply its query, voice, bank-building, foreground, and recording dependencies.
The source retains the current-model branch, bank replacement, transient fades, trigger selection, four effect slots, and final array restoration.
All four DWORDs of each saved array are restored when the final public mode byte is zero.
The source captures the model after the initial gate. It reads the public mode again at the original later decisions.

Let S denote the original drawing entry ESP. Its 168-byte packet starts at Q = S minus 168.
The query request remains at Q minus 48, and its published result byte remains at Q minus 20.
The mixer keeps its three argument words at Q minus 28 through Q minus 20.
Its 24-byte packet starts at Q minus 56; the real curve outputs remain at Q minus 48 and Q minus 56.
A separate 64-byte reservation protects these published locations from the added helper frames.
Both integration entries call the same complete readable bodies. They add no native function credit.
The existing mixer body and original outer entry retain their generated bytes and relocations after normalization of resolved code locations.

The foreground callback keeps its original 520-byte packet. Its directory buffer starts at S minus 512.
The get-directory output argument word remains at S minus 528.
The fixture composes this call with the corrected actual RTS `10006140` provider and checks its published result and argument packet.
The query uses its real fifth argument byte as the loading result. The resource builder overwrites its real first and third argument words.
The completion callback uses its original model argument home as the temporary holder.
The source preserves the native sample-failure cleanup count, including the original skipped release. It does not repair that behavior.

The parent publishes actual code providers `00564AD0` and `00564A80`. The query publishes actual foreground callback `004120F0`.
No original code address is used as a replacement provider. The feature selector retains full upper EAX bits on its invalid-selector path.
The bank query exposes AL only; native drawing tests AL, while the other native query caller discards the result.
Other void declarations do not claim incidental EAX, flags, or volatile-register identity.

Private Debug and Release boundary fixtures pass 9,000 assertions per configuration across 12 x87 precision and rounding controls.
They consume seven actual origin objects, including the complete native x87 truncation provider.
The composed fixtures pass 9,876 assertions per configuration and consume 15 actual origin objects.
They add the actual voice factory and constructor, gain path, volume reader, mixer, curve bridge, and corrected get-directory providers.
Checks cover original public-word mutation, redirected metric outputs, count-output aliases, spatial copy overlap, allocation failure, directory failure, and sample failure.
Other checks cover bank changes, creation failure, current and remote modes, NaNs, restoration, completion, and an unrounded 80-bit mixer return.
The native and emitted audit maps all 123 x87 operations to explicit operations or shared comparison and copy helpers.
It checks their order and operand widths. It also checks eight complete stack or tail-call bridges and unchanged canonical mixer ranges.
This is not a blanket new-body machine-byte comparison.

The IO services for changing directory, opening files, and closing files remain controlled fixture boundaries.
Main `005CFD14` calls RTS `10007EE0`; Main `005CFD08` calls RTS `10005BF0`.
Their native dispatch paths publish formal input words, a result word, and five argument words.
Main `005CFD0E` calls RTS `10008340`, which reaches `10009430` and the existing open pipeline.
Those old Main bridges and RTS dispatch frames need separate integration proof. This batch does not claim their actual frame equivalence.
The normal library still retains genuine external IO edges.

Ordinary child packets may move only where audited actual providers consume values and do not publish their formal-word addresses.
The voice registration path consumes the original holder pointer. The drawing parent discards constructor changes to the seventh pending word.
The fixed attenuation callback consumes four values and ST0; it publishes no formal address.
The published query, mixer, get-directory, holder, and output addresses retain their native relationships.
No arbitrary replacement callback, backend, or caller-frame inspection contract is claimed.
Extra helper-frame aliases, saved-register and fault-stack identity, and incidental register results remain unproved.
The checks assume the ordinary Win32 ABI, clear direction flag, masked FP exceptions, and an empty entry x87 stack.
Signaling-NaN exception handlers remain outside this proof.

No data owner is added. Twenty state and constant views remain undefined; observed accesses do not establish their full storage extents.
These views include `007216D8`, `00721734`, `007668D8`, `00B8E5B3`, `00BCF760`, `0074CD58`, `0074CFF0`, and `006F5DA4`.
They also include `0074E90C..0074E924`, `0074CA88`, `0074CB2C`, `0074CB58`, `006F5E30`, and `006F5E34`.
The listed address interval names separate views; it does not claim one enclosing owner or padding.
The existing resource arrays, shared constants, and native helpers are reused without duplicate credit.

The private packet is `.local/graphics/model-render-drawing-parent-v1`.
It retains all 24 fresh spans, the full block and phase ledger, provider contracts, private fixtures, and normal-check scripts.
Normal Debug and Release checks and audits now pass against the coordinated shared builds.
The base and composed checks retain the same assertion and origin counts.
Sixteen origin objects match current archive members, including the existing Main caller checked for its binding to the new parent.
All 24 new providers are unique. No new owner is defined, and production source did not change after freeze.
Normal receipts are `normal-check.json`, `normal-composed-check.json`, and `normal-audit.json` in the private packet.
The get-directory composition executes the dispatch branch. Its linked direct provider has separate coverage in the core correction packet.

## Model draw attenuation and curve contributions

Three complete Main bodies close the track attenuation and sound-curve contribution paths below the drawing function recovered above.
They add 672 native bytes and 204 instructions. The graphics inventory is 929 bodies: 606 renderer bodies and 323 Main bodies.

| Complete native span | Function | Bytes |
| --- | --- | ---: |
| `0051658A..0051668E` | Sample track rows through the supplied attenuation callback and retain the maximum | 261 |
| `00564AD0..00564B79` | Apply the actual drawing callback's distance, type, and span conditions | 170 |
| `005577D0..005578C0` | Sum paired sound-curve outputs or call the resource's virtual blend method | 241 |

Fresh native code shows one direct call to each main method. Both calls occur inside `00563BD0`.
The sampler call passes the actual `00564AD0` callback. The retained Ghidra export for this callback is absent; fresh native disassembly covers all 170 bytes.

The sampler keeps its original 12-byte packet and uses its original first argument word as the running maximum.
Its scaled position stays at entry ESP minus `0Ch`; its captured coordinate difference stays at entry ESP minus `04h`.
It reads the callback word again for each row. It reads the maximum and the row end after each callback.
The callback rewrites its actual third argument word before it applies the remaining conditions.
Its unordered comparisons, rounded DWORD stores, and extended arithmetic retain their native order.

The mixer keeps its original 24-byte packet and first argument word as the running sum.
Its two curve output pointers remain at entry ESP minus `10h` and minus `18h`.
The product is stored at entry ESP minus `04h` with `FST`, which keeps the extended product live for the following addition.
The mixer captures both raw input words before clearing the sum. It passes those words without float conversions to the existing curve bridge.
Both return bridges leave ST0 unchanged. The `double` declaration names the Win32 floating return ABI; it does not insert a QWORD store.

Private Debug and Release checks pass 74,268 groups per configuration across all 12 x87 precision and rounding controls.
Nine actual origin objects compose the new bodies, canonical track state, the real curve bridge, the neutral curve method, and the zero-bank blend fallback.
The existing bridge and zero-bank fallback match their complete 44-byte and 25-byte native bodies. They add no body credit.
The fallback test checks an 80-bit result that would change if a QWORD store were inserted.
Another test distinguishes the native live product from a rounded product reload.
Other checks cover quiet NaNs, signed zero, maximum-home mutation, callback replacement, fresh row-end reads, track wrapping, and the two original output addresses.
Controlled curve and track callbacks expose these effects. They are fixture services, not new production providers.

The sampler's ordinary callback packet resides in the added helper frame. The actual `00564AD0` callback publishes no argument address.
It uses its four formal words and ST0; the sampler discards its third-word update after the call.
This proof does not cover arbitrary replacement callbacks that inspect caller frames, unrelated registers, or callback packet addresses.
The original sampler packet, mixer packet, and maximum and sum argument words remain at their native entry-relative addresses.
Added private frames, aliases into those frames, fault-stack identity, incidental EAX and flags, and signaling-NaN fault effects remain unproved.

No new data owner is claimed. The state views at `00BF8A08`, `00BF8A88`, `00BF8AD4`, and `00BF8AD8` remain genuine undefined views.
The constants at `006F5E38` and `006F5E3C` also remain undefined views.
The mixer's 32 iterations follow the native fixed 128-byte cursor range; this does not define an enclosing state owner.
The private packet is `.local/graphics/model-render-attenuation-v1`. It retains all spans, caller windows, the complete block ledger, and emitted-code checks.
Selected canonical ranges retain their original instructions and literal payloads. Private compiler literal names are renamed consistently to avoid fixture COMDAT collisions.
The complete drawing parent and its connected providers are now recovered in the section above. IO and final component integration remain genuine gaps.
Normal Debug and Release checks and audits pass against the coordinated shared build.
All nine consumed origin objects match their current archive members. Each new function has one current provider, and no new data owner is defined.

## Model draw sound-bank grouping and property updates

Fifteen complete Main bodies close the sound-bank grouping and property-update chain called by the model drawing function recovered above.
They add 1,145 native bytes and 377 instructions. The graphics inventory is 926 bodies: 606 renderer bodies and 320 Main bodies.

| Complete native span | Function | Bytes |
| --- | --- | ---: |
| `004EAA60..004EAB19` | Select a populated bank, then attach the other banks | 186 |
| `004EABF0..004EAC07` | Allocate and publish a bank parent | 24 |
| `004EAC10..004EAC2F` | Attach a bank through the rewritten public argument word | 32 |
| `004EAC30..004EAE8F` | Update bank properties and select the parent state | 608 |
| `004F01D0..004F01ED` | Allocate and construct a bank parent | 30 |
| `004F01F0..004F021D` | Initialize parent fields and install its table | 46 |
| `004F0220..004F0241` | Clear each captured parent child link | 34 |
| `004F0250..004F0269` | Append a child and update the current count | 26 |
| `004F04F0..004F0506` | Allocate from the parent record pool | 23 |
| `004F0530..004F054F` | Destroy and conditionally return a parent record | 32 |
| `004F0130..004F0139` | Initialize the pool and register its exit callback | 10 |
| `004F0140..004F018B` | Link the complete fixed-size pool | 76 |
| `004F0190..004F019B` | Register the actual exit callback | 12 |
| `004F01A0..004F01A0` | Return from the native empty exit callback | 1 |
| `004F01B0..004F01B4` | Publish the pool through its existing provider | 5 |

The source retains the original public argument words. The selector captures its search count but reads the current count during attachment.
The factory reads its owner argument after allocation. Attachment replaces its original parent word with the child pointer before calling the child append method.
The property method captures its first three words, stores the first property, then reads the fourth byte.
It reads the fifth word after storing the second property. Destruction captures the child count before installing the table.
The deleting method reads the public flag byte after destruction. Pool exhaustion still publishes ownership of a null parent.

The property decisions retain native x87 comparison masks, unordered branches, operand widths, and extended subtraction before `FABS`.
The timestamp passes through the original QWORD packet to the existing parent transition method.
The native four-entry mode jump table is checked against its actual targets. The C++ shares comparison helpers; it does not claim identical machine bytes.
`004EAA60` exposes Boolean AL. Upper EAX remains unqualified; all four decoded native callers discard it before use.

Three complete data owners add 15,484 payload bytes.
The one-slot table at `006F3A28` ends before the separately owned float at `006F3A2C`.
The pointer slot at `00A6C260` contains four bytes. The pool at `00A6C268` contains a 20-byte header and 322 complete 48-byte records.
The final record is the sentinel, so 321 allocations can succeed before exhaustion.
The native initializer supplies the complete buffer size and end pointer. The next independent pool begins at `00A6FEE0`.
Two four-byte gaps have no owner credit. The actual CRT startup slots are evidence; no partial initializer array is defined.
The overlap audit checks native address aliases in source and address-named data definitions in current COFF objects.

Private Debug and Release checks pass 486,002 groups in each of two modes, across all 12 x87 precision and rounding controls.
The composed mode uses 14 actual origin objects, including the existing bucket selector, parent transition, clock, pool providers, and exit registration.
The probe uses 12 origin objects and controls the clock and parent transition to observe every requested state, including unchanged states.
Both modes control the lower child transition and CRT lock and heap services. These fixture boundaries are not new production providers.
Tests include pool exhaustion and sentinel rotation, real public count and flag aliases, late factory-owner sampling, and the property argument mutations.
The complete reused `004F01C0` and `004F0510` providers match native bytes after their real data relocations are resolved. They add no body credit.

The packet is `.local/graphics/model-render-draw-v1`. It retains fresh native spans, the full block ledger, owner proofs, and a read-only independent source review.
Private C++ helper frames, aliases into those added frames, fault-stack identity, and incidental registers remain unproved.
Public argument aliases used by the native methods are included in the checks. Signaling-NaN fault stacks and invalid direction-flag inputs remain outside the proof.
The drawing parent is recovered above. Remaining state and IO integration remain genuine gaps.
Normal Debug and Release composition, probe, owner, and archive checks pass against the coordinated build.
All 14 consumed origin objects match their current archive members, and each new function and owner has one current provider.
The final owner overlap audit checks 2,123 objects and finds exactly the three intended definitions.

## Packed model quad queue and recording lifecycle

Sixteen complete Main bodies close the queue below the actual `005B5800` producer.
They add 1,333 native bytes and 435 instructions. The graphics inventory is 911 bodies: 606 renderer bodies and 305 Main bodies.

| Complete native span | Function | Bytes |
| --- | --- | ---: |
| `005B4DB0..005B4DB4` | Stage startup entry | 5 |
| `005B4DC0..005B4DDF` | Initialize all 64 stage timestamps and the count | 32 |
| `005B4DE0..005B4E55` | Encode and append one staged record | 118 |
| `005B4E60..005B500B` | Encode four vertices and colors | 428 |
| `005B5010..005B5067` | Flush staged records through existing recording services | 88 |
| `005B5230..005B5234` | Ring startup entry | 5 |
| `005B5240..005B5249` | Initialize the global ring | 10 |
| `005B5250..005B525D` | Consume the reset flag | 14 |
| `005B5260..005B526E` | Initialize ring counters and flag | 15 |
| `005B5270..005B5289` | Clear the pending count and update the head | 26 |
| `005B5290..005B5306` | Encode, stage, and copy one ring record | 119 |
| `005B5310..005B5342` | Pop a pending ring record | 51 |
| `005B5350..005B538E` | Start chronological iteration | 63 |
| `005B5390..005B53DF` | Advance chronological iteration | 80 |
| `005B53E0..005B54E5` | Decode a packed record | 262 |
| `005B5920..005B5930` | Flush staging and advance the shared tick | 17 |

The encoder retains its original 60-byte frame. Its 12 converted coordinates occupy entry ESP minus `30h` through minus `04h`.
It keeps the native conversion order, float widths, height bias, and FTOL provider.
The packed record has three absolute DWORD coordinates, a color nibble, three signed delta words, and a tag byte.
The delta fields hold signed 10-, 10-, and 8-bit values. A failed fit retains earlier output writes.
AL reports success. The full native EAX result also retains the documented pointer or tested-X upper bits.
The coordinate cursor advances independently of the live loop count.

The decoder retains its original 12-byte frame and writes both actual public argument words.
Its first word becomes the loop count. Its second word becomes the color cursor.
It reads packed fields and base coordinates again after earlier output stores.
Its output has 12 consecutive floats, four color bytes, and one tag byte.
The native inverse path retains the encoder's height bias; the source does not remove it.

The queue retains signed count gates, modular counter increments, and the native overwrite rule at 1,024 records.
Copies use seven forward DWORDs, one WORD, and one BYTE. They preserve overlapping-source propagation.
The flush retains the pending event type through the reserve call and captures its payload length before that call.
It copies current stage bytes after allocation, clears the count even on failure, and commits through the actual existing provider.
The outer flush advances the shared tick after the child returns, including failure paths.

Two complete state owners add 33,999 payload bytes.
The stage at `00E84CA0` contains a WORD count and 64 records of 35 bytes: 2,242 bytes.
The ring at `00E85580` contains a BYTE flag, three unaligned DWORDs, and 1,024 records of 31 bytes: 31,757 bytes.
The native constructors, bounds, strides, consumers, neighboring objects, and zero-filled PE section support these exact extents.
The 14-byte stage gap and three-byte ring gap receive no owner credit.
The overlap audit checks address-named source aliases and all current Debug object definitions.
The shared tick at `00EAB1CC` and observed constant windows remain genuine undefined views.
Native startup slots `0071E32C` and `0071E334` reference the two startup entries.
These slot observations do not define or credit an incomplete startup array.

The private packet is `.local/graphics/model-render-quad-queue-v1`.
Fresh LLVM spans and retained Ghidra exports cover the functions; absent exports for startup entries are recorded explicitly.
An independent review binds all five current source and header files and reports no remaining concrete mismatch in the qualified scope.
Private Debug and Release checks pass 1,152 groups each under all 12 x87 controls.
They execute all 16 bodies, the actual `005B5800` producer, FTOL, and the three existing recording services.
Fixed byte words and signed limits test the codec independently of its round trip.
Additional checks cover exposed scratch aliases, public homes, partial failure writes, staging capacity, ring wrap, forward overlap, and allocation failure.
Lower recording allocation, playback, and alignment services are controlled fixture boundaries. They provide no production recovery credit.
Six actual origin objects supply this composition. Shared Debug and Release library builds pass; the Debug recovery checker also builds.
The same 1,152-group fixture passes with current normal objects in both configurations.
The normal audit verifies all six origin objects against exact current archive members, all 16 providers, both bridges, and the existing producer binding.
The final overlap audit checks 2,107 current Debug objects and finds exactly the two intended owners.
The final manifest pins both current archives, selected ranges, source headers, and the four retained-export absences.

Additional private helper and save frames, aliases into those extra frames, fault-stack identity, and incidental registers or flags remain unproved.
These limits do not exclude native exposed packets or actual public argument words.
The complete draw function `00563BD0` is recovered above. The full renderer remains unlinked.
No original executable ran.

## Complete model render preparation and edge submission

Ten complete Main bodies close preparation below `005637E0`. They add 4,271 native bytes and 1,171 instructions, with no storage owners.
The graphics inventory is 895 bodies: 606 renderer bodies and 289 Main bodies.

| Complete native span | Function | Bytes |
| --- | --- | ---: |
| `00564DF0..0056576E` | Prepare model render state and per-wheel effects | 2,431 |
| `00556E30..005571DC` | Update surface blend, strength, and attenuation | 941 |
| `00563460..00563497` | Copy and translate a wheel point | 56 |
| `00583A20..00583A3E` | Emit sparks through the actual particle provider | 31 |
| `00583590..005835AE` | Emit dust through the actual particle provider | 31 |
| `0056ED60..0056EDB3` | Select a bank with the native direction mapping | 84 |
| `0054D400..0054D42B` | Create an edge and store its initial strength | 44 |
| `0054D430..0054D570` | Build two edge vertices with native x87 math | 321 |
| `0054D580..0054D604` | Update an edge and submit its quad | 133 |
| `005B5800..005B58C6` | Pack four vertices and two colors for the queue | 199 |

The source retains the complete automatic gear path, phase wrapping, material branches, and per-wheel effects loop.
It captures receivers before callbacks and reads current callback tables, public words, and row values at their native points.
The second public mode word is sampled as a byte. The coefficient function retains captured model, row, and material values.
Its actual fourth and fifth public words become rounded mixture and cap values.
The wheel-point function reads the current model word after its first two output stores.

Small outer bridges retain the exposed 132-, 16-, 8-, and 56-byte packets at their native entry-relative addresses.
The edge builder writes its conditional saved-EBX slot at entry ESP minus `14h` only after the eligible norm branch.
It samples that slot after the first three output stores and before the final three stores, at native `0054D549`.
A separate private save retains incoming EDX. A composed alias check overwrites the native saved slot and verifies both register results.
The quad retains its native 53-byte layout and leaves three trailing packet bytes untouched.
It writes byte one of its actual third public word and reads that byte again for the second color.

The point and matrix calls retain both three-word packets until their combined cleanup.
The edge updater retains its five edge words and four quad words until both source X/Y reads complete.
The preparation source retains extended x87 intermediates, native comparisons, and the original float store widths.
Two large functions share or split mutually exclusive stores and cleanup blocks differently from native code.
The audit records these path changes explicitly. It does not claim blanket instruction-order or compiler-byte equality.

Fresh LLVM spans and retained Ghidra exports cover all ten functions.
The private packet is `.local/graphics/model-render-preparation-v1`.
Its ledger accounts for all 1,171 instructions in 155 decoded native blocks.
An independent source review found an edge save-slot alias error; the source repairs both the save location and pop timing.
The review binds the final source hashes. The isolated fixture verifies the repaired alias behavior.
A separate native trace proves the actual model table `006F5DC8` slots `04h`, `1Ch`, and `20h`.
Those concrete getter paths use ECX and no explicit words; incoming EDX is not an input.
Their production table and missing wrappers remain genuine unresolved providers.

Private Debug and Release checks pass 756 groups per configuration under all 12 x87 controls.
The fixture links all ten new bodies, the six existing particle bodies, actual vector/material providers, and the positive power pipeline.
It checks public model-home replacement, current virtual tables, callback strength mutation, packed colors, bank mappings, and exposed frame addresses.
Enabled spark and dust calls execute the actual emitter, RNG, spawn, pool, power, and neighbor chain.
The queue append and exceptional math services are controlled fixture boundaries. They provide no production recovery credit.
Shared Debug and Release library builds pass; the Debug recovery checker also builds.
The same 756-group fixture passes with current normal objects in both configurations.
The normal audit verifies all 32 consumed origin objects against their exact current archive members.
It also verifies unique new providers, four outer bridges, selected-range provenance, and the existing preparation caller binding.
The independent normal-object audit verifies the 132-byte outer packet, six pending point/matrix words, and fresh packet loads.
The final manifest pins these receipts, source headers, selected origins, and both current archives.

The preparation batch added no owners. Its remaining constant and mutable arrays stay unsized views, except the queue owner documented above.
Fixture byte windows and overlapping carriers provide no owner credit.
The queue, staging, and codec dependencies are now recovered in the section above.
The two exact state owners replace the former unsized queue boundary.
The complete 3,748-byte draw function `00563BD0` is recovered above.
Additional private helper frames, aliases into those extra frames, fault-stack identity, and incidental registers or flags remain unproved.
These limits do not exclude native exposed packets, the conditional saved-EBX slot, or actual public-word aliases.
The full renderer remains unlinked. No original executable ran.

## Model particle emission and recycling

Six complete Main bodies close the particle event below the existing model render adjustment.
They add 1,868 native bytes and 568 instructions. They add no storage owners.
The graphics inventory is 885 bodies: 606 renderer bodies and 279 Main bodies.

| Complete native span | Function | Bytes |
| --- | --- | ---: |
| `005835B0..005837F3` | Emit initial and interpolated particles | 580 |
| `00583150..00583167` | Read emission flags and configuration | 24 |
| `00583800..0058392A` | Allocate and initialize one particle | 299 |
| `00582320..005823E2` | Allocate from the free list or recycle a candidate | 195 |
| `00583930..005839FE` | Find three nearby particles of the same kind | 207 |
| `00582450..00582682` | Merge strength and displacement into eligible neighbors | 563 |

The emitter computes its count through the actual FTOL provider. It keeps the native extended and rounded x87 intermediates.
It always tries the initial particle when enabled. A signed nonpositive count skips the interpolation loop.
Child failures do not change its complete return value of one.
The gate retains all 32 flag bits. The configuration bit can add bit zero.

Small outer bridges retain exposed native stack addresses. Their readable implementation helpers receive the actual public words and outer scratch pointers.
These helpers receive no separate recovery credit.
The emitter reserves 64 bytes at original entry ESP minus `40h`.
Step, current position, velocity, and jitter begin at offsets `04h`, `10h`, `1Ch`, and `28h` within that packet.
The original third argument becomes count plus one, then the scaled strength.
For positive counts, the actual second, first, and fifth words become step, current, and current pointers, in that order.
Each loop reads these public pointers again. Jitter still reads the fixed current-position slots.
The source captures all three initial position words before its first current-position store, including overlapping inputs.

The emitter retains the first RNG argument through its initial child call.
Each loop retains four RNG argument words through the child call, with their original push order.
The actual RNG overwrites each argument with its masked integer. The source retains these changed words until the matching cleanup.
The gate reads no formal time-step argument.

The spawn bridge retains the saved-ECX output word at original entry ESP minus four.
The actual allocator receives that address and mode one. No fabricated null value replaces the untouched oldword.
Position and kind are read after allocation. Velocity is captured before the kind store; strength is read after that store.
Forward velocity copies retain the late raw strength read before their final store.
Actual power providers compute both derived values. The random mass also overwrites the original third public argument.
Its RNG word stays pending through the power work and neighbor call. The outer bridge pops the actual output word into ECX.

The allocator publishes its output before it reads the free head again. An output alias can therefore change its chosen node.
It captures the chosen pointer before the count write and reads the active head again after the node writes.
With no free node, only the low mode byte enables recycling. Mode zero leaves the output untouched.
Recycling captures the active head before clearing the output. Strict comparisons retain the first minimum and reject unordered candidates.
Eligible kinds call the complete merge provider. The native allocator does not unlink that recycled candidate or change the active count.

Neighbor selection keeps all coordinate differences and squared sums extended.
Only inserted distance bounds are rounded to float. Equal distances retain traversal order; NaNs do not enter the three slots.
The next pointer is read after each candidate's writes.
The merge retains its native rounded X/Y differences and hybrid extended-times-rounded Z product.
Both passes read neighbor pointers and eligibility again. The captured target and current neighbor survive both power calls.
Its actual first public word becomes strength, then the private displacement pointer.
Age uses the extended derived value after the float field store. Final coordinate sums remain extended until their ordered stores.

Private Debug and Release checks pass with all 12 x87 precision and rounding controls.
The full composition passes 372 groups per configuration. It includes all six bodies and the existing actual adjustment adapter `00583A00`.
Canonical RNG, FTOL, rate, configuration, power, and constant providers participate without new body credit.
A separate emitter probe passes 816 groups. It checks public aliases, original entry-relative pointers, pending RNG words, and overlapping position capture.
A spawn probe passes 144 groups. It checks the original output slot, its untouched oldword, and fresh public inputs after allocator writes.
The latter probes use controlled child or allocator boundaries. The full composition separately executes those actual production providers.

The native audit covers every instruction in all six complete spans.
It checks emitted x87 operations, widths, global operands, native call targets, outer bridge bytes, and unchanged canonical assembly providers.
Compiler block placement differs at the allocator's shared pop and the nearest/merge return blocks. Their corresponding paths retain the native operations.
The existing power kernel reverses two TEST operands. Both encodings apply the same AND and produce the same observed flags.
The existing binary error frame uses a near jump to the same error-frame entry plus nine, instead of the native short jump.
The audit records these specific equivalences separately from exact byte checks.
Normal Debug and Release library builds pass. The Debug recovery checker also builds successfully.
All three fixtures pass against the normal objects: 372 full-composition, 816 emitter-probe, and 144 spawn-probe groups per configuration.
The normal audit passes all six body proofs, both outer bridges, and 11 canonical provider proofs.
It checks 19 actual object members per configuration against the current archive, including exact selected-range bytes and relocation targets.
Each new provider has one current archive definition. The existing actual adjustment adapter resolves the new emitter.
Receipts are `normal-check.json`, `normal-probe.json`, `normal-spawn-probe.json`, and `normal-audit.json`.
`final-manifest.json` pins these receipts, source, headers, native evidence, objects, and archives.
The packet is `.local/graphics/model-render-particles-v1`; original programs never run.

All new data declarations remain genuine unsized views. The pool, configuration, flags, origin, and constant windows receive no owner credit.
The fixture supplies a contiguous 16-byte synthetic pool and exact original read windows. These test definitions do not close production storage dependencies.
Positive power paths execute the actual kernel, parity, scaling, load, control, and binary error-frame providers.
Exceptional math dispatch, special cases, and non-fast result exit remain controlled lower fixture boundaries. The fixture uses fast mode one.
Original implementation-helper frame addresses, incidental flags/registers, and fault-stack identity remain unproved.
These limits do not exclude public argument aliases or the exposed outer packets.
Merge leaves coefficient slots untouched for initially ineligible neighbors.
Original untouched stack contents remain unproved if an exceptional callback makes such a slot eligible before its second-pass read.

## Model frame transform and adjustment

Five complete Main bodies close both lower calls from the existing model render update.
They add 909 native bytes and 281 instructions. They add no owners.

| Complete native span | Function | Bytes |
| --- | --- | ---: |
| `00564BE0..00564DE7` | Frame transform | 520 |
| `00564B80..00564BDC` | Adjustment | 93 |
| `005634A0..00563526` | Direction output | 135 |
| `00563530..005635B1` | Unrounded strength | 130 |
| `00583A00..00583A1E` | Adjustment event adapter | 31 |

The transform captures its frame pointer before wrapping and scaling the position.
It stores the scaled float before FISTP. FISTP uses the current x87 control word; its row-offset arithmetic wraps at 32 bits.
Both interior comparisons are strict and retain their unordered paths. Boundary equality and NaNs select the conversion path.
The interior path calls both actual matrix transforms before capturing the public output pointer.
That pointer remains captured across all four output stores, even when the first store overwrites its original public home.
The conversion path captures its matrix and bank source, but reads the public translation pointer again after each transform.
It reads the public output pointer after each conversion. Callbacks and earlier output stores can change these later targets.

The scratch aggregate contains 132 bytes. Its point starts at `14h`, direction at `20h`, and 88-byte conversion output at `2Ch`.
Two preceding words at `0Ch` and `10h` first hold scalar results, then point pointers.
The bank field is at aggregate offset `80h`. The source does not initialize untouched native scratch bytes.
The actual matrix providers consume their formal three-word vectors and nine-word matrices.
The actual position writer reads its initial bank at output offset `54h` and writes the recorded output fields.
It does not read the untouched output gap at `0Ch..17h`. These consumer contracts establish the exposed relative layout.
They do not establish original private frame addresses or arbitrary private scratch aliases.

The direction helper retains the lazy guard and vector initialization store order.
Before the matrix call, it replaces its first public argument with the captured frame pointer.
After that call, it reads both public words again. Vector output can overwrite both words with new valid pointers.
All three translated sums stay extended until the ordered float stores.
The strength helper returns its complete result in ST0, without a double or float return conversion.
Its threshold, zero, minimum-blend, and NaN branches use the native x87 status predicates.
The adjustment stores a rounded strength into its actual first public argument, then tests the extended value for positivity.
It captures the frame before direction output and reads the stored strength again afterward.
Its second public word remains unused. No native private upper predicate bytes are invented.

The event adapter ignores the bank word and supplies five words to actual provider `005835B0`.
These are position, velocity, literal `3E4CCCCD`, the complete strength word, and kind `10h`.
It preserves the complete EAX result. The complete event provider is recovered in the particle section above.
No fixture implementation receives production credit.
The guard, vector, row scale, minimum, maximum, and point storage remain unsized views with no inferred owners.
The two additional constant views also remain undefined until their physical owners are proved.

The packet is `.local/graphics/model-render-transform-v1`. `check.py` and `audit.py` pass in private and normal Debug and Release builds.
Each configuration passes 372 checks across twelve x87 precision and rounding combinations.
The final normal audit checks all twenty-one current canonical archive objects and both actual upstream bindings.
The nine selected provider ranges retain their exact generated bytes, relocation targets, and current archive origins.
Shared inline helpers match the actual archive-selected definitions; the audit does not claim unique owners for them.
The fixture composes all five new bodies and the actual seven-body upstream update.
It uses both actual matrices, position wrap, position writer, FTOL, predicates, angle extraction, packet and transition getters, and canonical constants.
The matrix bodies and FTOL match all 121, 160, and 39 native bytes, respectively, apart from resolved relocation fields.
No reused body receives duplicate credit.
Checks cover rounding-dependent row selection, the inclusive wrap endpoint, NaN index conversion, strict borders, clamps, and the exposed conversion packet.
They cover fresh public translation/output reads, captured output pointers, both direction argument aliases, unrounded ST0, and the public strength word.
They also cover late upstream mode mutation and event EAX results `00000000`, `80000100`, and `FFFFFFFF`.

The earlier transform fixture uses coordinate converter `0051370A` and event provider `005835B0` as explicit lower boundaries.
The newer particle fixture composes the actual event provider, as described above.
The actual position writer and FTOL execute around the controlled converter.
Configuration, preparation, drawing, selection, binary math, packet writing, and drafting retain their separate fixture boundaries.
The native ledger covers all 281 instructions. The emitted audit checks every x87 operation and memory width in native order.
Private frame identity, incidental registers and flags, fault stacks, and complete renderer execution remain unproved.
No original executable or DLL runs.

## Model render update and state helpers

Seven complete Main bodies connect the existing recording-playback update to the native model render path.
They add 1,416 native bytes and 354 instructions. They add no storage owners.

| Complete native span | Function | Bytes |
| --- | --- | ---: |
| `005637E0..00563BCF` | Model render update | 1,008 |
| `00565770..005657D8` | Blend update | 105 |
| `005657E0..0056582B` | Frame copy | 76 |
| `00565830..0056583B` | Style lookup | 12 |
| `00565840..00565875` | Style pair output | 54 |
| `00562F50..00562F64` | Configuration offset, ECX receiver | 21 |
| `00565C30..00565CBB` | Render offsets | 140 |

The actual recording caller at `005037FC` now binds its existing symbol to the complete update.
The native caller at `0055C125` uses the same two-word contract.
Both callers ignore incidental EAX results. Helper callers use the offset pointer and complete style DWORD where the native code returns them.
Other helper callers ignore incidental return registers. The source does not promise those unused values.
The packet records all 25 decoded direct references to these seven functions.

The model pointer is captured before the selected-model predicate and angle extractor.
Frame-copy and offset helpers also capture their receiver before stores or callbacks.
A callback can overwrite the public receiver home without changing these captured pointers.
On the nonselected path, the source reads the public mode word after `00564BE0`, before `00564DF0`.
On the selected path, it reads that word after angle extraction. Later callbacks cannot change the captured mode.
Branches inspect its low byte. Preparation and drawing receive its complete DWORD.
The source retains field stores, fresh callback-sensitive reads, maximum updates, and forward overlapping copies in native order.
The style pair captures its index before its first output. It reads the second output pointer and alternative index after that store.

The native x87 operations retain their original order, memory widths, global operands, and stack operands.
Clamp comparisons can use an extended result after a separate float store. NaN paths retain the native status predicates.
The distance calculation rounds X to float while Y and Z remain extended.
The later drafting callback can change the distance, coefficient, and enable byte before the final opacity calculation.
The binary math boundary at `006C522A` receives the native ST0 and ST1 operands. Its complete algorithm remains unresolved.
This work neither names that algorithm nor replaces it with a host math function.

Three pending packets have a bounded equivalence claim.
Actual `00565830` reads only its first style word. It ignores the pending configuration result from `004284F0`.
Actual `00592DB0` reads only the model word. It ignores the future object and enable words used by `0054B0D0`.
The source supplies the same observed arguments to the actual packet getter and later writer; it does not copy unconsumed stack positions.
Actual `00564B80` overwrites its first argument home with a float result. It never reads the passed predicate word.
The source preserves that word's observed low byte. Its native private upper bytes remain unproved and unobserved by this consumer.
These limits do not exclude aliases to real public argument homes.

The private packet is `.local/graphics/model-render-update-v1`.
`check.py` and `audit.py` pass in private and normal Debug and Release builds.
The final normal audit verifies thirteen current archive objects per configuration, including the actual recording caller.
All seventy consumed fixture input pins remain unchanged after the final shared rebuild, so both passing runtime results remain current.
Shared inline context helpers can resolve through another canonical archive member.
Their archive-selected function bytes and relocation targets match the selected fixture ranges, including local runtime-check metadata offsets.
The audit records those actual archive selections without claiming unique owners for shared inline functions.
Each fixture passes 528 checks across all twelve x87 precision and rounding combinations.
It composes all seven new bodies with actual selected ranges for the predicate, angle extractor, packet getter, transition getters, and context mode getter.
It also uses the existing canonical constants. Selected ranges retain their exact generated bytes and relocation targets.
Checks include public receiver and mode mutation, captured full mode words, selector pointer/index aliases, forward overlap, NaNs, clamps, and drafting changes.
Both emitted configurations load each receiver home exactly once, before callbacks.
The native and emitted audit checks every x87 operation and width, plus each original global operand and addend.
The blend's common entry load appears once in each source branch; its executed paths retain the native operation sequence.

Configuration `004284F0` and selection `00551990` remain unresolved here. Preparation `00564DF0` and drawing `00563BD0` are covered by their later recovery sections.
The transform and adjustment section above now recovers `00564BE0` and `00564B80` with their connected helpers.
Packet writing, drafting, and binary math are explicit lower fixture boundaries. Existing writer and drafting source receives no duplicate credit.
The constant and table definitions in the fixture are exact native windows. They are not production owners or proven complete extents.
All new production state views remain undefined. The enclosing model, renderer, and game remain incomplete.
Original private frame addresses, incidental registers, fault stacks, and arbitrary private scratch aliases remain unproved.
No original executable or DLL runs.

## Light descriptor registrations

Four complete bodies connect both light descriptor factories to the existing resource-reader registry.

| Complete native span | Function | Bytes |
| --- | --- | ---: |
| `1000FB10..1000FB14` | InfiniteLight startup entry | 5 |
| `1000FB20..1000FB47` | InfiniteLight registration | 40 |
| `1000FB50..1000FB54` | PointLight startup entry | 5 |
| `1000FB60..1000FB87` | PointLight registration | 40 |

The four bodies contain 90 native bytes and sixteen instructions.
Each registration writes its name and factory before calling the actual registry getter `10006090`.
It captures the previous head, publishes the new head, and then writes the record's next link.
The native EAX result is the registry holder's address. The source returns that complete pointer.
The five-byte startup entries retain their direct JMP transport.
Repeated registration preserves native cycles, including a self-link when the current head is registered again.

Four owners add 69 bytes. The records at `10079E24` and `10079E30` each contain three DWORD fields.
The first ends at the independently installed second record. The second ends before zero alignment and the independently initialized image cache at `10079E40`.
Both records lie in the loader-zero tail of the native data section. The source adds no enclosing storage or padding owner.
The distinct names at `1006ECC8` and `1006ECE0` contain 24 and 21 bytes, including their terminating NUL bytes.
The audit checks all original references, loader-zero bounds, emitted payloads, field layout, and actual factory targets.

Native initializer cells `1006A0C8` and `1006A0CC` point to the two startup entries.
These cells establish the callers. They do not justify a partial owner for the complete 190-slot initializer array.
That array remains a genuine unresolved provider. The focused fixture invokes the actual startup entries directly.
The existing registry head at `10075C5C` keeps its canonical four-byte owner and receives no duplicate credit.

The private packet is `.local/graphics/renderer-light-registration-v1`.
`check.py` and `audit.py` pass in private and normal Debug and Release builds.
The normal runs use current shared objects and verify their complete archive members.
Both Release registration bodies match all forty native bytes after their relocations are resolved. Both startup JMPs also match completely.
Debug checks verify the same state and EAX results at actual component boundaries. They do not promise incidental volatile-register identity.

The fixture composes the actual registry, getter, generic resource reader, lookup, both descriptor factories, red-black insertion, and node allocation and initialization.
It uses the actual cache owners, light methods and tables, reference providers, canonical normalizer, memory bridges, and RTS allocation entry.
Checks cover both registration orders, native self-cycles, both descriptor names, successful creation, cache hits, unknown names, and allocation failures.
A failed cache-node allocation exercises each light's actual release behavior. All twelve x87 precision and rounding combinations pass.
This work adds no credit for any reused function or owner.

The descriptor name callback, RTS dispatch/free, reader-allocator view storage, and exit registration are explicit fixture boundaries.
An unused Node label, compiled name, intermediate construction-table view, and abstract trap also remain isolated fixture boundaries.
The earlier descriptor-factory limits on pre-write private allocation words and private frames remain unchanged.
No original executable or DLL runs. Full runtime initialization and a registration backend for the remaining large renderer state are unproved.

## PointLight and descriptor factories

Seventeen complete bodies close PointLight construction, its three interfaces, and both light descriptor factories.
The native spans contain 1,421 bytes and 497 instructions. Renderer slot `9Ch` points to `1000FCE0`.

| Complete native span | Source function | Bytes |
| --- | --- | ---: |
| `1000FCE0..1000FDA5` | create\_ogl\_point\_light\_1000fce0 | 198 |
| `1000FDB0..1000FDD3` | destroy\_ogl\_point\_light\_1000fdb0 | 36 |
| `10010290..100102A7` | set\_ogl\_point\_light\_position\_10010290 | 24 |
| `100102B0..100102C9` | set\_ogl\_point\_light\_first\_vector\_100102b0 | 26 |
| `100102D0..100102E9` | set\_ogl\_point\_light\_second\_vector\_100102d0 | 26 |
| `100102F0..10010307` | get\_ogl\_point\_light\_position\_100102f0 | 24 |
| `10010310..10010315` | get\_ogl\_point\_light\_name\_10010310 | 6 |
| `10010320..10010345` | delete\_ogl\_point\_light\_10010320 | 38 |
| `10010350..100103C6` | construct\_ogl\_point\_light\_10010350 | 119 |
| `100103F0..100103F7` | retain\_ogl\_point\_light\_archive\_100103f0 | 8 |
| `10010400..10010407` | release\_ogl\_point\_light\_archive\_10010400 | 8 |
| `10016C00..10016C09` | get\_ogl\_light\_reference\_10016c00 | 10 |
| `1000FC20..1000FCDD` | create\_ogl\_infinite\_light\_descriptor\_1000fc20 | 190 |
| `1000FDE0..1001004E` | create\_ogl\_point\_light\_descriptor\_1000fde0 | 623 |
| `10010120..10010141` | create\_ogl\_infinite\_light\_reference\_10010120 | 34 |
| `10010150..10010171` | create\_ogl\_point\_light\_reference\_10010150 | 34 |
| `100103D0..100103E0` | get\_ogl\_light\_array\_end\_100103d0 | 17 |

The PointLight factory requests 92 bytes. The allocation output initially contains the incoming renderer pointer.
It reads the public output pointer after allocation, before the two initial position stores.
It publishes the allocation before the remaining position, table, radius, and vector stores.
The final stores can overwrite an aliased publication target. Failure clears the freshly read public output target.
The standalone constructor preserves bytes `45..47`, which the native body leaves untouched.

The position setter captures its first two public words before its first store. It then reads the third public word.
The position getter writes the first output word before reading the final pair. It captures that pair before either remaining store.
Forward vector copies preserve partial overlap. The destructor uses the original secondary receiver and the native table installation order.
The deleting method reads its public flag byte after destruction. Archive methods reuse the existing light reference providers after adjustment.
The reference query returns null for receiver value four. It returns the original receiver for all other values.

The descriptor wrappers copy three public words in native third, second, first order. Both factories read their descriptor pointer after allocation.
The PointLight descriptor factory reads it after construction. Subsequent virtual calls retain that captured descriptor and sample each table again.
InfiniteLight descriptor construction retains the native interleaving of double reads and object stores. It reuses the actual direction normalizer.
The optional InfiniteLight registration callback uses the freshly sampled registry receiver and slot `2Ch`.

PointLight bounds retain the native double inputs, float stores, and extended x87 sums and differences.
Three values are calculated in native Z, Y, X order before the flag write or read.
Lossless 80-bit private spills preserve these pending values. Float comparisons use the native status masks and ordered/unordered branches.
The first sum path clears the bounds flag before initialization. Its native comparison arm is therefore unreachable under valid memory access.
The difference path reloads the flag and retains its complete comparison branches, including NaN behavior.
No host IEEE comparison replaces an x87 status predicate. Control settings and float rounding widths remain native.

After bounds construction, a missing PointLight registry returns null and leaves the allocated object unreleased, as the native body does.
With a registry, the factory retains the object and samples the global registry again before capturing its array.
Capacity comparisons and copy limits are signed. Capacity arithmetic and byte counts wrap as 32-bit words.
Allocation callbacks can change the captured array's capacity, increment, count, and base. The source preserves each native reload or capture.
The copy loop captures its count and reads the source base again for each element. It copies forward.
The actual two-word empty method receives the old base and captured count. The factory then reloads the old base before freeing it.
After the free callback, it installs the fresh allocation and reads count and base again before insertion.
Failed growth calls the actual end-output helper and returns the retained object. Successful allocation with null output keeps the native nullable stores.
The growth output and end-output words remain adjacent in the exposed scratch structure.

Six physical owners add 187 bytes. Tables `100658C4`, `100658D0`, and `10065914` contain two, seventeen, and six slots.
Base tables `1006592C` and `10065938` contain two and seventeen slots. The `PointLight` label at `1006ED08` contains eleven bytes.
Distinct constructor installations establish the starts and adjacent table boundaries. Zero alignment words at `100658CC` and `10065934` are excluded.
The existing independent table at `1006597C` bounds the preceding seventeen-slot base.
All original table references, native targets, emitted payloads, and target relocations are recorded.
Registry words `1017A910` and `1007A65C` remain unsized views. The source does not invent their storage or a registration backend.
Startup registrations `1000FB20` and `1000FB60` are covered by the light descriptor registration section above.

The private packet is `.local/graphics/renderer-point-light-v1`. `check.py` and `audit.py` pass in private and normal Debug and Release builds.
The normal runs use the current shared objects and verify their complete archive members. The fixture composes actual InfiniteLight methods, reference providers, memory bridges, and the RTS allocation entry.
It also links the actual canonical normalizer, constants, empty methods, and shared callback. No existing body receives duplicate credit.
Checks cover all twelve x87 precision and rounding combinations, finite and infinite radii, NaNs, status predicates, and public argument aliases.
They cover output redirection, publication overlap, forward copies, signed counts, wrapping requests, growth failures, and callback changes during allocation and free.
The registration virtual callback, RTS dispatch/free, abstract trap, intermediate table view, and unrelated compiled name remain explicit fixture boundaries.

The two descriptor factories expose private allocation output words. Native `1000FC20` initially saves undeclared incoming ECX there; `1000FDE0` leaves it untouched.
The actual direct allocator and operation-four transport do not read this old word before successful publication.
The source retains an uninitialized private word. Replacement services that inspect its pre-write contents are outside the qualification scope.
This limit does not exclude actual public argument aliases. Ordinary valid Win32 calls with clear DF define the production scope.
Private frame identity, fault register identity, and original program execution remain unproved.

## InfiniteLight factory and complete interfaces

Nine complete bodies now close the native InfiniteLight factory, both concrete interfaces, and their shared reference-base deletion:

| Address | Complete native span | Bytes |
| --- | --- | ---: |
| Factory `1000FB90` | `1000FB90..1000FC15` | 134 |
| Normalized direction `10010180` | `10010180..100101A0` | 33 |
| First vector copy `100101B0` | `100101B0..100101C9` | 26 |
| Second vector copy `100101D0` | `100101D0..100101E9` | 26 |
| Class name `100101F0` | `100101F0..100101F5` | 6 |
| Secondary deletion `10010200` | `10010200..10010230` | 49 |
| Shared base deletion `10010240` | `10010240..1001025F` | 32 |
| Retain `10010260` | `10010260..10010267` | 8 |
| Nullable release `10010270` | `10010270..1001028C` | 29 |

The actual renderer table binds the factory at slot `A0h`. The nine bodies contain 343 bytes and 119 native instructions.
The factory requests 48 bytes. Its allocation output initially holds the incoming renderer pointer, as the native PUSH ECX does.
It reads the public output pointer after allocation. The reference count and base tables are installed before the allocation is published.
Derived tables and remaining fields are written after publication. A final vector clear can therefore overwrite an aliased published output.
The source retains this order and the complete zero-or-one result. Failure clears the freshly read output target.

Direction arguments retain their native interleaved public-word reads and field stores. No host float conversion changes the incoming bits.
The two other methods perform forward DWORD copies. Partial overlap can propagate the first word through later components.
Retain and release use the existing scalar reference providers with the native four-byte adjustment. Null release keeps the canonical result.
The light deleter reads its actual public flag byte after the base-table store.
The shared base deleter captures that byte before its table store. Their actual public-home alias cases therefore take different branches.
The class-name method returns the native physical label. No PointLight body or table is included in this closure.

The direction normalizer reuses the existing Main provider `005F6A70`. It adds no body or wrapper credit.
Original OGL `10057E50..10057EB4` and Main `005F6A70..005F6AD4` match across all 101 bytes after two address operands are resolved.
The two operand pairs contain identical epsilon bits `1E3CE508h` and one bits `3F800000h`.
The audit checks the original OGL HIGHLOW sites and both emitted Main COFF relocations.
It also checks the actual canonical constant definitions and the complete emitted helper against the Main native body.
Both providers use one cdecl pointer word. Their x87 instructions, control and status behavior, zero-vector branch, reloads, and float stores match.
The fixture links unchanged generated ranges from that canonical helper, with its actual constant objects.
Normal mode takes the range from the current shared object and checks its complete original archive member separately.

Five owners add 58 bytes. Concrete tables at `100658A0` and `100658A8` contain two and five slots.
The shared reference table at `100658BC` contains two slots. The separate base table at `1006597C` contains two purecall slots.
Distinct constructor stores establish the table starts. The following independently installed PointLight table bounds `100658BC`.
An independent x87 FADD reads the float beginning at `10065984`, which bounds the preceding purecall table.
All original HIGHLOW references and every actual target are recorded. Existing startup texture and pool users now share the real purecall-table owner.
The `InfiniteLight` label at `1006ECF8` contains 14 bytes, including NUL. Its two following padding bytes add no owner credit.

The private packet is `.local/graphics/renderer-infinite-light-v1`.
`check.py` and `audit.py` pass in private and normal Debug and Release builds.
The normal runs use the current shared objects and verify their complete archive members.
The fixture composes the actual factory, interfaces, scalar reference providers, canonical normalizer and constants, memory bridge, and RTS allocation entry.
Checks cover twelve x87 precision and rounding combinations, output redirection, early publication, public direction-word overlap, and forward vector overlap.
They also cover null allocation with nonzero status, null release, reference lifetime, and early versus late public flag reads.
RTS dispatch/free, the abstract trap, an intermediate construction-table view, and an unused compiled-state name are explicit fixture boundaries.
The public-home flag tests inspect free packets through the controlled boundary. They do not claim that a native heap accepts stack allocations.
Normal audit checks the complete new objects, owner payloads and relocations, canonical provider members, and selected-helper provenance.
No original program or DLL runs. Ordinary valid Win32 calls with clear DF define the production qualification scope.
Actual public aliases remain included. Unrelated private-frame and fault-register identity remain outside that scope.

## Display transition, mode selection, and gamma

Six complete bodies now connect renderer display changes to the existing window providers:

| Address | Complete native span | Bytes |
| --- | --- | ---: |
| Display transition `10009FD0` | `10009FD0..1000A169` | 410 |
| Reset request `1000A180` | `1000A180..1000A1CF` | 80 |
| Mode selector `1000A1E0` | `1000A1E0..1000A34E` | 367 |
| Gamma predicate `100148DB` | `100148DB..10014933` | 89 |
| Gamma capture `10014934` | `10014934..1001497A` | 71 |
| Gamma restore `10014AD5` | `10014AD5..10014B1B` | 71 |

The transition and reset request occupy native renderer slots `40h` and `44h`.
Gamma predicate and restore occupy slots `15Ch` and `160h`. The native transition calls capture directly.
Fresh LLVM evidence covers all 1,088 bytes and 339 instructions. Retained Ghidra output supports the selector and three gamma bodies.
The earlier Ghidra export omitted the two window entry bodies. Their complete LLVM spans and actual table cells establish their boundaries.
This batch adds no data owner. Display state, capability state, and the renderer table keep their existing unsized views.

Transition captures the initial global mode byte, original public mode pointer, and drawable HWND before the mode callbacks.
Width, height, and depth use the captured mode receiver. Table captures and display-state stores retain their native order.
After texture reset and gamma capture, the selector receives fresh display-state depth, height, and width words.
Restore uses the captured HWND. Reset-request instead samples the global HWND after its gamma callback.
Both paths retain the native direct-call or `D88h` message dispatch, with the actual existing no-argument callback address.
The fixture executes those callbacks and both existing window providers. It does not claim Windows message delivery.

Transition replaces only the low byte of its actual public mode-pointer word with the display status.
Its earlier captured mode pointer remains valid for the prior queries. The upper three public bytes survive the status store.
After failed binding, it reads that actual status byte again. A callback can therefore suppress the retry through the public home.
The first successful exact-one bind returns the captured drawable. The special-capability branch returns its current drawable without binding.
A failed first bind can request the native 640-by-480 retry.
After that path, the final two binds run with their results ignored. The function returns null even when the final bind succeeds.
No successful fallback return is introduced.

The selector clears a raw 148-byte legacy mode record before each enumeration call and writes its native size word.
It samples the enumeration import again for each call. Its output pointer is captured only after the first callback returns.
Width, height, and depth remain fresh public argument reads at their native comparison points.
The first eligible mode is copied as 37 forward DWORDs. A later exact-depth candidate can replace a previously selected different depth.
The 512-by-384 fallback clears the output before reading the public depth word again.
The fixture overlaps that output with the actual public depth home and checks the resulting zero depth.
No modern DEVMODE size, default refresh rate, or added failure cleanup changes the native packet.

Gamma support requires the full `GetDeviceGammaRamp` result to equal one. It then ANDs that result with the freshly read raw mode byte.
Mode `80h` therefore returns zero, while mode three returns one. The source does not first normalize the mode byte.
Capture and restore test the low byte of the virtual predicate result, then sample the current HWND and call `GetDC`.
Their gamma API buffer remains receiver offset `BFh`. Their API return words remain complete DWORDs, including high-bit results.
The query uses its private gamma buffer. No new gamma storage owner is inferred, and no `ReleaseDC` call is added.

The private packet is `.local/graphics/renderer-display-transition-v1`.
`check.py --normal` and `audit.py --normal` pass against current shared Debug and Release objects and archives.
Their private Debug and Release checks also pass.
The fixture composes all six new bodies, canonical mode data and leaves, both actual window callbacks, both stateful window providers, and existing HWND/renderer owners.
Checks cover public-home changes, partial public-byte writes, mode preference, output aliases, fresh imports, direct/message dispatch, gamma results, and failed retries.
Native byte partitions, table targets, API imports, complete emitted bodies, and ordinary call cleanup are recorded in the audit.
Both normal fixtures pass with seven complete shared objects and only Windows/MSVC runtime imports.
The audit confirms the new body unit and twelve canonical provider definitions as unique current archive members.
Binding and texture-reset virtual calls remain explicit fixture boundaries. Their real production providers are audited separately.
Win32/GL calls and unsized state views are also controlled fixture boundaries. No fixture body replaces a production provider.
No original program or DLL runs. Ordinary valid Win32 calls with clear DF define this scope.
Actual public arguments and API output aliases remain included. Unrelated private-frame bytes and fault-register identity remain outside the qualification.

## Display-adapter factory and lifetime

Six complete bodies now close the display-mode adapter's factory, lifetime, and remaining interface methods:

| Address | Complete native span | Bytes |
| --- | --- | ---: |
| Factory `10009CD0` | `10009CD0..10009D4A` | 123 |
| Secondary destructor `1000A6B0` | `1000A6B0..1000A722` | 115 |
| Deleting method `1000A780` | `1000A780..1000A7A5` | 38 |
| Indexed mode `1000A730` | `1000A730..1000A748` | 25 |
| Capability predicate `1000A6A0` | `1000A6A0..1000A6AA` | 11 |
| Display label `1000A760` | `1000A760..1000A774` | 21 |

The factory occupies renderer slot `30h`, whose native table cell is `10065A28`.
It captures the original output pointer before clearing its target. The actual public output word then serves as the allocator's output slot.
Allocation requests 52 bytes. Native table, reference-count, count, array, and initial name-byte stores retain their order and widths.
Success publishes the captured allocation only when the real enumeration provider returns exactly one.
Failure calls the allocation's actual release slot, then returns zero. No successful fallback object is introduced.

The secondary destructor reads the initial mode count before installing either derived table.
Each mode free precedes fresh array and count reads. The resulting array slot is then cleared, and the captured count controls continuation.
The final array pointer is captured before the count is cleared. Its free precedes the array-pointer clear and the existing base destructor.
The deleting method reads the actual public flag byte after those calls. Only bit zero requests the final allocation free.
It returns the original allocation address, with the native four-byte secondary adjustment.

The indexed getter uses an unsigned bound before reading the array. It does not retain or validate the returned mode.
The capability predicate reads the existing capability view at byte `10075D73` and returns its native boolean in AL.
The label method reads only the low public byte. Other option bits do not select a different label.
Existing reference methods, the name-field getter, and the count getter remain canonical providers without additional body credit.

Four owners add 55 bytes: the three-slot secondary table at `10065750`, the eight-slot primary table at `1006575C`, and two labels.
Constructor and destructor stores establish each table start. Their method slots agree with the actual receiver adjustments and object fields.
The secondary table ends at the independently installed primary table. The primary table ends at `1006577C`.
The separate 12-byte factory at `10009D50` installs that following table, so its cells are not appended to this adapter.
Labels at `1006E58C` and `1006E594` contain seven and four bytes, including their native NULs.
The equal `OpenGL` text at `1006E598` remains a distinct existing physical owner. No padding adds owner credit.
The audit records every original HIGHLOW reference and checks every emitted table relocation and label byte.

The private packet is `.local/graphics/renderer-display-adapter-v1`.
`check.py --normal` and `audit.py --normal` pass against the current shared Debug and Release objects and archives.
Their private Debug and Release checks also pass.
The fixture composes the complete factory, enumeration, mode tables, actual reference-count release, deleting method, destructor, and base destructor.
It also uses the existing name and field getters, canonical memory bridge, string copy, and RTS allocation entry.
Selected canonical methods retain their actual generated bytes and relocations. Their unrelated enclosing-object functions are omitted from the fixture link.
Shared field templates resolve to their compiled canonical definitions. These selections do not rewrite provider bodies or add recovery credit.
Normal mode selects the current shared-object ranges and separately checks each complete provider object's unique archive member.
Both normal fixtures pass with eleven complete shared objects and selected function ranges from five current canonical objects.
The archive audit confirms both new units and sixteen canonical provider definitions, with unique current member identity.

Checks cover failed allocation, failed enumeration, publication, retain/release, unsigned index bounds, low-byte labels, and capability reads.
A free callback changes the array and count before the next clear. A later callback changes the actual deleting flag home before its native read.
The composed mode checks retain all twelve x87 precision and rounding combinations.
Win32/GL calls, RTS dispatch/free, unselected direct allocation, the abstract trap, and the unowned capability view remain explicit fixture boundaries.
No original program or DLL runs. Ordinary valid Win32 ABI and clear DF define the qualification scope.
Actual public homes and exposed aliases remain included. Unrelated private-frame identity and fault-register identity do not.

## Display-mode enumeration and sorted insertion

Two complete providers now build the renderer's display-mode list:

| Address | Complete native span | Bytes |
| --- | --- | ---: |
| Sorted insertion `1000A350` | `1000A350..1000A4BB` | 364 |
| Enumeration `1000A4C0` | `1000A4C0..1000A692` | 467 |

The native factory `10009CD0` calls enumeration at `10009D2C`.
The adapter section above now recovers that factory and its lifetime graph. Renderer and configuration storage extents remain separate unresolved views.
The two new bodies contain 281 native instructions and add no enclosing renderer or configuration storage.

Insertion retains the original unsigned minimum dimensions and unsigned width conversion.
The x87 division treats height as signed. Five comparisons use the retained extended ratio, without a float store.
The four aspect constants retain their exact native float bits.
The source keeps the original comparison order, status masks, precision, and rounding effects.

The sorted search queries actual width and height table entries. It reloads each mode and table before the height call.
A duplicate returns success without allocation. Array moves run backward from the captured count.
The allocator receives the actual public width argument home, which it can overwrite.
Width and height retain their earlier captures. Depth and the count pointer use their later native argument reads.
Failure retains the original unusual cleanup: only the first mode is freed when the count is nonzero.
That path clears the count and receiver count, then returns zero. It does not free the remaining modes.

Enumeration uses the real renderer slot `210h`. Its native target, `10015760`, reads receiver field `AAh` and ignores incoming EDX.
The source composes this existing getter without adding a virtual provider.
A drawable supplies its device context and GL renderer name. The other path uses the desktop context and the native `OpenGL` text.
The native 31-byte string copy and separate terminator remain unchanged. A null GL name clears only the first name byte.

The exposed scratch aggregate retains these relationships: index at zero, count at four, legacy mode record at eight, and pointer array at `9Ch`.
The mode record has 148 bytes. The following array has 128 pointer words. No modern DEVMODE extent is imposed.
Only the mode record, index, and count receive the native initial writes.
Enumeration retains one sampled API target, accepts any nonzero BOOL, and stops at 128 modes.
Callbacks can change the exposed scratch fields. Later reads retain native captures and fresh values.
The final allocator receives the index word as its output slot. Publication and failure cleanup retain their native order.

Seven owners add 47 bytes: two three-cell tables at `10065798` and `100657A4`, four floats at `100657B0..100657BF`, and seven text bytes at `1006E598`.
The concrete table contains the existing width, height, and depth leaves. The adjacent base table contains three actual purecall targets.
Their distinct constructor stores establish the starts. The three matching slots and independently referenced following float establish their complete ends.
The text ends at its native NUL. Its following alignment byte adds no owner credit.
The audit records every original HIGHLOW reference, physical bytes, emitted bytes, and table relocation target.

The private packet is `.local/graphics/renderer-display-modes-v1`.
`check.py` and `audit.py` pass in private and normal Debug and Release builds.
The fixture composes both new bodies, their real data, mode leaves, string copy, renderer getter, memory bridge, and RTS allocation entry.
It checks twelve x87 control combinations, sorting, duplicates, public-home changes, signed height, unsigned width, retained imports, and the mode limit.
It also checks null allocation with nonzero status, failed insertion, failed final allocation, and the native first-mode-only cleanup.
The controlled boundaries are Win32/GL calls, RTS dispatch and free, unused direct allocation, and the abstract trap.
No fixture implementation supplies a production provider. No original executable or DLL runs.
Normal mode checks exact current objects and unique archive members, including canonical providers outside those fixture boundaries.
Ordinary valid Win32 ABI and clear DF define this scope. Actual exposed aliases remain included; unrelated private-frame and fault-register identity do not.

## Window reset and display restoration

`ogl_window_display.cpp` recovers two complete renderer providers, with 531 native bytes and no new storage owners:

| Address | Native span | Bytes | Actual dependency closed |
| --- | --- | ---: | --- |
| `10009DB0` | `10009DB0..10009E8B` | 220 | Existing reset callback `1000A1D0`. |
| `10009E90` | `10009E90..10009FC6` | 311 | Existing restore callback `1000A170`. |

Both canonical callbacks load the renderer singleton and tail-jump to their provider. The new methods consume no public stack arguments.
Reset uses its captured receiver. Restore ignores that receiver and samples the actual global renderer's mode byte before its desktop callbacks.
The fixture links the actual callbacks, both new methods, and the existing window and renderer owners.
The methods no longer remain undefined archive dependencies.

Reset samples `SetWindowPos` once before its initial mode read and retains that target across both position calls.
It samples the receiver's mode again after `GetClientRect`, while each HWND read uses the current window owner.
Restore retains its earlier mode value across all later callbacks.
It samples its position target after the desktop and optional display-change calls, then retains it across both position calls.
Its second geometry calculation reads width twice and height twice from their actual volatile words.
It does not replace those reads with twice one captured value.
All rectangle arithmetic retains native DWORD wrap before conversion to the API's signed argument words.

Both bodies use a 16-byte rectangle with left, top, right, and bottom at offsets zero, four, eight, and twelve.
They ignore the `GetClientRect` result. Restore reuses the same buffer previously passed to `GetWindowRect`.
Partial writes and prior desktop rectangle contents therefore survive an ignored client-rectangle failure.
No initialized rectangle or failure fallback is introduced.
For an output-free failure before any rectangle write, the source forwards its current private buffer contents.
The fixture checks that forwarding by recording those bytes before return.
It does not claim identity with unknown untouched bytes in the original private stack frame.
Known API output bytes, partial writes, buffer reuse, and actual argument aliases remain covered behavior.

Reset clears only receiver byte `BEh` when the full display-change result equals zero.
Restore writes its success byte from that same full-result test, or writes one when no display change is needed.
Both bodies sample `RegFlushKey` once after their last window or display callback and retain it across four calls.
The keys remain `80000000h`, `80000001h`, `80000002h`, and `80000003h`, in order.
All registry results remain ignored. The completion byte is written only after the fourth call.

The display address view starts at `10075C90`; it adds no complete object or allocation claim.
The legacy mode pointer remains the actual address `10075CB0`. No modern DEVMODE size or initialization is imposed on that storage.
The status and completion writes retain byte widths at `10075D44` and `10075D45`.
The view stays genuinely undefined until complete owner evidence exists.

The private packet is `.local/graphics/renderer-window-display-v1`.
Fresh LLVM spans and retained Ghidra output cover both complete bodies, with 179 native instructions.
`check.py` and `audit.py` pass in private and normal Debug and Release builds.
The fixture checks nonzero mode bytes, changed globals, retained API targets, partial and output-free failures, rectangle reuse, and unsigned geometry wrap.
It also checks high-bit BOOL and display results, ignored receiver input, status widths, and all four registry calls.
The six Win32 APIs and the new display-state view remain explicit fixture boundaries.
The fixture invokes no real window, display-change, or registry operation.
Normal audit mode checks the exact new archive member, both canonical callback members, and the existing data owners.
These checks cover ordinary valid Win32 calls with clear DF. Private-frame contents and fault-register identity remain outside this scope.

## Window configuration and texture warmup

Three renderer bodies and one Main caller now have complete source, with 459 native bytes:

| Image | Address | Native span | Bytes | Behavior |
| --- | --- | --- | ---: | --- |
| Renderer | `100147F4` | `100147F4..10014859` | 102 | Store three option bytes, publish HWND, and invoke the existing configuration callback. |
| Renderer | `1001485A` | `1001485A..1001486E` | 21 | Warm cached textures through the actual global configuration view. |
| Renderer | `1001C380` | `1001C380..1001C4BC` | 317 | Traverse cached textures and draw the complete native warmup sequence. |
| Main | `005D4510` | `005D4510..005D4522` | 19 | Retain the null guard and actual slot `108h` virtual tail call. |

The original renderer table cells `10065A30` and `10065B00` point to slots `38h` and `108h` respectively.
The table remains a genuine view. These cells do not prove its complete extent.
Main caller `005D31F0` supplies the eight public configuration words at `005D3225..005D3249` and ignores the method result.
The configuration method consumes those words with native `RET 20h`.
The new Main warmup caller reuses the canonical `renderer_00f5e874` owner.
Its direct caller at `00474033` overwrites EAX with one after normal return.
The new Main tail bridge matches all 19 native bytes after resolving the singleton relocation.
No additional return-value normalization or receiver fallback is introduced.

Configuration reads the initial mode byte, then the eighth and seventh public option bytes.
It stores them at receiver offsets `7Ch`, `7Bh`, and `7Dh`, in that order.
It then reads the public HWND word and publishes it through the existing window owner.
Only after those stores does it reload the complete public mode DWORD and mask its low byte.
The branch therefore sees changes caused by actual public argument aliases.
The HWND word is sampled again for the message call.
The fixture places the receiver over the actual mode or HWND argument home and checks the resulting branch and pointer changes.
The body adds no direct writes to unused argument homes.

The existing distinct empty callback at `1001486F` is reused without additional body credit.
The direct call supplies no argument. The message path passes its address as LPARAM to `SendMessageA(HWND, D88h, 0, callback)`.
The actual Main D88 branch at `00610348` calls that LPARAM with no arguments.
It overwrites the callback's EAX result with one at `0061034E`, then returns with `RET 10h`.
This establishes the real callback packet without supplying a replacement window procedure or claiming Windows delivery.
The earlier private slot-038 byte-gate failures remain historical evidence. They are not the basis for this behavioral recovery.

The warmup samples the cache root after its setup callback.
For each node, it captures the successor before reading texture flags or invoking GL callbacks.
A texture is drawn only when its byte flag is nonzero and its signed count is positive.
The native full index word selects the GL name through wrapped DWORD addressing.
No new validity check or index mask is added.
The vertex and texture-coordinate imports are sampled once for a nonempty traversal.
Bind, begin, and end use fresh import targets at every call.
The final renderer pointer is read after matrix restoration, so changes from that callback remain visible.

Each texture starts with coordinate bits `3D4CCCCDh` and emits the complete 16-pixel polygon sequence.
The coordinate word is captured after the first zero-coordinate vertex call and retained for the remaining three coordinate calls.
The post-draw update uses x87 FADD, then a separate float FST without popping.
FCOMP compares the remaining extended sum with the existing one constant. Only ordered-less continues the loop.
The source does not compare the rounded stored value instead.
The data source adds the independent four-byte step constant at `100661A4`, with native bits `3E4CCCCDh`.
No padding or enclosing storage adds owner credit.

The private packet is `.local/graphics/renderer-configuration-warmup-v1`.
`check.py` and `audit.py` pass in private and normal Debug and Release builds.
The fixture links all four new bodies, the actual empty callback, and the existing one, window, and renderer data providers.
It checks the actual public configuration packet, public aliases, Main tail dispatch, empty traversal, signed eligibility, and retained successors.
It also changes GL imports during drawing and changes later nodes before their visits.
All three x87 precision modes and four rounding modes pass with floating exceptions masked.
GL, message delivery, tree helpers, setup, matrix restoration, state initialization, and the Main renderer view are explicit fixture boundaries.
Their fixture storage and implementations add no recovery credit.
Normal audit mode checks the exact current archive definitions of the real canonical providers separately.
Normal Debug and Release fixtures and current archive audits pass.

The native ledger covers every instruction in all four complete spans.
The audit checks their original bytes, the step constant and all its references, the two table cells, and the actual Main tail packet.
Cache anchors, name storage, configuration storage, and the renderer-table extent remain genuine unresolved views.
These checks cover ordinary valid Win32 calls with clear DF.
Actual public homes and callback-sensitive reads are included. Private-frame contents and fault-register identity remain outside this scope.

## Full adaptive texture benchmark

`ogl_adaptive_benchmark.cpp` recovers the complete body at `1001B0E0..1001C0FE`, with 4,127 native bytes.
The native body contains 1,151 instructions. Its ledger maps every instruction across 215 basic, call, or region blocks.
The source implements the full search. It does not substitute a fixed memory budget or a partial benchmark.

The entry captures the public mode pointer once before any callback.
Width returns before the next mode table is captured. That table capture precedes the configuration width store.
Height and depth use the captured receiver and the native fresh-table reads.
The fixture changes the actual public mode word during the width callback. Later queries still use the original receiver.
This public alias is covered behavior, not a private-frame exclusion.

Two cache groups use their original output words, capacities, and array relationships:

| Native frame offset | Purpose |
| --- | --- |
| `24h`, `58h` | Main texture count and allocated bytes. |
| `60h`, `6Ch` | Other texture count and allocated bytes. |
| `158h` | Main texture names, with capacity 4,096. |
| `4158h` | Private gap whose base is the identity helper's third argument. |
| `5158h`, `6158h` | Other texture names and sizes, each with capacity 1,024. |
| `7158h` | Main texture sizes, with capacity 4,096. |

A private aggregate preserves these relative addresses. It supplies no global storage owner.
The actual cache provider `1001C4C0` captures the output pointers and reads or writes their complete DWORDs.
It indexes both arrays and reads `sizes[count-1]` before shrink decisions.
The word before `6158h` aliases the last other texture name. The word before `7158h` aliases the last other size.
The fixture checks those physical aliases, all output spacing, and the three-word identity call packet.
The texture creator passes the actual name element to `glGenTextures`.
The drawing provider reads indexed name DWORDs. Cleanup passes each actual name element to `glDeleteTextures`.
The source retains each count reload after deletion callbacks.

The search keeps lower, current, and upper working points, their elapsed words, their ages, and two slope values.
It performs the initial 13 MiB warmup and 1 MiB baseline, then the complete grow, shrink, and bracket paths.
All step clamps, signed bracket choices, unsigned byte limits, periodic redraws, and count-limit fallbacks remain present.
The high-byte flags retain their native storage width. Counts and ages retain DWORD wrap.
Candidates above 256 MiB use the native modular multiples of the elapsed limit.
The full count-limit fallback remains present even though the current identity provider returns its input unchanged.

Bounded x87 helpers preserve the native calculations and comparison status tests.
Regular slopes convert an unsigned elapsed word through signed 64-bit FILD, then subtract a signed DWORD with FISUB.
Their denominator uses an unsigned distance and a signed baseline DWORD with FIMUL.
The baseline limit multiplies the unrounded integer value. Its separate float store does not replace that extended input.
Bracket paths round the middle time and baseline to floats.
Their first slope retains extended precision while the second slope rounds to a float.
A ten-byte temporary preserves the first result until its native comparison or float store.
The bounded integer inputs cannot produce an extended denormal in that temporary.
Ordered-greater, ordered-less-or-equal, and unordered outcomes retain their separate native branches.
The polygon rate uses signed DWORD conversion and signed FIDIV, including high-bit elapsed words and zero divisors.

Initial cache failures and a zero baseline restore matrices and return zero immediately.
They retain the native lack of later texture cleanup.
The first warmup draw result is deliberately ignored.
Later failures run final progress, budget adjustment, state restoration, both deletion loops, profile writing, and cache release.
Budget subtraction remains unsigned. For example, failure before a current point can retain `FFF80000h` after underflow.
The profile and cache-release results remain ignored. The final return reads the current configuration word after both calls.
The final delay occurs only for a nonzero word, and no later read changes the success result.

The data source adds seven independent float constants, with 28 bytes, at `10066188..100661A0`.
It also adds two separate 27-byte status strings at `100714D4` and `100714F0`.
Equal text remains two distinct mutable objects. No adjacent padding adds owner credit.
Metadata fields reuse the existing unsized configuration view at offsets `58h`, `5Ch`, and `68h`.
The once-only byte guard at `1007A509` remains a genuine undefined view. Its complete owner is not proved.
The configuration extent also remains unproved.

The private packet is `.local/graphics/renderer-adaptive-benchmark-v1`.
`check.py`, `check_composed.py`, `check_math.py`, and `audit.py` pass in private Debug and Release builds.
`check.py`, `check_composed.py`, and `audit.py` also pass with current normal Debug and Release objects and archives.
The final manifest records all three normal receipts and their input hashes.
The scripted fixture covers early failures, ignored warmup failure, adaptive decisions, high-bit times, public aliases, neighbor aliases, and callback count changes.
Those scripted child implementations are explicit test boundaries. They are not recovered production providers.
The composed fixture links the actual full engine, attempts helper, identity helper, drawing body, x87 truncation body, and their actual scalar owners.
It executes the production timestamp instruction and reaches native cleanup through an explicit GL-error boundary.
Mode queries, cache operations, progress, state restoration, profile writing, and platform GL calls remain fixture boundaries.
The separate arithmetic fixture checks three x87 precision modes and four rounding modes, with floating exceptions masked.
It covers unordered status masks, signed arithmetic widths, extended versus float precision, and control-word restoration.
Exact hardware durations are not parity claims.

The audit checks all native bytes, all nine owner values and references, writable status, emitted public-home reads, and x87 instruction widths.
Normal mode also checks exact current archive members for the full body, data, and reused source providers.
These checks cover ordinary valid Win32 calls with clear DF.
Untouched private stack contents, saved-register frame layout, and fault-register identity remain outside this scope.
Actual public arguments, cache outputs, array neighbors, and callback-visible reads remain covered.

## Texture drawing benchmark

`ogl_benchmark_draw.cpp` recovers three complete renderer bodies, with 650 native bytes:

| Address | Native span | Bytes | Behavior |
| --- | --- | ---: | --- |
| `1001B050` | `1001B050..1001B06D` | 30 | Select four, three, or two measured passes from unsigned pixel thresholds. |
| `1001B070` | `1001B070..1001B074` | 5 | Return the full input DWORD unchanged. |
| `1001C110` | `1001C110..1001C376` | 615 | Draw timed texture passes, report progress, and return the smallest measured elapsed word. |

The first helper returns the full DWORD. Retained Ghidra output incorrectly describes only its low byte.
Actual benchmark callers push the full result and retain ECX across this helper.
Both current compiled helpers preserve ECX and EDX. The audit checks that property in both configurations.

The draw body first reports progress, then reads the full fifth public argument as its pass count.
It adds one with DWORD wrap and clears only that argument's low byte.
An input of `FFFFFFFFh` therefore returns `FFFFFFFFh` without drawing or sampling GL pointers.
The low byte becomes a warmup flag. Callback changes to its upper three bytes survive both byte stores.
The initial pass normally warms the cache. Later passes contribute their unsigned minimum elapsed word.

The native clock is inline RDTSC. Each sample takes the low DWORD after a six-bit logical shift.
Elapsed values use unsigned DWORD subtraction, including wrap. The source retains those operations with the timestamp intrinsic.
Current objects use the ordinary compiler shift helper for the 64-bit shift. They add no original runtime import.
Exact durations depend on reconstructed code and hardware. They are not claims of identical performance measurements.

Begin, texture-coordinate, and vertex pointers are sampled once after the first progress callback.
The end pointer is sampled separately after each successful texture bind and error check.
Bind and finish use their current import pointers at every call.
Each texture iteration emits 98 four-pixel polygons, one 64-pixel polygon, and one 256-pixel polygon.
The final polygon retains the native 0.5 and 0.55 texture-coordinate words.

The iteration count is sampled at each pass start.
Texture count and table are read from their actual public words for each iteration.
The signed index comparison, unsigned elapsed threshold, and signed remainder-by-five test retain their native branches.
A threshold overrun ends a measured pass. During warmup, every fifth remaining iteration reports progress instead.
The final flag read follows the finish callback. The next-pass byte store follows the progress callback.
A GL error returns zero immediately, without finish or final progress calls.

The data source adds four independent mutable string owners, with 111 bytes.
They occupy `1007150C` (15 bytes), `10071520` (66 bytes), `10071564` (15 bytes), and `10071574` (15 bytes).
Equal text at three addresses remains three distinct objects. Each extent ends at its native null byte.
The audit checks original bytes, all original address references, writable sections, and separate compiled identities.
No configuration, capability, timing-object, or enclosing-table extent is inferred.

The private packet is `.local/graphics/renderer-benchmark-draw-v1`.
Fresh LLVM listings cover every byte of all three bodies. Retained Ghidra output supports the native-led review.
`provider-contract.json` records the six actual `OPENGL32.dll` import cells and the existing progress/error provider contracts.
The progress provider does not consume incoming EDX. Its matrix child calls ordinary OpenGL APIs.
The error provider ignores its three public words and returns the normalized GL error predicate.
Both complete source providers are reused.

`check.py` and `audit.py` pass in private and normal Debug and Release builds.
The normal audit checks exact current archive members.
The fixture executes the actual source and production timestamp intrinsic.
It checks full threshold boundaries, full identity results, count wrap, zero iterations, signed texture counts, and immediate error return.
It also checks actual public-home changes, byte-store width, GL packets, retained pointers, periodic warmup progress, and measured early exit.
GL, progress, and error callbacks are explicit fixture boundaries. Their fixture implementations are not production providers.
Exact elapsed values and counter wrap are reviewed statically; elapsed values are not replaced by a fixture clock.
These checks cover ordinary valid Win32 calls with clear DF. Private frames and fault-register identity remain outside this scope.

The full adaptive caller `1001B0E0` now has complete source, described above.
The earlier child packet remains separate evidence for this drawing provider.

## LOD control and display-analysis entry

`ogl_lod_control.cpp` recovers three complete renderer bodies, with 179 native bytes:

| Address | Native span | Bytes | Behavior |
| --- | --- | ---: | --- |
| `1001A580` | `1001A580..1001A5B8` | 57 | Set three LOD values from independently sampled copies of the public double argument. |
| `1001A5C0` | `1001A5C0..1001A5C6` | 7 | Return the real LOD float through ST0. |
| `1001A5F0` | `1001A5F0..1001A662` | 115 | Read the saved display analysis, or change modes, run the full benchmark, and restore the prior mode. |

The native renderer table points to these bodies at slots `BCh`, `C0h`, and `E4h`.
The query closes the real timing callback from `1001CCE0`.
The data source adds five complete scalar owners, with 28 bytes.
The three mutable floats at `10070FF8`, `10070FFC`, and `10071000` each retain their native initial value of one.
The two double scalars at `10066168` and `10066170` retain values 0.75 and 3.0.
The existing one and bias float owners are reused. No configuration or renderer-table owner is inferred.

The setter reloads the actual public double before each calculation and rounds each output separately through x87.
The detail and bias calculations use the original double input, including when the first float store rounds that input.
The query uses the ordinary Win32 ST0 result. The fixture composes both bodies with the actual full timing updater.

The analysis entry reads the force byte and captures the candidate mode before the profile callback.
Only exact profile success one returns immediately.
After failure or bypass, it samples the old-mode public word and retains that value across later callbacks.
It captures the renderer table before the height query, then reloads the candidate table before the width query.
Height remains an actual pending viewport argument during that width call.
The viewport slot is read from the retained renderer table after both queries.
After the benchmark, the restore call uses the current renderer table and the captured old mode.
The full benchmark result survives the restore callback.

The private packet is `.local/graphics/renderer-lod-control-v1`.
`check.py` and `audit.py` pass in Debug and Release.
Both scripts also pass with normal shared objects and exact current archive members.
The fixture links the actual setter, query, timing updater, unsigned divider, and reused data providers.
It checks finite values, NaN, infinity, independently rounded outputs, late public-word changes, table changes, pending height, and full return values.
Raw ten-byte ST0 comparisons also cover subnormal, signed-zero, quiet-NaN, and signaling-NaN patterns with MXCSR denormal controls both clear and set.
The profile reader, full benchmark, mode callbacks, and clock APIs are explicit fixture boundaries.
The timing and configuration buffers are fixture storage. They do not supply production owners.
The audit checks all native bytes, all five owner values, their original references and writable status, and the original renderer-table cells.
These checks cover valid Win32 calls with clear DF. Private-frame, fault-register, and unrelated scratch-register identity remain outside this scope.

The full benchmark `1001B0E0` and its former missing child subtree now have complete source, described above.
The earlier frontier packet retains the native spans that guided this recovery.
The nearby 317-byte body `1001C380` belongs to a separate branch, called at `10014866`.
No substitute benchmark body or private fixture adds recovery credit.

## Frame presentation and timing

`ogl_present.cpp` and `ogl_frame_timing.cpp` recover five complete bodies, with 1,049 native bytes:

| Address | Native span | Bytes | Behavior |
| --- | --- | ---: | --- |
| `10012A30` | `10012A30..10012BB6` | 391 | Update timing, draw optional overlays, swap buffers, clear when requested, and reset draw state. |
| `1001CCE0` | `1001CCE0..1001CF31` | 594 | Update the 120-frame timing history, cycle totals, frame rate, and renderer LOD scale. |
| `1001CCA0` | `1001CCA0..1001CCD0` | 49 | Initialize only the native timing fields and 120 time samples. |
| `1001A360` | `1001A360..1001A364` | 5 | Forward the native startup entry to timing construction. |
| `1001A370` | `1001A370..1001A379` | 10 | Construct the timing view at `10079F40`. |

The native initializer cell `1006A130` points to `1001A360`.
The timing constructor leaves the cycle history, cycle totals, average, and other holes untouched.
The source adds no timing-object owner or replacement startup table. The timing and configuration views remain unsized.
The data source defines two complete format strings, with 20 bytes, and eight independent float scalars, with 32 bytes.
The float addresses are `10065558`, `10065814`, `10065818`, `1006581C`, `10065820`, `100661AC`, `100661B0`, and `100661B4`.
The half and zero values use the existing canonical source names. Their former unresolved users now share those owners.
The existing one, double-half, and color-scale owners are reused.

Presentation samples its drawable again after overlay callbacks.
`SwapBuffers` runs before a fresh byte read from the actual public mask word and a fresh public color-pointer read.
Any nonzero mask byte requests the native clear path. The `SwapBuffers` result does not change that path.
Color conversion reuses the actual public mask DWORD as scratch, with the native alpha, blue, green, and red read order.
This preserves behavior when the color pointer aliases that public word.
Each channel rounds to float before `glClearColor`.
Both overlays retain the native pending red color DWORD and its adjacent zero DWORD through the existing color constructor.
The renderer table is retained before construction; the receiver is read again afterward.
The final draw-state reset uses the original captured owner.

Timing uses the canonical shared RTS timestamp provider and the existing renderer unsigned-divider provider.
Counter multiplication uses modulo-64-bit arithmetic. Time and timestamp differences retain their native DWORD carry and borrow behavior.
The counter and frequency failure paths use `GetTickCount`, with the native short-circuit order.
Intermediate seconds remain extended x87 values until their native float-store points.
Ten-byte private values preserve that precision across readable integer operations.
The code retains ordered low and high cycle-word stores and fresh index reads at the original points.
The final virtual query retains its ST0 result through the native ordered and unordered comparison branches.
Its renderer write uses a fresh global receiver after the callback.

Private evidence is in `.local/graphics/renderer-present-timing-v1`.
`check.py` and `audit.py` pass in Debug and Release.
The fixture links the actual unsigned divider, color constructor, and existing scale and math owners.
Its clock, system, formatting, state-reset, and virtual-query providers are explicit fixture boundaries.
Strong private import definitions keep both timing API paths under fixture control.
Checks cover constructor holes, the 120-frame wrap, carry and borrow, multiplication overflow, clock fallback, NaN branches, and renderer replacement.
A cancellation case retains residual bits `2F000000`; prematurely rounding the seconds value would lose that result.
Presentation checks cover overlays, pending color adjacency, a missing drawable, post-swap argument changes, low-byte tests, and mask-word aliasing.
The audit checks every native byte, all ten owners, native import names, and the original initializer and virtual-table cells.
These checks cover valid Win32 calls with clear DF. Private-frame, fault-register, and unrelated scratch-register identity remain outside this scope.

The final common Debug library, Debug checker, and Release library builds pass after the explicit mask-byte read correction.
`check.py --normal` and `audit.py --normal` pass against the current Debug and Release objects and archives.
The archive audit confirms unique current definitions for all five bodies, all ten owners, and the consumed canonical providers.
The final receipts are `normal-profile-check.json` and `normal-profile-audit.json` in the same packet.
`final-manifest.json` records those receipts and the private clock-import and fixture inputs.
The normal runs retain the fixture boundaries above. No production changes follow these checks.

The real timing-query slot `C0h` points to `1001A5C0`, recovered in the LOD section above with its real scalar owner.
The earlier timing fixture's virtual query remains an explicit test boundary with no recovery credit.
The full renderer table, timing storage, and renderer component remain separate closure requirements.

## Benchmark progress and GL state

`ogl_benchmark_progress.cpp` recovers three complete renderer bodies, with 1,080 native bytes:

| Address | Native span | Bytes | Behavior |
| --- | --- | ---: | --- |
| `1001C850` | `1001C850..1001CB3B` | 748 | Draw benchmark status, display detected memory and renderer strings, present, and restore benchmark state. |
| `1001CB40` | `1001CB40..1001CC73` | 308 | Select texture units, set GL state, and install the benchmark projection. |
| `1001CC80` | `1001CC80..1001CC97` | 24 | Pop the two matrices through one retained GL call target. |

This closes the progress dependency from texture-budget routine `1001C4C0`.
The matching data source adds eight distinct text owners, with 256 bytes, and spinner counter `1007A51C`, with four bytes.
The native writable section's zero-filled virtual tail proves the counter's initial zero value.
The relocation audit records each absolute reference to that scalar.
The animation bytes at `10066150` remain an unsized view. The source adds no animation, capability, or configuration owner.
The vendor, renderer, and driver pointer reads retain native addresses `10079F38`, `10079F28`, and `10079F2C` through the existing configuration view.
These reads do not establish that view's complete extent.

The status argument remains its actual mutable public word.
The body reads it after the first two text callbacks and samples the spinner counter again at that point.
The spinner character has native signed-byte extension. The counter increment and reset use DWORD arithmetic and an unsigned comparison.
Memory text changes from KB to MB only above 32,000KB.
Each identity string is read after the preceding callback.

The native text slot is `8Ch`, whose real table entry points to existing provider `10006DA0`.
Each call sends x, y, text, a by-value color DWORD, and a zero DWORD.
The font provider reads across the color and adjacent zero word.
A bounded inline assembly block calls the existing color-copy provider into that actual pending color word.
It retains the sampled table, reloads the renderer receiver after color copy, then reads the text slot from that table.
The surrounding source remains readable C++.

GL state setup retains the native sampled imports across callbacks.
It reloads capability counts, extension functions, and texture-unit bases at the original callback boundaries.
The initial texture-unit count and loop indices use signed comparisons.
Both projections read height before width and use signed x87 integer-to-double conversion.
The matrix restore routine retains its first pop target across the matrix-mode callback.

The private packet is `.local/graphics/renderer-benchmark-progress-v1`.
`check.py` and `audit.py` pass in Debug and Release.
The fixture links the existing color-copy provider, GLU bridge, and associated math data.
It checks pending color adjacency, palette changes, public status changes, fresh strings and renderer pointers, spinner overflow, and signed projections.
It also checks changed GL import slots, capability-count changes, absent extension functions, and the exact memory-unit threshold.
Formatting, initial renderer state, GL/GLU, and both renderer virtual slots are explicit fixture boundaries.
The fixture's capability, configuration, animation, and unused random storage do not supply production owners.
The audit checks all 1,080 native bytes, all text bytes, actual GL imports, native virtual-table entries, and the new scalar's initialization.
The existing texture fixture also passes after the shared progress declaration changes.
These checks cover valid Win32 calls with clear DF. Private-frame, fault-register, and unrelated scratch-register identity remain outside this scope.

Presentation at slot `48h`, whose native target is `10012A30`, is recovered in the presentation section above.
Its two stack arguments are mask zero and the black color pointer; native return `10012BB4` removes eight bytes.
The timing provider's entry reaches the normal `QueryPerformanceCounter` API before any incoming EDX use.
That progress fixture's callable presentation target remains an explicit test boundary with no recovery credit.
The full benchmark and renderer component remain incomplete.

## Benchmark texture creation and budget adjustment

`ogl_benchmark_textures.cpp` recovers two complete renderer dependencies, with 893 native bytes:

| Address | Native span | Bytes | Behavior |
| --- | --- | ---: | --- |
| `1001C620` | `1001C620..1001C847` | 552 | Create a benchmark texture, reuse its pixel buffer, and return its accounting result. |
| `1001C4C0` | `1001C4C0..1001C614` | 341 | Grow or shrink the benchmark texture list around its requested budget. |

Benchmark `1001B0E0` uses both providers. The budget routine also calls the texture creator directly.
The data source adds nine native owners, with 188 bytes:

| Addresses | Bytes | Owner evidence |
| --- | ---: | --- |
| `1007A50C`, `1007A510`, `1007A514`, `1007A518` | 16 | Four independent DWORD scalars: refresh count, cached width, cached height, and cached pixel pointer. |
| `100661A8` | 4 | The native x87 multiplier, with bits `BFAAC083`. |
| `10071584`, `10071598`, `100715B0`, `100715F8` | 168 | Two distinct status strings and two distinct diagnostic paths, including terminators. |

All four scalars occupy the original writable section's zero-filled virtual tail.
The native relocation audit records every absolute reference to these scalars and finds no interior target.
Full-width reads and writes establish their separate scalar identities. No enclosing array or adjacent state owner is inferred.
The text owners exclude alignment bytes. The configuration view remains unsized.

The texture creator captures height before width, then preserves those initial values across callbacks.
It reads the output pointer after any cache-release callback and retains that pointer through later calls.
The allocator writes the actual public width argument word.
Only a newly allocated buffer triggers the later public height-word reload.
The byte pattern uses the native modular multiplication and increment order.
The texture parameter import is sampled once for its four calls.
The early GL-error path leaves the generated texture name intact. Later failures delete the texture and clear its captured output slot.

The accounting path converts the size provider's full DWORD as an unsigned value before x87 multiplication and truncation.
Its result is `1 - truncated_low_word`, with DWORD arithmetic. It is not a normalized success flag.
The budget routine retains captured count and budget pointers while it reloads public array and target words at the native callback boundaries.
Shrink uses strict unsigned budget comparisons. Growth uses the native signed capacity comparison.
The refresh counter uses its previous signed value, then clears the counter after the progress callback when required.

The private packet is `.local/graphics/renderer-benchmark-texture-v1`.
`check.py` passes in Debug and Release, with strict Windows and compiler-runtime import checks.
It composes both new bodies with the actual existing x87 truncation provider and math data.
It checks public argument writes, conditional reloads, pointer and array replacement, GL failures, unsigned accounting, and signed index and counter cases.
It also checks strict shrink thresholds and callback changes to the count, budget, target, and future array words.
GL, GLU, memory, error, accounting, and progress calls use explicit fixture boundaries. Unused random state is fixture storage.
`audit.py` checks both complete native spans, all text bytes, the multiplier bits, original import targets, and scalar initialization evidence.
The normal archive audit checks the existing canonical memory, error, accounting, and x87 providers.
These checks cover valid Win32 calls with clear DF. Private-frame, fault-register, and unrelated scratch-register identity remain outside this scope.

Progress renderer `1001C850` is recovered in the progress section above.
Its native call uses an ECX receiver and one stack status-string argument; its return removes that argument.
The full benchmark and renderer component remain incomplete.

## Display-analysis profile reader and writer

`ogl_display_profile.cpp` recovers two complete renderer bodies, with 880 native bytes:

| Address | Native span | Bytes | Behavior |
| --- | --- | ---: | --- |
| `1001AAA0` | `1001AAA0..1001ACBC` | 541 | Read display dimensions, texture size, full-screen state, and PolyRate. |
| `1001AE30` | `1001AE30..1001AF82` | 339 | Write the display analysis and return the full profile-save result. |

The reader serves native startup method `1001A5F0`, through call `1001A606`.
Benchmark method `1001B0E0` calls the writer at `1001C0BA`.
Those larger methods remain separate recovery dependencies.
The matching data source defines 27 distinct native text objects, with 453 bytes, including terminators.
Each object has its own native address. Equal text at different addresses keeps separate storage.
Alignment bytes remain outside these owners.

The reader samples its public provider argument after the first successful integer read.
It retains that receiver, reloads each vtable, and compares fresh configuration fields after the dimension callbacks.
For height and pixel depth, it captures the table before the configuration store, then loads the slot after that store.
Failed integer reads reset the native scratch word before destruction.
Earlier configuration writes remain visible on failure. A negative, nonzero texture size is valid.
The reader compares a normalized configuration flag against the renderer's raw full-screen byte.
The writer normalizes that same raw byte before its integer setter call.

The reader requires nonempty PolyRate text. Its fallback uses the existing unsized default view at `1007A529`.
The writer uses native format `%.2f` at `100714A8`.
It samples the float after preceding callbacks, expands it through x87, and sends the full double argument to formatter `10059E2E`.
It captures the full save result before profile destruction.

Both bodies call the existing canonical RTS directory, profile, setter, and save providers.
The native import-name and export-target check covers these bindings; no original RTS import remains in these new source objects.
The real mode table at `10065798` starts with `1000A810`, `1000A820`, and `10022900`.
Each native target loads one DWORD from its ECX receiver and uses plain RET.
They do not consume incoming EDX or stack arguments.
The existing source leaves supply these targets; this batch adds no leaf credit or mode-table owner.
Native allocation at `1000A41C..1000A45E` installs this table on a 16-byte mode object and stores its three dimension fields.

Private evidence is in `.local/graphics/renderer-display-profile-v1`.
`check.py` passes in Debug and Release with strict Windows and compiler-runtime import checks.
The fixture covers every read and write failure position, sentinels, scratch resets, delayed provider-home mutation, and callback field changes.
It also covers vtable replacement, the full-screen byte distinction, defaults, empty text, double arguments, and full save results.
One case links the actual existing dimension leaves.
Other profile, directory, numeric, and formatting boundaries use explicit fixture providers.
`audit.py` checks all 880 native bytes and all 453 text bytes against the original renderer.
These checks cover valid Win32 calls with clear DF. They do not prove identical private frames, fault registers, or unrelated scratch registers.

The common Debug library, Debug checker, and Release library builds pass.
`check.py --normal` passes against the current Debug and Release objects, with fixture build and run exit codes zero.
`audit.py --normal` confirms unique current archive members for both new bodies, all text owners, and the consumed canonical providers.
It also checks the actual dimension-leaf object and its three native four-byte bodies.
The final receipts are `normal-profile-check.json` and `normal-profile-audit.json` in the same private packet.
The normal checks retain the fixture-provider limits above. No production source changes follow these checks.

The configuration view at `10079ED0` remains unsized.
Native code at `1001A380` copies seven DWORDs to interior address `10079EF0`.
That copy proves only offsets `20h..3Bh`; it does not establish the enclosing storage extent.
The constructor's observed fields also do not prove that extent.
No configuration owner or complete renderer-link claim follows from this batch.

## Profile format-address native contract

The helper at `10015D60..10015D65` loads address `10070D4C` into EAX, then uses plain RET.
It reads no argument or target data. It preserves the other registers and incoming flags.
The genuine HIGHLOW operand is at `10015D61`. The address boundary has no proven type, extent, or source owner.
Three bounded export-call windows retain 83 bytes and 31 instructions, including the calls to formatter `10059E2E`.
These windows do not prove complete export-wrapper behavior.
The receipt is `.local/graphics/renderer-profile-format-address-contract-v1/audit-01.json`.
Its SHA-256 is `4ad611b108812025ebcbd740ce8da22567ed56b9bf91f261b18eb578956ef422`.
Root checked fifteen input identities, the original bytes, three export cells, and all 109 relocation blocks.
All 67 changed-input controls passed. No source implementation or recovered-function credit follows.
The first private readable hypothesis now compiles to the expected six-byte body and address relocation in both configurations.
Its compiler receipt SHA-256 is `bdf3f1ee844afe030f3aed9f545fdce904bb9e7cb05c812a2652b3de6600870b`.
The complete private objects now pass the native-body and physical-object checks in both configurations.
The qualification receipt SHA-256 is `65327fb0516f442982a6aa1e0a3c519490bb71bf9b01b6954543c292c62ba713`.
It retains 69 input records, both complete objects, and 46 changed-input controls per configuration.
These private checks alone supplied no source credit.

### Normal format-address helper adopted

The source is `src/graphics/profile_format_address.cpp`, with its address-only declaration in the matching header.
The fixed normal Win32 Debug and Release builds pass with zero warnings and zero errors.
Both complete objects retain the native six-byte body, plain RET, and genuine DIR32 operand at offset one.
The sole unresolved array reference binds to native address `10070D4C`. No storage owner or data read enters the function.
The native register, flag, stack, and fault requirements remain intact.

The normal receipt is `.local/graphics/renderer-profile-format-address-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `028e274a92beccd9232cc9d709d8c92c5abb68116a245d9ccfcc7b7e7ba386a4`.
Root and independent review agree with all 13,584 input identities and both complete physical objects.
Each archive adds one member and retains all 1,716 old non-MASM payloads exactly, including `game_main.obj`.
The same eleven named MASM members differ only within their four-byte timestamp allowance.
The receipt retains 27 changed-input controls per configuration and two source-delta controls.

Final preservation is `.local/graphics/renderer-export-preservation-prep-v1/runs/root-46/process-receipt.json`.
Its SHA-256 is `1ea6b3e0a10808c1af786811cc6fc7323f0268451be97cf20d19496ccbe0f88c`.
Root and independent review agree with all 4,007 source/copy pairs and 8,014 own identities.
The first preservation command failed on a malformed digest before inventory creation. Its failure and separate correction remain local.
No source backdating, compiler retry, weaker object check, restoration, or runtime execution follows.

The source inventory now contains 502 renderer bodies, 756 graphics bodies, and 3,943 project bodies.
The source comment retains its exact private-hypothesis wording to preserve the qualified bytes.
Original C++ types, complete data extent, storage ownership, export wrappers, final linkage, and renderer compatibility remain unproved.

## Profile formatter provider boundary

The provider assessment checks six retained native bodies against original renderer bytes, including formatter `10059E2E` and engine `1005B913`.
The formatter initializes only four stream words. The other words retain ambient stack bytes.
The engine changes its actual public format and argument-cursor words across output operations.
Flush `1005C6FC` also reuses a public parameter word for the write count.

The private assessment is `.local/graphics/renderer-profile-formatter-provider-assessment-v1/ASSESSMENT.md`.
Its SHA-256 is `4A192178F869CFC9B4C62397FB6301AD9CF2C96FD8B515A7EDDEAD802C7AEFC8`.
Earlier bounded comparisons exclude arbitrary frame aliases and faults. They do not prove unrestricted provider preservation for the rejected profile wrapper.
The mutable public words and actual saved frame remain substantive proof boundaries.
The separate engine ledger checks all 595 existing rows and selects continuation `1005BAAF..1005BAF5`, with 71 bytes and 24 rows.
After its first output call, the native code reads through actual EDI before argument cleanup.
It then overwrites the public format word and freshly samples the stream word for the next output packet.
The current objects now have a separate bounded physical comparison of that complete continuation.
No source variant, compiler run, implementation credit, or component qualification follows.

### Current formatter continuation mismatch

The comparison uses the unique `ogl_crt_format.obj` member from each accepted baseline archive, not the earlier private objects.
Root and independent review match both current objects, complete archive hashes, and the selected continuation bytes.
Debug cleans the three-word packet before its next byte read. Native code reads that byte before cleanup.
Debug also accesses compiler-private cursor and packet-pointer words instead of the native direct bindings.

Release retains read-before-cleanup but uses actual ESI instead of native EDI.
It also loads a saved packet-pointer copy before cleanup, then publishes through that copy rather than actual EBP directly.
These measured register, extra-access, and fault-order differences contradict unrestricted native physical equivalence.
They do not prove an ordinary balanced-output runtime error.

The private comparison is `.local/graphics/formatter-engine-current-public-word-comparison-v1/COMPARISON.md`.
Its SHA-256 is `a79f2b7fd60734bc3e49876e4cf5b5165fb2968462c436642b4beba0bbc4d9ae`.
The historical bounded comparisons retain their original frame, alias, and fault exclusions.
No source change, compiler retry, normal build, inventory change, or component qualification follows.

### Writable classification state

The initial classification table has no lead-byte bits, but that fact does not make the selected continuation permanently unreachable.
Original output store `1005C064` can change a classification byte through an aliased writable stream cursor.
A conditional native sequence writes `80h` to `10072A2D`, then observes the changed lead-byte bit for character `41h`.
This witness uses the genuine output provider. It does not prove ordinary caller reachability or a runtime failure.

The evidence is `.local/graphics/formatter-classification-publication-v1/EVIDENCE.md`.
Its SHA-256 is `fb13308e86e034be8100e9abceb4fff35aa580312f8b9df14f3815ad7b19d017`.
Moving one cleanup instruction does not repair the current engine's separate frame, register, and pointer-binding differences.
No narrower unchanged-table contract, source variant, normal build, or component qualification follows.

### Actual formatter caller packets

The retained formatter caller review matches 570 original bytes across fourteen actual call packets.
Two diagnostic float packets were absent from the decompiler call catalog.
Both convert a sampled float to an eight-byte stack double before calling formatter `10059E2E`.
Their continuations use different cleanup and fresh-global-read order.
Other callers pass characters, strings, integers, or literal text, with different pending words.

The note is `.local/graphics/formatter-native-caller-packets-v1/PACKETS.md`.
Its SHA-256 is `bc411cc8bbb6ca2659f9f7fff7f51932436b4f8964fb679ef5f8b71bc5c61e59`.
The adjacent `TOTAL-CORRECTION.md` corrects its aggregate 670-byte claim. All fourteen individual extents and hashes match the original PE.
These packets require the direct double capture and float-conversion callback, not an integer-only formatter model.
The review adds no caller-reachability guarantee, source variant, build, inventory credit, or component qualification.

### Native float callback packet and binding

The float path directly reads two DWORDs after it publishes the advanced public cursor.
It does not call QWORD reader `1005C0FF`, which belongs to the separate 64-bit numeric path.
Five callback words remain pending during the first fresh flags read after the callback.
The initial formatter cell `100727F4` points to trap `10060355`, not the actual formatting dispatcher.
Binder `10059514` publishes dispatcher `1005AA16`. This writer alone does not prove complete startup traversal or an immutable target.

The contract is `.local/graphics/formatter-float-callback-boundary-v1/CONTRACT.md`.
Its SHA-256 is `cfa952712622a3126d96bbdae560b681a453c6a2f322200becbb5fe6fc870c9b`.
The retained review matches 200 native bytes across the packet, dispatcher, binder, and trap windows.
The separate fixed-provider contract now covers that provider and its first three dependencies.
No current-object qualification, source variant, implementation credit, or drop-in renderer claim follows.

### Fixed float provider and public-word mutations

The native review matches 463 original bytes across fixed provider `1005A887`, converter `1005FDB7`, rounder `1005FD40`, and renderer `1005A8DC`.
The fixed provider accumulates eleven argument words before one cleanup.
It freshly reads public precision after conversion and public buffer after rendering.
The final buffer read precedes cleanup and replaces the renderer result in EAX.

The rounder overwrites its public output-pointer word with the count, then decrements that word for each copied digit.
Current source uses a local count instead.
The converter uses two MOVSD instructions and one MOVSW instruction without CLD.
A forward ten-byte copy describes only the DF=0 case.

The contract is `.local/graphics/formatter-fixed-provider-boundary-v1/CONTRACT.md`.
Its SHA-256 is `4a5815d1f9d729d1f83080d00f91e84e67ac2da4157a0327c9e31dfae4c17d4b`.
Root independently matches all retained contract bytes with the original renderer.
Converter providers `1005FE13` and `10063624` remain concrete dependencies.
No new object measurement, compiler trial, source change, or component qualification follows.

### Double-extension public packet

The retained review matches all 182 native bytes and seventy instructions of double-extension provider `1005FE13`.
The provider replaces its second public argument word with a sign mask before its remaining input reads.
Its late sign read follows the output stores and can observe their aliases.
The digit converter's second POP ECX then consumes that changed packet word, not the original input pointer.

The contract is `.local/graphics/formatter-double-extension-boundary-v1/CONTRACT.md`.
Its SHA-256 is `fc74b26ad924b9f0a2c92fdd4155416246c82ffb7c97d1c5c8fb48845949f756`.
Root independently matches the complete retained bytes against the original renderer.
Current C++ does not express the public-word mutation. No current-object comparison occurs here.
Numeric provider `10063624` remains a separate dependency, and the upstream x87 operations remain required.
No source change or renderer qualification follows.

### Extended-digit public packet

The next numeric provider `10063624..100638B7` contains 659 checked bytes, 232 rows, and ten direct call sites.
It reuses the public output-address word as an eight-iteration counter, then as the digit cursor.
It also reuses the public precision word as the digit-loop counter.
Three MOVSD instructions overwrite public input words without CLD.
With DF one and an intact frame, those stores reach the saved EBP word and return word.

Four digit-provider calls accumulate five argument words before cleanup.
The body freshly reads the digit and cursor before that cleanup, then changes both public counters before the output-byte store.
Its immediate loop branch uses the earlier DEC flags, not a count reread after that store.
The ordinary return freshly reads local status rather than returning an unconditional literal one.

The contract is `.local/graphics/formatter-extended-digits-boundary-v1/CONTRACT.md`.
Its SHA-256 is `c45bb5a5ccbbaa2d6d1f49b2853ef06e7c54e4da67a19d11284bd4ec94e6db03`.
Root separately matches every original byte, all retained instruction addresses, and the ten direct call targets.
Scale provider `10063F62` remains the next finite-value boundary. The other numeric and string providers remain unresolved.
These source requirements do not measure or qualify the current emitted object. No implementation credit or complete renderer follows.

### Decimal-scale public exponent

Scale provider `10063F62..10063FDE` contains 124 checked bytes and 52 rows.
It negates a negative exponent in its public argument word, then shifts that same word during table traversal.
Its mode-zero WORD store precedes another exponent read, so an alias can change loop entry.
Its factor copy uses three MOVSD instructions without CLD.
With DF one and an intact frame, that copy overwrites the saved EBX and ESI words.

The factor-address push precedes the fresh public value-pointer read for multiplier `10063D42`.
Two POP instructions consume the pending arguments before a fresh public exponent comparison.
The current source's local exponent and forward copies do not establish those native effects.

Both writable table initializers match all 87 original DWORDs, or 348 bytes each.
The native body has no table bound check. A source comment about constrained callers does not prove a complete caller range.
The contract is `.local/graphics/formatter-decimal-scale-boundary-v1/CONTRACT.md`.
Its SHA-256 is `4a4ad4e6987d0ff2d6dc258114414ec642cb879dad4de69a5fed5bbcad651303`.
Root separately matches every native byte, all 52 retained rows, and both table initializers.
The multiplier remains unresolved. No current-object equivalence, source adoption, or implementation credit follows.

### Extended-multiplier public words

Multiplier `10063D42..10063F62` contains 544 checked bytes and 177 retained rows.
It replaces its public left-pointer word with an exponent accumulator and its public right-pointer word with the diagonal counter.
The original pointers survive in actual ESI and EBX, not in those public words.

Its carry packet pushes the accumulator address and product before it reads and pushes the actual accumulator value.
Its shift paths update the public exponent or counter before the pending argument POP.
The zero-left path stores only the exponent WORD. Other zero paths use three separate DWORD stores.
Normal output writes alternate with fresh local-product reads, so a complete output snapshot does not express that order.

The contract is `.local/graphics/formatter-extended-multiply-boundary-v1/CONTRACT.md`.
Its SHA-256 is `23989318ed0015165360e08ee285d7bb9e1f76f9eb682a401c289f07b6fbd2aa`.
Root separately matches all original bytes, instruction addresses, and three genuine call targets.
The later carry and shift contracts close those three immediate native providers, not their current source implementations.
These native requirements do not qualify current object bytes or a complete renderer. No source credit follows.

### Carry-helper stack and output order

Renderer helper `10063483..100634A4` contains 33 checked bytes and fifteen retained instructions.
It reads the left word before PUSH ESI and reads the right word after that save.
The carry route adds a real PUSH 1 and POP EAX. The no-carry route skips that stack access.
It reads the output address late, restores actual ESI, then stores the sum before RET.
The selected CMP supplies return flags. No instruction changes DF.

The contract is `.local/graphics/formatter-carry-helper-boundary-v1/CONTRACT.md`.
Its SHA-256 is `7fd8695e1b34ad77e9c0c13a0106ddcffb22af74fc286c9a0319063a14cbbc45`.
Root separately matches all original bytes and fifteen retained rows.
This closes the multiplier's carry helper. The later shift contract closes its two other immediate native providers.
No compiler, runtime execution, new implementation credit, or complete formatter qualification follows.

### Multiplier shift-provider stack order

The left and right shift leaves contain 46 and 45 checked bytes, with 21 retained instructions each.
Both read the public address before two saves. Their input reads follow those stack writes.
Both restore actual EDI before their final output stores, then restore ESI before RET.
Their final OR flags describe different result limbs, not the whole 96-bit value.

The contract is `.local/graphics/formatter-shift-helpers-boundary-v1/CONTRACT.md`.
Its SHA-256 is `10c637320e8986b2242518fddcbdfc4655219b75ed20ebc4c8721d7db173517e`.
Root separately matches all 91 original bytes and 42 retained rows.
The genuine multiplier packet keeps the product separate from these saves under the intact frame layout.
Its caller ADD or DEC replaces the helper's arithmetic flags.
No emitted-object comparison, source credit, or complete multiplier qualification follows.

### Alternate renderer component frontier

The DirectX bind-and-lifetime route remains missing from the recovered source.
Its bind export is `rend_dxg.dll!rendererBind`, ordinal forty, at `10009560`.
The selected route includes initializer `10026D40`, constructor `10009230`, destructor `10009480`, and unbind `100095D0`.
Their catalog sizes total 1,210 bytes. These are not instruction-qualified implementations.
The initializer precedes renderer construction and is the first missing provider contract.

The selection is `.local/graphics/alternate-renderer-frontier-v1/report.md`.
Its SHA-256 is `7e4ddee92f0298da303a05567265e89dd6d3e0399443e7fae71686e4fdaa5724`.
Root checks all thirty current input records, both named-export maps, and twelve original byte windows.
The maps contain 41 DirectX names and fifty renderer-service names, with distinct bind, unbind, state, and table anchors.
Existing OpenGL definitions do not replace either component. No replacement DLL target or component qualification follows.

### First DirectX capture and preserved endpoint failure

The first five-window phase stops after four successful decoder commands.
The destructor ends with a genuine jump to `10009520`, but the packet incorrectly requires a final RET.
Unbind `100095D0` never starts in that phase. The failed packet, predicate, manifests, and outputs remain unchanged.

The failed receipt is `.local/graphics/alternate-renderer-frontier-v1/native-capture-01/result.json`.
Its SHA-256 is `2401e38c3097f6b96405b4766f628706774c7b24384bb495f8cd005a1b737439`.
All 42 input records, the manifest identity, and eighteen outputs match current files.
Root and independent review match four retained instruction windows against 1,166 original bytes and 304 instructions.
Only the first three windows enter the failed receipt's completed-span list.

The adjacent `FIRST-NATIVE-RESULT.md` records the endpoint diagnosis and actual receiver handoff.
Its SHA-256 is `43cea4f061a3b8c2589fc09eb3a15089f7d479caa8b9cfa75889a0bc272b884a`.
The later separate capture checks the 52-byte tail target without another read of the four earlier windows.
The separate 85-byte initializer teardown remains an explicit dependency.
No decoder retry, source implementation, component qualification, or recovery credit follows from this first result.

### Retained DirectX audit and first unbind capture

The pure audit checks all 65 frozen inputs and the four retained windows, without a decoder or compiler.
It checks three actual RET endpoints and the destructor's exact jump from `100094EF` to `10009520`.
Three changed-endpoint controls fail. The original failed phase remains failed.
The receipt is `.local/graphics/alternate-renderer-frontier-v1/retained-four-audit-01.json`.
Its SHA-256 is `4af9914fcc874c4c03d09007ccf932e5e54008b45718a2449c9fa4818f3eafd8`.

The separate first capture checks unbind `100095D0..100095FC` and tail `10009520..10009554`, totaling 96 bytes.
All 67 frozen inputs remain unchanged. Both decoder commands return zero with empty stderr.
The receipt is `.local/graphics/alternate-renderer-frontier-v1/native-unbind-tail-01/result.json`.
Its SHA-256 is `66500eedf189f007b134fa2a733beac03c51c7f160d034acf970352cc7a3f566`.

Unbind calls teardown before it reads the singleton, then conditionally calls the destructor and free provider.
The tail decrements a nonzero reference count and conditionally calls the child's first virtual method with argument one.
The caller's subsequent cleanup and actual saved-word effects remain native requirements.
The adjacent `UNBIND-TAIL-CONTRACT.md` records the actual post-provider ESI and saved-word reads, without an unconditional preservation claim.
Its SHA-256 is `69f8ceaedd8e0229fa8b8efbe0070d6b05cc4f6d03d3bf7396579bed1343dfce`.
The later teardown/free capture checks those immediate boundaries separately. The virtual provider remains unresolved.
No readable implementation, replacement DLL, or function credit follows from this unbind capture.

### Native DirectX teardown and free import bridge

The first teardown capture checks `10026EE0..10026F35`, containing 85 original bytes and 22 instructions.
All 87 frozen input identities remain unchanged. The sole decoder command returns zero with empty stderr.
The receipt is `.local/graphics/alternate-renderer-frontier-v1/native-teardown-free-01/result.json`.
Its SHA-256 is `9ce683941e2c7262e87d9143f7c5f3739c8075d969f23fb8f52d6e47c3cce69c`.

The helper reads globals `100B6AA4`, `100B6AA8`, and `100B6AAC` in order, with conditional release calls between those reads.
Only after those calls does it clear all three globals. A cached array or early per-slot clear changes this order.
The three direct calls reach `100073D0`. Its later first capture checks that provider separately.

The six-byte bridge at `100603C0` contains `FF2518520910`, a jump through IAT `10095218` without another return-word push.
Pure original-file checks bind that slot to named import `rts.dll!?_memFree@@YAXPAX@Z`, with hint 152.
The original HIGHLOW relocation at `100603C2` covers its address operand.
The original RTS map supplies that exact name at ordinal 153 and address `1000C5B0`, without forwarding.
The adjacent `RTS-FREE-EXPORT-WITNESS.json` retains the EAT and name-table bytes.
Its SHA-256 is `449764f9afec83d0c5882687fef57de8709f066cd439b960ded020f9e981566e`.
The adjacent `TEARDOWN-FREE-CONTRACT.md` records the fresh reads, conditional packets, late clears, and provider residue.
Its SHA-256 is `414bc96937c0e1137793b31b0cdb455ed5f0b3f659c7cb734a94a087df072f99`.
This evidence does not select the actual loaded module, implement the RTS provider, or qualify a replacement DLL.
Earlier failed and successful capture records remain unchanged. No source implementation or function credit follows.

### Native DirectX reference-release provider

The first capture checks `100073D0..100073F5`, containing 37 bytes and eighteen instructions.
All 104 current input identities and six outputs match. Both branches reach captured instructions, and the decoder returns zero.
The receipt is `.local/graphics/alternate-renderer-frontier-v1/native-release-100073d0-01/result.json`.
Its SHA-256 is `977cc8d177ab41dbb3c05e1bfe9fc9e32c5899bc2910b99253fe48a6758107f8`.

The nonnull route decrements the count, copies it to EAX, and stores it before TEST and signed JG.
A signed-positive result clears only AL. Other decremented values reach a virtual slot at table offset four.
The target read follows PUSH one. Expected return balance requires the actual provider to consume that public word.

Null and virtual-return routes set only AL to one. No normalized full-DWORD Boolean result follows.

The adjacent `RELEASE-PROVIDER-CONTRACT.md` records the store-fault flags, actual provider residue, partial returns, and stack aliases.
Its SHA-256 is `4d6ee7848e6d95fd5ee941f23f2d3f51ec22a86faba8be598963223ca7ab71c9`.
The actual virtual provider remains unresolved. No source implementation, object ownership, or replacement DLL qualifies.

### Conditional DirectX pool publication target

The retained initializer writes table anchor `10097D98` before each corresponding publication to `100B6AA4`, `100B6AA8`, and `100B6AAC`.
The third success jump skips its failure-only ESI clear.
Original table offset four contains `10028140`. All six store operands and both table cells retain actual HIGHLOW relocation records.
This establishes a conditional release target, not an always-valid target or a complete table extent.

The contract is `.local/graphics/alternate-renderer-frontier-v1/POOL-PUBLICATION-CONTRACT.md`.
Its SHA-256 is `f3968319035de5ea71ae8795b8e6c9a2b70137072976e7e051bf5f9ae528279f`.
The adjacent witness retains thirteen unchanged inputs. Independent review agrees with the original bytes and relocation records.

Post-publication helper `10026F40` remains the next preservation boundary.
Helper `100280F0` separately blocks the earlier allocation-to-publication register relation.
The target `10028140` has no retained catalog extent. No guessed body, runtime, source implementation, or function credit follows.

### Native DirectX publication helpers

The first capture adds 98 original bytes and 33 instructions across helpers `10026F40` and `100280F0`.
All 120 input identities, ten outputs, exact commands, and two successful decoder terminals match.
The receipt is `.local/graphics/alternate-renderer-frontier-v1/native-pool-helpers-01/result.json`.
Its SHA-256 is `e8de151601f72ddb98a0cb61c54423fda078e3686a32cf4b74674ead2de1013d`.

The twenty-five-byte leaf performs six DWORD stores and one byte store in order.
It directly preserves live ESI, EBX, and EDI, which closes that earlier local register gap.
Its stores can still change saved or return words through aliases.
The seventy-three-byte helper makes three virtual calls, with fresh global and public-word reads between providers.
Its first two arguments use live x87 multiplication and FSTP. The third argument retains raw DWORD bits.

The adjacent `POOL-HELPER-CONTRACT.md` records the actual stack packets, flags, x87 state, and provider cleanup requirements.
Its SHA-256 is `c99f37eb07dd8f49c2429877f6132a08da2da3d9bf6401ee061e1e4843271790`.
Independent review agrees with all original bytes and nine actual HIGHLOW relocation records.
The secondary table supplies conditional target `10028110`, distinct from release target `10028140`.
Neither target receives a guessed catalog extent. Complete provider and publication preservation remain unproved.

No source implementation, runtime, inventory increase, or component qualification follows.

### Native DirectX constructor child

The first child-provider capture checks 91 bytes at `10011590` and 57 bytes at reached helper `10061130`.
All 54 instruction rows match the original DirectX image. Both decoder terminals return zero.
Root and independent review check all three conditional targets, both calls, and both provider returns.
The receipt is `.local/graphics/alternate-renderer-frontier-v1/native-constructor-provider-01/result.json`.
Its SHA-256 is `c6ecfd3fc276078bafcb52f98167fc70ceab670561d8f44013950ea0e3723e43`.

The provider requests `1D5Dh` bytes through genuine allocation bridge `100603C6`.
Two separate guards test the allocator result and its later output-word sample.
The loop writes three zero DWORDs per sixteen-byte step for 256 steps. Each fourth DWORD remains untouched by that loop.
The helper performs sixteen ordered stores and explicitly leaves EAX at its destination, ECX zero, and EDX `3F800000h`.
Two original HIGHLOW operands bind the separate header stores to anchors `10097510` and `100974DC`.

The adjacent `CONSTRUCTOR-PROVIDER-CONTRACT.md` retains actual allocator-return stack positions, saved-word aliases, partial stores, flags, and faults.
The parent later writes returned EAX through actual `[ESI+9DCE]`.
Its receiver does not receive an assumed preservation guarantee.
No class identity, storage owner, source implementation, function count, or complete component qualifies.

### First DirectX matrix proposal rejected

The first readable proposal for `10061130` uses sixteen ordered volatile DWORD stores without a class or storage owner.
Both fixed compiler commands pass, but each emitted body contains 114 bytes instead of native 57 bytes.
The first store precedes the destination capture in EAX. Native captures EAX and establishes EDX, ECX, and XOR flags first.

The candidate retains destination ECX, incoming EDX, and incoming arithmetic flags through return.
Those differences also affect intermediate faults. Equal ordinary matrix values and destination EAX do not repair them.

The complete-object receipt is `.local/graphics/dxg-matrix-10061130-readable-v1/inspection-01.json`.
Its SHA-256 is `687683b9a41493189d4508fadcccd784584067dd6e4dc97f2971cb43979048ca`.
Root and independent review check 274 current observer identities, complete objects, and eighteen emitted instruction rows without another decoder.
The adjacent `FIRST-RESULT-REVIEW.md` records the rejection and separate diagnostic corrections.
No source variant, compiler retry, canonical implementation, normal build, function credit, or complete renderer follows.

### Native global publication and lifetime target

A manual original-byte check covers publisher `100535F0`, thunk `10053620`, and dispatcher `10053640`, with eighty bytes and eighteen instruction rows.
The constructor reaches the publisher. The destructor reaches the dispatcher through the thunk.
No additional decoder runs, and the earlier failed whole capture remains failed.

The publisher performs four ordered global stores and changes only AL to one before its return.
It preserves the prior import's ESI register, not an assumed original receiver or immutable memory.
The dispatcher freshly decrements global `100C56B8` after its conditional provider call, rather than decrementing the earlier ECX sample.
Its return retains partial-AL behavior and actual provider register and flag residue.

The evidence is `.local/graphics/alternate-renderer-frontier-v1/GLOBAL-PUBLICATION-NEXT-PROVIDER.md`.
Its SHA-256 is `f67f1a256661d3c7e4abda8c725db116d58a403e5cb937acb1852f39f03d26aa`.
Root checks every manual instruction byte and the separate thunk against the original DirectX image.
Loaded relocation binding, complete storage owners, actual aliases, and transitive provider behavior remain unqualified.

The next substantive body is `10053660`, reached by the dispatcher's actual CALL at `10053651`.
Its catalog extent is 204 bytes, but its complete native instruction partition remains missing.
No source implementation, matrix retry, inventory credit, or complete renderer qualification follows.

### Native DirectX global teardown

The first capture checks `[10053660,1005372C)`, with 204 original bytes and 68 instructions.
All eight conditional targets reach internal instruction starts. The sole RET is `1005372B`.
The receipt is `.local/graphics/dxg-global-teardown-10053660-capture-v1/llvm-01/result.json`.
Its SHA-256 is `f38b34579a68c2f5cde0ed0cd5a358fbebbd09f2f9bf5d2789d973565233c65a`.
Root and independent review check all 72 input identities, six outputs, exact manual boundaries, and all call and REP sites.

Each indirect call reads its table before PUSH and its slot-eight target after PUSH.
No caller cleanup follows those calls. Provider cleanup, actual returned ESP, EBX, and ESI remain native requirements.
Each loop advances actual provider-left ESI and uses a signed endpoint comparison.
The global stores use actual EBX, not an assumed zero after every provider.
Each REP retains its own DF, ES, memory-alias, and fault obligations, without a local CLD.

The XOR at `10053700` establishes full EAX zero before the final REP pair and publisher call.
Along the retained publisher body and ordinary continuation, full EAX therefore equals one.
Independent packet review caught the earlier plan wording before either phase. A separate addendum retains that correction and original identity.
The old failed graphics capture remains failed, and the accepted library remains unchanged.
No canonical source, owner, matrix retry, inventory credit, or complete drop-in renderer follows.

### Native DirectX record-output creator

The first capture checks `[100537D0,1005384C)`, with 124 original bytes and 52 instructions.
Four conditional branches and one JMP reach internal instruction starts. Both bare RETs remain separate.
The receipt is `.local/graphics/dxg-record-create-100537d0-capture-v1/llvm-01/result.json`.
Its SHA-256 is `9078fc6267cb656f226c29df4fd33fdb05dfd2248c086548d2708d6c3606a360`.
Root and independent review check all 89 input identities, six outputs, complete manual boundaries, and nine controls.

The field-`8E` read occurs before the later null test. The zero route also reaches a table read through zero EAX.
The output-address PUSH precedes the third public-word read, and the slot-`5C` target read follows all six argument pushes.
At provider entry, ECX contains shifted second-word bits, not a proved object receiver.
No caller adjustment removes the six public words after the provider returns.
Actual provider cleanup, register state, output writes, and target binding remain open.

The successful route stores actual provider-left EDI, EBX, and zero through actual ESI, in native order.
Both epilogues change only AL and retain the provider result's upper EAX bytes.
The adjacent `NATIVE-CONTRACT.md` retains the full packet, flags, saved words, aliases, and individual fault epochs.
Its SHA-256 is `a5dcd82bb02637177767a2cf16213564404fdfdd71af3203e6bc78b99fe7b226`.
No canonical source, external interface identity, output owner, inventory credit, or complete renderer follows.

The next provider-origin candidate is `10007EE0`, whose catalog gives 838 bytes.
Selected original bytes pass a field-`32` output address into an indirect slot-`3C` packet.
The actual returned table and later slot-`5C` target remain unbound.
The private trace is `.local/graphics/dxg-record-create-100537d0-capture-v1/PROVIDER-ORIGIN-FRONTIER.md`.
Its SHA-256 is `75f999b8e2c8acb3182913063fc0e049c4ca10359d36edd9519989f9a437826d`.
This selected-byte witness does not qualify the complete producer or identify an external interface.

The retained DirectX exports lack its complete mnemonic listing. Coincident OpenGL addresses do not supply that evidence.
A selected static export still needs a separate script and preservation review before any Ghidra phase.

### Private Renderer project copy

The selected-export route now has a complete private project copy at `analysis-local/dxg-field32-selected-export-v1`.
It contains the marker and entire Renderer tree: fourteen files, eight tree directories, and 43,452,645 payload bytes.
All copied payloads and membership match the original, with distinct new copy timestamps and inodes.
The original project retains every recorded file and directory identity.

The first unrun preparation packet remains rejected because an early final-check failure skipped later observations.
A distinct correction preserves that packet and attempts each final observation independently.
Root and independent review check the correction before separate inventory and copy approvals.
Both actual phases return zero, with two quiet process checks during inventory and three during copy.
No project opens and no Ghidra invocation occurs.

The inventory receipt is `.local/graphics/dxg-field32-selected-export-v1/inventory-01/result.json`.
Its SHA-256 is `23e3a26045eca2446cfd0a59589e6b61bc76ac569b85fe2d9a3428e99d53a3a0`.
The copy receipt is the sibling `copy-01/result.json`.
Its SHA-256 is `8895dcf35d4133971e42924abdd26d00038c889f4aad68fde2eb824b1136e1ad`.
Root checks both complete project inventories, all ten packet identities, and the copied payloads again after copy.
This bounded preservation evidence is not an atomic snapshot or approval to open or export the copy.

The independent actual review is the sibling `COPY-RESULT-REVIEW.md`.
Its SHA-256 is `18fafd11dd6a653593a3423686a78564695196c51ef8baeb4527d2f9cb22d1c0`.
Root reads that review after its complete current-tree, payload, packet, and journal checks.

### Selected-export preflight scope error

The first selected-export wrapper stops during preflight, without a qualified export.
Its private timestamp correction requires exact project files and databases while it records only outer-container modification-time differences separately.
Root and independent review miss another scope error before approval.
The original-project scan selects every `renderer-*` evidence directory and log before its exact project-member assertion.
Those unrelated trees include the large build-preservation copies.

The active output is `.local/graphics/dxg-field32-selected-export-v1/ghidra-01`.
The retained output contains only `invocation.json`, without child output files or an internal terminal receipt.
Root checks the exact executable, arguments, creation time, empty child list, and output membership before stopping only that worker.
The original session then reports exit one. Its final wrapper journal and result remain absent.
Separate post-stop checks match all fourteen files and eight directories in each project against the unchanged copy receipt.
The cancellation record is the sibling `PREFLIGHT-CANCELLATION.md`, without a retry, script change, cleanup, or successful export claim.
The selected `10007EE0` native partition remains open.

### Preliminary DirectX byte listing

A separate fixed LLVM listing now covers all 838 original bytes at `10007EE0..10008225`.
Its receipt is `.local/graphics/dxg-field32-byte-listing-v1/llvm-01/result.json`.
Its SHA-256 is `ce21c413052d2818aae218b545e3995385a9697136fe42acdeb2931e257b8954`.
Root and independent review check 34 unchanged inputs, six outputs, exact command, zero exit, empty stderr, and thirteen controls.
An independent byte-column comparison matches all 279 raw decoder rows to the original DLL.
The raw rows do not establish a native instruction count or independently checked boundaries.

This listing reads the DLL as data without a project open, Ghidra invocation, compiler, or game execution.
The cancelled export and its partial output remain unchanged and unqualified.
The author now supplies a complete 279-row manual and a separate native-readiness note.
Root and independent review now accept the complete manual partition and its bounded local machine contracts.
The note has SHA-256 `9070924987c23f000fa4eab0bdf9246a99a6d42a0d513a6bd87723c187db4c86`.
It distinguishes the rewritten public byte from a local flag and retains shifted-stack reads across three-, six-, and seven-word packets.
It also retains the partial-byte write before a DWORD read, provider-left retry registers, and the pre-REP table sample.
The final independent review has SHA-256 `93c0d0a1611eaba82e9946c60b55820c46e3ddce0eafaa985e99405f16ef7c68`.
The accepted local graph has 279 instructions, fourteen indirect calls, one direct call, and five RET-four exits.
The post-prologue base is entry ESP minus `34h`, not ESP immediately before the first CALL.
Its three argument pushes give provider-entry ESP another `10h` less than that base.
The separate root acceptance records this clarification under `.local/graphics/dxg-field32-native-manual-acceptance-v1/REVIEW.md`.
The immutable preliminary receipt remains unchanged. Complete provider bodies, dynamic bindings, and source equivalence remain open.
Provider binding, source qualification, inventory credit, complete-component acceptance, and drop-in compatibility remain unproved.

### Native DirectX direct provider

The first fixed capture checks 233 bytes and 92 instructions at `10008230..10008318`.
Its receipt is `.local/graphics/dxg-direct-10008230-capture-v1/llvm-01/result.json`.
Its SHA-256 is `834854bfcd8ae29ffd783c774e700262bf7814a2ee7c0be4e62d3e8e505cc8e9`.
Root checks 58 unchanged inputs, six outputs, exact original/manual bytes, four conditional edges, six indirect calls, and two bare returns.

All 26 controls pass, and the decoder returns zero with empty stderr. Independent actual review agrees with this bounded native evidence.
The separate native contract retains the three slot-four words and one slot-zero word pending before the conditional slot-68 packet.

The original documented Python `-B -P` commands fail readiness because safe-path mode cannot resolve the local checks module.
No actual phase uses that defective invocation.
A separate reviewed invocation-only plan retains the frozen scripts and uses `-B` without `-P` for their first launches.
Root separately checks its ten authority records before preparation and capture because the unchanged manifest does not automatically include those notes.
No native gate, output location, source, or capture window changes.

The selected provider retains fresh stack-word samples and conditional pending argument words across nested calls.
Actual provider-left EBX and EDI govern the retry loop and final signed condition.
These local facts do not establish provider cleanup, dynamic interfaces, ownership, or a source-built replacement.
No compiler, Ghidra retry, source adoption, recovery count, or complete renderer qualification follows.

### DirectX factory origin frontier

The bounded scout identifies the original `d3d8.dll` import named `Direct3DCreate8`, IAT cell `10095150`, and thunk `10085BC6`.
The complete 42-byte body at `10007EB0` calls that thunk and stores actual returned EAX through provider-left `[ESI+2E]`.
Both terminal paths use RET-four, although the body reads no incoming public word.
Root checks 24 named requirements and all 167 original bytes across the publisher, thunk, constructor, and two getters.

The manual has 49 contiguous instruction rows. Independent static review agrees with this bounded frontier.
That review does not qualify a recovered implementation or a live interface binding.

The constructor publishes table `10096F88` through field62 at `10007B95`.
Its two original table entries select bare-return getters `100010C0` and `100010D0`, which read `[ECX+4]` and `[ECX+8]`.
Conditional composition with the accepted direct provider leaves three slot-four words and one slot-zero word pending.
Actual field32 publication still depends on external writes through the earlier slot-3C output address.
The evidence is `.local/graphics/dxg-provider-origin-frontier-v1/PROVIDER-ORIGIN.md`, with its manual and fixed requirements.
No immutable binding, COM identity, ownership, source equivalence, recovery credit, or drop-in renderer follows.

### Native DirectX factory publication

The first fixed capture retains publisher `[10007EB0,10007EDA)` and import thunk `[10085BC6,10085BCC)`.
Their complete windows contain 48 bytes and seventeen instructions.
The receipt is `.local/graphics/dxg-factory-publication-10007eb0-capture-v1/llvm-01/result.json`.
Its SHA-256 is `e241d20444d799ef976b88d4a9d782bbb8054e302f0e1491fe397e6f8f6c0fc7`.

Root checks all 85 unchanged inputs, ten outputs, exact eleven-member output membership, original/manual bytes, and 29 controls.
Both decoder commands return zero with empty stderr. Independent actual review agrees with the bounded result.
The adjacent native contract retains actual register, flag, stack, fault, and alias obligations without a provider convention.

The body returns full EAX zero when field2E already contains a nonzero value.
Otherwise, it pushes DC and calls the thunk, which jumps through mutable IAT cell `10095150` without another return-word push.
After an actual provider return, TEST EAX precedes the field2E store through actual provider-left ESI, even when EAX is zero.
Both terminal paths use RET-four without a local read of the incoming public word.
Provider cleanup, saved-word aliases, actual ESP, flags, faults, imported implementation, original signature, and final binding remain substantive.
No source, owner, function credit, normal build, or complete renderer qualifies from this capture alone.

## Binary identity

The source file is `NR_stock/Papyrus/NASCAR Racing 2003 Season/rend_ogl.dll`.
Its SHA256 is `73A3EAF2875023E9B7A6057E299F0FA1FAC99D32DE6EFB0A07E9724C27682840`.
The file contains 516096 bytes. Ghidra uses `x86:LE:32:default:windows` and image base `0x10000000`.

Ghidra 12.1.4 completed static analysis. Its function list contains 1354 entries in the image address range.
This count includes library functions and import thunks. A thunk transfers control to another function.
The count does not measure renderer completeness.

## Recovered functions

| Source method | Binary address | Size | Evidence |
| --- | --- | --- | --- |
| `PixelSurface::read_rgb565` | `0x10003a30` | 86 bytes | The function reads one 16-bit pixel and returns the output pointer. |
| `PixelSurface::write_rgb565` | `0x10003e10` | 71 bytes | The function converts a color and writes one 16-bit pixel. |
| `PixelSurface::read_color` | `0x10011990` | 578 bytes | The function selects the pixel format and returns a four-byte color. |
| `PixelSurface::write_color` | `0x10003bc0` | 501 bytes | The function selects the pixel format and writes a packed color. |
| `create_surface` | `0x10001250` | 372 bytes | The function allocates the surface and pixels, then updates the memory counter. |
| `release_surface` | `0x10001f50` | 63 bytes | The function frees the surface and pixels, then updates the memory counter. |
| `convert_format_12` | `0x100036a0` | 111 bytes | The function allocates format 12 and converts red and green bytes. |
| `convert_format_13` | `0x10003710` | 162 bytes | The function packs red, green, and alpha into 16 bits. |
| `convert_format_14` | `0x100037c0` | 141 bytes | The function writes red, green, alpha, and a zero byte. |
| `convert_format_15` | `0x10003850` | 115 bytes | The function writes red, green, and a constant byte. |
| `convert_format_16` | `0x100038d0` | 141 bytes | The function writes red, green, a constant byte, and alpha. |
| `convert_format_17` | `0x10003960` | 111 bytes | The function allocates format 17 and converts red and green bytes. |
| `release_surface_set` | `0x10010610` | 65 bytes | The function releases surfaces in reverse order and frees the pointer array. |
| `convert_surface_set` | `0x10011840` | 256 bytes | The function converts each surface, then replaces the original surfaces. |
| `read_surface_header` | `0x10001f90` | 167 bytes | The callback checks a chunk header, reads 14 bytes, and allocates a surface. |
| `skip_surface_header` | `0x10002040` | 119 bytes | The callback checks a chunk header and reads 14 bytes. |
| `reject_surface_chunk` | `0x100020c0` | 3 bytes | The original callback returns zero for a rejected chunk. |
| `read_surface_data` | `0x100020d0` | 282 bytes | The callback checks the header and reads raw or compressed pixel data. |
| `skip_surface_data` | `0x100021f0` | 94 bytes | The callback checks the header and advances the file position. |
| `read_surface` | `0x10001e40` | 141 bytes | The function parses a surface container and releases partial allocations on failure. |
| `skip_surface` | `0x10001ed0` | 114 bytes | The function parses a surface container without pixel allocation. |
| `skip_surface_stream` | `0x100117b0` | 142 bytes | The function reads a versioned header and skips each surface container. |
| `SurfaceSet::upload` | `0x100112c0` | 47 bytes | The method uploads through renderer slot `0xf4` and releases surfaces after success. |

RGB565 stores red in five bits, green in six bits, and blue in five bits.
The output color stores blue, green, red, and alpha in that byte order.
Alpha describes opacity. The getter always sets alpha to 255.
The setter ignores alpha and discards the low color bits.

Both functions read a row stride at object offset `0x0c` and a pixel pointer at offset `0x10`.
A row stride is the byte distance between adjacent rows.
Both functions calculate the pixel address as `pixels + stride * y + 2 * x` with 32-bit arithmetic.
Both use the x86 `thiscall` convention. This convention passes the object pointer in register `ECX`.

The getter reads the pixel at `0x10003a48`.
Instructions from `0x10003a50` through `0x10003a78` expand the color fields with repeated high bits.
The instruction at `0x10003a7b` sets alpha to 255. The instruction at `0x10003a7f` sets the return pointer.
Calls at `0x10001963`, `0x100071ed`, `0x100084d2`, `0x1000887d`, and `0x10010789` reference this function.

The setter reads the color at `0x10003e10`.
Instructions from `0x10003e15` through `0x10003e3e` select and pack the color fields.
The instruction at `0x10003e50` writes the 16-bit pixel.
Calls at `0x100026ef`, `0x10002dca`, `0x10002ed5`, `0x10002fd9`, `0x100030cf`, `0x10003232`, and `0x10003326` reference this function.

The source retains the object offsets and the 32-bit address arithmetic.
It uses `memcpy` for unaligned pixel access. The binary uses unaligned x86 word access.
The caller must supply valid memory. Neither binary function performs bounds checks.

## Surface layout and format dispatch

The allocator at `0x10001250` requests 24 bytes at `0x10001259`.
It writes the format, width, and height at `0x1000137a`, `0x1000137c`, and `0x1000137f`.
It writes the pixel allocation size at `0x1000134e` and the pixel pointer at `0x10001370`.
The source retains all six fields and their original offsets.
The first field contains a format number. It does not contain a virtual function table.
`create_surface` recovers the allocator at `0x10001250` (372 bytes).
`release_surface` recovers the release function at `0x10001f50` (63 bytes).
Both functions call the original memory imports from `rts.dll`.
The imports use the C++ symbols `?_memAlloc@@YA?AW4success@@PAPAXK@Z` and `?_memFree@@YAXPAX@Z`.
The source declarations retain the original `cdecl` convention and the global `success` enum type.
The Win32 object retains these import dependencies. The source does not replace them with another allocator.

The allocator rounds rows to four bytes for formats 3 through 6, 8, 9, 12, 13, 15, and 17.
For two-byte formats, its exact expression is `(width * 2 + 2) & 0xfffffffc`.
For three-byte formats, its exact expression is `(width * 3 + 3) & 0xfffffffc`.
Formats 7, 14, and 16 use `width * 4` bytes per row.
Format 10 uses half the greater of width and four. Its allocation uses the greater of height and four.
Format 11 uses the greater of width and four. Its allocation uses the greater of height and four.
The source retains 32-bit wraparound arithmetic and signed dimension comparisons.

The allocator writes the allocation size at `0x1000134e` before its second memory request at `0x10001359`.
If that request fails, it frees the surface and clears the output pointer.
The unsupported-format branch at `0x100013b3` passes the output pointer address to `_memFree`.
The source retains that unusual behavior. Callers must use a supported format.
The allocator adds the pixel allocation size to the counter at `0x10075c14` after success.
The counter starts at zero in the original image. The new source names this counter `allocated_surface_bytes`.

The release function clears the allocation size at `0x10001f5e` and decreases the counter at `0x10001f65`.
It frees a non-null pixel pointer at `0x10001f75`, clears that pointer, and frees the surface at `0x10001f85`.
It does not accept a null surface pointer.
Calls at `0x10001ebe`, `0x10010625`, `0x100118f1`, `0x10011926`, and `0x100355d0` reference this function.
The allocator references appear in `.local/graphics/selected/10001250.asm`.
The release instructions and references appear in `.local/graphics/small-functions.txt`.

| Format number | Pixel storage | Read behavior | Write behavior |
| --- | --- | --- | --- |
| 3 | RGB565 | Expand five-bit and six-bit fields. Set alpha to 255. | Discard low color bits. Ignore alpha. |
| 4 | ARGB1555 | Expand five-bit fields. Expand the alpha bit to 0 or 255. | Store the high alpha bit and high five color bits. |
| 5 | ARGB4444 | Repeat each four-bit field to fill one byte. | Store the high four bits of each channel. |
| 6 | RGB bytes | Reverse red and blue. Set alpha to 255. | Store red, green, and blue in that order. |
| 7 | BGRA bytes | Copy blue, green, red, and alpha. | Store blue, green, red, and alpha in that order. |
| 8 | One intensity byte | Copy intensity to all color channels. Set alpha to 255. | Store the red channel. |
| 9 | One alpha byte | Set all color channels to 255. Copy alpha. | Store the alpha channel. |

ARGB1555 uses one alpha bit and five bits for each color channel.
ARGB4444 uses four bits for each channel, including alpha.
The returned color always uses blue, green, red, and alpha byte order.
Unsupported formats return opaque black. Writes to unsupported formats leave pixel memory unchanged.
These functions retain the original behavior for formats 10 and 11, which do not decode pixels here.

The read function selects its branch at `0x100119a1`.
The RGB branch reverses red and blue at `0x100119c7` through `0x100119d5`.
The write function selects its branch at `0x10003bd4`.
The RGB branch writes its three bytes at `0x10003c04`, `0x10003c0b`, and `0x10003c11`.
The original color constructor at `0x100039d0` reverses its red and blue arguments into BGRA byte order.
The color copy at `0x10003ba0` preserves all four bytes before the write dispatch packs them.
The recovered source uses the same byte order and packing operations without those temporary copies.

A call at `0x10010f8e` references `read_color`. A call at `0x10003391` references `write_color`.
These caller function boundaries need further analysis. The full export does not identify their containing functions.

## Surface conversions

The dispatcher at `0x10011840` calls renderer slot `0x1ac` through the object pointer at `0x10079e88`.
The slot returns a conversion selector from one through six.
The source retains that native call through `renderer_10079e88`. The renderer object and its initialization remain unrecovered dependencies.
The owner stores its surface count at offset `0x28` and its pointer array at offset `0x30`.
The source names this partial layout `SurfaceSet`. It does not assign meanings to the other bytes.

The dispatcher accepts one through 32 surfaces. Each input surface must use format 7.
Calls at `0x100118a5` through `0x100118c8` select the six conversion functions.
Each function allocates a new surface through `create_surface` and retains the original width and height.
The conversion functions subtract 127 from red and green. They discard the blue channel.
Format 13 stores five red bits, five green bits, and six alpha bits.
Its arithmetic shifts at `0x1000377b` and `0x10003789` retain signed values before the five-bit masks.
Formats 12 and 17 store the same two bytes under different format numbers.
Format 14 stores alpha before a zero byte. Format 15 stores 255 after red and green.
Format 16 stores 255 before alpha.

The conversion functions traverse the input and output bytes without row padding adjustments.
The source retains this behavior, including the padding mismatch for odd widths in two-byte formats.
If a conversion fails, the dispatcher frees only the new surfaces and preserves the original list.
If every conversion succeeds, it releases each original surface and replaces each pointer.
The release calls occur at `0x100118f1` and `0x10011926`.

The list release function at `0x10010610` releases each non-null surface in reverse order.
It clears the count, frees the pointer array, and clears the array pointer.
It retains the original 32-bit decrement and signed branch at `0x10010617` through `0x10010618`.
Calls at `0x10010603`, `0x100112e6`, `0x100114bd`, and `0x100115a8` reference this function.
The selected instruction exports for all eight functions remain in `.local/graphics/selected`.
`surface-conversions.log` and `surface-dispatch.log` record the read-only Ghidra exports.

## Surface file input

The surface loader uses the native `rts.dll` chunk parser and file functions.
A chunk contains an identifier, a version, a byte count, and data.
The loader checks container identifier `0x424d4150` before the native parser call.
Its packed context stores the format at offset zero, width at one, height at five, and stride at nine.
It stores compression at 13, the header flag at 14, the allocation flag at 15, and the surface pointer at 16.
The header callback requires a 14-byte chunk. It compares the actual identifier, version, and size against the parser arguments.

The original table at `0x1006a330` contains these entries:

| Identifier | Callback address | Behavior |
| --- | --- | --- |
| `0x424d4844` | `0x10001f90` | Read the header and allocate the surface. |
| `0x434d4150` | `0x100020c0` | Return zero. This is the complete original callback. |
| `0x44415441` | `0x100020d0` | Read the pixel data. |

The skip table at `0x1006a348` replaces the first and third callbacks with `0x10002040` and `0x100021f0`.
Both tables retain their original identifiers, callback order, and eight-byte entries.
The source reads each chunk header through `piffReadChunkHeader` before data access.
Compression zero selects raw input. Compression one selects `fileReadCompressed`. Other compression values fail.
For formats 10 and 11, a height less than four uses four rows for the data size.
The source retains the original size rules. The original callbacks do not compare the file stride against the pixel allocation size.
On parser failure, `read_surface` releases its partial surface. On success, it writes the surface pointer to the caller output.
The skip data callback returns the native `fileSeekFromCurrent` result.

The stream skip function reads 32 header bytes in two requests. It accepts versions two, three, and four.
It reads the signed surface count at header offset 16 and skips that many containers.
Its `stdcall` declaration retains the stack argument and `RET 4` instructions at `0x10011831` and `0x1001183b`.
The upload method calls renderer slot `0xf4` with the owner, flags, and the handle address at owner offset `0x18`.
If the renderer returns exactly one, the method releases the surface list. Other results preserve the list.
The renderer pointer at `0x10079e88` remains an unresolved native dependency.

`surface-load.log` records the read-only Ghidra exports for all nine functions.
Their selected instructions and decompiler output remain in `.local/graphics/selected`.
The table entries came from the original image bytes at file offsets `0x6a330` through `0x6a35f`.
The new Win32 object retains the exact decorated native import names.
Compilation with warnings treated as errors succeeded. The parser, compression, and upload runtime behavior remain unchecked.

## Main executable image input

The main image source connects the existing menu bitmap and font callers to their original image functions.
These functions use `nr2003::menus` names to match the existing caller declarations.
The source reuses `renderer_00f5e874` from `src/menus/bff_input.cpp`.
It does not define another renderer pointer.
The main executable SHA-256 is `ABE08CA80B2EB94E571A2E5228A5F16CF226C140A5FBCA0E9A893E6A2D43A6F2`.
Its image base is `0x00400000`.

| Source body | Binary address | Size | Behavior |
| --- | --- | --- | --- |
| `load_stp_005d3ad0` | `0x005D3AD0` | 132 bytes | Allocate an image and decode an STP container. |
| `load_bitmap_005d5670` | `0x005D5670` | 265 bytes | Decode a bitmap surface, allocate the image and descriptor, and adopt the surface. |
| `bind_bitmap_005d3930` | `0x005D3930` | 67 bytes | Bind through renderer slot `0x110`, then decrease the image reference count. |
| `destroy_image_004e8de0` | `0x004E8DE0` | 34 bytes | Clear the image and conditionally free its storage. |
| `clear_image_005d7be0` | `0x005D7BE0` | 75 bytes | Free descriptors, pixel surface, and name. Clear their fields. |
| `image_path_005d7a40` | `0x005D7A40` | 249 bytes | Construct the image name from the current directory and supplied path. |
| `MainImage::decode_stp_005d7b40` | `0x005D7B40` | 152 bytes | Parse the STP container through the original three-entry table. |
| `stp_header_005d7c30` | `0x005D7C30` | 166 bytes | Read the frame count and allocate 12 bytes per descriptor. |
| `stp_data_005d7ce0` | `0x005D7CE0` | 135 bytes | Read the descriptor array after the header. |
| `stp_surface_005d7d70` | `0x005D7D70` | 45 bytes | Read one pixel container after the STP header. |
| `MainImage::adopt_surface_005d7da0` | `0x005D7DA0` | 135 bytes | Adopt a surface and descriptors, then construct a timestamp name. |
| `release_main_surface_005eba40` | `0x005EBA40` | 63 bytes | Decrease the main pixel counter and free the surface and pixels. |
| `create_main_surface_005eaa10` | `0x005EAA10` | 421 bytes | Allocate a main pixel surface with the original format rules. |
| `read_main_surface_005eb930` | `0x005EB930` | 141 bytes | Parse a pixel container and release a partial surface on failure. |
| `main_surface_header_005eba80` | `0x005EBA80` | 167 bytes | Read the 14-byte pixel header and allocate the surface. |
| `main_surface_reject_005ebbb0` | `0x005EBBB0` | 3 bytes | Return zero. This is the complete original rejection callback. |
| `main_surface_data_005ebbc0` | `0x005EBBC0` | 282 bytes | Read raw or compressed pixels under the original size rules. |
| `read_bitmap_surface_005d58e0` | `0x005D58E0` | 483 bytes | Read bitmap headers and select the original pixel decoder. |

`MainImage` retains six fields in 24 bytes.
The virtual table pointer is at zero, reference count at four, descriptors at eight, and pixel surface at 12.
The name pointer is at 16 and frame count at 20.
The table at `0x006F380C` contains one deleting destructor entry: `0x004E8DE0`.
The next pointer at `0x006F3810` starts a separate GDI object table. The source does not append it to the image table.
The destructor receives the image in `ECX` and its flags on the stack.
The source uses an unused `EDX` parameter to retain this layout with a callable `fastcall` function.

The STP context stores the frame count at zero, two status bytes at four and five, and an unaligned image pointer at six.
The original STP table at `0x00754664` contains these entries:

| Identifier | Callback address |
| --- | --- |
| `0x53544844` | `0x005D7C30` |
| `0x44415441` | `0x005D7CE0` |
| `0x424D4150` | `0x005D7D70` |

The main pixel table at `0x007553E4` contains these entries:

| Identifier | Callback address |
| --- | --- |
| `0x424D4844` | `0x005EBA80` |
| `0x434D4150` | `0x005EBBB0` |
| `0x44415441` | `0x005EBBC0` |

Both tables retain their original entry order, identifiers, function pointers, and eight-byte entries.
The pixel allocator updates `main_surface_bytes_00f6e884` at original address `0x00F6E884`.
This counter starts at zero in the original zero-filled data section.
The main source retains this counter independently from the renderer DLL counter.
The allocation rules retain the original unsupported-format call to `_memFree` with the output pointer address.
The pixel callback retains the original absence of a comparison between the file stride and allocation size.

The bitmap wrapper stores six 16-bit descriptor values: zero, zero, width, height, zero, and zero.
The adoption function allocates 16 name bytes and formats `%08x_%u` with the native timestamp and previous counter value.
It increments only the low 16 bits of the counter at `0x00F5E878`. This counter also starts at zero.
The source reuses the existing original formatter declaration from `src/core/series_profiles.h`.
The bitmap wrapper retains the original repeated release after a failed name allocation.
That failure path can free the adopted pixel surface twice. The source does not change this original behavior.

The bitmap dispatcher accepts one-bit, four-bit, eight-bit, and 24-bit pixel input.
It accepts compression values zero, one, and two.
It retains the original palette sizes and the row direction from the signed bitmap height.
Its file position is relative to the position before the bitmap header.
It allocates format six, calls the selected original decoder, and releases the surface on failure.
The header readers, palette reader, and six pixel decoders now have complete recovered source.
Their color copy and eight pixel-writing dependencies also have complete recovered source.
The source does not supply substitute decoder bodies.

The selected instructions and decompiler output remain in `.local/graphics/main-selected`.
`main-image.log`, `main-pam.log`, and `main-bitmap.log` record the read-only Ghidra exports.
The original tables came from direct image bytes at their corresponding file offsets relative to `0x00400000`.
All three new source files compile as Win32 objects with warnings treated as errors.
Static inspection confirms the exact decorated `rts.dll` import names.
Runtime file input, renderer calls, and allocation failure paths remain unchecked.

## Main BMP dependencies

The BMP dependency source contains 19 complete bodies from the main executable.
It retains their integer instructions, native file calls, register use, stack arguments, and cleanup rules.
`main_bitmap.h` contains the existing header layouts and the original caller declarations.

| Source body | Binary address | Size |
| --- | --- | --- |
| `read_bitmap_header_005d5af0` | `0x005D5AF0` | 109 bytes |
| `read_bitmap_info_005d5b60` | `0x005D5B60` | 562 bytes |
| `read_bitmap_color_005d5da0` | `0x005D5DA0` | 154 bytes |
| `read_bitmap_palette_005d5e40` | `0x005D5E40` | 66 bytes |
| `decode_bitmap_1_005d5e90` | `0x005D5E90` | 884 bytes |
| `decode_bitmap_4_005d6220` | `0x005D6220` | 855 bytes |
| `decode_bitmap_8_005d65b0` | `0x005D65B0` | 719 bytes |
| `decode_bitmap_24_005d68a0` | `0x005D68A0` | 689 bytes |
| `decode_bitmap_rle4_005d6b70` | `0x005D6B70` | 1330 bytes |
| `decode_bitmap_rle8_005d7100` | `0x005D7100` | 931 bytes |
| `copy_bitmap_color_00446e70` | `0x00446E70` | 31 bytes |
| `write_bitmap_bgra_005d54c0` | `0x005D54C0` | 43 bytes |
| `write_bitmap_rgb565_005d54f0` | `0x005D54F0` | 71 bytes |
| `write_bitmap_argb1555_005d5540` | `0x005D5540` | 85 bytes |
| `write_bitmap_argb4444_005d55a0` | `0x005D55A0` | 82 bytes |
| `write_bitmap_alpha_005d5600` | `0x005D5600` | 27 bytes |
| `write_bitmap_intensity_005d74e0` | `0x005D74E0` | 27 bytes |
| `write_bitmap_color_005d7500` | `0x005D7500` | 501 bytes |
| `write_bitmap_rgb_005d7720` | `0x005D7720` | 41 bytes |

The file header reader reads five fields in the original order.
The information reader clears its 40 output bytes before the first native read.
It reads signed 16-bit dimensions for a header size less than 13. Other header sizes use signed 32-bit dimensions.
It retains each early success return after the declared header size reaches the current field boundary.
If the header contains additional bytes, it advances the native file position by their count.
The source does not replace this behavior with a standard BMP library.

The palette color reader sets alpha to 255 before the first channel read.
An entry size of zero performs no channel read. Sizes one, two, and three stop after that many channels.
Larger entry sizes read three channels and advance over the remaining bytes.
The palette reader advances its output pointer by four bytes per entry and stops on the first failed read.

The four uncompressed decoders retain their original bit and nibble order, row direction, and padding calculations.
The two run-length decoders retain repeated colors, literal colors, row termination, image termination, and coordinate changes.
They use the original native byte reader. They do not call a replacement bitmap algorithm.
The source preserves writes to every original output format from three through nine.
The pixel helpers retain the original two-byte, three-byte, four-byte, intensity, and alpha stores.
The color copy retains its read order, including the alpha read before the final two writes.

The original eleven jump tables each contain seven targets for output formats three through nine.
Their addresses are `0x005D6204`, `0x005D6578`, `0x005D6594`, `0x005D6880`, and `0x005D6B54`.
The other table addresses are `0x005D70A4`, `0x005D70C0`, `0x005D70DC`, `0x005D74A4`, `0x005D74C0`, and `0x005D76F8`.
Each table target came from the original image bytes and matches an instruction in the selected function body.
The source uses local labels for those targets because the compiled instruction addresses change.
It preserves flags and registers during target selection. The original range branches still precede each selection.
The source retains all seven real entries in their original order.

The native file reads remain `rts.dll` imports with the original C++ symbols.
The source retains the original lack of pixel bounds checks for malformed run lengths and coordinate changes.
It also retains the allocation failure behavior described in the main image section.
These paths need runtime checks before the rebuilt application can safely accept arbitrary image files.
The native renderer object and its initialization remain incomplete.

`main-bmp-codecs.log` records the read-only export of all 19 bodies.
Their instructions, references, and decompiler output remain in `.local/graphics/main-selected`.
The four new source files compile in the MSVC Win32 archive.
The focused pixel check compares all 256 values of each channel across all seven supported output formats.
It compares direct stores and dispatched stores against the existing recovered renderer pixel writer.
It covers row strides, unaligned memory, adjacent bytes, unsupported formats, and overlapping color-copy buffers.
The check uses actual recovered source bodies and no substitute dependencies.
The MSVC Win32 build and both focused check executables passed on October 13, 2026.
Static inspection confirms that neither check executable imports an original game DLL.
File decoding and run-length input remain unchecked at runtime. No original executable or DLL ran.

## Main renderer binding and context

`main_renderer.cpp` and `renderer_callbacks.cpp` contain 14 complete bodies from the main executable.
They reuse the canonical renderer pointer at `0x00F5E874` from the menu source.
They retain the original module, window, context, auxiliary object, and surface globals.
These globals start at zero at `0x00F5E84C`, `0x00F5E850`, `0x00F5E854`, `0x00F5E858`, and `0x00F5E85C`.

| Source body | Binary address | Size | Behavior |
| --- | --- | --- | --- |
| `bind_renderer_005d3180` | `0x005D3180` | 99 bytes | Load the module and call its `rendererBind` export. |
| `unbind_renderer_005d3440` | `0x005D3440` | 89 bytes | Release the auxiliary object, call `rendererUnbind`, and unload the module. |
| `desktop_depth_005d3390` | `0x005D3390` | 70 bytes | Read the window device depth, with the original fallback of 16. |
| `configure_renderer_005d31f0` | `0x005D31F0` | 132 bytes | Configure the renderer, optionally attach the window, and register both callbacks. |
| `attach_renderer_window_005d3280` | `0x005D3280` | 204 bytes | Prepare the window, create the context, and select the context. |
| `close_renderer_context_005d33e0` | `0x005D33E0` | 95 bytes | Release the context, reset the renderer, and release the auxiliary object. |
| `reset_renderer_005d36c0` | `0x005D36C0` | 11 bytes | Transfer control through renderer slot `0x44`. |
| `renderer_flag_off_005d3350` | `0x005D3350` | 17 bytes | Pass zero to renderer slot `0x184`. |
| `renderer_flag_on_005d3370` | `0x005D3370` | 17 bytes | Pass one to renderer slot `0x184`. |
| `register_renderer_clone_005d5280` | `0x005D5280` | 20 bytes | Register the original clone callback through slot `0x1F4`. |
| `register_renderer_release_005d52a0` | `0x005D52A0` | 20 bytes | Register the original release callback through slot `0x1F8`. |
| `create_renderer_clone_005d8690` | `0x005D8690` | 46 bytes | Allocate 20 bytes, call the original constructor, and increase the reference count. |
| `renderer_clone_callback_005e3a30` | `0x005E3A30` | 33 bytes | Allocate and initialize a clone from the supplied object. |
| `renderer_release_callback_005e3a60` | `0x005E3A60` | 18 bytes | Release a non-null object through the native persistent-object interface. |

The bind function clears three globals before its module request.
It calls `rendererBind` with the address of the canonical renderer pointer and requires an exact return value of one.
On failure, it calls the original unbind function. If a renderer already exists, it returns zero without another module request.
The unbind function retains the original order and clears only the globals that its instructions clear.
The source does not add null checks before the original native virtual calls.

The desktop function reads the window from the native `rtsGetHandle` storage.
If that window is null, it uses `GetActiveWindow`. If both windows are null, it returns 16.
It uses device capability 12, then releases the device context.
The window function retains both `ShowWindow` calls, the parent rectangle, the original topmost handle, and flags `0x41A`.
If context selection fails, it clears the selection and releases the context.

The configuration call passes eight stack arguments through slot `0x38`.
The instruction at `0x005D324C` reads the first caller argument after the two saved registers and virtual call cleanup.
Its low byte controls window attachment. The decompiler incorrectly identifies this byte as the fourth argument.
The OpenGL implementation at `0x100147F4` ends with `RET 0x20` at `0x10014857`.
This instruction confirms the eight-argument cleanup and the source argument map.

The OpenGL constructor at `0x100126E0` first writes an abstract table, then writes the concrete table at `0x100659F8`.
Direct image reads confirm these concrete entries:

| Renderer slot offset | OpenGL function address |
| --- | --- |
| `0x004` | `0x10006AD0` |
| `0x008` | `0x10006C00` |
| `0x01C` | `0x10012D60` |
| `0x038` | `0x100147F4` |
| `0x044` | `0x1000A180` |
| `0x184` | `0x10014879` |
| `0x1F4` | `0x10005BF0` |
| `0x1F8` | `0x10005BF0` |

These entries prove the slot connections. The source does not supply substitute renderer methods or a fabricated renderer table.
The two callback registration slots share an original method address in this module.
The clone constructor at `0x005DE920` and clone initialization at `0x005E39A0` now have recovered source.
Their object tables now contain the recovered methods. The scratch-buffer storage remains an explicit original data dependency.
The clone release target at `0x005CFF12` transfers through import slot `0x006E9500`.
The original import is `?release@PersistentObject@@SA_NPAV1@@Z`, which returns a Boolean value and uses the `cdecl` convention.
The source reuses the canonical declaration in `runtime/rts.h`.
Some decompiler labels incorrectly identify this import as a different class deletion function.

`main-renderer.log` records the read-only Ghidra export of all 14 bodies.
Their selected instructions, references, and decompiler output remain in `.local/graphics/main-selected`.
Both source files compile as Win32 objects with warnings treated as errors.
Static inspection confirms the exact native handle and persistent-object release import symbols.
The module, window, and callback functions did not run during verification.
Their runtime behavior and the remaining native renderer implementation remain unchecked.

## Renderer clone dependencies

The clone source contains eight complete bodies.
It retains their integer instructions, native allocation calls, register use, virtual calls, and stack cleanup.
The constructor and copy declarations in `renderer_callbacks.cpp` now come from `renderer_clone.h`.

| Source body | Binary address | Size | Behavior |
| --- | --- | --- | --- |
| `initialize_renderer_object_005d8c00` | `0x005D8C00` | 17 bytes | Clear two header fields and store the base table address. |
| `initialize_renderer_node_base_005de1c0` | `0x005DE1C0` | 23 bytes | Initialize the base header, clear the next pointer, and store the node base table. |
| `initialize_renderer_node_005de600` | `0x005DE600` | 26 bytes | Initialize the node base, clear the coordinate count and pointer, and store the node table. |
| `initialize_renderer_clone_005de920` | `0x005DE920` | 24 bytes | Initialize the header, clear two object pointers, and store the clone table. |
| `create_renderer_clone_node_005d85a0` | `0x005D85A0` | 46 bytes | Allocate 24 bytes, initialize the node, and increase its reference count. |
| `set_renderer_clone_coordinates_005de6b0` | `0x005DE6B0` | 99 bytes | Free the old coordinate storage, allocate new storage, and copy the words. |
| `collect_renderer_clone_coordinates_005e38c0` | `0x005E38C0` | 218 bytes | Transform three input values, call the supplied filter, and collect three output words. |
| `copy_renderer_clone_005e39a0` | `0x005E39A0` | 144 bytes | Traverse the source nodes, collect their data, and construct the clone list. |

The common header contains a table pointer, a reference count, and a string pointer in 12 bytes.
The archive and cleanup methods prove the string pointer at offset eight.
The node extends this header with its next pointer at 12, coordinate count at 16, and coordinate pointer at 20.
The descriptor extends the common header with an attribute pointer at 12 and a node pointer at 16.
The source retains the original 24-byte node and 20-byte descriptor sizes.
The constructors preserve the original use of `EDX` across the base initialization calls.

The original object tables have these complete address entries:

| Table address | Entries in order |
| --- | --- |
| `0x006F85F4` | `0x005E0300`, `0x005E3AF0`, `0x005E3B00`, `0x005D8CC0`, `0x005D8CE0`, `0x006C4AC0` |
| `0x006F8824` | `0x005E25F0`, `0x005E41E0`, `0x005E41F0`, `0x005D8CC0`, `0x005D8CE0`, `0x006C4AC0`, `0x005E41D0` |
| `0x006F8878` | `0x005E27A0`, `0x005E42A0`, `0x005E42B0`, `0x005DE790`, `0x005D8CE0`, `0x005DE7D0`, `0x005DE650` |
| `0x006F88B0` | `0x005E2960`, `0x005E4320`, `0x005E4330`, `0x005DE9D0`, `0x005DEA20`, `0x005DEA70` |
| `0x006F89B0` | `0x005E38C0` |

The table limits come from the next constructors that store `0x006F860C`, `0x006F8840`, `0x006F8894`, and `0x006F88C8`.
The clone name getter at `0x005E4320` returns the original string `GeometryDescriptor` at `0x00755134`.
The source defines the one-entry visitor table with the actual recovered visitor function.
The other four tables now contain their exact recovered method addresses, as described in the next section.
The source supplies no replacement virtual methods, zero tables, or hard-coded executable function pointers.

The copy function creates a visitor with its table at zero, the caller argument at four, and the source attribute at eight.
It visits each source node through slot `0x18` and reads the next pointer at node offset 12.
It clears the scratch count before each visit and copies the resulting words into the new node.
After the list, it calls the source attribute through slot `0x18` and stores the returned attribute pointer.
The visitor calls the supplied transform through slot `0x1C` and the supplied filter through slot `0x14`.
If the filter accepts the result, the visitor appends three words and increases the scratch count by three.
The reverse byte at `0x00F6E3E4` selects the input order. The count resides at `0x00F6E3E8`.
Both variables retain their original zero-filled initial values.

The scratch address is `0x00F5E908`. Its complete storage extent remains unproven.
The source names this address with an unresolved symbol and retains the original indexed assembly accesses.
It does not define a buffer with an inferred capacity.
The coordinate setter retains the original 32-bit allocation arithmetic and word count mask.
It does not add an allocation failure guard before the original memory copy.
The visitor retains the original absence of a scratch-buffer limit.

`renderer-clone.log` records the read-only Ghidra export.
The selected instruction and reference listings remain in `.local/graphics/main-selected`.
The shared MSVC Win32 build passed with both new source files.
The header contains layout assertions for the observed object sizes and field offsets.
No runtime fixture supplied replacement object tables, a fabricated scratch buffer, or substitute virtual calls.
The constructor and copy chain remains unlinked through the unresolved scratch storage and diagnostic formatter.
Its runtime behavior remains unchecked. No original executable or DLL ran.

## Renderer clone tables and methods

This batch adds 35 complete bodies and defines all four clone object tables.
The shared pure-call method at `0x006C4AC0` also serves the menu resource tables.
It calls the original CRT message-exit method with code 25.
The source does not replace this method with an empty function.

| Source group | Complete bodies | Original addresses |
| --- | --- | --- |
| `renderer_clone_lifetime.cpp` | 14 | `0x005D8C20`, `0x005DE210`, `0x005DE620`, `0x005DE940`, `0x005E3B00`, `0x005E41F0`, `0x005E42B0`, `0x005E4330`, `0x005E3AF0`, `0x005E41E0`, `0x005E42A0`, `0x005E4320`, `0x005E41D0`, `0x006C4AC0` |
| `renderer_clone_archive.cpp` | 4 | `0x005E0300`, `0x005E25F0`, `0x005E27A0`, `0x005E2960` |
| `renderer_clone_graph.cpp` | 17 | `0x005D8B90`, `0x005D8BE0`, `0x005ED8C0`, `0x005ED8F0`, `0x005D8CC0`, `0x005D8CE0`, `0x005DE790`, `0x005DE7D0`, `0x005DE650`, `0x005DE9D0`, `0x005DEA20`, `0x005DEA70`, `0x005DE970`, `0x005DE720`, `0x005D8CF0`, `0x005DE240`, `0x005DE1E0` |

The lifetime source retains each cleanup method and scalar deleting destructor.
The deleting destructors retain the low-bit flag test and original free call.
The node-base cleanup releases the next node before the base cleanup.
The node cleanup frees its coordinate storage and clears the coordinate fields.
The descriptor cleanup releases its attribute and node list before the base cleanup.
The base cleanup frees the string at offset eight and restores the terminal persistent-object table at `0x006E97E4`.
The terminal table has source recovery below.

The four name getters return the exact original strings.
The strings are `NodeDescriptor`, `PrimitiveGeometryDescriptor`, `TriListDescriptor`, and `GeometryDescriptor`.
The node-base visitor contains only the original `RET 4` instruction.
This empty body is original behavior, not a replacement method.

The archive methods retain the original version checks and native `Archive` calls.
They inspect the original unaligned archive field at offset five.
The node archive method rejects a signed count greater than `0x4098`.
It does not reject negative counts before the original size arithmetic.
The source reuses the canonical native declarations in `runtime/rts.h`.

The graph source retains description traversal, graph lookup, shared-object copy, and coordinate visitation.
The coordinate visitor divides the signed coordinate count by three and visits each complete group.
The copy methods retain the original allocation failure branches and reference registration calls.
The indentation methods retain the 255-byte limit and exact offsets four and `0x104`.
The description methods retain their original format strings and calls to formatter `0x006C75A5`.
That Main formatter now uses the recovered core diagnostic chain. Its current proof is in `.local/core/crt-diagnostic-output-v1`.

`renderer_clone_tables.cpp` defines the exact table entries listed in the preceding section.
Each entry names its recovered function, not an address inside the original executable.
Compile-time assertions retain the original table sizes of 24, 28, 28, and 24 bytes.
The instruction comparison passed for all 764 original instructions across these 35 bodies.
It found no omitted instructions after the label, symbol, and number conversions.
The assembly conversion checks each branch destination against its original function body.

`clone-data.txt` records the original strings, table reference, scratch references, and Ghidra data types.
The scratch symbol at `0x00F5E908` has no defined array type or size in that project.
Its four references contain indexed stores or pass the base address to the coordinate setter.
Those references contain no capacity bound.
The adjacent reverse flag does not prove the scratch storage extent.
The source leaves the scratch address unresolved and defines no inferred capacity.

The selected instruction listings remain in `.local/graphics/main-selected`.
The read-only exports appear in `clone-tables.log`, `clone-table-deps.log`, and `clone-copy-deps.log`.
The shared MSVC Win32 build compiled all four new source files.
Both focused checks linked and passed. The native archive import probe also linked.
These checks did not call the native archive methods or original renderer code.
No original executable or DLL ran.
The archive, cleanup, and virtual-call paths remain unchecked at runtime.

## Terminal persistent-object table

`persistent_object.cpp` adds one original body. That batch increased the graphics count to 118.
The table at `0x006E97E4` contains three entries: two pure calls and the deleting destructor at `0x00401D60`.
The next word is a float constant, not another method entry.
The source uses the recovered pure-call body and the actual deleting destructor.
The destructor restores this table, frees the object only when flag bit zero is set, and returns the object address.
It reuses the native memory bridge at `0x005CFCCC`.

Direct disassembly supplies the 32-byte body and all three original table addresses.
The compiled instruction bytes match except the table and call relocations.
The COFF relocations name the exact recovered table and memory bridge.
The shared Win32 build passes. The destructor did not run.
This recovery removes the terminal-table dependency from the clone cleanup chain.
Scratch storage and the diagnostic formatter still need recovery.

## Vertex-list interfaces

This batch supplies 28 unique graphics bodies.
The earlier 29-body count also included the existing physics normalizer at `005F6A70`.
It recovers the concrete `PlainVertexListDescriptor` interface and its `VertexListDescriptor` base.
These are original descriptor names, not substitute mesh classes.

| Source group | Complete bodies | Binary addresses |
| --- | --- | --- |
| `renderer_vertices_lifetime.cpp` | 12 | `0x005DA000`, `0x005DA070`, `0x005DA080`, `0x005DA0E0`, `0x005DAA20`, `0x005DAA70`, `0x005E3DB0`, `0x005E3DE0`, `0x005E3E20`, `0x005E4A10`, `0x005D81C0`, `0x005DA010` |
| `renderer_vertices_access.cpp` | 7 | `0x005E3DA0`, `0x005E3E10`, `0x005E3D70`, `0x005E3D80`, `0x005E3D90`, `0x005DAD30`, `0x005DAD20` |
| `renderer_vertices_archive.cpp` | 3 | `0x005E0BE0`, `0x005E11F0`, `0x005E0C40` |
| `renderer_vertices_copy.cpp` | 6 | `0x005DA2C0`, `0x005DAD60`, `0x005DAFE0`, `0x005DAC80`, `0x005DAB40`, `0x005DAFA0` |

The constructor at `0x005DAA20` proves the complete 144-byte plain vertex-list layout.
It initializes the common 12-byte header and a 100-byte attribute object at offset `0x0C`.
The attribute object contains its own table and 24 array pointers.
The vertex count resides at `0x70`. Seven double-array pointers reside at `0x74` through `0x8C`.

The first three arrays hold the coordinates.
The last three arrays receive the normal components from the mesh visitor.
The meaning of the array at `0x80` remains unknown.

The source retains the constructor register use and original reference-count increase in the factory.
Layout assertions retain the observed sizes and offsets.

| Original table | Exact entries in order |
| --- | --- |
| `0x006F86EC` | `0x005E0BE0`, `0x005E3DA0`, `0x005E3DB0`, `0x005D8CC0`, `0x005D8CE0`, `0x006C4AC0`, `0x005E3D70`, `0x005E3D80`, `0x005E3D90` |
| `0x006F8710` | `0x005E3DE0` |
| `0x006F8714` | `0x005E4A10` |
| `0x006F8718` | `0x005E11F0`, `0x005E3E10`, `0x005E3E20`, `0x005DAFA0`, `0x005D8CE0`, `0x005DAFE0`, `0x005DAC80`, `0x005DAD30`, `0x005DAD20` |
| `0x006F873C` | `0x005DAB40` |

The constructors and cleanup methods store these table addresses.
The following object table starts at `0x006F8740`.
The source does not append its entries to the vertex visitor table.
The secondary deleting-destructor thunk subtracts 12 from `ECX` before the actual plain-list destructor.
The new table definitions name recovered source functions only.

The clone visitor calls the attribute through slot `0x1C`.
The plain-list entry at that slot is `0x005DAD30`.
It loads one double from each coordinate array and stores three floats through the supplied pointer.
It retains the original x87 instructions and does not add an index bound.

Slot `0x18` builds a new plain list from the supplied mesh enumerator.
It creates a local visitor with the actual table at `0x006F873C`.
The visitor reads three source vertices, calculates their normal, and stores the coordinate and normal data.

Its normal method at `0x005F6A70` retains the original zero-length fallback and x87 square root.
The constants at `0x006F8B88` and `0x006E97D8` retain their exact bits: `0x1E3CE508` and `0x3F800000`.
The visitor and fixture reuse canonical `nr::physics::normalize_track_vector_005f6a70`.
Graphics does not own a second normalizer body or duplicate copies of those constants.

The archive methods retain version checks, native archive calls, and the original count limit.
The attribute archive method retains its 24 array transfers and version-dependent fields.

The copy methods retain each original array allocation and memory copy.
They retain 32-bit size arithmetic, failure returns, and the original signed count checks.
The source adds no negative-count guard or allocation rollback.

The attribute cleanup retains all 24 original free calls and field clears.
The description method reuses the original diagnostic formatter dependency.
No native renderer or allocator replacement supplies these methods.

The instruction comparison passed for all 2,054 original instructions without omissions.
It permits only symbol, label, number, and equivalent x87 operand syntax conversions.

`geometry-data.txt` records the original table words, constructor references, and descriptor strings.
The selected instruction listings remain in `.local/graphics/main-selected`.
The read-only export logs are `vertex-chain.log`, `vertex-deps.log`, and `vertex-copy.log`.
Rejected interior addresses in the first export attempts did not produce source bodies.
The final source uses the actual function boundaries.

The access check calls the newly compiled name, count, coordinate, empty-base, and normalization bodies.
It uses direct array data and no replacement virtual table.
It does not call archive, allocation, cleanup, or renderer methods.
Those paths remain unchecked at runtime.

The original scratch-buffer extent remains unresolved. This batch does not infer a capacity.
No original executable or DLL ran.

The final shared MSVC Win32 build and both focused checks passed with the vertex sources.
The vertex fixture did not call native memory, archive, or renderer methods.

## Triangle-strip and triangle-fan descriptors

This batch adds 20 complete bodies. The graphics count is now 167.
It recovers the original `TriStripDescriptor` and `TriFanDescriptor` interfaces.
Both descriptors retain the 24-byte node layout already used by the primitive base and triangle list.

The count resides at offset 16. The pointer at offset 20 holds 32-bit vertex indices.
The shared structure calls this pointer `coordinates`. Its contents are indices, not direct coordinate values.

| Source group | Complete bodies | Binary addresses |
| --- | --- | --- |
| `renderer_triangles_lifetime.cpp` | 8 | `0x005DE290`, `0x005DE2B0`, `0x005DE460`, `0x005DE480`, `0x005E4230`, `0x005E4270`, `0x005D84C0`, `0x005D8530` |
| `renderer_triangles_access.cpp` | 4 | `0x005E4220`, `0x005E4260`, `0x005DE2E0`, `0x005DE4B0` |
| `renderer_triangles_archive.cpp` | 2 | `0x005E2660`, `0x005E2700` |
| `renderer_triangles_mesh.cpp` | 6 | `0x005DE360`, `0x005DE500`, `0x005DE3D0`, `0x005DE570`, `0x005DE410`, `0x005DE5B0` |

| Table address | Exact entries in order |
| --- | --- |
| `0x006F8840` | `0x005E2660`, `0x005E4220`, `0x005E4230`, `0x005DE3D0`, `0x005D8CE0`, `0x005DE410`, `0x005DE2E0` |
| `0x006F885C` | `0x005E2700`, `0x005E4260`, `0x005E4270`, `0x005DE570`, `0x005D8CE0`, `0x005DE5B0`, `0x005DE4B0` |

The strip constructor and cleanup store `0x006F8840`.
The fan constructor and cleanup store `0x006F885C`.
The next table starts at `0x006F8878` and belongs to the already recovered triangle-list descriptor.
These boundaries prove seven entries for each new table.
Compile-time assertions retain both 28-byte table sizes.
The source reuses the original query method at `0x005D8CE0`.

The strip visitor at `0x005DE2E0` advances one index for each triangle.
It exchanges the last two index positions on alternate triangles.
It rejects a triangle if any pair of its indices is equal.
For each accepted triangle, it calls the supplied visitor through slot zero with the three indices.

The fan visitor at `0x005DE4B0` retains the first index as its center.
It advances through the remaining index pairs and calls the same visitor slot.
It does not reject repeated indices.
Both visitors subtract two from the stored count, then use a signed comparison.
Neither visitor protects against count subtraction overflow or index-array overrun.
The source retains these original behaviors.

The original clone-copy path visits these nodes through slot `0x18`.
Their tables now supply the actual strip and fan visitor bodies for that slot.
The existing clone visitor resolves each index through the vertex-list coordinate interface.
This batch does not define the clone scratch storage or replace that interface.

The archive methods reuse the recovered primitive-base archive body and native `Archive` imports.
They retain their version checks, signed `0x4098` count limit, and four-byte index size.

The graph-copy methods retain reference lookup and registration through the supplied object.
The data-copy methods retain next-node copy, count copy, original allocation, and both memory-copy instructions.
No extra setter or generic triangle algorithm replaces an original body.

The constructors, cleanup, factories, and deleting destructors retain their original calls and flags.
The cleanup methods free the index storage, clear its pointer and count, and invoke the primitive-base cleanup.
The description methods retain the original format strings at `0x00754B38` and `0x00754B50`.
Both strings contain `%snum_vertices = %d\n`.
Their formatter now uses the recovered core diagnostic chain at `006C75A5`. Its current proof is in `.local/core/crt-diagnostic-output-v1`.

The instruction comparison passed for all 547 original instructions, with no omissions.
It permits only symbol, label, number, and repeated-copy syntax conversions.
The listings remain in `.local/graphics/main-selected`.
`triangles-chain.log` and `triangles-deps.log` record the read-only exports.
`geometry-data.txt` records the table words, constructor references, and original descriptor strings.

The focused check calls both original name getters and both visitor return paths for counts -1, zero, one, and two.
It also covers all three repeated-index rejection branches and another strip iteration.
These paths use direct input arrays and no callback or virtual-table replacement.
The shared MSVC Win32 build and both focused check executables passed.
The executables contain no original game-DLL imports.

The positive callback paths, archive, copy, allocation, and cleanup remain unchecked at runtime.
No original executable or DLL ran.

## Shape and child-node graph interfaces

This batch adds 15 complete bodies. The graphics count is now 182.
It recovers the original `ChildNodeDescriptor` base and `ShapeDescriptor` graph interface.
This is descriptor traversal, not a substitute for native geometry rendering.

| Source group | Complete bodies | Binary addresses |
| --- | --- | --- |
| `renderer_shape_lifetime.cpp` | 7 | `0x005D8D80`, `0x005D8D90`, `0x005E3B40`, `0x005DF580`, `0x005DF5A0`, `0x005E43F0`, `0x005D87F0` |
| `renderer_shape_access.cpp` | 2 | `0x005E3B30`, `0x005E43E0` |
| `renderer_shape_archive.cpp` | 2 | `0x005E0360`, `0x005E2FB0` |
| `renderer_shape_graph.cpp` | 4 | `0x005DF630`, `0x005DF670`, `0x005DF6B0`, `0x005DF5D0` |

The child-node constructor calls the recovered common initializer and stores its own table.
It adds no fields to the original 12-byte header.
The shape constructor calls this child-node initializer and clears the pointers at offsets 12 and 16.
The shape factory allocates exactly 20 bytes and increases the reference count after initialization.
The source layout assertions retain these sizes and offsets.

The shape source names the two pointers `first_object` and `second_object`.
Their exact descriptor types remain unproven by these bodies.
The source does not assign geometry or appearance roles without caller evidence.

| Original table | Exact entries in order |
| --- | --- |
| `0x006F860C` | `0x005E0360`, `0x005E3B30`, `0x005E3B40`, `0x005D8CC0`, `0x005D8CE0`, `0x006C4AC0` |
| `0x006F8900` | `0x005E2FB0`, `0x005E43E0`, `0x005E43F0`, `0x005DF630`, `0x005DF670`, `0x005DF6B0` |

The following tables start at `0x006F8624` and `0x006F8918`.
Constructor references prove these table boundaries and six entries for each recovered table.
The new definitions use actual recovered methods, including the shared pure-call method.
Compile-time assertions retain both 24-byte table sizes.

The shape description method visits each non-null stored object through slot `0x0C`.
It retains the existing diagnostic scope and original formatter dependency.
The query method first calls the supplied object through slot `0x08`.
If that call returns zero, the method queries the stored objects through slot `0x10`.
It stops after the first nonzero result.
These are the same graph slots that the recovered geometry and vertex descriptors supply.

The shape graph-copy method first requests an existing copy through the supplied object's slot `0x0C`.
If no copy exists, it calls the real shape factory and copies the original object data.
The data-copy method copies the common name string and visits each stored object through slot `0x14`.
It retains the first-copy failure flag and skips the second copy after that failure.
The graph-copy method retains its original release call on failure and registration call on success.

The child-node archive method retains the common archive call and its own version-one transfer.
The shape archive method adds another version-one transfer and two native persistent-object transfers.
Both methods retain the original archive field at offset five and existing native import declarations.

The cleanup methods retain the original table changes and shared cleanup calls.
The shape cleanup releases both stored pointers and clears them before the child-node cleanup.
The deleting destructors retain the low-bit flag test and original memory free call.

The instruction comparison passed for all 301 original instructions without omissions.
It permits only symbol, label, and number conversions.
`shape-chain.log` and `shape-deps.log` record the successful read-only exports.
The listings remain in `.local/graphics/main-selected`.
`mesh-caller-data.txt` records the shape table words, constructor references, and descriptor strings.
`geometry-data.txt` records the child-node table and string evidence.

The shared MSVC Win32 build compiled all five implementation files and the name check.
Both focused check executables passed. They contain no original game-DLL imports.
`check_renderer_shape_names()` calls only the two actual name getters.
It supplies no replacement object table, native allocator, or callback.

The archive, cleanup, factory, and graph-call paths remain unchecked at runtime.
No original executable or DLL ran. The scratch-buffer extent remains unresolved.

## Appearance descriptor interface

This batch adds ten complete bodies. The graphics count is now 192.
It recovers the original `AppearanceDescriptor` archive and graph interface.
The source retains its material data and seven referenced texture or map objects.
It does not assign appearance roles to the still-unproven shape pointer fields.

| Source group | Complete bodies | Binary addresses |
| --- | --- | --- |
| `renderer_appearance_lifetime.cpp` | 4 | `0x005DED30`, `0x005DF040`, `0x005E43B0`, `0x005D8770` |
| `renderer_appearance_access.cpp` | 1 | `0x005E43A0` |
| `renderer_appearance_archive.cpp` | 1 | `0x005E2DF0` |
| `renderer_appearance_graph.cpp` | 4 | `0x005DF260`, `0x005DF4A0`, `0x005DF530`, `0x005DF0B0` |

The factory at `0x005D8770` allocates exactly `0x9D` bytes.
The source retains this packed 157-byte layout and its original field offsets.
The diagnostic strings supply the field labels in this table.

| Offset | Original field data |
| --- | --- |
| `0x00` | Common 12-byte descriptor header. |
| `0x0C` through `0x24` | Base texture, detail texture, light map, bump map, environment map, specular map, and morph texture pointers. |
| `0x28`, `0x40`, `0x58` | Ambient, diffuse, and specular double triples. |
| `0x70`, `0x78`, `0x80` | Shininess, reflectivity, and opacity doubles. |
| `0x88` | Unknown 32-bit field. |
| `0x8C` | Environment-map index word. |
| `0x90`, `0x94`, `0x98` | Three float scales with the original `EMBM` labels. |
| `0x9C` | Forced-bumpmap byte. |

The constructor retains zero texture pointers, zero color triples, zero shininess, and zero reflectivity.
It sets opacity to double one, each scale to float one, and the index to `0xFFFFFFFF`.
It clears the unknown word and final byte.
It retains the original register use across the common initializer.
The header contains assertions for the size and observed offsets.

The table at `0x006F88E8` contains exactly six entries:
`0x005E2DF0`, `0x005E43A0`, `0x005E43B0`, `0x005DF260`, `0x005DF4A0`, and `0x005DF530`.
The next table starts at `0x006F8900` and belongs to the recovered shape descriptor.
The new definition uses the actual recovered methods and retains the 24-byte table size.

The archive method retains version two and the original older-version handling for the morph texture.
It transfers the seven object pointers and original material fields through native `Archive` methods.
It sets the environment index to `0xFFFFFFFF` after those transfers.
If the pointer at `0x00F6E3E0` is non-null, the method calls that original callback.
The source defines only the actual zero-filled pointer storage. It supplies no callback replacement.

The description method retains all nineteen original strings and the original stack argument widths.
The environment-index string at `0x00754C8C` uses `%f`, but the code passes one 32-bit word.
The source preserves this original format mismatch.
It also preserves the three x87 float-to-double scale conversions.
The diagnostic formatter at `006C75A5` now has a complete core source recovery. Its current proof is in `.local/core/crt-diagnostic-output-v1`.

The query and copy methods retain their seven-object traversal, reference lookup, failure branches, and registration calls.
The data-copy method retains its raw double-word copies and texture-object copies through slot `0x14`.
It does not copy the unknown word at `0x88`, as in the original body.
The cleanup releases all seven referenced objects and clears their pointers before the common cleanup.
The deleting destructor retains its original low-bit flag test and memory free call.

The instruction comparison passed for all 744 original instructions without omissions.
A separate string comparison passed for all nineteen original strings.
The successful read-only exports appear in `appearance-chain.log`, `appearance-copy.log`, and `appearance-data.log`.
The listings remain in `.local/graphics/main-selected`.
`appearance-data.txt` records the strings, zero callback value, and callback reader and writer references.
`mesh-caller-data.txt` records the original table and constructor references.

The shared MSVC Win32 build and both focused check executables passed.
Their imports contain only Windows and development DLLs.
`check_renderer_appearance_name()` calls the actual independent name getter.
The source supplies no substitute native allocator, virtual method, or callback fixture.

The native archive, allocation, cleanup, callback, diagnostic, and graph paths remain unchecked at runtime.
No original executable or DLL ran. The scratch-buffer extent remains unresolved.

## Texture descriptor interface

This batch adds ten complete `NR2003.exe` bodies and the actual texture descriptor table.
The appearance descriptor already uses texture objects through the common graph interface.
The source retains the original filename, archive callback, image-load, cache, and graph-copy paths.
It does not supply substitute image decoders or cache storage.

| Source group | Complete bodies | Binary addresses |
| --- | --- | --- |
| `renderer_texture_lifetime.cpp` | 5 | `0x005DEAC0`, `0x005DEB50`, `0x005E4370`, `0x005D8700`, `0x005DEAE0` |
| `renderer_texture_access.cpp` | 1 | `0x005E4360` |
| `renderer_texture_archive.cpp` | 1 | `0x005E29E0` |
| `renderer_texture_copy.cpp` | 2 | `0x005DECE0`, `0x005DEBA0` |
| `renderer_texture_load.cpp` | 1 | `0x005E2B30` |

The factory allocates exactly `0x16` bytes.
The packed layout contains the common 12-byte header, an image pointer at `0x0C`, and a filename pointer at `0x10`.
Two bytes follow at `0x14` and `0x15`. The initializer clears the first byte and sets the second byte to one.
The header contains size and offset assertions. The byte names do not imply unproven roles.

The table at `0x006F88C8` contains exactly eight entries:
`0x005E29E0`, `0x005E4360`, `0x005E4370`, `0x005D8CC0`, `0x005D8CE0`, `0x005DECE0`, `0x005E2B30`, and `0x005DEAE0`.
The appearance table starts at `0x006F88E8`, which establishes the 32-byte boundary.
The source reuses the actual common description and query methods.
The getter retains the original `TextureDescriptor` string from `0x00755148`.

The filename method frees the old string before it counts and copies the new string.
It retains the original null-input and alias hazards. It does not add a string limit or repair allocation failures.
The cleanup frees the filename, decrements the image reference count, and calls the image destructor through its actual first slot.
It then calls the common descriptor cleanup.

The archive method retains version two, the older-version byte handling, and native `Archive` transfers.
It uses the canonical `fileGetFailedLoadCallback`, `filePushDir`, and `filePopDir` declarations from `runtime/rts.h`.
The callback receives zero. Return two attempts the load, return zero cancels, and other values repeat the callback.
The source retains this unbounded original retry loop and its directory restoration paths.

The loader retains all 704 original bytes of control flow.
It checks the canonical renderer through slot `0x104` and retains both incoming stack arguments.
It allocates an image record of exactly `0x42` bytes and writes only the original initialized fields.
The record has an initial reference count of one and a table pointer to `0x006F85D8`.
It is not the separate bitmap object with table `0x006F380C`.
The source does not zero the uninitialized record fields or free the new record on every failure.

The data-copy method retains the original filename allocation and two-byte copy.
It allocates the destination image record, but it passes the source image to `0x005EA190`, as in the original instructions.
The source does not correct this original behavior or add cleanup for partially copied data.
The graph-copy method retains the original lookup, factory, copy-failure release, and graph registration calls.

The image-lifetime batch now supplies the original one-entry table at `0x006F85D8` and its actual deleting destructor.
The cache-startup batch now supplies one original twenty-byte tree for the anchors at `0x00F6E468`, `0x00F6E46C`, and `0x00F6E474`.
The source preserves their relative addresses through one owner and exact field addends.
The image-source batch now supplies the bodies at `0x005E9740`, `0x005E9A00`, and `0x005EA190`.
Their selected instruction exports establish the register arguments and stack cleanup.
The next batch supplies the cache methods and image follow-up method that this loader calls.
The source reuses the actual bounded string-copy function at `0x006C4B00`.

The instruction comparison passed for all 627 instructions across the ten bodies.
It permits only source symbols, branch labels, and MSVC assembly syntax changes.
The successful read-only exports appear in `texture-chain.log`, `texture-deps.log`, and `texture-boundary.log`.
Earlier constructor and loader exports appear in `geometry-discovery.log` and `geometry-identify.log`.
The listings remain in `.local/graphics/main-selected`. The original table data remain in `geometry-data.txt` and `mesh-caller-data.txt`.

`check_renderer_texture_descriptor_name()` calls only the actual independent name getter.
The shared MSVC Win32 build and both focused check executables passed.
Their imports contain only Windows and development DLLs. They do not import game or Vorbis DLLs.
The allocation, archive callback, image-load, cache, cleanup, and graph paths remain unchecked at runtime.
No original executable or DLL ran. The scratch-buffer extent remains unresolved.

## Texture cache and image cleanup

This batch adds ten complete `NR2003.exe` bodies downstream of the texture loader.
It supplies the actual cache lookup, insertion, key, and allocator methods.
It also supplies the renderer follow-up and image surface cleanup methods.
It does not define the unresolved allocator storage. The cache-startup batch supplies the actual cache tree.
The image-lifetime batch supplies the actual image table.

| Source group | Complete bodies | Binary addresses |
| --- | --- | --- |
| `renderer_texture_cache_lookup.cpp` | 2 | `0x005E45A0`, `0x005E45B0` |
| `renderer_texture_cache_insert.cpp` | 1 | `0x005E4630` |
| `renderer_texture_cache_key.cpp` | 3 | `0x005E4880`, `0x005E48B0`, `0x005E49E0` |
| `renderer_texture_cache_allocator.cpp` | 2 | `0x005E4990`, `0x005E49C0` |
| `renderer_texture_cache_image.cpp` | 2 | `0x005E9F60`, `0x005E92A0` |

The key methods copy exactly 256 filename bytes and retain the image pointer at offset `0x100`.
The key size is `0x104` bytes. The allocated node size is `0x114` bytes, with its key at offset `0x10`.
The source reuses the actual 16-byte `ResourceNodeBase` layout.
The header contains size and offset assertions for the observed key and node fields.

The key methods call the canonical bounded copy at `0x006C4B00` and bounded comparison at `0x006C4FE0`.
The comparison body belongs to the core source count, not this graphics count.
The key constructor and copy method retain raw pointer copies without reference-count changes.
The less method returns true for identical key pointers, as in the original instructions.

The lookup retains the original left and right traversal and its embedded sentinel at cache offset four.
It returns the result pointer in `EAX`, including the empty-tree path.
An incoming pointer identical to a node filename takes the right branch.
The final identical-pointer test also rejects a candidate. The source preserves these alias behaviors.

The insertion retains all 577 original bytes of control flow, including the complete color changes and tree rotations.
It calls the actual `ResourceNodeAllocator::allocate_0045baa0` and `initialize_node_base_0045b1f0` methods.
It uses the original `Node` allocation string from `0x0073473C`.
Allocation failure returns the embedded sentinel without an added fallback allocator.
The source retains the original node registration and count update.

The allocator getter sets bit zero of the guard at `0x00FAE605` and registers its actual cleanup with `0x006C4F40`.
It returns the address `0x00FAE620`. The insertion uses that address plus `0x114` as its allocator object.
Both original storage anchors remain external declarations because their complete storage extent remains unresolved.
The cleanup body at `0x005E49C0` contains exactly one `RET` instruction. It is not a substitute empty implementation.

The image follow-up calls the canonical renderer through slot `0xF4` with the original three stack arguments.
If the renderer returns one, it calls the actual surface-array cleanup at `0x005E92A0`.
The cleanup releases non-null surfaces in reverse order through the existing `release_main_surface_005EBA40` body.
It then clears the count at image offset `0x28`, frees the array at `0x30`, and clears that pointer.
The source retains the original count and pointer assumptions. It does not add bounds or null-array repairs.

The instruction comparison passed for all 358 instructions across the ten bodies.
It permits only source symbols, branch labels, and MSVC hexadecimal syntax changes.
The selected read-only exports appear in `texture-cache-deps.log` and `texture-cache-lifetime.log`.
The earlier caller exports appear in `texture-boundary.log`. All listings remain in `.local/graphics/main-selected`.
`texture-cache-proof.txt` records the comparison scope.

The shared MSVC Win32 build and both focused check executables passed.
Their imports contain only Windows and development DLLs. No original DLL ran.
`check_renderer_texture_cache()` calls the actual end, lookup, key, key-copy, and less methods.
It covers empty and three-node trees, misses, 256-byte nonterminated keys, unsigned byte ordering, pointer copies, and the original alias behaviors.
The check supplies no virtual methods or substitute native allocator.

The insertion, allocator, renderer follow-up, and surface cleanup remain unchecked at runtime.
The original storage extents and scratch-buffer extent remain unresolved.

## Texture image-source paths

This batch adds six complete `NR2003.exe` bodies connected to the texture loader.
It retains the actual filename preparation, renderer path, surface read path, and surface skip path.
It supplies no replacement decoder, renderer object, or native file implementation.

| Source group | Complete bodies | Binary addresses and sizes |
| --- | --- | --- |
| `renderer_texture_image_filename.cpp` | 2 | `0x005E9740` (267 bytes), `0x005E9850` (418 bytes) |
| `renderer_texture_image_renderer.cpp` | 1 | `0x005E9A00` (166 bytes) |
| `renderer_texture_image_load.cpp` | 1 | `0x005EA190` (213 bytes) |
| `renderer_texture_image_surfaces.cpp` | 1 | `0x005EA270` (496 bytes) |
| `renderer_texture_image_skip.cpp` | 1 | `0x005EA460` (142 bytes) |

The body at `0x005E9740` returns a filename-derived key, despite its earlier source name `read_texture_header_005e9740`.
It does not read an image header. It copies the native filename and compares its prefix with the native home directory.
It retains the original backslash fallback and the suffix after the last pipe character.
It allocates the filename length plus eleven bytes, then appends the original suffix without an additional capacity check.
The two original fallback strings at `0x007553D4` and `0x007553D6` each contain the bytes `5C 00`.

The preparation method first frees both old path pointers at image offsets `0x10` and `0x14`.
It retains the original suffix comparison, directory truncation, and raw string copies.
Both filename methods retain their unbounded copies into the original 1028-byte automatic buffers.
The preparation method also retains the original writes through a null result after allocation failure.
The source does not add filename validation, failure cleanup, or an alias-safe copy.

The renderer path retains its null-renderer return and call through slot `0xF8`.
It stores the filename-derived key at image offset eight and passes the image address plus `0x18` to the renderer.
Renderer failure frees the key and both prepared paths, then clears those pointers.
The main load method retains the file-position update, all three incoming flag bytes, and its separate renderer and surface-read paths.
It retains the original surface cleanup call on failure.

The surface read and skip methods each read the original 32-byte header as two bytes followed by thirty bytes.
They accept only the original versions two, three, and four.
The surface reader retains the actual x87 level selection and renderer call through slot `0xF0`.
The original float constants at `0x006EA454` and `0x006E97D8` contain zero and one.
The source preserves the original stack comparison, decrement loops, and shifts by `CL`.
It adds no range checks for exponent, surface count, or allocation-size overflow.

The reader allocates the actual pointer array, clears its entries, and reads surfaces in reverse index order.
It calls the existing complete `read_main_surface_005eb930` body.
It retains the packed image field writes through offset `0x41`, including the unaligned words at `0x35` and `0x3D`.
Both read and skip methods call the original chunk validator at `0x005EB9C0`.
The next batch supplies that complete body with its observed file argument and caller stack cleanup.
The source does not replace chunk validation with a seek operation.

The source uses canonical native `fileName`, `fileGetHomeDir`, `fileGetCurrentPosition`, and `_fileReadExact` declarations.
It also uses the canonical last-character search at `0x006C5B20`. The core source count includes that search body.
The skip method at `0x005EA460` ignores the incoming object register and retains its original four-byte stack cleanup.
Its source declaration uses `__stdcall` for the single file argument. The other object methods retain the original `ECX` arguments.

The instruction comparison passed for all 634 instructions across the six bodies.
It permits only source symbols, branch labels, MSVC number syntax, repeat-instruction syntax, and x87 register spelling.
The read-only exports appear in `texture-image-deps.log` and the earlier `texture-boundary.log`.
The complete listings remain in `.local/graphics/main-selected`.
`texture-image-proof.txt` records the instruction scope and the original constant bytes.

No new runtime fixture calls the native file, allocation, decoder, or renderer paths.
The shared MSVC Win32 build and both focused checks pass with all five new image source files.
Import inspection finds no original game DLLs in those check executables.
These paths remain unchecked at runtime. No original executable or DLL ran.
The original storage extents and scratch-buffer extent remain unresolved.

## Texture surface chunk validation

This batch adds three complete `NR2003.exe` bodies and the actual three-entry parse table.
The texture surface read and skip methods now call the recovered validator instead of an unresolved declaration.
The source shares the existing rejection callback. It does not count that body a second time.

| Source | Complete bodies | Binary addresses and sizes |
| --- | --- | --- |
| `main_surface_validation.cpp` | 3 | `0x005EB9C0` (114 bytes), `0x005EBB30` (119 bytes), `0x005EBCE0` (94 bytes) |

The table at `0x007553FC` contains these exact identifier and callback pairs:

| Identifier | Original callback | Source body |
| --- | --- | --- |
| `0x424D4844` (`BMHD`) | `0x005EBB30` | Validate and read the surface header. |
| `0x434D4150` (`CMAP`) | `0x005EBBB0` | Existing rejection callback, which returns zero. |
| `0x44415441` (`DATA`) | `0x005EBCE0` | Validate the data header, then skip its payload. |

The table contains three eight-byte entries. The validator passes the actual count three to native `piffParseContainer`.
The source shares the existing `MainSurfaceEntry` type with the surface reader table at `0x007553E4`.
The original six table words came directly from the local executable bytes.

The validator first calls native `piffPeekChunkHeader` and requires the original `BMAP` identifier `0x424D4150`.
It initializes only the original context bytes at offsets `0x0E` and `0x0F`, plus the pointer at `0x10`.
The remaining context bytes retain the original uninitialized state until the header callback fills them.
Successful container parsing must also set the header-read byte before the validator returns one.

The header callback reads the actual chunk header and compares its identifier, version, and size with all three incoming values.
It requires the original fourteen-byte payload, reads exactly those bytes, and sets the context header-read byte.
Unlike the surface reader header callback at `0x005EBA80`, this callback does not allocate a surface.
The data callback also compares all three header values before it calls native `fileSeekFromCurrent` with the original payload size.
It returns the original native seek result without a replacement file reader or extra size checks.

The instruction comparison passed for all 124 instructions across the three bodies.
The comparison covers all 327 original bytes of function scope and permits only symbols, branch labels, and MSVC hexadecimal syntax changes.
The successful read-only exports appear in `texture-chunk-validation.log`.
The full instruction and decompiler listings remain in `.local/graphics/main-selected`.
`texture-chunk-proof.txt` records the instruction scope, exact table words, and existing callback reuse.

No new runtime fixture calls the native parser, file reader, or seek function.
The shared MSVC Win32 build and both focused checks pass with the validator source.
Import inspection finds no original game DLLs in those check executables.
These native paths remain unchecked at runtime. No original executable or DLL ran.
The original storage extents and scratch-buffer extent remain unresolved.

## Texture image lifetime and cache removal

This batch adds four complete `NR2003.exe` bodies and resolves the actual image table.
It retains the image destructor, cache removal, native memory calls, and renderer-object release.
It does not define cache or allocator storage from unproven extents.

| Source group | Complete bodies | Binary addresses and sizes |
| --- | --- | --- |
| `renderer_texture_image_lifetime.cpp` | 2 | `0x005D5360` (34 bytes), `0x005E91A0` (256 bytes) |
| `renderer_texture_image_cache_end.cpp` | 1 | `0x005EA8B0` (12 bytes) |
| `renderer_texture_image_cache_erase.cpp` | 1 | `0x005EA8C0` (179 bytes) |

The image table at `0x006F85D8` contains exactly one pointer to the deleting destructor at `0x005D5360`.
The next table at `0x006F85DC` belongs to a separate twelve-byte descriptor object.
That object's destructor at `0x005E3AC0` and factory at `0x005D8A90` each write `0x006F85DC` as the object table.
These actual table writes establish the image table's four-byte boundary.
The source does not append the adjacent descriptor methods to the image table.

The deleting destructor calls the complete image cleanup before it examines bit zero of the original stack flag.
If that bit is set and the object pointer is non-null, it calls the canonical native memory free.
It returns the original object pointer and retains its four-byte stack cleanup.

The image cleanup searches the actual cache with a 256-byte filename copy and the original cache-root payload.
It removes a matching cache node through the complete method at `0x005EA8C0`.
It then frees the strings at image offsets eight, `0x10`, and `0x14`.
It does not clear those three freed pointers, as in the original body.
It calls the referenced renderer object's slot four, clears the pointer at `0x18`, and calls the existing surface-array cleanup.
The source does not add a renderer-interface replacement or repair repeated cleanup hazards.

The cache removal retains the empty-tree return, successor traversal, count decrement, node unlink, and native memory free.
It reuses the actual minimum-node method at `0x004712E0` and the recovered `ResourceNodeBase::remove_005cfe04` method.
It clears all three node links before the memory free.
The cache-startup batch now defines the original guard byte at `0x00FAE600` from its zero-filled PE storage.
The source retains both guard checks and both possible registrations of the actual cleanup at `0x005E49C0`.
It does not infer allocator storage from this byte.

The end method at `0x005EA8B0` returns the output pointer in `EAX` and writes the cache address plus four through it.
Its source retains the original twelve-byte body instead of an alias to the earlier end method.
The existing cache check now calls this actual independent body and checks both pointer results.
The check supplies no renderer object, virtual method, native allocator, or cache-global replacement.

The instruction comparison passed for all 161 instructions across the four bodies.
The comparison covers all 481 original bytes of function scope and permits only symbols, branch labels, and MSVC hexadecimal syntax changes.
The successful read-only exports appear in `texture-image-lifetime.log`, `texture-image-dispose.log`, and `texture-image-cache-erase.log`.
The complete listings remain in `.local/graphics/main-selected`.
`texture-image-lifetime-proof.txt` records the instruction scope, table boundary, and reused dependencies.

The image cleanup, deleting destructor, and cache removal remain unchecked at runtime.
No original executable or DLL ran. The allocator and scratch-buffer storage extents remain unresolved.

## Texture cache initialization and teardown

This batch adds five complete `NR2003.exe` bodies and the proven cache-state owner.
It supplies the original startup wrapper, initializer, cleanup registration, global cleanup, and recursive node cleanup.
It does not supply an allocator object or infer a scratch-buffer capacity.

| Source group | Complete bodies | Binary addresses and sizes |
| --- | --- | --- |
| `renderer_texture_cache_startup.cpp` | 2 | `0x005E90C0` (10 bytes), `0x005E9100` (12 bytes) |
| `renderer_texture_cache_initialize.cpp` | 1 | `0x005E90D0` (33 bytes) |
| `renderer_texture_cache_clear.cpp` | 1 | `0x005E9110` (140 bytes) |
| `renderer_texture_cache_nodes.cpp` | 1 | `0x005EA980` (139 bytes) |

The initializer writes these exact five words:

| Original address | `ResourceTree` field | Original initialized value |
| --- | --- | --- |
| `0x00F6E468` | Count at offset zero. | Zero. |
| `0x00F6E46C` | Sentinel color at offset four. | Zero. |
| `0x00F6E470` | Sentinel parent at offset eight. | Address `0x00F6E46C`. |
| `0x00F6E474` | Sentinel left/root pointer at offset twelve. | Null. |
| `0x00F6E478` | Sentinel right pointer at offset sixteen. | Null. |

These writes match the actual twenty-byte `ResourceTree` layout already used by the recovered cache methods.
The global cleanup accesses a separate guard byte at `0x00F6E47C`, immediately after the tree.
Together, the initializer, field references, and next guard establish this exact object span.
`renderer_texture_cache_data.cpp` defines one tree owner. The source does not define three independent address anchors.
Existing loader and image cleanup instructions now use this owner with the original four-byte and twelve-byte addends.

The tree and guard bytes at `0x00F6E47C` and `0x00FAE600` occupy the original zero-filled tail of the PE `.data` section.
The section starts at RVA `0x0031B000`, with virtual size `0x00895000` and raw size `0x00046000`.
All three addresses fall after its raw bytes and within its virtual bytes.
Their source definitions retain the original zero values before the explicit cache initializer runs.
This evidence does not establish the allocator object extent at `0x00FAE620`.

The startup wrapper at `0x005E90C0` appears in the original initializer table at `0x0071E628`.
It calls the initializer, then transfers control to the original cleanup registration method.
That method registers the actual cleanup at `0x005E9110` through canonical `register_exit_006c4f40`.
The source does not add automatic execution of this wrapper from an unrelated constructor.

The global cleanup sets bit zero of its guard before it traverses the cache root.
It clears both child links, retains the original allocator getter and guard handling, and frees the root through canonical native memory free.
It then clears only the original root and count fields. It does not reset the remaining sentinel fields or disposal guard.
The recursive cleanup retains left-first and right-second traversal, both original guard checks, node free, and count decrement.
It does not add a recursion limit or release an image pointer that the original body does not release.

The instruction comparison passed for all 106 instructions across the five new bodies and their 334-byte original scope.
A second comparison covered the three existing image cleanup and loader bodies after the address conversion.
All 420 instructions in the eight affected bodies matched their original listings.
The complete listings remain in `.local/graphics/main-selected`.
`texture-cache-state-proof.txt` records the object fields, PE section values, address conversion, and instruction scope.

The selected exports for `0x005E90D0` and `0x005EA980` appear before an unrelated boundary error in `texture-cache-initialize.log`.
The requested address `0x005EA900` belongs to the existing erase body. It adds no new recovered function.
The successful wrapper and registration exports appear in `texture-cache-initialize-callers.log`.
The successful global cleanup export appears in `texture-cache-clear.log`.

The shared MSVC Win32 Debug build and both focused check executables passed.
Their imports contain no original DLLs. The actual initializer check passed for all five fields and the unchanged disposal guard.
The check runs only the recovered initializer. It does not call native memory free, cleanup registration, or recursive cleanup.
Those paths remain unchecked at runtime. No original executable or DLL ran.
The allocator and scratch-buffer storage extents remain unresolved.

## Texture image load callers and references

This batch supplies six unique graphics bodies connected to the recovered image loader and renderer binding.
Two release dependencies reuse the existing core bodies at `005D3E60` and `005D3E90`.
The earlier eight-body graphics count included those core providers twice.
It retains the original path open, image allocation, file-position suffix, bind, and reference-count operations.
It supplies no file, allocator, formatter, or renderer replacement.

| Source group | Complete bodies | Binary addresses and sizes |
| --- | --- | --- |
| `renderer_texture_caller_path.cpp` | 2 | `0x005D3B60` (73 bytes), `0x005D3D80` (67 bytes) |
| `renderer_texture_caller_file.cpp` | 1 | `0x005D3BB0` (456 bytes) |
| `renderer_texture_caller_bind.cpp` | 1 | `0x005D39D0` (97 bytes) |
| `renderer_texture_caller_references.cpp` | 2 | `0x005D3E50` (8 bytes), `0x005D3E80` (8 bytes) |

The path loader clears the output, opens the original path through native `libfileOpenRead`, and requires the native result one.
It calls the file loader with the actual three flag values zero, zero, and one.
It closes the file after that call, regardless of the load result.
The path bind method then passes the actual image and flag one to `0x005D39D0`.
Load failure clears its output and returns zero.

The file loader allocates exactly `0x42` bytes and retains the actual one-entry image table at `0x006F85D8`.
Its inline field initialization matches the earlier loader and copy bodies.
The source writes only those original fields. It does not clear the remaining image bytes.
The loader calls the complete method at `0x005EA190` with all three original incoming flag words.

If the native file position is nonzero, the loader copies the short filename and appends the original `|%d` suffix.
The format string at `0x00754660` contains the bytes `7C 25 64 00`.
The source retains the sixteen-byte automatic format buffer, signed decimal conversion, and filename allocation with fifteen extra bytes.
It calls canonical `nr2003::core::format_006c4f81`, which remains an original source dependency.
If the file position is zero, it uses the native short filename without that allocation.

The loader retains the original temporary-string cleanup, image-reference decrement, and deleting-destructor calls.
If image allocation fails and the later suffix allocation also fails, the original failure path dereferences the null image pointer.
The source preserves this path. It does not add an early image-allocation return or alternate memory allocator.
It also retains the original unbounded filename scan and raw copies.

The bind method uses the renderer object at image offset `0x18`, if present, and calls its actual slot zero.
Otherwise, it uses the canonical renderer through slot `0xF4` with the original output, image, and flag arguments.
It releases one image reference in every path, including renderer failure and a null renderer.
If the remaining signed count is nonpositive, it calls the actual image deleting destructor through slot zero with flag one.
Its return value retains the original comparison with result one.

The reference methods retain each distinct original body, even where their instructions match.
The two release bodies use the canonical providers in `src/core/resource_release.cpp`.
Graphics does not add wrapper bodies or duplicate release definitions.
The retain methods increment the DWORD at offset four without a null guard or overflow check.
The release methods decrement that DWORD and use the original signed positive-count branch.
For a nonpositive result, they call the actual deleting slot with flag one and return true in `AL`.
Otherwise, they return false in `AL`. The source does not replace this behavior with a shared-pointer model.

The earlier instruction comparison covered all 307 instructions across eight original bodies and 763 original bytes.
The unique graphics scope contains six bodies and 709 original bytes after removal of the two duplicate release definitions.
It permits only symbols, branch labels, MSVC hexadecimal syntax, and repeat-instruction syntax changes.
The successful read-only exports appear in `texture-image-callers.log` and `texture-image-references.log`.
The complete listings remain in `.local/graphics/main-selected`.
`texture-image-caller-proof.txt` records the instruction scope, format bytes, and actual dependency reuse.

Static inspection of `rts.dll` identified `fileShortName` as `const char* __cdecl fileShortName(PapyFile*)`.
Its original decorated name is `?fileShortName@@YAPBDPAVPapyFile@@@Z`, ordinal 207, RVA `0x6A70`.
The source uses the canonical native declaration instead of an import wrapper.
The exact export passed the local link-only probe. That probe did not run.

`check_renderer_texture_references()` calls the two actual retainers and the two canonical core release providers.
Its guarded object contains a real `ReferenceResource` header, not a cast of an unrelated renderer struct.
It covers positive non-destructor counts, increment wrap, signed decrement wrap, and adjacent guard fields.
It does not supply a virtual method or call a deleting slot.
Private evidence in `.local/graphics/reference-canonical` checks original spans, cdecl and thiscall contracts, unique owners, and actual caller bindings.
The shared MSVC Win32 Debug build and both focused check executables passed, including this actual reference check.
Their imports contain no original DLLs.
The file, image allocation, formatting, bind, and deleting-slot paths remain unchecked at runtime.
No original executable or DLL ran. Allocator and scratch-buffer extents remain unresolved.

## OpenGL image binding and cache keys

This batch adds eight complete renderer functions. Two native import bridges do not increase the function count.

| Address | Source method | Bytes | Instructions |
| --- | --- | --- | --- |
| `0x100341e0` | `bind_ogl_texture_100341e0` | 583 | 177 |
| `0x10034430` | `lookup_ogl_texture_10034430` | 267 | 79 |
| `0x100369d0` | `initialize_ogl_texture_key_100369d0` | 16 | 4 |
| `0x100369e0` | `set_ogl_texture_image_key_100369e0` | 16 | 4 |
| `0x10036a00` | `set_ogl_texture_key_10036a00` | 84 | 39 |
| `0x10036aa0` | `dispose_ogl_texture_key_10036aa0` | 34 | 12 |
| `0x10037100` | `copy_ogl_texture_record_10037100` | 46 | 15 |
| `0x10036ca0` | `destroy_ogl_texture_key_10036ca0` | 34 | 13 |

The constructor at `0x100126e0` installs the interface table at `0x100659f8`.
The actual table contains `0x100341e0` at slot `0xf4` and `0x10034430` at slot `0xf8`.
Their table entries occupy `0x10065aec` and `0x10065af0`.
The source does not create a partial interface table.

The binding method searches the actual texture cache and handles both cache hits and cache misses.
It acquires the texture interface at object offset `0x34` through the original virtual call.
The cache-miss path allocates `0xbd` bytes and calls the original texture constructor and population method.
It preserves the original update, context, insertion, release, and failure branches.
The second cache condition uses the exact nine-byte string `".cup.car"` at `0x100720fc`.

Both interface methods remove twelve argument bytes from the stack.
The lookup method ignores incoming `ECX`. Its source declaration uses `__stdcall` with three stack arguments.
The binding method retains the original `ECX` receiver through the existing fastcall convention.
The source leaves the actual renderer object at `0x10079e64` unresolved.
This object differs from the conversion interface at `0x10079e88`.

The original key occupies eight bytes. Its string pointer occupies offset four.
The original cache record occupies twelve bytes. Its texture pointer occupies offset eight.

The key table at `0x10066ee4` contains one pointer, to `0x10036ca0`.
The adjacent word at `0x10066ee8` contains float data `0x4051eb85`, not another method.
The header contains assertions for these object sizes and field offsets.

The key setter retains the original string scan, native allocation, and byte copy.
It does not free an existing string or accept a null input string safely.
The record copy returns its record even if the string allocation fails.
The deleting method frees the object only if the low flag bit is set.
The source adds no guards to these original paths.

The import address table (IAT) contains DLL function pointers.
The native allocation bridge at `0x10057d0e` contains the original six-byte jump through IAT entry `0x100653ac`.
The native free bridge at `0x10057d08` contains the original six-byte jump through IAT entry `0x100653b0`.
These entries name `rts.dll` exports `?_memAlloc@@YA?AW4success@@PAPAXK@Z` and `?_memFree@@YAXPAX@Z`.
Their import hints are 150 and 152. Their actual RTS export ordinals are 151 and 153.

The bridges use the canonical native declarations. They do not replace the allocator.
The original five-byte calls and all internal branch displacements remain unchanged.

The complete-span comparison passed for 1080 body bytes and twelve bridge bytes.
It compared every byte outside relocation fields and checked all 61 relocation targets against original operands and source symbols.
A relocation field supplies an address when the linker builds the program.
The comparison also passed for both interface entries, the key table, and the exact tag bytes.
The local command is `& .local/graphics/CompareOglTexture.ps1`.
The selected evidence contains 343 body instructions.

The shared MSVC Win32 Debug build and both focused checks passed with these sources.
The checks are `pixels_check.exe` and `recovery_check.exe`.
The optimized Win32 Release library build also passed.
The import check found only Windows and development DLLs. The actual SafeSEH table check also passed.
SafeSEH identifies permitted exception handlers in a Windows executable.
No original DLL or executable ran.

These new methods received static checks, not a runtime texture fixture.
Their real cache, context, GPU, and native allocation dependencies remain unresolved or unrun.
The declarations preserve the observed call conventions and stack cleanup for those dependencies.
The cache anchors at `0x1016f9f4`, `0x1016f9f8`, `0x1016fa00`, and `0x1016fa08` remain declarations without guessed storage sizes.
The source supplies no replacement renderer, callback, virtual method, or cache capacity.

## OpenGL cache search and insertion

This batch adds eight complete methods used by the image binding and lookup methods.
The source retains the actual tree algorithm rather than a replacement container.

| Address | Source method | Bytes | Instructions |
| --- | --- | --- | --- |
| `0x10036c70` | `copy_ogl_texture_key_10036c70` | 37 | 12 |
| `0x10036a80` | `less_ogl_texture_key_10036a80` | 28 | 10 |
| `0x10036d90` | `find_ogl_texture_cache_10036d90` | 93 | 41 |
| `0x10006140` | `end_ogl_texture_cache_10006140` | 12 | 4 |
| `0x10036df0` | `insert_ogl_texture_cache_10036df0` | 568 | 196 |
| `0x100371d0` | `copy_ogl_texture_node_record_100371d0` | 43 | 15 |
| `0x100063e0` | `allocate_ogl_texture_node_100063e0` | 43 | 15 |
| `0x10006410` | `initialize_ogl_texture_node_10006410` | 16 | 7 |

The key comparison calls the actual case-insensitive comparison at `0x100641f0`.
That original comparison also contains a locale-dependent path. Its recovered source appears in the next section.
The source does not replace it with a host string comparison.

The search walks the original left and right links and returns the original sentinel on a miss.
The sentinel occupies tree offset four. The search reads the root through tree offset twelve.

The insertion method allocates a node and copies the actual key and texture pointer.
It retains both mirrored red-black tree rotations, recoloring, parent updates, root updates, and the count increment.
A red-black tree stores a color in each node to keep searches short.
The source retains the original allocation-failure return through the sentinel.
The key and payload copy methods also retain the original string-allocation failure behavior.

Each allocated node occupies `0x1c` bytes.
The color, parent, left link, and right link occupy offsets zero, four, eight, and twelve.
The twelve-byte key and texture record occupies offset sixteen.
The node initializer clears only the first sixteen bytes.
The header contains assertions for the node pointers, record offset, and complete node size.
These facts do not establish the size of any global cache or allocator.

The allocation method retains the original call through the native memory bridge at `0x10057d0e`.
It removes twelve argument bytes from the stack, including the original ignored flags and label arguments.
The insertion method supplies the exact five-byte `"Node"` label at `0x1006a434`.
The source reuses the original one-entry key table at `0x10066ee4`.
No new native import or replacement allocator is necessary.

The allocator provider at `0x10037200` now has recovered source in the next section.
Its original instructions register an exit callback once and return the anchor at `0x1018ee40`.
The source does not define that anchor or guess its storage size.
The texture constructor, context methods, and GPU methods also remain outside this bounded batch.
The selected instructions and ABI evidence remain in `.local/graphics/selected`.

The complete-span comparison passed for all 840 body bytes and 300 instructions.
Every byte outside relocation fields matches the original, including all internal branch displacements.
All fourteen relocation targets match the original operands and actual source symbols.
The exact five-byte label also matches the original data.
The local command is `& .local/graphics/CompareOglCache.ps1`.

Two explicit instruction encodings retain the original zero displacement for stack addresses.
Their original bytes are `8d 4c 24 00` and `8b 44 24 00`.
MSVC otherwise removes the displacement byte from each instruction.
The allocation call retains the original six-byte import bridge and five-byte call instruction.
The new methods received static checks only. Their native allocation and cache paths remain unrun.

The shared MSVC Win32 Debug build passed with both new cache sources.
Both `pixels_check.exe` and `recovery_check.exe` passed.
The import check found only Windows and development DLLs. The actual SafeSEH table check also passed.
No original executable or DLL ran during this batch.

## OpenGL cache locale and allocator provider

This batch adds five complete methods from the actual cache dependency chain.
The source retains the renderer's own comparison and callback behavior.

| Address | Source method | Bytes | Instructions |
| --- | --- | --- | --- |
| `0x100641f0` | `compare_ogl_name_100641f0` | 208 | 85 |
| `0x1005f889` | `lower_ogl_character_1005f889` | 203 | 78 |
| `0x10037200` | `get_ogl_cache_allocator_10037200` | 41 | 12 |
| `0x10057a30` | `ogl_shared_exit_callback_10057a30` | 1 | 1 |
| `0x100595d3` | `register_ogl_exit_callback_100595d3` | 18 | 8 |

The comparison reads the actual locale identifier through the anchor at `0x1017ab94`, at offset eight.
The same identifier occupies `0x1017ab9c` in the lowercase method.
The zero-locale path folds ASCII uppercase letters and returns the original comparison result.
The nonzero-locale path retains the atomic reader count, writer condition, and lock number `0x13`.
It calls the actual lowercase method for unequal characters.
The source does not use a host comparison or a different character table.

The lowercase method retains the original single-byte and multibyte paths.
It reads the original classification pointer at `0x100729a0` and multibyte width at `0x10072bac`.
Their original file values are `0x100729aa` and one.
The method retains character classification and the original mapping call at `0x10063234`.
The lock and classification routines now have recovered source in the next section.
The mapping routine appears in the later text-wrapper section.
The source does not define their locale state or table capacity.

The allocator provider reads the actual guard byte at `0x1018ee5d`.
It sets the low bit before the exit registration call and returns the actual anchor at `0x1018ee40`.
It preserves the original behavior if callback registration fails.
The callback at `0x10057a30` contains exactly one instruction, `RET`.
This is the real shared callback, not a replacement destructor.
The source does not create singleton storage or infer its size.

The exit registration method calls the original exit-list writer at `0x10059555`.
It returns zero for a nonzero result and minus one for a zero result.
The source preserves that call and its original stack cleanup.
The exit-list writer now has recovered source in the next section. The source does not create a host callback list.
These five methods introduce no new native imports.

The complete-span comparison passed for all 471 body bytes and 184 instructions.
Every byte outside relocation fields matches the original, including the branches and the one-byte callback.
All 22 relocation targets match original operands and actual source symbols.
The comparison also checks the original classification pointer and multibyte width.
The local command is `& .local/graphics/CompareOglLocale.ps1`.

Explicit instruction bytes retain the original `CMP`, `XCHG`, `TEST`, and callback `RET` encodings.
MSVC otherwise selects equivalent register encodings or a three-byte `RET 0`.
The locale, exit-list, native memory, and singleton paths remain unrun.
Their original data anchors remain declarations without replacement storage or guessed capacities.

The shared MSVC Win32 Debug build and both focused checks passed with these five graphics methods.
The checks are `pixels_check.exe` and `recovery_check.exe`.
The import check found only Windows and development DLLs. The actual SafeSEH table check also passed.
These graphics checks preceded the next physics profile integration.
No original executable or DLL ran.

The aggregate count also includes the six-byte main renderer surface getter at `0x005d35f0`.
Its source is `main_renderer_surface.cpp`.
It returns the actual surface anchor at `0x00f5e85c` through `MOV EAX,[address]` and `RET`.
It reuses the existing anchor and does not create a replacement surface.
This getter is separate from the five renderer DLL methods in this batch.

## OpenGL locale locks, classification, and exit list

This batch adds six complete callees required by the cache comparison and allocator provider.

| Address | Source method | Bytes | Instructions |
| --- | --- | --- | --- |
| `0x1005b7e6` | `lock_ogl_locale_1005b7e6` | 97 | 37 |
| `0x1005b847` | `unlock_ogl_locale_1005b847` | 21 | 7 |
| `0x1005d34b` | `classify_ogl_character_1005d34b` | 117 | 46 |
| `0x10059555` | `append_ogl_exit_callback_10059555` | 126 | 37 |
| `0x10059a2e` | `lock_ogl_exit_list_10059a2e` | 9 | 4 |
| `0x10059a37` | `unlock_ogl_exit_list_10059a37` | 9 | 4 |

The lock method reads the real pointer table at `0x100728a0`.
If the requested lock pointer is null, the method allocates `0x18` bytes.
It retains the original fatal allocation path with error `0x11`.
It acquires lock `0x11`, checks the pointer again, and either initializes the new lock or frees the unused allocation.
Then it releases lock `0x11` and enters the requested lock.
The later lock-lifecycle batch supplies the original table and its proven storage.

The three native calls retain their original six-byte IAT encodings.
The original entries are `0x100650bc` for `InitializeCriticalSection`, `0x1006510c` for `EnterCriticalSection`, and `0x10065108` for `LeaveCriticalSection`.
The Windows header supplies their real Win32 declarations.
An assertion checks the original 24-byte critical-section size.
No replacement lock, host heap, or extra native bridge is necessary.

The classification method retains the original table path for character values from minus one through 255.
It reads the existing classification pointer at `0x100729a0`.
The other path retains the original lead-byte condition, one-byte or two-byte input, and native text classification call.
The output occupies the original scratch word within the argument slot.
The method returns zero on mapping failure and otherwise applies the original mask.
The native wrapper at `0x100624f9` now has recovered source in the later text-wrapper section.

The exit-list writer uses the actual begin pointer at `0x10195530` and current pointer at `0x1019552c`.
It acquires lock `0x0d` through the recovered nine-byte wrapper.
It compares the native allocation size with the pointer difference and one additional pointer slot.
The original growth path requests the allocation size plus `0x10` bytes.
It retains the pointer adjustment, callback write, current-pointer increment, and allocation-failure return.
The recovered release wrapper leaves lock `0x0d`.

The later allocator batches supply the entry, retry policy, underlying heap method, and free method.
The size and resize methods remain declared dependencies.
The later error batch supplies the actual fatal method and both exit-list pointer owners.
It does not call a host allocator or create an exit-list capacity.
Other locale fields and singleton storage remain unresolved.
The original selected evidence remains in `.local/graphics/selected`.
No original executable or DLL ran.

The complete-span comparison passed for all 379 body bytes and 135 instructions.
Every byte outside relocation fields matches the original, including all internal branches.
All thirty relocation targets match original operands and actual source symbols.
The comparison also checks all three original Windows IAT names directly from the PE file.
The original import metadata places those entries in `KERNEL32.dll`.
The local command is `& .local/graphics/CompareOglLocaleCallees.ps1`.

The no-argument exit-lock wrappers retain explicit one-byte `RET` instructions.
The header and sources contain no replacement allocator, classification table, callback list, or native lock.
These six methods received static checks only. Their native and renderer CRT paths remain unrun.

The shared MSVC Win32 Debug build passed with all three new sources.
Both `pixels_check.exe` and `recovery_check.exe` passed.
The import check found only Windows and development DLLs. The actual SafeSEH table check also passed.
These checks ran no original executable or DLL.

## OpenGL native text wrappers

This batch adds two complete text wrappers and their connected length helper.
The source preserves the native ANSI and Unicode paths, conversion flags, failure returns, and exception paths.

| Address | Source method | Full span | Instructions |
| --- | --- | --- | --- |
| `0x100624f9` | `classify_ogl_text_100624f9` | 329 bytes | 123 |
| `0x10063234` | `map_ogl_characters_10063234` | 545 bytes | 193 |
| `0x10063458` | `ogl_text_length_10063458` | 43 bytes | 20 |

Ghidra reports 318 and 511 bytes for the two wrapper bodies.
Those sets omit 45 bytes of inline exception filters and cleanup entries.
The complete source spans include those bytes at their original offsets.
LLVM disassembly and the original scope records supply the omitted instructions.
The inline entries do not increase the function count.

The classification wrapper retains the original `GetStringTypeW` and `GetStringTypeA` probes and calls.
The conversion path retains `MultiByteToWideChar`, the original code-page fallback, and the original temporary stack buffer.
The mapping wrapper retains both `LCMapString` variants and `WideCharToMultiByte`.
It preserves the sort-key branch, output-size conditions, bounded input length, and conversion failure paths.
The actual mode and code-page fields now have scalar owners in the later native-state section.
The source does not select a substitute mode.

The native IAT entries are `0x10065048`, `0x1006504c`, `0x10065050`, `0x10065038`, `0x100650a4`, and `0x10065090`.
They name `GetStringTypeW`, `GetStringTypeA`, `MultiByteToWideChar`, `LCMapStringA`, `LCMapStringW`, and `WideCharToMultiByte`, respectively.
The source uses their real Windows declarations and preserves the original six-byte calls.
The two probe slots at `0x100679a8` and `0x100679ac` contain their original eight zero bytes.
The source does not create replacement native callbacks or character tables.

The original classification scope table at `0x100679b0` contains one twelve-byte entry.
Its enclosing index is minus one. Its filter and cleanup pointers target `0x100625f2` and `0x100625f6`.

The mapping table at `0x100679f8` contains two twelve-byte entries, each with enclosing index minus one.
Their pointer pairs target `0x10063344`/`0x10063348` and `0x100633f8`/`0x100633fc`.
The source tables retain the six original method-pointer addends. The compiler supplies static relocations, not a dynamic initializer.

Each inline filter retains the original `PUSH 1`, `POP EAX`, and `RET` instructions.
The cleanup entries restore the saved stack pointer and retain the original register and frame updates.
Both wrappers retain their original `FS:[0]` exception-frame operations.
The actual dispatcher at `0x10061aa8` now has recovered source in the later exception-dispatch section.
The stack probe at `0x10059d80` and memory fill at `0x1005ffc0` now have recovered source in the next section.
The source does not replace those routines. This batch did not run the wrappers.

The complete-span comparison passed for all 917 code bytes and 336 instructions.
Every byte outside relocation fields matches the original, including all branches and inline exception entries.
All 37 code relocation targets and six scope-pointer addends match original operands and actual source symbols.
The comparison also checks all six original IAT names, 36 scope bytes, and eight probe bytes.
The local command is `& .local/graphics/CompareOglText.ps1`.

The independent length fixture ran 39 assertions against the actual recovered helper.
It covers empty input, short strings, zero limits, bounded nonterminated input, and an interior null byte.
The original helper reads the byte at every limit, including zero.
The fixture supplies this byte. It does not add a guard or change that unsafe contract.
The native wrappers received no runtime fixture in that batch.

The shared MSVC Win32 Debug build and both focused checks passed.
The optimized Win32 Release library build also passed. The import check found only Windows and development DLLs.
The actual SafeSEH table check passed for the focused executables, which do not link or run these native wrappers.

MSVC reports C4733 for their manual exception frames. This batch does not prove SafeSEH support for a future executable with those wrappers.
No original DLL or executable ran.

## OpenGL stack probe and memory fill

This batch adds two complete dependencies of the native text wrappers.

| Address | Source method | Bytes | Instructions |
| --- | --- | --- | --- |
| `0x10059d80` | `probe_ogl_stack_10059d80` | 47 | 17 |
| `0x1005ffc0` | `zero_ogl_memory_1005ffc0` | 88 | 40 |

The stack probe takes its byte count in `EAX`, not a stack argument.
It reads each `0x1000`-byte page and the final stack address through the original `TEST` instructions.
It restores the caller's `ECX` and moves the return address onto the adjusted stack.
The caller resumes with `ESP` reduced by the requested byte count.
The source retains the original one-byte `RET` encoding.
This custom ABI cannot use an ordinary C++ call with a size argument.

The memory-fill method retains the original zero-count return, leading alignment bytes, repeated dword writes, and final byte writes.
It uses the low eight bits of the integer fill value and returns the original destination pointer.
The zero-count path does not dereference the destination. It permits a null destination with zero count.
The method adds no capacity check or positive-count null guard.
It retains the original assumption that the direction flag is clear.

Neither method uses native imports, global storage, callbacks, or allocation state.
The exception dispatcher now has recovered source in the next section. The source does not replace it.
The later native-state fixture runs the normal text-wrapper paths and their small stack allocations.
It does not test the stack probe's multi-page loop.

The complete-span comparison passed for all 135 bytes and 57 instructions.
Neither method contains a relocation field. Every code byte matches without a masked address or adjusted branch displacement.
The local command is `& .local/graphics/CompareOglStackFill.ps1`.

The actual memory-fill fixture ran 33795 input cases.
It covers four alignments, counts from zero through 32, and all 256 fill bytes.
Each case checks the return pointer, requested bytes, and every byte before and after the destination range.
Additional cases cover null with zero count, a negative fill value, and a fill value with nonzero upper bits.
The fixture runs only the recovered fill routine. It does not call the stack probe or native text wrappers.

The shared MSVC Win32 Debug build and both focused checks passed.
The checks are `pixels_check.exe` and `recovery_check.exe`.
The optimized Win32 Release library build also passed.
The import check found only Windows and development DLLs.
No original executable or DLL ran.

## OpenGL exception dispatch and unwind

This batch adds five complete renderer routines and one uncounted native import bridge.
The source comes from the renderer's own instructions. It does not call the main executable's dispatcher as a replacement.

| Address | Source method | Bytes | Instructions |
| --- | --- | --- | --- |
| `0x10061aa8` | `ogl_exception_handler_10061aa8` | 189 | 73 |
| `0x100619b0` | `global_ogl_unwind_100619b0` | 32 | 18 |
| `0x100619f2` | `local_ogl_unwind_100619f2` | 104 | 33 |
| `0x100619d0` | `guard_ogl_unwind_100619d0` | 34 | 9 |
| `0x10061a86` | `notify_ogl_jump_10061a86` | 24 | 10 |

The dispatcher retains the real four-argument Win32 exception ABI.
It distinguishes dispatch from unwind through exception flag mask six.
The dispatch path stores the actual exception pointers at registration offset minus four and reads the original scope pointer and index.
It retains filter calls, negative-result continuation, parent-scope search, global unwind, local unwind, and the actual handler call.
The filter and handler calls retain their original `EBP` frame convention.
The source adds no scope-index capacity or pointer guards.

The local unwind routine installs the original temporary registration through `FS:[0]`.
It preserves the collided-unwind guard address, current scope index, parent updates, cleanup conditions, and restoration of the exception chain.
The global unwind routine calls the original `RtlUnwind` bridge and resumes at method offset `0x18`.
The actual six-byte bridge at `0x100643d0` jumps through IAT entry `0x1006505c`.
That original entry names `RtlUnwind`. The source uses the real Windows declaration and keeps the original five-byte call.

The jump notification retains incoming `EAX` and `EBP` and removes one four-byte stack argument.
It stores `EAX` at record offset four, the value at `EBP+8` at offset eight, and `EBP` at offset twelve.
The source supplies one real sixteen-byte record at `0x10074f30`.
Its original initial words are `0x19930520`, zero, zero, and zero.
The next word at `0x10074f40` is one and remains outside this owner.
The header contains assertions for the record size, field offsets, and native exception flag offset.

The complete-span comparison passed for 383 counted body bytes and 143 instructions, plus six native bridge bytes.
Every byte outside relocation fields matches the original, including the branches and exception-frame operations.
All ten code relocation targets match original operands and actual source symbols.
The comparison also checks the native IAT name, sixteen record bytes, and the exact native continuation offset.
The local command is `& .local/graphics/CompareOglException.ps1`.

The SafeSEH annotation names only the real dispatcher and collided-unwind guard.
The compiled `.sxdata` contains their two actual symbol indexes.
This link-time metadata adds no recovered body, placeholder handler, or replacement callback.
The native text scope tables still use their original inline filter and cleanup offsets.
The dispatcher, local unwind, global unwind, and jump notification remain unrun.

The pure guard fixture ran 32 flag cases through the actual recovered guard.
It uses the SDK `EXCEPTION_RECORD` and an opaque input pointer, not a synthetic registration frame.
It checks dispositions one and three, the dispatcher output pointer, and unchanged input data.
The fixture also checks the real notification record's initial fields.
It triggers no exception or native unwind.

The shared MSVC Win32 Debug build and both focused checks passed.
The import checks found only Windows and development DLLs.
The actual linked PE SafeSEH tables contain the two core handlers and both genuine renderer handlers.
The gate checks all four handler RVAs in both focused executables.
The optimized Win32 Release library build also passed.

These results do not prove the unrun dispatcher or native unwind paths.
No original executable or DLL ran.

## Native text state and actual API coverage

This batch adds no recovered function bodies. The graphics count remains 276.
It closes four real state fields and runs the existing native text wrappers with valid inputs.

| Original address | Source owner | Proven size | Initial value |
| --- | --- | --- | --- |
| `0x1017ab60` | `ogl_classify_mode_1017ab60` | 4 bytes | Zero |
| `0x1017abb4` | `ogl_mapping_mode_1017abb4` | 4 bytes | Zero |
| `0x1017ab9c` | `ogl_locale_lcid_1017ab9c` | 4 bytes | Zero |
| `0x1017abac` | `ogl_locale_codepage_1017abac` | 4 bytes | Zero |

All four DWORD fields lie wholly in the original writable `.data` virtual zero-fill tail.
The original section starts at RVA `0x6a000`, with virtual size `0x12b534` and raw size `0xc000`.
The Windows loader supplies the zero bytes beyond the raw file data.
The source has four unique `.bss` owners, with exactly sixteen bytes and no dynamic initializer.
It does not create a larger locale object, lookup table, or singleton capacity.
The original comparison anchor at `0x1017ab94` remains unresolved.

The cache fields start at their actual loader-zero values.
The recovered wrappers make the original Windows API probes and produce their own cache selectors.
The fixture does not preset a supported API, assign a ready flag, or reset a cache during its cases.
It supplies the actual thread locale and code page 1252 as ordinary function arguments.
The shared locale fields retain their original initial values. This does not prove recovery of the renderer CRT locale initializer.

The approved fixture makes seven actual calls to the recovered wrappers.
It covers classification twice, lowercase output, lowercase size query, sort-key size query, sort-key output, and undersized sort-key output failure.
The expected results come from real `GetStringTypeA` and `LCMapStringA` calls with the same valid ASCII inputs.
The sort-key buffers use the actual native size query. The fixture checks returned sizes, output bytes, and adjacent bytes.

The native producer chooses the available API path. The fixture does not force the alternative ANSI fallback.

Every wrapper call restores the real `FS:[0]` chain to its saved value.
The fixture supplies no synthetic exception frame and triggers no exception or native unwind.
It saves and restores all four scalar fields, CRT error state, Win32 last-error state, and the SDK's 512-byte x87/SSE state.
The thread locale remains unchanged. Temporary test buffers are released before `FXRSTOR` restores the saved floating-point state.
The cache snapshots are restored only after the actual cases finish.

The state proof checks all four original field widths and zero-fill ranges, and the sixteen-byte COFF ownership layout.
The local command is `& .local/graphics/CompareOglTextState.ps1`.
It also repeats the full text-wrapper byte, scope-table, probe, and IAT proof.
The dispatcher proof, four-handler linked SafeSEH gate, and original-DLL import gates also passed before the approved fixture ran.

Both focused Debug executables passed, including all seven native wrapper calls.
The optimized Win32 Release library build passed. No original executable or DLL ran.
These results cover normal classification, mapping, and sort-key failure paths, not exception handling or native unwind.
The GPU, rendering context, texture-object interfaces, other locale fields, and native cache storage still need recovery.

## Native lock storage and allocator retry

This batch adds five complete renderer methods. The graphics count is 281.
It also supplies their original state.
It does not replace the native heap allocator or new-handler callback.

| Original address | Source method | Full size | Instructions |
| --- | --- | --- | --- |
| `0x1005b751` | `initialize_ogl_locks_1005b751` | 41 bytes | 12 |
| `0x1005b77a` | `destroy_ogl_locks_1005b77a` | 108 bytes | 34 |
| `0x1005aea9` | `allocate_ogl_crt_heap_1005aea9` | 18 bytes | 6 |
| `0x1005aebb` | `allocate_ogl_with_retry_1005aebb` | 44 bytes | 16 |
| `0x10061572` | `call_ogl_new_handler_10061572` | 27 bytes | 13 |

The original teardown walks pointer slots from `0x100728a0` to `0x10072960`, with the final address excluded.
This loop proves exactly 48 slots and 192 bytes.
The raw PE table contains four nonzero pointers. All other 44 entries are zero.
The source supplies one owner for this exact table, without an inferred capacity.

| Pointer slot | Original table address | Original target | Native storage size |
| --- | --- | --- | --- |
| 1 | `0x100728a4` | `0x1017a9e0` | 24 bytes |
| 9 | `0x100728c4` | `0x1017aa10` | 24 bytes |
| 13 | `0x100728d4` | `0x1017aa28` | 24 bytes |
| 17 | `0x100728e4` | `0x1017a9f8` | 24 bytes |

Each target supplies one actual Win32 `CRITICAL_SECTION`, whose x86 SDK size is 24 bytes.
All four spans lie wholly in the original writable loader-zero tail.
The initializer calls the real `InitializeCriticalSection` on slots 17, 13, 9, and 1, in that order.
The teardown excludes those four slots from heap release, then deletes their critical sections.
The existing lock methods still use unchecked indexes. The teardown does not clear deleted pointers.

The original allocator entry reads its four-byte retry flag at `0x1017ab5c`.
The retry policy rejects unsigned sizes greater than `0xffffffe0`.
Otherwise, it calls the actual heap method at `0x1005aee7`.
After allocation failure, a nonzero retry flag permits the original new-handler call.
The dispatcher reads the four-byte callback pointer at `0x1017ab58` and returns zero if that pointer is null.
It normalizes a nonzero callback result to one without a replacement callback.

Both allocator fields have separate loader-zero owners.
The four native locks and two fields occupy exactly 104 nonoverlapping source bytes.
This batch supplies no larger locale block, heap state, or singleton storage.
The later heap batch supplies the underlying heap method and heap release.
The later error batch supplies the fatal error entry and its reporter.
The remaining termination methods stay explicit dependencies.

The fixture calls only the genuine null-handler path with eight sizes.
It checks the exact initial table, four native zero-storage spans, and both scalar fields.
It does not change the cache, initialize a lock, call the allocator, or install a handler.
The dispatcher has a separate source file, so this fixture does not pull the unresolved allocation body.

The selected instructions and decompiler output remain in `.local/graphics/selected`.
The startup calls at `0x1005eceb` and `0x1005ed3e` identify the real lock initializer and teardown callers.
The repeatable proof command is `& .local/graphics/CompareOglLockHeap.ps1`.
It checks full code spans, every target and table addend, the original table entries, native storage, and IAT names.
The comparison passed for all 238 body bytes, 81 instructions, and 22 code relocation targets.
The data proof passed for 192 table bytes, four pointer targets, and all 104 zero-storage bytes.

The shared MSVC Win32 Debug build and both focused executables passed.
The actual linked PE SafeSEH and original-DLL import gates also passed.
The new fixture passed all eight null-handler cases and initial-state checks.
The allocator, callback, lock initialization, and teardown paths remain unrun.
No original executable or DLL ran.

## Native heap allocation, free, and initialization

This batch adds three complete renderer methods. The graphics count is 284.
It preserves both small-heap paths and the native Win32 heap path.
No host allocator, preset heap mode, or replacement callback is necessary.

| Original address | Source method | Full span | Instructions |
| --- | --- | --- | --- |
| `0x1005aee7` | `allocate_ogl_heap_block_1005aee7` | 252 bytes | 89 |
| `0x100618c5` | `free_ogl_crt_heap_100618c5` | 233 bytes | 83 |
| `0x1005f423` | `initialize_ogl_heap_1005f423` | 93 bytes | 30 |

The allocation span includes 21 bytes of inline finally code that the main decompiler body excludes.
The free span includes another 18 bytes of inline finally code.
These fragments retain their actual byte positions inside the complete methods.
They are not separate recovered-body counts.

Each memory method installs its actual frame in `FS:[0]` and restores the saved chain before return.
Both retain the canonical renderer exception dispatcher at `0x10061aa8`.
The source reuses its existing genuine SafeSEH annotation, without another handler or replacement dispatcher.
No exception or native unwind ran in this batch.

| Original scope table | Enclosing index | Filter | Finally entry | Source offset |
| --- | --- | --- | --- | --- |
| `0x10067480`, entry 0 | -1 | Null | `0x1005af4e` | Allocation + `0x67` |
| `0x10067480`, entry 1 | -1 | Null | `0x1005afaa` | Allocation + `0xc3` |
| `0x10067990`, entry 0 | -1 | Null | `0x1006192f` | Free + `0x6a` |
| `0x10067990`, entry 1 | -1 | Null | `0x10061987` | Free + `0xc2` |

The allocation's second finally entry starts with the original `MOV ESI,[EBP+8]`.
Its normal cleanup call starts three bytes later, at `0x1005afad`.
The actual scope table points to the earlier entry, not the normal call target.
All four entries release original lock nine through the recovered unlock method.

| Original address | Scalar owner | Proven size | Initial value |
| --- | --- | --- | --- |
| `0x101943e0` | `ogl_small_heap_limit_101943e0` | 4 bytes | Loader zero |
| `0x101943e4` | `ogl_heap_handle_101943e4` | 4 bytes | Loader zero |
| `0x101943e8` | `ogl_heap_mode_101943e8` | 4 bytes | Loader zero |
| `0x10074f24` | `ogl_legacy_small_limit_10074f24` | 4 bytes | `0x1e0` |

The three zero fields lie wholly in the original writable virtual zero-fill tail.
The legacy limit retains its original four raw bytes in writable storage.
The source supplies exactly sixteen state bytes through these four owners.
It does not define a larger heap object, descriptor array, or inferred capacity.

The initializer calls the actual `HeapCreate` with initial size `0x1000` and maximum size zero.
It retains the original option derived from its input argument.
It stores the native handle, calls the real mode selector, then initializes the selected small heap if required.
After small-heap initialization failure, it destroys the native heap and returns zero.
It retains the original handle value after that failure.

The allocator retains mode-three size comparison and mode-two size conversion into sixteen-byte units.
It preserves the small-heap attempts under lock nine and the actual finally releases.
The native path rounds the size to sixteen bytes and retains its original zero-size behavior.
The free method accepts null without a heap call and otherwise tries the selected small heap before native release.
These are original paths, not a substitute allocation algorithm.

The later selector batch supplies the method at `0x1005f2db`.
The later integer batch supplies the numeric parser.
Its TLS producer and mode-two and mode-three heap internals remain unresolved source dependencies.
This batch does not preset the mode or supply substitute small-heap data.
The three methods remain unrun. There is no native heap fixture in this batch.

The private proof command is `& .local/graphics/CompareOglHeapCore.ps1`.
It passed for 578 complete code bytes, 202 instructions, and 34 code relocation targets.
It also checks 48 scope-table bytes, all four finally addends, and all sixteen state bytes.
The four native IAT names are `HeapAlloc`, `HeapFree`, `HeapCreate`, and `HeapDestroy`.
The proof also repeats the existing renderer dispatcher, native unwind bridge, notification record, and genuine SafeSEH metadata checks.
The selected instruction evidence remains in `.local/graphics/selected`.

The shared MSVC Win32 Debug build and both focused executables passed.
The original-DLL import gates and actual linked PE SafeSEH gates also passed.
The optimized Win32 Release library build passed.
These results do not cover native allocation, heap initialization, free, finally execution, or exception unwind in the three new methods.
No original executable or DLL ran.

## Heap selection and original string helpers

This batch adds six complete renderer methods. The graphics count is 290.
It supplies the real heap selector and its immediate helpers, without a host selector or numeric-parser replacement.

| Original address | Source method | Main code bytes | Instructions |
| --- | --- | --- | --- |
| `0x1005f2db` | `select_ogl_heap_mode_1005f2db` | 328 | 115 |
| `0x1005f2ae` | `read_ogl_linker_version_1005f2ae` | 45 | 17 |
| `0x10059db0` | `compare_ogl_selector_prefix_10059db0` | 56 | 31 |
| `0x10059d00` | `find_ogl_substring_10059d00` | 128 | 66 |
| `0x1005c640` | `find_ogl_character_1005c640` | 188 | 86 |
| `0x10062f8f` | `parse_ogl_heap_integer_10062f8f` | 23 | 7 |

The character search also uses the genuine five-byte return fragment at `0x1005c630`.
This fragment contributes three instructions, not another recovered method.
The original layout places eleven padding bytes between that fragment and the public character-search entry.
Those bytes encode seven-byte and four-byte `LEA ESP,[ESP+0]` instructions, not `CC` padding.
One MASM section preserves the fragment, exact padding, public entry, and short backward branch.

The substring helper's one-byte case restores its saved registers and jumps to `0x1005c646`.
That target is the actual character method plus six bytes.
The private entry uses the already prepared character in `EAX`, instead of the normal stack argument.
The relocation proof checks this exact addend.
It also checks the real shared-fragment symbol and the public entry sixteen bytes later.

The Ghidra substring export includes the outlying five-byte return fragment in its 133-byte body.
The source and proof account for 128 main bytes and count the shared five bytes only once.
The six methods therefore contain 773 genuine code bytes and 325 instructions.
The eleven original padding bytes remain separate from those body totals.

| Original address | Data owner | Complete size | Original text |
| --- | --- | --- | --- |
| `0x10067670` | `ogl_global_heap_prefix_10067670` | 23 bytes | `__GLOBAL_HEAP_SELECTED` |
| `0x10067688` | `ogl_heap_environment_10067688` | 21 bytes | `__MSVCRT_HEAP_SELECT` |

Both owners retain their original NUL bytes. No other selector storage or capacity is necessary.
The selector reserves its original `0x122c` stack bytes through the recovered EAX-sized probe.
It retains the `OSVERSIONINFOA` size `0x94`, environment-buffer size `0x1090`, and module-name buffer size `0x104`.
These are actual stack-frame sizes, not substitute global buffers.

If the native version query reports NT platform two and major version five or later, the selector returns heap mode one.
The other path reads the actual environment value and converts only ASCII lowercase letters to uppercase.
It retains the global-prefix comparison, module-name substring search, comma search, and first-semicolon truncation.
The real numeric entry supplies three stack arguments and a fourth zero flag to parser `0x10062fa6`.
The later integer batch supplies that parser, without a host `strtol` call.
The original accepted environment modes are one, two, and three.

The fallback reads the main module's actual linker-version bytes through `GetModuleHandleA`.
The major linker version selects mode two for values less than six, and mode three otherwise.
The source preserves the original unchecked query lengths and PE-header accesses.
The selector, version helper, numeric entry, and native heap paths remain unrun.

The approved helper fixture makes 65547 direct prefix comparisons and 2080 direct character searches.
It also makes 68 substring searches with literal expected offsets.
The cases cover all unsigned-byte pairs, zero count, four input alignments, high bytes, NUL searches, and masked character arguments.
They cover the genuine unaligned return and one-byte substring tail entry.
The buffers include valid padding for the original DWORD reads.
The fixture checks unchanged inputs and calls no selector, parser, native heap, or replacement callback.

Only the fixture uses host CRT results for prefix and character comparisons.

The private proof command is `& .local/graphics/CompareOglHeapSelector.ps1`.
It rejects primary Debug objects older than the current source.
It passed for all six main spans, fourteen code targets, the shared fragment, and all eleven original padding bytes.
It also passed for 44 actual string bytes and the exact character-entry addend and source layout.
The four original native IAT names are `GetVersionExA`, `GetEnvironmentVariableA`, `GetModuleFileNameA`, and `GetModuleHandleA`.
The selected local instruction evidence remains in `.local/graphics/selected`.

Both shared MSVC Win32 Debug executables passed, including the actual helper fixture.
The original-DLL import gates and actual linked PE SafeSEH gates passed before the fixture ran.
The optimized Win32 Release library build also passed.
No original executable or DLL ran. These checks do not prove native heap selection or allocation.

## Integer parser and original character state

This batch adds four complete renderer methods. The graphics count is 294.
It closes the selector's actual numeric parser and its uppercase and error-pointer dependencies.
The real TLS producer still needs recovery before this parser can run.

| Original address | Source method | Full bytes | Instructions |
| --- | --- | --- | --- |
| `0x10062fa6` | `parse_ogl_integer_core_10062fa6` | 517 | 195 |
| `0x10063fde` | `upper_ogl_character_10063fde` | 111 | 44 |
| `0x1006404d` | `upper_ogl_character_private_1006404d` | 204 | 71 |
| `0x100626b5` | `ogl_error_pointer_100626b5` | 9 | 3 |

The parser uses the original four-argument cdecl stack layout, not the decompiler's inferred `thiscall` label.
It retains whitespace classification, sign handling, base selection, hexadecimal prefixes, and digit conversion.
The original bases are zero or two through 36.
The source retains the unsigned division cutoff, overflow flag, signed range checks, end-pointer write, and final sign operation.
It does not call host `strtol`, `isalpha`, `isdigit`, or `toupper` implementations.

Flag mask `0x01` selects unsigned conversion. Mask `0x02` records a negative sign.
Mask `0x04` records overflow. Mask `0x08` records a converted digit.
The overflow path writes error `0x22` through the actual error-pointer method and retains the original saturation behavior.
These are original instruction paths, not a replacement parsing algorithm.

| Original address | Source owner | Proven size | Initial state |
| --- | --- | --- | --- |
| `0x100729a8` | `ogl_character_table_100729a8` | 514 bytes | 257 original WORDs |
| `0x100729a0` | `ogl_character_types_100729a0` | 4 bytes | Table + 2 bytes |
| `0x10072bac` | `ogl_multibyte_width_10072bac` | 4 bytes | One |
| `0x10194198` | `ogl_locale_writers_10194198` | 4 bytes | Loader zero |
| `0x1019419c` | `ogl_locale_readers_1019419c` | 4 bytes | Loader zero |

The existing character method's direct table range covers minus one through 255.
The 257 words therefore include the EOF entry and all 256 byte-code entries.
The canonical pointer addresses byte code zero, so EOF uses the preceding word.
All 514 source table bytes match the original raw PE data.
The table and pointer retain writable ownership, without a computed host classification table.

The source supplies single owners for the existing pointer, width, reader count, and writer count declarations.
The width retains its original four-byte value one.
Both counter fields lie wholly in the original writable virtual zero-fill tail.
The five owners cover exactly 530 data bytes, without a larger locale object or inferred capacity.

If the LCID field is zero, both uppercase methods use their original ASCII path.
The other path retains reader tracking, writer detection, and original lock nineteen.
The private method retains one-byte and two-byte input packing and native uppercase mapping flag `0x200`.
It retains its original signed range checks and unchecked table reads.
Mapping failure returns the original character.

The error-pointer method calls the real TLS producer at `0x1005ed6f` and adds the original eight-byte field offset.
That producer remains a genuine unresolved dependency.
The source supplies no host error pointer, static thread block, or replacement callback.
No parser, uppercase, TLS, or native allocation fixture runs in this batch.

The private proof command is `& .local/graphics/CompareOglInteger.ps1`.
It rejects primary Debug objects older than their source.
The proof passed for all 841 body bytes, 313 instructions, and 27 code relocation targets.
It also passed for the complete table, canonical pointer addend, width, and both counter fields.
It checks the actual `InterlockedIncrement` and `InterlockedDecrement` IAT names and their original direct-import targets.
The existing 379-byte locale and classifier comparison also passed.

The instruction and decompiler evidence remains in `.local/graphics/selected`.
The original game files remain unchanged. No original executable or DLL ran.

The shared MSVC Win32 Debug build and both focused executables passed.
The original-DLL import gates and actual six-handler SafeSEH gate also passed.
The optimized Win32 Release library build passed.
These checks do not run the new parser, uppercase, or TLS paths.

## Startup DIB surface

Three complete methods close the native surface chain called by `beginWindow` at `0x004e8450`.
A DIB is a Windows device-independent bitmap.
The source retains the original register ABI, stack probe, native calls, and failure paths.

| Source method | Binary address | Size | Evidence |
| --- | --- | --- | --- |
| `present_startup_dib_005d7750` | `0x005d7750` | 137 bytes | The method selects `BitBlt` or `StretchBlt`, then releases the window DC. |
| `create_startup_dib_005d77e0` | `0x005d77e0` | 368 bytes | The method creates a top-down DIB, a memory DC, and the original stride fields. |
| `clear_startup_dib_005d7950` | `0x005d7950` | 68 bytes | The method restores the previous bitmap, deletes the memory DC, and deletes the DIB. |

The object has eleven four-byte fields and occupies exactly 44 bytes.
The startup caller initializes its table pointer and ten fields at `0x004e845a` through `0x004e8494`.
The methods use pixels at offset `0x10` and stride at offset `0x28`.
The next section records the actual one-entry table at `0x006f3810`.
It adds no global surface owner or inferred capacity.

The create method retains its 4096-byte stack allocation and canonical stack probe at `0x006c5af0`.
It writes the original 40-byte bitmap header and clears all 256 palette entries.
Its stride calculation uses depth times width, shifted right three bits, without row alignment.
Its byte count uses depth times width times height, shifted right three bits.
The failure paths retain the original missing `ReleaseDC` call.
The clear method leaves the previous bitmap field unchanged.

The local proof command is `& .local/graphics/CompareStartupDib.ps1`.
It requires current primary MSVC Debug objects and compares all 573 original body bytes.
It checks 16 relocation targets, including the canonical stack probe and ten genuine Windows imports.
It also scans all 15 original absolute address operands and checks their source relocations.
The original executable has no base relocation table and sets `IMAGE_FILE_RELOCS_STRIPPED`.
The selected instructions and decompiler output remain in `.local/graphics/startup-dib`.

All three sources compiled in the shared MSVC Win32 Debug build.
The complete body, target, import, address-operand, and layout proof passed on those current objects.

This batch does not run a native window, bitmap, video, or renderer fixture.
The next batch recovers the complete `beginWindow` caller and its original interface table.
No original executable or DLL runs.

## Startup window and DIB interface

Four complete methods recover the startup window caller and its connected color and lifetime methods.
The canonical `nr2003::core::begin_window_004e8450` definition now matches the `GameMain` declaration.
It calls the actual DIB methods from the previous batch.

| Source method | Binary address | Size | Evidence |
| --- | --- | --- | --- |
| `begin_window_004e8450` | `0x004e8450` | 2293 bytes | The caller prepares the window, loads the copyright image, converts pixels, draws text, and clears the DIB. |
| `read_startup_argb4444_004e8d70` | `0x004e8d70` | 105 bytes | The reader expands four nibbles through the original register and stack operations. |
| `construct_startup_color_00465b80` | `0x00465b80` | 32 bytes | The constructor writes the four-byte color in blue, green, red, alpha order. |
| `destroy_startup_dib_004e8e10` | `0x004e8e10` | 36 bytes | The deleting destructor restores its actual table, clears the DIB, and optionally frees the object. |

The original DIB table at `0x006f3810` has one four-byte destructor pointer to `0x004e8e10`.
The next four bytes contain the float value 256, not another method pointer.
The source exposes the existing image table at `0x006f380c` without another owner or another counted body.
The original image destructor remains the sole entry in that table.

The caller subtracts three from the pixel format and compares the result with eight at `0x004e88e6`.
Its nine-entry table occupies 36 bytes at `0x004e8d48`.
The table retains all nine original private offsets into the complete caller.
The final two entries select the original default case.
The copyright string occupies exactly 14 bytes at `0x00748414`, including its terminator.
The window handle at `0x00986ce4` has one four-byte owner in the original writable, loader-zero region.

Eight uncounted native bridges retain the original six-byte indirect jump encoding.
Each bridge uses the actual original RTS import address, decorated name, module, and calling convention.
The handle bridge at `0x005cfe9a` targets `0x006e9544` and `rts.dll` export `?rtsGetHandle@@YAPAXXZ`.
That export returns `void*` through its original C calling convention.
The other bridges retain allocation, free, home directory, directory change, file open, file name, and file close imports.
No bridge replaces a native allocator or file provider.

The caller retains its native window styles, fullscreen fallback, message dispatch, reference count, and failure paths.
The pixel conversion retains its original format cases and row bounds.
The source does not replace that conversion with a host image algorithm.
The next section recovers the intro-video caller at `0x004e7e90`.
The native Bink backend remains an external dependency.
No preset callback, replacement interface, or native window fixture closes that dependency.

The local proof command is `& .local/graphics/CompareStartupWindow.ps1`.
It passed on current primary MSVC Win32 Debug objects.
The four bodies contain 2466 exact bytes, 754 instructions, and 89 checked code relocation targets.
The eight native bridges add 48 exact bytes and eight checked import targets, without additional body counts.
The proof checks all 78 original absolute address operands and 41 actual import names and providers.
It repeats the 573-byte DIB method proof and the original eleven-word local layout proof.

The table and data proof passed for both actual tables, all nine private offsets, the string, and the window handle.
The selected instructions and decompiler output remain in `.local/graphics/startup-window`.
The source requires no dynamic initializer for the original table offsets or data owners.
No new startup window, bitmap, video, or renderer path runs in this batch.
No original executable or DLL runs.

The shared MSVC Win32 Debug archive and both focused executables passed.
The original-DLL import gates and actual SafeSEH gate also passed.
The optimized Win32 Release library build passed.
These checks do not run the new native window or intro-video paths.

## Startup intro video

This section records the original assembly recovery and its earlier byte comparison.
The next section describes the current readable C++ implementation.

Five complete methods close the original intro-video caller chain.
The canonical `nr2003::core::startup_intro_004e7e90` definition now resolves the startup window call.
The source retains the original Bink imports instead of a substitute video backend.
Bink is the native video library that the original game imports from `binkw32.dll`.
The recovered source does not load or run that DLL during these checks.

| Source method | Binary address | Size | Evidence |
| --- | --- | --- | --- |
| `startup_intro_004e7e90` | `0x004e7e90` | 647 bytes | The caller opens the movie and buffer, dispatches messages, advances playback, and restores the window procedure. |
| `draw_startup_video_frame_004e8120` | `0x004e8120` | 112 bytes | The method decodes a frame, copies pixels, blits the native rectangles, and advances the frame. |
| `pace_startup_video_004e8190` | `0x004e8190` | 217 bytes | The method retains the native performance counter, sleep, compensation, multiplication, and division operations. |
| `startup_video_window_proc_004e8270` | `0x004e8270` | 317 bytes | The actual window procedure retains pause, position, paint, and stop-message paths. |
| `paint_startup_video_004e8410` | `0x004e8410` | 60 bytes | The method begins painting, clears the original 4096-by-4096 rectangle, and ends painting. |

The source reuses the existing four-byte window handle owner at `0x00986ce4`.
Nine other scalar owners occupy exactly 36 original loader-zero bytes.
They retain both offsets, the movie, buffer, previous procedure, stop flag, pending time, compensation, and frequency flag.
The frequency owner at `0x00748408` occupies eight mutable bytes with the original initial value 1000.
Both original path separators at `0x00748410` and `0x00748412` occupy two mutable bytes with value `0x005c`.
The source supplies no larger state block or assumed native handle capacity.

The window procedure subtracts seven from the message and compares the result with 63 at `0x004e828c`.
Its byte map occupies exactly 64 bytes at `0x004e83c8`.
Each map entry selects one of six actual method offsets in the 24-byte table at `0x004e83b0`.
The earlier assembly source retained every original map byte and private offset into the complete window procedure.
These original tables occupy 88 bytes.

Seventeen native Bink imports retain their actual IAT addresses and decorated `STDCALL` export names.
The export suffix records the number of stack argument bytes.
The source uses opaque movie and buffer handles, without an invented complete object layout.
The sound setup retains the actual `BinkOpenDirectSound` provider address from the original import slot.
It supplies no replacement callback or fake rectangle array.

Two uncounted RTS bridges retain their original six-byte indirect jumps.
The bridge at `0x005cfe94` targets `0x006e9548` and `?fileCdromPresent@@YA_NXZ` in `rts.dll`.
The bridge at `0x005cfe8e` targets `0x006e954c` and `?fileGetCdromHomeDir@@YAPBDXZ` in `rts.dll`.
The existing native handle and home-directory bridges remain canonical.
The pacing method reuses the actual multiply and unsigned divide bodies at `0x006c69f0` and `0x006c6980`.
It supplies no host timing or arithmetic substitute.

The caller retains its unchecked path copies into the original 260-byte local buffer.
The buffer-open failure closes the movie but leaves its global pointer unchanged.
The stop flag retains its original lifetime and has no added reset.
The frequency flag retains its original write before the native frequency query.
The source does not add error recovery or normalize the original timing behavior.

The local proof command is `& .local/graphics/CompareStartupVideo.ps1`.
It passed on the earlier assembly objects, not the current C++ bodies.

The earlier assembly bodies matched 1353 original bytes, 434 instructions, and 97 code relocation targets.
The two native bridges add 12 exact bytes and two checked targets, without additional body counts.
The proof checks all 90 original absolute address operands and 32 actual import names and providers.
It also checks all 17 actual Bink exports through static inspection of the original DLL.
The window and DIB proofs from both previous batches also passed.

The earlier data proof checked all 136 original bytes, including both message tables and all scalar owners.
The source preserves the frequency owner's original four-byte field offset.
The selected instructions and decompiler output remain in `.local/graphics/startup-video`.
No new native UI, movie, audio, paint, sleep, or GPU fixture runs.
No original executable or DLL runs.

The final shared MSVC Win32 Debug archive and both focused executables passed.
The current-primary static proofs, expanded original-DLL import gate, and actual six-handler SafeSEH gate passed.
The import gate includes `BINKW32.dll`.
The optimized Win32 Release library build passed.
These checks do not run the new native video or UI paths.

## Readable startup video

On October 14, 2026, readable C++ replaced the five assembly bodies in the previous section.
The function names, original addresses, actual Bink imports, and original scalar owners remain unchanged.
This translation adds no recovered bodies.

The caller keeps the unchecked 260-byte path buffer, home-directory lookup, CD fallback, message loop, and cleanup order.
If buffer creation fails, it closes the movie without clearing the movie pointer.
The caller does not reset the stop flag or timing state.
It reads the canonical window owner at each original window operation.

The frame method reads only the fields that the original instructions prove.
The native movie and buffer types remain opaque.
The field reader copies one four-byte value without an assumed complete object layout.
This source helper does not count as a recovered function.

The window procedure uses the actual Windows message names and the Windows `WINDOWPOS` type.
Compile-time assertions retain the original position and flag offsets.
The C++ switch preserves all original map cases, offset changes, stop messages, and default forwarding.
The original 88-byte selector tables remain in private evidence, not the compiled source.
Their old instruction offsets do not apply to C++ output.

The pacing method keeps wrapping 32-bit arithmetic, the strict 1000-microsecond threshold, signed division, and remainder.
It calls the existing recovered 64-bit multiply and unsigned divide helpers.
The small source check covers the threshold, compensation, retained pending time, and signed wraparound.
This check does not call a native clock, sleep, window, or video function.

The branch and field mapping remains in `.local/graphics/startup-video/readable-branches.md`.
The current data and message mapping command is `& .local/graphics/CheckStartupVideoReadable.ps1`.
It checks original selector targets, message values, native import identities, and the 48 bytes of current scalar storage.
The MSVC Win32 Debug library build passed.
These C++ bodies do not claim compiled byte equivalence.
Native playback and UI behavior remain unchecked.

## Renderer filename and startup options

This batch adds 26 complete `NR2003.exe` bodies in readable C++.
The graphics source now contains 332 recovered functions.
The original functions occupy 750 instruction bytes, without alignment padding.
The source does not claim compiled byte equivalence.

| Source group | Original addresses | Bodies | Original bytes |
| --- | --- | --- | --- |
| Renderer filename | `0x004415E0` | 1 | 54 |
| Startup option getters and setters | `0x00443070`, `0x00443080`, `0x00443090`, `0x004430A0` | 4 | 42 |
| Renderer profile lifetime | `0x0043FA90`, `0x0043FAA0`, `0x0043FB00`, `0x0043FB10` | 4 | 127 |
| Intro profile lifetime | `0x00442D30`, `0x00442D40`, `0x00442D90`, `0x00442DA0` | 4 | 99 |
| Menu animation profile lifetime | `0x00442DB0`, `0x00442DC0`, `0x00442E10`, `0x00442E20` | 4 | 99 |
| Boolean profile methods | `0x00401250`, `0x00401FF0`, `0x00402030`, `0x00402040`, `0x00402050`, `0x00402070`, `0x004020A0`, `0x004020D0`, `0x00422FC0` | 9 | 329 |

The binary exports the Boolean methods as `ProfileSingleValue<bool, ProfileValue::BOOL_FORMAT>` methods.
The source retains their method names and original addresses.
The packed record occupies 40 bytes, with the destination pointer at `0x22` and value bytes at `0x26` and `0x27`.
Byte fields retain the original raw values instead of C++ Boolean normalization.

The filename method retains the original unsigned capacity comparison.
If the output pointer is null, it returns without a write.
If capacity is less than 256, it writes an empty string, including the original zero-capacity case.
Larger capacities use the recovered bounded-copy body and an explicit final zero byte.
The menu animation setter also writes the canonical task flag at `0x00F728FC`.
It does not supply a separate copy of that flag.

Three profile initializers retain the actual native `ProfileValue` constructor, file identifier 10, and both save-option values 2.
The renderer profile uses `Graphics` and `lastRendererDLL`.
The other profiles use `Gameplay Options` with `sequences` and `menuBackgroundAnimations`.
They retain the original post-constructor field order and default snapshots.
Each startup wrapper calls its initializer before the actual recovered exit registration.
Each cleanup callback calls the canonical native base destructor.

The constructor boundary is the original six-byte jump at `0x005CFD02` through IAT slot `0x006E96D0`.
The actual import is `??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z` in `rts.dll`.
A verified import alias preserves ECX and six stack arguments without a replacement constructor.
This alias adds no recovered body.
The native constructor remains a real dependency, not a host initializer or `Initialize` substitute.

The 13-entry Boolean table at `0x006ED680` occupies 52 original read-only bytes.
It reuses the four canonical base methods and supplies all nine actual Boolean methods.
The renderer profile reuses the existing table at `0x006EC8A4` and the existing 550-byte string-profile layout.
Three original initializer entries occupy 12 writable bytes at `0x0071B950`, `0x0071BA74`, and `0x0071BA78`.
The source does not register these entries through the host CRT.

The data source retains 449 original writable bytes and 630 original loader-zero bytes.
These owners include the 256-byte renderer filename, both option bytes, nine metadata strings, the format string, and three profile records.
No larger profile block or speculative adjacent data owner closes a dependency.
The private data command is `& .local/graphics/CheckStartupOptionsData.ps1`.
It passed on the current primary MSVC Win32 Debug objects.
The shared Debug library build also passed without new warnings.

The small source check covers raw option bytes, the task flag, null output, filename capacity boundaries, and Boolean value methods.
It uses the actual recovered bounded-copy and formatted-output bodies.
The constructor, profile registration, destructor, and Boolean input parser do not run in this check.
Their native and unresolved dependencies remain explicit.
The original exports and branch mapping remain in `.local/graphics/startup-options`.
No original executable, DLL, renderer, or asset runs during this work.

## OpenGL module binding and lifetime

This batch adds 15 complete `rend_ogl.dll` bodies in readable C++.
The graphics source now contains 347 recovered functions.
These original bodies occupy 1741 instruction bytes, without alignment padding.
The source does not claim compiled byte equivalence.

| Source method | Original address | Original bytes |
| --- | --- | --- |
| `rendererBind` | `0x100146D8` | 208 |
| `rendererUnbind` | `0x100147A8` | 76 |
| `construct_ogl_renderer_100126e0` | `0x100126E0` | 494 |
| `ready_ogl_renderer_10015b20` | `0x10015B20` | 23 |
| `delete_ogl_renderer_10015b40` | `0x10015B40` | 34 |
| `destroy_ogl_renderer_100128d0` | `0x100128D0` | 113 |
| `begin_ogl_pools_10021c60` | `0x10021C60` | 405 |
| `end_ogl_pools_10021e00` | `0x10021E00` | 56 |
| `initialize_ogl_pool_state_10015920` | `0x10015920` | 25 |
| `set_ogl_pool_parameter_10021e40` | `0x10021E40` | 73 |
| `allocate_ogl_renderer_10001000` | `0x10001000` | 29 |
| `release_ogl_object_100060a0` | `0x100060A0` | 37 |
| `release_ogl_renderer_child_10014cab` | `0x10014CAB` | 131 |
| `end_ogl_renderer_10014874` | `0x10014874` | 5 |
| `rndSeed` | `0x100593E0` | 32 |

The binding exports retain their actual names and calling conventions.
The allocator call retains all five original argument words, although its body consumes only the size.
The original allocation proves the renderer storage extent of `0x6F7` bytes.
The constructor retains all 71 original field writes and leaves other bytes unchanged.
It keeps the native allocation, critical section, random seeds, and both Windows module loads.
The source does not infer a larger class hierarchy or replace the native modules.

The bind function retains partial pool allocation on failure.
The pool startup function attempts all three 64-byte allocations before it reports failure.
Each pool retains its actual table anchors, reference fields, and 25-byte initial state.
The repeated source helper adds no recovered body.
The parameter setter scales the first two values separately and forwards the third value without scaling.
The original instructions correct the decompiler's third-value expression and stack interpretation.

The renderer destructor releases its child, deletes the critical section, unloads both modules, and releases its owned allocation.
The unbind export releases the three pools before it deletes the renderer.
Reference counts retain wrapping 32-bit arithmetic and the original virtual delete slots.
The shutdown function at `0x10014874` is genuinely empty in the original binary.
It is not a substitute shutdown implementation.

The module's `rndSeed` is a real exported body, not a six-byte RTS import jump.
It writes either of two original seed words and maps every unsigned index of two or more to the first word.
The source supplies the actual four-byte renderer interface owner at `0x10079E64`.
It retains 62 loader-zero bytes, 105 writable string bytes, and eight read-only scale bytes.
The native Windows and RTS imports retain all six actual identities and providers.

This first binding batch left ten original table anchors and three code labels as unresolved declarations.
The source supplies no guessed table length, replacement callback, or filler target.
The private evidence records the concrete first targets, including the pool parameter target at `0x10022FD0`.
These missing interface methods still prevent a complete native renderer.

The original instruction exports and constructor write mapping remain in `.local/graphics/renderer-module`.
The data command is `& .local/graphics/CheckOglRendererModuleData.ps1`.
It checks original function spans, field bounds, native data, table targets, and import providers.
The source check covers only seed indices, 25-byte initialization canaries, null release, and non-destructive reference-count branches.
It does not call a loader, native allocator, critical section, or virtual delete callback.
Native OpenGL binding and renderer execution remain unchecked.

## Compiled state tables and constructor callbacks

This batch adds 19 unique OpenGL bodies in readable C++ after the canonical-owner correction below.
The original bodies contain 455 instruction bytes, without alignment padding.
The corrected graphics total at this checkpoint is 366 recovered functions.
The source does not claim compiled byte equivalence.

| Source group | Original addresses | Bodies | Original bytes |
| --- | --- | --- | --- |
| Renderer default callbacks | `0x10011EF0`, `0x10011F10`, `0x10011F90` | 3 | 277 |
| Parameter and identity methods | `0x10022FD0`, `0x10022FE0`, `0x10022FF0`, `0x10016C40` | 4 | 29 |
| Reference methods | `0x100060D0`, `0x10023040`, `0x10023050` | 3 | 25 |
| Deleting destructors and adjustment | `0x10023000`, `0x10023520`, `0x10015900` | 3 | 100 |
| Actual default and empty methods | `0x10005B00`, `0x10005A30`, `0x10005BF0`, `0x10005BD0`, `0x10005C80` | 5 | 15 |
| Pure virtual error boundary | `0x1005954C` | 1 | 9 |

The actual class-name getter returns `CompiledStateVariable` from 22 original writable bytes at `0x1007196C`.
The parameter methods copy raw stack words into fields four and eight of their subobject.
The source does not infer a larger logical class hierarchy.
The reference methods retain wrapping arithmetic and the actual eight-byte archive adjustment.
The deleting adjustment subtracts `0x2C` before it calls the actual class destructor.

The renderer constructor now stores the three real callback function addresses.
The first callback clears 88 bytes and writes the original value at offset `0x2C`.
The other callbacks write eleven and thirteen caller-supplied words in the original order.
They retain the original result of zero and the behavior of overlapping output pointers.
No callback model or preset backend replaces those functions.

Six original read-only tables now contain all 25 actual targets.
The four final pool tables contain 2, 1, 2, and 17 slots at `0x1006654C`, `0x10066554`, `0x10066558`, and `0x10066560`.
The initial parameter table at `0x100665A4` contains two actual pure virtual error targets.
The base deleting table at `0x10065EF4` contains one actual destructor target.
The source retains their original 100-byte total, without extra or filler entries.
The next original words begin floating-point constants, not additional method targets.

The empty and constant methods have complete original bodies.
Their stack cleanup widths remain zero, four, eight, or twelve bytes, as the original instructions specify.
The pure virtual boundary calls the actual module function `__amsg_exit` at `0x1005A5BA` with argument 25.
The later error batch supplies that callee.
The source does not replace it with a host abort or exception.

The table and callback evidence remains in `.local/graphics/pool-interface`.
The data command is `& .local/graphics/CheckOglCompiledStateData.ps1`.
It checks all 100 read-only table bytes and targets, the class-name bytes, original function spans, and current constructor bindings.
The source check covers canaries, overlapping outputs, raw parameter words, reference wrapping, and real adjustment methods.
It does not supply a fake virtual table or run a delete, allocator, or error path.

The two renderer tables and two initial pool base tables remain unresolved declarations.
Their missing methods still prevent complete native OpenGL linkage and execution.
No original executable, DLL, or game asset runs during this work.

## Local evidence

The Ghidra project and reports remain in `.local/graphics`.
`small-functions.txt` contains instructions, references, and decompiler output for functions of 96 bytes or fewer.
`analysis.log` records the successful import and analysis. `export.log` records the successful export.
`tools/graphics/ExportGraphics.java` exports this evidence and restricts its output to `.local`.
`.local/graphics/selected` contains instructions, references, and decompiler output for both dispatch functions and the allocator.
It also contains the original color constructor and color copy evidence.
`tools/ghidra/RecoverSelected.java` exported these functions from the renderer project in read-only mode.

Ghidra rejects project path components that start with a period.
The junction `H:/OpenNR2003LocalGraphics` points to `H:/OpenNR2003/.local/graphics`.
The project files remain physically inside `.local`.

## Runtime error and termination dependencies

The error batch supplies twelve complete bodies in readable C++.
Their original instructions occupy 1415 distinct bytes.
These functions close the compiled-state error call and the native lock allocation error call.
They do not close the complete CRT termination graph.

| Source function | Original address | Distinct instruction bytes | Behavior |
| --- | --- | --- | --- |
| `ogl_amsg_exit_1005a5ba` | `0x1005A5BA` | 48 | Select the console banner, report the error, and call the exit pointer with 255. |
| `ogl_error_banner_1005f528` | `0x1005F528` | 57 | Report 252, call the optional hook, and report 255 for console mode. |
| `ogl_write_runtime_error_1005f561` | `0x1005F561` | 339 | Select the error message and write to stderr or display the runtime dialog. |
| `ogl_runtime_message_box_100631ab` | `0x100631AB` | 137 | Resolve three USER32 functions and display the dialog with its active owner. |
| `ogl_quick_exit_10059969` | `0x10059969` | 17 | Call the termination method with quick mode and no return mode. |
| `ogl_doexit_10059989` | `0x10059989` | 163 | Preserve the exit lock, flags, reverse callbacks, initializer calls, and native process termination. |
| `ogl_call_initializers_10059a40` | `0x10059A40` | 26 | Call each nonnull callback before the end pointer. |
| `ogl_stdio_termination_10059b3e` | `0x10059B3E` | 20 | Return the flush result or transfer control to the close method. |
| `ogl_strcpy_1005fed0` | `0x1005FED0` | 7 | Enter the shared copy tail at `0x1005FF41`. |
| `ogl_strcat_1005fee0` | `0x1005FEE0` | 224 | Find the destination terminator and copy through the shared tail. |
| `ogl_strlen_1005d2d0` | `0x1005D2D0` | 123 | Scan bytes to alignment, then scan four-byte words for the first zero. |
| `ogl_strncpy_10059c00` | `0x10059C00` | 254 | Preserve the count, aligned reads, partial copies, and zero padding. |

The copy tail contains 125 bytes from `0x1005FF41` through `0x1005FFBF`.
Both copy entries reach that complete tail. The total counts the shared instructions once.
The source helpers preserve the tail but add no recovered-function count.
The string methods preserve repeated volatile reads and the original byte, word, and DWORD stores.
They preserve four-byte reads beyond the first terminator. They do not call host string methods.

The reporter owns eighteen writable descriptors at `0x10072E38`, with eight bytes per descriptor.
The original loop performs a final comparison after those descriptors.
The adjacent writable DWORDs contain 1024 at `0x10072EC8` and `0xFFFFFC01` at `0x10072ECC`.
If the error code equals 1024, the original reporter uses the second word as an invalid message pointer.
The source preserves that branch through the actual fields of the complete floating conversion descriptor.
It does not invent a nineteenth error descriptor or a safe sentinel.
The two words also start the floating conversion parameters that `0x1005FCBA` passes to `0x1005FB4E`.
That consumer reads the parameters. The full decompiler exports show no direct write to these words or the descriptors.
The source uses volatile owners to preserve the original repeated loads without a separate-translation-unit assumption.

The reporter preserves the unchecked 260-byte path and 160-byte message buffers.
Its path shortening replaces three bytes but adds no terminator.
Its error output ignores the result from `WriteFile`.
The dialog method retains the loaded USER32 module and retries a failed function lookup on the next call.
No error, dialog, or process termination path ran.

The initial exit pointer at `0x100727F0` targets the actual quick-exit entry.
The original fatal entry contains no return instruction after its indirect exit call.
The source uses `__assume(0)` for that nonreturn control flow. A returning replacement callback remains unsupported and untested.
The two preterminator slots at `0x1006A310` contain zero and the actual stdio callback.
The single terminator slot at `0x1006A31C` contains zero.
The source supplies no callback for either zero slot.

The stdio callback preserves its EAX result.
The later stream batch supplies its real flush target at `0x1005C575` and close target at `0x1005C46A`.
Ghidra includes 129 bytes from the close target in its callback export because of the tail jump.
The callback count excludes those separate close-method bytes.
The broader renderer and pool table anchors remain unsized. This batch proves no additional interface slots.

The private evidence is in `.local/graphics/crt-errors`.
It includes complete Ghidra exports, bounded LLVM instruction lists, and current primary COFF symbols and relocations.
`CheckCrtErrorData.ps1` checks 44 actual data owners, 973 data bytes, and 20 pointer targets against the original binary.
It also checks the twelve complete decoded spans, including the shared-tail accounting.
The existing locale comparison passes 379 instruction bytes and 30 relocation targets after the canonical fatal-name change.

The MSVC Win32 checks passed on October 14, 2026.
The pure string fixture covers all four source and destination alignments, short lengths, high-bit bytes, count-zero, and zero padding.
It checks return pointers and adjacent-byte canaries.
The shared Debug archive and both focused executables pass the original-DLL import gate and six SafeSEH entries.
Only newly compiled source ran. No original renderer DLL, game executable, native fatal path, or dialog path ran.

## Native stream flush and close

The stream batch supplies twelve complete bodies and 772 distinct original instruction bytes.
It closes the two actual stdio calls from the recovered termination callback.
It preserves the original stream storage and native synchronization. It does not use a host `FILE` object.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `ogl_flush_all_1005c575` | `0x1005C575` | 9 | Forward mode 1 to the table walk. |
| `ogl_flush_stream_table_1005c57e` | `0x1005C57E` | 164 | Lock the table, lock each active stream, and retain the original mode-dependent result. |
| `ogl_flush_stream_1005c4eb` | `0x1005C4EB` | 46 | Flush the stream buffer and conditionally commit the descriptor. |
| `ogl_flush_stream_buffer_1005c519` | `0x1005C519` | 92 | Write pending bytes, preserve flags and errors, and reset the cursor and count. |
| `ogl_close_all_1005c46a` | `0x1005C46A` | 129 | Close entries after the three standard streams and free dynamic entries. |
| `ogl_close_stream_10061e45` | `0x10061E45` | 49 | Preserve the special-stream branch or lock and close the stream. |
| `ogl_fclose_lk_10061e76` | `0x10061E76` | 76 | Flush, free the buffer, close the descriptor, and conditionally free the temporary name. |
| `ogl_free_stream_buffer_10063997` | `0x10063997` | 43 | Preserve the real `__freebuf` branch, word-sized flag update, and pointer reset. |
| `ogl_lock_stream_10059b52` | `0x10059B52` | 47 | Select the static lock by pointer or enter the native dynamic lock. |
| `ogl_unlock_stream_10059ba4` | `0x10059BA4` | 47 | Select the static unlock by pointer or leave the native dynamic lock. |
| `ogl_lock_stream_index_10059b81` | `0x10059B81` | 35 | Select the static or dynamic lock by signed stream index. |
| `ogl_unlock_stream_index_10059bd3` | `0x10059BD3` | 35 | Select the static or dynamic unlock by signed stream index. |

The static array at `0x100724D8` contains twenty 32-byte records.
The last record starts at `0x10072738`. The pointer lock accepts that inclusive start address, not the entire final record.
Negative indices retain the original static-lock branch in the indexed helpers.
Dynamic locks start at stream offset `0x20`. This offset does not prove the full dynamic allocation size.
The source preserves raw DWORD fields at offsets `0x14` and `0x18` without an additional layout model.

The array's first cursor and base point to the 4096-byte zero buffer at `0x10194520`.
Its initial flags are `0x101`, descriptor is zero, and size word is `0x1000`.
The next two records contain flags 2 and descriptors 1 and 2. The remaining seventeen records contain zero.
The separate table pointer at `0x1019450C` and signed count at `0x10195520` contain loader zeros.
These four actual owners occupy 4744 bytes. The source supplies no invented table initializer.

The stream and table fields use volatile accesses to retain original reloads around locks, callbacks, and heap calls.
The code preserves low-byte flag tests, full-DWORD stores, and the word-sized `0xFBF7` update in `__freebuf`.
A failed buffer write sets error bit `0x20` but still resets the cursor and count.
Descriptor close still runs after a failed flush. A failed descriptor close retains the temporary-name pointer.
The source retains each unchecked native pointer and the original lock order.

The later lower-I/O batch supplies the write target `0x10061F55`, commit target `0x10061EC2`, and descriptor-close target `0x100638B7`.
The source declares their actual argument widths and keeps all three calls.
It reuses the recovered CRT heap free and locale lock methods.
The native EnterCriticalSection, LeaveCriticalSection, and DeleteCriticalSection calls retain their exact SDK identities.
No host stdio function, replacement provider, or callback substitutes for these dependencies.

The private evidence is in `.local/graphics/crt-streams`.
It contains complete Ghidra exports, twelve bounded LLVM lists, the complete branch map, and current primary COFF snapshots.
The corrected callback export contains twenty bytes. Its separate close-all export contains 129 bytes.
`CheckStreamData.ps1` checks 4744 data bytes, both buffer pointers, twelve body ABIs, and 772 decoded instruction bytes.
It also checks fourteen canonical or lower call relocations and three actual SDK import identities.
This proof does not claim byte-identical C++ code generation.

The MSVC Win32 Debug archive and both focused source checks pass on October 14, 2026.
Both executables pass the original-DLL import gate and six linked SafeSEH checks.
Every new stream body needs a real lock or lower provider. No fake backend supplies an isolated runtime fixture.
No stream flush, close, native lock, file operation, or original game binary ran.

## Native lower descriptor I/O

The lower-I/O batch supplies twelve complete module bodies and 1428 distinct original instruction bytes.
It closes the three lower calls from the recovered stream code.
The later TLS batch supplies the actual producer. This source supplies no host errno, fake handle, or host `FILE` provider.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `ogl_write_descriptor_10061f55` | `0x10061F55` | 101 | Validate the descriptor, lock it, call the locked writer, and unlock it. |
| `ogl_commit_descriptor_10061ec2` | `0x10061EC2` | 147 | Validate twice around the lock, flush the native handle, and preserve errors. |
| `ogl_close_descriptor_100638b7` | `0x100638B7` | 93 | Validate, lock, call the locked close body, and unlock. |
| `ogl_write_descriptor_lk_10061fba` | `0x10061FBA` | 395 | Preserve binary writes, text conversion, partial counts, and error branches. |
| `ogl_close_descriptor_lk_10063914` | `0x10063914` | 131 | Preserve standard-handle aliases, native close, detach, and flag clear. |
| `ogl_descriptor_handle_10063a41` | `0x10063A41` | 66 | Return the actual handle or retain the invalid-descriptor error path. |
| `ogl_lock_descriptor_10063a83` | `0x10063A83` | 95 | Preserve lazy native lock initialization and the final block-pointer reload. |
| `ogl_unlock_descriptor_10063ae2` | `0x10063AE2` | 34 | Reload the actual block and leave its native lock. |
| `ogl_os_error_pointer_100626be` | `0x100626BE` | 9 | Call the real TLS producer and add the original twelve-byte field offset. |
| `ogl_map_os_error_10062642` | `0x10062642` | 115 | Store the native error and preserve the ordered table and range mapping. |
| `ogl_detach_descriptor_handle_100639c2` | `0x100639C2` | 127 | Clear the native standard handle when applicable and invalidate the real record handle. |
| `ogl_seek_descriptor_lk_100621aa` | `0x100621AA` | 115 | Preserve the native seek result, error mapping, and flag update. |

The actual block table at `0x10194400` contains 64 loader-zero pointers.
The separate descriptor limit at `0x10194500` also contains loader zero.
The producer allocates `0x480` bytes for 32 entries and caps inherited descriptors at `0x800`.
The teardown scans table pointers until `0x10194500` and uses a 36-byte entry stride.
These consumers prove the table extent. Their full native bodies remain outside this batch.

Each entry has a handle DWORD at offset 0, a flag byte at offset 4, and a lock-initialization DWORD at offset 8.
Its native critical section starts at offset 12. The three bytes at offsets 5 through 7 retain raw names.
The source preserves arithmetic descriptor-group shifts, low-five-bit indices, and unsigned validity comparisons.
It preserves table reloads around locks and native calls. It does not allocate a replacement block or handle.

The 45 writable error pairs occupy `0x10074F40` through `0x100750A7`.
Windows error 6 occurs twice, with runtime values 9 and 22. The first-match scan retains both pairs.
The source supplies no sentinel or deduplicated map.
The three actual data owners occupy 620 bytes.
The mapper calls the canonical errno getter before its selected runtime-error reload, as the original instructions specify.

The text writer retains its 1028-byte scratch buffer.
An LF at chunk offset 1023 inserts CR and makes a 1025-byte native write.
The return calculation subtracts all inserted CR bytes, including bytes that a short or failed write does not deliver.
The received-versus-chunk comparison is signed. The consumed-input comparison is unsigned.
Any nonzero accumulated count returns before native error mapping. This calculation can produce a negative result.
Append seek failure does not stop the subsequent write.

Count zero returns without descriptor, buffer, or TLS access in the locked writer.
Access-denied write error 5 maps to errno 9 and OS error 5, not the general error-table value 13.
Zero-byte writes retain the control-Z device branch and errno 28 fallback.
A failed native flush or close with zero from `GetLastError` retains the original success branch.
The locked close preserves the handle-2 then handle-1 lookup order and skips `CloseHandle` for equal standard handles.
Detach and the byte-sized flag clear still occur after a native close failure.

The source reuses the actual errno pointer at `0x100626B5` and the recovered locale lock methods.
Both error-pointer methods call the real module TLS producer at `0x1005ED6F`.
They add the original eight-byte and twelve-byte offsets without a guessed thread-state object.
The later TLS batch supplies the native producer and its direct lifetime methods.
The descriptor producer and remaining heap/startup dependencies remain genuine recovery boundaries.
No native I/O fixture runs before that graph exists.

The private evidence is in `.local/graphics/crt-lowio`.
It contains twelve complete Ghidra exports, twelve bounded LLVM lists, and seven current primary COFF snapshots.
The branch map records all validation, lock, native-call, error, return, and read/store branches.
`CheckLowio.ps1` compares all 620 data bytes and writable permissions, twelve exact body ABIs, and 1428 decoded instruction bytes.
It also covers seventeen canonical or TLS call relocations and twelve object bindings for nine actual SDK imports.
The final static check covers 32 original byte, DWORD, and signed/unsigned branch sites.
It does not claim byte-identical C++ code generation.

The seven production files compile with MSVC Win32 on October 14, 2026.
The primary Debug archive build passes.
No descriptor producer, native handle, TLS path, lock, file operation, fake provider, or original game binary ran.

## Native TLS producer and lifetime

The TLS batch supplies six complete entry bodies and 713 distinct original instruction bytes.
Five TLS methods use readable C++. The allocator retains its exact native SEH frame.
SEH is Windows structured exception handling. The source retains the actual module handler, not a host CRT replacement.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `get_ogl_thread_state_1005ed6f` | `0x1005ED6F` | 103 | Preserve the native last error, retrieve or allocate the real TLS state, and return it. |
| `initialize_ogl_thread_runtime_1005ecea` | `0x1005ECEA` | 84 | Initialize native locks, allocate the TLS index, and publish the initial state. |
| `destroy_ogl_thread_runtime_1005ed3e` | `0x1005ED3E` | 30 | Destroy the native locks, free the captured index, and retain the final index update. |
| `initialize_ogl_thread_fields_1005ed5c` | `0x1005ED5C` | 19 | Store the actual default-actions pointer and the initialized DWORD at offset `0x14`. |
| `release_ogl_thread_state_1005edd6` | `0x1005EDD6` | 160 | Free the actual nested pointers and state, then clear the native TLS slot. |
| `allocate_zero_ogl_blocks_1005c32d` | `0x1005C32D` | 317 | Preserve size rounding, native heap branches, zero fill, SEH unlocks, and the real retry handler. |

TLS is Windows thread-local storage. The source calls the original TlsAlloc, TlsGetValue, TlsSetValue, and TlsFree APIs.
It requests `0x74` bytes through the actual allocator. This request does not define a guessed full thread object.
The source accesses only the original initialized fields and cleanup pointers.
The default-actions address `0x100750B0` remains a real unsized external anchor.
These consumers do not prove its table extent or callback targets. No filler table replaces it.

Startup and lazy allocation preserve the original publication order and failure leaks.
A failed lazy allocation or publication calls the canonical fatal entry with error 16.
The getter preserves `GetLastError` across every normal return.
Teardown destroys locks first, then passes the captured index to TlsFree and ignores its result.
Release skips all work for an invalid index, even with an explicit state pointer.
It frees nested pointers in the original order and retains the default-actions pointer comparison, including the null-free branch.

The mutable index at `0x10072E30` begins with `0xFFFFFFFF`.
The two readonly scope records at `0x10067568` contain 24 bytes.
Their handler pointers target allocator offsets `0x94` and `0x11D`, with enclosing index -1 and zero filters.
These 28 bytes are the only new data owners in this batch.
Existing heap state, lock state, retry state, and the memory-fill body keep their canonical owners.

The allocator has 289 main instruction bytes and two internal 14-byte unwind entries.
The 317-byte total counts each instruction once. The unwind entries add no recovered-function count.
Each entry restores two registers before its shared unlock tail.
The native frame retains the real handler at `0x10061AA8` and the original FS:0 chain.
Debug and Release retain both exact funclet offsets and the existing SafeSEH handler identity.

The allocator preserves the low-32-bit count-times-size product, zero normalization, and 16-byte rounding.
Its small-heap branch fills the original product. Its legacy branch fills the rounded size.
The original heap-mode and size branches remain unchanged.
Rejected small or legacy requests reach the null-result test and then the native HeapAlloc fallback.
Only an excessive rounded size skips that fallback and reaches the retry decision directly.
The native HeapAlloc fallback retains flag 8 and the rounded size.
The small and legacy allocator methods remain real unresolved dependencies. No host allocator or handler substitutes for them.

The existing `zero_ogl_memory_1005ffc0` body in `ogl_memory_fill.cpp` supplies the zero-fill dependency.
Its complete 88-byte original comparison passes. Its existing own-buffer fixture covers alignment, counts, byte values, and adjacent bytes.
It also covers high and negative values and a null destination with count zero.
This batch adds no duplicate fill owner, fixture, or recovered-function count.

The private evidence is in `.local/graphics/crt-tls`.
It contains complete Ghidra exports, bounded LLVM lists, the branch map, and current Debug and Release COFF snapshots.
`CheckTls.ps1` compares all 317 allocator bytes after sixteen verified code relocations.
It covers six body ABIs, 713 decoded bytes, 28 data bytes, eight actual SDK imports, and both scope-pointer addends.
The ordinary C++ functions do not claim byte-identical code generation.

The shared Debug archive, both focused source checks, original-DLL gates, and six linked SafeSEH entries pass on October 14, 2026.
The Release archive and native allocator proof also pass.
Only existing pure own-source checks ran. No TLS, heap, native free, SEH path, or original game binary ran.

## Heap producers and lifetime

The producer batch supplies five complete bodies and 844 distinct original instruction bytes.
These readable functions close both initialization calls from the actual heap wrapper and the direct legacy lifetime walk.
The existing selector, HeapCreate wrapper, native SEH allocators, and zero-fill body keep their canonical owners.
They add no new recovered-function count in this batch.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `initialize_ogl_small_heap_1006035e` | `0x1006035E` | 72 | Allocate the real metadata buffer and initialize the observed scalar and pointer fields. |
| `initialize_ogl_legacy_heap_10060ea5` | `0x10060EA5` | 324 | Select static or dynamic metadata, reserve and commit native memory, and initialize the exact pair records. |
| `terminate_ogl_heap_1005f480` | `0x1005F480` | 168 | Preserve both actual metadata walks, native release calls, and unconditional HeapDestroy. |
| `release_ogl_legacy_region_10060fe9` | `0x10060FE9` | 86 | Release native memory, retain link updates and the current-pointer update, or invalidate the static base. |
| `decommit_ogl_legacy_pages_1006103f` | `0x1006103F` | 194 | Preserve the reverse metadata scan, native decommit calls, wrapping count, and actual empty-region release. |

The legacy metadata allocation has exactly `0x2020` bytes.
The static owner starts at `0x10072F00`; the next actual pointer owner starts at `0x10074F20`.
The producer proves a 24-byte header followed by 1024 eight-byte pair records.
The final eight allocation bytes retain raw names. These bodies do not write them.
The source supplies no guessed page class or larger small-heap object.

The original static header contains two self pointers, two pair-zero pointers, and two `0xFFFFFFFF` address words.
Only its first pair initially contains `0xF0` and `0xF1`. All other pair and tail bytes contain zero.
The current-node owner points to the same static metadata.
Five small-heap scalar or pointer owners and the legacy committed counter contain loader zeros.
These eight actual writable owners occupy 8252 bytes and have five original pointer bindings.

Small initialization requests `0x140` bytes without a zero-fill flag. Failure changes only the result owner.
Success preserves the two DWORD clears, current-pointer store, actual input limit, and capacity value 16.
Legacy initialization reserves `0x400000` bytes and commits the first `0x10000` bytes through the actual VirtualAlloc API.
Its metadata loop performs exactly 1024 paired DWORD writes and retains the sixteen-record threshold.
Its page loop preserves the byte-sized `0xFF` update and both DWORD stores at their original offsets.
Failure releases reserved memory and dynamic metadata in the original order, without a replacement provider.

The lifetime methods ignore the same native release results as the original code.
Small termination retains the captured header pointer, 20-byte stride, and signed count reload at the iteration tail.
Legacy release preserves the exact pointer-read order around both link updates.
Decommit retains unsigned hint comparisons, signed page-offset comparisons, and wrapping requested and committed counts.
It has no initial positive-count gate and does not advance an invalid node.
No clamp, safer sentinel rule, fake page, or host allocator replaces these branches.

The private evidence is in `.local/graphics/heap-producers`.
It includes five complete Ghidra exports, five bounded LLVM lists, the branch map, and current Debug and Release COFF snapshots.
`CheckHeapProducers.ps1` compares all 8252 original owner bytes, writable permissions, and five real pointer bindings.
It covers five exact body ABIs, 844 decoded instruction bytes, and seven object bindings for five actual SDK imports.
It also covers 26 original metadata, stride, field-width, and branch sites plus the canonical fill dependency.
The readable C++ bodies do not claim byte-identical code generation.

The earlier calloc branch description received a documentation-only correction.
The null-result test at `0x1005C415` falls through to HeapAlloc at `0x1005C41A`.
Rejected small or legacy requests retain that fallback. Only an excessive rounded size bypasses it.
The exact 317-byte native allocator source remains unchanged. This correction adds no recovered body.

The primary Debug and Release archives pass on October 14, 2026.
Both focused source checks, original-DLL import gates, and six linked SafeSEH entries also pass.
The higher small and legacy allocation/free methods remain real recovery boundaries.
No native heap initialization, page operation, release path, fake fixture, or original module ran.

## Legacy block allocation and release

This batch adds four complete bodies and 968 distinct original instruction bytes.
It closes the direct legacy allocation, marker lookup, and release calls from the recovered mode-2 heap paths.
The source reuses the actual metadata, producer, decommit, and memory-fill owners. These dependencies add no body count here.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `find_ogl_legacy_block_10061101` | `0x10061101` | 87 | Find the actual region and page, then return its allocation marker. |
| `free_ogl_legacy_block_10061158` | `0x10061158` | 69 | Update the actual pair and marker, then retain the decommit threshold. |
| `allocate_ogl_legacy_block_1006119d` | `0x1006119D` | 520 | Scan both pair ranges, commit actual pages, or call the canonical region producer. |
| `allocate_ogl_legacy_page_100613a5` | `0x100613A5` | 292 | Preserve the cached, suffix, and wrap searches in the actual page prefix. |

Lookup retains strict unsigned region bounds, sixteen-byte alignment, and the minimum payload offset.
Failure leaves both output locations unchanged. Success stores the region before the page address.
Release reads the marker BYTE and updates the pair DWORD before clearing the marker BYTE.
It captures the first-word equality result before writing the second word.
The counter at `0x1017AB54` increments when release reaches `0xF0` and decrements after successful native decommit.
Allocation and commitment do not increment it. Its existing name does not establish a committed-page count invariant.

Allocation retains signed first-word eligibility and unsigned second-word eligibility.
It reloads the cursor and base between the two scans and reloads the current owner at the region tail.
The commit scan preserves the next pair read before its sixteen-page limit, including the possible tail-word read.
VirtualAlloc must return the exact requested address.
The original call forwards `zero_ogl_memory_1005ffc0(page, pages << 12, 0)`.
The fill value is the committed byte count; the fill count is zero. The source does not repair this anomaly.
The new-region branch also retains its low-byte subtraction from the first metadata word.

The page helper loads the cached DWORD before the cursor DWORD.
It retains byte scans, DWORD updates, unsigned comparisons, wrapping subtraction, and the affine payload calculation.
The fast path writes the marker before the header. Slow success writes the header before the marker.
All original mutable loads and stores use volatile access, including zero-clears and read-modify-writes.
There is no replacement heap, guessed page class, extra bounds rule, or synthetic provider.

The private evidence is in `.local/graphics/legacy-blocks`.
It includes four full Ghidra exports, bounded LLVM lists, the complete branch map, and both primary configurations' COFF and instruction snapshots.
`CheckLegacyBlocks.ps1` checks all 968 original decoded bytes against the raw PE bytes and checks four exact current body ABIs.
It also checks five canonical call bindings, four mutable owner bindings, the actual VirtualAlloc import, and 54 original branch and access sites.
The existing producer proof checks all 8252 data bytes and five pointer bindings again.
The readable bodies do not claim byte-identical code generation.

The independent Win32 page-buffer check passes without native providers.
It checks fast allocation, cache exhaustion, unchanged failure, suffix skip, wrap allocation, and adjacent canaries.
It links only the actual helper and its own-buffer check. It supplies no fake heap node or callback.
The higher mode-3 allocation, lookup, release, and actual realloc dependencies remain recovery boundaries.
No native heap startup, allocation, decommit, lifetime, TLS, or original binary path ran.

## Small-allocation producers

This batch adds three complete bodies and 1205 distinct original instruction bytes.
They close the actual mode-3 allocation dependency from the recovered calloc and heap-allocation callers.
Existing heap state, native SEH callers, and metadata owners keep their canonical definitions.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `allocate_ogl_small_block_100606fa` | `0x100606FA` | 777 | Scan actual region and group masks, select a free block, and preserve its split and list updates. |
| `create_ogl_small_region_10060a03` | `0x10060A03` | 177 | Resize the actual header array, allocate the control buffer, and reserve native pages. |
| `commit_ogl_small_group_10060ab4` | `0x10060AB4` | 251 | Initialize the actual list heads, commit a group, and retain page-chain and mask updates. |

The actual header stride is 20 bytes. The native control allocation contains exactly `0x41C4` bytes.
The group stride is `0x204`, with its first group at control offset `0x144`.
The source retains offset-based access. It does not invent a complete heap class.
The only new static owner is the four-byte selected-group word at `0x101943CC`.
The original writable section supplies four zero bytes. Actual allocation and free instructions prove DWORD consumers.
This data owner does not claim recovery of the remaining free body.

The region producer retains its header-array resize, zero-filled control allocation, and native page reservation.
It stores each allocation result before its failure branch and preserves the original cleanup and dangling field values.
Its resize does not repair other captured header pointers.
Group commitment initializes exactly 63 list heads before the native commit call.
Failure returns `-1` after those writes. Success requires a nonzero result, not the legacy exact-address comparison.
The page loop retains unsigned endpoint comparisons, DWORD boundary tags, and actual first and last list links.

Allocation captures the original header range and retains both mask scans and both commitment scans.
It stores the current header before the control scan.
Its selected control pointer reloads remain separate across the indexed store and failure test.
The source retains signed category comparisons, masked x86 shift counts, and the unguarded zero-mask loops.
It also retains byte-sized class counters and ordered pointer reloads around list mutation.
All mutable field and state accesses use their actual BYTE or DWORD widths through volatile access.
No clamp, replacement heap, extra bound, or synthetic provider repairs the original behavior.

The private evidence is in `.local/graphics/small-allocation`.
It contains complete Ghidra exports, bounded LLVM lists, the branch map, and current primary object snapshots.
`CheckSmallAllocation.ps1` checks three exact body ABIs and all 1205 decoded bytes against the original raw PE bytes.
It checks the new data owner, four actual Windows imports, two direct calls, and nine canonical mutable bindings.
The evidence covers all 60 native branches and 197 address-bearing instructions, with 19 exact mutation and extent checks.
The existing producer proof also checks all 8252 previous owner bytes and five pointer bindings.
Readable C++ does not claim byte-identical code generation.

The primary Debug and Release archives and both static proofs pass on October 14, 2026.
The actual mode-3 finder, free, realloc, and move dependencies remain recovery boundaries.
No native allocation fixture ran. No original module, heap startup, page operation, lifetime path, or substitute provider ran.

## Small-block lifetime and in-place resize

This batch adds four complete bodies and 2274 distinct original instruction bytes.
They close the actual finder and free calls from the native mode-3 heap-free path.
They also supply the genuine in-place resize method and the overlap move that removes released header entries.
Existing heap state, control buffers, native SEH frames, and metadata owners add no new body count here.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `find_ogl_small_block_100603a6` | `0x100603A6` | 43 | Scan the captured header range with the actual unsigned reservation test. |
| `free_ogl_small_block_100603d1` | `0x100603D1` | 809 | Coalesce real free blocks, update lists and tags, then retain native release and header removal. |
| `resize_ogl_small_block_10060baf` | `0x10060BAF` | 758 | Preserve signed growth and shrink decisions and the actual remainder mutations. |
| `move_ogl_memory_10060020` | `0x10060020` | 664 | Preserve overlap direction, alignment paths, DWORD transfers, byte tails, and the result pointer. |

Free retains the original allocated-tag gate, next-header and previous-footer reads, and unsigned class caps.
Its list mutations retain BYTE class counters, DWORD masks, and fresh pointer reads between stores.
An unchanged preceding class retains its original list membership.
Zero allocation count activates the actual pending-region release path.
The source preserves state and control reloads around native decommit, class-counter changes, full reservation release, and header removal.
It does not clamp the wrapping header-move count or repair the native release results.

In-place resize reads the next block header before its size branch.
Its size and growth-remainder comparisons remain signed. Its class caps remain unsigned.
Failed growth returns zero without a replacement provider or an error-state update.
Equal size returns one without mutation.
Growth and shrink retain the original list, mask, counter-byte, and allocated/free boundary-tag write order.
The shared inline source helpers add no recovered functions or fake providers.

The move's physical span contains 821 bytes: 664 instruction bytes, 120 readonly table bytes, and 37 padding bytes.
Six actual tables contain 30 targets. Every target is an original instruction entry.
The alignment tables have three slots each. Their indexed bases precede their actual owners by four bytes.
The short forward path and small backward word path also retain their proved index biases.
The source switches express these actual paths without a fake fourth slot or copied filler.

Every move transfer retains its original BYTE or DWORD width through volatile access.
Only the native backward repeated-word paths clear the direction flag. The readable source retains inline `CLD` on that path.
The Windows x86 calling convention requires a zero direction flag at entry.
Invalid entry flags and faults during the native repeat instruction have no claimed runtime equivalence.
The independently linked move check passes 132096 overlap, alignment, and count cases, plus null/zero count.
It checks the complete own buffer and result pointer. No host memory-move function substitutes for the recovered function.

The private evidence is in `.local/graphics/small-lifetime`.
It contains four complete exports, bounded LLVM lists, exact move instruction coverage, all table targets, and current Debug/Release object snapshots.
`CheckSmallLifetime.ps1` checks four actual body ABIs and all 2274 original instruction bytes against the raw PE bytes.
It also checks six canonical mutable bindings, native release providers, the canonical move call, and the compiled backward-path `CLD`.
The evidence covers 99 native branches and 390 address-bearing instructions, with 20 exact mutation checks.
The previous producer and selected-group owner proofs pass again. This batch defines no new data owner.

The primary Debug and Release archives and both lifetime proofs pass on October 14, 2026.
Higher realloc, error, and startup dependencies remain recovery boundaries.
No native heap fixture ran. No original module, page operation, release, startup, TLS, or substitute provider ran.

## Higher realloc and direct dependencies

This batch adds three complete bodies and 1648 distinct original instruction bytes.
It supplies the real higher realloc method and its two unresolved direct dependencies.
Existing allocation, free, lookup, lock, retry, callback, heap-state, and native handler owners keep their canonical definitions.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `resize_ogl_crt_heap_1005aa8c` | `0x1005AA8C` | 815 | Preserve the actual mode-specific realloc paths, native frame, retries, and complete unwind entries. |
| `resize_ogl_legacy_block_100614c9` | `0x100614C9` | 169 | Preserve actual marker shrink/growth and page-prefix updates. |
| `copy_ogl_memory_10061590` | `0x10061590` | 664 | Supply the distinct original copy body without a forwarding alias or host substitute. |

The higher realloc keeps its exact native frame instead of a host exception model.
Its main body contains 781 bytes. Two complete unwind entries add 34 bytes, within the same recovered function.
The complete 815-byte physical span contains code only. No setup instruction is padding.
The readonly scope owner at `0x10067450` contains two real twelve-byte records.
They point to unwind entries at offsets `0x183` and `0x2D3`, not normal unlock calls at `0x18B` and `0x2D9`.
Both unwind entries reload the original frame arguments and retain their actual register resets.

Null input calls the canonical allocator. A non-null input with zero size calls the canonical free method.
Other inputs retain the actual mode selection, maximum-size comparisons, lock scopes, native heap fallbacks, and retry-size mutations.
Successful small-block replacement finds the old header again after copy. Its heap fallback instead frees the captured header.
The source preserves that distinction and the legacy marker comparisons around the actual unlock tail.
It supplies no invented error update, default handler, retry result, or safer allocation model.

Legacy in-place resize uses the actual marker BYTE and pair DWORDs.
Shrink resets the second pair word. Growth does not reset it.
Equal size returns zero without mutation, unlike the recovered small-block resize.
Growth retains the byte scan, exact page boundary, cursor/cache write order, and wrapping free-count update.
All original mutable accesses retain volatile BYTE and DWORD widths.

The distinct copy body has 664 instruction bytes, 120 readonly table bytes, and 37 padding bytes in its 821-byte physical span.
Its six tables contain 30 real targets. Each target names an actual original instruction.
Every original copy instruction matches the move instruction after an exact address shift.
The source has its own complete body, not a call to move or a shared recovered-function alias.
It retains the same overlap, alignment, width, direction-flag, and result-pointer rules.
The independent copy check passes 132096 own-buffer cases, plus null/zero count, without native providers.

The private evidence is in `.local/graphics/heap-realloc`.
It contains complete main and internal-entry exports, bounded LLVM lists, exact instruction coverage, scopes, and all copy table targets.
`CheckHeapRealloc.ps1` checks all 815 native code bytes after 42 individually resolved relocation bindings.
It also checks three body ABIs, all 1648 original code bytes, both scope entries, and the actual Windows imports.
The readonly scope owner contains exactly 24 bytes and has two canonical code-pointer bindings.
The copy check also rejects a move-body alias or a host copy provider.
The readable dependencies do not claim byte-identical code generation.
Current Debug and Release archive checks prove one owner for each body and the complete scope table.
The shared Debug checks, original-DLL import gates, and six linked SafeSEH entries pass.

The primary Debug and Release object proofs pass on October 14, 2026, including both exact native-frame comparisons.
The actual size, error, startup, and remaining renderer dependencies still require recovery.
No original binary, native realloc, legacy resize, heap allocation, SEH, callback, TLS, or startup path ran.

## Allocation size and descriptor startup

This batch adds three complete bodies and 766 distinct original instruction bytes.
It closes the allocation-size calls from exit-list append and supplies the descriptor producer used by the recovered lower I/O methods.
The source reuses the existing descriptor table, limit, allocator, free, lock, fatal, heap-state, and native handler owners.

| Source function | Original address | Instruction bytes | Behavior |
| --- | --- | --- | --- |
| `size_ogl_crt_heap_1005adbb` | `0x1005ADBB` | 238 | Preserve native size lookup, both lock scopes, and actual HeapSize fallback. |
| `initialize_ogl_descriptors_1005c11d` | `0x1005C11D` | 444 | Allocate real descriptor blocks, parse native inherited handles, and initialize standard handles. |
| `destroy_ogl_descriptors_1005c2d9` | `0x1005C2D9` | 84 | Walk every real block slot, destroy actual locks, free blocks, and clear pointers. |

Allocation size retains its original native SEH frame.
Its main body contains 214 bytes. Two complete twelve-byte unwind entries remain inside the same recovered function.
The readonly scope owner at `0x10067468` contains exactly 24 bytes.
Its entries point to offsets `0x67` and `0xE2`, not normal unlock tails at `0x6A` and `0xE5`.
Small allocations return the actual header DWORD minus nine. Legacy allocations return the marker BYTE shifted left four.
Failed lookup retains the original stack-local reload before native HeapSize fallback, without a fabricated default size.

Descriptor initialization requests `0x480` bytes per block without a zero-fill provider.
It retains the initial fatal call, block-zero store, limit value 32, 36-byte descriptor stride, and actual field-width updates.
Only the observed fields are initialized. Other descriptor bytes remain untouched.
Each initialization loop reloads its actual block owner before the next bound test.
The existing 64-slot table and four-byte limit retain their canonical definitions.

Native inheritance uses the actual Windows SDK startup structure and its WORD and pointer fields.
The handle-array address uses the raw inherited count before the signed limit at 2048.
Negative counts retain their original skip behavior. Later allocation failure retains the actual partial-capacity fallback.
Accepted handles and flags reload after the native file-type call.
The source adds no blob-length guard, inferred capacity, replacement descriptor, or synthetic handle.

The standard-handle loop processes exactly three real entries.
It preserves actual input, output, and error selectors, unknown-handle behavior, low-byte type tests, and BYTE flag updates.
Destruction covers the full 64-slot owner and reloads each block pointer around actual lock destruction and free calls.
It clears each pointer with a DWORD read and write. It does not reset the limit or invent a host FILE.
All mutable descriptor and state accesses retain their original BYTE or DWORD widths through volatile access.

The private evidence is in `.local/graphics/heap-size-io-startup`.
It contains complete bodies and internal-entry exports, bounded LLVM lists, raw instruction coverage, and current Debug/Release object snapshots.
`CheckSizeIoStartup.ps1` checks three body ABIs and all 766 original code bytes.
It compares the 238-byte native size body after eleven individually resolved relocation bindings.
It also checks all 24 scope bytes, two true code-pointer addends, and six actual Windows import identities.
The evidence covers 41 native branches, 88 address-bearing instructions, and 19 exact field and branch sites.
Existing descriptor and producer data proofs pass again. No new mutable owner appears.
The readable startup methods do not claim byte-identical compiler output.

The primary Debug and Release object proofs pass on October 14, 2026, including both exact native-frame comparisons.
Both archives, focused source checks, original-DLL import gates, and six SafeSEH entries also pass.
The larger CRT dispatcher, environment, argument, and error dependencies remain recovery boundaries.
No native fixture, descriptor startup, lock destruction, fatal path, SEH, TLS, heap allocation, or original binary ran.

## Native environment startup

This batch adds three actual bodies and 519 instruction bytes.
It adds no extracted-helper body, replacement environment, or host locale provider.

| Source method | Binary address | Size | Evidence |
| --- | --- | --- | --- |
| `retrieve_ogl_environment_1005f17c` | `0x1005f17c` | 306 bytes | Cached native API selection, complete block scan, conversion, allocation, and cleanup. |
| `initialize_ogl_environment_1005ee76` | `0x1005ee76` | 185 bytes | Two-pass environment filtering, pointer storage, fatal checks, and raw-block release. |
| `initialize_ogl_multibyte_10062f73` | `0x10062f73` | 28 bytes | Actual one-time guard and unresolved codepage-provider call. |

The startup caller at `1005a444` stores the retrieved block at `1017a9cc`.
The recovered initializer consumes that real pointer. It does not create an empty fallback block.
The larger caller remains unrecovered.

Retrieval caches mode 1 after wide-API success and mode 2 after ANSI-API success.
Later conversion or allocation failure does not reset that mode.
Modes other than 0, 1, and 2 return null.

The scans retain repeated WORD or BYTE reads and stop at the final empty string.
An initially empty block has the original one-character count; the source adds no second-null correction.
The wide path retains the signed arithmetic shift and both zero-codepage conversion calls.
It releases allocated memory if the second conversion fails.
Both paths release the native block after a completed retrieval, including allocation failure.

The ANSI path calls the actual recovered copy body, not a host string or memory replacement.

The initializer excludes entries whose first byte is `=`.
It preserves the original DWORD allocation-size arithmetic and final null pointer.
It stores the vector before the allocation-failure fatal call.
It also stores each string pointer before its fatal call and reloads that pointer before copying.
Fatal calls retain their actual fallthrough; the source adds no return or host exit.
The raw-block pointer is reloaded before release, then cleared before the final slot and status stores.
All mutable scalar, slot, and scanned-byte accesses retain their original widths through volatile access.

Five actual mutable owners supply 20 bytes of zero-initialized storage:
`1017ab4c`, `1017a9cc`, `1017a9a0`, `10195524`, and `10195528`.
The evidence checks their original writable sections, zero DWORDs, and current four-byte extents.
These owners do not imply a capacity for an environment vector.

The guard calls actual provider `10062b9b` with `-3` and sets its flag regardless of the returned value.
The codepage recovery below supplies that provider with the original tables and native API calls.
The guard remains a separate call, which preserves both original state reads under optimization.

Private evidence is in `.local/graphics/environment-startup`.
It contains complete Ghidra exports, bounded LLVM instruction lists, original imports, and current object snapshots.
`CheckEnvironment.ps1` checks all 519 original bytes, three body signatures, and five data owners.
It checks five actual Windows import names and their current stack widths and relocation types.
The SDK name `GetEnvironmentStringsA` resolves to the original unsuffixed `GetEnvironmentStrings` import.
The proof also covers 34 original branches, 39 address-bearing instructions, and 22 exact access or mutation sites.
Current Debug and Release object and archive checks pass.
Both archives contain each of the three bodies and five data owners exactly once.
The final object proof requires two distinct DWORD flag reads and the actual guard call.
Readable C++ does not claim identical compiler bytes.
The dispatcher and argument parser remain recovery boundaries.
No environment startup, allocator, fatal path, native provider, or original binary ran.

## Renderer multibyte codepage producer

Five readable C++ bodies close the actual codepage call chain from the environment guard.

| Body | Address | Original size |
| --- | --- | --- |
| `set_ogl_multibyte_codepage_10062b9b` | `0x10062b9b` | 429 bytes |
| `resolve_ogl_codepage_10062d48` | `0x10062d48` | 74 bytes |
| `ogl_codepage_locale_10062d92` | `0x10062d92` | 51 bytes |
| `reset_ogl_multibyte_10062dc5` | `0x10062dc5` | 41 bytes |
| `initialize_ogl_multibyte_case_10062dee` | `0x10062dee` | 389 bytes |

The producer holds actual lock 25 through the matching unlock.
The resolver preserves all three negative selectors, the initial default-flag clear, and the native OEM or ANSI codepage calls.
An unchanged codepage returns zero without table changes.
An unsupported explicit codepage returns minus one after a failed `GetCPInfo` call.
A failed default codepage resets the original state instead.
The source adds no host locale fallback.

Nine writable owners supply 785 original data bytes.
The five records at `10075140` contain 240 bytes, including all three full-width DWORDs and all four range groups.
The producer's end comparison proves five records, not a nearby symbol.
The four masks at `10075138` contain exactly four bytes, without the adjacent alignment gap.

The type table at `101942c0` contains 257 bytes.
Both native clear paths write 64 DWORDs and one final BYTE.
The case map at `101941c0` contains 256 bytes.
The remaining owners contain the actual codepage, default flag, active flag, three full-width DWORDs, and locale DWORD.
All initial bytes match the original writable section or loader-zero storage.

The native single-byte path leaves all multibyte range bits clear.
The native multibyte path marks trail bytes 1 through 254, not 0 through 255.
The table path preserves the original locale store between the second and third full-width DWORD stores.
The case initializer calls the existing recovered classifier and character mapper.
It preserves both ignored mapping results and the original uninitialized output buffers after native failure.
It also preserves the original ASCII branch after `GetCPInfo` failure.

The reset clears the type table and scalar state, but leaves the case map and default flag unchanged.

Private evidence is in `.local/graphics/codepage`.
The evidence includes full Ghidra bodies and a raw PE reader.
`CheckCodepage.ps1` checks all 984 original instruction bytes, complete data bytes, native SDK identities, and current body owners.
It also checks the complete record and table bounds, canonical dependencies, and unique archive definitions.

Current Debug and Release object and archive checks pass.
Release shares one actual reset call between the zero-selector and default-failure branches.
The proof checks the default-failure branch target rather than requiring two compiler call sites.

The focused fixture runs only the actual reset and locale-map bodies.
It checks all 257 reset bytes, all 256 untouched case bytes, the unchanged default flag, and 1402 locale-map inputs.
The fixture restores every mutable field that it changes.

No native codepage graph, renderer startup, original executable, or original DLL ran.
The full game remains incomplete.

## Native command-line arguments

Two readable bodies supply the actual renderer argument parser and its startup caller.

| Original entry | Instruction bytes | Source |
| --- | ---: | --- |
| `1005EF2F` | 153 | `ogl_arguments_initialize.cpp` |
| `1005EFC8` | 436 | `ogl_arguments_parse.cpp` |

The startup caller retains the codepage guard, native module-name request, two parser calls, allocation, and fatal error 8.
The allocation retains unsigned 32-bit addition and multiplication.
The second parser call receives the character area after the counted pointer slots.
The caller stores the actual argument vector and the count without its final null slot.

The parser treats the program name separately from later arguments.
Later arguments retain space and tab separation, quote state, doubled quotes, and odd or even backslash runs.
The parser reads lead-byte flags from the existing full 257-byte codepage table.
It does not use a host command-line parser.

The quoted program-name path has an original discrepancy.
In count-only mode, a lead byte increases the byte count twice without the extra input advance.
The copy mode advances past both bytes.
The recovered source preserves this difference.

Five complete data owners supply 276 bytes of original zero-filled storage.
They cover the argument count at `1017A994`, vector at `1017A998`, program-name pointer at `1017A9B0`, and command-line pointer at `10194504`.
The module-name buffer at `1017AA48` has 260 bytes, from the actual `GetModuleFileNameA` size argument.
These owners do not add an automatic startup initializer.

Private evidence is in `.local/graphics/arguments-startup`.
`CheckArguments.ps1` checks all 589 original instruction bytes, complete owner extents, original data bytes, native SDK identity, and canonical dependencies.
It also checks all six original call sites and unique current archive owners.
The source does not claim byte-identical compiler output.
Current Debug and Release object and archive checks pass.

The focused Debug fixture checks 20 literal cases in count-only and copy modes.
It covers empty input, quotes, whitespace, backslashes, multibyte trails, pointer slots, counts, and adjacent bytes.
The fixture restores the codepage table after the check.
The native initializer, heap graph, fatal path, original executable, and original DLL remain unrun.

## Native CRT attach and detach

Five readable bodies supply the renderer CRT dispatcher and two startup initializers.

| Original entry | Instruction bytes | Source |
| --- | ---: | --- |
| `1005A444` | 217 | `ogl_crt_dispatcher.cpp` |
| `1005992B` | 45 | `ogl_crt_dispatcher.cpp` |
| `1005997A` | 15 | `ogl_crt_dispatcher.cpp` |
| `100595E5` | 47 | `ogl_crt_initializers.cpp` |
| `10059A96` | 168 | `ogl_crt_initializers.cpp` |

The dispatcher retains the three-argument Win32 ABI and the original `RET 0C` cleanup.
The decompiler omitted the unused third argument.
Process attach retains version reads, heap and thread startup, native command-line retrieval, descriptors, arguments, environment, and callback order.
Process detach retains the signed attach-count guard, callback guard, descriptor release, thread release, and heap release.
Thread detach passes a null pointer to the actual thread-state release function.
Other reasons return success without these operations.

Five DWORD owners supply 20 bytes of original zero-filled storage.
They cover OS build, combined version, major version, minor version, and the process attach count.
The source retains the separate byte read of the original minor version.
Attach-count changes retain 32-bit wrap.

The exit-list initializer allocates 128 bytes through the actual renderer allocator.
Its failure branch retains fatal error 24 and the subsequent pointer reload.
The stream initializer retains the signed count rules, 512-slot default, 20-slot fallback, and fatal error 26.
It binds all 20 existing static streams and checks the first three native descriptor handles.
No host CRT initializer replaces these functions.

The complete initializer intervals contain 190 slots at `1006A000` and four slots at `1006A2FC`.
The first slot of each interval is null.
The FP callback at `100724A8` points to the actual native setup function at `100594FC`.
Both initializer tables remain explicit unresolved boundaries.
The next section supplies the actual FP callback and its startup dependencies.
The source does not define clipped tables or substitute callbacks.

Private evidence is in `.local/graphics/crt-dispatcher`.
`CheckDispatcher.ps1` checks all 492 original instruction bytes, the complete startup call sequence, native SDK targets, and five data owners.
It checks the full original table spans and all 193 executable callback targets.
Current object and archive checks also cover the original ABI and canonical dependency owners.
The compiled-order check rejects an exit-guard read before the detach-count store.
No native startup, shutdown, heap, thread, stream, or FP callback graph ran.

## Native FP startup and control word

Ten original bodies supply the actual FP startup callback, formatter bindings, processor probe, and control-word operations.

| Original entry | Instruction bytes | Recovered operation |
| --- | ---: | --- |
| `100594FC` | 23 | FP startup callback |
| `10059514` | 56 | Six formatter pointer writes |
| `1005A63D` | 41 | Native processor feature request, with the original divide-probe fallback |
| `1005A5ED` | 18 | Initial precision selection |
| `1005A5FF` | 62 | Historical x87 divide probe |
| `1005F6E9` | 22 | Control-mask filter |
| `1005F6B4` | 53 | Native control-word update |
| `1005F6FF` | 146 | Native word to runtime flags |
| `1005F791` | 137 | Runtime flags to native word |
| `10060355` | 9 | Actual missing-FP fatal handler |

The startup callback binds the six real formatter pointers before the processor feature request.
It stores the native return value, selects precision, and clears pending x87 exceptions in that order.
The native request retains `GetModuleHandleA`, `GetProcAddress`, and the stdcall feature call with argument zero.
The fallback remains the original FDIV probe, not a host CPU model or a fixed result.

The control-mask filter removes bit `0x80000` before the native control update.
Its original body has two cdecl arguments, not the decompiler's inferred `this` argument.
The native kernel retains waiting `FSTCW`, both original conversion helpers, the original mask operation, and `FLDCW` through the argument slot.
The two conversion helpers use readable integer bitfields.
They preserve all exception masks, rounding modes, precision encodings, infinity control, and ignored bits.
Reserved precision encodings retain the original results.

Thirteen data owners supply 91 original bytes.
They include the startup callback pointer, six formatter pointers, one result DWORD, three exact doubles, and two complete native API strings.

The six formatter pointers initially refer to the actual fatal handler at `10060355`.
The binder preserves all six writes in native order.
The next formatter section supplies all five actual callback targets.
The source does not replace them with host formatting or dummy functions.
The complete 190-slot and four-slot initializer tables also remain unresolved.

Private evidence is in `.local/graphics/fp-startup`.
`CheckFpStartup.ps1` checks all 567 original instruction bytes and all native and direct call targets.
It checks 115 exact x87 instruction bytes after five canonical relocations.
Data checks cover full literal bytes, native PE relocations, current COFF relocations, permissions, and unique archive owners.
The original FP callback now binds to the recovered startup body.
No automatic host initializer runs this callback.

The focused mapper fixture checks all 65,536 input words and all 2,048 combinations of relevant runtime flags.
Each case also checks ignored bits.
The fixture uses integer operations only.
Native startup, the processor probe, FDIV probe, control-word update, fatal handler, and formatter graph remain unrun.

## Native floating formatter providers

Eighteen original bodies supply all five callbacks that the native FP binder installs.
They also supply the actual formatter, digit, parse-wrapper, and locale dependencies of those callbacks.

| Original entries | Bodies | Instruction bytes | Source |
| --- | ---: | ---: | --- |
| `1005AA16`, `1005A726`, `1005A666`, `1005A70E` | 4 | 257 | `ogl_float_callbacks.cpp` |
| `1005A6C0` | 1 | 78 | `ogl_float_trim.cpp` |
| `1005A764`, `1005A887`, `1005A983`, `1005A7C5`, `1005A8DC` | 5 | 690 | `ogl_float_format.cpp` |
| `1005AA67`, `1005FD40`, `1005FDB7` | 3 | 248 | `ogl_float_digits.cpp` |
| `1005FCE6`, `1005FD13`, `1005FCBA`, `1005FCD0` | 4 | 134 | `ogl_float_parse.cpp` |
| `1005F81A` | 1 | 111 | `ogl_float_lower.cpp` |

All 1,518 renderer instruction bytes match the corresponding native RTS bodies after explicit code and data address mapping.
The check covers all 667 instructions, complete bodies, branch offsets, native API slots, and direct call targets in both original images.
The source reuses the readable RTS algorithms only after that comparison.
Each renderer entry has its own compiled body and renderer data owners.
No renderer function calls an RTS provider as a substitute.

The callbacks retain exponential, fixed, and general format selection, decimal insertion, zero trimming, numeric assignment, and the original sign predicate.
The general formatter retains its pre-round and post-round decimal positions.
The exponential renderer retains the original three-digit exponent template and signed precision operations.
All buffer insertions and digit shifts call the already recovered renderer move function at `10060020`.
They do not call host formatting, parsing, memory, or locale functions as replacements.

The formatter retains the original x87 double load and store before digit conversion.
Packed extended arguments contain ten initialized bytes in twelve stack bytes.
The parser wrappers retain partially uninitialized twelve-byte outputs and native status returns.
The float assignment branch retains its original argument-slot output storage.
The locale wrapper retains signed character checks, actual reader counters, lock 19, native interlocked calls, and the canonical renderer lowercase function.

Five complete data owners supply 66 bytes.
The decimal DWORD at `10072BB0`, zero double at `10067440`, and six-byte exponent template at `10067448` supply 18 bytes.
Two complete six-DWORD conversion descriptors at `10072EC8` and `10072EE0` supply 48 bytes.
The native consumer at `1005FB4E` reads all six fields of each descriptor.
Its complete 364-byte original body proves that layout.

The first descriptor replaces the two earlier scalar owners at `10072EC8` and `10072ECC`.
The runtime error reporter now reads fields zero and one through the complete descriptor owner.
Those reads remain volatile DWORD loads with relocation addends zero and four.
The original invalid-message-pointer branch remains unchanged.
This change adds 58 new data bytes after subtraction of the earlier eight bytes.
No two owners represent the same original storage.

The next section supplies the four real numeric backends at `1005FE13`, `10063624`, `100626CA`, and `1005FB4E`.
They cover binary extension, decimal digit conversion, extended parsing, and binary packing.
The source does not replace them with host converters.
Both complete initializer tables also remain unresolved.

Private evidence is in `.local/graphics/float-providers`.
`CheckOriginal.ps1` checks both native images and the complete descriptor consumer.
`CheckCurrent.ps1` checks current cdecl contracts, actual renderer dependencies, complete data bytes, unique archive owners, and the reporter's field views.
The earlier FP and runtime-error checks now use the recovered callback bodies and the complete descriptor owner.

The focused fixture checks twelve literal zero-trim cases with complete 48-byte expected buffers.
It also checks guard bytes, exponent text, custom decimal bytes, and unchanged decimal storage.
The fixture restores the decimal DWORD after the check.
Only the closed trim helper runs with ordinary buffers.
That checkpoint did not run the full formatter, numeric, locale, assignment, or FP graphs.
The next section adds the actual numeric providers and an unrun integration fixture.

## Complete native numeric backend graph

Eighteen readable renderer bodies close all four numeric dependencies of the recovered formatter providers.
The graphics total is 489 unique bodies: 238 renderer bodies and 251 main-image bodies.

| Source | Bodies | Original entries | Instruction bytes |
| --- | ---: | --- | ---: |
| `ogl_numeric_binary.cpp` | 2 | `1005FE13`, `1005FB4E` | 546 |
| `ogl_numeric_words.cpp` | 8 | `1005F954`, `1005F99D`, `1005F9F3`, `1005FA7F`, `1005FA9A`, `1005FAA6`, `1005FAC1`, `10063483` | 539 |
| `ogl_numeric_decimal_words.cpp` | 4 | `100634A4`, `10063502`, `10063530`, `1006355D` | 384 |
| `ogl_numeric_scale.cpp` | 2 | `10063D42`, `10063F62` | 668 |
| `ogl_numeric_digits.cpp` | 1 | `10063624` | 659 |
| `ogl_numeric_parse.cpp` | 1 | `100626CA` | 1,185 |

The complete native graph contains 3,981 instruction bytes and 1,505 instructions.
All instructions match the corresponding native RTS bodies after explicit address mapping.
The source uses those checked readable algorithms with separate renderer bodies, constants, tables, and canonical dependencies.
No renderer entry redirects to an RTS or main-image numeric provider.
No host formatter, parser, power function, or binary converter replaces a native operation.

The binary extension retains the original narrow reads, store order, subnormal normalization, and negative-zero collapse.
Binary packing uses the existing complete renderer conversion descriptors.
It retains midpoint rules, wrapped shifts, status values, infinity results, and the original high-DWORD-first double store.
The shared word helpers retain both high-first binary order and low-first decimal order where each original caller requires them.

The decimal parser retains all twelve native states, rollback positions, exponent rules, partial scratch data, and output-store order.
Its original 48-byte dispatch table contains twelve complete targets, checked separately from the instruction-byte count.
The C++ switch supplies every state without a clipped handwritten dispatch table.
The digit converter retains the packed ten-byte input within its twelve-byte argument slot and the complete 28-byte output record.
Original unchecked precision and zero-normalization helper paths remain unchanged.

The multiplier retains five upper convolution diagonals, carry propagation, sticky bits, rounding, and overflow or underflow stores.
The scaler retains native factor adjustment at offset two and its signed base-eight exponent steps.
Its two complete tables contain 29 twelve-byte records each, at `10075340` and `100754A0`.
Four seven-record groups and the final 4096 record cover every factor selected by actual native callers.

The parser limits its scale argument to the range from -5200 through 5200 before the scaler call.
The finite digit-conversion estimate ranges from -4932 through 4933.
Both bounds retain the original expressions and guards.
Every one of the 29 records is reachable within these caller bounds.
The source does not add a new direct-call bound or infer a larger table from neighboring bytes.

Six data owners supply 722 original bytes.
The two power tables supply 696 bytes, with exact native rounded records rather than host powers.
Four complete diagnostic literals at `10067A10`, `10067A18`, `10067A20`, and `10067A28` supply 26 bytes, including their terminators.
The existing decimal byte, character table, and conversion descriptors keep their canonical owners.
No automatic numeric initializer or duplicate descriptor storage appears.

Private evidence is in `.local/graphics/numeric-backends`.
`CheckOriginal.ps1` checks both native images, all code and data mappings, both caller bounds, and all twelve parser dispatch targets.
`CheckCurrent.ps1` checks packed and scalar cdecl contracts, complete current data, canonical renderer calls, and unique archive owners.
Each direct C++ dependency of the new numeric objects has a genuine source owner in the current archive.
The earlier formatter-provider check now requires all four actual backend owners.

One private integration fixture calls the actual formatter and assignment providers with literal numeric bit patterns and text.
It covers nine format cases, seven double assignments, and one single assignment, with guarded output storage.
The fixture preserves the complete x87 state and does not change locale, TLS, callbacks, or the decimal DWORD.
It uses the existing native character state instead of a replacement provider.
The fixture did not run. Its transitive TLS graph still needs the complete native exception-action table at `100750B0`.
The fixture stays in `.local/graphics/numeric-backends` and has no public declaration or build registration.
The TLS initializer stores this table address. The TLS release body compares this address before it frees a private table.
These two consumers do not prove the complete table extent. No placeholder table supplies this dependency.
The native name comparator forms address `1017AB94`, then reads the DWORD at offset eight, which is the canonical `1017AB9C` field.
MSVC discards negative symbol displacements. Two LEA instructions now form the same address from the canonical DWORD without changes to flags.
The current comparator adds three instruction bytes. The proof checks this address calculation and every remaining native byte and relocation.
It needs no separate byte owner at `1017AB94`. The body and data counts do not change.
Native startup, heap, and locale-service graphs remain unrun.
Both complete CRT initializer tables and the remaining renderer interfaces still need recovery.

## Native DLL entry and renderer detach

Two readable bodies add 252 native instruction bytes to the actual DLL lifecycle graph.
The graphics total is 491 unique bodies: 240 renderer bodies and 251 main-image bodies.

| Native entry | Bytes | Source entry |
| --- | ---: | --- |
| `1005A51D` | 157 | `enter_ogl_dll_1005a51d` |
| `10011E90` | 95 | `dispatch_ogl_renderer_dll_10011e90` |

The PE header identifies `1005A51D` as the original DLL entry point.
Both bodies end with `RET 0C`, which proves their three-argument stdcall stack cleanup.
The source retains all three arguments, including the reserved pointer, and the full integer return value.

Attach calls the optional hook before the canonical CRT dispatcher, then calls the renderer handler.
A failed renderer process attach calls the CRT dispatcher with process detach before the entry returns failure.
Detach calls the renderer handler before the CRT dispatcher. The final hook runs only when both results remain nonzero.
The initial process-detach guard checks the canonical attach count for zero, not for a negative value.
Other reason values retain the original renderer-handler path.

The renderer handler acts only on process detach with a nonnull canonical renderer pointer.
It clears the current OpenGL context, reloads that pointer, and reads the actual byte at offset `7C`.
That byte selects the native display-settings restore call.
It reloads the renderer pointer again, calls the canonical destructor, frees the captured allocation, and clears the canonical pointer.
These reloads remain volatile pointer reads. The source adds no null guard after the context call that the native body does not contain.

One complete four-byte owner supplies the actual optional hook at `10194508`.
Its native field is writable loader-zero storage. Its type is a three-argument stdcall callback with a full integer result.
No automatic initializer, replacement callback, or duplicate renderer-state owner supplies this graph.

Private evidence is in `.local/graphics/dll-entry`.
`CheckEntry.ps1` checks complete native Ghidra and LLVM spans, call order, rollback anchors, native field widths, and both stdcall contracts.
It also checks current canonical dependencies, SDK signatures, complete hook storage, freshness, and unique archive owners.
The readable C++ bodies do not claim byte identity with the native compiler output.
The complete current disassembly remains private evidence for each build configuration.
Release inlines the actual renderer handler into the entry body and removes the unreachable rollback after its constant success result.
The source retains that original rollback path. The proof accepts the compiler change and checks the actual pointer reads and cleanup order.

The action-table audit remains in `.local/graphics/numeric-backends`.
Its whole-PE scan finds only the two existing references to `100750B0` and does not prove a table extent.
That table and both complete CRT initializer tables remain unresolved. No lifecycle graph, formatter fixture, or original binary ran.

## Native immediate-mode renderer interface

Thirteen complete methods add 1,195 native instruction bytes and 421 instructions to the renderer interface graph.
The graphics total is 504 unique bodies: 253 renderer bodies and 251 main-image bodies.

| Native entries | Source | Bodies | Bytes |
| --- | --- | ---: | ---: |
| `10012BC0`, `10012F60`, `100132D0`, `10013330` | `ogl_immediate_clear.cpp` | 4 | 434 |
| `10012F80`, `10013000`, `10013070`, `100130E0`, `10013140`, `100131A0`, `100131E0`, `10013200`, `10013240` | `ogl_immediate_lines.cpp` | 9 | 761 |

The native interface references identify these actual clear, color, line, vertex-submission, quad, and rectangle methods.
Those references do not establish a complete vtable extent. No clipped vtable or new vtable owner supplies these methods.
The current methods call the actual OpenGL SDK functions without replacement providers.

The clear method retains the two buffer-selection bits and the native scissor disable, clear, and enable order.
Its small x87 block retains all four integer loads, multiplications, and single-precision stores in their original order.
The depth conversion also uses the original x87 single-to-double load and store.
These operations use the native x87 control word, not an assumed SSE rounding mode.
The color methods retain the native BGRA-to-RGBA byte order.

The input record contains three packed doubles at offsets zero, eight, and sixteen, with a complete 24-byte stride.
Two-dimensional methods also advance by 24 bytes and do not read the third component.
Indexed methods read one signed DWORD index per iteration, or use the sequential index when the index pointer is null.
Textured quads call the native texture-coordinate function before they read the matching position from the vertex buffer.
The same captured index selects both records. The texture record also retains the 24-byte stride.

Signed nonpositive counts suppress vertex reads without suppressing the native begin, end, or texture-state calls that surround a loop.
The split begin method retains closed-loop priority over connected-strip mode. The split end method consumes no stack arguments.
Integer lines retain their two endpoint calls. Filled rectangles retain four vertices and wrapped DWORD endpoint additions.
No method restores an assumed previous OpenGL state that the original method does not restore.

One complete read-only float owner at `100659A0` supplies the native bits `3B808081`.
The owner search found no existing canonical owner in graphics, physics, or core.
The native four-byte multiplication operands prove this scalar width. No surrounding constants or table bytes enter this owner.

Private evidence is in `.local/graphics/renderer-interface`.
`CheckOriginal.ps1` checks complete raw, Ghidra, and LLVM bodies, native interface references, SDK imports, and all call sequences.
Current Debug and Release checks cover the typed stack contracts, complete current disassembly, canonical SDK providers, scalar bytes, and unique archive owners.
They also check every current SDK call sequence, x87 operand widths, and the indexed texture-call-before-position-read sequence.
Release separates indexed and sequential loops. Its wider unaligned bit copies retain the same vertex components without floating conversions.
The readable C++ bodies do not claim byte identity with the native compiler output.
No OpenGL context, renderer method, replacement callback, or original binary ran for this batch.

## Native drawable binding and scissor interface

Fourteen complete bodies add 887 native instruction bytes and 281 instructions to the framebuffer and context graph.
The graphics total is 518 unique bodies: 267 renderer bodies and 251 main-image bodies.

| Source | Native entries | Bodies | Bytes |
| --- | --- | ---: | ---: |
| `ogl_context_refresh.cpp` | `10006910`, `100143B3` | 2 | 205 |
| `ogl_texture_unit_reset.cpp` | `10012950` | 1 | 220 |
| `ogl_framebuffer_bindings.cpp` | `10015760`, `10012CF0`, `10012D20`, `10012D40`, `10012D60`, `10012DD0`, `10012DF0`, `10012E00`, `10012E20`, `10012E90`, `10012F20` | 11 | 462 |

The binding method retains virtual reset dispatch at offset `180`, real drawable activation, and the native current-context comparison.
A failed activation or mismatched current context clears the bound drawable field. A null drawable retains the original successful unbind path.
The second context getter at `10015760` remains a distinct original provider, not an alias of `10012DF0`.
The scissor method retains virtual dispatch at offset `210`, through the canonical global renderer pointer.
Drawable dispatch retains the actual slot-zero call and its DWORD argument.
These calls do not create a vtable owner or substitute a fixed provider for a virtual target.

Drawable activation retains the old device context, requests a new one, and restores the old field if that request fails.
It retains the ignored pixel-format request, native context bind, old-context release, and success or failure paths.
The success path retains the native client-rectangle request and one-unit expansion of equal endpoints, with DWORD wrapping.
No larger drawable layout or allocation extent follows from these individual field accesses.

The error consumer at `100143B3` calls the real `glGetError` and returns a Boolean result.
Actual callers pass file, line, and flag arguments through cdecl. The native body ignores those three arguments.
It does not consume an argument from ECX, despite the earlier decompiler prototype.
Release inlines this actual consumer into drawable activation and removes its unused file, line, and flag arguments.
The separate public provider retains its complete cdecl contract. The proof checks the inlined SDK calls without a noinline constraint.
Three complete writable 66-byte path literals retain their native starts, terminators, bytes, and permissions, for 198 bytes.

Texture reset retains the cached unit count, callback conditions, field reloads, and reverse unit order.
The enum field read precedes the current-unit store. The second count check sees changes from the first callback.
Each unit retains the actual texture disable, zero texture bind, and client-array disable calls.
The single-unit path and final error-consumer call remain unchanged.

The capability producer at `1000A930` proves that these reset fields belong to the object at `10075D60`.
Its complete 235-byte body installs a vtable and initializes packed byte, DWORD, and callback members through offset `83`.
This audit does not prove the complete object extent. The producer and its containing storage remain unrecovered source boundaries.
One genuine unsized extern preserves the object base. No five-field fragment, guessed layout, default callbacks, or replacement storage defines it.

Viewport and scissor getters retain interleaved DWORD reads and output writes, including aliased outputs.
The scissor setter retains the native field-store order, callback boundary, coordinate reads, wrapped arithmetic, and SDK calls.
These methods use no floating conversion or x87 arithmetic.

Private evidence is in `.local/graphics/framebuffer-interface`.
The static checks cover full native raw, Ghidra, and LLVM spans, SDK and virtual operands, callback order, and the complete path literals.
Current Debug and Release checks cover complete body disassembly, typed stack contracts, native SDK arguments, canonical dependencies, and archive ownership.
The capability object and complete native vtables remain explicit unresolved dependencies.
No native device context, callback, framebuffer method, replacement object, fixture, or original binary ran for this batch.

## Drawable allocation and lifecycle

Ten complete bodies add 1,303 native instruction bytes and 465 instructions to the context lifecycle graph.
The graphics total is 528 unique bodies: 277 renderer bodies and 251 main-image bodies.

| Source | Native addresses | Bodies | Native bytes |
| --- | --- | ---: | ---: |
| `ogl_drawable_lifetime.cpp` | `10006690`, `10006830`, `10006860`, `10006AD0`, `10006B70` | 5 | 773 |
| `ogl_drawable_registry.cpp` | `100069C0`, `10006C00` | 2 | 430 |
| `ogl_drawable_texture_teardown.cpp` | `10007030`, `100138A0`, `10013AF0` | 3 | 100 |

The factory at `10006B70` requests exactly 40 bytes from the canonical native allocator.
This allocation proves the complete storage extent of each drawable, not a new global data owner.
The constructor retains the two complete 40-byte pixel-format descriptors and the native byte, word, and DWORD accesses.
The color-field request reads a DWORD at descriptor offset nine, then masks its low byte.
A three-MOV block preserves this load width. MSVC otherwise narrows the masked volatile C++ read to one byte.
The flag rejection examines bit `80` of the first flag byte. It does not replace this condition with another pixel-format policy.
The constructor does not clear the context handle or rectangle on failure.
The destructor captures the context handle before its table store, then calls the real context deletion and device-context release functions without handle guards.

The actual drawable slot zero at `100656FC` targets the window-rebind method at `10006860`, not a destructor.
The rebind method releases the old device context before its field updates and retains the native pixel-format reloads.
Its final success condition requires `SetPixelFormat` to return exactly one.
The actual table remains a genuine unsized unresolved dependency. No inferred table extent or substitute callback defines it.

Registration retains both virtual bind calls, four actual initialization calls, the shared-context call, and the original vector allocation paths.
The vector count, capacity, growth, and pointer retain their packed DWORD offsets and native reloads.
An allocation failure returns without an append. The factory still calls the actual capability probe after registration returns.
The first-context initializers at `10006F80`, `10013760`, `100138C0`, and `100133B0` remain explicit typed unresolved providers.
The capability probe at `1000AA40` receives the genuine object base in ECX and no stack arguments.
Neither this probe nor complete capability storage receives a substitute implementation.

Removal retains the original search behavior, including the missing not-found guard, wrapped pointer arithmetic, element shifts, and count decrement.
The last-context path releases the white, noise, and alpha textures in that order.
The white-texture path retains the real resource subobject at offset eight and its virtual release call before `glDeleteTextures`.
The source does not supply a resource object or fake vtable for that call.

Private evidence is in `.local/graphics/context-lifetime`.
The original check covers all raw instruction bytes, Ghidra and LLVM bounds, native call operands, SDK import names, and stack cleanup.
Current Debug and Release checks cover complete function spans, all ten typed ABIs, SDK calls, ordered operands, relocation bases, and unique archive owners.
Release retains valid destructor inlining and merged failure exits. The source adds no noinline constraint.
Debug contains 1,338 current instructions. Release contains 480 current instructions, including compiler instrumentation and alignment instructions within function spans.
No context lifecycle, callback, SDK operation, fixture, or original binary ran for this batch.

## First-context initialization and capability probe

Thirteen complete bodies add 4,188 native instruction bytes and 1,270 LLVM instructions to the lifecycle dependency graph.
The graphics total is 541 unique bodies: 290 renderer bodies and 251 main-image bodies.

| Source | Native addresses | Bodies | Native bytes |
| --- | --- | ---: | ---: |
| `ogl_first_context_textures.cpp` | `10006F80`, `10013760`, `100138C0` | 3 | 1,034 |
| `ogl_first_context_state.cpp` | `100133B0` | 1 | 553 |
| `ogl_capability_probe.cpp` | `1000AA40` | 1 | 1,957 |
| `ogl_multitexture_probe.cpp` | `1000B1F0` | 1 | 213 |
| `ogl_extension_tokens.cpp` | `1000B2D0`, `10059DF0` | 2 | 173 |
| `ogl_first_context_math.cpp` | `10059400`, `10059440`, `10059470`, `10059614`, `100594F0` | 5 | 258 |

These bodies define the five actual initialization providers from the drawable lifecycle batch.
They do not make the context graph linkable. Genuine native storage and tables still have unresolved extents.
The alpha image at `1006A4D0`, texture-name storage at `1016D9D0`, and capability object at `10075D60` remain unsized external views.
The empty-string view at `10075DE4` remains unowned. The later white-resource batch supplies four complete resource tables.
No replacement image, default capability object, clipped table, or fake callback defines these boundaries.

The data source contains 71 complete writable text literals, for 1,756 bytes, and eight complete readonly doubles, for 64 bytes.
Each literal retains its actual start, terminating zero, byte sequence, and native writable permission.
Each double retains all eight native bytes and readonly permission. The source adds no overlapping canonical data owner.
The random-number bodies reuse the canonical two-seed owner at `1017A970`.
The extension helpers reuse the canonical native prefix comparison and substring providers.

The texture initializers retain the real OpenGL argument order, native field widths, allocation paths, and failure-path leaks.
The noise loop retains the native normal distribution, x87 multiplication by `255.9900054931640625`, and actual truncation kernel.
The white-texture initializer proves its complete 189-byte heap allocation, including the last byte at offset `BC`.
It retains every actual table installation, the canonical pool initializer, texture-name search, and native missing-slot behavior.
This allocation evidence does not define any of its unresolved tables or texture-name storage.

The state initializer retains both virtual calls, native rectangle reads and writes, wrapped integer arithmetic, and actual SDK calls.
Its x87 ratio comparison uses the exact native threshold `1.34`, not an inferred four-thirds ratio.
The alpha comparison uses native enum `206`, and the float argument retains raw bits `3B810204`.
Integer coordinates convert exactly to the four double arguments of the actual GLU entry.

The extension matcher returns its Boolean result in AL and removes eight stack bytes.
Its delimiter helper retains the complete 256-bit byte-membership operation without a host string substitute.
The multitexture loader retains reverse unit order, real callback reloads, SDK calls, and error-consumer paths.
The capability probe retains packed byte and DWORD fields, short-circuit extension checks, and the full 4,096-byte ATI query buffer.
It retains the actual extension-string and bump-query callback contracts. It does not fabricate a GL context or callback provider.

The random kernels retain native x87 precision, rejection order, and EDX preservation across their internal calls.
The truncation kernel retains the saved control word, both waits, signed 64-bit result, and restored control word.
Ghidra combines the first wait and control-word store. LLVM decodes them as two instructions, with identical raw bytes.
Three zero-displacement stack operands shorten the current normal kernel by three bytes without a source encoding constraint.
The current GLU entry uses a five-byte SDK tail call instead of the original six-byte import-pointer tail call.
Both entries use the real `gluOrtho2D` provider and the same four-double stdcall contract.
Release inlines the real delimiter helper into the extension matcher and moves cold capability loader blocks without changing their execution order.
The compiler emits `__chkstk` for the real query buffer, plus Debug stack checks and local instrumentation.
These compiler instructions do not add recovered native bodies or replace a capability provider with a stub.

Private evidence is in `.local/graphics/first-context-initialize`.
The original check covers all instruction bytes, Ghidra and LLVM bounds, exact stack cleanup, complete literals, and mathematical data.
Current Debug and Release checks pass for 2,921 and 1,302 instructions, respectively.
They cover all thirteen typed ABIs, full function spans, actual SDK and callback occurrences, source freshness, and unique archive ownership.
All 82 mathematical-kernel instructions receive complete native/current operand, canonical-address, and branch-target comparisons.
The checks cover the full extents, permissions, and bytes of all 79 data owners, for 1,820 bytes.
The SDK audit corrected the alpha enum to `GL_GEQUAL` and the texture-generation names to `GL_TEXTURE_GEN_S` and `GL_TEXTURE_GEN_T`.
No initializer, random kernel, extension callback, GL operation, fake context, fixture, or original binary ran for this batch.

## White-resource tables and destruction

Twenty-one complete renderer bodies add 878 native instruction bytes and 264 instructions to the white-resource dependency graph.
The separate canonical-owner correction removes one repeated body and one repeated native byte.
The graphics total is 561 unique bodies: 310 renderer bodies and 251 main-image bodies.

| Source | Native addresses | Bodies | Native bytes |
| --- | --- | ---: | ---: |
| `ogl_white_resource_values.cpp` | `10015940`, `100159A0`, `10016CE0`, `10015E00`, `10015E10`, `10015E20`, `10015950`, `10015960`, `10015970`, `10015990`, `10005C10`, `10036650`, `10036660`, `10036670`, `10036680` | 15 | 105 |
| `ogl_white_resource_lifetime.cpp` | `10036450`, `100159B0` | 2 | 531 |
| `ogl_white_resource_cache.cpp` | `100369F0`, `10037030`, `10011CC0`, `10057DCE` | 4 | 242 |

Four complete readonly tables contain 38 actual targets, for 152 bytes.
Their native extents are `10065E50..10065E78`, `10065E78..10065E7C`, `10065E88..10065ECC`, and `10065ECC..10065EF4`.
Each endpoint is an independently installed table base. The final endpoint has an existing canonical destructor-table owner.
All targets use actual recovered providers, including the original zero-return methods and pure virtual boundary.
The table at `10065E7C` remains unsized and unowned. Its two known targets and following zero gap do not prove a complete extent.
The class-name getter uses the complete writable 16-byte `CompiledTexture` literal at `10070F54`.
No other data owner defines the cache, texture-name storage, or accounting view.

The destructor captures the borrowed-texture flag before its four table stores.
The borrowed path clears the recorded texture slot, resets the index, and restores the two actual base tables without a GL deletion.
The owned path retains both native cache searches, key copies, iterator results, node removals, and key disposals.
It captures the first allocation pointer before the accounting store, then frees the three allocations in native order.
After `glDeleteTextures`, it reloads the texture index before it clears the actual slot.
The deleting destructor calls the full destructor before the native flag and null checks.

Cache removal retains the actual successor search and count update before the tree operation.
It captures the first allocator-guard byte before the three node-link clears and reloads that guard after key disposal.
Both actual exit-registration paths remain present. The source adds no guard storage, replacement allocator, or host tree.
The renderer thunk at `10057DCE` imports `RBNodeBase::Remove` with the real thiscall argument contract.
The export resolves to ordinal 102 at `rts.dll` address `10012AF0`, whose complete 249-byte body already has a canonical provider.
The renderer uses `nr2003::menus::ResourceNodeBase::remove_005cfe04`, not a copied tree implementation or a new import definition.
Static assertions retain the shared 16-byte node prefix and its four field offsets.
This reuse adds no RTS body count.

The four original constant-return methods remove exactly seven or eight uninterpreted stack words.
The reference adapters retain the native `2C` and eight-byte pointer adjustments.
The release adapter always clears AL after it calls the canonical object release.
The byte flag method retains its captured AL result and conditional byte store.
No method or table target is a replacement stub.

The one-byte body at `10057A30` previously had two source owners.
The older owner was `ogl_shared_exit_callback_10057a30` in `ogl_texture_allocator_provider.cpp`.
The later duplicate was `ogl_empty_10057a30` in `ogl_compiled_state_values.cpp`.
Both had the same native `RET` and cdecl contract. Both previous body totals included this address.
The source retains the older provider and removes the later body and declaration, without an alias or wrapper.
The retained body now resides unchanged in `ogl_shared_exit_callback.cpp`, so its callers do not pull the unresolved allocator/TLS graph.
All actual callers, tables, and private proofs use the one canonical provider.
The old unresolved texture-binding name for `100133B0` now directly names the actual draw-state provider, without a second function.

Private evidence is in `.local/graphics/white-resource-lifetime`.
The original check covers all native raw bytes, Ghidra and LLVM extents, table targets and boundaries, literal permissions, and stack contracts.
It also covers the real RTS export identity and all 249 original bytes, without a second RTS recovery claim.
Current Debug and Release checks pass for 932 and 303 instructions, respectively.
They cover complete raw spans, typed ABIs, stack cleanup, provider order, all 38 table relocations, data permissions, and 27 unique archive owners.
The Debug check covers every ordered field-access width and offset through the actual address helpers.
The Release check covers the borrowed flag, table stores, allocation reloads, GL arguments, texture-index reload, and both allocator-guard paths.
The related locale, compiled-state, texture-binding, and first-context checks also pass in both configurations.
No destructor, cache removal, native callback, GL operation, replacement object, or original binary ran for this batch.

## Texture construction and population

Three complete renderer bodies add 1,035 native bytes and 371 instructions.
The graphics total is 564 unique bodies: 313 renderer bodies and 251 main-image bodies.

| Source | Native address | Native bytes |
| --- | --- | ---: |
| `ogl_texture_construct.cpp` | `10036CD0` | 189 |
| `ogl_texture_populate.cpp` | `10034610` | 428 |
| `ogl_texture_alpha.cpp` | `10001650` | 418 |

The constructor retains every native DWORD and BYTE store in order, including the seven actual table references.
It leaves the native gaps unchanged. It does not clear an assumed object extent.
The table at `10065E7C` remains unsized and unowned.

Population first calls the actual renderer method at slot `104` with the thiscall contract and reads its AL result.
A false result replaces only the low argument byte with one.
The three name paths retain their allocation checks, source-pointer reloads, byte copies, and partial-allocation failure behavior.
The bounded source loop preserves the original 32-bit string-length arithmetic.
Population retains the descriptor load order and all byte-flag reads and stores.
The binary flag receives the actual source override after the format dispatch.
The renderer-dirty store reloads the renderer pointer. The upload call retains the full flag DWORD and its native condition.

The alpha scanner retains the native byte and word widths, output alias order, row-height reloads, and initial width capture.
The four-bit alpha path reads one byte and duplicates its high nibble.
The compressed path compares unsigned endpoint words and advances eight bytes per four-column block.
The one-bit alpha path retains the sign-bit result. Its unreachable partial-alpha assignment has no replacement side effect.

This batch adds no data owner or imported substitute.
The source switch uses all actual format outcomes. Its generated dispatch data belongs to the compiler, not a new recovered table.
The next section covers the actual upload provider at `100347E0`.
The renderer interface, allocator state, and texture-cache storage remain their existing canonical views.

Private evidence is in `.local/graphics/texture-create`.
The original check covers all 1,035 raw bytes, Ghidra and LLVM bounds, exact stack cleanup, and all native dispatch targets and selectors.
Current Debug and Release checks pass for 731 and 320 instructions, respectively.
They cover all current text bytes, typed ABIs, callback and provider order, native-width operands, and three unique archive owners.
Both checks prove all fifteen bounded format outcomes through their actual generated dispatch data.
The Debug runtime-check metadata and compiler dispatch data are separate from the executable instruction counts.
No texture allocation, scanner fixture, renderer callback, upload path, GL context, or original binary ran for this batch.

## Texture upload and accounting

Seven complete renderer bodies add 3,691 native bytes and 1,128 instructions.
The graphics total is 571 unique bodies: 320 renderer bodies and 251 main-image bodies.

| Source | Native addresses | Bodies | Native bytes |
| --- | --- | ---: | ---: |
| `ogl_texture_upload_control.cpp` | `100347E0` | 1 | 944 |
| `ogl_texture_upload_format.cpp` | `10034EF0` | 1 | 367 |
| `ogl_texture_upload_probe.cpp` | `100350A0`, `10035180` | 2 | 562 |
| `ogl_texture_upload_names.cpp` | `10034D90` | 1 | 347 |
| `ogl_texture_upload_level.cpp` | `100352E0` | 1 | 816 |
| `ogl_texture_upload_accounting.cpp` | `10035CF0` | 1 | 655 |

The controller retains the actual renderer callback, captured flag bytes, unaligned source fields, dimension probes, and mip-level conditions.
Its x87 kernel retains the native load widths, extended precision, status mask, add-one step, truncator, and rejected-comparison stack cleanup.
The source retains signed shifts with the native masked count and unsigned wrap for integer arithmetic.
After texture deletion, the controller reloads the index before it clears the actual texture-name slot.

Format selection retains all fifteen bounded native format cases, capability-byte reads, output stores, and fallback mutations.
The source switch has compiler-generated dispatch data. This batch claims no original dispatch-table owner.
Both proxy probes retain their actual SDK arguments, retry conditions, error-report lines, and output-word reloads.
Name creation retains the native exhausted-index behavior. It adds no guard or replacement texture-name storage.
Filter setup retains the cached SDK pointers, word-width wrap flags, conditional capability reads, and x87 anisotropy comparison and reload.

Level upload retains the actual conversion calls, allocation failures, tiling calls, compressed driver callback, and cleanup order.
The native body captures the original surface pixels before conversion. The recovered body retains this pointer instead of silently replacing it.
The actual `release_surface` provider at `10001F50` releases converted surfaces. This batch adds no second release implementation.
Byte accounting retains the actual query enums and order, cached query pointer, signed final shift, and 32-bit wrap.
It captures the returned format before subsequent SDK calls. It reads query outputs after the complete native query sequence.

Nine complete data owners add 532 bytes in `ogl_texture_upload_data.cpp`.
Eight writable path literals contain 66 bytes each, including their terminators.
Their native addresses are `10072108`, `10072150`, `10072198`, `100721E0`, `10072228`, `10072270`, `100722B8`, and `10072300`.
The readonly float at `100653D0` contains the complete four-byte value `3F800000`.
Both actual x87 consumers read a DWORD. The distinct float at `100653D4` remains unowned.

The next section covers the converter at `10001420` and tiling providers at `10035610`, `10035900`, and `10035BF0`.
The source adds no capability object, filter-state extent, texture-name array, accounting storage, fake context, or driver callback.
The compressed path retains the genuine eight-argument stdcall driver boundary at capability offset four.
This batch does not make the native upload graph ready to link or run.

Private evidence is in `.local/graphics/texture-upload`.
The original check covers every raw instruction byte, Ghidra and LLVM bounds, native stack contracts, and all data bytes and permissions.
Current Debug and Release checks pass for 2,153 and 1,051 executable instructions, respectively.
They cover whole text spans, all seven typed ABIs, fourteen x87 instructions, exact canonical addends, and sixteen unique archive owners.
They also cover ordered field widths, real provider calls, cached SDK calls, and all fifteen generated format-dispatch identities.
Release folds the conversion call and creates a second controller upload-call site. The checks accept these valid compiler changes.
No original binary, upload, proxy probe, conversion fixture, fake GL context, or native runtime graph ran for this batch.

## Upload conversion and block decoding

Nine complete renderer bodies add 4,327 native bytes and 1,388 instructions.
The graphics total is 580 unique bodies: 329 renderer bodies and 251 main-image bodies.
This batch adds no data owner.

| Source | Native addresses | Bodies | Native bytes |
| --- | --- | ---: | ---: |
| `ogl_texture_convert_surface.cpp` | `10001420` | 1 | 188 |
| `ogl_texture_convert_tiles.cpp` | `10035610`, `10035900`, `10035BF0` | 3 | 1,651 |
| `ogl_texture_convert_colors.cpp` | `100039D0`, `10003B00`, `10003BA0` | 3 | 168 |
| `ogl_texture_convert_blocks.cpp` | `10008EA0`, `10009340` | 2 | 2,320 |

The converter reuses the actual `create_surface` provider at `10001250`.
It retains the dimension reloads, four-pixel coordinate steps, and eight-byte or sixteen-byte source-block steps.
The four upload conversion and tiling boundaries now have actual providers. They use no main-image redirects or host codec.

The RGBA tiler reloads the format for each pixel. The RGB tiler captures the format for each row.
Both retain their native width and height reloads, color reads, channel order, and horizontal repetition.
The alpha tiler captures its dimensions for the full call and retains its per-row source reads.
All three retain forward DWORD copies followed by residual BYTE copies.
The alpha repeat also retains DWORD stores followed by residual BYTE stores.
The source adds no guard for zero or negative row counts.

The actual color constructor writes BGRA bytes and returns its output pointer.
The color copy retains the first two read/store pairs, then captures both final bytes before their stores.
The ARGB4444 reader retains one unaligned WORD read and the native channel expansion.
These three native entry addresses previously had no source owner. Earlier pixel methods inline some of their behavior.

Both block decoders retain the native WORD read order for endpoints and selectors.
Endpoint expansion shifts the color bits without replication. Interpolation retains the native `0x5556` integer expression.
The first decoder retains its endpoint comparison, transparent palette entry, selector consumption, and clipped-row advance.
The alpha decoder reads each row's alpha WORD before its height check. It shifts alpha nibbles left without replication.
Both retain per-pixel width checks, actual color-copy providers, format dispatch, output widths, and 32-bit address wrap.
Small private C++ fragments share the identical pixel-write and row-copy code. They do not claim native function addresses.

Private evidence is in `.local/graphics/texture-convert`.
The original check covers every raw instruction byte, Ghidra and LLVM bounds, all native stack contracts, and 32 actual dispatch targets.
Algebraic checks cover the complete interpolation domain and all 65,536 ARGB4444 words. They do not execute original instructions.
Current Debug and Release checks pass for 1,346 and 1,053 body instructions, respectively.
The three shared C++ fragments contain another 416 Debug instructions and 280 Release instructions.
The checks cover complete object bytes, addresses, native ABIs, return widths, actual provider relocations, and nine unique archive owners.
Release inlines the row copies and block writes. The checks cover their REP widths, seven format outcomes, and ordered endpoint reads.
The existing upload and texture-creation checks also pass in both configurations.
The renderer, driver, allocator, and storage boundaries retain their existing owners and limits.
No original binary, decoder fixture, replacement allocator, fake GL context, or native upload graph ran for this batch.

## Texture-budget processing and mip eviction

Two complete renderer bodies add 1,222 native bytes and 378 instructions.
The graphics total is 582 unique bodies: 331 renderer bodies and 251 main-image bodies.

| Source | Native address | Native bytes |
| --- | --- | ---: |
| `ogl_texture_pressure.cpp` | `10035F80` | 430 |
| `ogl_texture_evict.cpp` | `10036130` | 792 |

The existing bind and lookup paths now have the actual texture-budget provider and its mip-eviction dependency.
The processor returns a full DWORD in EAX. Its declaration now states this result instead of `void`.
The existing callers ignore the result. No wrapper or second provider replaces the native entry.

The processor captures the budget once through the existing filter-state view at offset `30`.
It retains the renderer callback at slot `180`, both cache traversals, threshold writes, and eviction-result checks.
Sixteen x87 instructions retain the native order, DWORD operands, status-word decisions, and unordered comparisons.
The first traversal computes each texture priority before its mip-count branch. The second traversal first checks the mip count.

The eviction function retains the complete 532-byte local transfer layout.
The header occupies 20 bytes. Four 32-DWORD lanes start at offsets `14`, `94`, `114`, and `194`.
The source adds no mip-count guard, array clipping, replacement allocation, or host texture conversion.
Allocation failure retains the output-pointer reload and reverse cleanup of earlier allocations.
The native dimension queries, captured format, SDK pointer caching, texture-name reset, and upload order remain unchanged.
Compressed reads and uploads retain the actual three-argument and eight-argument stdcall callbacks at capability offsets eight and four.
Accounting retains its captured values, DWORD wrap, field-write order, base-size query, and final error-report result.

Three complete data owners add 74 bytes in `ogl_texture_pressure_data.cpp`.
Readonly floats at `100653D8` and `10066180` contain bits `38D1B717` and `41000000`.
Their twelve and eight native references all use four-byte floating-point reads.
The writable path at `10072348` contains 66 bytes, including its terminator. Ghidra identifies the same complete string extent.
The source adds no filter-state, capability, cache, texture-name, budget, or accounting storage owner.

Private evidence is in `.local/graphics/texture-pressure`.
The original check covers complete PE, Ghidra, and LLVM instruction spans, native return contracts, data bytes, references, and permissions.
Current shared Debug and Release checks pass for 941 and 427 decoded body instructions, respectively.
The checks cover complete object bytes, field widths and reload order, all sixteen x87 instructions, and all eleven SDK call occurrences.
They also cover typed provider calls, callback offsets, canonical relocation addends, five unique archive owners, and the corrected result declaration.
Debug includes compiler stack checks. Release retains code blocks after its shared return instruction.
The pixel-store SDK pointer has exactly two import reads. Its second read follows the transfer loop and excludes the empty-loop path.
The existing bind/key, upload, and conversion checks pass in both configurations.
No original binary, texture eviction, fake context, replacement callback, or runtime fixture ran for this batch.
The live renderer state remains unresolved. This batch does not make the full upload graph ready to link or run.

## Texture refresh and image loading

Eleven complete renderer bodies add 2,476 native bytes and 929 instructions.
The graphics total is 593 unique bodies: 342 renderer bodies and 251 main-image bodies.

| Source | Native addresses | Bodies | Native bytes |
| --- | --- | ---: | ---: |
| `ogl_texture_refresh.cpp` | `10034B90` | 1 | 400 |
| `ogl_image_load.cpp` | `100114E0`, `100115C0` | 2 | 709 |
| `ogl_image_paths.cpp` | `10010AB0`, `10010BC0` | 2 | 685 |
| `ogl_image_lifetime.cpp` | `1000CD10`, `10010510` | 2 | 290 |
| `ogl_image_cache.cpp` | `100313D0`, `10011C00` | 2 | 297 |
| `ogl_image_strings.cpp` | `10059E80`, `10059DB0` | 2 | 95 |

Texture refresh retains the complete 66-byte allocation, native field widths, reference decrement, directory changes, file-close order, and texture upload.
Success releases the image before file close. Failure restores the directory before image release.
The processor at `10035F80` remains the canonical texture-budget provider.

The loader retains the renderer acquisition callback at slot `F8` and its three stack arguments.
Its result uses the complete EAX value. The path-name call retains all three cdecl caller words, including the unused directory argument.
The stream reader clears eight DWORDs, reads two header bytes, then reads thirty bytes.
Its version check reads a DWORD and compares the low WORD.
Nine x87 instructions retain the callback result at slot `F0`, subtraction order, status-word branches, and header changes.
No double-precision spill replaces the native extended-precision value.
Surface allocation, reverse reads, skipped levels, and partial-release behavior use the existing canonical surface providers.

The path functions retain native byte reads, prefix and suffix comparisons, allocation sizes, and terminated copies.
The source adds no bounds check or allocation-failure copy guard that the native bodies lack.
The two CRT kernels retain all 95 native bytes, including REP scans, unsigned comparison results, and direction-flag restoration.
Small shared C++ fragments retain the actual terminated scans and copies. The suffix copy reuses the existing DWORD/BYTE copy fragment.
These fragments claim no additional native function addresses.

Image destruction retains the table rebind, two 256-byte key copies, cache lookup, cache erase, and allocation-release order.
The borrowed texture-view release uses its actual bool-result thiscall ABI before the image clears that pointer.
Cache search retains the native same-address key decisions. Search and erase return the caller's output pointer in EAX.
Cache erase reuses the actual node-removal bridge, shared exit callback, and callback registration provider.
It retains both guard reads and both conditional callback registrations.

Two complete writable literals add four bytes in `ogl_texture_refresh_data.cpp`.
Each literal at `10070D3C` and `10070D3E` contains a backslash and a NUL byte.
The literals remain distinct owners. Compiler alignment bytes are not native data owners.
The table at `10065830`, image cache at `10079E40`, and allocator guard at `1018F0F5` remain unowned views.
The float-zero view at `10065820` also remains unowned. Scalar reads do not establish its complete original object extent.
This batch adds no table or state storage.

Private evidence is in `.local/graphics/texture-refresh`.
The checks cover complete PE, Ghidra, and LLVM spans, native ABIs, all data bytes, and actual RTS import names.
Current shared Debug and Release checks pass for 1,863 and 1,119 body instructions, respectively.
Shared implementation fragments add 79 Debug instructions and 57 Release instructions.
The checks cover all field widths and reloads, nine ordered x87 operations, provider calls, callback arguments, and thirteen unique new archive owners.
They also establish unique existing surface, CRT-copy, tree-removal, and callback providers.
Release inlines the actual destructor into scalar deletion. The checks accept that complete provider sequence without a source wrapper.
The existing bind/key, budget-processing, and upload checks pass in both configurations.
No original binary, file-loading fixture, fake vtable, replacement file provider, or renderer runtime path ran for this batch.
The unresolved table and live state still prevent full renderer runtime closure.

## Image-cache startup and teardown

Six complete renderer bodies add 375 native bytes and 118 instructions.
The graphics total is 599 unique bodies: 348 renderer bodies and 251 main-image bodies.
This batch adds no data owner.

| Source | Native addresses | Bodies | Native bytes |
| --- | --- | ---: | ---: |
| `ogl_image_cache_startup.cpp` | `10010430`, `10010440`, `10010470` | 3 | 55 |
| `ogl_image_cache_teardown.cpp` | `10010480`, `10011CE0` | 2 | 279 |
| `ogl_image_cache_allocator.cpp` | `10011D70` | 1 | 41 |

The actual initializer pointer at `1006A0D0` targets `10010430`.
The complete ten-byte entry calls the reset provider, then jumps to callback registration. It retains both real dependencies and the tail return.
The source does not replace this entry with two ordinary calls.
Reset retains all five DWORD writes and the sentinel-parent pointer at cache offset eight.
Registration uses the actual cache destructor callback and preserves the registration result in EAX.
No initializer-table owner or shortened table replaces the unresolved original table.

The destructor reads the BYTE lifecycle guard at cache offset `14`, captures the root, then sets the captured guard bit.
It retains both child traversals, child-pointer clear order, allocator access, callback registration, root release, and final cache writes.
The recursive clear captures the right child before it clears the left pointer.
It reads the allocator guard before it clears the right pointer. It retains the second conditional guard read and callback registration.
Each node release precedes the cache-count reload and DWORD decrement.
The allocator accessor retains its guard check and returns the actual anchor at `1018EFE0` in EAX.

Cache storage, lifecycle-guard storage, allocator storage, and allocator-guard storage remain unowned views.
The observed reset writes do not establish the complete original cache extent.
The source adds no zero-filled cache, allocator replacement, guessed table, or new exit-list storage.

Private evidence is in `.local/graphics/image-cache-lifecycle`.
The original check covers every PE, Ghidra, and LLVM instruction byte and address, the actual initializer slot, and native cleanup widths.
Current shared Debug and Release checks pass for 319 and 112 body instructions, respectively.
They cover complete object spans, typed ABIs, exact entry relocations, provider calls, field widths, and guard reload order.
They also cover the allocator anchor and reset-pointer addends without new storage definitions.
The checks establish six unique body owners and three unique existing dependencies. The previous texture-refresh checks also pass in both configurations.
No original binary, cache lifecycle, callback registration, replacement allocator, or runtime fixture ran for this batch.
The original initializer tables and live cache state still prevent startup runtime closure.

## Cached-image acquisition and borrowed-surface upload

Two complete renderer bodies add 416 native bytes and 155 instructions.
The graphics total is 601 unique bodies: 350 renderer bodies and 251 main-image bodies.
This batch adds no data owner.

| Source | Native address | Native bytes |
| --- | --- | ---: |
| `ogl_image_acquire.cpp` | `10010D70` | 166 |
| `ogl_image_surface_upload.cpp` | `100113E0` | 250 |

Acquisition retains the renderer-presence check, path updates, three-word name call, renderer reload, and callback at slot `F8`.
The callback receives the image-view pointer, key, and complete flags DWORD through its actual thiscall ABI.
Success requires the complete EAX value to equal one.
Failure reloads the current key before release. It releases both path strings before it clears their fields.
The source retains the native key-allocation failure path and does not release a previous key before its replacement.

Upload copies the name, captures the supplied count, and reads both dimensions from the first supplied surface.
The fourth caller word uses its low BYTE for both WORD flags. The allocation provider then overwrites that same caller word.
The name allocation also uses its original caller word as the output slot.
Both failures retain the native partial state without extra cleanup.
The pointer-array size retains DWORD multiplication and the native signed-positive copy condition.
The source retains the original REP DWORD copy, with no overlap-safe replacement.

The renderer callback at slot `F4` receives the image-view pointer, image pointer, and one.
The callback result retains its complete EAX value.
The method reloads the pointer-array field after that callback, then clears the borrowed pointers with the original REP DWORD clear.
It clears the count before the canonical surface-set release. Thus this path releases its pointer array without releasing the caller's surfaces.
The captured count controls both REP operations, even when the callback changes the image fields.

Private evidence is in `.local/graphics/image-surface-methods`.
The checks cover every PE, Ghidra, and LLVM instruction byte and address for both complete native bodies.
Private and final shared Debug and Release checks pass for 394 and 165 body instructions, respectively.
Existing scan and copy fragments add 40 Debug instructions and 28 Release instructions.
The current checks cover complete COFF spans, typed ABIs, field widths, reloads, callback arguments, both allocation slots, and actual provider order.
The real allocation, release, path, name, and surface-set providers remain canonical dependencies.
The existing texture-refresh and image-cache lifecycle regression checks also pass in both final shared configurations.
The combined shared proof process terminates with exit code zero.

The adjacent transform methods call original zero-return placeholders at `100013F0`, `10001400`, and `10001410`.
Those placeholders remain private evidence. This batch adds no conversion replacement or claimed conversion recovery.
No original binary, renderer callback, replacement file provider, fake table, or runtime fixture ran for this batch.
The unresolved original tables and live renderer state still prevent complete runtime closure.

## Named-resource cache insertion and keys

Four complete renderer bodies add 699 native bytes, 241 instructions, and eight direct calls.
The graphics total is 605 unique bodies: 354 renderer bodies and 251 main-image bodies.
This batch adds no data owner.

| Source | Native address | Native bytes |
| --- | --- | ---: |
| `ogl_named_cache_insert.cpp` | `10031450` | 574 |
| `ogl_named_cache_keys.cpp` | `10031720` | 42 |
| `ogl_named_cache_keys.cpp` | `10031750` | 41 |
| `ogl_named_cache_keys.cpp` | `10031780` | 42 |

The actual caller at `1002EEA4` belongs to the complete native function at `1002EB90`.
That 839-byte caller remains evidence only. This batch does not count it as recovered source.
The caller uses the named-resource cache at `1016D990`, not the image cache at `10079E40`.
The allocator view at `1018EE60` and guard view at `1018EF75` remain unsized declarations without invented storage.
These views differ from the image allocator and its guard.

Insertion retains allocation failure, sentinel traversal, attachment, both red-black repair branches, rotations, root color, and count update.
The source retains the native field widths and repeated child-link and parent-field reads during rotations.
The key reload follows node initialization and precedes each comparison.
Both return paths reload the output slot before they store the result.
The real allocator receives the native size, count, and shared label arguments.
The existing node initializer remains the canonical provider.

Key copy calls the real bounded string provider for 256 bytes, then reads and copies the payload DWORD at offset `100`.
The comparison retains the complete EAX value and changes only its low BYTE predicate.
Identical pointers return a true low BYTE. Distinct equal strings return a false low BYTE and take the opposite tree path.
The allocator getter retains the guard BYTE access and the actual exit-registration call.
The source uses no host tree, replacement string provider, or substitute callback.

The existing five-byte `Node` owner at `1006A434` now has a shared declaration in `ogl_texture_interface.h`.
Its definition remains in `ogl_texture_cache_insert.cpp`, with bytes `4E 6F 64 65 00`.
The original PE section has writable flags `C0000040`. The source now uses mutable `char[5]`, not the previous read-only declaration.
This correction adds no owner or recovered body.
Both insertion paths refer to the same canonical symbol.

Private evidence is in `.local/graphics/image-cache-insertion`.
The complete exports include all four new bodies and two existing allocator helpers at `100063E0` and `10006410`.
Those helpers add 59 evidence bytes, not new recovered bodies.
The Ghidra export completed, saved the renderer project, and terminated successfully. No analysis lease remains active.

Private and final shared Debug and Release checks pass for all four bodies.
The current COFF checks cover 790 Debug instructions and 329 Release instructions, including the compiled tree fragments.
The checks cover every native byte and address, complete compiled spans, branch targets, RET8/4/0, typed calls, field reloads, and rotations.
They also cover the writable label bytes, its unique shared owner, and the unsized allocator views.
The code-reference check excludes Debug metadata relocations but retains the exact DIR32 target and count.
No source-specific compiler constraint or weakened ownership check is necessary.

The existing texture-cache regression passes in both final shared configurations: eight functions, 840 native bytes, and 14 relocation targets.
The image-surface-method regression also passes in both final shared configurations against the corrected common header.
The combined final shared proof process terminates with exit code zero.
No original binary, renderer callback, native cache tree, replacement provider, or runtime fixture ran for this batch.
The original tables, allocator state, and live renderer state still prevent complete runtime closure.

## Named-resource acquisition and shape selection

Five complete renderer bodies add 1235 native bytes, 373 instructions, and 25 calls.
The graphics total is 610 unique bodies: 359 renderer bodies and 251 main-image bodies.
This batch adds no data owner.
The sources are `ogl_named_resource_acquire.cpp`, `ogl_named_resource_shape.cpp`, and `ogl_named_resource.h`.

| Native address | Native bytes | Function |
| --- | ---: | --- |
| `1002EB90` | 839 | Acquire, construct, populate, and cache a named resource |
| `1002EF00` | 209 | Probe the original proxy texture and repair its aspect ratio |
| `1002EFE0` | 91 | Select internal and external OpenGL formats |
| `10031290` | 84 | Construct the original base resource state |
| `10010410` | 12 | Read the original signed exponent BYTE |

Acquisition uses the actual named-resource cache at `1016D990`.
It captures the root before the key copy, then reads that root's payload after the copy.
The search key contains 256 text bytes and a payload DWORD at offset `100` (hexadecimal).
The source calls the existing canonical search and end providers.
A cache hit captures the object, calls its original retain method, and returns the same object.
This path does not use the separate image cache at `10079E40`.

On a miss, acquisition captures the description and count from the original input.
The original classifier clears the alpha BYTE for kinds three, six, and twelve through seventeen.
The format helper first captures both output pointers and the kind, then clears both output DWORDs.
Kinds three through seven use external RGBA and internal RGB or RGBA, according to the late alpha BYTE.
Kind nine uses alpha for both formats. Other kinds return zero.
The helper retains the native store order when both output pointers alias.

The exponent helper reads a signed BYTE without a range check or invented table extent.
The probe masks the shift counts to five bits and retains the original width and height capture order.
It calls the real `glTexImage2D` and `glGetTexLevelParameteriv` imports with their actual stdcall signatures.
Each attempt reloads the internal-format argument and reads the real proxy result after the first error check.
Failure retains the second error check, signed aspect comparison, wrapped doubling, and equal-dimension stop condition.
Success captures both output pointers before it stores either dimension.

The compact-resource decision retains wrapped DWORD area products and the signed arithmetic right shift.
It selects the compact branch for the native half-area comparison or an area no greater than 256.
The other path reloads the original input for each 12-byte entry and sign-extends height before width from their native WORD fields.
This path uses the same complete proxy probe for each entry.
Allocation requests remain exactly `11E`, `11D`, and `11A` bytes (hexadecimal).
These requests do not define complete C++ object layouts.

The base constructor captures the text pointer before its field stores and reloads the alpha BYTE after the real bounded copy.
It retains both original table transitions and the count, zero, and flag fields.
The fallback branch retains the two consecutive primary-table stores before its text copy.
All branches retain their distinct table addresses and unaligned DWORD fields at `111`, `115`, `119`, or `11A` (hexadecimal).
The source adds no fake virtual table or host resource object.

The populate callback receives a late reload of the original input and must return the complete EAX value one.
Success copies the full key, stores the object payload, and calls the recovered named-cache insertion provider.
A sentinel result or failed population calls the original release method at offset four.
The source reloads the current virtual table for that release and returns zero.
It retains the original allocation failures without extra cleanup.

Narrow x86 loads retain three input captures and two late option-BYTE captures in the buffer-owning acquisition body.
The compiled proof requires EBP-based frames and retains normal security-cookie instrumentation.
The rest of the graph uses readable C++, the canonical allocator and string providers, and actual OpenGL imports.
Fifteen unsized views identify the cache, exponent data, diagnostic strings, and eleven real table addresses.
No guessed data extent, substitute renderer, or additional storage owner enters this batch.

Private evidence is in `.local/graphics/named-resource-acquire`.
The complete renderer export reaches its completion marker, saves the project, and terminates with exit code zero.
No renderer analysis lease remains active.
The original proof checks all five complete Ghidra bounds, every PE and LLVM instruction byte and address, and actual OpenGL import names.
It also checks the classifier's real switch targets without another data-owner claim.

Private Debug and Release compilations and static proofs pass.
The current proofs cover 815 Debug body instructions and 421 Release body instructions, plus 72 and 62 compiled fragment instructions, respectively.
They cover complete COFF bytes, bounded branches, typed call counts, RET8 and cdecl cleanup, signed fields, virtual calls, and late captures.
They also cover actual format-store aliases, proxy arguments, table transitions, allocation requests, and canonical cache providers.
Final shared Debug and Release builds and archive checks pass.
Each archive contains one canonical owner for each of the five bodies, without an invented owner for any new native view.
The named-cache insertion regression pair also passes: four complete bodies, 699 bytes, and 241 native instructions.
The existing texture-cache tree pair passes for eight functions, 840 native bytes, and 14 relocation targets.
The image-surface-method pair passes for both final shared configurations against the same current headers.
The combined final proof process terminates with exit code zero.

No original binary, OpenGL context, proxy call, native virtual method, replacement provider, or runtime fixture ran for this batch.
The original resource tables, concrete virtual methods, initializer graph, and live renderer state still prevent complete runtime closure.

## Compact-resource population and reference lifetime

Seven complete renderer bodies add 870 native bytes, 276 instructions, and fifteen calls.
The graphics total is 617 unique bodies: 366 renderer bodies and 251 main-image bodies.
This batch adds no recovered data owner.
The sources are `ogl_named_resource_populate.cpp`, `ogl_named_resource_reference.cpp`, and `ogl_named_resource_runtime.h`.

| Native address | Native bytes | Function |
| --- | ---: | --- |
| `1002FCE0` | 406 | Populate the actual compact resource |
| `1002F040` | 385 | Build the original named-resource texture |
| `1002E8E0` | 33 | Initialize the original five cache words |
| `10055410` | 8 | Adjust the receiver before retain |
| `10055420` | 8 | Adjust the receiver before release |
| `10005F30` | 4 | Increment the actual reference count |
| `10005F40` | 26 | Decrement the count and conditionally delete |

The original table at `10066D90` identifies the retain, release, and populate methods at offsets zero, four, and `1C` (hexadecimal).
The proof checks those individual native entries without an invented complete table owner.
The adjustment methods add four to the receiver before the actual reference operation.
Retain uses the original single unprefixed memory INC instruction.
Release decrements the DWORD with wrapping arithmetic, stores it, and compares the complete result as a signed value.

A positive release count returns its upper 24 bits with AL zero.
A nonpositive count calls virtual offset eight with the adjusted receiver and delete flag one.
The return retains the callback's upper 24 EAX bits and sets only AL to one.
The source does not normalize either result to a C++ Boolean.
It adds no lock, atomic counter, or replacement destructor.

The cache initializer writes the sentinel link first, then clears the count, sentinel word, root, and final native word.
These five actual stores use the existing unsized cache view.
The body adds no guessed cache extent, initializer table, or storage owner.

Population captures the input count and description before it stores the count at offset `10C` (hexadecimal).
It reads the object's alpha BYTE before the description kind and calls the canonical format mapper.
The original input argument word then becomes the texture-height output word.
The source reads that same word after the builder, before the texture and height field stores.
The internal-format word also becomes the actual allocation-output slot, without a fresh zero initialization.
Allocation failure retains the native mask, null result, and partial object state.

The source retains both native x87 reciprocal calculations and their separate FLOAT stores before the point loop.
The signed record count load remains between the first FILD and FDIVR operations.
Each output record contains eight FLOAT stores in the original order.
The first four signed input WORDs load before the first output store.
Input WORD eight loads only after output offsets zero and eight. Input WORD ten loads only after output offset four.
This order preserves the original behavior when the input and output arrays alias.

The private point fragment retains all forty native loop operations, including FILD, FMUL, FSTP, register updates, and the loop branch.
The proof compares the complete operation sequence after it maps only the temporary stack names.
It does not compare selected samples or replace the arithmetic with an approximate coordinate model.
The compiler uses only FLOAT bit transfers outside these x87 operations, without substitute SSE arithmetic.

The texture builder retains ECX as its real thiscall receiver and all ten stack arguments, with RET `28` (hexadecimal).
It captures the first output pointer and border DWORD before it clears the first output.
It captures the second output pointer only after that first store.
Thus an aliased first output can change the second pointer before its capture.
The padded dimensions retain native DWORD wrapping, the low border BYTE, and the canonical proxy-shape probe.

The builder calls the real texture-generation and error providers.
An error after generation returns the captured texture identifier, even when that identifier is nonzero.
The source retains this native result instead of adding cleanup or returning a normalized failure.
The builder captures the `glTexParameteri` import once and uses that same pointer for all four parameter calls.
It reloads the dynamic wrap DWORD separately for the S and T calls.
The filter and float-parameter calls retain their original API order and constants.

Before upload, the builder reloads the internal format and original crop arguments in native order.
It retains the previously captured external format, border DWORD, and output dimensions.
The real pixel-upload boundary at `1002F1D0` receives the same receiver and ten stack words.
Only its complete EAX result one permits both late output-pointer captures and dimension stores.
Failure calls the real texture-delete import and returns zero.
Success reloads the current texture word after the output stores.

The dynamic wrap address `10075D75` and diagnostic text address `10072020` remain unsized extern views.
The x87 fragments use the existing canonical FLOAT-one owner at `100653D0`.
The source adds no substitute pixel converter, texture, renderer context, virtual table, or resource record.
The complete 418-byte pixel-upload export remains evidence only, with 149 native instructions and no recovered-body claim.

Private evidence is in `.local/graphics/named-resource-populate`.
The complete renderer export reaches its completion marker, saves the project, and terminates with exit code zero.
No analysis lease remains active.
The original proof checks all complete Ghidra bounds, every PE and LLVM instruction byte and address, and actual OpenGL import names.

Private and final shared Debug and Release compilations and static proofs pass.
The current proofs cover 594 Debug body instructions and 303 Release body instructions, plus 119 and 109 compiled fragment instructions, respectively.
They cover complete COFF bytes, branch targets, typed calls, stack cleanup, full EAX results, field widths, and logical argument-slot reuse.

Both configurations retain one captured parameter-import pointer and the same target for all parameter calls.
Release contains five static call sites because the compiler splits the first S call between exclusive branches.
The bounded control-flow proof traces both complete paths and requires exactly four setter calls on each path.
It requires either no wrap reads or one before S and another between S and T.
The Debug proof checks all four saved-pointer reload and call chains.
Both archives contain one canonical owner for each of the seven bodies, without invented owners for the new native views or upload boundary.

The prior acquisition, named-cache insertion, texture-cache tree, and image-surface-method regression pairs pass against both final shared archives.
The tree pair covers eight functions, 840 native bytes, and fourteen relocation targets.
The combined final shared proof process terminates with exit code zero.
No original binary, OpenGL call, reference callback, virtual method, replacement provider, or runtime fixture ran for this batch.
The original resource tables, pixel-conversion backends, remaining virtual methods, and initializer graph still prevent complete runtime closure.

## Named-resource pixel upload and conversion

Four complete renderer bodies add 2502 code bytes, 866 native instructions, and seventeen native calls.
The graphics total is now 621, including 370 renderer bodies and 251 main-executable bodies.
The sources are `ogl_named_resource_pixels.cpp` and `ogl_named_resource_convert.cpp`.
Their declarations are in `ogl_named_resource_pixels.h`, beside the existing canonical upload declaration.
This batch closes the pixel-upload boundary from the preceding named-resource builder.
It adds no native data owner or substitute conversion provider.

| Native address | Complete range | Code bytes | Function |
| --- | --- | ---: | --- |
| `1002F1D0` | `1002F1D0` through `1002F371` | 418 | Allocate pixels, convert or fill, upload, free, and return the native error result |
| `1002F380` | `1002F380` through `1002F6F1` | 882 | Convert a cropped rectangle to RGBA with native zero padding |
| `1002F720` | `1002F720` through `1002FAAF` | 912 | Convert a cropped rectangle to RGB with native zero padding |
| `1002FAE0` | `1002FAE0` through `1002FC01` | 290 | Copy a cropped alpha rectangle with native zero padding |

The upload body selects one, three, or four components from the incoming internal format.
Its supported values are `1906`, `1907`, and `1908` (hexadecimal).
The source does not select the converter from the unused external-format argument.
It captures both output dimensions before allocation and retains native DWORD multiplication wraparound.
The actual allocation output reuses the incoming width word, which initially contains that width.
Only a nonzero allocation result and a nonnull output permit another operation.

The body stores the allocated pointer in the incoming row word before it captures the source description.
A null description fills every requested byte with `7F`, through the native DWORD fill and BYTE tail.
Otherwise, it captures the border, crop height, crop width, source y, and source x in native order.
It then calls the actual alpha, RGB, or RGBA converter.
These calls retain nine stack arguments and `RET 24` (hexadecimal).
The converter bodies do not read an incoming receiver register.

The upload body captures `glPixelStorei` once and uses that same import pointer for two calls.
It sets unpack alignment and pack alignment to one, in that order.
After both calls, it reloads the pixel pointer and internal format from their logical incoming words.
It calls the actual `glTexImage2D` import with the saved dimensions, selected external format, and unsigned-byte type.
The source frees the captured pixel pointer, then calls the canonical error provider with native line `311` (hexadecimal).
It returns a complete DWORD zero or one and retains `RET 28` (hexadecimal).

All three converters use the low border BYTE as a zero-or-one predicate.
The crop endpoints and padding lengths retain native DWORD arithmetic and signed row and column comparisons.
The converters do not clamp the crop, validate dimensions, or replace an invalid range with another policy.
Top, left, right, and bottom padding retain DWORD fills followed by BYTE tails.
RGB uses a three-byte row stride. RGBA uses a four-byte row stride. Alpha uses a one-byte row stride.
The bottom padding runs only for a positive signed remaining row count.

RGB and RGBA capture the source image pointer once after the leading padding, then retain that pointer throughout conversion.
RGBA reloads the source format for each pixel. RGB captures the format once for each source row.
Both retain native RGB565, ARGB1555, ARGB4444, RGB, RGBA, grayscale, alpha, and default-color paths.
The source reuses the canonical color constructor at `100039D0` and ARGB4444 reader at `10003B00`.
It does not add duplicate primitive owners.
RGB source bytes retain their native load and local-color store order.
Four-byte source pixels load green, blue, red, and alpha in native order.

The converted output captures red, green, and blue before its first BYTE store.
RGBA reads its local alpha BYTE after that first store, then writes green, blue, and alpha.
The alpha converter reloads the incoming image pointer only after the left padding of each row.
It then captures the source stride and pixel pointer.
It keeps that source row address throughout the inner BYTE-copy loop.
These capture points retain changes when output bytes overlap the source description.

The native switch tables at `1002F6F4` and `1002FAB0` remain private evidence, not new source storage owners.
Each table has nine checked targets for source formats three through eleven.
The source uses only an unsized diagnostic view at `10072068`, without a guessed string extent.
The allocator, free provider, error provider, and two color primitives each retain one canonical source owner.
The previous named-resource proof now requires the actual upload owner from `ogl_named_resource_pixels.obj`.
It still rejects duplicate owners and invented cache, wrap-state, or diagnostic owners.

Private evidence is in `.local/graphics/named-resource-pixels`.
The complete renderer export reaches its completion marker, saves the project, and terminates with exit code zero.
The renderer lease is released, with no active process.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native instruction byte and address, complete compiled bodies and helpers, branch targets, typed relocations, and stack cleanup.
They also cover all native switch targets and the actual OpenGL import names.

The Debug object pair contains 714 body instructions and 248 helper instructions.
The Release object pair contains 547 body instructions and 163 helper instructions.
The Release proof checks both calls through one captured pixel-store import pointer.
Its bounded inner-loop check places the RGBA format load inside the pixel cycle and the RGB format load outside that cycle.
The padding checks retain all four DWORD-fill and BYTE-tail sites in each converter.
The shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for each recovered body and each canonical dependency.
The resource-populate, resource-acquire, cache-insertion, cache-lifecycle, image-method, and texture-conversion regression proofs also pass in both configurations.

No original binary, OpenGL call, allocation callback, color callback, host provider, or runtime fixture ran for this batch.
The remaining original tables, renderer methods, and initializer graph still prevent complete runtime closure.

## Named-resource destruction

Eleven complete renderer bodies add 894 code bytes, 293 native instructions, and 28 native calls.
The graphics total is now 632, including 381 renderer bodies and 251 main-executable bodies.
The source files are `ogl_named_resource_destroy.cpp`, `ogl_named_resource_destroy_textures.cpp`, and `ogl_named_resource_delete.cpp` in `src/graphics`.
This batch closes the actual destruction graph for the named resources from the previous checkpoints.
It adds no data owner, host resource model, or replacement cleanup provider.

| Native address | Complete range | Code bytes | Function |
| --- | --- | ---: | --- |
| `10005F60` | `10005F60` through `10005F66` | 7 | Restore the base reference table |
| `1002DDC0` | `1002DDC0` through `1002DDEA` | 43 | Find the next cache node |
| `1002FC10` | `1002FC10` through `1002FCDC` | 205 | Remove the named resource from its cache |
| `100302F0` | `100302F0` through `10030345` | 86 | Destroy the compact texture reference |
| `100306C0` | `100306C0` through `10030751` | 146 | Destroy the tiled texture reference |
| `10031140` | `10031140` through `10031217` | 216 | Destroy the split texture reference |
| `10031250` | `10031250` through `10031275` | 38 | Destroy and conditionally free the compact object |
| `100312F0` | `100312F0` through `10031315` | 38 | Destroy and conditionally free the named object |
| `10031320` | `10031320` through `10031345` | 38 | Destroy and conditionally free the tiled object |
| `10031350` | `10031350` through `10031375` | 38 | Destroy and conditionally free the split object |
| `100313A0` | `100313A0` through `100313C6` | 39 | Destroy the linked regions recursively |

The destructor receiver points four bytes after the object address.
Table stores use the native receiver and receiver-minus-four addresses.
The four deleting entries call the actual destructor before they reload the incoming flag BYTE.
Bit zero permits the free call, which uses receiver minus four only for a nonnull object address.
Each entry returns that object address and retains `RET 4`.
The recursive region entry reloads its flag after the recursive call and returns its original region pointer.

The cache destructor captures the cache count before either table store.
It captures the root before the canonical string copy, then reads that root's payload after the copy.
The actual lookup uses the 256-byte key and its adjacent payload word.
A non-sentinel result requires a second nonzero count before the successor walk and removal.
The body reloads the count after the successor walk, decrements it, and calls the canonical tree removal provider.
It clears the three native node links, calls the allocator getter twice, and frees the node.

The successor walk retains the native right-child, left-child, and parent traversal rules.
The cache destructor clears the resource count and retains the native receiver-equals-four adjustment before the base table store.
The Release compiler places the complete successor walk and base table store in the cache destructor.
Both standalone source owners remain present, without another recovered-body count.

The compact destructor captures its texture value before the table stores.
It uses the actual unaligned texture address at receiver plus `111` (hexadecimal).
It captures the allocation pointer before the texture-clear store, then frees and clears that allocation.
The tiled and split destructors each capture the actual `glDeleteTextures` import pointer once for their loops.
Their loops reload the object count after each call and before the index increment.
The tiled loop skips zero texture names. The split loop submits every texture name.

The split destructor captures the region array before it clears the texture-array field.
It reads the native element count at array minus four and retains the signed test of the wrapped count minus one.
It walks the 28-byte entries in reverse order, recursively destroys each linked tail, then frees the region.
It frees the original array allocation, clears the native fields, and calls the actual cache destructor.
All four destructor paths retain their native unaligned DWORD fields.
They do not introduce host object layouts or guessed original storage extents.

The cache, table, allocator, and guard storage retain their existing unsized declarations.
The free, string-copy, lookup, allocator-getter, and tree-removal providers retain their existing canonical owners.
The original tables still need recovery before their virtual entries can bind this complete destruction graph.

Private evidence is in `.local/graphics/named-resource-destroy`.
The fresh renderer export completes, saves the project, and terminates with exit code zero.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native instruction byte and address, complete compiled bodies and field helpers, branch targets, typed relocations, and stack cleanup.
The Debug objects contain 795 body instructions and 36 field-helper instructions.
The Release objects contain 340 body instructions and 36 field-helper instructions.
The checks retain native capture order, one import pointer for each loop, late flags, reverse array cleanup, and canonical providers.
An independent source review also covers all eleven complete native bodies.
The shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for each recovered body and each canonical dependency.
The pixel-upload, resource-populate, resource-acquire, cache-insertion, cache-lifecycle, and texture-conversion regression proofs also pass in both configurations.

No original binary, OpenGL call, free callback, tree callback, host provider, or runtime fixture ran for this batch.
The remaining original tables, resource creation methods, and renderer initializer graph still prevent complete runtime closure.

## Named-resource region splits

Three complete renderer bodies add 585 code bytes, 208 native instructions, and two native calls.
The graphics total is now 635, including 384 renderer bodies and 251 main-executable bodies.
The source is `src/graphics/ogl_named_resource_regions.cpp`.
The bodies inspect and split the actual linked regions behind the previous split-resource cleanup graph.
They add no data owner, host region model, or substitute allocator.

| Native address | Complete range | Code bytes | Function |
| --- | --- | ---: | --- |
| `10030D60` | `10030D60` through `10030D9F` | 64 | Report whether every linked region is ready |
| `10030DA0` | `10030DA0` through `10030EA6` | 263 | Split unassigned regions at an x coordinate |
| `10030EB0` | `10030EB0` through `10030FB1` | 258 | Split unassigned regions at a y coordinate |

The readiness body captures the signed count and region-array pointer once.
It scans each 28-byte entry and its linked regions.
A zero readiness DWORD at region offset `20` (hexadecimal) returns zero immediately.
The linked-list offset is `24` (hexadecimal).
A nonpositive entry count or a complete ready scan returns one.

Both split bodies reload the region-array pointer for each entry and retain a late signed count for the outer loop.
They skip assigned regions and require the split coordinate to fall strictly inside the region.
The endpoint sums retain DWORD wraparound before the signed comparison.
Each split requests 40 bytes from the actual canonical allocator.
The allocation output reuses the actual incoming coordinate word, while the comparison keeps the original captured coordinate.
A zero allocation result or null output returns zero without a cleanup substitute.

Each split captures two native source fields before ten DWORD zero stores to the new region.
It reloads the remaining fields after those stores, which retains the native behavior for overlapping allocations.
The x split stores the new node's next link before the old node's next link.
The y split stores those links in the opposite order.
Both bodies continue through the new node's late next link and preserve complete DWORD return values.
Neither body clamps a coordinate or invents a complete object layout.

Private evidence is in `.local/graphics/named-resource-regions`.
The fresh renderer export completes, saves the project, and terminates with exit code zero.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native instruction byte and address, complete compiled bodies and field helpers, branch targets, typed relocations, and stack cleanup.
They retain the incoming allocation-output slot, ten DWORD zero stores, signed bounds, capture order, and distinct link-store orders.
The Debug object contains 529 body instructions and 18 field-helper instructions.
The Release object contains 211 body instructions and 18 field-helper instructions.
The shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for each recovered body and its canonical allocator.
The destruction, pixel-upload, resource-populate, resource-acquire, cache-insertion, cache-lifecycle, and texture-conversion regression proofs also pass in both configurations.

No original binary, allocator callback, region callback, host provider, or runtime fixture ran for this batch.
The remaining split-resource creation graph, original tables, draw methods, and renderer initializer graph still prevent complete runtime closure.

## Empty compact-resource checkpoint

One complete renderer body adds 251 code bytes, 86 native instructions, and three native calls.
The graphics total is now 636, including 385 OpenGL-renderer bodies and 251 main-executable bodies.
`src/graphics/ogl_named_resource_empty.cpp` recovers `1002FE80` through `1002FF7A`.
The body connects the canonical format mapper, texture builder, allocator, and existing floating-point constant.
It adds no data owner or substitute resource provider.

The method creates one texture and a 32-byte region descriptor.
It retains the native count, texture pointer, row count, allocation result, and descriptor stores.
The x87 helper retains both division and multiplication chains, extended intermediate precision, and all four single-precision stores.
Width and height remain late reads of the actual incoming argument words after the allocator call.

Private evidence is in `.local/graphics/named-resource-empty`.
Fresh Renderer exports complete, save the project, and terminate with exit code zero.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native byte and address, complete compiled bodies and helpers, branch targets, typed relocations, and eight-byte return cleanup.
They check all ten texture-builder arguments, the receiver, and all six descriptor-helper pointers.
They check the full x87 stack and store sequence, with separate width, height, column, and row operands.
Release checks also cover the actual provider's inlined x87 copy.
The compiled objects contain 199 and 148 instructions, respectively.
Shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for the new body and every canonical dependency.
The region, destruction, pixel-upload, resource-populate, resource-acquire, cache-insertion, cache-lifecycle, and texture-conversion regression proofs pass in both configurations.

The exported draw method at `10030570` remains evidence only, without a recovered-body count.
Its native 44-byte argument cleanup needs a separate ABI recovery.
No original binary, allocator, renderer callback, or runtime fixture ran.

## Compact-resource draw checkpoint

One complete renderer body adds 257 code bytes, 92 native instructions, and 12 native calls.
The graphics total is now 637, including 386 OpenGL-renderer bodies and 251 main-executable bodies.
`src/graphics/ogl_named_resource_draw.cpp` recovers `10030570` through `10030670`.
The method retains eleven stack arguments and the native 44-byte return cleanup.
Five interface arguments remain unused, without invented behavior.
The graph adds no data owner or replacement OpenGL provider.

The draw method captures the region pointer, index, and color before the native coordinate calculations.
It retains the four x87 calculations and their single-precision stores into the actual incoming argument words.
Two later additions retain their native store points and captured vertex coordinates.
The texture-coordinate and vertex imports each have one capture, followed by four indirect calls.
Other OpenGL calls retain their direct import references.

Private evidence is in `.local/graphics/named-resource-draw`.
The complete Ghidra export is `.local/graphics/named-resource-empty/10030570.asm`, from the preceding successful Renderer export.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native byte and address, complete compiled bodies and helpers, typed relocations, and all eleven argument slots.
The compiled objects contain 341 and 208 instructions, respectively.

The symbolic trace compares all six x87 stores and all 12 OpenGL argument tuples.
It covers unchanged inputs and changed incoming values after each opaque OpenGL call.
Separate memory values retain the late region reads and captured callback arguments.
Independent multiplication and late vertex-operand mutations fail the comparison in both configurations.
Debug checks execute the compiled helper instructions symbolically. Release checks include the actual provider's inlined calculations.

Shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for the new draw body and no new data owner.
The empty-resource, region, destruction, pixel-upload, resource-populate, resource-acquire, cache-insertion, cache-lifecycle, and texture-conversion regression proofs pass in both configurations.

No original binary, OpenGL provider, renderer callback, or runtime fixture ran.
The remaining resource-creation graphs, draw methods, original tables, and renderer initializer still prevent complete runtime closure.

## Region-texture provider checkpoint

One complete renderer body adds 461 code bytes, 163 native instructions, and two native calls.
The graphics total is now 638, including 387 OpenGL-renderer bodies and 251 main-executable bodies.
`src/graphics/ogl_named_region_texture.cpp` recovers `10030B90` through `10030D5C`.
The body connects the canonical texture probe and builder with the existing split-region nodes.
It adds no data owner or replacement texture provider.

The provider retains the signed 64-slot limit, including the native failure after a texture allocation.
It reloads the texture count after the table store and captures the region count before the increment store.
The region roots have a 28-byte stride. Each linked node retains its native 40-byte field layout.
Containment comparisons retain signed DWORD wraparound and the native conditional rectangle-pointer reload.

The incoming description word becomes the region cursor and retains both native writes and late reads.
The incoming format words retain their native cached-coordinate and scratch uses.
The coordinate helper retains both x87 reciprocals, extended intermediate precision, and the `16`, `24`, `20`, `28` store order.
It also retains the texture store at offset `32` and the interleaved scratch-word updates.

Private evidence is in `.local/graphics/named-region-texture`.
The fresh Renderer export completes, saves the project, and terminates with exit code zero.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native byte and address, complete compiled bodies and helpers, branch targets, typed relocations, and 16-byte return cleanup.
The compiled objects contain 400 and 214 instructions, respectively.

The coordinate proof interprets the actual native integer and x87 instructions and the complete compiled helper.
It compares separate column and row operands, signed and wrapped coordinate cases, texture writes, scratch updates, and all floating-point stores.
An independent x87 multiplier mutation fails the comparison in both configurations.
The compiled caller checks retain all ten helper arguments, the actual incoming cursor word, and the late rectangle-pointer read.
Shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for the new provider and each canonical dependency.
The compact-draw, empty-resource, region, destruction, pixel-upload, resource-populate, resource-acquire, cache-insertion, cache-lifecycle, and texture-conversion regression proofs pass in both configurations.

No original binary, OpenGL provider, allocator, or runtime fixture ran.
The remaining split-resource constructor, draw methods, original tables, and renderer initializer still prevent complete runtime closure.

## Split-resource construction

The complete constructor at `10030760` ends at `10030B89`.
It adds 1066 native bytes, 321 instructions, and 12 calls.
The graphics total is 639 bodies, with 388 renderer bodies and 251 Main bodies.
The source adds no data owner. The worklist table at `10066E50` remains an unsized view.

The constructor retains the native format mapper, allocator, region-texture builder, split providers, exponent lookup, and readiness provider.
It allocates 28-byte region records, 40-byte nodes, and the native texture table.
It retains wrapped allocation sizes, partial initialization, and the original failure paths without extra cleanup.
The actual input word reload follows both outer allocation callbacks.
The node initialization retains signed WORD conversions and late input reads after allocation.

The stack worklist contains its table word, 64 rectangles, and the adjacent pending-count word.
Source assertions fix their complete 1032-byte layout and offsets.
The constructor retains the four separate signed capacity checks and the native last-in, first-out split order.
Rectangle reads follow the actual split callbacks.
The final table replacement retains the late texture count, forward DWORD and BYTE copies, release, pointer replacement, and full readiness result.

Private evidence is in `.local/graphics/named-resource-split`.
The fresh Renderer export saves the project and terminates with exit code zero.
Private Debug and Release compilations and whole PE, Ghidra, and COFF proofs pass.
Debug contains 838 compiled instructions. Release contains 413 compiled instructions, including the inlined conversion and copy code.

Twenty-six native/current instruction traces cover allocation failures, signed coordinates, aliased inputs, callback changes, both split directions, all capacity checks, and table replacement.
The capacity traces change the adjacent pending word through the real rectangle pointer.
Independent format-branch and signed-WORD operand changes fail the comparisons.
The Release operand change targets the actual inlined code, not the detached helper.
Shared Debug and Release archive proofs pass, with one actual owner for the constructor and every canonical code provider.
The worklist table remains unowned.
The compact-draw, empty-resource, region, region-texture, destruction, pixel-upload, resource-populate, resource-acquire, cache-insertion, cache-lifecycle, and texture-conversion regression proofs pass in both configurations.

No original binary, OpenGL provider, allocator, filesystem provider, or runtime fixture ran.
The remaining draw methods, original tables, and renderer initializer still prevent complete runtime closure.

## Named-resource cache startup and teardown

This batch adds four complete renderer bodies, with 301 native bytes, 99 instructions, and 12 calls.
The graphics total is 643 bodies, with 392 renderer bodies and 251 Main bodies.
The source adds no data owner. The cache, shutdown guard, and allocator guard remain canonical unsized views.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `1002E8D0` | `1002E8D0` through `1002E8D9` | 10 | Run the actual initializer and registration tail |
| `1002E910` | `1002E910` through `1002E91B` | 12 | Register the actual guarded finalizer |
| `1002E920` | `1002E920` through `1002E9AB` | 140 | Destroy the complete named-resource cache |
| `10031690` | `10031690` through `1003171A` | 139 | Clear a complete subtree recursively |

The native CRT pointer at `1006A210` names `1002E8D0`.
The five-word initializer, allocator getter, shared exit callback, exit registration, and memory release retain their canonical providers.
The finalizer captures the root before it sets the shutdown guard.
Recursive cleanup retains child order, late right-child reads, and count reads after memory release.
The source retains both allocator-guard checks and the reload after registration.
It adds no payload-release operation or substitute cleanup path.

Private evidence is in `.local/graphics/named-resource-lifecycle`.
The fresh Renderer export saves the project and terminates with exit code zero.
Private Debug and Release compilations and whole PE, Ghidra, and COFF proofs pass.
Debug contains 256 body instructions and 18 helper instructions. Release contains 96 body instructions and 18 helper instructions.

Twenty-two native/current instruction traces cover initialization, registration, recursion, callback changes, wrapped counts, guard reloads, and reentrant teardown.
A changed shutdown branch fails the comparison in both configurations.
Shared Debug and Release archive proofs pass, with one actual owner for every new body and canonical code provider.
The cache and guard views remain unowned.
The split-resource, resource-acquire, resource-populate, destruction, cache-insertion, cache-lifecycle, region, and region-texture regression proofs pass in both configurations.

No original binary, OpenGL provider, allocator, exit callback, filesystem provider, or runtime fixture ran.
The original tables, storage views, remaining draw methods, and renderer initializer still prevent complete runtime closure.

## Blank-resource construction and public interfaces

This batch adds three complete renderer bodies, with 429 native bytes, 132 instructions, and ten calls.
The graphics total is 646 bodies, with 395 renderer bodies and 251 Main bodies.
It adds no data owner. The unused-name literal and five canonical table views remain unsized and unowned.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `1002E9B0` | `1002E9B0` through `1002E9DD` | 46 | Acquire a resource, update draw state, and read the captured output |
| `1002E9E0` | `1002E9E0` through `1002E9FE` | 31 | Forward the four public construction arguments |
| `1002EA00` | `1002EA00` through `1002EB5F` | 352 | Construct a complete blank named resource |

The constructor retains the native adjacent format, shape, allocation, and name scratch fields in a complete `0x114`-byte local frame.
It clears the output before reading the option, including when those words share storage.
It captures dimensions before the shape callback and reads the option after the second name copy.
The format helper forwards the complete option word. The format selector uses only its low BYTE.

The constructor retains both base-table transitions, the reference count, packed descriptor stores, and the canonical empty-region builder.
Success reads the output pointer after the builder. Failure calls the actual late virtual release slot.
The acquire interface captures the renderer, reads the output pointer after acquisition, and retains that pointer across draw-state initialization.
Its result uses the output value after that callback.

Private evidence is in `.local/graphics/unused-resource-create`.
The fresh Renderer export saves the project and terminates with exit code zero.
Private Debug and Release compilations and whole PE, Ghidra, and COFF proofs pass.
Debug contains 296 body instructions and 25 helper instructions. Release contains 153 body instructions and 25 helper instructions.
Twenty-six native/current instruction traces cover failures, callback changes, adjacent scratch words, table transitions, argument aliases, and interface composition.
A changed exact-success branch fails the comparison in both configurations.

Shared Debug and Release archive proofs pass, with one actual owner for every new body and canonical code provider.
The acquire, empty-resource, populate, destruction, split-resource, and named-cache lifecycle regression proofs pass in both configurations.
No original binary, OpenGL provider, allocator, draw-state provider, filesystem provider, or runtime fixture ran.
The original tables, storage views, remaining draw methods, and renderer initializer still prevent complete runtime closure.

## Per-region texture construction and drawing

This batch adds two complete renderer bodies, with 1010 native bytes, 319 instructions, and 22 calls.
The graphics total is 648 bodies, with 397 renderer bodies and 251 Main bodies.
It adds no data owner. The two native floating-point constants remain declared views without new owners.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `10030350` | `10030350` through `10030561` | 530 | Allocate and populate the per-region texture and descriptor arrays |
| `100300D0` | `100300D0` through `100302AF` | 480 | Draw a region with the original size, coordinate, and filter flags |

The constructor retains both allocations, wrapped request sizes, late count reads, array clearing, and partial-failure state.
Its six-word scratch record retains adjacent column, row, allocation, format, and captured-description fields.
The first iteration retains the captured input. Later iterations reload the actual incoming input word.
Each texture callback precedes the late texture-array, descriptor-array, padding, and signed-WORD reads.

The draw method retains all eleven incoming words and their native floating-point scratch aliases.
Small x87 helpers retain the native arithmetic and store sequence. Readable C++ retains allocation, iteration, callback, and filter control flow.
Raw DWORD arguments preserve floating-point bits, including signaling NaN payloads, across coordinate, vertex, and filter calls.
Small import-capture sections retain each actual OpenGL pointer across callbacks and reload the filter setter at its native restoration point.

The native bodies contain 57 x87 instructions, including alternative flag paths.
The proof compares every executed x87 opcode across the compiled helpers, with independent arithmetic inputs and output words.
It covers all sixteen draw-flag combinations, both initial filter states, and late filter changes.
It also covers allocation failures, loop changes, captured and late input pointers, changed imports, and raw floating-point payloads.

Private evidence is in `.local/graphics/named-region-construct-draw`.
The fresh Renderer export saves the project and terminates with exit code zero.
Private Debug and Release compilations and whole PE, Ghidra, and COFF proofs pass.
Debug contains 683 body instructions and 175 helper instructions. Release contains 386 body instructions and 165 helper instructions.
Fifty-eight native/current instruction traces pass in both configurations.
Changed construction gates and floating-point operands fail the comparison in both configurations.

All eight OpenGL imports match the original DLL descriptors, IAT addresses, and symbol names.
Shared Debug and Release archive proofs pass, with one actual owner for every new body and canonical code provider.
The compact-draw, resource-populate, destruction, pixel-upload, empty-resource, and unused-resource regression proofs pass in both configurations.
No original binary, OpenGL provider, allocator, filesystem provider, or runtime fixture ran.
The original tables, storage views, remaining renderer methods, and initializer still prevent complete runtime closure.

## Verification and remaining work

`tools/graphics/pixels_check.cpp` covers all 65536 possible RGB565 pixels.
The check covers color expansion, round trips, the return pointer, row strides, unaligned access, and adjacent bytes.
It also covers color truncation and ignored alpha.
The dispatch check covers all 65536 pixels for each 16-bit format.
It covers all 256 channel values for the byte formats, alpha thresholds, row strides, and adjacent bytes.
It also covers unsupported formats with a null pixel pointer.
The MSVC Win32 Debug build succeeded on October 13, 2026. The exhaustive `pixels_check.exe` check passed.
This check runs only newly compiled source.

The surface memory source compiled as a Win32 object with `clang-cl` on October 13, 2026.
The object contains both original decorated memory import names and the zero-initialized allocation counter.
The allocator and release function received an instruction comparison against the local evidence.
Their runtime behavior remains unchecked because these functions require the original memory imports.
The eight conversion and list functions also received an instruction comparison against the local evidence.
Their Win32 objects compile without warnings. Their runtime behavior remains unchecked because the native renderer and memory dependencies remain unresolved.

The native OpenGL context, textures, geometry rendering, and remaining renderer interface still need recovery.
Static analysis and full function exports for `rend_dxg.dll` and `rendserv.dll` are complete.
Their exports remain in `.local/graphics/full`, with the full OpenGL export.
Their renderer source remains unrecovered.
No original executable or renderer DLL ran during this work.

## Remaining named-resource virtual workflow

This batch adds 13 complete renderer bodies, with 861 native bytes, 275 instructions, and 24 calls.
The graphics total is 661 bodies, with 410 renderer bodies and 251 Main bodies.
The batch adds no data owner. The BGRA capability byte and all existing resource tables remain unsized and unowned.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `10030FC0` | `10030FC0` through `100310FE` | 319 | Draw the linked split regions |
| `1002FF80` | `1002FF80` through `100300C7` | 328 | Update compact texture pixels |
| `100302B0` | `100302B0` through `100302C8` | 25 | Return a compact region width |
| `100302D0` | `100302D0` through `100302E8` | 25 | Return a compact region height |
| `10030680` | `10030680` through `10030698` | 25 | Return a tiled region width |
| `100306A0` | `100306A0` through `100306B8` | 25 | Return a tiled region height |
| `10031100` | `10031100` through `10031119` | 26 | Return a split region width |
| `10031120` | `10031120` through `10031139` | 26 | Return a split region height |
| `1002EEF0` | `1002EEF0` through `1002EEF6` | 7 | Read the region count |
| `10031280` | `10031280` through `10031284` | 5 | Retain the actual zero-result update entry |
| `100317B0` | `100317B0` through `100317B7` | 8 | Retain through the secondary-reference tail |
| `10057D00` | `10057D00` through `10057D07` | 8 | Release through the secondary-reference tail |
| `10006110` | `10006110` through `10006131` | 34 | Destroy and optionally free the base reference |

Readable C++ retains the split-region walk, pixel channel swaps, upload, cleanup, dimension queries, and reference adjustments.
Split drawing retains all eleven incoming words, packed-color DWORD reads, raw FLOAT arguments, and late linked-region reads.
Pixel updates retain the actual height countdown, pitch-byte flag, pixel-word scratch, signed stride, and late width and pixel reads.
The GL coordinate, vertex, and pixel-store pointers remain captured across callbacks.
Four dimension wrappers preserve the canonical truncation provider's complete EDX:EAX return pair.
A final volatile index read prevents Release from reusing the native input word as local storage.
The two secondary-reference tails match all eight native bytes after one exact canonical relocation each.
The unsupported-update entry is the complete native five-byte zero-result body with RET 24, not a substitute implementation.

Private evidence is in `.local/graphics/named-resource-virtuals`.
The fresh Renderer export saves the project and terminates with exit code zero.
Private Debug and Release compilation and whole PE, Ghidra, and COFF checks pass.
Debug contains 825 body instructions and 197 helper instructions. Release contains 403 body instructions and 142 helper instructions.
The 64 bounded native/current instruction traces compare non-stack memory, incoming words, GL tuples, results, and composed floating-point operations.
The cases cover signed and wrapped indices, NaN conversion, empty lists, pixel aliases, negative dimensions, signed pitch, and callback changes.
The canonical 39-byte truncation provider matches the original bytes and participates in the instruction traces.
The proof checks all eight native GL import identities and all local transitive include timestamps.
Changed pixel eligibility and floating-point scale instructions each fail the comparison.
These bounded checks do not establish exhaustive runtime equivalence or every possible stack alias.

Shared Debug and Release archive checks pass, with one owner for every new body and canonical code provider.
The region-construction, split-resource, compact-draw, destruction, pixel-upload, and resource-population regression checks pass in both configurations.
No original binary, OpenGL provider, destructor, allocator, or runtime fixture ran.
The original resource tables remain unowned. This batch does not establish complete renderer or resource-storage closure.

## Screenshot export

This batch recovers three complete renderer bodies, with 722 native bytes, 217 instructions, and 21 calls.
It adds no global storage owner.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `1001443A` | `1001443A` through `100146D7` | 670 | Save the back buffer as a TGA image |
| `10015AF0` | `10015AF0` through `10015B1F` | 48 | Refresh the client rectangle and expand zero dimensions |
| `1000A750` | `1000A750` through `1000A753` | 4 | Return the stored client rectangle |

TGA is an image file format. The screenshot function writes a packed 18-byte header with 24-bit color and a top-left origin.
It reads the back buffer one row at a time, from the last row to the first row.
Each row changes from RGB byte order to BGR byte order before the file write.
The width and height retain the original wrapped absolute differences and 16-bit header truncation.

The header write results remain unused. A failed row write stops the loop, and the function then closes the file.
The return value uses the final row index after the close callback.

The published renderer table at `100659F8` contains this entry at offset `150`, at `10065B48`.
The constructor at `100126E0` publishes that table at `10012818`.
The table remains an unsized external view. This batch does not define its storage.

The main function uses readable C++ for the header, file calls, row loop, and channel swaps.
A ten-instruction entry shell retains the canonical stack probe and the original `3034`-byte scratch frame.
The scratch frame includes the `3000`-byte row buffer, saved receiver, packed header, saved file, rectangle pointer, and dimensions.
Compile-time checks retain all field offsets. The original input path remains at scratch offset `303C`.
Volatile field reads retain callback changes and aliases between the row buffer and adjacent scratch fields.
Four small import helpers retain a fresh import-pointer read for each repeated native call.

The original imports are `fileCreate`, `fileWriteUint8`, `fileWriteUint16`, `fileWrite`, `fileClose`, `GetClientRect`, `glReadBuffer`, and `glReadPixels`.
The source uses the existing canonical stack probe at `10059D80`.
The 47-byte compiled probe matches the complete original body. The Release rectangle-view helper also matches all four original bytes.

Private evidence is in `.local/graphics/screenshot`.
The fresh Renderer export saves the project and terminates with exit code zero.
The independent PE decode agrees with every Ghidra instruction boundary and byte in all three bodies.
Private Debug and Release compilation succeeds without warnings.
The checks read the actual COFF code bytes, relocations, import names, and local transitive input timestamps.
The checks find one owner for each recovered body and no new global owner.

The 23 bounded native/current instruction comparisons pass in each configuration.
They compare typed header writes, file results, GL arguments, row bytes, all scratch bytes, the original path word, external memory, and saved registers.
The cases include file failures, zero and reversed rectangles, wrapped dimensions, null access, callback changes, scratch aliases, and import-pointer changes.
A changed compiled GL format instruction fails the comparison.
The checks interpret instructions and model external calls. No original binary, OpenGL provider, USER32 provider, file provider, or runtime fixture ran.
These bounded checks do not establish exhaustive runtime equivalence or all possible stack aliases.
The original row buffer has no width check. The recovered function retains that behavior.
The graphics total becomes 664 bodies, with 413 renderer bodies and 251 Main bodies.
Shared Debug and Release builds and all 23 screenshot instruction comparisons pass in each configuration.
The framebuffer and context regression pair also passes, including canonical archive ownership.

## Main screenshot requests

Three complete Main bodies add 134 native bytes and forty instructions. The graphics total becomes 667 bodies, with 413 renderer and 254 Main bodies.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `005FB300..005FB31C` | Screenshot event handler | 29 |
| `005FB320..005FB374` | Filename and screenshot request | 85 |
| `005D44D0..005D44E3` | Renderer screenshot call | 20 |

Caller `004C1960` calls the event handler at `004C19A9`. The table entry at `006F8DF8` also targets that handler.
The renderer slot at `10065B48` targets the existing screenshot body at `1001443A`. Its constructor publishes the table at `10012818`.
These observations add no table owner. The counter and format views remain undefined and unsized.

The handler retains both event gates, the original pointer return on mismatch, and the complete screenshot return on a match.
The request increments and stores the DWORD counter before the signed comparison against 999. A larger result causes a second store of zero.
The filename uses the native product name, captured index, and `%sss%03d.tga` format.
Its local array retains the original 64-byte size and lacks a length check. The compiler retains its security-cookie protection.

A narrow call sequence retains the pending index across the product-name call.
It also retains all four formatter arguments across the home-directory and directory-change calls, followed by the original twenty-byte cleanup.
Every nonzero directory result permits the renderer call. The wrapper reloads the existing renderer pointer and calls slot `150h` with the filename.
All remaining event, counter, result, and renderer logic uses readable C++.

Private evidence remains in `.local/graphics/main-screenshot`.
Complete source and native instruction review passes. Private Debug and Release compilation passes without warnings.
PE, Ghidra, and COFF checks retain complete code spans, typed interfaces, relocations, exact RTS import names, export ordinals, entry addresses, and caller evidence.
Each configuration passes fifty-five bounded instruction comparisons for events, counter wrap, pending packets, callback changes, renderer reloads, results, and cleanup.
A changed compiled event comparison fails the same check. No new data owner enters the count.
These checks do not prove unbounded filename safety, arbitrary physical stack identity, or runtime equivalence.
No original binary, renderer provider, filesystem provider, or new runtime fixture runs.
Shared Debug and Release builds and all fifty-five comparisons pass, with exact canonical archive providers and no new storage owner.
The preceding screenshot, framebuffer-interface, and context-lifetime regression pairs also pass.

## Bitmap-font drawing

One complete renderer body adds 474 native bytes and 149 instructions.
The graphics total becomes 668 bodies, with 414 renderer bodies and 254 Main bodies.
The native range is `10006DA0..10006F79`, named `draw_ogl_bitmap_text_10006da0`.
No new data owner enters the count.

The renderer table at `100659F8` targets this body through slot `8C`, at `10065A84`.
The constructor publishes that table at `10012818`.
The existing Main wrapper at `005D4340` calls slot `8C`. The recovered registry path calls that wrapper at `00611564`.
These observations add no table owner.

The source retains the twenty-byte scratch structure, viewport query, both matrix stacks, texture field, and unaligned four-word color packet.
It retains import-pointer capture points, both identity-pointer reloads, and the distinct null and empty text paths.
The actual incoming text word stores each integer glyph coordinate before its FILD, then receives the column FLOAT.
The incoming y and color words retain the row and corner FLOAT stores.
The loop retains eight-pixel advances, wrapped coordinates, late x reads, and text-pointer reloads.

Readable C++ contains control flow and GL calls. Narrow instruction fragments retain ordered x87 and color-packet behavior.

Private evidence remains in `.local/graphics/bitmap-font`.
Complete source, PE, Ghidra, COFF, typed-interface, import, relocation, and include-timestamp checks pass.
The existing orthographic and truncation providers remain canonical and unique in both shared archives.
The thirty-nine-byte truncation body retains its complete original bytes, including the WAIT prefix.
The font-cell view at `10065718` remains undefined and unsized.

Each shared configuration passes twenty-four bounded instruction comparisons, including all 255 nonzero glyphs, viewport conversions, pointer changes, and coordinate wrap.
They compare raw GL packets, seventeen ordered x87 operations, all scratch bytes, incoming-word writes, FILD slots, saved registers, and cleanup.
Four changed compiled instructions fail these comparisons: the text gate, glyph mask, FPU operation, and FILD slot.
Whole COFF checks cover 379 Debug instructions and 235 Release instructions, including helpers and padding.
Shared Debug and Release builds and all new-body checks pass.

The arithmetic checks cover finite power-of-two glyph operations and supplied viewport and truncation cases.
They do not prove arbitrary extended precision, unmasked floating-point exceptions, every stack alias, or runtime equivalence.
The pending GL-begin word during the second FILD remains outside the no-fault comparison scope.
No original binary, OpenGL provider, GLU provider, or new runtime fixture runs.

## Capability startup

Four complete renderer bodies add 268 native bytes and 51 instructions.
The graphics total becomes 672 bodies, with 418 renderer bodies and 254 Main bodies.
No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `1000A920..1000A929` | `initialize_ogl_capabilities_1000a920` | 10 |
| `1000A930..1000AA1A` | `reset_ogl_capabilities_1000a930` | 235 |
| `1000AA20..1000AA2B` | `register_ogl_capabilities_exit_1000aa20` | 12 |
| `1000AA30..1000AA3A` | `destroy_ogl_capabilities_1000aa30` | 11 |

The actual initializer slot at `1006A088` targets the entry body.
It lies inside the existing CRT walk from `1005992B` through `10059A40`.
The entry calls the reset, then jumps to registration.
Registration passes the actual cleanup callback to the canonical provider at `100595D3`.
These observations define no initializer-array owner.

The reset retains 39 ordered stores: 27 DWORD stores and twelve BYTE stores.
They change 120 distinct bytes and leave gaps untouched.
The source reuses both existing function-address declarations and returns the native `FFFFFFFF` value.
The entry and registration retain the complete registration result.
The eleven-byte cleanup restores the table pointer and preserves incoming EAX.

The capability view at `10075D60` and table view at `100657D8` remain undefined and unsized.
Neighbor references and the deleting destructor do not prove the complete object or table extent.
No guessed state, table, or allocator owner enters the source.

Private evidence remains in `.local/graphics/capability-startup` and `.local/graphics/capability-ownership`.
Complete source, PE, Ghidra, COFF, typed-interface, relocation, and include-timestamp checks pass.
Both shared archives contain unique providers for all four bodies and the canonical registration function.
The actual compiled registration wrapper matches all eighteen native bytes after its call relocation.
Each shared configuration passes 72 bounded comparisons across sentinel patterns, incoming EAX values, and append results.
They compare every store, width, order, pointer, gap, return value, stack cleanup, and nonvolatile register.

Three changed decoded instructions and one physically changed COFF object fail the comparisons in each configuration.
Whole COFF checks cover 273 Debug instructions and 79 Release instructions, including helpers and padding.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.
The exit-list append uses bounded success and failure results. These checks do not establish the complete CRT startup or runtime equivalence.
No original binary, allocator, operating-system provider, OpenGL provider, or new runtime fixture runs.

## Pbuffer lifecycle

Seven complete renderer bodies add 1,372 native bytes, 425 instructions, and 47 calls.
The graphics total becomes 679 bodies, with 425 renderer bodies and 254 Main bodies.
No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `10012040..1001244A` | `initialize_ogl_pbuffer_10012040` | 1,035 |
| `10014BFE..10014C6B` | `acquire_ogl_renderer_pbuffer_10014bfe` | 110 |
| `10015BB0..10015BD2` | `construct_ogl_pbuffer_10015bb0` | 35 |
| `10014C7F..10014CAA` | `retain_ogl_renderer_pbuffer_10014c7f` | 44 |
| `10012020..10012035` | `destroy_ogl_pbuffer_10012020` | 22 |
| `10012450..100124AB` | `release_ogl_pbuffer_10012450` | 92 |
| `10015700..10015721` | `delete_ogl_pbuffer_10015700` | 34 |

The actual resource constructor calls acquisition at `10050821`.
Acquisition allocates 28 bytes, constructs the child, publishes renderer field `6C1`, initializes the child, and retains it.
The child table at `100659E4` targets the deleting destructor.
The existing renderer release body at `10014CAB` calls that method on the final reference.
These supporting bodies and tables add no recovery count or guessed owner.

C++ retains native control flow, provider calls, store order, failure paths, and unsigned reference wrap.
Narrow instruction fragments retain five ordered x87 operations and the raw FLOAT packet.
The 5,136-byte scratch record retains its adjacent fields and provider windows. Its format array remains uninitialized.
The destructor reads the actual incoming flag byte after destruction.
Context restoration and list sharing use the same late-captured previous context.

Private evidence remains in `.local/graphics/pbuffer-closure` and `.local/graphics/capability-ownership`.
Complete PE, Ghidra, COFF, typed-interface, import, relocation, and source-timestamp checks pass.
Whole new-object checks cover 1,330 Debug instructions and 516 Release instructions, including compiler helpers and scratch metadata.
Both shared archives contain unique providers for all seven bodies and six canonical dependencies.
Each shared configuration passes 416 bounded instruction comparisons and rejects four compiled mutations.

The comparisons retain provider packets, defined scratch windows, ordered field writes, sentinel bytes, return bits, cleanup, and saved registers.
They include actual compiled allocation, free, stack-probe, and existing virtual-release bodies.
Provider fixtures cover failures, pointer changes, late child reads, flag changes, and context changes before and after capture.
An explicit guard rejects reads of format words without provider-defined output.

Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.
OpenGL, extension, allocator, and compiler-runtime internals remain bounded proof boundaries.
The checks exclude unwritten format bytes, arbitrary frame identity, faults, concurrency, unmasked x87 exceptions, and runtime equivalence.
No original binary, provider, or new runtime fixture runs.

## Resource constructor and view

Eleven complete renderer bodies add 1,806 native bytes, 486 instructions, and 31 calls.
The graphics total becomes 690 bodies, with 436 renderer bodies and 254 Main bodies.
No new data owner or imported provider enters the batch.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `10050410..1005083F` | `construct_ogl_resource_10050410` | 1,072 |
| `100059B0..100059D9` | `construct_ogl_resource_array_100059b0` | 42 |
| `10055310..1005531F` | `construct_ogl_resource_pair_10055310` | 16 |
| `10055330..1005534F` | `construct_ogl_resource_color_10055330` | 32 |
| `10055350..10055367` | `construct_ogl_resource_chain_10055350` | 24 |
| `10055370..10055394` | `construct_ogl_resource_slot_10055370` | 37 |
| `100553A0..10055404` | `initialize_ogl_resource_slot_pool_100553a0` | 101 |
| `10057960..10057988` | `get_ogl_resource_shared_state_10057960` | 41 |
| `10005690..10005758` | `create_ogl_resource_view_10005690` | 201 |
| `10005950..1000597C` | `set_ogl_resource_view_parameters_10005950` | 45 |
| `10058300..100583C2` | `set_ogl_resource_rotation_10058300` | 195 |

The published renderer table at `100659F8`, slot `11C`, contains factory `10050270` at `10065B14`.
That factory allocates exactly `2C081` bytes and calls the resource constructor at `100502CA`.
The constructor acquires the canonical pbuffer and then calls renderer slot `214`.
The actual slot word at `10065C0C` contains view provider `10005690`.
The factory remains caller evidence, not a recovered body in this batch.

Ten bodies use readable C++ with native-width accesses and ordered stores.
The array iterator captures its callback, stride, count, and output before callbacks can change incoming words.
Its signed gate uses the wrapped count minus one. Raw count `80000000` enters the loop.
The constructor retains allocation failures, repeated guard reads, early renderer capture, late renderer reload, and gaps.
The view provider reads its actual output argument after construction.

The 195-byte matrix body retains the exact native instruction stream, including 54 x87 instructions and three FSINCOS instructions.
Two actual incoming angle words also serve as scratch. No host trigonometric approximation replaces these instructions.
Six table views, three guard views, and three shared-state views remain undefined and unsized.
Existing named-resource tables, allocation, registration, node construction, and pbuffer providers remain canonical.

Private evidence remains in `.local/graphics/resource-constructor`.
The native audit compares every body byte against PE, Ghidra, and LLVM output and checks both published table edges.
Whole-object checks cover every new code byte, relocation, compiler helper, scratch descriptor, interface, cleanup size, and local include timestamp.
The matrix body matches all 195 native bytes in both configurations.
Each shared configuration passes 41 bounded comparisons and rejects four changed compiled instructions.
Three negative checks change physical copies of COFF objects and retain their relocations.
Both shared archives contain exactly one definition for each of 28 new and canonical providers.
All twelve new table and state views remain undefined in both archives.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.

Numerical matrix cases cover signed-zero angles only, not general FSINCOS results or extended precision.
The `80000000` count case covers two callback entries, not the complete loop.
Allocator, exit-list, OpenGL, and compiler-runtime internals remain explicit proof boundaries.
Arbitrary physical frames, faults, concurrency, and runtime equivalence remain unproven.
No original binary, provider, or new runtime fixture runs.

## Effects texture lifecycle

Four complete renderer bodies add 1,123 native bytes, 387 instructions, and 35 calls.
The graphics total becomes 694 bodies: 440 renderer bodies and 254 main-executable bodies.
No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `1000C9A0..1000CA46` | `load_ogl_effect_textures_1000c9a0` | 167 |
| `1000CA50..1000CC0A` | `load_ogl_effect_sequence_1000ca50` | 443 |
| `1000CC10..1000CCB1` | `release_ogl_effect_textures_1000cc10` | 162 |
| `1000DF80..1000E0DE` | `load_ogl_skidmark_texture_1000df80` | 351 |

The actual resource factory calls the effects and skidmark loaders at `100503A5` and `100503B0`.
The factory remains unrecovered and uncounted. The renderer bind stays indirect through its actual slot `F4`.
The source retains the actual incoming output word, ordered image stores, and pending formatter and file-open arguments.
It retains 66-byte image allocations, per-call file import reads, partial failures, cleanup gaps, and late deletion reads.
The sequence and skidmark loaders use exact 52-byte and 16-byte scratch records.

Private evidence remains in `.local/graphics/resource-factory`, including complete exports, `proposal.md`, and `freeze.md`.
Both shared configurations pass complete new-object code, relocation, helper, scratch-metadata, typed-interface, and source-timestamp checks.
The decoder joins genuine internal compiler labels while retaining RTC-data boundaries and complete branch checks.
Each shared configuration passes 111 bounded comparisons and rejects four changed compiled instructions.
Three mutations change physical COFF copies. Nine new and canonical providers remain unique in both archives.

Ten literal views and the native variadic formatter remain undefined. No host formatter or Main CRT alias replaces them.
Formatter fixtures cover supplied decimal indices less than 100 only. Image, bind, destruction, and release internals remain provider boundaries.
Two damaged-provider alias cases cover prefixes only and stop at the next affected provider entry.
The source retains the native unbounded filename buffer. Arbitrary overflowing names, private-frame aliases, faults, and runtime equivalence remain unproven.
Both shared builds, import-gated Debug checks, and all six SafeSEH entries pass.
No original binary, provider, or new runtime fixture runs.

## Formatter output backend

Seven complete renderer bodies add 648 native bytes, 246 instructions, and fourteen calls.
The graphics total becomes 701 bodies: 447 renderer bodies and 254 main-executable bodies.
No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `1005C054..1005C088` | `ogl_output_character_1005c054` | 53 |
| `1005C089..1005C0B9` | `ogl_repeat_character_1005c089` | 49 |
| `1005C0BA..1005C0F1` | `ogl_output_span_1005c0ba` | 56 |
| `1005C6FC..1005C813` | `ogl_flush_character_1005c6fc` | 280 |
| `10061CE2..10061D0A` | `ogl_descriptor_terminal_10061ce2` | 41 |
| `1006221D..10062260` | `ogl_allocate_stream_buffer_1006221d` | 68 |
| `10062145..100621A9` | `ogl_seek_descriptor_10062145` | 101 |

The native formatter engine calls the three output helpers. Its wrapper calls the flush at `10059E74`.
The buffer allocator also has callers at `100623E1` and `100624B0`. The terminal reader has another caller at `1005B864`.
At that checkpoint, the engine and wrapper remained unresolved, without host formatting replacements.

C++ retains stream flags, signed count gates, partial writes, buffer failures, actual incoming-word accesses, and complete EAX results.
The unbuffered flush passes its actual incoming character word to the descriptor writer.
Its actual second argument becomes the write-count scratch word.
The seek retains all five outgoing words through unlock and reads distance and origin after lock.
Character reads retain their native byte widths. The final flush result reads the complete DWORD before its byte mask.

Private evidence remains in `.local/graphics/formatter-backend`, including `freeze.md`, `abi.cpp`, and `check.py`.
Both shared configurations pass complete new-object executable-byte, relocation, branch, cleanup, source-timestamp, and incoming-word checks.
Exact private ABI probes cover all seven entries and their canonical direct providers.
Each shared configuration passes 132 bounded comparisons and rejects three physical copied-COFF mutations.
Seven comparisons additionally compose five existing canonical bodies, totaling 217 native bytes.
Both archives retain fifteen unique canonical providers. The two new state views and native formatter remain undefined.

The bad-descriptor flag and buffer-request views claim no storage extent or new owner.
Heap retry, TLS production, locking, descriptor write, OS-error mapping, and Win32 internals remain explicit provider boundaries.
The comparisons retain actual public packet accesses and defined external writes, not every private compiler read or possible alias.
Arbitrary physical frames, uninitialized ambient bytes, fault behavior, and runtime equivalence remain unproven.
Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
No original binary, provider, or new runtime fixture runs.

## Native formatter engine

Nine complete renderer bodies add 2,365 native bytes, 807 instructions, and 38 calls.
The graphics total becomes 710 bodies: 456 renderer bodies and 254 main-executable bodies. No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `10059E2E..10059E7F` | `format_ogl_effect_name_10059e2e` | 82 |
| `1005B913..1005C033` | `ogl_format_stream_1005b913` | 1825 |
| `1005C0F2..1005C0FE` | `ogl_format_argument_1005c0f2` | 13 |
| `1005C0FF..1005C10E` | `ogl_format_argument64_1005c0ff` | 16 |
| `1005C10F..1005C11C` | `ogl_format_argument16_1005c10f` | 14 |
| `10061D0B..10061D63` | `ogl_format_wide_character_10061d0b` | 89 |
| `10061D64..10061DCC` | `ogl_convert_wide_character_10061d64` | 105 |
| `1005A3A0..1005A407` | `ogl_format_unsigned_divide_1005a3a0` | 104 |
| `10061DD0..10061E44` | `ogl_format_unsigned_remainder_10061dd0` | 117 |

The effects loader now calls the genuine variadic formatter. No host printf or Main CRT alias replaces it.
C++ retains the parser, conversions, padding, loops, and unsigned word algorithms.
Narrow instruction fragments retain actual incoming words, pending arguments, ambient reads, and hardware DIV and MUL operations.
The engine retains its 584-byte scratch record. The wrapper retains its separate 32-byte stream with only four initialized words.
The argument readers retain cursor updates, read order, and the WORD result's upper address bits.

The locale wrapper captures its decrement provider after increment and retains that provider across subsequent calls.
The converter uses its actual output-pointer word as Windows used-default scratch and its actual character word as WCHAR input.
The wrapper stores its result into the actual second argument word before its final callback, then reloads that word.
Float callback slots retain their existing trap owners and startup publications. The engine does not assume completed startup.

Private evidence remains in `.local/graphics/formatter-engine`, including `freeze.md`, `abi.cpp`, and `check.py`.
Both shared configurations pass complete new-object byte, relocation, helper, branch, scratch-layout, interface, cleanup, and recursive-header checks.
Each configuration passes 460 bounded comparisons and rejects four physical copied-COFF mutations.
The comparisons compose all sixteen formatter bodies, plus existing strlen, float dispatch, trim, and decimal insertion bodies.
The unchanged backend also passes its separate 132 comparisons and three physical mutations in both configurations.
Thirty providers remain unique in both shared archives. Fourteen existing state owners retain their native initial bytes and relocations.

Cases reach 806 of 807 new native instructions. A finite table check excludes the remaining jump under parser states zero through seven.
Complete byte and branch checks still include that jump at `1005BC10`.
An independent integer oracle checks the bounded quotient and remainder cases.
The proof retains actual packets, defined scratch writes, public-word accesses, callback changes, results, saved registers, and cleanup.
Mutation rejection includes assertion or interpreter exceptions, not only normally returned differences.

Three new views at `100674F0`, `10072960`, and `10072964` remain undefined and unsized.
The two backend views and null-string pointees also remain unresolved. No classification-table or literal owner enters this batch.
Float conversion, Windows conversion, heap, TLS, locks, and low-I/O internals remain explicit supplied-provider boundaries.
Ambient bytes, arbitrary aliases, general floating-point conversion, overflows, fault delivery, and runtime equivalence remain unproven.

Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
The saved codec objects and scripts retain their exact hashes after this build.
The renderer still cannot link as a complete replacement. No original binary, provider, or new runtime fixture runs.

## Resource-reader cache

Nine complete renderer bodies add 1,286 native bytes, 457 instructions, and 23 calls.
They recover reader acquisition, unsigned-key lookup, insertion, node cleanup, and cache initialization and finalization.
The graphics total becomes 719 bodies. This batch adds no data owner or import.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `10005F70..1000608B` | `acquire_ogl_resource_reader_10005f70` | 284 |
| `10006150..10006192` | `find_ogl_resource_reader_10006150` | 67 |
| `100061A0..100063D3` | `insert_ogl_resource_reader_100061a0` | 564 |
| `10006090..10006095` | `get_ogl_resource_reader_registry_10006090` | 6 |
| `10006420..100064AA` | `clear_ogl_resource_reader_subtree_10006420` | 139 |
| `100064B0..100064D8` | `get_ogl_resource_reader_allocator_100064b0` | 41 |
| `10005E60..10005E80` | `initialize_ogl_resource_reader_cache_10005e60` | 33 |
| `10005E90..10005E9B` | `register_ogl_resource_reader_cleanup_10005e90` | 12 |
| `10005EA0..10005F2B` | `destroy_ogl_resource_reader_cache_10005ea0` | 140 |

The source retains actual incoming-word addresses, late callback reads, ordered tree writes, mirrored rotations, and wrapped counts.
Acquisition captures the reader before its name callback. Lookup and insertion overwrite its actual first argument word.
Insertion reads the pair after allocation and node initialization. It captures the root before the count and output stores.
Cleanup reads the right child after left recursion. It retains callback-sensitive guard reloads and frees nodes before decrementing the live count.
The finalizer preserves its one-time guard and does not release node payloads.

The factory at `10050270` calls acquisition at `100502FB` and subtree cleanup at `10050322` and `10050337`.
Its actual renderer-table cell at `10065B14` has a relocation. Publications at `10012818` and `100128D5` identify that table.
The factory remains unrecovered. The startup entry at `10005E50` remains uncounted caller evidence.
The finalizer has complete reachable decoded bytes and explicit callback registration, despite its missing Ghidra function record.

Private evidence remains in `.local/graphics/resource-cache`, including `audit.py`, `return-use.md`, `freeze.md`, and `check.py`.
The native audit checks every byte, direct target, function boundary, and all fourteen subtree-cleanup call sites.
Those typed callers do not consume residual EAX. Only subtree cleanup and the exit finalizer omit residual-EAX equivalence.
That decision does not promise ambient-register identity to arbitrary callees.

Both shared configurations pass full executable-byte, relocation, helper, branch, interface, cleanup, and recursive-header checks.
Each configuration passes 1,236 bounded comparisons with three distinct saved-register seeds.
An independent tree check validates ordering, parents, counts, payloads, root color, and equal black heights after each insertion.
Four physical copied-object mutations per configuration return normally with changed observations. Faults or interpreter exceptions do not count as detection.
Twenty-one function providers remain unique in both archives. The existing five-byte `Node` label retains its canonical owner.

Cases visit 454 of 457 new native instructions.
The unvisited instructions at `1000629C`, `10006347`, and `1000634A` belong to alternate inner-rotation parent arms outside the valid-tree cases.
Static checks include those instructions. This is not complete branch coverage or malformed-tree equivalence.
The comparisons retain ordered external writes, actual public-word accesses, provider packets, results, saved registers, and stack cleanup.
They normalize only the explicitly passed eight-byte pair window, without imposing the original private scratch offset on C++.

Views at `10075C44`, `10075C58`, `10075C5C`, `10194120`, and `10194139` remain undefined and unsized.
No empty registry, cache storage, or allocator extent is invented.
Virtual name, creation, deletion, memory imports, ordinary exit-list append, resize, locale internals, and compiler checks retain explicit proof boundaries.
Selected cases compose the actual exit-list append and lock wrappers. The Debug field-copy boundary covers exactly four valid bytes.
General reads, private-frame aliases, arbitrary providers, fault delivery, concurrency, and runtime equivalence remain unproven.

Both shared builds, import-gated Debug checks, all six SafeSEH entries, and repository privacy pass.
The codec structure checks and preserved input hashes also pass after the build.
The complete renderer and game remain unlinked. No original binary, provider, or new runtime fixture runs.

## Renderer allocation packet correction

The existing wrapper at `10001000..1000101C` retains its 29 native bytes, eleven instructions, and one call.
This correction adds no recovered body, data owner, or import. Its public variadic cdecl interface stays unchanged.
The source now passes the actual incoming size-word address to the canonical allocation bridge.
It reloads that word before it removes the two provider arguments, then applies the original nonzero-status mask.
Trailing caller words retain their actual positions. The source does not add a fallback allocation or initialize an unwritten output.

The earlier Debug object passed a local copy and left the actual size word unchanged.
Release reused the argument word, but loaded it after cleanup. That optimizer behavior did not establish a stable native packet contract.
The correction retains a normal compiler frame around the small argument-and-result instruction sequence.

Private evidence remains in `.local/graphics/renderer-allocation-packet`, including `freeze.md`, `audit.py`, and `check.py`.
The fresh whole-DLL scan finds fourteen direct callers, matching the exported references.
Both shared configurations pass complete selected-object byte, relocation, interface, frame, cleanup, and recursive-header checks.
Each passes 256 comparisons and two physical copied-object mutations that return normally with changed observations.
The separate old Debug fixture rejects its local output pointer at the provider boundary. It receives no normal-return mutation credit.

Cases cover one-word, five-word, and ten-word supplied packets, full status patterns, output writes, callback aliases, and two saved-register seeds.
The ten-word fixture represents retained adjacent packets, not execution of their complete native caller.
Allocator internals, general private frames, faults, threads, unwinding, and runtime equivalence remain unproven.
Both builds, three unique archive providers, import-gated Debug checks, all six SafeSEH entries, and repository privacy pass.
Both codec structure checks and preserved input hashes also pass. No original executable, DLL, or provider runs.

## Resource hierarchy

Five complete bodies recover resource hierarchy construction, recursive building, bounds merging, deletion, and partial-failure cleanup.
The native spans contain 1,683 bytes, 595 instructions, and 32 calls.

| Native range | Recovered entry | Bytes |
| --- | --- | ---: |
| `10053680..10053987` | `rebuild_ogl_resource_hierarchy_10053680` | 776 |
| `10055F50..10056175` | `build_ogl_resource_hierarchy_10055f50` | 550 |
| `10055F00..10055F42` | `construct_ogl_resource_hierarchy_10055f00` | 67 |
| `10056E30..10056E8D` | `delete_ogl_resource_hierarchy_10056e30` | 94 |
| `100218B0..10021973` | `merge_ogl_resource_bounds_100218b0` | 196 |

The rebuild body retains a contiguous 28-byte scratch record and its two pending allocation packets.
It captures both raw output words before cleanup, including ambient failure outputs, then applies the native nonzero masks.
The two packets remain pending until their single sixteen-byte cleanup.
The five-word allocation wrappers retain their real incoming size word and the ordered ownership-flag stores.
The recursive builder can overwrite its actual incoming count word through the second allocation.
It retains the earlier split, remaining count, late pointer reads, and partial-failure state.

The constructor leaves its native gaps untouched. Leaf copies perform seven forward DWORD reads and writes, including padding.
Deletion captures ownership bytes at their native epochs and reloads the actual public flag byte after child callbacks.
Bounds merging retains six x87 load, compare, and status epochs, including unordered comparisons.
Its initial-copy path captures both final source words before either destination store.
The void result is bounded by the audited 38 typed callers, not an arbitrary residual-register guarantee.

The existing initializer at `10015920..10015938` also receives a zero-count correction.
Its memset previously emitted an external call in Debug and widened SIMD stores in Release.
It now performs six ordered volatile DWORD stores and one volatile byte store, matching the native write sequence.
The other two primitive bodies and the public void interface remain unchanged.
All eighteen direct initializer calls match the fresh reference inventory, with no direct tail jump.
Their bounded EAX windows end at complete replacement or an audited typed call.
This evidence does not preserve arbitrary ambient EAX through later providers.

Private evidence remains in `.local/graphics/resource-hierarchy`, including `freeze.md`, both caller audits, and the root shared record.
Both shared configurations pass complete selected-code, helper, padding, interface, cleanup, branch, and recursive-header checks.
Relocations bind actual COFF fields, kinds, symbols, and encoded addends to LLVM records.
Separate bounded checks retain RTC and CodeView metadata without treating those bytes as executed game instructions.
Each configuration passes 107 composed comparisons and five physical object mutations that return normally with changed observations.
Cases visit all 595 instructions in the five new native bodies. This is not every path combination.
Two relocation negatives and three debug-metadata negatives receive structural rejection credit only.

Cases compare ordered external reads and writes, full non-void results, incoming words, pending packets, and preserved registers.
They include failures, null outputs, high-bit nonzero statuses, overlapping leaf copies, count-word aliases, late roots, and child-callback changes.
Actual canonical allocation, initialization, and memory bridges remain composed code.
RTS allocation, free imports, and supplied external child deletes remain opaque typed boundaries.
The hierarchy table fixture binds its actual destructor slot without creating a production table owner.

Three table and literal views remain undefined and unsized. No owner or import enters the count.
Both builds, eleven unique archive providers, import-gated Debug checks, all six SafeSEH entries, and repository privacy pass.
Physics structure and preserved input hashes also pass.
The graphics total becomes 724 bodies: 470 renderer bodies and 254 Main bodies. The project total becomes 3,838.

Unwritten failure outputs remain ambient, not equal private bytes across compiler frames.
The typed ABI assumes a clear direction flag and the FP comparison starts with an empty x87 stack.
Signaling NaNs, unmasked FP exceptions, general status preservation, private-frame aliases, faults, threads, and unwinding remain unproven.
The complete resource factory, renderer, and game remain unresolved or unlinked. No original executable, DLL, provider, or new runtime fixture runs.

## Resource partition

Four complete renderer bodies add 1,588 native bytes, 557 instructions, and 21 calls.
They recover partition construction, recursive building, paired-array partitioning, and deletion.

| Native range | Recovered entry | Bytes |
| --- | --- | ---: |
| `10055A60..10055AA2` | `construct_ogl_resource_partition_10055a60` | 67 |
| `10055AB0..10055EF6` | `build_ogl_resource_partition_10055ab0` | 1095 |
| `10056DD0..10056E2D` | `delete_ogl_resource_partition_10056dd0` | 94 |
| `10057310..1005745B` | `partition_ogl_resource_pairs_10057310` | 332 |

The recursive builder retains both pending allocation packets and their single sixteen-byte cleanup.
It captures raw output words before cleanup and applies the full nonzero-status masks.
Child allocations reuse the actual incoming bounds and count words. Later reads retain their native callback epochs.
The builder selects the depth's low bit. The standalone partition instead uses the selector's nonzero low byte.
Their pivot searches and two ordered passes remain separate native algorithms.

The constructor retains nineteen ordered stores and leaves its gaps untouched.
Leaf copies retain seven forward DWORD reads and writes, including overlapping copies and padding.
Deletion captures each ownership byte at its native epoch and reads the actual deletion flag after both child callbacks.
Failed child allocation retains the native temporary-array leak. Recursive failure instead frees both temporary arrays.
No additional argument rejection, fallback allocation, or zero initialization enters the source.

Private evidence remains in `.local/graphics/resource-partition` and `.local/graphics/resource-partition-shared`.
The accepted fresh exports bind complete native bytes, instruction addresses, references, and the distinct table-publication word.
The paired proof reads the actual shared objects and production sources, with no private-object fallback.
Actual MSBuild command, read, write, and item records bind every source, object, and recorded compiler input.
Recursive quoted-header checks, exact hashes, timestamps, and unchanged inputs pass before and after the proof.
An isolated ABI fixture uses the production header instead of its private sibling.

Both shared configurations pass 92 composed comparisons and four normally returning physical copied-object mutations with different observations.
Cases visit all 557 selected native instructions. This does not prove every path combination.
They cover both axis contracts, full statuses, failure cleanup, null outputs, public aliases, overlapping copies, and late deletion callbacks.
Actual CALL and tail ownership checks retain the expected return PC, physical stack position, packet words, ECX/EDX, and typed cleanup.
Two relocation negatives and ten corrupt or lost packet/return diagnostics per configuration receive structural credit only.
Whole-object checks retain code, helpers, padding, exact interfaces, physical relocation fields, and typed RTC/CodeView metadata.

A separate null-object check corrects an unused proof cleanup entry for the existing cdecl release primitive.
It requires plain RET and the defined AL result, not an ambient full-EAX result. This adds no recovered body.
The actual initializer, bounds merge, and memory bridges remain composed canonical code.
RTS allocation/free and external child deletion remain explicit typed proof boundaries.

Both archives retain ten unique canonical providers. The new table view at `100673AC` remains undefined and unsized.
No owner or import enters this batch. One source entry enters CMake.
Both builds, the earlier hierarchy and scalar comparisons, import-gated Debug checks, SafeSEH, codec structure, preserved inputs, and privacy checks pass.
The graphics total becomes 728 bodies: 474 renderer bodies and 254 Main bodies. The project total becomes 3,852.

The proof uses one saved-register seed, a clear direction flag, an empty x87 stack, and masked floating-point exceptions.
Signaling NaNs, arbitrary status preservation, general private-frame aliases, faults, threads, unwinding, and runtime equivalence remain unproven.
The complete resource factory, second rebuild consumer, transform branch, renderer, and game remain incomplete.
No original executable, DLL, provider, or newly compiled fixture runs.

## Resource partition rebuild and transforms

Four complete renderer bodies add 1,803 native bytes, 587 instructions, and 39 calls.
The rebuild is a second partition consumer, not the complete resource factory.

| Native range | Recovered entry | Bytes |
| --- | --- | ---: |
| `100531E0..10053670` | `rebuild_ogl_resource_partition_100531e0` | 1169 |
| `10021980..10021B55` | `transform_ogl_resource_bounds_10021980` | 470 |
| `10058100..1005819F` | `transform_ogl_vector_10058100` | 160 |
| `1001E490..1001E493` | `read_ogl_resource_filter_1001e490` | 4 |

The rebuild retains the native allocation packets, late pointer reads, full status masks, and partial-failure cleanup.
Its filter reads the complete DWORD at resource offset `0x38`, not a Boolean byte.
The bounds transform captures all eight corners before it clears the active byte.
It retains the native matrix operation order, translation order, comparison epochs, and ordered result stores.
The vector transform keeps separate in-place and out-of-place paths. Its full EAX result is the captured input pointer.
Small x87 helpers retain extended intermediate values until each native DWORD store.
The void bounds interface follows the actual caller's unused result; it does not promise ambient raw EAX.

Private evidence remains in `.local/graphics/resource-partition-rebuild` and `.local/graphics/resource-partition-rebuild-shared`.
Fresh exports and independent PE decoding bind all four complete native ranges.
The accepted 417-file private proof remains unchanged.
The separate paired adapter reads actual shared objects and production sources, with no private-object fallback.
Actual MSBuild records bind source files, objects, compiler commands, headers, and unchanged inputs before and after the proof.
An isolated compile checks the production header and supplies no executable code.

Both configurations pass 118 exact finite comparisons and four normally returning physical copied-object mutations with different observations.
Cases visit all 587 native instructions and 89 feasible directions at 45 conditional sites.
The remaining signed direction is infeasible under the byte-bound positive-count and preserved-register argument. It receives no execution credit.
CALL, tail, and return checks retain physical packets, return PCs, stack positions, cleanup, and saved registers.
Twelve deliberately corrupt packet or return cases per configuration receive rejection credit only.
Whole-object checks retain helper code, padding, physical relocation fields, interfaces, and separate typed metadata.
Debug has three metadata or relocation controls. Release has two. The actual object hashes bind these different inventories.
Both configurations also reject a wrong physical FP capture width. These controls do not receive normal-return credit.

The comparison composes the existing partition builder, deletion body, bounds merge, allocation wrapper, initializer, and memory bridges.
RTS allocator internals and the old root's external delete remain explicit typed boundaries.
The finite arithmetic requires PC64, round-to-nearest-even, masked exceptions, and an empty x87 entry stack.
Its exact intermediate values require at most 64 significand bits. This is not a general hardware floating-point proof.
The cases retain one saved-register seed and explicit ambient records for zero-sized sorted arrays.
They do not establish arbitrary aliases, real allocator ownership, private-frame access, hardware status, TOP, exceptions, faults, threads, or unwinding.

Both archives retain fifteen unique canonical graph providers.
The new literal views at `1007247C` and `10072484` remain undefined and unsized. No owner or import enters the batch.
Both builds, import-gated Debug checks, six SafeSEH entries, preserved codec inputs, and repository privacy pass.
The actual objects, source inputs, build records, and archives have local snapshot copies.
The graphics total becomes 732 bodies: 478 renderer bodies and 254 Main bodies. The project total becomes 3,864.
The factory, renderer, and game remain incomplete or unlinked. Runtime equivalence remains unproven.
No original executable, DLL, provider, or newly compiled fixture runs.

## Resource factory lists

Three complete renderer bodies add 566 native bytes, 191 instructions, and thirteen calls.
These bodies do not recover the complete factory at `10050270` or its table.

| Native range | Recovered entry | Bytes | Instructions |
| --- | --- | ---: | ---: |
| `100525D0..10052788` | `populate_ogl_resource_factory_lists_100525d0` | 441 | 146 |
| `10042FC0..1004302F` | `insert_ogl_resource_list_10042fc0` | 112 | 41 |
| `1004AC10..1004AC1C` | `read_ogl_resource_list_flag_1004ac10` | 13 | 4 |

Population retains its actual incoming word as the payload cell for all five insertion sites.
Its first count is an early capture. Its second count has a conditional scratch reload. Its third count reloads late.
Insertion retains four distinct epochs: the payload pointer, payload value, position pointer, and position value.
The payload pointer precedes the node clears. The position pointer precedes the payload store, but its value follows that store.
The source retains the native failure state without rollback, extra rejection, or additional zero initialization.
The flag reader defines the complete DWORD result with `AND EAX,1`.

Narrow entry wrappers retain the actual public-word frames. The algorithms use readable C++ helpers.
The existing reference increment and both resource rebuilds remain composed canonical code, with no additional recovery credit.
Population accepts each rebuild only when its complete scalar result equals one.

Private evidence remains in `.local/graphics/resource-factory-lists`, with fresh exports, independent decoding, and the unchanged 1,238-file evidence set.
The accepted shared adapter is `.local/graphics/resource-factory-lists-shared-v2`.
Its reports bind actual production sources, twenty shared objects, and isolated production-header ABI compiles.
Whole-object checks cover 6,720 Debug instructions and 2,934 Release instructions across ten source units.
They retain helper code, padding, physical relocation fields, typed metadata, public frames, packets, and return ownership.

Both configurations pass fifty composed comparisons and four normally returning physical copied-object mutations with different observations.
Cases visit all 191 selected native instructions and all 34 directions at seventeen conditional sites.
Separate guard diagnostics retain 25 Debug and 24 Release rejections, plus three normally returning outside-write cases.
FP checks retain six Debug and nine Release bodies, four literal x87 regions, capture widths, and operation order.
Flag checks retain the native graph and 47 Debug or 43 Release typed-return continuations.
These finite cases do not prove every path combination.

The first shared structural run failed because its expected metadata controls did not match the actual Release objects.
The failed objects and reports remain preserved. A separate physical inventory binds the rebuilt objects to 39 explicit controls.
Debug rejects 26 malformed metadata or relocation records. Release rejects thirteen.
Each configuration also rejects one wrong FP width. The namespace check rejects a forced duplicate.
These rejections receive structural credit only, not normal-return mutation credit.

Separate archive evidence remains in `.local/graphics/resource-factory-list-shared-supplement/root-gate-v5-01`.
Two actual normal compiler groups bind all twenty source/object records and their ordered options.
The evidence retains command, read, write, item, recursive-header, compiler-identity, timestamp, and unchanged-input records.
One exact diagnostic-only option difference remains explicit. No other ordered option leaves the comparison.
Both archives retain 34 unique providers, including eleven incidental exports with no new execution credit.
All ten selected object members match their actual files byte for byte.

Six unsized views remain ownerless across both archives.
The name at `1007196C` instead retains its existing canonical mutable 22-byte owner in `ogl_compiled_state_data.obj`.
Its complete member, source, header, recorded inputs, and physical native bytes match separately.
That older data object receives no fresh twenty-object compiler-invocation claim. No new owner or import enters the batch.
One source entry enters CMake.

Both normal builds, import-gated Debug checks, all six SafeSEH entries, preserved codec inputs, and repository privacy pass.
The accepted local snapshot contains 325 exact copies and retains 688 unchanged input records, without copying original assets.
The graphics total becomes 735 bodies: 481 renderer bodies and 254 Main bodies. The project total becomes 3,876.

The proof retains explicit allocator and external-delete boundaries, finite aliases, a clear direction flag, and one saved-register seed.
FP comparisons require PC64, round-to-nearest-even, masked exceptions, and an empty x87 entry stack.
Hardware status, TOP, arbitrary private-frame aliases, allocator ownership, faults, threads, unwinding, and runtime equivalence remain unproven.
The complete factory, renderer, and game remain incomplete or unlinked. No original executable, DLL, or provider runs.

## Archive mip-flag getter

`read_ogl_archive_mip_flag_10001230` recovers the complete four-byte `Archive::isMustLoadMips` body at `10001230..10001233`.
The original export has ordinal 33 and target RVA `1230`.
It reads one byte at receiver offset `0A`, places that raw value in AL, and returns with plain RET.
It preserves the upper EAX bits, all other registers, and flags. It does not normalize the byte to zero or one.
The historical Boolean export name does not establish a Boolean field invariant.

The readable source uses one volatile byte expression, without assembly, a helper, a class replica, or a new storage owner.
Scoped MSVC pragmas retain the native leaf contract in Debug and restore command settings after the function.
The first helper-based draft remains private because its Debug code changes upper EAX bits and flags and calls an unresolved runtime checker.
The direct-read draft passes separate private compiler stages before shared adoption.

Both normal library builds pass with zero warnings and errors.
Each complete shared executable section matches the original four bytes, without calls, relocations, frames, or undefined symbols.
The Debug register-range record binds ECX over getter offsets zero through four, with exact indexed section-relative and section relocations.
That fixed metadata check supplies no general acceptance of unknown records.
Each archive contains one unique physical getter provider that matches its complete object.

The first archive check stops on changed MASM object payloads. Its failed evidence remains intact.
A separate complete comparison finds eleven objects per configuration with changes only in their COFF timestamp fields.
Every other byte in those objects matches. All 1,687 other previous member payloads per archive remain exact.
The final snapshot preserves 3,524 selected build files, and independent reads match all 7,048 current source/copy identities.
Excluded top-directory identities remain unchanged. This bounded snapshot does not prove complete external-write coverage.

Private evidence remains in `.local/graphics/archive-mip-flag-shared-v1` and the separate private candidate and metadata packets.
The graphics total becomes 736 bodies: 482 renderer bodies and 254 Main bodies. The project total becomes 3,887.
The compiled namespace symbol does not publish the historical DLL export.
Complete receiver lifetime, caller coverage, linked export mapping, renderer replacement, and whole-game compatibility remain unproven.
No behavioral fixture, original code, or recovered runtime runs for this getter.

## Archive mip-flag setter

`set_ogl_archive_mip_flag_10001240` recovers the complete ten-byte `Archive::setMustLoadMips` body at `10001240..10001249`.
The original export has ordinal 39 and target RVA `1240`.
It reads the raw public argument byte once, stores that byte at receiver offset `0A`, and returns with four-byte argument cleanup.
AL retains the captured byte. Upper EAX bits, the other registers, and all flags remain unchanged.
The source return type describes this raw AL effect, not the historical void method declaration.

The readable source adds one function and declaration to the existing getter unit, without assembly, helpers, storage, or CMake changes.
A setter-only frame-omission pragma removes the extra saved-EBP accesses. The existing trailing pragmas restore command settings.
The first private draft remains rejected: an aliased receiver store can overwrite saved EBP before its restore.
The native body has no such saved slot. The correction retains the native byte accesses without a disjoint-receiver assumption.

Both normal library builds pass with zero warnings and errors.
Both complete setter bodies match `8A44240488410AC20400`. Both getter bodies retain `8A410AC3`.
Static checks cover all executable bytes, the twelve Debug padding bytes, symbols, relocations, and exact typed metadata instances.
Neither object contains a helper, undefined symbol, code relocation, or RTC section.
External PDB type graphs and frame-program evaluation remain outside these fixed checks.

The first shared audit stops because the old reader requires file bytes for large uninitialized `.bss` sections in unrelated members.
A separate audit uses the pinned LLVM symbol reader for the archive census and leaves the old COFF reader unchanged.
Each archive contains 1,699 members and one physical provider for each leaf in the exact current object.
All 1,698 other member payloads per archive remain byte-identical. No timestamp-only exception is necessary at this checkpoint.
The failed audit and the earlier build-wrapper preflight failure remain intact.

The final snapshot preserves all 3,524 selected build files.
Independent inspection matches all 7,048 current source/copy lengths, timestamps, and hashes, plus 54 qualification inputs.
All six excluded top-directory identities remain unchanged. This bounded scope does not establish complete external-write coverage.
Private evidence remains in `.local/graphics/archive-mip-flag-setter-shared-v2` and the earlier private setter packets.
The shared qualification SHA-256 is `416236f99a24f3a6398f96fd65c8ada901fabaeb8b18955ae4b444088c3fef95`.

The graphics total becomes 737 bodies: 483 renderer bodies and 254 Main bodies. The project total becomes 3,888.
No new behavioral fixture, original executable, provider, or recovered runtime runs.
The namespace symbol does not publish the historical DLL export. Caller coverage, receiver lifetime, component boundaries, and complete renderer replacement remain unproved.

## Private slot 038 configuration probe

Four isolated compiler calls succeed for the method at `100147F4` and callback at `1001486F`.
The method emits 254 Debug bytes and 99 Release bytes, versus 102 native bytes.
Both configurations preserve the required late full-DWORD mode read. Each method object also contains an eleven-byte field helper.
The Debug callback matches all five native bytes. Release omits its native frame and emits three bytes.

Independent inspection matches all 52 current input identities and reads every executable section directly from the COFF objects.
Debug helper calls, runtime checks, and receiver captures differ. Release registers, callback inputs, and argument-relative read order differ.
At that checkpoint, both method byte gates fail. Those candidate objects remain private and uncounted.
The current complete behavioral recovery is described in the window configuration section above.

Evidence remains in `.local/graphics/renderer-slot038-private-compile-v1/inspection-01`.
The detailed report SHA-256 is `3b950739b4859c907c4b9c6cfe9e39d4dbb1defc1afb653a70d3e09c3afa0fc5`.

Window ownership, complete table extent, metadata, provider behavior, and drop-in compatibility remain unproved.
The earlier census retains its failed identity gate. No original runtime runs.

## Configuration callback

`ogl_configuration_callback_1001486f` recovers the complete native empty body at `1001486F..10014873`.
Its five bytes are `558BEC5DC3`, with SHA-256 `7178bc05f1e5707e6c3dae3e068488f3df05d53b0e5eb728edd1abc56533f087`.
The retained Ghidra catalog identifies this separate five-byte function. The native configuration method calls it directly and passes its address to `SendMessageA`.
This function is distinct from the shutdown entry at `10014874`. Its descriptive source name does not establish the original callback name or external contract.

The source adds one declaration and an empty C++ body to an existing source unit.
Scoped compiler pragmas retain the native saved-EBP frame in both configurations and restore the command settings after the function.
The body preserves the original stack access and register/flag effects. Its empty behavior is native evidence, not a stub or approximate model.
There is no new assembly, helper, storage owner, import, CMake entry, or runtime fixture.

Both normal library builds pass with zero warnings and errors. Both callback bodies match all five native bytes without code relocations.
The existing one-byte exit callback remains exact. Complete executable coverage includes fifteen Debug `CC` padding bytes and no Release padding.
Each archive contains 1,699 members, one physical callback provider, and 1,698 byte-identical other member payloads.
The selected archive member equals its complete current object.

The Debug object's existing RTC sections and two unresolved RTC symbols remain unchanged. Release has no undefined symbols.
The Debug procedure and frame records describe five code bytes, no local variables or parameters, and a three-byte prologue.
These fixed observations do not qualify external PDB type graphs, frame-program evaluation, or complete metadata semantics.
The final snapshot preserves all 3,524 selected files. Independent inspection matches all 7,048 source/copy identities and 28 qualification inputs.
All six excluded top-directory identities remain unchanged. This bounded capture does not establish complete external-write coverage.

Private shared evidence remains in `.local/graphics/configuration-callback-shared-v1`.
The qualification SHA-256 is `785afe096d24020d85f5f8a84b04545b66d124064013299e2f2df15b316d24fe`.
Native bytes and the typed catalog remain separate from the source-built objects. No original assets enter the repository.
The graphics total becomes 738 bodies: 484 renderer bodies and 254 Main bodies. The project total becomes 3,890.

The related direct-access method probe emits 92 identical code bytes in both configurations, versus 102 native bytes.
Its receiver capture and public-read order improve, but residual registers, flags, callback/API entry states, and the alternate epilogue still fail.
That method remains private and uncounted. Its review SHA-256 is `cd4939bf294f4a2b47169ff6639f8353bfecffe690c563a99524b8f4d99281bc`.

A later speed-preference probe emits 99 identical code bytes in both configurations.
Both exits now use the native `MOV ESP,EBP`, `POP EBP`, and `RET 20` sequence.
The full method still fails. Its late window read now precedes three argument pushes, unlike the native read at `10014843`.
This changes the stack state at that read and its order relative to push faults.
Register, flag, callback-entry, and API-entry differences also remain.
The separate callback retains its five native bytes. Neither method object receives recovery credit.

Private evidence remains in `.local/graphics/renderer-slot038-speed-epilogue-candidate-v1/inspection-v2`.
The report SHA-256 is `896aac7502637c5d83582c09edfff6084a366a1d0b523e0af4ded8368b0ac946`.
Independent inspection matches 88 input identities and 37 output identities.
The earlier duplicate-path failure remains separate. No compiler retry, normal adoption, or runtime run follows.

A private void-return variant removes the extra post-callback XOR, but creates another return-state mismatch.
Both complete objects contain 97 identical code bytes and 34 instructions.
The no-call path now leaves the raw mode in EAX instead of the published window.
The empty callback also retains the receiver in EAX instead of native zero.
The API entry, mask, flags, late window-read order, and duplicate epilogues still fail the complete method gate.
The variant remains private and uncounted.

Its report also corrects the earlier speed-preference instruction count: the complete 99-byte method contains 35 instructions, not 39.
The earlier report remains unchanged. The native method contains 35 instructions. Its separate callback contains four.
Evidence remains in `.local/graphics/renderer-slot038-void-return-candidate-v1/inspection-v1`.
The report SHA-256 is `7439fd773b255f37c758c441326419dfda04f618d317ad6a74c781fda2277027`.
Independent inspection matches 84 selected inputs, 22 retained artifacts, and both complete physical code sections.

The earlier failed census remains failed. Complete table extent, data ownership, final callback address mapping, and renderer replacement remain unproved.
No original executable, provider, or recovered runtime runs.

## Profile export leaves

`ogl_profile_export_leaves.cpp` adds ten complete native bodies to both normal library builds.
Each body contains four bytes. Twelve original export records select these ten addresses.

| Original method | Native address | Export ordinals | Native action |
| --- | --- | --- | --- |
| `FileID`, `getClassName` | `1000A810` | 11, 31 | Read DWORD at receiver +4. |
| `SectionName`, `getConstructor` | `1000A820` | 22, 32 | Read DWORD at receiver +8. |
| `GetFileName` | `1000B340` | 14 | Return receiver +4 without a field read. |
| `Comment` | `10015580` | 8 | Read DWORD at receiver +10h. |
| `ValueOption` | `10015590` | 28 | Read DWORD at receiver +14h. |
| `DefaultOption` | `100155A0` | 9 | Read DWORD at receiver +18h. |
| `FoundInFile` | `100155B0` | 12 | Read raw AL at receiver +1Ch. |
| `FoundOnCommandLine` | `100155C0` | 13 | Read raw AL at receiver +1Dh. |
| `NextValue` | `100155D0` | 17 | Read an unaligned DWORD at receiver +1Eh. |
| `KeyName` | `10022900` | 16 | Read DWORD at receiver +0Ch. |

The byte-return bodies retain the upper EAX bits. They do not normalize the field to a Boolean.
The other leaves preserve their native registers, flags, field-access widths, and return sequence.
The source uses ordinary C++ with scoped compiler pragmas, not new assembly or class definitions.
These claims concern the inspected Win32 compiler outputs, not arbitrary future compiler behavior.

Both normal library builds pass with zero warnings and errors.
Each archive contains one new member and one provider for each distinct body.
The new objects contain no code relocations, undefined external providers, writable state, or hidden code helpers.
Debug retains 108 INT3 padding bytes between the ten bodies. Release contains forty code bytes without gaps.
All 1,688 unchanged old member payloads remain exact in each archive.
Eleven existing assembler members differ only in COFF timestamp bytes. Every other byte remains exact.

The configure preflight first stops on a transcribed hash error before any native command.
A retained one-literal correction permits the single configure command.
The generated project delta adds only this source and its existing Source Files filter.
The Debug native build succeeds, but its wrapper rejects a generate.stamp timestamp change.
Root retains that failed receipt and accepts the observed unchanged stamp bytes separately.
The Release-only derivative permits only that fixed stamp timestamp difference.
Neither correction retries the Debug build or changes compiler flags.

Private qualification remains in `.local/graphics/renderer-export-leaves-shared-v1/qualification-01.json`.
Its SHA-256 is `f87745707596ee84e87debb2ba279b7494dce272755b5b306fb6fbd0e3974c21`.
Root independently matches fourteen selected inputs and all twenty emitted body spans.
The extended final capture preserves 3,746 build files without an excluded top-level directory.
Independent inspection matches all 7,492 current source/copy byte identities.
This capture does not establish complete external-write coverage or transient behavior between observations.
The graphics total becomes 748 bodies, including 494 renderer bodies and 254 Main bodies.
The project total becomes 3,906. The two alias pairs do not receive duplicate body credit.

The source does not publish the original decorated export names or ordinals in a replacement DLL.
Class ownership, constructor composition, complete metadata semantics, archive-index semantics, and final address mapping remain unqualified.
No original component or recovered runtime runs. Original binaries and extracted evidence remain local and untracked.

## Profile flag setters

`ogl_profile_export_leaves.cpp` now also contains two complete native setter bodies.
`SetFoundInFile` spans `10015560..10015569`. `SetFoundOnCommandLine` spans `10015570..10015579`.
Their complete bytes are `8A44240488411CC20400` and `8A44240488411DC20400`.
Each body reads the public BYTE argument before the field write, retains upper EAX, and returns with four-byte stack cleanup.
The source retains arbitrary BYTE values rather than Boolean normalization.
It adds no class, storage owner, import, assembly, or export publication.

Both normal builds pass. All twelve leaf bodies match their original instructions, without code relocations, undefined providers, or writable state.
Debug contains sixty body bytes and 126 INT3 padding bytes. Release contains sixty body bytes without gaps.
Each archive retains one provider per leaf. The joint batch also adds the separate RTS loading-head getter.
Each archive retains 1,688 exact other payloads and eleven named assembler payloads with only COFF timestamp differences.

The qualification remains in `.local/core/loading-head-shared-v1/qualification-01.json`.
Its SHA-256 is `64057d9803c1682df2fb6662e88a255280af035651c1b83dd7c375c4b2b23945`.
All 22 recorded inputs match independently before and after the check.
The graphics total becomes 750 bodies: 496 renderer bodies and 254 Main bodies.

Private `addRef` and `isReading` candidates remain unqualified because their register states differ from native.
Original export publication, component mapping, state ownership, and complete renderer compatibility remain open.
No original component or recovered runtime runs.

## Renderer window-cell owner

The module data unit now defines the four-byte window-handle cell at native address `10079E8C`.
Its declaration reuses `HWND` and requires a four-byte width. The definition initializes it to null without a runtime initializer.
The original cell lies in the zero-filled virtual tail of the renderer's `.data` section, not in raw file bytes.
The complete retained listing contains one DWORD store at `10014819` and eleven DWORD reads for Windows operations.
The private owner evidence remains in `.local/graphics/window-cell-owner-frontier-v1/report.md`.
Its SHA-256 is `2e126509fc79f3c97e20c908ba3400dd60e0621a42cd8453d593045a5ec71cb9`.

Both normal library builds pass without reported warnings or errors.
Each archive has one owner in `ogl_renderer_module_data.obj`. Its BSS section grows from 64 to 68 bytes.
The new symbol occupies offset 60. The existing interface symbol moves from offset 60 to 64 within that object.
All other existing external symbol values remain unchanged. These object offsets are not final native addresses.
All executable sections remain exact, with no new helper, initializer, or undefined dependency.
Each archive retains 1,600 byte-identical member payloads. The other 102 members retain their exact code, data, and symbol shapes except this owner addition.
Debug changes only recorded debug/checksum metadata outside that addition. Release retains all other section contents.
Both configurations update 102 four-byte COFF timestamps. All eleven assembler member payloads remain exact.

The first checker rejects those C++ timestamp updates under an overly narrow policy.
The corrected checker retains that failure and permits only the 204 exact timestamp pairs from the fixed archives.
All other expectations remain unchanged. No build retry occurs.
The final receipt is `.local/graphics/window-cell-shared-v1/qualification-02.json`.
Its SHA-256 is `d8a33f9186a6a0c8dda58b487e4c8fc62b534975e5b9809995bd5aa556a187fa`.
Independent inspection matches all 22 selected input and checker identities afterward.
Complete metadata semantics remain unqualified.

Pre-build and post-build snapshots each retain 3,754 files. All 7,508 source/copy byte identities match in each snapshot.
The post-build receipt SHA-256 is `c4b2f2b791a882fa26df62cfb8cbde8c709d0a0cfc54f246e1ed69ffed82a521`.
These fresh-baseline captures do not establish complete external-write coverage or transient behavior.
The slot `038` method remains unadopted. Shared consumers, complete lifetime, final placement, and renderer replacement remain unqualified.
This data owner adds no recovered function. The project total stays 3,911. No original component or recovered runtime runs.

## Renderer byte getter

`ogl_byte_10015790.cpp` supplies the complete body at `10015790..10015796`.
The native instructions are `8A81BF060000C3`: read the raw byte at receiver offset `6BF` into AL, then return.
The method preserves upper EAX and flags. It does not normalize a Boolean value.
The following nine NOP bytes are padding, not part of this body.

The relocated DWORD at `10065C10` points to this function. Its offset from the published anchor `100659F8` is `218` hexadecimal.
This reference establishes a required target, not the complete table extent or an original field name.
The private native report is `.local/graphics/renderer-table-rtti-frontier-v1/report.md`.
Its SHA-256 is `8590537615339e4a4984339d19b86ed1d6c09048ae460721eeade623e6af89c9`.

Both normal library builds pass without reported warnings or errors.
Each new object contains the exact seven native instruction bytes without code relocations, undefined dependencies, helpers, or writable data.
Each archive contains one provider and 1,703 members. After removal of the new member, the old member order remains exact.
Each archive retains 1,691 exact old payloads. Eleven named assembler payloads differ only in their four-byte COFF timestamps.
Private-to-normal section-content differences affect only recorded debug/checksum metadata. Symbol differences affect only associated section auxiliary records.
The checker retains complete object bytes, headers, sections, symbols, auxiliary records, strings, and physical coverage.
This retention does not establish complete metadata semantics or archive-index semantics.

The static qualification is `.local/graphics/renderer-byte6bf-readable-v1/normal-qualification-01.json`.
Its SHA-256 is `c895d4b20b9d75bf3abfde897f968f4583ab291201dede3acb75fef6ab2190a1`.
Independent inspection matches all 54 selected input identities after qualification.
The post-build snapshot retains 3,756 files. All 7,512 source/copy byte identities match independently.
Its receipt SHA-256 is `ae744d1053d1204619cf00c7182423002ef68f8cda2e6fb48eccefab33e02d30`.
These bounded snapshots do not establish complete external-write coverage or transient behavior.

The graphics total becomes 751 bodies: 497 renderer bodies and 254 Main bodies. The project total becomes 3,912.
Table ownership, original class identity, caller integration, final placement, and complete renderer replacement remain unqualified.
No original component or recovered runtime runs. Original binaries and private evidence remain local and untracked.

## Private whitespace-classifier check

Renderer `ParseString`, ordinal 18 at `10015660`, required missing classifier bridge `10059EDB..10059F02` at this checkpoint.
The native bridge contains forty bytes. It uses the existing width, table pointer, and character-classifier providers.
Independent raw PE inspection matches the complete body and both HIGHLOW data operands.
The relative call resolves to existing classifier `1005D34B`.

One private C++ candidate compiles once in each configuration. Both objects emit the same 37 instruction bytes.
They bind the correct three dependencies but move the argument read before the branch and outgoing pushes.
The direct path uses EAX for the table pointer and ECX for the character, opposite the native registers.
The multibyte path uses `ADD ESP,8` instead of two `POP ECX` instructions.
That cleanup changes arithmetic flags and does not leave the native value eight in ECX.
The numeric expression alone does not qualify the changed register, flag, and fault stages.

The static inspection retains both complete physical objects, headers, sections, symbols, auxiliary records, relocations, strings, and metadata.
Each object has one intended function and exactly the three expected undefined dependencies, without another helper or state owner.
The result separates completed inspection from the failed native-body gate.
The receipt is `.local/graphics/renderer-space-bridge-readable-v1/inspection-01.json`.
Its SHA-256 is `951b12c38c59b41d8b9bad1874f2d839f3c5e6bcfe3201df596495b85fc50c5b`.
Independent inspection matches all 49 selected input identities afterward.

The failed C++ candidate remains private without a compiler retry or recovery credit.
At that checkpoint, the graphics total stayed 752, and the project total stayed 3,914.
The bridge and renderer export remained unqualified. The later native ABI implementation has separate evidence below.

## Renderer shutdown frame

The existing shutdown body at `10014874..10014878` now uses scoped compiler controls.
Both normal configurations emit the complete native bytes `558BEC5DC3`, including the saved-EBP memory accesses.
The former Release body contained only `C20000`. Debug already matched the native body.
The separate configuration callback at `1001486F` remains a distinct function.

The first private preservation check rejects two changed Release callers. That failure remains retained without a compiler retry.
The destructor and its inlined copy in the deletion wrapper each regain one shutdown call.
Each also moves the allocation-pointer read after the two module clears and shutdown call, matching native order.
Native `10012907` and `1001290A` clear the modules, `1001290D` calls shutdown, and `10012912` reads the allocation pointer.
Independent inspection establishes exact 20-byte to 25-byte rewrites in both callers, with all surrounding bytes and relocation bindings unchanged.
This bounded correction does not qualify the complete destructor or deletion wrapper.

Both normal library builds pass. All executable bytes and relocation bindings in the changed unit match the private candidate.
Each archive retains the same 1,703 member names and order. All 1,702 other member payloads remain byte-identical.
Each changed function retains one archive provider. No undefined dependency changes.
The normal qualification is `.local/graphics/renderer-shutdown-frame-readable-v1/normal-qualification-01.json`.
Its SHA-256 is `5e593cf703b342777db6572c579635dde15459ed63459fd53ecb40918aaeef0b`.
Independent inspection matches all 28 current inputs. The capture retains complete physical objects, headers, symbols, auxiliary records, and strings.
Private-to-normal section-content changes affect only recorded debug/checksum metadata. Symbol changes affect only associated section auxiliary records.
The post-build snapshot retains 3,756 files. Independent inspection matches all 7,512 source/copy byte identities.
Its receipt SHA-256 is `d92709fc27127bbf90e20bb232949b2369b3a62f8496fde702b9baa7ad094835`.
These bounded snapshots do not establish complete external-write coverage or transient behavior.

The retained strict failure is `.local/graphics/renderer-shutdown-frame-readable-v1/inspection-01/whole-unit-comparison.json`.
Its SHA-256 is `66025fd8507b6ccd45884909f91f697f9cdb03aa6b1c435c99c881badb6dd190`.
The source change adds four pragma lines without a new body, dependency, table owner, or recovery credit.
Complete lifetime behavior, metadata semantics, final mapping, and drop-in compatibility remain unqualified. No original component or recovered runtime runs.

## Private filename-export check

The missing export `ProgramProfile::SetFileName`, ordinal 23, spans `1000B350..1000B368` with 25 native bytes.
A private C++ draft compiles once in each configuration but emits 24 bytes and a different call-relocation offset.
It pushes the copy count before the public argument read and uses LEA instead of the native receiver ADD.
The copy helper therefore receives different EAX, ECX, and flags. The native fault-stage relation also remains unproved.
Each object contains only the intended wrapper and correct undefined copy helper, without RTC, imports, or an allocated data owner.

The first static checker omits Release FPO metadata and stops. The corrected checker retains that metadata and still rejects both native-body gates.
The complete physical inspection is `.local/graphics/renderer-set-filename-export-readable-v1/inspection-02.json`.
Its SHA-256 is `eef061e2faa18eca5e7ed7b46a324e60961222d15da536dae2a2848528242efb`.
Independent inspection matches all 42 current inputs, including the 23 compile inputs and fourteen recorded outputs.
No source adoption, export publication, or recovery credit follows. No original component or recovered runtime runs.

## Renderer byte setter

`ogl_byte_store_10015890.cpp` supplies the complete body at `10015890..1001589C`.
Its thirteen native instruction bytes are `8A4424048881D1060000C20400`.
The method reads the stack byte, writes that raw value to receiver offset `6D1`, and returns with four-byte argument cleanup.
It preserves upper EAX, ECX, EDX, and flags. It does not normalize a Boolean value.
The following three NOP bytes are separate padding.

The relocated DWORD at `10065BB4` points to this function, at offset `1BC` hexadecimal from anchor `100659F8`.
Independent PE inspection finds one HIGHLOW relocation at that cell and the exact body bytes.
The native constructor at `100127BD` initializes the byte to one. The existing recovered constructor retains that write.
This source adds no data owner, initializer, table definition, or assembly.
The reference does not establish a complete table extent or an original class name.

Both normal Debug and Release library builds pass.
Each new object contains only the exact native body, without code relocations, undefined dependencies, helpers, or writable data.
Each archive contains one provider and 1,704 members. Removal of the new member restores the previous member names and order.
Each archive retains 1,692 byte-identical old payloads. Eleven named assembler payloads differ only in their four-byte COFF timestamps.
Private-to-normal section-content changes affect only recorded debug/checksum metadata. Symbol changes affect only associated section auxiliary records.
The static check retains complete object bytes, headers, sections, symbols, auxiliary records, strings, and physical coverage.

The static qualification is `.local/graphics/renderer-byte6d1-store-compile-prep-v1/normal-qualification-01.json`.
Its SHA-256 is `73efca2c452bd1c92a7d458f8377647fee7bfee4775f94730f265ea7446cccdc`.
Independent inspection matches all 61 selected input identities after qualification.
Complete metadata semantics and archive-index semantics remain unqualified.

The graphics total becomes 752 bodies: 498 renderer bodies and 254 Main bodies. The project total becomes 3,913.
Complete table ownership, indirect-call integration, final placement, and renderer replacement remain unqualified.
No original component or recovered runtime runs. Original binaries and private evidence remain local and untracked.

## Native whitespace-classifier bridge

`ogl_space_bridge_10059edb.cpp` supplies the complete body at `10059EDB..10059F02`, forty bytes and thirteen instructions.
The source name describes the observed operation. It is not an original export name.
The failed readable-C++ candidate remains unchanged and private.
The new body uses the renderer's existing MSVC x86 naked-entry mechanism for this narrow register, stack, and flag boundary.
It adds no semantic helper, adapter, state owner, byte emitter, or host classifier.

The bridge first reads the live signed width. Values greater than one call the existing classifier with the original character and mask eight.
Two `POP ECX` instructions remove those arguments without changing the callee's flags and leave ECX equal to eight.
The other path reads the character into EAX, then the live table pointer into ECX.
It reads one BYTE into AL at the raw doubled-character index and applies `AND EAX,8`.
This preserves the native register roles, access widths, read order, and fault stages without a range clamp or Boolean normalization.

Both private configurations compile once, and both normal library builds pass.
All four objects contain the exact native instruction bytes after normalization of the three relocation fields.
DIR32 fields at offsets two and 29 bind the existing width and table pointer. REL32 at offset sixteen binds classifier `1005D34B`.
The objects contain one intended function and exactly those three undefined dependencies, without instrumentation or writable data.
The checker retains complete private and normal object bytes, physical coverage, headers, sections, relocations, symbols, auxiliary records, strings, and metadata.

Each normal archive contains 1,706 members and one bridge provider.
The three dependency providers remain unique and unchanged in `ogl_integer_state.obj` and `ogl_texture_character_classify.obj`.
Removal of the new member restores every previous member name and its order.
All 1,694 old non-MASM payloads remain byte-identical. Eleven named assembler payloads differ only in their four-byte COFF timestamps.
Private-to-normal section-content differences affect only recorded debug/checksum metadata. Symbol differences affect only associated section auxiliary records.
Complete metadata semantics and archive-index semantics remain unqualified.

The combined qualification is `.local/graphics/renderer-space-bridge-native-abi-v1/combined-qualification-01.json`.
Its SHA-256 is `603e5043302e5eecd1a506d4ec95138209c04bf1ec64c8e9f37bf613f53b1b15`.
Independent inspection matched all 67 selected input identities at that checkpoint, including the 36 compile inputs and fourteen captured outputs.
The pre-build snapshot retains 3,955 files. Independent inspection matches all 7,910 source/copy identities before the shared edit.
Its receipt SHA-256 is `ce65fec0e9213934d52acf2e9b120ce673554f6f2165f87954396602050cc7c1`.
This bounded snapshot does not establish complete external-write coverage or transient behavior.

The graphics total becomes 753 bodies: 499 renderer bodies and 254 Main bodies. The project total becomes 3,915.
Renderer `ParseString` still lacks its own body and export publication. This bridge does not qualify its other callers or complete locale composition.
Final state placement, component linking, loader behavior, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original binaries and private evidence remain local and untracked.

## ParseString composition check

The classifier bridge now closes the missing direct symbol for renderer `ParseString` at `10015660..100156D0`.
The export still lacks its own body and publication.
Its existing copy provider, `ogl_strncpy_10059c00`, also needs a complete emitted-state comparison before the export graph can qualify.
The retained checker checks that provider's ABI and decodes the original 254 bytes, not its complete emitted instruction stream.
The existing fixture checks buffers, return pointers, alignments, and canaries, not complete register, stack, flag, or fault state.
At that checkpoint, this was an evidence gap, not an observed current-object mismatch.

The native export preserves incoming scratch registers on null exits and inherits the copy provider's EDX on some later paths.
Its inline `REPNE SCASB` uses the live direction flag and ES segment without a `CLD` instruction.
A text-only comparison cannot establish those contracts.
No new source candidate, compiler run, or recovery credit follows from this review.

The supplemental note remains in `.local/graphics/renderer-parsestring-feasibility-v1/supplement.md`.
Its SHA-256 is `3b398453acbabcb7fe0ec59f1efc0daa4396c2d79c3d6d2aa3ae74ade37fcae0`.
Independent inspection matched all eighteen input identities. The proposed full-object comparison remained unrun at that checkpoint.

## Observed copy-provider mismatch

The later complete-object inspection establishes a native-state mismatch in both normal `ogl_strncpy_10059c00` objects.
The original first instruction reads count from entry ESP plus twelve into ECX before any stack write.
Both emitted entries instead start with `PUSH EBP`, which writes the stack before that native count-read stage.
A fault at this new write therefore has no corresponding native first instruction.

Release also reads destination and source before count, with different fault-time registers.
Debug reserves 44 bytes and emits `REP STOSD` before its count check.
These observed differences reject complete native-state qualification independently of copied-buffer results.
The existing compiler controls do not establish a complete readable repair. This is not a claim that readable C++ is impossible.

The retained Debug symbol span has 480 bytes. The Release span has 410 bytes, compared with 254 native body bytes.
Both spans retain unknown suffix bytes and padding, so these are not decoded instruction lengths.
Raw opcode candidates do not prove instruction boundaries or a complete helper-call census.
No source repair, compiler retry, or body-count change follows from this inspection.

The receipt is `.local/graphics/renderer-copy-provider-inspection-v1/inspection-01.json`.
Its SHA-256 is `c2740dae94ebbc996eef0c9d55256d045622b3e6d60bb53ea6110766c72e2fc4`.
Independent inspection matched all 23 inspection inputs and four assessment inputs.
The assessment SHA-256 is `9268ac2d850842f4d5f0d6c5988d0cf50aba7dd4128b2c5606d34794c30e4809`.
The copy-provider graph and renderer `ParseString` remain unqualified. No original component or recovered runtime runs.

## Renderer loading-head object target

`src/graphics/ogl_loading_head.cpp` now supplies renderer thunk `10057D14..10057D19` through opt-in target `nr2003_ogl_loading_head_boundary`.
The target uses readable C++ and a narrow header. It stays outside the default build, recovered archive, and focused checks.
No other target compiles this source or references this object target. Its only project dependency is `ZERO_CHECK`.

The original six bytes are `FF25A8530610`, a jump through renderer import slot `100653A8`.
That slot names `rts.dll!?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ`.
The constructor at `10001070..10001091` calls the thunk at `10001081`, with bytes `E88E6C0500`.
These original bytes do not establish a generated constructor binding.

Both normal Win32 builds pass without warnings or errors. Each compiles the new source once.
Both complete objects contain exactly one six-byte executable section, `FF2500000000`.
Its sole code relocation is DIR32 at offset two, to undefined slot `__imp__ogl_loading_head_import`.
The exact linker alias maps that neutral slot to `__imp_?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ`.
No helper, state definition, frame, return instruction, or extra executable section enters either object.
The `void**` declaration describes the machine return shape, not the complete original C++ type or state lifetime.

The static check retains full object bytes, physical regions, sections, symbols, auxiliary records, strings, directives, and relocations.
Private-to-normal differences stay within the existing debug/checksum metadata policy. Complete metadata semantics remain unqualified.
Each target archive contains one exact object payload. Both combined archives remain byte-identical to the fresh baseline copies.
All prior project source and reference bindings remain unchanged. The 62 protected Main output files retain their prior identities.
The root Main boundary directories remain empty. These bounded observations do not establish complete external-write or transient coverage.

The pre-build snapshot contains 3,969 files. Independent inspection matched all 7,938 source/copy identities before the source edit.
Its receipt SHA-256 is `b2ef1937626533a56ba7263677a3f86a55484df8e81c6b777f3d095ce884b621`.
The normal qualification is `.local/graphics/renderer-loading-head-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `d6a6c9a584339bf266ba07f2d8e6cbb27cc0a3f42e8a86c47a0af74ef6e38dfb`.
The check retains 153 distinct input identities. Wrong-opcode and wrong-slot mutations fail the body check in both configurations.

The project total stays 3,926 because this isolated boundary remains outside the recovered library.
Weak-alias provider selection, final import mapping, constructor binding, export publication, and shared-state ownership remain separate requirements.
This target does not produce a replacement renderer DLL or establish drop-in compatibility.
No original component or recovered runtime runs. Original binaries and private evidence remain local and untracked.

### Link-only renderer import selection

Both normal renderer objects now pass separate private, no-entry link probes with the generated RTS import library.
Each map selects `ogl_loading_head.obj` at `00401000`. The library adds its named import jump at `00401006`.
Both six-byte jumps address the single IAT cell at `00402000`.
That cell names `rts.dll!?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ`, without an ordinal import or a private state owner.
The neutral and decorated import-slot labels share that cell. Import hint zero is not RTS export ordinal 224.

The static check accounts for all twelve executable-content bytes and HIGHLOW fixups at RVAs `1002` and `1008`.
Each 2,560-byte file contains 1,024 header bytes and three contiguous 512-byte raw sections, without gaps or overlay.
The sections contain twelve code bytes, 350 read-only bytes, and twelve relocation bytes.
Their separate zero raw tails contain 500, 162, and 500 bytes. Those sizes do not establish loader mapping of the tails.
The check retains complete maps, import records, metadata hashes, and a fresh comparison of the selected 72-byte library member.

Both links and four static LLVM reads return zero. No probe or original provider loads or runs.
The qualification is `.local/graphics/renderer-loading-head-link-v1/qualification.json`.
Its SHA-256 is `6703db1376c7328712f4d2ae8177838354b3d6a0d6478d69f6623f396d15dadf`.
Independent inspection matches all 36 current input and artifact identities.
The recovered archives and function count remain unchanged.

This result establishes named-import selection for these isolated probes only.
The no-entry and suppressed-default-library policy does not establish final renderer initialization or runtime policy.
Constructor binding, original exports, final mapping, actual loader selection, shared-state ownership, and complete component behavior remain unqualified.

## Private renderer default-reset check

Renderer export ordinal 20 names `?ResetDefaultValue@?$ProfileSingleValue@_NUBOOL_FORMAT@ProfileValue@@@@UAEXXZ` at `10015CB0..10015CC8`.
Independent original-byte and export checks match all 25 bytes and twelve instructions.
The body copies the bound byte through the pointer at receiver offset `22h` into receiver offset `26h`, without Boolean normalization.
Its full EAX result retains the first receiver word's upper bytes and replaces only AL with that byte.
ECX retains the bound pointer, EDX retains the second receiver read, and every native instruction preserves arithmetic flags.

One readable candidate uses an ECX receiver and a four-byte union, without a dummy argument or new storage owner.
Both fixed compiler commands succeed, but both objects contain 36 executable bytes rather than 25.
They reserve eight private bytes through SUB instead of four bytes through PUSH ECX.
They also add union stores and a reload, change the pointer registers, and leave EDX unchanged.
The subtraction changes arithmetic flags before later faults and supplies the final flags instead of the native incoming flags.
These frame, access, register, and flag differences reject both candidates.

The complete-object receipt remains in `.local/graphics/renderer-reset-default-readable-inspection-v1/inspection-01.json`.
Its SHA-256 is `c44486ddb5b2473b98c88373560fc98b0fa3c14da828f10dc5f449d8b366b04c`.
Independent inspection matches 41 evidence inputs, two inspector inputs, and four final artifact pins.
The receipt retains both complete physical objects and checks all 23 compile inputs, fourteen outputs, exact commands, and terminal results.
The native positive control passes. Opcode and relocation mutations fail, as do both actual candidates under the unchanged native gate.
Complete metadata semantics, source alias assumptions, and original export publication remain unqualified.

No source adoption, normal build, variant, recovery credit, or runtime execution follows.
The project total stays 3,926. The recovered archives retain their prior hashes.

## Isolated renderer Archive close boundary

`src/graphics/ogl_archive_close.cpp` supplies the original import jump at `10057D20..10057D25` through an opt-in object target.
The original six-byte body jumps through IAT cell `100653A0` to `rts.dll!?CloseArchive@Archive@@QAE?AW4success@@XZ`.
The named RTS export has ordinal 41 and address `10001CB0`. This source does not implement that RTS body.
Renderer destructor export 6 reaches the jump through CALL `1000113D` before its separate free-table operation.
Independent original-byte checks cover the complete 226-byte destructor, six-byte jump, named import, and RTS export identity.

The C++ boundary transports the actual receiver in ECX and the actual four-byte success result in EAX.
It adds no dummy EDX argument, public stack word, Boolean conversion, frame, call-and-return adapter, or state owner.
Both private objects and both normal objects retain `FF2500000000`, with one DIR32 field at offset two.
That field names `__imp_@ogl_archive_close_import@4`. The weak alias names the original decorated RTS import.
The native positive control passes, while changed opcode, import slot, relocation type, and relocation offset controls fail.

The target is `nr2003_ogl_archive_close_boundary`, with `OBJECT EXCLUDE_FROM_ALL`.
It remains outside the combined library, ALL_BUILD, and Main boundary checks. Only ZERO_CHECK appears in its generated project references.
Every existing generated project retains its source and reference lists.
Configure and both explicit target builds pass. Both target archives contain one exact object member.
The two combined libraries remain byte-identical to the pre-edit copies.
All 62 protected Main files retain their original identities, and the four Main output roots retain their membership and empty-directory observations.

The pre-edit snapshot contains 3,971 files. Independent inspection matched all 7,942 source/copy identities before the edit.
Its receipt SHA-256 is `e23b2390fd7e5fa49eeaa00f855b38146b4b06fcc6203823c8d4601a5d9eded3`.
The private receipt is `.local/graphics/renderer-archive-close-import-inspection-v1/inspection-01.json`, with SHA-256 `7f0546d5debba509869d38ed910cbabfa4f8dda6207e68dc554d54837f09f61d`.
The normal receipt is `.local/graphics/renderer-archive-close-normal-gate-v1/qualification-01.json`, with SHA-256 `5af34343bd5ebe1a8e37d2f76566645f1c4fd07728c1cb57904d7688c33bf5f2`.
Independent inspection matches all 169 current normal-gate inputs. Both receipts retain complete objects, including physical regions, symbols, auxiliary records, strings, directives, and metadata.
Private-to-normal differences stay within the existing bounded metadata policy. Complete metadata semantics remain unqualified.

The project total stays 3,926 because this isolated boundary remains outside the recovered library.
Linker alias selection, the generated destructor edge, original export publication, final placement, and complete renderer behavior remain unqualified.
This target does not produce a replacement renderer DLL. No original component or recovered runtime runs.

### Link-only Archive close import selection

Both normal objects pass separate no-entry link probes with the actual generated RTS import library.
Each map selects the source-built boundary at `00401000` and the library's named import jump at `00401006`.
Both six-byte jumps address the sole IAT cell at `00402000`.
That cell names `rts.dll!?CloseArchive@Archive@@QAE?AW4success@@XZ`.
The neutral and decorated slot labels select the same cell. Import hint zero does not mean export ordinal zero.
The original named RTS export remains ordinal 41 at `10001CB0`.

The check accounts for all twelve executable bytes and HIGHLOW operands at RVAs `1002` and `1008`.
Each 2,560-byte file contains 1,024 header bytes and three contiguous 512-byte sections, without gaps or overlay.
The section contents occupy twelve code bytes, 348 read-only bytes, and twelve relocation bytes.
Their separate zero raw tails contain 500, 164, and 500 bytes. These raw tails do not establish their loader mapping.
The check rereads the selected complete 70-byte short-import member and its actual archive offsets, without reusing the loading-head member's bounds.

Both links and four static LLVM reads return zero. No probe DLL or original provider loads or runs.
The qualification is `.local/graphics/renderer-archive-close-link-v1/qualification.json`.
Its SHA-256 is `f572f4febd175930421023457c5f247f87be0ea1b2e387f28de8f3614ee8fea9`.
Independent inspection matches all 37 current input and artifact identities.
The combined libraries and function count remain unchanged.

This result proves named-import selection for these isolated probes only.
It does not recover RTS CloseArchive, build the Archive destructor, or prove the generated destructor edge.
No original export, final renderer mapping, complete state owner, lifecycle, or drop-in component qualifies from this result.

## Archive free-table object target

The new opt-in target `nr2003_ogl_archive_free_table_boundary` supplies renderer thunk `10057D1A..10057D1F` from ordinary C++.
The native jump uses IAT word `100653A4` for `rts.dll!?freeTable@ArchiveHashTable@@QAEXXZ`.
The actual Archive destructor calls it at `10001145`, with ECX equal to its receiver plus fifteen.
The original RTS export has ordinal 221 and address `100022F0`. Its complete 54-byte body remains unrecovered.

The source retains one real ECX argument, no dummy EDX argument, no public stack words, and a void declaration.
The narrow header supplies the neutral import and its exact decorated weak alias.
Both private objects and both normal objects contain only the native six-byte jump after the sole DIR32 binding at offset two.
They add no helper, frame, spill, runtime instrumentation, writable state, or state owner.
The normal target archives each contain exactly one member with the complete normal object payload.
Private-to-normal differences stay within the house policy for debug and checksum metadata. Complete metadata semantics remain unqualified.

The complete native capture covers the thunk, 226-byte destructor, and 54-byte RTS provider.
A retained capture assertion uses an incorrect call-site literal. A separate pure inspection corrects it without another LLVM read.
The private body receipt is `.local/graphics/renderer-archive-free-table-frontier-v1/qualification-01.json`.
Its SHA-256 is `1bef0eb3fa5b61d5bf88fe91f884c0eff3fcce15f9087aa93aa8e98239f51f93`.
It retains 64 evidence identities and two inspector identities, including 42 compile inputs and fourteen outputs.

The normal receipt is `.local/graphics/renderer-archive-free-table-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `617a2020cd5f256d7b5222d1d22e4e36e6dac7369100f9d97b72546289e4ffdb`.
Independent inspection matches all 234 current input identities afterward.
The first driver stops at a path-type preflight error before any child process. The corrected wrapper preserves that driver and its failure receipt.
Configure and both target builds then pass. No original component or recovered runtime runs.

The pre-edit snapshot retains 3,975 files. Independent inspection matches all 7,950 source/copy identities before the shared edit.
Its receipt SHA-256 is `9ce2e68425af777a783935708c6361d2f96b83dbcb33d95ccdecbc6ec85e833c`.
Both combined libraries remain byte-identical. Every old project's source and reference lists remain unchanged.
The target stays outside ALL_BUILD, the recovered library, and the focused checks. The project total stays 3,928 bodies.
The protected checks retain 78 historical file identities and four explicit Main root memberships, not complete external-write coverage.
Weak-alias selection, the generated destructor edge, final imports, state lifetime, and drop-in renderer compatibility remain unqualified.
This target does not produce a replacement DLL.

### Link-only free-table import selection

Both normal free-table objects pass isolated no-entry link probes against the actual RTS import library.
Each map selects the source-built jump at `00401000` and the named library jump at `00401006`.
Both jumps use the sole IAT cell at `00402000`, for `rts.dll!?freeTable@ArchiveHashTable@@QAEXXZ`.
The neutral alias selects that same cell. Import hint zero does not mean original export ordinal zero.
The original export remains ordinal 221 at `100022F0`.

The check rereads the actual 64-byte short-import member at payload offset 93,784, with its header at 93,724.
It accounts for all twelve executable bytes and both HIGHLOW fixups, at RVAs `1002` and `1008`.
Each 2,560-byte probe has 1,024 header bytes and three contiguous 512-byte sections, without gaps or overlay.
The section contents occupy twelve code bytes, 342 read-only bytes, and twelve relocation bytes.
Their zero raw tails occupy 500, 170, and 500 bytes. These tails do not establish their loader mapping.

Both links and four static LLVM reads return zero. No probe DLL, original provider, or recovered body loads or runs.
The receipt is `.local/graphics/renderer-archive-free-table-link-v1/qualification.json`.
Its SHA-256 is `893e5468e14632a8e69134274e10c9fe308f74216c85c149891a825b98000d76`.
Independent inspection matches all 44 current input identities.
The combined libraries, isolated target archives, and function count remain unchanged.
The result proves named-import selection for these probes only, not RTS source recovery, the generated destructor edge, or final renderer compatibility.

## Private ProfileValue default-constructor check

Renderer export 5, `??0ProfileValue@@QAE@XZ`, occupies `10015540..1001555C`, with 29 native bytes and ten instructions.
Native captures the ECX receiver in EAX, then clears ECX through XOR before seven ordered stores.
The final store publishes table address `100659A4`. The table's extent and owner remain unproved.

Both fixed private compiles succeed, but both objects contain 45 bytes and nine instructions.
Their first store occurs before the EAX receiver capture, so a fault retains incoming EAX instead of the native receiver value.
ECX remains the receiver rather than zero. Arithmetic flags retain their incoming values instead of the native XOR result.
The field-store widths, store order, and final table publication remain intact, but those matches do not repair the register and flag differences.
The sole table-address relocation occurs at offset 40 rather than the native offset 24.

Both candidates fail the unchanged complete-body gate. No source variant, retry, normal build, adoption, or recovery credit follows.

The receipt is `.local/graphics/renderer-profile-default-constructor-frontier-v1/inspection-01.json`.
Its SHA-256 is `05840a1745bae21d3f880afe56228f8ddb37fef6c814acc31ebb1ddce01b7d66`.
Independent inspection matches all 45 evidence identities and two inspector identities, including 24 compile inputs and fourteen outputs.
Both complete physical objects retain their headers, sections, relocations, symbols, auxiliary records, strings, and metadata.
The native positive control passes, and opcode, target, type, and offset mutations fail.

No decoder, original component, or recovered runtime runs for this check. Original export publication and complete renderer compatibility remain unqualified.

## Renderer window-reset callback

The source now supplies renderer callback `1000A1D0..1000A1DA`, with eleven native bytes and two instructions.
It reads the existing singleton `10079E64` into ECX, then tail-jumps to actual receiver method `10009DB0`.
The read is fresh, not a forwarded or cached receiver.
The callback adds no frame, return word, helper, table, storage owner, or synthetic EDX argument.
It retains the incoming EAX, EDX, nonvolatile registers, arithmetic flags, and original return word at the provider boundary.

Main wrapper `005D36C0` reaches missing reset method `1000A180` through original table slot `10065A3C`, offset `044`.
That 80-byte method either calls the callback directly or passes its address to the real SendMessageA import.
Its earlier virtual slot-160 call still targets missing provider `10014AD5`.
The callback's 220-byte receiver method also remains unimplemented.
This recovery does not supply a replacement reset model or complete renderer shutdown.

Both private and normal Debug and Release objects match the complete callback bytes and both actual bindings.
DIR32 at offset two names the existing singleton. REL32 at offset seven names the genuine thiscall method.
The native positive control and seven changed-input controls pass.
Before the first inspection run, a versioned wrapper corrects the opcode mutation to retain the original input length.
The original unrun inspector, native bytes, candidate, and compiler pins remain unchanged.

The private receipt is `.local/graphics/renderer-reset-window-frontier-v1/inspection-01.json`.
Its SHA-256 is `a558ed5b72ebc68df78691c665a98945012834c3641c848d890e028b2b1e49f8`.
It retains 49 evidence identities and nine inspector rows, including explicit duplicate rows.
The normal receipt is `.local/graphics/renderer-reset-window-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `880c6bceb55f2dd1fa557b282698dd4c71c70ac1b3b7f8a1a36e72e3554254be`.
It retains 217 unchanged input identities and both complete physical objects, including metadata, symbols, auxiliary records, strings, and relocations.

Each archive grows from 1,715 to 1,716 members, with one callback provider and no definition of the receiver method.
The singleton retains one provider in the unchanged `ogl_renderer_module_data.obj` member.
All 1,704 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The protected checks retain 113 historical files and four explicit Main output-root counts.
The generated project and filter change only through the new source entry.

The pre-edit snapshot retains 3,981 files. Independent inspection matches all 7,962 source and copy identities before the edit.
The renderer total becomes 500 bodies, and the graphics total becomes 754. The project total becomes 3,931.

Complete metadata semantics, archive-index semantics, state lifetime, final component mapping, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

## Reached gamma query and restoration

The reset path reaches `10014AD5` through table offset `160`, before either window-reset callback route.
That 71-byte provider calls offset `15C`, whose actual table target is the 89-byte query at `100148DB`.
The pure capture checks all 160 bytes and 51 instruction rows against the original renderer.
It also retains three genuine import bindings and eight native HIGHLOW relocations.

The query calls GetDC and GetDeviceGammaRamp with the native private output area.
It converts the full API result to one only for exact DWORD one, not for every nonzero result.
It stores one local byte, then reads a DWORD that also includes three bytes of saved EBP before masking.
It reads receiver byte `7C` after both providers and returns a bitwise AND, not a general Boolean conjunction.

The restoration method tests the virtual provider's low byte before a fresh HWND sample and another GetDC call.
Its SetDeviceGammaRamp packet supplies the HDC and actual receiver address plus `BF`.
The zero route returns zero. The API route retains the full SetDeviceGammaRamp result and scratch-register and flag residue.
Neither body checks a null HDC or calls ReleaseDC.
The existing HWND owner remains unchanged, and the complete renderer layout and ramp lifetime remain unproved.

The receipt is `.local/graphics/renderer-gamma-reset-frontier-v1/capture-01.json`.
Its SHA-256 is `814bc251dc95225fa59a50b15bdf9d088bfd608cb756beb89e686e4f7ab60717`.
All eleven input identities remain unchanged before and after the pure capture.
No new decoder, compiler, source implementation, normal build, or recovery credit follows from this evidence.
No original component or recovered runtime runs. Final renderer mapping and drop-in compatibility remain unqualified.

### Native gamma-query contract

The complete query at `100148DB..10014933` now has a checked native contract, with 89 bytes and 27 instructions.
Original table cell `10065B54` supplies this query at slot `15C`. The selected dispatch witnesses do not prove every receiver or caller.
GetDC enters at S minus `61Ch`. GetDeviceGammaRamp enters at S minus `620h`, with the late private HDC sample and output address.
The output area receives no prior initialization. Neither API result establishes valid storage or successful output.

The exact-one conversion stores AL at S minus five, then reads four bytes from that address.
This read also consumes three actual saved-EBP bytes before the mask discards them.
A byte load or initialized padding does not preserve this memory access and fault stage.
The late receiver reload uses the actual private slot after both providers, not an assumed unchanged incoming receiver.
The final AND retains only the receiver byte's low bit when the API returns exact DWORD one.
Its flags survive the actual saved-EBP restore and plain return.

The receipt is `.local/graphics/renderer-gamma-query-contract-v1/audit-01.json`.
Its SHA-256 is `c7d228815a3d937e9bca3888bbc147062b057e52a48ea9c0c84a9d79a39f12e2`.
All sixteen input identities match. The audit checks both real imports, three body relocations, and the table-cell relocation.
Sixty-nine changed-input controls fail. Finite arithmetic checks include 8,192 combinations of API values, saved-byte patterns, and receiver bytes.
Independent inspection agrees with the original bytes, instruction rows, frame offsets, bindings, and flags.
These checks establish a bounded native contract, not a recovered source body or an independent x86-semantics proof.

No source proposal, compiler run, decoder read, storage owner, normal build, runtime execution, or recovery credit follows.

## Reset-window lifetime limits

Main selects a nonzero HWND before the configuration call at `005D3249`. That selection does not prove window validity or later lifetime.
Shutdown can reach reset at `005D3411` with a zero renderer context.
The receiver method samples the HWND three times across actual providers and ignores the GetClientRect result.
The subsequent rectangle reads therefore cannot assume a successful call from the earlier nonzero selection.
Initializing the rectangle or adding a success check changes the native failure path.

The existing HWND owner remains unchanged. The retained renderer listing has one literal store and eleven literal reads of its address.
This bounded evidence contains no literal cell clear. Computed aliases and broad writes remain possible.
State byte `10075D45` starts at raw-backed zero and has five literal byte stores, without a literal reader.
Those stores do not establish its complete lifetime, meaning, or source owner.

The private report is `.local/graphics/renderer-reset-window-lifetime-v1/report.md`.
Its SHA-256 is `ba81a0f208727c135100f3d93bf834d284df5db5b4b4358d50d2a567bd969123`.
Root checks the retained Main routes and all five original state-byte operands.
No new owner, compiler run, decoder read, source adoption, or recovery credit follows.

### Actual reset-message callback route

Two static reads identify the selected `D88` path through installed outer window procedure `0060FE10`.
The first captures 164 prefix bytes. The second captures the eighteen-byte block at `00610348..00610359`.
The selected path uses 39 prefix bytes and that complete return block, not the complete outer procedure.

Renderer `1000A1A6` reads its HWND cell and sends `SendMessageA(HWND, D88, 0, 1000A1D0)`.
The callback occupies LPARAM, not WPARAM. A new supplement corrects ambiguous wording in the unchanged first capture plan.
The actual `D88` branch precedes the input-start byte read, so that byte does not gate this path.

With entry ESP S, `CALL [ESP+38h]` at `00610348` reads the public LPARAM at S plus sixteen.
The callback receives no explicit arguments and enters at S minus forty-four.
After a normal callback return, the procedure restores saved registers, sets EAX to one, and returns with `RET 10h`.
It does not return the callback's EAX or check a null callback.

The pure audit checks both captured ledgers, the original renderer message packet, its genuine import, and twelve rejected byte-contract mutations.
Its receipt is `.local/graphics/main-window-d88-contract-v1/audit-01.json`.
Its SHA-256 is `b6679d1d390b3e76d244e5a9cc3a2c5d7f078af6dc0a9ebc2c574230dfa97c96`.
This evidence proves the selected handler boundary, not message delivery, a live window, complete subclass lifetime, or a successful rectangle write.
No source implementation, compiler run, normal build, runtime execution, or recovery credit follows from these reads.

### Private gamma-restoration compile check

One fixed Debug and Release pair compiles the complete `10014AD5..10014B1B` proposal through genuine HWND and Windows API declarations.
Both bodies contain 49 bytes instead of native 71 bytes.
The first virtual provider enters at S minus eight instead of S minus sixteen, where S denotes method-entry ESP.
Its EAX contains the function pointer instead of the receiver. Its EDX retains incoming EDX instead of the sampled table.

The final API provider receives flags retained through LEA, rather than native ADD flags.
Its EDX retains the GetDC residue rather than the native HDC word.
The zero-return routes have the same defined arithmetic flags, with AF undefined. That matching route does not repair the other boundary differences.

The full-object receipt is `.local/graphics/renderer-gamma-restore-compile-v1/inspection-01.json`.
Its SHA-256 is `649ba3573041edc909a0b821b580dc22f338b821b85b40171b85c56a99d9e074`.
Independent inspection matches 260 evidence inputs and the frozen manifest.
Both complete objects retain ten physical regions, with 19,875 and 1,262 bytes, respectively.

Each contains one public body and three genuine undefined bindings, with no state owner or helper.
The native positive control passes. Thirteen native mutations and seven object mutations per configuration fail their respective checks.

No source variant, compiler retry, canonical header change, normal build, runtime execution, or recovery credit follows.
Complete metadata semantics, provider implementations, window lifetime, and renderer compatibility remain unqualified.

### Display-restoration callback

The complete callback `1000A170..1000A17A` contains eleven bytes and two instructions.
It reads singleton `10079E64` into ECX, then tail-jumps to actual thiscall target `10009E90`.
It supplies no new return word or public argument. The singleton read can fault before the transfer.
The callback preserves incoming flags and the other registers until the actual target runs.
Two selected caller windows retain the callback operands and genuine transfer sites.

The native capture also retains the complete 311-byte target, with 103 instructions.
The selected packet binds seven imports across the target and callers.
That target remains unimplemented. Its unchecked rectangle path does not become a successful-call assumption.
The capture receipt is `.local/graphics/renderer-display-callback-frontier-v1/capture-01.json`.
Its SHA-256 is `29c0becd7473ffc10520f63b296c6a2459a3fa9e8ba432f1c2ebbccaf16bedb08`.

The first ordinary C++ proposal reuses the unchanged singleton declaration and adds only a separate, fieldless partial method view.
Both private objects match the complete callback bytes, DIR32 singleton binding at offset two, and REL32 target binding at offset seven.
Each object contains one public callback and two genuine undefined bindings, without a new provider or storage owner.
The complete-object receipt is `.local/graphics/renderer-display-callback-compile-v1/inspection-01.json`.
Its SHA-256 is `6df0d9e0bf6644c8f436594b56e5731b866b97919152531fe1793606ec61833e`.
Independent checks match all 52 current identities and reconstruct both complete physical objects.
Eight native mutations and nine object mutations per configuration fail their respective checks.
Private compilation alone does not supply normal-build qualification or function credit.

Both fixed normal library builds now pass without warnings or errors.
The normal objects retain the complete eleven-byte callback and both genuine bindings, with ten physical regions per object.
The Debug object contains 1,860 bytes. The Release object contains 963 bytes.
Private-to-normal differences remain within the unchanged house rule for debug and checksum metadata.
Complete metadata semantics remain unqualified.

The normal receipt is `.local/graphics/renderer-display-callback-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `0d83126a836770d42600496cc09a39657c00b1eafd42ee49930e332e936ad1e3`.
The gate checks 239 current input identities and both complete archives.
Each archive grows from 1,721 to 1,722 members, with one callback provider and no target-method provider.
The singleton retains its sole, unchanged `ogl_renderer_module_data.obj` owner.

All 1,710 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The generated project pair changes only through the new source item.
The protected checks retain 125 historical files, ten source proofs, ten accumulated proof identities, and four explicit output-root counts.

The fresh `root-20` snapshot retains 3,993 files. Independent inspection matches all 7,986 source/copy byte and timestamp identities before adoption.
Its receipt SHA-256 is `e5527dc6f6510fd857c57d2ca6a5be7eb59c746f381cf16ef55914372cd46f87`.

The renderer total becomes 501 bodies, and the graphics total becomes 755. The project total becomes 3,937.
The actual target, complete metadata semantics, archive-index semantics, external-write coverage, state lifetime, and final component mapping remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

### Display-restoration target contract

The pure audit checks all 311 bytes and 103 instructions at `10009E90..10009FC6` against the original renderer and retained listing.
It checks six local branches, six actual imports, 22 HIGHLOW operands, and ten provider stack positions.
All 103 instruction mutations fail. Six bounded arithmetic checks retain distinct global samples and 32-bit wraparound.
The receipt is `.local/graphics/renderer-display-restore-contract-v1/audit-01.json`.
Its SHA-256 is `47a02fa10ff327bec9e0994d5a855a8b129e3317256c356e39950bcc9d187ef0`.
The receipt retains 24 current input identities, including the selected manifest.

The target rereads the singleton instead of using the callback's incoming receiver.
It captures mode byte `7Ch` before the first API call and does not refresh that mode afterward.
The sixteen-byte rectangle receives no native initialization. Both rectangle APIs receive its same stack address.
GetWindowRect failure skips the first rectangle read, but GetClientRect failure does not skip the later four DWORD reads.
Untouched bytes can therefore come from the earlier API or the incoming stack.

The second window width and height each use two distinct fresh global reads, not a cached value multiplied by two.
Both window calls reuse the captured SetWindowPos pointer, flags, and insertion order.
Four RegFlushKey calls then use the actual ordered handles and one captured import pointer.
The final state-byte store precedes EBX restoration. The return retains the last API result and final ADD ESP,16 flags.

No source proposal initializes the rectangle or assumes a successful provider result.
A supported source representation for the untouched stack bytes remains necessary before implementation.
The contract adds no provider, owner, compiler run, decoder read, runtime execution, or function credit.

### Native display-mode selection helper

The complete body at `1000A1E0..1000A34E` contains 367 bytes and 112 instructions.
The native audit checks its original bytes, catalog extent, actual EnumDisplaySettingsA import, sixteen branches, and three RET 16 exits.
Its receipt is `.local/graphics/renderer-mode-helper-frontier-v1/audit-01.json`.
Its SHA-256 is `6e835327e27807f3bfe364a259106251a0e58421c5c0be6794c6fea63d8b9dcd`.
All 29 input identities match. All 112 instruction mutations fail, and eight bounded REP address checks pass.

Four public words supply requested width, height, bits, and output address. The helper does not read incoming ECX as a receiver.
Both API call sites enter with ESP 180 bytes less than entry ESP.
The first output-address read occurs after the initial API return, before its result test.
The candidate checks retain fresh public words and a fresh output bits read before replacement.
The fallback accepts width 512 and height 384 without a bits requirement.

The scratch range contains 148 bytes. All four REP operations use the current DF, without CLD.
With DF zero, the initial clear initializes the forward scratch range.
With DF one, it clears saved stack slots but leaves most forward scratch bytes untouched.
The repeated backward clear also overwrites all three pending API words, including the output pointer.
The later size-WORD store does not repair that packet.
Fallback output writes and register restorations retain their native interleaving and alias effects.

The selected caller windows prove their two actual call packets, not a complete enclosing caller or new data owner.
The audit adds no source implementation, normal build, runtime execution, or function credit.

### Private display-mode helper check

The first fixed compiler pair passes, but both emitted bodies contain 393 bytes instead of native 367 bytes.
The compiler adds security-cookie dependencies and reserves 156 frame bytes instead of 148.
Both enumeration calls enter at ESP S-188 instead of native S-180.

The emitted body captures the public output pointer before the first API call and stores it in a local cache.
Native code reads that public word after the API returns.
With DF one, the emitted initial backward clear also overwrites its cached output pointer.
The emitted repeated clear precedes the API argument pushes. Native code clears after those pushes, which can overwrite the pending packet.
The fallback also loses the native register restorations between output stores.

All four REP instructions and the genuine EnumDisplaySettingsA dependency remain explicit matches.
Those matches do not repair the frame, packet, alias, fault, register, and flags differences.
No source variant or security-default change follows.

The receipt is `.local/graphics/renderer-mode-helper-compile-v1/inspection-01.json`.
Its SHA-256 is `4e823cba582907bd1ed1da828530d9356e35ee2ed6c538dfaf4609e9cacdb473`.
All 265 input identities match. The complete objects contain 20,275 bytes in Debug and 1,374 bytes in Release.
Each object retains ten physical regions and all metadata without normalization.
Sixteen changed-input controls fail per configuration. The positive fixture covers only the native instruction section, not a complete native COFF object.
No canonical implementation, normal build, runtime execution, or function credit follows.

### Native renderer reset entry

The complete reset entry at `1000A180..1000A1CF` contains eighty bytes and 21 instructions.
The adopted Main wrapper reaches it through original table cell `10065A3C`.
The pure audit checks every byte, both local branches, five body relocations, three boundary relocations, and the actual provider bindings.
Its receipt is `.local/graphics/renderer-reset-entry-contract-v1/audit-01.json`.
Its SHA-256 is `89fd1b68db93927e913dc19a7ef1b553ffbc43ba4dc0cda986edeacc015bd6fd`.
All 23 input identities match, and forty changed-input controls fail.

The receiver-table read precedes the global-byte clear, which precedes the virtual-target read.
After that provider returns, the body freshly reads the singleton and its second mode byte.
The message route freshly reads the window and passes the callback as LPARAM to genuine SendMessageA.
The other route directly calls the adopted callback, which freshly reads the singleton again.
All ordinary routes return full EAX one, with flags from the early TEST or the final provider.

Three annotated normal-return routes retain the stack packets, partial AL samples, fresh reads, and ordered memory events.
This bounded ledger is not an independent x86-semantics proof or executable provider model.
The gamma provider, callback receiver method, and global-byte owner remain unresolved.
No source implementation, normal build, runtime execution, or function credit follows.

### Private reset-entry rejection

The first fixed Debug and Release compiler pair passes, but both emitted bodies contain 78 bytes instead of native eighty bytes.
Both MOV AL and TEST pairs become direct byte comparisons. The native partial-AL samples disappear.
The virtual target enters EAX before CALL EAX, rather than a call through the table while EAX retains that table.
Later singleton and HWND loads also use EAX instead of native ECX and EDX.
These substitutions change provider-entry registers and intermediate fault states.

The ordinary branch decisions, fresh reads, S-minus-four callback packets, and S-minus-twenty message packet match.
The callback remains LPARAM. Each ordinary route still returns full EAX one through plain RET.
All 256 byte samples give equal common defined CMP and TEST arithmetic flags. Native AF remains undefined.
Those matches do not repair the changed registers or instruction body.

The receipt is `.local/graphics/renderer-reset-entry-compile-v1/inspection-v2-01.json`.
Its SHA-256 is `f2fb46aa4a8c5e40ef370f57c96263363ff83c2b974129dd27b8248bf7cb72d5`.
It retains 274 current identities and one historical CMake identity, bound to the exact accepted menu-adoption baseline.
That narrow exception changes no frozen compiler input, source, object, native requirement, or metadata rule.
The first observer and its manifest remain unchanged and unrun. The separate v2 observer performs no compiler or decoder retry.

Both complete objects retain ten physical regions, with 20,309 Debug bytes and 1,464 Release bytes.
Their actual directive sections include two inherited linker aliases, without new executable providers or storage.
Thirty changed-input controls fail per configuration. The positive fixture represents only the native instruction section, not a complete native object.
No source variant, canonical implementation, normal build, runtime execution, or recovery credit follows.

### Profile ValueEqualsDefault native contract and first rejection

Renderer export ordinal 27 reaches `10015CF0..10015D13`, a 36-byte body with seventeen instructions.
It reads the unaligned pointer at receiver offset `22h`, then its raw byte, then the raw default byte at `26h`.
The native DWORD comparison preserves zero-extended samples in EDX and ECX and returns full EAX zero or one.
Its two receiver-slot reads, saved EBP, ordered memory events, fault states, and actual return word remain mandatory.
The native receipt is `.local/graphics/renderer-profile-value-equals-default-contract-v1/audit-01.json`.
Its SHA-256 is `a5b772d1a0ad40c4d0c1311d13a90446f76f85142d89712576c61c461579355f`.

The first fixed Debug and Release pair emits thirty bytes and thirteen instructions in both configurations.
Both bodies omit the EBP frame and sample zero extensions. Their private slot is S-4 instead of native S-8.
A byte CMP replaces the DWORD CMP, and the final POP writes ECX instead of EBP.
These changes alter stack, register, alias, fault, and flag requirements.
All 65,536 raw-byte pairs retain equal equality results and equal CF, PF, AF, and ZF.
SF differs for 16,384 pairs. OF also differs for 16,384 pairs.
Those matches do not qualify the changed body.

The rejection receipt is `.local/graphics/renderer-profile-value-equals-default-compile-v1/observation-01.json`.
Its SHA-256 is `b3a46665ea6d457b4473b7b1e6bdef70eeea2f6caa52b307caceffda3641ef8b`.
All 67 identities match. The complete objects retain every header, section, relocation, symbol, auxiliary record, and string byte.
Twenty-two shared changed-input controls and 44 controls per configuration fail. Independent static inspection agrees.
The receipt records the separate shell preflight error without an unsupported complete-preflight claim.
No compiler retry, source variant, canonical adoption, original-prototype claim, or recovery credit follows.

### Renderer profile string export frontier

The retained renderer listing supplies complete wrappers for `ValueStringRep` at `10015D20`, `DefaultStringRep` at `10015D70`, and `ParsedStringRep` at `10015DB0`.
Root and independent byte comparisons match their 161 bytes and 67 instructions to the original PE.
Their direct calls reach the accepted address helper `10015D60` and existing formatter `10059E2E`.
The complete formatter witness contains 82 bytes and 32 instructions. Its provider closure remains separate.

One captured raw sample remains pending across both wrapper calls.
Each wrapper reloads the public destination after the helper and again after formatting.
An aliased output can change that later result or the actual epilogue words. A cached output return does not establish these effects.

The selection is `.local/graphics/renderer-profile-export-chain-selection-v1/SELECTION.md`.
Its SHA-256 is `c7db00970a34159cc8ec73ed81e029db5c210195924056af533392eec653bee0`.
The first readable `ValueStringRep` hypothesis remains private. Its fixed compiler pair succeeds, but both emitted bodies fail the native comparison.
The separate native contract retains all 23 instructions, including the XOR-before-byte-read fault epoch and actual formatter-return frame.
Its path is `.local/graphics/renderer-profile-value-string-native-contract-v1/CONTRACT.md`.
Its SHA-256 is `e8d538360fb507b314e18e504b719a353cc0995d0f30ba9521041b5028912ae7`.
Shared argument reuse, physical public words, the EBP frame, raw register samples, flags, and fault states remain comparison requirements.
No helper prototype, data owner, canonical source, export publication, inventory count, or component qualification changes.

### First renderer ValueStringRep proposal rejected

Both configurations emit the same 64-byte body with 28 instructions, instead of native 55 bytes and 23 instructions.
The capacity read precedes two receiver MOV stores. Native code has one receiver MOV before that read.
An added ESI save and MOVZX replace the native XOR EDX and byte read, changing pointer and byte fault states.
The emitted calls use two sample pushes instead of one shared pending word. Their stack depths therefore differ from native.
The final output read precedes ADD ESP,16. Native code performs ADD ESP,12 before that read.
An added POP ESI also changes the actual saved-slot and provider-register effects.

The complete objects contain 33,481 Debug bytes and 1,406 Release bytes.
Both retain genuine helper and formatter relocations. They also define four bytes of support BSS and retain its linker alias.
Neither correct provider binding nor ordinary stack balance repairs the changed caller behavior.

The receipt is `.local/graphics/renderer-profile-value-string-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `f4aa4fb4ecb96afd37e4c1e7fdc0a1ac6f65aed4df5016f61143d82f5f2b695e`.
All 347 driver input records remain unchanged. Fourteen outputs and ten separate packet records match.
A separate before/after record retains the macro-selected `intrin0.h` header omitted by the literal scanner.
The original include inventory remains explicitly incomplete. No frozen record is refreshed.
The adjacent independent review records both complete objects and the full emitted ledger without another decoder.
Root and independent review agree. No retry, source variant, normal build, runtime test, adoption, or function credit follows.

### Profile parser wrapper and input dependency frontier

The new static audit matches 2,734 original bytes across five complete bodies and 962 retained instruction rows.
These bodies include parser wrapper `10059EA7`, full engine `1005C814`, and input helpers `1005D270`, `1005D28A`, and `1005D2A1`.
The wrapper keeps the strlen argument pending during its engine call and passes the actual first variable-argument word address.
The engine changes its public format and argument-cursor words. Private local copies do not establish those effects.

The engine has 47 direct calls to ten targets and one indirect call through float-assignment cell `100727FC`.
That cell initially names trap `10060355`. Binder instruction `10059528` installs existing provider `1005A726`.
The byte-reader slow provider `100623AF` and input-return provider `1006248B` remain missing graphics dependencies.

The packet is `.local/graphics/renderer-profile-parser-frontier-v1/FRONTIER.md`, with its complete byte receipt in adjacent `audit.json`.
The receipt SHA-256 is `385b0a2cb6dd4364c0d853ad3e1ea2b0a0b34cd6a46a313f4f396ca301b39ecb`.
All 2,734 single-byte changes differ from the original bytes. These controls establish byte comparison only.
No new source body, compiler run, original execution, renderer qualification, or function credit follows.

### Parser input recovery and descriptor-reader frontier

The complete input-provider audit matches 972 original bytes and 350 instruction rows across five bodies.
These bodies include refill `100623AF`, unget `1006248B`, descriptor reader `10063B04`, unlocked reader `10063B69`, and allocator `1006221D`.
The new readable unget source is `src/graphics/ogl_crt_input_unget.cpp`, with declaration in `ogl_crt_input.h`.
It reuses the existing stream and allocator. It adds no storage.
It retains full-word EOF, mode guards, byte masking, string mismatch rollback, and ordered stream updates.

The sole catalogued direct caller is `1005D28A`, reached at ten complete parser-engine sites.
Those continuations discard the result and replace arithmetic flags before conditional use.
Compiler frame, size, and volatile-register differences do not alone contradict this cdecl behavior.
The source does not claim identical invalid-memory faults, arbitrary saved-stack aliases, or concurrent stream behavior.

The private focused check passes Debug and Release with assertions enabled.
It covers 256 flag combinations, EOF, character masking, rollback, writable bytes, and base/count boundaries.
Its allocation fixture checks the native inline-buffer failure shape. It does not execute the actual allocator failure route.
The allocation provider's complete native body and existing source supply the separate static review.
The first test link lacked SDK library paths. The corrected environment changes no production source.

Refill remains private because descriptor reader `10063B04` and unlocked reader `10063B69` still lack source.
The unlocked reader requires text translation, lookahead, error handling, and seek-back behavior beyond a direct ReadFile call.
The packet is `.local/graphics/renderer-parser-input-providers-v1/RECOVERY.md`.
Its native receipt SHA-256 is `b71a48053731868b79b9ff62a1cbf0d62c95d5ecb3be40c150bdbfd0aec6918c`.
Its focused-check receipt SHA-256 is `e4df80cd20fa62e6c1283836c33e0cc7d73f0f43e1f9da318578f5c2734e7ec5`.
No original execution, full parser recovery, final renderer link, or complete renderer qualification follows.

### Descriptor reads and stream refill

The readable source now includes descriptor reader `10063B04`, unlocked reader `10063B69`, and refill `100623AF`.
The reader pair is in `src/graphics/ogl_crt_input_read.cpp`. Refill is in `ogl_crt_input_refill.cpp`.
Their complete native evidence contains 794 bytes and 283 instructions in the preceding input-provider packet.
They reuse the existing allocation, descriptor table, locks, error providers, and seek provider.
Descriptor byte `05h` now has the volatile name `lookahead`. The existing 36-byte layout remains intact.

The reader retains binary input, CRLF conversion, control-Z, retained lookahead, disk seek-back, and native error routes.
It freshly samples descriptor-table entries after API calls and relevant output stores.
Refill retains mode guards, read count, cursor updates, EOF/error flags, and capacity growth.
The source preserves their cdecl component behavior without an identical-frame or invalid-memory-fault claim.

Focused private Debug and Release checks pass with assertions enabled.
They use genuine Windows ReadFile and GetLastError calls on synthetic temporary files and a closed pipe.
They cover text boundaries, error routes, lookahead reuse, and refill state updates.
Local lock, error, seek, and allocation fixtures isolate the existing provider boundary.
Those fixtures do not execute the original providers or enter the recovered library.

The packet is `.local/graphics/renderer-parser-readers-recovery-v1/RECOVERY.md`.
Its focused-check receipt SHA-256 is `5f546f888f4740ec713f3a7581c1878a5d61731ada3816972ea4a7d5c948b9dd`.
The upstream byte reader, space helper, and complete parser engine still lack source.
No original execution, final component link, complete parser, or complete renderer qualification follows.

### Parser character and multibyte helpers

The source adds six helpers at `1005D270`, `1005D28A`, `1005D2A1`, `1005D239`, `10062261`, and `100622BE`.
The four character helpers are in `src/graphics/ogl_crt_input_character.cpp`.
The multibyte pair is in `ogl_crt_input_multibyte.cpp`. The existing input header declares all six.
Their complete native evidence contains 434 bytes and 172 instruction rows.
They reuse existing stream, refill, unget, classification, locale, lock, and error providers. They add no storage.

The character helpers retain count wrap, cursor publication, full-word EOF, whitespace counting, and the native hexadecimal character transformation.
The conversion pair retains locale reader/lock routes, lead-byte classification, signed count guards, and fresh width samples.
Its native fallback can return width after API failure without restoring API output writes or changing runtime error.
The genuine Windows conversion check confirms that failed conversion can modify output on this host.
The recovered source preserves those writes.

Focused private Debug and Release checks pass with assertions enabled.
They cover the character graph, 256 digit-table inputs, code pages, lead bytes, failure fallback, and locale-counter routes.
The Windows conversion and interlocked operations are genuine. Other named boundary providers use isolated fixtures.
The fixture substitutions do not enter production or establish original runtime behavior.

The packet is `.local/graphics/renderer-parser-helpers-recovery-v1/RECOVERY.md`.
Both helper sources also compile in the normal Debug and Release library builds.
Its native receipt SHA-256 is `48e96bd567fc8c47a23f1e0f5081b4f2e4e9ceaefd5ec2d9b9d5f01b0052ffb7`.
Its focused-check receipt SHA-256 is `52cad12e48edb6445c5b916a57ac14aee259bb37f8f020c2350911aec86651e3`.
The following section now supplies the engine and wrapper. No host sscanf substitute or approximate parser enters the source.
No original execution, final component link, complete parser, or complete renderer qualification follows.

### Renderer parser engine and string entry

The source now includes parser engine `1005C814` and string entry `10059EA7`.
Their files are `src/graphics/ogl_crt_input_stream.cpp` and `ogl_crt_input_string.cpp`.
These two bodies have 2,649 native bytes and 925 instruction rows.
The engine adapts the existing readable Main parser, with renderer-specific stream, locale, decimal, scan-set, and floating state.
The complete original engine bytes match after 47 explicit provider-call changes and 26 data-operand changes.
The wrapper also matches after its two provider changes.
The existing Main multiply and shift providers match all 83 renderer bytes and supply the shared arithmetic behavior.
Those shared providers add no new bodies or data owners.

Expanded private Debug and Release checks pass with assertions enabled.
They cover modifiers, widths, suppression, scan sets, narrow/wide output, multibyte literals, CP932, floats, I64, EOF, and count outputs.
That packet checks floating token and callback packets, then writes fixed values.
The composed check below now exercises production floating conversion for its bounded cases.
Other named boundary fixtures remain outside production.

The untouched native stack word remains a source-frame limit.
The small capture sequence reads the new source frame. It does not prove identical original stack contents or empty-format results.
A failed wide conversion can also expose an unwritten local word. Identical preexisting bytes remain unproved.
Malformed scan sets retain the original unchecked search without an invalid-memory-fault equivalence claim.
The following state recovery supplies both renderer scan-set anchors through bounded mutable arrays.

The packet is `.local/graphics/renderer-parser-engine-recovery-v1/RECOVERY.md`.
Its native comparison SHA-256 is `c9db55603e028930f36657b7cbd8a023c0260949867907af7457d31b9bf41653`.
Its expanded-check SHA-256 is `cf5bf4b9f610bd10842543d57d8f4a1641964417768263090f4716cf7a92c927`.
Normal Debug and Release library builds pass with both source files.
Final renderer linkage and unrestricted compatibility remain unproved.
No original executable or DLL runs.

### Scanner and floating conversion composition

A private check now connects the scanner to actual float assignment `1005A726`.
It includes parse wrappers `1005FCE6` and `1005FD13`, extended parser `100626CA`, and packer `1005FB4E`.
The recovered digit, word, multiplication, and scale providers complete the tested numeric path.
Production decimal state, float descriptors, power tables, and scanner arrays supply their data.
No duplicate providers, new function bodies, or CMake changes enter the library.
Graphics counts remain 514 renderer bodies and 254 Main bodies.

Debug and Release checks pass with assertions enabled.
The full scanner cases now use actual floating conversion instead of fixed output values.
New cases check exact bits, destination guards, signed zero, rounding, subnormal output, overflow, underflow, width, suppression, and consumed counts.

The check retains a native rounding quirk near the least subnormal values.
Single input `1.401298464324817e-45` produces bits `00000002`.
Double input `4.9406564584124654e-324` produces bits `0000000000000002`.
Native `1005FBCF..1005FBDB` rounds the fraction and increments the exponent after carry.
The subnormal path at `1005FBF4..1005FC28` restores the earlier fraction without restoring that exponent.
Static instruction review and focused source traces confirm this sequence.
These results do not claim correctly rounded decimal conversion or original runtime output.

The packet is `.local/graphics/renderer-scanner-float-composition-v1/RECOVERY.md`.
Its driver is `check_float.py`. The receipt records all source hashes, compiler commands, executable hashes, and exit codes.
Its focused-check SHA-256 is `8a16b0c1bc0f4aede648eebfa52c07dcfc6a5a035550b20eb43c90c2f9678185`.
The callback cell binds directly to the production assignment function, so the real startup binder remains outside this check.
Locale, character-table, descriptor, error, and unreachable external routes retain explicit private fixtures.
Formatting-only references in the callback source also use unreachable assertion fixtures.
The earlier source-frame limits and final renderer linkage remain unproved.
No original executable or DLL runs.

### Mutable scanner state

`src/graphics/ogl_crt_input_data.cpp` now supplies the two scanner data symbols at `10072990` and `10072998`.
The separate mutable arrays retain six and two original bytes. They add no function bodies.
The complete 109-block relocation scan finds the two genuine scanner operands in the bounded neighbor interval.
Each literal address pattern occurs once in the original file, at its corresponding instruction operand.
These bounded results do not establish all indirect or computed uses.

Both private objects contain one provider per data symbol and no executable payload.
Their ten-byte physical span matches the original bytes, including the observed compiler gap.
No enclosing object or padding owner enters the source.
The exact historical allocation boundaries and declarations remain inferred.

Full scanner checks pass in Debug and Release using the production arrays instead of fixture definitions.
Mutation checks show that changing either array changes the corresponding parser conversion.
That packet retains its earlier floating and external-provider fixtures.
Graphics function counts remain 514 renderer bodies and 254 Main bodies.

The packet is `.local/graphics/renderer-scan-set-state-v1/RECOVERY.md`.
Its native/object receipt SHA-256 is `f051264c754b313769358e9cf3c4d25f0fc09c0414e8bb419c2278193ac45f4f`.
Its focused-check SHA-256 is `786996946a8b8f568fac7671fdcb2edf37e806c50d4d7216e0ecccea0c3aa7bf`.
Normal archive provider counts, final absolute data placement, and renderer linkage remain separate checks.
No original executable or DLL runs.

### Resource-reader cache and registry state

`src/graphics/ogl_resource_reader_data.cpp` now binds three unresolved data symbols to bounded mutable arrays.
The cache at `10075C44` uses 20 bytes. Cleanup guard `10075C58` uses one byte.
Registry head `10075C5C` uses four bytes.
The original writable bytes are zero. No enclosing object, registry entry, or gap owner enters the source.

Native initializer `10005E60` writes all five cache words and sets the internal sentinel pointer.
Cleanup `10005EA0` reads and updates the separate guard byte.
The complete 109-block relocation scan finds 52 operands into the supplied state.
The getter at `10006090` has 32 saved call sites, whose encodings match the original bytes.
One caller reads the head. The other 31 prepend registry entries through the same head word.
These results bound direct uses. Historical allocation boundaries and unrestricted indirect uses remain unproved.

Private Debug and Release checks pass with assertions enabled.
They use the actual initializer, registry getter, and empty-cache cleanup with the production data.
The cases check sentinel identity, all initialized words, registry publication, guard bits, and repeated cleanup.
Allocator and unreachable external routes use explicit private fixtures.
The nonempty tree, registration entries, and real exit-list paths remain outside this check.

Both private objects define each new symbol once, with no executable payload or data relocation.
The source adds no function bodies. Counts remain 514 renderer bodies and 254 Main bodies.
CMake now includes the data source after `ogl_resource_reader_cache.cpp`.
The packet is `.local/graphics/resource-reader-state-binding-v1/RECOVERY.md`.
Its native/object SHA-256 is `93cc105aa43375b576382a8f32ab633d2fa2937e7f1a711b8749baf0ec0dd48c`.
Its focused-check SHA-256 is `f9202e3279628bb13db2a5ab62374b510e8fcb31ffec65f932197526eb27d843`.
Normal Debug and Release builds pass with the data source.
`check_normal.py` confirms three unique providers in each current normal archive.
Each indexed member equals the current normal object byte for byte.
Both objects contain zero-initialized writable state, no undefined symbol, no executable payload, and no runtime initializer.
The symbol offsets are 0, 20, and 24 in both configurations.
The normal-check SHA-256 is `a0856fc0cf016b0e6e4c64fb01f774ebab9a74a8c43dc34783403dd9a2c8760f`.
Final absolute placement and renderer linkage remain separate checks.
No original executable or DLL runs.

### C startup callback range

`src/graphics/ogl_crt_initializer_data.cpp` now supplies the writable four-slot table at `1006A2FC`.
Its entries are null, exit-list initializer `100595E5`, stream initializer `10059A96`, and multibyte initializer `10062F73`.
All three callbacks already have recovered production source. This binding adds no function bodies or CMake source.
Counts remain 514 renderer bodies and 254 Main bodies.

The native caller at `10059936..1005993F` supplies start `1006A2FC` and exclusive end `1006A30C`.
The complete 109-block relocation scan confirms exactly three callback operands in those 16 bytes.
Both private objects retain the null slot and bind the other slots to the actual callback symbols.
They add no executable payload or runtime initializer.
No enclosing owner or compiler-gap storage enters the source.

Private Debug and Release checks pass with assertions enabled.
They use the production table and range helper `10059A40`, with private callback recorders.
The cases check call order, null entries, an empty range, and callback changes to later entries.
They establish table dispatch, not the real initialization effects of those callbacks.

The packet is `.local/graphics/renderer-c-initializer-binding-v1/RECOVERY.md`.
Its native/object SHA-256 is `be5afec46f40b8447accb92086926a5a0299ecb34060d1ae26553ff99c9556a4`.
Its focused-check SHA-256 is `ee54fbeabe99518e938b9aa7dbeaaa3bea504ee75240e3d9eea48b2269679746`.
The separate C++ initializer table, complete startup execution, final placement, and renderer linkage remain unproved.
No original executable or DLL runs.

### Resource-reader startup callbacks

`src/graphics/ogl_resource_reader_startup.cpp` adds three complete readable bodies, with 47 native bytes.
The callbacks at `10005E50` and `100060E0` occupy native C++ initializer slots 12 and 13.
The first initializes the existing reader cache and registers its cleanup.
The second sets guard bit zero, then calls registration helper `10006100`.
Registration also runs when the guard bit is already set. Failure does not restore the guard.
The helper registers the existing shared exit callback and preserves its registration result.

The source defines the one observed guard byte at `10194110`.
That byte lies in writable virtual storage beyond the original section's file bytes, so its loader value is zero.
No enclosing allocator or adjacent storage enters the source.
All 109 relocation blocks confirm the two guard operands and two initializer-table entries.
The selected bodies are not exported. Their known initializer caller ignores volatile return registers.
The source adds no assembly or duplicate provider.
Counts now total 517 renderer bodies and 254 Main bodies, or 771 graphics bodies.

Private and actual normal-object checks pass in Debug and Release with assertions enabled.
They cover callback order, all 256 guard values, repeated registration, failure, and callback changes to the guard.
The registration recorder remains private. It does not establish real exit-list or registered-callback execution.
Both normal archives contain one provider per new function and guard symbol, matching the current normal object bytes.
The guard occupies one BSS byte. No source runtime initializer appears.

The packet is `.local/graphics/resource-reader-startup-v1/RECOVERY.md`.
Its native/private-object SHA-256 is `ab9bb4d7b149eb92cab1129e23cfef3c7cae38c3985c0fd6fde15a46b4602d05`.
Its final normal-object/archive SHA-256 is `bd8ccb18f37201ae52bbcbf538f9dab74b70b2fe525ac6ef6f2ff5ad32b73130`.
Its final normal-fixture SHA-256 is `758bab413452a5e58d58c3415c824edae9d2b6d5412eb55cdf2e7caa8eb9b34b`.
The complete C++ initializer table, final placement, and renderer linkage remain unproved.
No original executable or DLL runs.

### Session renderer-resource dispatch

`src/graphics/main_renderer_session_resource.cpp` adds the complete Main body at `005D44F0..005D4503`.
Its 20 native bytes contain six instructions.
The function captures renderer cell `00F5E874`, then calls that receiver's virtual method at offset `A4`.
It forwards the output pointer and preserves the full 32-bit result.
The source adds no null fallback, data owner, or assembly.
The renderer cell retains its existing owner in `src/menus/bff_input.cpp`.
Graphics now totals 517 renderer bodies and 255 Main bodies, or 772 bodies.

The actual OpenGL table word `10065A9C` targets method `1000B480`.
That complete method does not read incoming EDX. It reloads its output pointer from the formal stack argument before writing through it.
Both returns clean one argument word. Its earlier allocation call uses the native RTS cdecl stack contract.
The new source therefore needs no hidden EDX argument.
This bounded review does not qualify the complete allocator or DirectX provider.

Private Debug and Release checks pass with the actual dispatcher and session-resource lifecycle source.
They check full return words, null output forwarding, captured receivers, and callback replacement of the renderer cell.
They also cover 255 creations and the native repeated-failed-slot cleanup behavior.
The renderer object and virtual methods remain private fixtures.

The packet is `.local/graphics/renderer-session-resource-v1/RECOVERY.md`.
Its native SHA-256 is `a072f8ec96b14a7e5802a5323386c10eac35333fd3dc2c12131d48ef66898ca3`.
The composed fixture is `.local/core/session-renderer-resources-v1/check.py`.
Its private-check SHA-256 is `524e8fd89e00473c677912683e4af78791e78e6af258ad4c860fd3ed7f214e88`.
Normal Debug and Release builds and the composed normal-object fixture also pass.
The normal archive audit confirms unique current providers for the dispatcher and existing renderer cell.
Its SHA-256 is `f085f1b35daf417c4bfebeac4ceabdccf100125ee67add6730b111ea4c04e76f`.
The actual OpenGL provider-contract SHA-256 is `e7183bb52c3ee003318c47701de78a8cae30d77085745d496aa3a2c37724a669`.
The composed normal-fixture SHA-256 is `5b3c32ecb11dc20d254ce63e7d50243ef33e6cced0667724b426c298a0f1b6ab`.
Real virtual-provider execution, final renderer linkage, and unrestricted compatibility remain unproved.
No original executable or DLL runs.

### Window renderer dispatch and named STP input

`main_renderer_window.cpp` adds four complete Main dispatchers at `005D34A0`, `005D3A60`, `005D4480`, and `005D40C0`.
Their native bodies contain 25, 24, 27, and 14 bytes.
They forward through the captured renderer to slots `EC`, `100`, `3C`, and `E8`.
Only slot `100` retains a native null-renderer no-op. Slot `E8` preserves the full 32-bit result.
The actual OpenGL setter methods consume formal stack arguments without a hidden incoming EDX value.

`main_image_named_stp.cpp` adds named loader `005D3A80..005D3AC3`, with 68 native bytes.
It preserves the initial file word as the original output-pointer value, then clears the caller's output before open.
Only open result 1 permits the existing STP decoder call.
The source freshly reads the file word after decode and retains the decoder result across close.
It reuses the existing core file aliases and adds no validation, rollback, decoder copy, or data owner.
The complete batch adds five bodies and 158 native bytes. Counts now total 517 renderer bodies and 260 Main bodies, or 777.

Private Debug and Release checks pass with assertions enabled and only Windows or MSVC runtime imports.
They cover argument words, opaque pointers, receiver replacement, the null no-op, and full status values.
Loader cases cover exact open success, retained output writes, unchanged initial file words, and decoder changes before close.
The file, decoder, and virtual-method providers remain private fixtures.
The source preserves valid component behavior without exact private stack addresses or invalid-state fault claims.

The packet is `.local/graphics/renderer-window-dispatch-v1/RECOVERY.md`.
Its native/private-object SHA-256 is `0037da38ba99646a3f865dee5832419e9754333bc8806a6d77139179a90acdf0`.
Its private-fixture SHA-256 is `b5ffbfc99bf4f0d2474cbd39aeded6cbde98f877ac3c33c2b3211877187265dd`.
Normal Debug and Release builds and normal-object fixtures also pass with the same private provider boundaries.
The normal audit confirms all five unique archive definitions and exact current object-member identity.
It also confirms the existing renderer-cell, STP-decoder, and core file-provider bindings.
The normal-fixture SHA-256 is `7d437838886edbff81f6752717978c46abb553ad72297cbe6185b9887e49dfcc`.
The normal-audit SHA-256 is `24f71f0a0d1569bd471be39e45988f7bd9be44f8293a8a6de1d0af5ce88e4278`.
The complete renderer providers, final linkage, and unrestricted compatibility remain unproved.
No original executable or DLL runs.

### Native window setter providers

`ogl_window_state.cpp` adds three complete OGL providers behind the recovered Main window dispatchers.
Callback setter `10015770..10015787` contains 24 bytes and writes three pointer fields in the native order.
Flag setter `100157A0..100157A9` contains 10 bytes and writes only receiver byte `52`.
Priority setter `100341B0..100341C3` contains 20 bytes and writes receiver byte `4F`, then the raw priority word.
Concrete table `100659F8` selects them through slots `3C`, `100`, and `EC`.
Their actual methods use ordinary thiscall arguments and RET 12, RET 4, and RET 8, without hidden incoming EDX values.

The priority word at `1016FA24` is the existing accounting anchor `1016FA1C` plus 8.
The source reuses that anchor and adds no alias cell or storage owner.
All three setters preserve low-byte flag behavior without Boolean normalization or floating-point conversion.
The batch adds three bodies and 54 native bytes. Counts become 520 renderer bodies and 260 Main bodies, or 780.

Private Debug and Release fixtures pass through the actual Main dispatchers and all three actual OGL methods.
They check complete receiver buffers, callback pointers, raw words, low-byte writes, and the existing null-renderer no-op.
The fixture supplies only the renderer cell, virtual table, and accounting buffer.
These substitutions do not prove native accounting ownership, table linkage, or complete renderer execution.
The source proof excludes exact private frame addresses and invalid-state fault identity.

The packet is `.local/graphics/renderer-window-providers-v1/RECOVERY.md`.
The native/private-object SHA-256 is `64feaf9f5efb553366cf58643ca6ab8a96e02a0a9c42dda7e3a8b78c211dc961`.
The private-fixture SHA-256 is `e3c0b6cec8c119e8a4bad7577e3e511bf47ce6f75aeaa5d5405ad3dde233f2d9`.
No original executable or DLL runs.

Normal Debug and Release builds and normal-object fixtures pass.
The normal audit confirms all three unique archive definitions and exact current object-member identity.
The existing accounting anchor still has no archive provider in either configuration.
The normal fixture uses the same private table and accounting buffer described above.
The normal-fixture SHA-256 is `1dfd56cc5d75ea4bd03350251a1aaccc7566b9ccb150b0af62ce5730e00e8a1b`.
The normal-audit SHA-256 is `de9cbb6fdc5979464ede7836ee93973d9d7cd09e252da7b2b870e3741fe2c87f`.

### Session resource factory and lifetime tables

`ogl_session_resource.cpp` adds complete renderer factory `1000B480..1000B51B`, with 156 native bytes.
Concrete renderer table slot A4 selects it for existing Main caller `005D44F0`.
The factory preserves the initial allocation word, exact field writes, output publication order, and serial wrap.
It accepts any nonzero allocation status, checks the returned pointer, and returns exactly 0 or 1.
It adds no output-pointer guard or failure rollback.

Five lifetime methods at `1000CCC0`, `1000CCD0`, `1000CCE0`, `1000D260`, and `1000D270` add 79 native bytes.
They preserve actual receiver adjustments, full release results, destructor-before-flags order, and optional free behavior.
They reuse existing native reference, destructor, and memory-provider functions.
`ogl_session_resource_data.cpp` defines the two actual tables at `10065800` and `1006580C`, totaling 20 bytes.
The five table relocations target the recovered lifetime methods.
It also defines the four-byte loader-zero serial counter at `10079DC4`.
Both direct native counter references occur in the factory. No enclosing storage owner is invented.
The batch adds six bodies and 235 native bytes, with three data owners totaling 24 bytes.
Counts become 526 renderer bodies and 260 Main bodies, or 786.

Private Debug and Release fixtures pass with the actual Main dispatcher, six new functions, and new production data.
They cover allocation results and pointer variants, callback changes, all object bytes, serial wrap, and output/counter alias order.
Lifetime cases cover actual table entries, receiver adjustments, full return words, and low-byte deletion flags.
Existing allocation, reference, destruction, and free providers remain private fixture boundaries.
The base-table anchors use private address-only placeholders. Those placeholders do not enter production.
Static checks cover every native instruction, table word, zero-fill extent, source definition, and new table relocation.

The packet is `.local/graphics/renderer-session-factory-v1/RECOVERY.md`.
The native/private-object SHA-256 is `1c09c61eaf6b50e154f42768accddf5d6e2e7ab1bea6fcfdd02344d02620d72c`.
The private-fixture SHA-256 is `1966ae01de05f92bb201eb34c0069394ce17e3c4c1c46d68bc9117f7ff34d45f`.
Renderer-table linkage, unresolved base tables, and complete memory-provider execution remain unproved.
No original executable or DLL runs.

Normal Debug and Release builds and normal-object fixtures pass.
The normal audit confirms all six unique function definitions and three unique data definitions in the current archives.
It checks exact current object-member identity, all five table relocations, and eight existing helper or data-provider bindings per configuration.
The normal fixture retains the private allocator, reference, destructor, free, and base-table boundaries described above.
The normal-fixture SHA-256 is `7a5601d4c6f5ab4163efc168c73111a81fe61a0aa20736081fa0efa7bdbfcdcf`.
The normal-audit SHA-256 is `b1df63d41ab6c19d07a56149d2058b79315f112dec19b83b576cf7aec20e5227`.
The archive audit was refreshed after the final core and physics rebuild. All graphics objects consumed by the passing fixture remain unchanged.

### Named-resource base table owners

`ogl_named_base_tables.cpp` defines both complete base interfaces used by the session factory and existing resource lifetimes.
Primary table `10065550..10065557` contains two entries for existing pure-call provider `1005954C`.
Secondary table `100656D8..100656E3` contains existing retain `10005F30`, release `10005F40`, and delete `10006110`.
Distinct following float constants bound both table extents.
All four target functions already exist. This batch adds no function bodies and no substitute providers.
It adds two data owners totaling 20 bytes. Graphics counts remain 526 renderer bodies and 260 Main bodies, or 786.

Private Debug and Release compilation and native/COFF checks pass.
The audit checks all five native entries, complete existing target bodies, source definitions, and exact pointer relocations.
The normal audit also checks unique current owners and actual target-provider archive bindings.
This data-only change adds no runtime algorithm or execution fixture.
The packet is `.local/graphics/renderer-named-base-tables-v1/RECOVERY.md`.
Its native/private-object SHA-256 is `13994bb443988e1fba8519287c2582fdfb5c566ca876a185dea8c842cee9cb50`.
Its private-compile SHA-256 is `d4a8bd76d53d0e548927442f46b420464a4af4be7f7c77819bed486d00df6f6f`.
The historical session-factory fixture still substitutes the two base-table anchors; these real owners now close their production definitions.
The allocator implementation exists in physics. The following binding section closes the former OGL RTS import boundary.
Complete provider execution and final renderer linkage remain unproved. No original executable or DLL runs.

Final normal Debug and Release table audits pass.
Both owners are unique current archive members. All five relocations and four existing target-provider bindings match current objects.
The factory and base destructor reference these actual table owners.
The final normal-audit SHA-256 is `6e17ff88fd2eb8f47b0482e9dd0b6fb8ccf01ec9b0048d92b23f64af7d1d1702`.

### Renderer memory provider bindings

The two existing OGL memory bridges now tail-jump to the actual recovered RTS allocation and free providers.
Native imports `10057D0E` and `10057D08` resolve to shipped RTS exports `1000C530` and `1000C5B0`.
The source reuses their existing physics declarations and implementations.
It adds no forwarding frame, copied argument home, adapter body, or state owner.
Both incoming and returned register, flag, and stack packets remain intact.
The bridge objects no longer reference the original `_memAlloc` or `_memFree` imports.
No function is counted again. Graphics counts remain 526 renderer bodies and 260 Main bodies, or 786.

Private Debug and Release transport fixtures and native/emitted audits pass.
The fixture checks live registers, flags, exact stack identity, public-home mutations, and complete return words.
Its trace targets substitute only the provider boundaries in the private executable.
The normal audit separately checks the unique real physics providers and records their transitive dependencies.
The packet is `.local/graphics/renderer-native-memory-binding-v1/RECOVERY.md`.
Its native/private-object SHA-256 is `bcc170f494af06cec07de09f312f8806efd72d6a378456ee42e59bfe1fcb70c3`.
Its private-fixture SHA-256 is `4e847cee148ca0e16447fd5c8805ecfcfec9c7c2ad4b78d5ccdfedc246c68fc0`.
Complete allocator execution and final renderer linkage remain unproved. No original executable or DLL runs.

The same batch also binds Main allocation `005CFCE4` and free `005CFCCC` to those actual RTS providers.
Both existing Main free aliases change, giving three source aliases at two native addresses.
Private Debug and Release Main packet checks and native/emitted audits pass.
The packet checks use exact emitted COFF slices because the whole runtime object contains unrelated imports.
Each slice retains its original instruction bytes, function symbol, and target relocation.
The separate normal audit checks the actual whole archive member and real target providers.
Across both components, four original RTS memory-import edges change, with no new body or owner credit.

Final normal Debug and Release packet checks and archive audits pass for both modules.
The OGL fixture links the whole current bridge object. The Main fixture uses the exact current object slices described above.
Both whole archive members match their current objects. Each canonical allocator provider has one current archive definition.
Every direct project dependency of these provider objects also has one archive definition.
Their external dependencies are Windows `GlobalAlloc`/`GlobalFree` and MSVC runtime symbols.
This audit does not establish recursive component closure or execute the complete allocator.
The final receipt SHA-256 values are:

- OGL packet: `85dbd5f2cafff6e76990a33efc23770e8ac101a3a62682ed23eef2532080672f`.
- OGL audit: `3632625e05356367e47b174a36b9d3b0892fcad95c8c1dbc6b28bc7227aa84d8`.
- Main packet: `a94bde440628f40fef84ef2cbe51fb54140d3c87d6c2d2302fec0bfe443b0f19`.
- Main audit: `cb65d21cd72f90dd65100aacdab5adeca3483e542a7ad15772ff5f2e39af84a8`.

### Shared renderer startup profile providers

`rts_program_profile_native.cpp` supplies the actual RTS ProgramProfile read and lifetime chain used by renderer startup imports.
It adds eight complete RTS bodies, totaling 849 native bytes:

| Function | Complete native span | Bytes |
| --- | --- | ---: |
| Default constructor | 1000D880..1000D89F | 32 |
| Filename constructor | 1000D8A0..1000D8D5 | 54 |
| Destructor | 1000D8E0..1000D92A | 75 |
| Deleting destructor | 1000FD30..1000FD51 | 34 |
| Text GetOption | 1000DCB0..1000DD7C | 205 |
| Integer GetOption | 1000DD80..1000DDDD | 94 |
| Section lookup | 1000E000..1000E08B | 140 |
| Entry lookup | 1000E090..1000E166 | 215 |

The source reuses canonical network and physics providers. It adds no production substitutes or duplicated child helpers.
The separate data source defines three actual owners totaling 12 bytes.
Table `100253B0..100253B3` contains the deleting destructor. Independent ProfileValue construction proves the following table starts at `100253B4`.
The remaining owners are number format `1002B9F8` with three bytes and section format `1002BA00` with five bytes.
These shared RTS bodies do not change the graphics count of 786.

The source preserves unaligned list fields, callback-sensitive cursor reads, captured successors across free, and constructor store order.
Text lookup copies its fallback first and retains native modular capacity subtraction without added guards.
Integer lookup converts its selected text even when lookup reports failure.
The public integer output and deletion flags are read after their native callback boundaries.

Private Debug and Release fixtures and native/emitted audits pass.
The fixtures compose all eight actual bodies and three data owners with substituted external provider boundaries.
They cover lookup, fallback, truncation, section stops, callback cursor replacement, destruction, and actual public argument-home mutations.
The proof uses ordinary valid Win32 ABI. It excludes native scratch-register, flag, fault-register, and private-frame identity.
In particular, arbitrary replacement naked allocator predicates that inspect caller scratch registers remain unqualified.
The fixture does not execute the complete real allocator, locale, or file-parser chains.

The private packet is `.local/graphics/renderer-program-profile-v1/RECOVERY.md`.
Private fixture SHA-256: `b2124272a0605a4c28960023ef883b36b6855e40c2971f9cd3432f0fffcd4a72`.
Private audit SHA-256: `e9c6773326ba4b285ab98e0d2cb01b57182b5a18fd412c8e50344ee27be829c3`.
Renderer reader `1001A700` and writer `1001ACC0` remain missing. The following section supplies RTS setters `1000DA20`/`1000DC70`.
Actual renderer import binding, export publication, and final component linkage remain unproved.

Normal Debug and Release profile fixtures and archive audits also pass.
All eight function definitions and three data owners are unique current archive members.
All eight reused child-provider symbols bind to their actual current reconstructed archive members.
The normal fixture SHA-256 is `dab3531cf0b5a4d53acc7e75edd9a9ae35e78e80c45b7f6c9fab58ae68119a10`.
The final normal audit SHA-256 is `38155edf05725f26a7e8538b6f3488c1eb11664930ce25aae4288f156475b770`.
The audit was refreshed after the final physics rebuild. All four fixture-consumed object hashes remain unchanged.

### Shared startup profile setters

`rts_program_profile_setters.cpp` supplies text setter `1000DA20..1000DC66` and integer setter `1000DC70..1000DCAE`.
They add two shared RTS bodies totaling 646 native bytes. Graphics stays at 786 bodies.
Three actual format owners add 14 bytes at `1002B9E4`, `1002B9EC`, and `1002B9F4`.
The source reuses the prior actual lookup chain, entry constructor, formatter, and allocator.

The setters preserve raw DWORD flags, low-byte stores, public argument reloads, and callback-sensitive list updates.
The allocation output directly precedes both native 100-byte scratch buffers.
Failed link allocations retain native success returns, leaked allocations, and the possible null-head fault.
No rollback, success fallback, or null guard is added.

The combined Debug and Release fixtures and native/emitted audits pass privately.
They cover every allocation stage, head and nonhead section movement, callback list changes, scratch adjacency, and public argument-home changes.
External providers use test-only trace or host CRT fixtures. The real allocator and file parser do not execute.
The proof uses ordinary Win32 ABI and retains the previously stated scratch-register and private-frame limits.

The callback probe also exposed Release pointer shadows in the prior text and integer getters.
Local optimize-off regions now preserve their required public section/key reloads. No body is counted again.
The prior private fixture and audit pass again; its earlier normal receipts precede this correction.
The combined fixture adds specific getter section/key mutation probes that the earlier fixture did not cover.

The packet is `.local/graphics/renderer-program-profile-setters-v1/RECOVERY.md`.
Private combined fixture SHA-256: `8ea229ec09899af80b9ac98999f991c834d82e18afaf976a82a307522baa58a3`.
Private setter audit SHA-256: `88d16656525895d1f796d332b8c7b256c28fc4dd246cf240507b7888c1d615bb`.
Renderer startup reader `1001A700` and writer `1001ACC0` remain missing.
Their shared RTS method providers now exist. The following startup section supplies both renderer bodies.

Normal Debug and Release fixtures and archive audits now pass for both profile packets, including the corrected getter object.
The setter audit checks both new functions, three owners, and five actual reused provider bindings as unique current members.
The read-chain audit checks its existing eight bodies, three owners, and eight actual reused provider bindings.
No production source changed after freeze.

- Combined normal fixture: `4856e34a13812389adfe921b731b9ba1ea61fa3c46b753284b0385f3531db4a6`.
- Setter normal audit: `df50c1132ce773219115caa2463f8782b3d380ed8b3bf0f48bc2c8eb35dea4d4`.
- Refreshed read-chain normal fixture: `1df386adb1875a665027eabe332f239474737366ab6056efcef9dbf143629e16`.
- Refreshed read-chain normal audit: `bd4ee093691b5508ca54c27edd7bc8b40d46ab401b83f7087aabc800f3262b9f`.

### Complete renderer startup profile bodies

`ogl_startup_profile.cpp` supplies reader `1001A700..1001AA9F` and writer `1001ACC0..1001AE22`.
`ogl_startup_profile_number.cpp` supplies their actual numeric dependencies at `1005A33B..1005A391` and `1005EC6B..1005ECE9`.
The four new OGL bodies total 1,497 native bytes. Graphics now contains 790 bodies: 530 OGL and 260 Main.
The data source supplies 41 actual address-specific string owners totaling 674 bytes, excluding alignment padding.

Seven original profile import thunks bind directly to the existing actual canonical RTS constructor, destructor, getters, setters, and save provider.
The audit checks their exact shipped import names and RTS export targets.
No adapter or existing shared RTS body is counted again.
Each startup body captures the actual `glGetString` IAT slot once and uses that captured provider for its three identity queries.
Both directory API calls also bind to their actual existing RTS providers at `10008040` and `10007EE0`.
No original RTS directory or ProgramProfile import remains in the new object. These bindings add no body credit.

The reader preserves failed-read defaults, native scratch layout, immediate partial updates, sentinel checks, and profile destruction.
Its anisotropy clamp retains the native exact-integer x87 comparison before choosing the stored float.
The writer reads receiver fields freshly after prior callbacks and advances only on exact success one.
It passes null GL strings unchanged and captures the complete save result across destruction.
Existing actual x87 truncation remains the anisotropy conversion provider.

The numeric wrapper uses actual locale state, unsigned character classification, and the existing extended parser and packer.
Its record provider preserves status mapping, consumed length, untouched words, and public argument reloads.
Small inline-assembly blocks retain the observed x87 conversion and load/store behavior.

Private Debug and Release boundary fixtures and complete native/emitted audits pass.
A separate fixture also passes with the actual existing numeric parser, scaling, packing, descriptors, and power tables.
Boundary fixtures substitute external providers; the numeric composition substitutes only classification and length boundaries.
The proof uses ordinary valid Win32 ABI and retains the stated private-frame and unrelated scratch-register limits.

The packet is `.local/graphics/renderer-startup-profile-v1/RECOVERY.md`.
Private boundary fixture SHA-256: `778204ebb8fbab97cce46e99275ff7e2d1991c870ef90394d89b06e6ca11c755`.
Private native/emitted audit SHA-256: `a8753f52893ca6ca1b20e21153ba81cb06d2dd4cf6ea7acbedcd2890e66d29e0`.
Private actual-number composition SHA-256: `9fe06d6474d9dc85ee0b2eecbab87f76027df09be4d5b7f588893736ff07742b`.
The complete capability owner and default-string view remain unresolved. No duplicate state owner is defined.
Upstream initialization callers, unresolved state, export publication, and final component linkage remain genuine gaps.

Normal Debug and Release startup fixtures, actual numeric composition, and archive audits also pass.
All 45 new definitions are unique current archive members. All 15 reused provider bindings match their actual current objects.
No production source changed after freeze.

- Normal startup fixture: `cd80abd3acdc803cdef392c3509cec5d3672d38d780937aeb0ab7c4b6dc2ef33`.
- Normal actual-number composition: `63419aa6025aea4c6c135850ede2c2556f60467cb0cf3893b788390b7e8669a2`.
- Normal archive audit: `6604ce124fd0c31fbb00f638c2fd1fb1b3d483900f5bc8859d3afb4a55207bfb`.

### Renderer profile startup entry and fallback

`ogl_startup_fallback.cpp` supplies entry `1001A5D0..1001A5E9` and fallback `1001AF90..1001B041`.
These two complete OGL bodies total 204 native bytes. Graphics now contains 792 bodies: 532 OGL and 260 Main.
Actual renderer table `100659F8` slot E8h, cell `10065AE0`, points to the entry.
The entry supplies real configuration view `10079ED0` to the completed reader and selects fallback unless the complete result is one.

Fallback loads the actual capability maximum and preserves sequential ordered x87 comparisons.
It uses signed width thresholds 1600, 1280, 1024, and 800 to select levels 2, 4, 8, and 16.
A final ordered comparison caps values above 32.
It calls the completed actual writer, ignores its result, and returns one.
No success repair, width normalization, or guessed object initialization is added.

Four actual float owners add 16 bytes at `10065F48`, `10066178`, `1006617C`, and `10066184`.
The two-value owner fills an existing genuine declaration used by region drawing.
The existing actual float-eight owner at `10066180` is reused and receives no new credit.
Configuration and capability storage remain genuine undefined views; no enclosing state extent is invented.

Private Debug and Release boundary fixtures and complete native/emitted audits pass.
The fixture checks signed width boundaries, equality, NaNs, infinities, denormals, untouched bytes, and native writer-failure handling.
A second fixture composes the actual entry, fallback, reader, and writer through success and failure paths.
External provider fixtures and the previously stated valid-ABI and private-frame limits remain explicit.

The packet is `.local/graphics/renderer-startup-fallback-v1/RECOVERY.md`.
Private boundary fixture SHA-256: `9496d75f1715f5b6cd6e9e6fa5e5f65db32564f3f50ce22b85efe7c3f6139341`.
Private composed fixture SHA-256: `d553c9252e42ae42a875ec47c52eb4a19c3a3c8f3966e1e285462c77bf440bff`.
Private native/emitted audit SHA-256: `4a78199b935567cceb490d3f170c1ca1fd6f22cc6c6cda3ac7b78c898d9aaaa2`.
Construction, state ownership, full renderer table binding, export publication, and final component linkage remain genuine gaps.

Final normal Debug and Release boundary fixtures, composed startup fixtures, and archive audits pass.
All six new definitions are unique current members. The actual reader, writer, and existing eight-constant members are current.
No production source changed after freeze.

- Normal boundary fixture: `769ff085238f8d5fda8cc123ac1e8d2e889511ffbdde970e8ec71b05015b6c18`.
- Normal composed fixture: `06b2c9e468ce68e62f87c0a137f38fafad447c182681709e2f2bb77af03b4198`.
- Normal archive audit: `9ae6402b3edb70c8853e338a716cf9f118fbe4990ab064a5bf85a4002cb201e5`.

### Configuration construction and lifetime

`ogl_configuration_construct.cpp` supplies six complete OGL bodies totaling 212 native bytes.
The constructor is `1001A670..1001A6F8`; its scalar deleting destructor is `1001CF40..1001CF5F`.
The actual static initialization chain consists of `1001A320..1001A329`, `1001A330..1001A339`, `1001A340..1001A34B`, and `1001A350..1001A35A`.
Initializer cell `1006A12C` points to the first entry.
Graphics now contains 798 bodies: 538 OGL and 260 Main.

The complete configuration table at `10066158..1006615B` adds one four-byte owner pointing to the actual deleting destructor.
All three constructor/destructor installations and their genuine relocations agree on that table.
Following zero alignment is excluded. An independently referenced double at `10066160` bounds the next object.
The emitted table is read-only and has one relocation to the actual destructor.

The constructor preserves native BYTE/DWORD store order, the unaligned field, untouched byte 3Fh, and the self-pointer to receiver+44h.
The deleting destructor captures flags before installing the table, then optionally calls the actual existing free provider.
The startup chain constructs before registering its actual exit callback and returns the complete registration result.
The exit callback resets only the configuration table word.
Global configuration storage remains a genuine undefined, unsized view. No inferred enclosing allocation is added.

Private Debug and Release fixtures and complete native/emitted audits pass.
The fixture checks the byte image, unaligned receivers, self-pointer, table invocation, free ordering, and a public flags-word alias.
It also checks registration callback order and changes that persist after registration returns.
External free/registration providers use private traces; real allocator and exit-list execution remain outside that fixture.
The prior valid-ABI, private-frame, and unrelated scratch-register limits remain explicit.

The packet is `.local/graphics/renderer-configuration-construct-v1/RECOVERY.md`.
Private fixture SHA-256: `406901c8a614681fd629d7449281841b32cd75fd647834b1a869cec89a9a97a9`.
Private native/emitted audit SHA-256: `1f52694319ad1354c6fe90c32093076c403a2f0f8cf5d368d19c7f74b3bfec23`.
Complete initializer-array binding, genuine state extents, export publication, and final component linkage remain unproved.

Final normal Debug and Release fixtures and archive audits pass.
All seven new definitions are unique current members. The read-only table relocation and both actual reused providers match current objects.
No production source changed after freeze.

- Normal fixture: `23b4e0dfce6178a363bacd1695531292a00008134b679fea01e7894ff1971245`.
- Normal archive audit: `22c33eac274640828ca9e3b72d3ec77b48a1da3eea37a359f95337ea5c04c434`.

Normal Debug and Release checks pass 98,772 groups each against two current archive origins. Complete native/emitted audits and independent review pass. Complete renderer interface-table ownership remains unproved.

Normal Debug and Release checks pass 110,916 groups each through four current archive origins. Complete native and emitted checks and independent review pass. ShowWindow remains the only controlled operating-system boundary; no real window changes occur.

Normal Debug and Release each pass 66,988 groups through eleven exact current archive origins.
All native frames, readable pop boundaries, canonical providers, and temporary-manager limits retain their stated qualification.

## Material resource creation and virtual lifecycle

This packet recovers seven complete rend_ogl.dll functions. It adds three complete readonly tables. The new code keeps the original instruction order.

| Native span | Bytes | Function |
|---|---:|---|
| `100296E0..10029757` | 120 | See native.json |
| `10029760..1002983A` | 219 | See native.json |
| `1002A9C0..1002AAE6` | 295 | See native.json |
| `1002AAF0..1002AC27` | 312 | See native.json |
| `1002AC30..1002AC32` | 3 | See native.json |
| `1002AC40..1002AC42` | 3 | See native.json |
| `1002DE60..1002DE98` | 57 | See native.json |

The seven spans contain 1,009 bytes and 308 instructions. Both private configurations match every original instruction byte after checked relocation fields. Each relocation retains its original module-specific provider or input view. The two identical RET4 entries remain separate functions.

The creators publish their output slot at original entry ESP minus four bytes. The actual RTS allocator receives this address through the existing OGL tail bridge. The fixture checks its public home, operation words and three pending callback arguments. It also checks callback changes to the selected slot container.

A failed allocation or unsupported capability mode leaves the allocated GL list unchanged. The original functions do not release that list. Both creators preserve this failure behavior. The effect objects retain their original capability-selected table and strength field.

Both effect methods publish their original 16-byte color packet. The original x87 loads, products and rounded DWORD stores remain in order. The combiner method retains the integer comparison flags across its x87 sequence. The methods preserve captured enable/texture function pointers and fresh late capability reads.

The deleting entry loads the list identifier before installing its base material table. It clears that identifier after the GL callback. It then calls the actual base destructor and reads the original public deletion flag. The real refcount provider reaches this entry through the installed table.

The tables start at 100667C0, 100667D4 and 100667E8. Each contains five code pointers and occupies exactly 20 bytes. Separate constructor installations establish their starts. Eleven independent FCOMP operands use the preceding FLOAT at 100667BC. Two independent FCOMP operands use the next FLOAT at 100667FC.

All fifteen original cells have HIGHLOW base relocations and readonly PE protection. The compiled tables contain fifteen exact DIR32 provider bindings. Both immutable baseline archives have no overlapping address-named owners. No neighboring scalar or padding receives ownership credit.

The private fixture passes 25,875 groups per configuration across twelve masked x87 control settings. It composes fifteen actual source origins. Three cases use the installed tables for apply, terminal, retain, release and deletion. The other cases compare whole native instruction references with the recovered entries.

The references retain the complete original spans and bind the same actual child providers. Static checks compare both reference and production bytes against the PE. Selected child ranges retain their original payloads and relocation targets. These checks prevent a matching approximate pair from becoming the only evidence.

The OpenGL import leaves and the RTS custom-memory dispatcher are controlled test boundaries. The dispatcher checks the actual operation1000C110 address but does not execute that operation. The fixture uses the actual allocator, free, defaults, operation code and data objects. Unentered direct-memory alternatives abort if reached.

The executable import check runs before execution. It rejects original game DLLs and OpenGL imports. Only reconstructed fixtures execute. The original DLL remains static evidence. The historical fixture stdout says controlled GL only; this contract also records the controlled memory dispatcher.

The builder and renderer state remain unsized views without new ownership credit. Complete upstream builder10029840 and renderer1004D440 remain unrecovered. Reused readable providers retain their existing private-frame, incidental-register and fault-stack limits. This packet does not qualify arbitrary callbacks or a complete renderer.

Shared normal checks pass in both configurations. Run check.py --normal, owners.py --normal and audit.py --normal after common builds. The additive fragment lists three source files and their /Oy- and /Gy- requirements.

Normal Debug and Release each pass 25,875 groups through fifteen exact current archive origins and twelve masked x87 control settings.
All seven native bodies and three complete tables pass.
OpenGL leaves and the lower memory dispatcher remain controlled boundaries.

## Material build setup and completion

This packet recovers six complete rend_ogl.dll functions. They connect the existing material creators to setup, commit and failure cleanup. The six functions contain 1,695 bytes and 500 instructions. Both private configurations match all original bytes after exact provider bindings.

| Native span | Bytes | Function |
|---|---:|---|
| `10029490..100296DE` | 591 | `build_ogl_effect_material_10029490` |
| `10029840..1002997A` | 315 | `finish_ogl_material_10029840` |
| `10029980..10029AC0` | 321 | `finish_ogl_effect_material_10029980` |
| `10029AD0..10029C43` | 372 | `build_ogl_base_material_10029ad0` |
| `1002DDF0..1002DE11` | 34 | `select_ogl_material_unit_1002ddf0` |
| `1002DE20..1002DE5D` | 62 | `set_ogl_material_texture_1002de20` |

The setup methods call the actual existing base or effect creator. They preserve the original GL-list failure leaks and callback order. The base method publishes its four white color words in the original 16-byte packet at entry ESP minus sixteen. The effect method uses the original black color input.

The finalizers capture the unit count before the disable loop. They keep one captured disable function through that loop. They reread current unit state after callbacks and restore unit zero at the original points. The extended finalizer skips both original public unit indices without changing their stack words.

Both finalizers call the actual existing GL-error provider. Their TEST AL consumes only its boolean byte. Its implementation calls glGetError once and publishes no argument address. Its private frame and incidental upper EAX are outside this bounded composition. The original three diagnostic words remain in the caller packet through the call.

On error, the current material reaches its actual release and deleting providers. After release returns, the finalizer rereads the live container and index before clearing the selected slot. It does not clear a captured old slot. This preserves callback changes to the container.

On success, each finalizer writes the original full metadata words and one flag BYTE. The other bytes in that flag word remain untouched. It then rereads and increments the original container count. The base method returns with RET12; the effect method returns with RET24.

The unit helper writes the selected unit before its callback. It rewrites its original public word with the texture-base sum and tail-calls the actual selected callback. The texture helper keeps its receiver across GL calls and rereads the unit field before writing the cache. No new status, rollback or null fallback is added.

The private fixture passes 76,032 groups per configuration across twelve masked x87 control settings. It links seventeen actual source origins. Inputs include signed-zero, infinity, NaN and denormal alpha words. Cases cover captured counts, changed unit state, GL errors, allocation failures and callback changes. Golden assertions check complete record words, untouched neighboring bytes and the actual cleanup path.

Whole native instruction references use the same actual child providers. Static checks compare both reference and production against all original spans. Every named relocation and resolved same-object target is checked. Both ESP and x87 stack depths agree at every native branch join. Selected canonical providers retain their original generated bytes and bindings.

The original alpha word, black color and two diagnostic paths are checked as input evidence. Their views remain unowned. State100DC330 also remains an unsized external view. The new production object defines no data. No neighboring object or table extent is inferred.

OpenGL import leaves, predicate callbacks and the lower memory dispatcher are controlled test boundaries. Actual creators, material tables, refcounts, deletion, memory bridges and allocator/free code compose. The operation1000C110 address is checked but its direct backend is not executed. Unentered direct-memory alternatives abort in the fixture. No host GL or original game module executes.

The import gate runs before fixture execution and rejects original-module or OpenGL imports. Only reconstructed fixtures execute. New output subdirectories use new D-drive junctions beneath the H-drive packet. Immutable baseline archives and affected files were copied and checked before production edits. No older sealed path moved.

The upper100282E0 and10029010 callers remain unrecovered. The large1004D440 manager also remains unrecovered. Reused readable child providers keep their existing private-frame, incidental-register and fault-stack limits. This packet does not qualify arbitrary callback frames or a complete renderer.

Shared normal results remain pending. After common builds, run check.py --normal, owners.py --normal and audit.py --normal. The additive CMake fragment adds one source with /Oy- and /Gy-. The shared CMake file and shared builds remain under the parent role.

Normal Debug and Release each pass 76,032 groups through seventeen exact current archive origins and twelve masked x87 controls.
All six complete native bodies pass. OpenGL leaves and the lowest memory dispatcher remain controlled.
Upper material builders and unsized state remain unresolved.

## Upper material-list builders

This packet recovers two complete rend_ogl.dll functions. They contain 619 bytes and 182 instructions. Both private configurations match every original byte after checked provider bindings. No data owner or existing-function correction is added.

| Native span | Bytes | Function |
|---|---:|---|
| `10029010..100290A7` | 152 | `build_ogl_material_passes_10029010` |
| `10029C50..10029E22` | 467 | `build_ogl_opaque_material_10029c50` |

The upper builder resets cache words in their original order. Each loop iteration writes the higher array word before the lower word. It builds the opaque pass first. Only after that pass returns does it read the low BYTE of its original third public word. The original two unused public words also remain in place.

The optional effect pass returns its full result into a captured register. The builder then reads the current receiver field at offset48. If that field requests the last pass, the actual base pass runs. A failure there returns zero; success preserves the captured effect result. The original RET12 boundary remains intact.

The opaque method composes the actual existing creator and finalizer. It selects the texture branch from the original receiver field. Its color-vector call publishes the current material container plus C0. The solid-color branch passes three original one-bit float words. After callbacks, the method reloads the container and selected resource before each material-field store.

The opaque method preserves depth, fog, alpha and blending transitions. Its x87 comparison, status capture and parity branch match the original instructions. It reads the receiver flags at their original late points. The finalizer receives the original pending words and partial flag value. No new fallback or rollback changes a failed allocation or GL list.

The private fixture passes 15,840 groups per configuration across twelve masked x87 control settings. Eighteen actual source origins supply the new methods and their complete lower graph. Each live allocation uses a separate object in the fixture arena. The actual creators, setup methods, finalizers, error provider, refcounts and deleting methods run. Actual Main-independent OGL memory bridges and RTS allocation/free providers also run.

Cases change the third public word during the first color callback. Other cases change receiver offset48 before the late read. They cover both color branches, cache states, unsupported modes, allocation failures, null outputs and GL errors. The fixture also checks successful pass counts and distinct resource publication. Complete native instruction references use the same actual child providers.

Static checks cover all native branches, ESP joins, x87 joins and provider bindings. Same-object resolved calls must reach the exact expected symbol offset. Selected existing providers retain their complete generated payloads and named relocations. Both baseline archives lack the new entries. The new production object defines no storage.

The material cache, alpha scalar, color and diagnostic paths remain genuine external views. No enclosing extent is inferred from these accesses. The previously missing10029010 caller is now complete. The full100282E0 factory and1004D440 renderer remain unrecovered.

OpenGL leaves, memory predicate callbacks and the lowest memory dispatcher are controlled test boundaries. The operation1000C110 address is checked but its direct backend remains unentered. Unentered direct-memory alternatives abort in the fixture. Existing readable providers retain their private-frame, incidental-register and fault-stack limits. No arbitrary callback frame or complete renderer is qualified.

Only reconstructed fixtures execute. Their import gate runs before execution and rejects original-module and OpenGL imports. Immutable archives and affected files were copied and checked before production edits. New D-drive output junctions retain the H-drive packet paths. No older evidence moved.

Shared normal results remain pending. After common builds, run check.py --normal, owners.py --normal and audit.py --normal. The concrete fragment adds one source with /Oy- and /Gy-. Shared CMake and builds remain under the parent role.

Normal Debug and Release each pass 15,840 groups through eighteen exact current archive origins and twelve masked x87 controls.
Both complete upper material builders pass through the actual lower build, error, and release graph.
OpenGL leaves and the lowest memory dispatcher remain controlled. The large factory and renderer consumer remain unrecovered.


## Material factory and direct providers

This packet adds ten complete renderer functions. It adds 4,243 native bytes and 1,466 instructions to the source inventory. It defines no data owners.

| Native entry | Bytes | Recovered function |
| --- | ---: | --- |
| 100282E0 | 1581 | Material factory |
| 1002DCA0 | 111 | Material constructor |
| 1002E460 | 93 | Material cache lookup |
| 1002E4C0 | 580 | Material cache insertion and balancing |
| 10028B70 | 254 | Material equivalence test |
| 10028C70 | 504 | Material ordering test |
| 1002E7A0 | 41 | Material node allocator selector |
| 100213E0 | 99 | Shader lookup front end |
| 100290B0 | 454 | Single-unit pass selector |
| 10029280 | 526 | Multiple-unit pass selector |

Eight functions retain their complete native instruction frames. Both private configurations match all 4,091 bytes after the required bindings are resolved. The constructor and allocator selector use readable C++ for the remaining 152 native bytes. Their instruction references also match the complete original spans.

The factory retains its original EBP anchor and eight-byte stack alignment. Its three public words remain at original entry offsets +4, +8, and +12. The exact body preserves allocation outputs, local key pairs, pending call words, and callback-sensitive reads. The shader front end retains both 32-byte buffers and its rewritten first public word. Fresh native returns prove RET8 for the shader lookup and both lower primary/secondary pass entries.

The constructor uses ordered volatile stores and leaves the original padding bytes untouched. The allocator selector captures its guard byte once and stores the changed byte before exit registration. Their actual immediate callers consume only returned EAX before replacing the other volatile values. Existing exit-registration code forwards a callback value and does not publish the selector's private frame. Private C++ frames, incidental registers, flags, and fault-stack identity remain unqualified.

`native.json` retains every original instruction and its payload hash. `static.py` checks fresh PE bytes and all required absolute and relative bindings. `frame-ledger.json` reaches all 1,466 instructions at both valid stack alignments. It checks every ESP and x87 branch join. `audit.py` also checks each selected canonical provider's complete payload and relocation identity.

Both private configurations pass 64,164 fixture groups under twelve floating-point control words. Each configuration uses thirty actual source objects or selected object ranges. The import gate runs before execution and permits only Windows and compiler runtime imports. No original module executes. Shared normal checks remain pending.

Golden cases cover failed allocations, null outputs, reader rejection, shader rejection, cache insertion failure, and raw failure statuses. Further cases cover cache hits, shared list replacement, actual list deletion, signed zero, NaNs, and both stack alignments. Independent tree checks verify parent links, node counts, red-child constraints, and equal black heights. Aliases test allocator-driven key changes and an insertion output that overlaps the original key. Direct selector cases check all texture-presence combinations and full return values.

Actual providers include resource-reader failure lookup, node allocation and initialization, material build/finalize, reference counts, list cleanup, and the canonical memory bridge. The primary-pass control invokes existing opaque construction when the factory needs a real list. This composition is a fixture boundary, not a recovered implementation of the missing primary pass. Successful reader creation and insertion remain unentered.

GL imports, direct/dispatch predicates, the lowest memory dispatcher, and exit registration are controlled. The memory operation address is checked but its backend does not execute. Shader-cache insertion and nine lower pass builders remain controlled boundaries. Primary and auxiliary material deleting callbacks also remain controlled. These controls receive no recovered body credit.

The shader-cache frontier comprises 100231C0/568 bytes and three helpers totaling 113 bytes. Nine pass builders total 4,213 bytes, including the genuine five-byte failure entry 1002A230. Material destruction, deletion, and successor helpers total 440 bytes. Their complete original spans are retained as static evidence only. No fixture control qualifies those provider frames or their complete behavior.

All new cache, shader, allocator, table, scale, and path anchors remain unsized views. Constructor references do not prove complete table or manager extents. No enclosing object, neighboring byte, or padding receives ownership credit. The upstream 21-byte tail entry 1002DA00 and its publication at 10025EE0 remain unrecovered. The large renderer path 1004D440 also remains unrecovered.

Run `check.py --normal`, `owners.py --normal`, then `audit.py --normal` after the coordinated shared build. The normal driver requires each consumed original object to match its current archive member before execution. Only root performs the shared build. The concrete CMake fragment lists four source files with `/Oy-;/Gy-`.

Normal Debug and Release each pass 64,164 groups through thirty exact current archive origins and twelve x87 controls.
Eight native frames preserve 4,091 bytes; two readable bodies cover 152 native bytes.
Actual cache, comparator, reader, allocator, material, and release providers compose within their stated lower boundaries.
The 21-byte tail entry and lower shader, pass-builder, and lifetime frontiers remain uncredited.


## Material lifetime and registered creation

This packet adds six complete renderer functions. It adds 458 native bytes and 141 instructions. One complete read-only auxiliary interface adds twelve data bytes.

| Native entry | Bytes | Recovered function |
| --- | ---: | --- |
| 10028910 | 261 | Primary material destructor |
| 10028A20 | 68 | Auxiliary material destructor |
| 1002DD60 | 34 | Auxiliary deleting entry |
| 1002DD90 | 34 | Primary deleting entry |
| 1002DA00 | 21 | Registered factory tail entry |
| 10025ED0 | 40 | Material reader registration |

Five functions retain complete native instruction frames. Both private configurations match all 418 bytes after their required bindings are resolved. Registration uses readable C++ for the remaining forty native bytes. Its complete instruction reference also matches the original. The six original spans come from fresh PE bytes and LLVM disassembly.

The primary destructor retains its original local cache-key and result words. It releases nine captured resource slots, then reads the live auxiliary pointer. It removes the cached auxiliary only when its reference count reaches the native condition. The original cache-count rereads, successor call, node removal, two allocator-selector calls, and free packet remain intact. The destructor then releases the current auxiliary and installs the native base tables.

The auxiliary destructor retains its native frame because resource releases can reach the memory dispatcher. It clears each captured slot after its callback and reloads the signed count before the next iteration. It stores a zero count before the original tail transfer to the reference base destructor. Both deleting entries read their original flag word after destruction. The registered factory entry rewrites its original third and second words, then tail-enters the existing full factory.

Registration stores the name and factory address before it obtains the existing reader registry. It captures the previous head, publishes the new head, then stores the entry's next link. Its full returned registry pointer matches the native result. Debug field-address helpers retain exact canonical payloads and bindings. Standard balanced-stack compiler checks remain outside the native instruction-count claim.

The auxiliary interface occupies exactly 10066730..1006673B. Its three cells bind actual retain, release, and the new auxiliary deleting function. Original factory and destructor operands install this address. The next property interface has separate constructor and destructor installations at 1006673C. Both immutable baseline archives have no overlapping owner, and both compiled owner objects retain read-only sections and three DIR32 relocations.

Both private configurations pass 64,908 fixture groups under twelve floating-point control words. Each configuration uses thirty-nine actual source objects or selected ranges. The import gate runs before execution and permits only Windows and compiler runtime imports. No original module executes. Shared normal checks remain pending.

The prior 64,164 groups now use actual material destructors and deleting entries. New cases check registration, repeated registration, registered reader creation, and reader-cache reuse. Further cases remove material trees in three orders and check red-black invariants after every deletion. Callback cases change future resources, the live auxiliary count, and the original deleting flag word. Golden checks verify actual node, list, auxiliary, and primary frees.

Canonical successor 1002DDC0 already exists and receives no new body credit. The prior 440-byte lifetime frontier included this existing 43-byte function. Original OGL and Main Remove imports bind the same RTS export at 10012AF0. The actual source-backed remove, fixup, and rotation providers compose on valid cache trees. Their private dummy frames, concurrent observation, and arbitrary malformed tree aliases remain unqualified.

The successful reader path uses actual registration, tail forwarding, factory, reader insertion, and reference operations. Material deleting callbacks are actual production providers in this graph. Foreign resource releases remain explicit controlled virtual leaves. Shader-cache insertion, lower pass builders, GL imports, memory predicates, the lowest dispatcher, and exit registration also remain controlled. The real memory operation address is checked, but its backend does not execute.

Only the twelve-byte auxiliary table receives ownership credit. The primary and property interfaces remain genuine unsized views. Registry, cache, allocator, and string anchors also remain unowned. Reader-cache shutdown and the enclosing renderer remain unqualified. The remaining pass builders, shader cache, and large 1004D440 renderer path remain genuine recovery work.

Use `check.py --normal`, `owners.py --normal`, `provider_contract.py --normal`, then `audit.py --normal` after the coordinated shared build. The normal driver checks every consumed original object against its current archive member before execution. Only root performs the shared build. The concrete CMake fragment lists three source files with `/Oy-;/Gy-`.

Both shared configurations pass 64,908 groups through 39 actual archive origins and twelve x87 controls.
Five native frames preserve 418 bytes; readable registration covers forty native bytes.
The auxiliary table owns twelve bytes and three cells.
Lower shader builders, foreign resource releases, GL operations, and renderer consumption retain their stated limits.


## Shader-cache insertion and actual frontend


Four complete renderer functions add 681 native bytes and 241 instructions. They add no storage owner.

| Native entry | Bytes | Instructions | Recovered function |
| --- | ---: | ---: | --- |
| 100231C0 | 568 | 196 | Insert a shader-cache node |
| 10023490 | 33 | 15 | Copy the bounded key and trailing payload |
| 100234C0 | 41 | 12 | Obtain the allocator after its guard check |
| 100234F0 | 39 | 18 | Compare shader keys with the native full EAX result |

Insertion, key copy, and comparison retain their original instruction frames. Both configurations match all 640 bytes after their required bindings resolve. The getter uses readable C++ for the remaining 41 native bytes. Four complete instruction references also match all 681 original bytes. Fresh PE bytes and LLVM disassembly establish the complete spans.

Insertion retains its original two local words and conditional register saves. The actual node allocator receives size 52, count one, and the existing Node label. Its output lies at insertion entry S-36. The actual RTS public output home lies at S-44. Its seven-word operation starts at S-76. The fixture checks those published addresses through the actual source transport.

The native node initializer clears four header words. Key copy then reads the current original record argument and copies exactly 32 bytes. It reads the trailing payload only after the bounded copy. Both key pointers stay captured across writes that can overlap the original public source word. Comparison preserves native upper EAX bits while changing AL to its predicate.

Insertion performs the complete binary search, link writes, recoloring, and rotations. Equal byte strings at distinct addresses follow the right branch. Identical key pointers return AL=1 and follow the left branch. The root becomes black before the live count increments. The function reloads its original output word before publication. Failure publishes the original sentinel rather than an invented null or exception.

The allocator helper tests the full allocation result for zero. A nonzero status can therefore proceed even when it differs from one. The final node pointer still controls insertion success. The fixture checks zero, one, 80000100, and FFFFFFFF status words. It also checks null and nonnull output combinations.

The getter reads the guard once and sets bit one before exit registration. It preserves all other guard bits. It returns the actual allocator anchor after registration, including registration failure. The native insertion consumes only that full EAX pointer. The getter has no incoming public argument words.

The existing register and append providers forward a callback value without publishing a getter-local address. Their source contains no path that derives the getter frame. This packet controls exit registration during runtime checks. It does not qualify the exit-list lock and heap graph. Compiler-private frames, incidental registers, flags, and fault-stack identity remain outside the readable getter claim.

Private Debug and Release each pass 29,316 groups under twelve floating-point control words. Eleven actual origins compose the existing shader frontend, new insertion, actual node allocation, bounded copy, byte comparison, and RTS allocation transport. The import whitelist passes before execution. Immutable baseline identities also pass before execution. No original module executes.

Cases include four insertion orders, duplicate keys, and valid red/black invariants after every insert. They check allocation failure and callback changes to the original output and key words. They also check output aliases, overlapping key copies, late payload reads, unsigned byte comparisons, and every guard byte. The existing 99-byte frontend reaches the actual new insertion and observes both success and failure. Complete native frames, named bindings, and all stack joins pass independently.

The original OGL allocation bridge imports RTS 1000C530 through IAT 100653AC. The reconstructed bridge tail-enters that canonical source provider. The real operation address passes to an explicit controlled dispatcher. Its backend and direct heap path do not execute. Predicates and exit registration are also explicit controls. Unentered lower services abort if reached and receive no recovery credit.

Allocator 1018EFA0, guard 1018EFD5, and shader registry 1007A660 remain genuine unsized views. No observed field access proves their complete storage bounds. The existing Node label supplies its selected actual five-byte payload without new ownership credit. Nine pass builders totaling 4,213 bytes remain genuine missing providers. Registered cache shutdown and the large 1004D440 consumer also remain unqualified. This packet does not qualify a complete renderer or game.

Normal qualification awaits the common build. Its commands are check.py --normal, provider_contract.py --normal, and audit.py --normal. They check the current archive members before execution and preserve the same bounded controls.


## Existing bounded-copy correction

The existing 10059C00 provider receives a zero-credit correction for 254 native bytes and 109 instructions. The four new shader-cache functions remain unchanged. The corrected provider remains readable C++, rather than a byte-identical native implementation.

Both immutable old executables demonstrate a genuine pending-word alias failure. At key-copy entry K=12345688, the child copy enters at C=K-24. Its source word occupies K-16 and its count word occupies K-12. Input K-16 first supplies its own pointer bytes, then the native count byte 20. Old Debug code supplies 1C after it changes the public count. Old Release code supplies 78 after it reuses that word for a copied DWORD.

The corrected function copies source and count into separate cursors. It leaves all original public words intact until actual destination writes reach them. Every return still reads the current destination formal. A function-only optimization restriction prevents Release from reusing the public count word. A short source comment records this compiler limit. Release copy cost remains unmeasured.

Exact 254-byte instruction controls pass both key-entry alignments in both configurations. The corrected source passes the same two pending-word cases. A separate differential fixture passes 37,402 groups per configuration. It checks alignments, zero padding, overlapping copies, and writes through all three public argument words. The existing canonical CRT string checks also pass. No original executable runs.

The emitted audit checks every corrected return path for a late destination read. It finds no compiler store to the original destination, source, or count homes. Both source and count load once into separate cursors. All eleven other emitted functions retain identical bytes and named bindings. The optimization restriction ends immediately after the corrected function. The original count-zero result remains unchanged.

The complete shader-cache composition still passes 29,316 groups per configuration under twelve floating-point control words. Compiler-private aliases, arbitrary faults, asynchronous changes, and unwinding remain outside this correction. Normal correction commands add strncpy-alias.py --normal, strncpy-regression.py --normal, and strncpy_audit.py --normal. Shared qualification remains pending.

Both shared configurations pass 29,316 shader groups, 37,402 string groups, and two pending-argument alias groups.
The four new bodies cover 681 native bytes and 241 instructions without new owners.
The existing 254-byte string provider now preserves its public argument words and late destination return.
Its readable source suppresses optimization only within that function; Release copy cost remains unmeasured.

Both shared configurations pass 28,800 differential groups through 44 actual archive origins.
Nine new material-pass bodies cover 4,213 native bytes and 1,154 instructions without new owners.
Exact frames cover 4,208 bytes; the five-byte zero-return helper remains readable.
The independent menus review passes. Renderer consumer `1004D440` and hardware rendering remain unqualified.

Both shared configurations pass 3,840 differential groups through eight actual archive origins.
Twelve new lighting and math bodies preserve 2,103 native bytes and 643 instructions without new owners.
The independent menus review passes.

The 9,288-byte renderer consumer at `1004D440` remains a static frontier without recovery credit.
Full hardware rendering remains unqualified.


Fifteen new material queue and drawing bodies add 17,321 native bytes and 4,545 instructions.
Thirteen native frames preserve 17,115 exact bytes; two ordinary C++ entries cover 206 native bytes.
Both shared configurations pass 5,760 differential groups through 53 actual origin objects.
The connected graph uses actual material factories, pass selectors, caches, reference methods, and drawing helpers.
GL, camera position, and consumed geometry interfaces remain controls.
The independent physics review passes; no owner or import glue is added.
Consumer 1004D440 and hardware rendering remain unqualified.
Evidence is in `.local/graphics/renderer-draw-queue-flush-v1/CONTRACT.md`.

## Depth-atlas source adoption checks

The pending depth-atlas source covers 97 entries in eleven C++ units.
Its ledger records 18,531 native bytes and 5,785 instructions.
This adoption adds no complete storage owner.
It retains two short native tails and scoped arithmetic kernels.
The complete address ledger remains in `.local/graphics/renderer-depth-atlas-v1/connected-scope-final.json`.

The existing whole-link driver linked the sealed Debug providers and passed its static gate.
The gate checks 97 source entries, 97 native references, 55 tables per lane, and all eleven source objects.
It also checks raw relocation indices, helper bodies, reachable data, and section permissions.
The Release link succeeded, but its first gate failed because the linker removed an unused integer-field template.
The same retained inputs pass the complete gate after a separate link adds `/OPT:NOREF`.
The old attempts remain unchanged.

Debug evidence is in `.local/graphics/renderer-depth-atlas-handoff-v1/private/Debug-normal-whole-link-v3-link/attempt-01/before-execution-gate.json`.
Release evidence is in `.local/graphics/renderer-depth-atlas-handoff-v1/private/Release-no-ref-link-v1/gate.json`.
These checks use sealed provider objects from the prior shared archives.
They do not establish preservation of later changes to other shared members.
Neither fixture ran, and this check grants no new recovery credit.
The four pending normal behavior matrices still require fresh sealed drivers with `/OPT:NOREF` and their import gates.
The complete renderer and hardware behavior remain unqualified.

## Readable gamma accessors

Four existing gamma accessors now use readable C++ in `ogl_gamma_control.cpp`.
This conversion covers 38 native bytes and adds no recovered-function count or storage owner.

| Native entry | Bytes | Renderer slot | Function |
| --- | ---: | --- | --- |
| `100157E0` | 4 | `164` | Read gamma from receiver offset `73` |
| `100157F0` | 15 | `168` | Store gamma and apply the actual gamma provider |
| `10015800` | 4 | `16C` | Read brightness from receiver offset `77` |
| `10015810` | 15 | `170` | Store brightness and apply the actual gamma provider |

The existing Main consumers are `005D4F10`, `005D4F30`, `005D4F40`, and `005D4F60`.
Both setters retain the complete incoming DWORD and the full result from `apply_ogl_gamma_1001497b`.
Both getters return the native float through ST0.
The gamma provider, its existing helpers, and the power boundary retain their previous source.

Private Debug and Release compilation passes.
Both Release getters match all four native instruction bytes.
The complete Release setter graphs contain one raw DWORD store, the actual gamma call, and `RET4`.
The setters use saved EBP frames that differ from the native private frames.
Debug uses ordinary compiler frames and field helpers.

Evidence is in `.local/graphics/renderer-gamma-readable-v1/result.json` and `audit.json` in the same directory.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, stack aliases, device gamma, and complete renderer behavior remain unqualified.

## Readable texture-cache search

The existing search at `10036D90..10036DEC` now uses readable C++ in `ogl_texture_cache_search.cpp`.
This conversion covers all 93 native bytes and adds no recovered-function count or storage owner.
Texture binding at `100341E0`, texture lookup at `10034430`, and white-resource lifetime use this provider.

The traversal reads the root at tree offset `0C` and retains the current lower-bound candidate.
Each comparison uses the actual `less_ogl_texture_key_10036a80` provider and consumes only AL.
Child links reload after comparison.
The final comparison reverses the key operands.
Failure publishes the sentinel at tree offset four.
Success publishes the candidate.

The source reloads the public key before each comparison and the output word after all comparisons.
The captured output address returns in EAX after its store.
Private Debug and Release compilation passes.
The complete emitted Release body retains these reads, branches, bindings, and `RET8` cleanup.
The following section records the later conversion of the remaining entries.

Evidence is in `.local/graphics/renderer-cache-search-readable-v1/result.json` and `audit.json` in the same directory.
The conversion uses compiler-private frames, and Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, asynchronous mutation, and renderer behavior remain unqualified.

## Readable texture-key allocation and copy

The complete setter at `10036A00..10036A53` now uses readable C++ in `ogl_texture_key.cpp`.
This conversion covers 84 native bytes and adds no recovered-function count or storage owner.
The existing image-key, key-copy, record-copy, and cache-node paths call this provider.

The source captures the original text cursor before allocation.
Its bounded forward scan includes the terminator in the allocation size.
The allocator writes through the original incoming text argument word.
Both private configurations pass that actual word at entry stack address `S+4`.
The candidate reloads from that word after the actual allocation bridge returns.

Every nonzero complete allocation status can select the candidate.
The key text field stores the selected pointer before the null test.
Successful copy reads and writes one byte at a time, including the terminator, from the original captured cursor.
The complete EAX result remains zero or one, with four-byte stack cleanup.

Private Debug and Release compilation and emitted checks pass.
The complete Release graph retains the public-home address, count, callback, store, byte-copy, and return contracts.
The later record-copy conversion leaves the emitted setter body and existing data owner unchanged.
Evidence is in `.local/graphics/renderer-key-set-readable-v1/result.json` and `audit.json` in the same directory.

Compiler-private frames and incidental registers differ, and Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, asynchronous mutation, and the allocator backend remain unqualified.

## Readable texture-record copies

Two complete record-copy methods now use readable C++ in the existing key and cache-insertion source units.
This conversion covers 89 native bytes and adds no recovered-function count or storage owner.

| Native entry | Bytes | Payload contract |
| --- | ---: | --- |
| `10037100..1003712D` | 46 | Reload the second public argument after the setter, then read its payload word |
| `100371D0..100371FA` | 43 | Retain the source pointer and read its payload at offset eight after the setter |

Texture binding and white-resource lifetime use the first method.
Cache insertion uses the second method.
Both methods capture source text before the destination text clear and existing table store.
Both call the actual key setter and copy payload after that call, including setter failure.
Both return the complete captured destination pointer and retain their native stack cleanup.

The key setter keeps its actual call boundary through a scoped `noinline` restriction.
Its complete emitted body and named bindings remain unchanged in both private configurations.
This restriction prevents the new C++ caller from replacing the setter's published argument home with an inline temporary.

Private Debug and Release compilation passes for both source units.
Complete Release graph checks retain both distinct payload-read contracts, stores, providers, and return values.
Both configurations reload the first method's actual public payload word only after the setter call.
Evidence is in `.local/graphics/renderer-record-copy-readable-v1/result.json` and `audit.json` in the same directory.

Compiler-private frames and incidental registers differ, and Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, asynchronous mutation, and renderer behavior remain unqualified.

## Readable texture-cache keys and sentinel

The remaining three entries in `ogl_texture_cache_search.cpp` now use readable C++.
The source unit contains no assembly.
This conversion covers 77 native bytes and adds no recovered-function count or storage owner.

| Native entry | Bytes | Function |
| --- | ---: | --- |
| `10036C70..10036C94` | 37 | Copy a texture key through its actual setter |
| `10036A80..10036A9B` | 28 | Compare keys and retain the complete physical EAX result |
| `10006140..1000614B` | 12 | Publish the end sentinel and return the captured output address |

Copy reads the source text before either destination store, including self-copy.
It clears the destination text, installs the existing table, and calls `set_ogl_texture_key_10036a00`.
It returns the captured destination even when the setter reports failure.
End publishes the sentinel at tree offset four through its captured output address.

The comparison declaration now returns `uint32_t` to describe the complete native register result.
The C++ expression retains the name comparison above AL and replaces AL with its sign predicate.
The two readable search decisions explicitly consume the low byte.
The existing insertion caller still uses `TEST AL`.
The predicate keeps its own entry so the actual caller bindings remain visible in optimized code.

Private Debug and Release compilation passes for the search and insertion source units.
The complete Release bodies retain the native operand order, actual providers, return values, and four-byte cleanup.
The emitted comparator projects all 32 result bits exactly as native `TEST` and `SETL AL` do.
Both configurations bind the actual search and insertion calls to the updated declaration.

Evidence is in `.local/graphics/renderer-cache-keys-readable-v1/result.json` and `audit.json` in the same directory.
Compiler-private frames and flags differ from native, and Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, asynchronous mutation, and renderer behavior remain unqualified.

## Readable cache-node allocation and initialization

Two complete providers in `ogl_texture_cache_insert.cpp` now use readable C++.
This conversion covers 59 native bytes and adds no function count or storage owner.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `100063E0..1000640A` | 43 | Allocate through a zeroed local output cell and return the selected complete pointer |
| `10006410..1000641F` | 16 | Clear four node-header words in order and return the captured node |

Texture, material, shader, named-resource, and reader-cache insertion use these providers.
Resource construction also uses the initializer.
The actual allocation bridge remains `ogl_mem_allocate_10057d0e`.
Only the requested size reaches this bridge; the object, metadata word, and label remain unused.

Zero allocation status returns zero, including when the allocator writes a nonzero output value.
Any nonzero complete status selects the cell value, including a null value.
Both private configurations initialize the actual local cell before the call and read it only on the nonzero branch.
The initializer writes zero at offsets zero, four, eight, and twelve, in that order.
It leaves the record payload untouched.
Both methods retain their complete EAX results and original stack cleanup.

Private Debug and Release compilation and complete emitted graph checks pass.
The existing insertion and record-copy bodies retain their complete emitted bytes and named bindings in both configurations.
Canonical declarations and caller source bindings remain unchanged.
Scoped `noinline` restrictions retain both provider entries for their existing callers.
Evidence is in `.local/graphics/renderer-node-allocation-readable-v1/result.json` and `audit.json` in the same directory.

Compiler-private frames, incidental registers, and flags differ from native.
Debug includes stack checks and compiler metadata after the allocator's executable return.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, asynchronous mutation, and allocator backend behavior remain unqualified.

## Readable cache-allocator registration

The complete allocator getter and callback-registration adapter now use C++ in `ogl_texture_allocator_provider.cpp`.
The source unit contains no assembly.
This conversion covers 59 native bytes and adds no function count or storage owner.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `10037200..10037228` | 41 | Register once through guard bit zero, then return the existing allocator anchor |
| `100595D3..100595E4` | 18 | Forward the callback to the actual exit list and return complete zero or minus one |

Texture-cache insertion calls the getter before the node allocator.
Renderer configuration, capabilities, image caches, material caches, and resource construction also use the registration adapter.
The getter reads the guard byte once and preserves its other seven bits.
It sets bit zero before the actual registration call.
Registration failure does not clear this bit or change the returned anchor.
The existing guard and anchor remain external declarations.

The adapter forwards the captured public callback word to `append_ogl_exit_callback_10059555`.
Every nonnull append result returns complete EAX zero.
A null result returns complete EAX `FFFFFFFF`.
The optimized body retains the native negate, subtract-with-borrow, negate, and decrement result sequence.
Both methods retain their canonical declarations and caller stack cleanup.

Private Debug and Release compilation and complete emitted graph checks pass.
These checks cover guard reads and stores, callback and anchor bindings, actual append calls, branches, and complete returns.
Evidence is in `.local/graphics/renderer-cache-allocator-readable-v1/result.json` and `audit.json` in the same directory.
No source callers or data owners changed.

Compiler-private frames, incidental registers, and flags differ from native.
Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, concurrent access, and callback or allocator backend behavior remain unqualified.

## Readable renderer exit-list append

The complete exit-list append provider now uses readable C++ in `ogl_texture_exit_list.cpp`.
Native `10059555..100595D2` contains 126 bytes.
This conversion adds no function count or storage owner.
The callback-registration adapter calls this provider during renderer and cache initialization.

Append locks the actual exit list and queries the actual renderer heap.
It reloads the begin and current pointers after the first size query.
Its capacity comparison and growth calculation retain unsigned 32-bit wraparound.
Growth repeats the size query on the captured begin pointer, then reloads begin for the actual resize call.
Successful resize reloads current and begin before it publishes replacement pointers.
The cursor calculation retains the native signed-shift and scaled-address result, including misaligned offsets.

Resize failure unlocks and returns null without reading the callback or publishing list state.
Other paths read the actual incoming callback word only after heap callbacks and pointer replacement.
Both private configurations read this public word at entry stack address `S+4`.
Append publishes the callback before it reloads and advances the global current pointer.
This order retains aliases between the callback destination and that pointer cell.
The captured callback survives unlock and returns through complete EAX.
The canonical declaration, caller stack cleanup, locale-lock providers, and external data owners remain unchanged.

Private Debug and Release compilation and complete emitted graph checks pass.
The emitted append bodies contain 251 and 146 bytes, respectively.
The checks cover both heap branches, pointer arithmetic, ordered reads and stores, actual provider bindings, and complete returns.
Evidence is in `.local/graphics/renderer-exit-append-readable-v1/result.json` and `audit.json` in the same directory.
The packet also contains the native instruction listing and REA provider status.
REA confirms the renderer binary identity; its instruction provider is unavailable.
Direct PE bytes and `llvm-objdump` supply the native instruction evidence.

Compiler-private frames, pending call packets, incidental registers, and flags differ from native.
Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, concurrent mutation, and heap or lock backend behavior remain unqualified.

### Readable exit-list lock wrappers

The same source unit now contains no assembly.
Complete wrappers `10059A2E..10059A36` and `10059A37..10059A3F` also use C++, adding 18 converted native bytes.
Both pass argument 13 to their actual locale-lock providers and retain the canonical `void` calling contract.
Append `10059555` and termination `10059989` discard the wrapper results.
Release emits each exact native nine-byte body after its actual call binding.
This also preserves the incidental helper EAX value without adding a return bridge.
Debug emits ordinary frames and compiler stack checks.

Scoped `noinline` restrictions retain the actual wrapper calls.
The complete append body and named bindings remain unchanged in both private configurations.
The refreshed packet checks all three C++ bodies, totaling 144 converted native bytes.
The prior append-only receipts remain in the same packet with `-append-only` file suffixes.
No canonical caller, data owner, shared build, or execution changed.
The existing limits on private frames, fault timing, concurrency, and backend behavior still apply.

## Readable locale-lock providers

The complete locale-lock providers now use readable C++ in `ogl_texture_locale_locks.cpp`.
This source unit contains no assembly.
The exit-list wrappers call these providers with lock index 13.
Heap, text, stream, and low-level I/O paths also use the same providers.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `1005B7E6..1005B846` | 97 | Allocate and publish a missing lock, then enter the actual slot |
| `1005B847..1005B85B` | 21 | Read the actual slot, then leave its critical section |

Both methods capture the incoming index before callbacks.
Slot addressing retains the native unsigned DWORD calculation, including index multiplication wraparound.
The lock table remains an external declaration with its existing owner.

Acquire first checks the slot and allocates 24 bytes when it is empty.
A null allocation calls the actual error provider with argument 17.
The source retains continuation when that provider returns.
Acquire then recursively locks index 17 and checks the slot again.
An empty slot initializes the captured allocation before publication.
An occupied slot frees that captured allocation through the actual renderer heap provider.
Acquire releases lock 17, reloads the slot, and calls the actual Windows enter provider.
Unlock reloads the slot and calls the actual Windows leave provider.
No host lock, heap replacement, or new data owner was added.

Private Debug and Release compilation and complete emitted graph checks pass for both methods.
The checks retain both publication branches, allocation failure continuation, recursive calls, slot access order, and actual imports.
Canonical declarations remain `void` with caller stack cleanup.
Release epilogues also leave the final Windows provider's incidental EAX value untouched.
Evidence is in `.local/graphics/renderer-locale-locks-readable-v1/result.json` and `audit.json` in the same directory.
The packet includes the complete native instruction listing and checks each actual Windows import address.
This conversion covers 118 native bytes and adds no function count or storage owner.

Compiler-private frames, pending call packets, incidental registers, and flags differ from native.
Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, concurrent mutation, heap or error providers, and Windows backend behavior remain unqualified.

## Readable renderer heap retry and handler chain

The complete allocation entry, retry loop, and handler adapter now use readable C++ in two existing source units.
Both `ogl_heap_retry.cpp` and `ogl_new_handler.cpp` contain no assembly.
These providers connect the locale-lock allocation path to the actual renderer heap backend.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `1005AEA9..1005AEBA` | 18 | Capture retry policy before the public size word and call the retry provider |
| `1005AEBB..1005AEE6` | 44 | Allocate, then retry through the actual handler while live public arguments permit it |
| `10061572..1006158C` | 27 | Capture the actual handler and return complete zero or one |

The allocation entry reads the global retry policy before its actual incoming size word at `S+4`.
The retry loop checks the unsigned `FFFFFFE0` size limit only at entry.
It reads the actual size word again for every allocation and handler call.
It reads its actual retry word at `S+8` only after a null allocation.
Callback changes to either word therefore remain visible.
Later size changes do not repeat the initial limit check.
A successful allocation returns its complete pointer unchanged.
A disabled retry or zero handler result returns complete null.

The handler adapter captures the global handler before it reads its public size word.
An absent handler returns zero without reading that word.
A captured handler receives the actual size value and runs once.
Every nonzero complete callback result becomes complete EAX one; zero becomes zero.
Scoped `noinline` restrictions retain the actual provider boundaries and public argument words.
Canonical declarations, caller stack cleanup, data owners, and the heap backend remain unchanged.

Private Debug and Release compilation and complete emitted graph checks pass for all three bodies.
Release places the first allocation before its retry loop while retaining the native read and callback order.
The existing locale-lock caller retains the complete allocation pointer and tests it for null.
The existing calloc and realloc callers test the complete handler result at four production call sites.
These caller checks use current source and the unchanged locale-lock emission; no fixture ran.
Evidence is in `.local/graphics/renderer-heap-retry-readable-v1/result.json` and `audit.json` in the same directory.
The packet also contains both native instruction listings.
This conversion covers 89 native bytes and adds no function count or storage owner.

Compiler-private frames, pending call packets, incidental registers, and flags differ from native.
Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, concurrent mutation, heap exception handling, and backend or handler behavior remain unqualified.

## Readable lock initialization and teardown

The complete lock lifecycle now uses readable C++ in `ogl_lock_lifetime.cpp`.
The source unit contains no assembly.
These methods initialize and delete the locks used by the locale-lock and heap paths.
The existing thread-runtime initialization and teardown call them directly.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `1005B751..1005B779` | 41 | Capture the Windows initializer and call it on live slots 17, 13, 9, and 1 |
| `1005B77A..1005B7E5` | 108 | Delete dynamic slots, free their reloaded pointers, then delete the four static slots |

Initialization captures the actual API pointer before its first table read.
A volatile local snapshot retains that read order in both private configurations.
Each table pointer reload occurs after the preceding callback.

Teardown captures the actual Windows delete pointer once.
It reads each slot before the null and static-slot checks.
The static slots at indices 17, 13, 9, and 1 skip the dynamic deletion route.
Other nonnull slots pass their captured pointer to the delete callback.
The actual renderer free provider then receives a fresh read of the same slot.
The method does not clear that slot.
The cursor advances by four bytes and retains the native signed comparison against the table end.
Final unconditional deletes reload slots 9, 13, 17, and 1 in that order.

Private Debug and Release compilation and complete emitted graph checks pass for both methods and their actual caller unit.
The thread-runtime callers discard the lifecycle return registers and continue with their own TLS operations.
Canonical `void` declarations, caller stack cleanup, actual Windows imports, and the existing 48-cell owner remain unchanged.
Evidence is in `.local/graphics/renderer-lock-lifetime-readable-v1/result.json` and `audit.json` in the same directory.
The packet includes the native listing and the rejected initial capture order.
This conversion covers 149 native bytes and adds no function count or storage owner.

Compiler-private frames, the local API snapshot cell, pending call packets, incidental registers, and flags differ from native.
Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, private-frame aliases, concurrent table or import mutation, and heap or Windows backend behavior remain unqualified.
The heap backend and its inline exception scopes remain native.

## Readable heap startup and linker-version reader

Two complete connected providers now use C++ in the existing heap startup and linker-version source units.
Both units contain no assembly.
This conversion covers 138 native bytes and adds no function count or storage owner.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `1005F423..1005F47F` | 93 | Create and publish the heap, select its mode, initialize it, and return complete zero or one |
| `1005F2AE..1005F2DA` | 45 | Clear the captured output word, then read linker-version bytes from the actual module |

Heap creation receives options one when the actual incoming word is zero, and zero otherwise.
Its other arguments remain 4096 and zero.
The captured handle publishes before the creation-failure branch.
Creation failure leaves the mode unchanged.
The actual selector result publishes before mode-specific initialization.
Mode three calls the actual small-heap initializer with `3F8`; mode two calls the actual legacy initializer.
Other modes return one without either initializer.
Any nonzero complete initializer result returns one.
Failed mode initialization reloads the global handle for `HeapDestroy`, ignores its result, and returns zero.
The published handle and mode do not receive an added reset.

The linker reader captures the actual output pointer before its initial DWORD read and zero store.
Both operations precede the actual `GetModuleHandleA` call.
The reader then checks the DOS signature and the nonzero header offset.
Header address arithmetic retains DWORD wraparound.
The major-byte store occurs before the minor-byte read, including aliases between the output and module header.
The actual selector caller ignores reader EAX and uses its output byte to select mode two or three.
The actual CRT dispatcher tests the complete heap-initializer EAX result.
Canonical declarations, calling conventions, actual providers, and existing owners remain unchanged.

Private Debug and Release compilation passes for both providers and both actual caller units.
Complete emitted graph checks pass for all branches, public reads and stores, callback bindings, and declared returns.
Evidence is in `.local/graphics/renderer-heap-startup-readable-v1/result.json` and `audit.json` in the same directory.
The packet also contains both complete native instruction listings.

Compiler-private frames, pending call packets, incidental registers and flags, and void-reader EAX differ from native.
Debug includes compiler stack-check instrumentation.
No shared build, link, original component, or recovered function ran for this conversion.
Fault timing, concurrent or MMIO read-modify-write atomicity, private-frame aliases, asynchronous mutation, and backend behavior remain unqualified.
The heap backend and its fixed inline exception scopes remain native.


## Readable heap selection and prefix comparison

Two complete bodies now use C++ in the existing heap selector source units.
The conversion covers 384 native bytes and adds no function or storage owner.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `1005F2DB..1005F422` | 328 | Select the heap mode from the OS, environment, module name, or linker version |
| `10059DB0..10059DE7` | 56 | Scan the left prefix, compare ordered bytes, and return complete minus one, zero, or one |

The selector keeps the actual OS calls and their order.
A successful version query selects mode one only for platform two and an unsigned major version of at least five.
A nonzero environment-query result enters the original string path.
Both uppercase loops change only ASCII lowercase bytes.
The prefix comparison still receives count 22.
Its failure path reads the actual module name, ignores the API result, and calls the existing substring provider.
The selected text must contain a comma before parsing.
The first semicolon becomes zero before the actual decimal parser receives the number pointer, null, and ten.
Only complete parser results two, three, and one select a mode directly.
Other paths call the actual linker reader and select two for a low byte below six, or three otherwise.

The four scratch fields retain their native relative offsets and total extent `122C`.
They contain the environment buffer, module buffer, OS version structure, and linker word.
No padding or added buffer initialization supplies invented data.
The two existing read-only string owners retain their complete native bytes.

The comparator reads the count first.
Count zero returns zero without reading either pointer argument.
Otherwise, it scans the left string through its zero byte or the count limit before reading the right pointer argument.
Each comparison reads right then left, and stops at a mismatch or the scanned limit.
It then reads the final right and left bytes again.
Unsigned right-greater returns minus one; right-less returns one; equality returns zero.
Public argument captures, byte reads, DWORD address arithmetic, and complete signed returns remain explicit.
The native string instructions require the ordinary ABI condition that the direction flag is clear.

Private Debug and Release compilation passes for both changed units, both assembly baselines, and the actual heap initializer caller.
Binding each baseline relocation to the DLL reproduces all 384 native bytes in both configurations.
The caller's complete emitted body and relocations remain unchanged from the earlier heap startup packet.
The existing substring body and relocations also remain unchanged.
Static review covers the complete native and emitted control flow, argument order, read order, stores, and declared returns.
Debug executable spans exclude the following compiler scratch descriptor.
Evidence is in `.local/graphics/renderer-heap-selector-readable-v1/result.json`, `audit.json`, and `evidence.json`.
The packet contains both complete native listings and all ten private object listings.

Compiler stack probes, security cookies, Debug checks, physical frames, incidental registers, and flags differ from native.
Private stack aliases, fault timing, asynchronous mutation, and backend behavior remain unqualified.
Insufficient API output or missing termination does not gain a defined initialized-data guarantee.
No shared build, link, original component, or recovered function ran.
The substring, character search, numeric parser, and heap backend remain at their existing recovery boundaries.


## Readable selector substring provider

The complete `10059D00..10059D7F` substring provider now uses C++ in `ogl_heap_selector_strings.cpp`.
This conversion covers 128 native bytes and adds no function or storage owner.
The existing prefix comparator remains unchanged, and the source unit now contains no assembly.

The provider reads the needle argument, its first byte, and then the text argument in that order.
An empty needle returns the captured text pointer.
The second needle byte is read only for a nonempty needle.
The one-character path reloads the public text argument and calls the existing character provider with the captured character.
The remaining path preserves the native candidate scan and paired comparisons.
It reloads the public needle argument at each candidate restart.
Each zero test, byte read, pointer increment, overlapping restart, and full pointer return follows the native control flow.
Address arithmetic retains DWORD wraparound.

The original one-character path jumps to the character provider at entry plus six.
That path supplies a zero-extended character in EAX and reads the public text argument again.
The C++ calls the genuine canonical entry with the same character and current text pointer.
The canonical six-byte prefix creates the same EAX before entering the unchanged scanner.
Static inspection confirms that the scanner consumes the text value and character, rather than their argument-home addresses.
The new call has a different private frame and return address; those details are not claimed identical.
The complete returned pointer remains preserved.
Scoped global optimization control prevents the compiler from rewriting incoming argument slots for this call.
Both emitted configurations contain no writes to those slots.

Private Debug and Release compilation passes for the actual unit, its assembly baseline, and three actual caller units.
Binding the baseline relocation reproduces all 128 native bytes in both configurations.
Static review covers the complete native and emitted control flow and ordered public reads.
The prior prefix comparator remains identical in complete bytes and relocations.
The heap selector caller also remains identical in complete bytes and relocations.
The selector, capability probe, and texture binder contain eleven canonical calls per configuration.
Their emitted callers retain the complete pointer result or test complete EAX for null.
Evidence is in `.local/graphics/renderer-substring-readable-v1/result.json`, `audit.json`, and `evidence.json`.
The packet contains native substring and character-context listings and all ten private object listings.

Compiler-private storage, Debug stack checks, incidental registers and flags, fault timing, and asynchronous observations remain unqualified.
Private stack aliases and backend behavior remain outside this static claim.
No shared build, link, original component, recovered function, or fixture ran.
The actual character scanner and numeric parser retain their existing recovery boundaries.


## Readable heap integer parser

The complete heap parser and its entry now use C++ in their existing source units.
Both units contain no assembly.
This conversion covers 540 native bytes and adds no function or storage owner.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `10062FA6..100631AA` | 517 | Parse the actual locale-aware integer with live argument words and complete signed DWORD result |
| `10062F8F..10062FA5` | 23 | Capture radix, end, and text arguments, then call the genuine core with flags zero |

The core retains the actual locale-width checks, character table, classifier, uppercase provider, and renderer TLS error pointer.
It does not call a host parser or host errno provider.
Whitespace classification uses mask eight and a byte table read.
Digit classification uses mask four and a byte read.
The alphabetic path checks mask `103` with a word read before the actual uppercase call.
The uppercase argument retains the native signed-byte interpretation.
Each classifier result is tested as a complete DWORD.

The radix and flags remain actual public argument words.
Invalid signed radix values return zero and write the initially captured input through the current end pointer when present.
Automatic radix selection publishes ten, eight, or sixteen to the radix argument.
Hexadecimal prefix handling retains the repeated lookahead read.
The unsigned cutoff is captured once from the live radix.
Digit comparisons, remainder calculation, and multiplication reload the radix at their native points.
Unsigned arithmetic retains DWORD wraparound.
The existing incoming flag bits keep their native effects.

The core keeps the native no-digit, unsigned overflow, signed range, and saturation branches.
Its actual error callback occurs before the unsigned-result flag capture and error-code store of 34.
That flag capture reads one byte before the error store.
Signed saturation then reloads the full flags DWORD.
The captured end pointer receives the cursor before the final sign test reads one byte again.
This order retains changes caused by aliases among public argument and output storage.
Private stack aliases remain outside the claim.
The core and entry preserve their complete EAX results and canonical declarations.

Private Debug and Release compilation passes for both actual units, both assembly baselines, and the actual selector caller.
Binding the baseline relocations reproduces every native byte in both configurations.
Static review covers the complete native and emitted branches, public reads and writes, callback packets, arithmetic, and full returns.
Both unsigned division sites still read the actual radix argument.
The actual heap selector remains identical in complete emitted bytes and relocation bindings.
It retains the full parser result before comparing modes two, three, and one.
Evidence is in `.local/graphics/renderer-integer-parser-readable-v1/result.json`, `audit.json`, and `evidence.json`.
The packet contains both complete native listings and all ten private object listings.

Compiler-private frames, pending call packets, Debug stack checks, incidental registers, and flags differ from native.
The numeric claim requires a nonzero live radix at each unsigned division.
Divide faults, instruction faults, concurrent changes, asynchronous observations, and backend behavior remain unqualified.
The scalar read and write order does not claim concurrent atomicity for nonlocked flag updates.
No shared build, link, fixture, original component, recovered function, or upload ran.
The fixed heap exception scopes and locale/TLS backend providers retain their existing recovery boundaries.


## Readable locale uppercase providers

Both complete uppercase providers now use C++ in the existing `ogl_integer_upper.cpp` unit.
The unit contains no assembly.
The conversion covers 315 native bytes and adds no function or storage owner.

| Native entry | Bytes | Contract |
| --- | ---: | --- |
| `10063FDE..1006404C` | 111 | Protect locale access, publish the complete result, release protection, and reload the public result word |
| `1006404D..10064118` | 204 | Classify and pack the actual public input word, then call the genuine character mapper |

Each provider first reads the actual locale identifier.
Locale zero uses signed ASCII comparisons and changes only values from lowercase a through z.
Other complete input values return unchanged on that path.
The outer provider calls the actual imported reader increment.
It reads the writers word before capturing the decrement import pointer once.
A nonzero writers word causes a call through that captured pointer followed by locale lock 19.
The other path retains the reader count until completion.
The actual public input word is read after these operations for the private call.
The complete returned value publishes to that public word before unlock or decrement.
The final return reloads the public word after the callback.
Neither path substitutes a compiler atomic intrinsic for the imported API.

The private provider captures its original complete input.
Its signed input gate, live locale width, byte classification read, and full classifier result test retain their native order.
The table pointer reloads before testing the high input byte's lead-byte flag.
A two-byte input clears public byte two with a byte read and store, then writes the high and low bytes to positions zero and one.
The one-byte path clears public byte one with a byte read and store, then writes the original low byte to position zero.
Public byte three remains untouched.
The actual public word supplies the mapper's input buffer.
No separate input buffer or padding replaces it.

The genuine mapper receives the current locale, `200`, actual input address, count, private four-byte output address, three, zero, and one.
A zero result returns the original captured input.
A result of one returns the first output byte.
Any other nonzero result reads output byte one before byte zero and returns their packed word.
All returns preserve the complete declared integer result.
The private output object has the native four-byte extent and no added initialization.

Six private Debug and Release compilations pass for the actual unit, its assembly baseline, and the actual integer parser caller.
Binding the baseline code and import relocations reproduces all 315 native bytes in both configurations.
Static review covers each complete native and emitted branch, public read and store width, import capture, callback packet, and return.
The actual parser's complete emitted bytes and relocation bindings remain unchanged.
The Debug private executable span ends before its following compiler scratch descriptor.
Evidence is in `.local/graphics/renderer-integer-upper-readable-v1/result.json`, `audit.json`, and `evidence.json`.
The packet contains both native listings and all six private object listings.

Compiler-private frames, mapper output addresses, call packets, Debug checks, incidental registers and flags, and fault timing differ from native.
Concurrent or asynchronous changes, nonlocked byte-update atomicity, and locale or mapping backend behavior remain unqualified.
The mapper must initialize the output bytes consumed after a nonzero result.
Undefined output on backend failure does not gain invented data.
No shared build, link, fixture, original component, recovered function, or upload ran.
The genuine classifier, mapper, and fixed heap exception scopes retain their existing recovery boundaries.


## Readable integer classifier and error pointer

Two existing units now contain no assembly: `ogl_texture_character_classify.cpp` and `ogl_integer_error.cpp`.
They cover `1005D34B..1005D3BF` (117 bytes) and `100626B5..100626BD` (9 bytes).
No function or storage owner is added.

The classifier keeps the wrapped unsigned gate for EOF minus one and bytes zero through 255.
It reads the actual table word on that path.
The slow path packs the native four-byte scratch buffer and calls the genuine text classifier with seven argument words.
The result address remains the actual public character argument plus two bytes.
Failure returns zero without reading the mask argument.
Success reads the public result word before reloading the complete mask argument and applying it.
This preserves backend changes to those argument words.
The error provider calls the genuine module TLS producer and returns its address plus eight with DWORD wraparound.

Twelve private Debug and Release compilations pass for both units, both baselines, and the actual parser and uppercase caller units.
The baselines reproduce all 126 native bytes after relocation binding.
All three caller bodies and their bindings remain unchanged.
Complete static evidence is in `.local/graphics/renderer-integer-classify-readable-v1/evidence.json` and the adjacent result, audit, and native listings.

Private frames, buffer addresses, compiler checks, fault timing, incidental registers and flags, concurrency, and backend behavior remain unqualified.
The native private scratch zero operation also reads an unused byte; C++ stores the same zero without that private read.
No shared build, link, fixture, original or recovered function, or upload ran.
The fixed exception scopes and classification/TLS backends retain their existing boundaries.


### Lowercase character provider

`lower_ogl_character_1005f889` now uses readable C++ in `ogl_texture_name_compare.cpp`.
The complete native span is `1005F889..1005F953`, 203 bytes.
It retains signed ASCII checks, fresh table reads and the actual public argument's BYTE updates.
The genuine mapper receives the same eight argument values. The complete integer result remains intact.
The fixed SEH mapper remains unchanged.

Eight private Debug/Release compilations pass. Original baseline bytes match the native span in both configurations.
The replacement emits 458 Debug bytes and 414 Release bytes, excluding Debug array metadata.
The existing comparator's code and bindings remain unchanged. The accepted classifier dependency also remains unchanged.
Actual comparator and float-wrapper callers retain three canonical calls. Native evidence records five sites across three callers.
The bounded native comparator at `100642C0` remains untranslated.

Evidence: `.local/graphics/renderer-integer-lower-readable-v1/`.
`audit.json` and `proof.md` record addresses, ordered reads, argument packets and full returns.
Private frames, fault timing, incidental state, concurrency and opaque mapper behavior remain outside the claim.
No game or recovered function was run. No project build or link was performed.


### Texture-name comparator

`compare_ogl_name_100641f0` now uses readable C++ in the existing name-comparison unit.
The complete native span is `100641F0..100642BF`, 208 bytes. The whole unit now has no inline assembly.
It retains second-pointer capture first, BYTE read order and signed `writers > 0` lock selection.
The locale loop retains full raw words across genuine lowercase calls. It preserves a nonzero full result when its low byte becomes zero.
Reader updates remain direct locked DWORD operations. Lock and unlock arguments remain 19.

Six private compilations pass. The comparator emits 618 Debug bytes and 591 Release bytes.
The old baseline has one documented extra LEA. Removing only that address workaround gives the exact original 208 bytes.
The accepted lowercase provider and all four cache-search functions retain their code and bindings.
The actual less-key caller keeps the comparison's upper result bytes.
Static instruction checks pass 1,120 cases per configuration, including callback changes and raw result bits.

Evidence: `.local/graphics/renderer-name-compare-readable-v1/`.
`proof.md` describes the full paths and the baseline adjustment. `audit.json` and `trace-result.json` bind the emitted checks.
Private frames, incidental state, fault timing, concurrency and complete locale-backend behavior remain outside the claim.
No target function was run. No project build or link was performed.


### Text-wrapper memory and length providers

Two existing units now use complete readable C++: memory fill at `1005FFC0..10060017` (88 bytes) and length at `10063458..10063482` (43 bytes).
The fill retains count-first captures, a BYTE-only value read and aligned BYTE/DWORD/BYTE stores.
It reloads the actual destination argument after writing, including argument-home overlap.
The length retains its final BYTE read, even with zero bound, and rereads a detected terminator.
When the final byte is zero, it subtracts a fresh public text-pointer word. No host memory or string helper replaces these paths.

Sixteen private Debug/Release compilations pass. Baselines match all 131 native bytes without normalization.
The new bodies emit 216 and 104 bytes in each configuration, without helper calls.
Static instruction checks pass 1,183 fill cases and 960 length cases per configuration.
Four actual caller units retain canonical calls. Their fixed SEH carriers and source remain unchanged.
No additional caller-body or storage recovery credit is assigned.

Evidence: `.local/graphics/renderer-text-memory-readable-v1/`.
`proof.md`, `audit.json` and `trace-result.json` record spans, store widths, argument epochs and full returns.
Private frames, incidental state, faults, REP timing, concurrency and complete backend behavior remain outside the claim.
No target function was run. No project build or link was performed.


### Texture-key lifecycle

The key initializer (`100369D0`, 16 bytes), disposer (`10036AA0`, 34 bytes) and deleting destructor (`10036CA0`, 34 bytes) now use readable C++.
They retain text capture before table publication, captured-pointer free, final text clear and the deleting flag's late BYTE read.
The constructor and deleting destructor return the complete original receiver. The disposer keeps its existing void contract.
The one-slot table remains unchanged. No owner or dynamic initializer was added.

Eight private compilations pass. Baselines match all 84 native bytes.
Actual Debug sizes are 41/96/93 bytes. Release sizes are 16/34/62 bytes.

Static instruction checks pass 256 cases per provider and configuration, including flag-home aliases and callback changes.
The image-key tail wrapper, setter and record-copy code and bindings remain unchanged.
Actual bind and lookup callers retain their canonical calls and do not consume the disposer's incidental EAX locally.

Evidence: `.local/graphics/renderer-key-lifecycle-readable-v1/`.
`proof.md`, `audit.json` and `trace-result.json` record the complete spans, call order, table binding and full returns.
Private frames, incidental state, faults, timing, concurrency and complete free-backend behavior remain outside the claim.
No target function was run. No project build or link was performed.


### Texture lookup in readable C++

The existing lookup provider now uses readable C++ for rend_ogl.dll `10034430..1003453A`, with 267 native bytes.
It retains the actual name argument home as the cache-search output cell.
It preserves the root capture, late payload read, temporary-key disposal and full DWORD returns.
No new function or storage owner was added.

On a hit, the provider captures the interface table before it writes the public output.
It reads the first callback slot after that write.
The callback precedes the BYTE flags read from the actual public argument home.
Texture payload reads remain separate before both flag stores and the signed refresh gate.
The complete refresh result survives final key disposal.

Eight private compilations pass, including two real Main caller units in both configurations.
Baselines match all 267 native bytes.
Actual Debug and Release sizes are 426 and 272 bytes.
Static instruction checks pass 1,832 cases per configuration, including callback changes and public-home aliases.
The borrowed renderer table word at `10065AF0` binds lookup through slot `F8` without an added owner.
Both actual Main caller windows retain the three-word packet and full EAX comparison.

Evidence: `.local/graphics/renderer-texture-lookup-readable-v1/`.
`proof.md`, `audit.json` and `trace-result.json` record the native spans, access order, callback binding and returns.
Private frames, incidental state, invalid-memory faults, timing, concurrency and complete backend behavior remain outside the claim.
No target function was run. No shared project build or link was performed.


### Cache insertion in readable C++

The existing insertion provider now uses readable C++ for rend_ogl.dll `10036DF0..10037027`, with 568 native bytes.
It retains the allocation packet, failure sentinel, fresh public record-home reads and AL comparison tests.
All recoloring paths and four rotations preserve their ordered parent and child accesses.
The final root clear and count update precede the late output-pointer read.
Both paths return the full output-cell address with RET8.

Six private compilations pass, including the actual binding caller in both configurations.
Baselines match all 568 native bytes.
Actual Debug and Release sizes are 1,341 and 574 bytes.
Static instruction checks pass 4,673 cases per configuration and reach all 196 native instructions.
They also reach every emitted instruction, including two topology probes for otherwise unreachable valid-tree branches.
The probes test access order without a concurrency claim.

Three sibling provider bodies and their bindings remain unchanged.
The record-copy definition has a noinline attribute to preserve its genuine call boundary in Release.
The existing five-byte Node label keeps its bytes and section flags.
The complete binding caller at `100341E0..10034426` matches all 583 native bytes after relocation.
Its two insertion calls retain their full pointer-result behavior.
No function or storage owner was added.

Evidence: `.local/graphics/renderer-cache-insert-readable-v1/`.
`proof.md`, `audit.json` and `trace-result.json` record native spans, rotations, public epochs, genuine calls and complete returns.
Private frames, incidental state, faults, timing, concurrency and complete backend behavior remain outside the claim.
No target function was run. No shared project build or link was performed.


### Texture binding frontend in readable C++

The existing binding frontend now uses readable C++ for rend_ogl.dll `100341E0..10034426`, with 583 native bytes.
Search, end and allocation results use the actual image argument home.
Both insertion results use the actual flags argument home.
The early captured image remains independent of those writes.
The native image-key tail wrapper remains unchanged.

The hit path preserves output publication, callback-slot capture, late BYTE flags and repeated texture loads.
The new-texture path preserves full DWORD population flags, both insertions and distinct failure cleanup.
Both processing gates keep their original read order.
All normal paths return full DWORD zero or one with RET12.
The existing nine-byte cup tag keeps its bytes and section flags.
No function or storage owner was added.

Eight final private compilations pass, including two real Main caller units in both configurations.
The packet records all twenty compiler invocations separately.
Baselines match all 583 native bytes.
Actual Debug and Release sizes are 953 and 575 bytes.
Both complete Main caller bodies match native bytes and bindings.

Static checks pass 3,530 completed-return cases per configuration and one separate null-read prefix.
The prefix claims no return or physical fault behavior.
All 177 native instructions and all reachable emitted instructions are covered.
Five extra Debug jumps are unreachable compiler output, as recorded by the control-flow check.

Evidence: `.local/graphics/renderer-texture-bind-readable-v1/`.
`proof.md`, `audit.json`, `trace-result.json` and `compile-attempts.json` record public homes, callback order, genuine bindings and attempt accounting.
Private frames, incidental state, faults, timing, concurrency and complete backend behavior remain outside the claim.
No target function was run. No shared project build or link was performed.


### Texture descriptor copy in readable C++

The existing Main provider now uses readable C++ for `005DEBA0..005DECD5`, with 310 native bytes.
It retains the genuine base copy, allocation, file and image-loading calls.
Both public argument homes keep their native writes and late reads.
The return declaration uses `std::uint8_t` to preserve raw AL with RET8.
No function or storage owner was added.

Eight final private objects compile across Debug and Release.
The packet records twenty-four compiler invocations separately.
Actual body sizes are 793 and 709 bytes.
Scoped optimization prevents an extra failure-path public read.
The native graph caller and descriptor table retain their bindings.
Native thunk calls and direct IAT calls match through explicit instruction normalization.

Static checks pass 872 completed cases per configuration.
All 121 native instructions and all emitted body instructions are covered.
Cases include allocation failures, file errors, source aliasing and raw result-byte mutation.
Debug allocation guards remain intact.

Evidence: `.local/graphics/renderer-texture-copy-readable-v1/`.
`proof.md`, `audit-result.json`, `trace-result.json` and `compile-attempts.json` record spans, ordered effects, genuine callers and compiler accounting.
Private frames, incidental state, faults, timing, concurrency and complete backend behavior remain outside the claim.
No target function was run. No shared project build or link was performed.


### Texture graph and creation chain in readable C++

Three existing Main providers now use readable C++ for 157 native bytes.
Their spans are `005DECE0..005DED2F`, `005D8700..005D872D` and `005DEAC0..005DEADE`.
The graph retains both callback register packets and its complete pointer return.
The factory and initializer retain allocation gates, ordered stores and the final reference-count increment.
The accepted copy provider and three lifetime siblings keep their emitted code and bindings.
No header, CMake rule, function or storage owner was added.


The existing 32-byte descriptor table now has read-only storage, matching its native section.
Its pointer type, symbol and eight canonical words remain unchanged.
Source references only declare, define or publish its address.
Only two table objects were refreshed, preserving all twelve other snapshots.
This protection correction adds no owner credit.

Fourteen final private objects compile across Debug and Release.
The packet records seventeen compiler invocations, including one initial pointer-cast error.
Actual graph sizes are 236 and 178 bytes.
Factory sizes are 152 and 91 bytes.
Initializer sizes are 97 and 73 bytes.
Native instruction schedules match with explicit import-call and stack-encoding normalization.

Static checks pass 673 completed cases and 83 exception prefixes per configuration.
Every native and emitted body instruction is covered.
Five native factory callers and the existing descriptor table retain their declared return behavior.
Known incidental-register continuations are checked separately.
The base copy at `005D8CF0` remains native because a genuine caller forwards its incoming EAX residue.

Evidence: `.local/graphics/renderer-copy-graph-readable-v1/`.
`proof.md`, `audit-result.json`, `caller-result.json` and `trace-result.json` record spans, hidden packets, native callers and the retained EAX frontier.
Private frames, incidental state, faults, timing, concurrency and complete dynamic caller coverage remain outside the claim.
No target function was run. No shared project build or link was performed.


### Descriptor lifetime in readable C++

Three remaining descriptor lifetime bodies now use readable C++ for 214 native bytes.
Their spans are `005DEAE0..005DEB4A`, `005DEB50..005DEB98` and `005E4370..005E4391`.
The setter retains its actual text home, late source capture and forward BYTE copy.
The disposer keeps the callback's raw decremented EDX count and its genuine final base jump.
The deleting wrapper reads the actual late flag BYTE and returns the full original pointer.
No header, CMake rule, function or storage owner was added.

The existing four-byte image table now has read-only protection matching native flags `40000040`.
Its pointer type, symbol and target remain unchanged.
Its two consumer bodies retain all code bytes and bindings.
The adjacent native anchor bounds the corrected window without a complete semantic table-extent claim.
This protection correction adds no owner credit.

Twelve final private objects compile in Debug and Release.
Setter sizes are 305 and 256 bytes.
The disposer has 74 bytes in both configurations and ends with the real base JMP.
Deleting-wrapper sizes are 106 and 63 bytes.
Native import-thunk calls match direct IAT calls through explicit instruction normalization.

Static checks pass 5,334 completed cases and 24 exception prefixes per configuration.
All 85 converted native instructions and all emitted provider instructions are covered.
The base dependency retains its full raw EAX result and the actual caller return frame.
The earlier initializer, factory, graph and copy bodies keep their emitted code and bindings.
The hidden incoming-EAX base-copy frontier remains native.

Evidence: `.local/graphics/renderer-descriptor-lifetime-readable-v1/`.
`proof.md`, `audit-result.json`, `owner-result.json` and `trace-result.json` record complete spans, tail frames, public homes and existing-owner protection.
Private frames, packet alignment, incidental state, physical exceptions, concurrency and complete dynamic consumer coverage remain unqualified.
No target function was run. No shared project build or link was performed.


### Texture image lifetime in readable C++

Two image lifetime bodies now use readable C++ for 290 native bytes.
Their spans are `005E91A0..005E929F` and `005D5360..005D5381`.
The disposer preserves both private string buffers, cache output aliases and late pointer reloads.
The renderer callback keeps its original ECX object and EDX table packet.
The deleting wrapper reads the actual late flag BYTE and returns the full original pointer.
No header, CMake rule, function or storage owner was added.

The genuine surface-clear call retains its complete raw EAX result.
The emitted cookie-success helper preserves that word through the disposer epilogue.
Private frame identity and cookie failure behavior remain unqualified.
The descriptor caller and existing read-only image table retain their code and bindings.
The earlier hidden incoming-EAX base-copy frontier remains native.

Fourteen final private objects compile in Debug and Release.
Sixteen successful compiler invocations include two superseded probes.
The packet also retains two extracted runtime members and two earlier bounded-copy objects.
The disposer has 294 bytes in both configurations.
Deleting-wrapper sizes are 106 and 63 bytes.

Static checks pass 2,464 completed cases and twelve exception prefixes per configuration.
All converted native and emitted instructions are reached.
The genuine clear dependency is composed without additional recovery credit.
Evidence: `.local/graphics/renderer-image-lifetime-readable-v1/`.
`proof.md`, `audit-result.json` and `trace-result.json` record private aliases, full returns, native spans and genuine caller bindings.

The proof assumes valid storage, stable loader imports and ordinary backend behavior.
Physical exceptions, private packets, incidental state, timing, concurrency and complete dynamic consumer coverage remain outside the claim.
No target function was run. No shared project build or link was performed.


### Texture image read and skip in readable C++

Two connected image providers now use readable C++ for 308 native bytes.
Their spans are `005E9A00..005E9AA5` and `005EA460..005EA4ED`.
Image dispatch preserves path-before-file capture, late flags and the renderer callback's full ECX, EDX and stack packet.
Failure cleanup retains fresh pointer reads and the original clear order.
Surface skip keeps its private header, exact success tests and signed count reload after each backend call.
No header, CMake rule, function or storage owner was added.

Twelve final private objects compile across Debug and Release.
Thirteen compiler invocations include one recorded initial type-error failure.
Image-dispatch sizes are 401 and 180 bytes.
Surface-skip sizes are 273 and 193 bytes.
The packet retains three earlier runtime objects without additional compilation or extraction.

Static checks pass 2,176 completed cases and six exception prefixes per configuration.
All native and emitted provider instructions are reached.
Both complete caller schedules retain canonical native bindings, including the two direct calls.
Genuine name, header and surface backends remain dependencies without new recovery credit.
Evidence: `.local/graphics/renderer-image-read-readable-v1/`.
`proof.md`, `audit-result.json` and `trace-result.json` record native spans, public homes, callback packets and compiler attempts.

The proof assumes valid storage, ordinary x86 calling conventions and stable loader imports.
Private frames, runtime failures, physical exceptions, incidental state, timing and concurrency remain unqualified.
The existing raw-EAX clear dependency and hidden-EAX base-copy frontier remain unchanged.
No target function was run. No shared project build or link was performed.


### Surface validation in readable C++

Three connected surface-validation bodies now use readable C++ for 327 native bytes.
Their spans are `005EB9C0..005EBA31`, `005EBB30..005EBBA6` and `005EBCE0..005EBD3D`.
Each body preserves its actual file home as the chunk-identifier output.
The callbacks retain their different late comparison orders and the header's late context capture.
The data callback returns the full genuine seek EAX.
No header, CMake rule, function or storage owner was added.

The dispatcher retains its twenty-byte private context and initializes only the original tail fields.
Its genuine parser receives the existing three-record table and cached file pointer.
That table keeps its native words and writable section protection.
The accepted texture-skip caller and complete native surface-read caller retain their bindings.
The parser remains an opaque dependency, with both converted callbacks checked separately.

Ten successful private compiler invocations produce ten final objects.
Debug provider sizes are 222, 263 and 207 bytes.
Release sizes are 141, 117 and 95 bytes.
The packet retains two earlier cookie-runtime objects without new extraction or compilation.
Static checks pass 4,518 completed cases and six exception prefixes per configuration.
All native and emitted provider instructions are reached.

Evidence: `.local/graphics/renderer-surface-validation-readable-v1/`.
`proof.md`, `audit-result.json` and `trace-result.json` record public-home aliases, raw returns, native spans, table protection and genuine import packets.
Valid storage, ordinary x86 calling conventions and stable loader imports are required.
Private frames, initial uninitialized bytes, physical exceptions, incidental state, timing and concurrency remain unqualified.
No target function was run. No shared project build or link was performed.


### Image header path in readable C++

The complete provider `005E9740..005E984A` now uses readable C++ for 267 native bytes.
It retains its private 1,028-byte name copy, native allocation size and actual late path home.
The genuine last-character helper precedes the original forward DWORD-then-BYTE suffix copy.
The full result remains the captured allocation pointer or zero.
The sibling name preparer remains native and unchanged.

The existing two-byte fallback at `007553D4..007553D5` now matches native writable `.data` protection.
Its bytes remain `5C00` and its original address-word reference is `005E97BA`.
The adjacent literal remains unchanged, with no new extent, owner or final-image claim.
This graphics change edits no header or CMake rule.
The receipt binds current root-owned CMake metadata.

MSVC GS shadowed the first candidate's named path parameter before its required late read.
The final source reads both actual homes through `_AddressOfReturnAddress`.
Both superseded objects and their source remain bound as regression evidence.
Fourteen successful compiler invocations produced twelve final objects and two superseded snapshots.
Final header sizes are 1,024 Debug bytes and 437 Release bytes.

Static comparisons pass 1,044 completed cases and three exception prefixes per configuration.
The genuine search helper is composed without additional recovery credit.
All native header and Release instructions are reached.
Debug's sole unreached fallback store requires invalid private-buffer pointer wrapping.
Three direct callers retain their canonical return bindings.

Evidence: `.local/graphics/renderer-image-header-readable-v1/`.
`proof.md`, `audit-result.json` and `trace-result.json` record original homes, GS regression, copy widths and the existing fallback correction.
Three retained runtime COFF objects support normal balanced-stack and cookie-success conditions.
Physical frames, runtime failures, faults, incidental state, timing, concurrency and complete dynamic caller coverage remain unqualified.
No target function was run. No shared project build or link was performed.


### Texture name preparation in readable C++

The complete provider `005E9850..005E99F1` now uses readable C++ for 418 native bytes.
It retains late actual argument homes, the private filename copy and one shared allocation output cell.
The second free reads its field after the first callback.
The captured path survives both allocation calls.
The full unsigned result remains the masked name address minus the captured path address.
Both actual callers discard this result and use the corrected canonical declaration.

The existing two-byte directory fallback at `007553D6..007553D7` now matches native writable data protection.
Its bytes remain `5C00` and its original address-word reference is `005E9975`.
The adjacent fallback and accepted header267 code retain their exact bytes and bindings.
No new owner, larger extent or final-image placement is claimed.
This graphics change edits no CMake rule and binds current root-owned build metadata.

Eight successful private compiler invocations produced eight final objects without probes or superseded objects.
Provider sizes are 1,508 Debug bytes and 614 Release bytes.
Two earlier search objects and three runtime objects remain retained without new extraction or compilation.
Static comparisons pass 953 completed returns, 138 null-write prefixes and six opaque exception prefixes per configuration.
All native and current provider instructions are reached, including entered prefix instructions.
The genuine last-character helper is composed without new recovery credit.

Evidence: `.local/graphics/renderer-image-names-readable-v1/`.
`proof.md`, `audit-result.json` and `trace-result.json` record shared output cells, callback epochs, actual homes, full returns and caller bindings.
Null-write cases claim preceding ordered effects without physical fault or EH equivalence.
Valid bounded storage and normal balanced-stack and cookie-success conditions are required.
Private frames, runtime failures, incidental state, timing, concurrency and complete dynamic caller coverage remain unqualified.
No target function was run, and no shared build or link was performed.


### Texture image loader in readable C++

The complete consumer `005EA190..005EA264` now uses readable C++ for 213 native bytes.
It joins the genuine name, header, renderer, surface-read, skip and clear providers.
The source retains captured file and name inputs, late flag homes and current object-field reads.
The renderer callback keeps ECX, hidden EDX and all three stack words.
Fallback changes only AL while retaining the upper 24 bits of the preceding raw result.
The complete unsigned result remains zero or one with `RET20`.

Ten successful private compiler invocations produced ten final objects.
One initial pointer-type compile error produced no object and remains recorded.
Provider sizes are 554 Debug bytes and 260 Release bytes.
Two earlier clear-provider objects, four caller references and one runtime object remain retained without new compilation or extraction.
No header, CMake rule or data owner changes.
The native clear return frontier remains unchanged.

Static comparisons pass 2,423 completed cases and thirteen exception prefixes per configuration.
All native and emitted provider instructions are entered.
The complete native file caller and accepted descriptor-load and copy callers retain their code and canonical bindings.
The raw scan finds three direct callers and no absolute entry words.
Evidence: `.local/graphics/renderer-image-load-readable-v1/`.

`proof.md`, `audit-result.json` and `trace-result.json` record actual homes, raw fallback words, callback packets and genuine dependency bindings.
Ordinary x86 ABI, valid public storage and normal balanced-stack RTC success are required.
Dependencies remain opaque boundaries without transitive backend or final-link proof.
Private frames, physical faults and EH, incidental state, timing, concurrency and complete dynamic caller coverage remain unqualified.
No target function was run, and no shared build or link was performed.


### Texture file loader in readable C++

The complete consumer `005D3BB0..005D3D77` now uses readable C++ for 456 native bytes.
It retains the initial output clear, image allocation and native field initialization order.
Names at nonzero positions use the genuine formatter and original forward DWORD-then-BYTE suffix append.
The source retains late file, flag and output homes, reference count cleanup and full returns of zero or one.
The image-load packet keeps ECX, hidden EDX and all five stack words.

The genuine deleting target has no semantic incoming EAX or EDX dependency under its named nested ABI contracts.
Its complete native body has 34 bytes, with 256 bytes for disposal and 65 bytes for clear.
The early callback's incidental register values remain unqualified, with arbitrary replacement vtables excluded.
The late callback retains EDX as the loaded table.
The existing clear-return frontier remains native and unchanged.

The existing four-byte format at `00754660..00754663` now matches native writable data protection.
Its bytes remain `7C256400` and its original address-word reference is `005D3C80`.
No new owner, adjacent extent or final-image placement is claimed.
Eight successful compiler invocations produced six final objects and two superseded snapshots, with no failures or probes.
The superseded readonly objects and their source remain bound.
Final provider sizes are 1,162 Debug bytes and 578 Release bytes.

Static comparisons pass 542 completed cases, 300 invalid-access prefixes and eight exception prefixes per configuration.
All native and emitted provider instructions are entered.
The native baseline and both complete path callers retain canonical schedules.
Six raw native direct callers have no explicit inherited ECX, EDX or flag use before their next ordinary call or return.
Six earlier genuine provider objects and three runtime objects remain retained without new compilation or extraction.

Evidence: `.local/graphics/renderer-file-load-readable-v1/`.
`proof.md`, `trace-result.json`, `audit-result.json` and callback and caller records describe raw packets, actual homes, copy widths and limits.
Canonical successful allocator outputs, bounded formatter output and normal stack and cookie success are required.
Private frames, arbitrary replacement vtables, physical faults and EH, incidental state, timing, concurrency and complete dynamic closure remain unqualified.
No header or CMake rule changed, and no target execution, shared build or link was performed.


### Texture path and image binding in readable C++

Three complete providers now use readable C++ in two existing source units.
Spans `005D39D0..005D3A30`, `005D3B60..005D3BA8` and `005D3D80..005D3DC2` total 237 native bytes.
Image binding retains output publication before table lookup, callback register packets and the fresh reference count.
Path loading uses the original second public home as its file output and reads it again before close.
The bind wrapper retains its late output home and complete result.

The image-bind return declaration now uses `std::uint32_t` to preserve native full EAX.
Actual definitions and consumers use its new canonical symbol, with both header hashes retained.
The accepted file loader code and all relocations remain identical despite this unused header declaration change.
Known retain, renderer and deleting targets have explicit input proofs under their named ABI contracts.
Arbitrary replacement targets, incidental callback inputs and complete transitive closure remain unqualified.

Fourteen successful private compiler invocations produced fourteen final objects without failures, probes or superseded objects.
Debug provider sizes are 307, 166 and 128 bytes.
Release sizes are 106, 81 and 71 bytes.
Static comparisons pass 2,991 completed cases, 432 invalid prefixes and eight exception prefixes per configuration.
All native and emitted provider instructions are entered.
The native scan finds 35 direct sites and no absolute entry words.

Evidence: `.local/graphics/renderer-path-bind-readable-v1/`.
`proof.md`, audit, trace and callback records describe actual homes, full returns, genuine targets and eight real track-caller bindings.
Eight earlier provider or reference objects and three runtime objects remain retained without new compilation or extraction.
Normal ABI, valid storage and stack and cookie success are required.
Private frames, physical faults and EH, incidental state, timing, concurrency and complete backend behavior remain unqualified.
No owner, CMake rule or progress log changed, and no target execution, shared build or link was performed.


### Texture descriptor loader in readable C++

The complete `005E2B30..005E2DEF` provider now uses readable C++ in its existing unit.
Its 704 native bytes cover image allocation, file reading, cache reuse, force loading and cache insertion.
The original homes retain partial BYTE changes and later full DWORD reads.
The renderer query receives original EDX, and the image callbacks retain their genuine register packets.
Cache reuse reads the selected payload after deleting the old image.

The final BYTE test uses the first argument home before native pending-argument cleanup.
The later full DWORD read uses the second home.
The retained regression proves that the superseded version skipped a required finish callback.
Only the two actual provider objects changed after this correction.
No new owner, helper or source unit receives recovery credit.

Nineteen compiler invocations produced eighteen successful objects and one missing-header failure.
Sixteen final C++ objects and two superseded objects remain recorded.
Actual Debug and Release sizes are 1,636 and 787 bytes.
Ten earlier provider objects and three runtime objects remain retained without recompilation or new extraction.
The read-only descriptor table, both archive consumers and genuine imports retain their checked bindings.

Static comparisons pass 1,263 completed cases, 189 invalid prefixes and sixteen exception prefixes per configuration.
All native and emitted provider instructions are entered.
Evidence: `.local/graphics/renderer-descriptor-load-readable-v1/`.
The proof records private output cells, callback contracts, query AL behavior and the corrected home regression.

Canonical successful outputs, valid storage, ordinary ABI and normal stack and cookie success are required.
Physical private frames, faults and EH, incidental state, arbitrary callbacks, asynchronous behavior and complete backend reachability remain unqualified.
No header, CMake rule or progress log changed, and no target execution, shared build or link was performed.


### Texture cache search and key transfer in readable C++

Four complete providers now use readable C++ in two existing cache units.
Spans `005E45A0..005E45AB`, `005E45B0..005E4625`, `005E4880..005E48A7` and `005E48B0..005E48D9` total 212 native bytes.
Search preserves both comparison directions, pointer-equality branches and the late output-home read.
Key construction reads its payload home after copying, while key copy retains its captured source.
All four functions preserve complete EAX results and original stack cleanup.

Fourteen first-pass private compiler invocations produced fourteen final C++ objects without failures, probes or superseded objects.
Debug sizes are 49, 288, 138 and 122 bytes.
Release sizes are 18, 146, 47 and 48 bytes.
The loader, insertion and image-disposal callers retain complete code and relocation identity with accepted snapshots.
The native less comparator remains unchanged.
One retained runtime object requires no new extraction.

Static comparisons pass 1,644 completed cases, 24 invalid prefixes and 357 exception prefixes per configuration.
All native and emitted provider instructions are entered.
The raw native scan finds five direct calls and no entry-pointer words.
Evidence: `.local/graphics/renderer-texture-cache-search-readable-v1/`.
The proof records actual homes, opaque copy outputs, known caller continuations and complete return values.

The archive callback remains native because its partially written private DWORD exposes unresolved upper bytes.
The base-copy and surface-clear return frontiers also remain native.
Ordinary ABI, valid storage and normal balanced-stack runtime success are required.
Private frames, physical faults and EH, incidental state, backend overlap behavior and asynchronous mutation reachability remain unqualified.
No owner, header, CMake rule or progress log changed.
No target execution, shared build, archive or link was performed.


### Texture cache insertion in readable C++

The complete `005E4630..005E4870` provider now uses readable C++ in its existing unit.
Its 577 native bytes cover allocation, key copying, ordered tree balancing, count updates and output publication.
Actual argument homes retain their late reads across genuine helper calls.
Every rotation retains its native parent and child reloads.
The return declaration now preserves the complete native output-cell pointer.

Both loader calls use the new direct symbol and discard the result.
Their code and all other bindings remain unchanged.
The existing initializer remains a final-zero-state dependency with different internal store order and an unused void return.
The proof does not claim transitive initializer order, fault or concurrency equivalence.
Other genuine helpers retain explicit ordinary ABI and backend limits.

The existing five-byte `Node` label now has writable protection, matching native `.data` at `0073473C`.
Its C++ const type, symbol and bytes remain unchanged.
Fourteen source mentions contain no write through the symbol.
All seventy native address operands are immediate PUSH instructions.
No new owner, larger extent or final placement receives credit.

Sixteen successful private compiler invocations leave fourteen final C++ objects and two archived owner objects.
There were no failures or separate probes.
Actual Debug and Release sizes are 1,434 and 586 bytes.
Four earlier reference objects and one runtime object remain retained without recompilation or new extraction.
The owner-only refresh preserves function bodies and model inputs.

Static comparisons pass 4,671 ordinary fixture completions and two synthetic interference graphs per configuration.
Every native and emitted insertion instruction is entered.
The synthetic graphs inject writes without a callback and do not prove physical interference or concurrency reachability.
Evidence: `.local/graphics/renderer-texture-cache-insert-readable-v2/`.
The proof records full returns, actual homes, callback packets, owner protection and complete attempt history.

Valid mapped storage, ordinary ABI and normal stack-runtime success are required.
Private frames, physical faults and EH, incidental state, asynchronous effects and complete backend behavior remain unqualified.
No CMake rule or progress log changed.
No target execution, shared build, archive or link was performed.


### Resource node initialization and allocation in readable C++

Main `0045B1F0..0045B1FF` is a 16-byte correction to an existing C++ initializer.
It now writes four DWORD fields in native order and returns the complete node pointer.
Both configurations emit 28 bytes and preserve native ECX, EDX and defined arithmetic flags.
The declaration now returns `ResourceNodeBase*`.
Seven actual caller units use the corrected symbol.

Main `0045BAA0..0045BACA` is a complete 43-byte allocator conversion.
Both configurations emit 73 bytes.
The original size home stays distinct from the private output cell.
The output cell is read on both status paths.
Full EAX, ECX, post-API EDX preservation and RET12 match the native body.
Six actual caller units retain the genuine allocator binding.

Symbolic checks cover every mapped, private-frame-disjoint initializer pointer.
An independent allocator evaluator passes 576 cases across native, Debug and Release bodies.
The evidence contains 26 final C++ objects from 39 successful compiler calls and 13 superseded objects.
No compiler call failed.
The last refresh corrects one Release caller's function-section policy.
Evidence: `.local/graphics/renderer-resource-node-readable-v1/`.

The allocator API takes stack arguments and has no formal EDX input.
Pre-API EDX, private output addresses and original import topology can differ.
Post-API preservation does not prove equal EDX values from different opaque API invocations.
Physical frames, faults, unwind behavior, asynchronous effects and complete backend behavior remain outside this proof.
No target execution, shared build, archive or link was performed.


### Recursive texture-cache node disposal in readable C++

Main `005EA980..005EAA0A` is a complete 139-byte conversion in the existing cache-node unit.
It preserves child capture and clearing order, recursive cache inputs and the repeated live guard check.
The genuine free call precedes the late cache-count read and decrement.
Both configurations keep RET4.
Actual bodies contain 290 Debug bytes and 139 Release bytes.

Static checks pass 1,760 completed fixtures and 73 opaque exception-entry prefixes per configuration.
All native and emitted instructions are entered.
Four native call sites have concrete void-return register-use checks.
The baseline and unchanged outer caller match native schedules after the specific same-IAT free-call normalization.
The baseline has 140 bytes and the outer caller has 141 current bytes.
No new helper or owner is claimed.

The public observation interval includes all caller bytes above the return address.
Additional count aliases overlap the upper argument bytes and following caller storage.
Node storage overlapping private frames remains excluded.

Evidence: `.local/graphics/renderer-texture-cache-dispose-readable-v1/`.
It records 13 compiler calls, with 12 successes, one include-path failure, ten final objects and two superseded objects.
Valid mapped storage, private-frame disjointness, clear direction flag and normal balanced-stack runtime success are required.
Physical frames, faults, unwind behavior, asynchronous effects and complete backend behavior remain outside this proof.
No target execution, shared build, archive or link was performed.


### Outer texture-cache disposal in readable C++

Main `005E9110..005E919B` is a complete 140-byte conversion in the existing cache-clear unit.
It captures the sentinel before guard publication and preserves both child-disposal epochs.
The genuine allocator call precedes the live image-guard check.
After the sentinel free, it clears the root and then the count.
Actual bodies contain 307 Debug bytes and 151 Release bytes.

Static checks compose the parent, recursive disposer and allocator bodies.
They pass 4,916 completed fixtures and 131 opaque exception-entry prefixes per configuration.
Every parent instruction is entered.
The retained standalone helper proof covers its null-input jump, which the composed parent never reaches.
Current helper code and relocations remain unchanged.
All caller bytes above the return address remain public in the model.

The genuine registration word and actual CRT callback-return prefix are bound.
The zero-argument void callback ABI remains required without incidental register equality or arbitrary callback-entry closure.
The baseline schedule uses only same-IAT free-call transport and defined TEST commutation normalizations.
Evidence: `.local/graphics/renderer-texture-cache-clear-readable-v1/`.
It records twelve first-pass compiler calls and twelve final objects.

Mapped storage, private-frame disjointness, ordinary ABI and normal stack-runtime success are required.
Physical frames, faults, unwind behavior, asynchronous effects and complete backend behavior remain outside this proof.
No target execution, shared build, archive or link was performed.


### Texture-cache initialization and allocator in readable C++

Three complete existing bodies now use readable C++ in two existing units.
Initializer `005E90D0..005E90F0` has 33 native bytes.
Allocator `005E4990..005E49B8` has 41 native bytes.
The empty registered cleanup at `005E49C0` has one native byte.
No header, data owner or CMake rule changed.

Both configurations retain all 33 initializer bytes after symbol relocation, including the native register and defined flag results.
The allocator preserves its BYTE guard publication and genuine registration call.
It always returns the complete borrowed anchor address without assigning any storage extent.
Actual allocator bodies contain 88 Debug bytes and 35 Release bytes.
The empty cleanup uses only RET0 and preserves the native register, flag and zero-argument stack behavior.

Static checks pass 4,096 allocator cases per configuration and enter every allocator instruction.
Full parent and recursive-disposer composition passes 4,916 completed fixtures and 131 exception-entry prefixes per configuration.
The actual caller and callback-reference units compile privately in both configurations.
Five unchanged consumer units retain their complete code and relocation targets.
Evidence: `.local/graphics/renderer-texture-cache-bootstrap-readable-v1/`.
It records eighteen successful first-pass compiler calls and eighteen final objects.

All caller bytes above the return address remain public in the models.
Ordinary API and callback contracts, mapped storage, private-frame disjointness and normal stack-runtime success remain required.
Allocator incidental registers and flags are qualified through its two concrete consumers.
Physical frames, faults, unwind behavior, asynchronous effects, backend behavior and final image placement remain outside this proof.
No target execution, shared build, archive or link was performed.


### Image-cache erase in readable C++

The complete provider at `005EA8C0..005EA972` now uses readable C++ in its existing unit.
Its 179 native bytes retain successor capture, count decrement and ordered node-field clears.
Two separate BYTE guard epochs preserve both possible registration calls.
The output home is read after the genuine free, and both paths return its full pointer.
No header, owner or CMake rule changed.

Static comparisons pass 922 completed fixtures and four opaque exception-entry prefixes.
Every provider instruction is entered in native, Debug and Release graphs.
All caller bytes above the return address remain public, including overlapping output and node fields.
The actual minimum helper instructions now compose with strict single-DWORD left-link reads.
Remove, registration and free remain genuine named formal-value boundaries.
Private frames, physical faults, unwind behavior, asynchronous changes and complete backend behavior remain unqualified.

Evidence: `.local/graphics/renderer-image-cache-erase-readable-v1/`.
It records sixteen successful private compiles, twelve final objects and four archived helper objects.
Actual erase bodies contain 376 Debug bytes and 183 Release bytes.
The sole native caller and both current caller bindings retain the complete pointer declaration.
No target execution, shared build, archive, link or upload occurred.

The existing C++ minimum at `004712E0..004712F2` receives a separate 19-byte fidelity correction.
Its 17-byte current loop preserves the native full pointer result, zero ECX, EDX and defined flags.
Both configurations read each volatile left link once.
The other three shared-unit functions retain exact code and relocations.
The rejected loop and its two objects remain archived because it returned the wrong ECX value.


### BMP header readers in readable C++

The complete readers at `005D5AF0..005D5B5C` and `005D5B60..005D5D91` now use readable C++ in their existing unit.
Their native spans contain 109 and 562 bytes.
Both return declarations now preserve the complete zero-or-one EAX result.
The file-header reader captures the output before the file home.
The information reader captures the file before the output home and clears ten DWORD fields.

Short width and height reads use the actual original second home as signed WORD scratch.
Each size gate reloads the live output size after its genuine read.
Unsigned consumed counts and the final seek difference retain their complete bits.
Current import targets are read at each call, matching the original thunk epochs.
The first optimized Release candidate cached targets and remains archived.
No private scratch substitute, data owner or CMake change was added.

Static comparisons pass 347 header fixtures and 5,219 information fixtures per configuration.
They separate ordinary formal-status cases from synthetic boundary, raw-status and import-target cases.
Five header and seventeen information exception-entry prefixes have no completed-return or physical exception claim.
Every native and current provider instruction is entered.
The sole native caller tests full EAX, and both current caller bindings retain that width.
Twelve foreign header closures show unused declarations without a foreign recompilation claim.

Evidence: `.local/graphics/bitmap-headers-readable-v1/`.
It records ten successful private compiles, eight final objects and two archived provider objects.
Current bodies contain 205 header bytes and 927 information bytes in both configurations.
The two unchanged assembly siblings retain their complete code and relocations.
Mapped public storage, clear direction flag and ordinary genuine backend formals remain required.
Private frames, physical faults, unwind, asynchronous behavior, complete backends and final image placement remain unqualified.

### BMP color and palette readers in readable C++

The color reader at Main 005D5DA0 now uses readable C++ for its complete 154-byte native body.
The palette reader at 005D5E40 replaces its complete 66-byte assembly body in the same existing unit.
The color declaration now returns uint32_t to preserve the native full EAX result.
The alpha store precedes the late file capture, while the palette reloads the original file home each iteration.
Both readers retain genuine import calls and captured width, output, and count epochs.
No new helper, data owner, or production file is added.

Twelve first-pass private C++ compiles provide twelve final objects, with no failed, archived, or probe object.
Debug and Release emit 258-byte color bodies and 165-byte palette bodies.
Two retained historical provider objects prove unchanged code and relocations for the accepted 671-byte readers.
Both actual caller units preserve code bytes and canonical bindings, apart from the required color return-symbol correction.
Each configuration passes 2,268 completed cases and sixteen entered API prefixes against native instructions and an independent scalar schedule.
All 113 native and 143 current instructions are entered.

The cases include synthetic argument-home and import-target changes, without backend or concurrency reachability claims.
The concrete caller audit tracks partial register lanes through the decoder and its genuine copy helper.
Failure returns retain explicit incidental-register limits rather than a transitive caller closure claim.
Physical frames, fault behavior, exception dispatch, opaque backends, and final image placement remain unqualified.
The private packet is `.local/graphics/bitmap-palette-readable-v1/evidence.json`.
No target function or linked artifact was executed.


## Renderer state setters in readable C++

Three existing Main setters now use C++ at `005D44A0`, `005D5160`, and `005D5180`. Their complete native spans total 65 bytes. They retain original argument-home read order, receiver capture, callback packets, and full DWORD results. The quantum caller uses the upper 24 result bits after a BYTE replacement.

Twelve private Debug and Release object compiles pass. Native assembly baselines match after the genuine renderer-global relocation. Each setter passes 1,152 static instruction fixtures across five streams. The unchanged settings getter retains exact code and bindings. Evidence is in `.local/graphics/renderer-state-setters-readable-v1`.

Genuine backend entries overwrite the changed incoming EAX value before use. Unknown callbacks that inspect undeclared registers remain outside this proof. Physical private frames, fault contexts, complete table ownership, and final image integration remain unqualified. No original or recovered function runs.


## Convex-region factory and integer state in readable C++

The factory at `100143D0` and state methods at `10015A30`, `10015A40`, and `10015A80` now use C++. Their complete native scope contains 161 bytes. They preserve allocation packets, late output-home reads, interleaved stores, and full results. The floating-point bounds and deletion methods remain unchanged.

Ten private Debug and Release object compiles pass. Release setter bytes match the native bodies exactly. Debug adds balanced frame operations and retains full register and flag behavior. Composed instruction checks cover all selected native and current instructions. Evidence is in `.local/graphics/ogl-convex-state-readable-v1`.

Factory checks retain 179 completed fixtures and 45 read-only-output prefixes per stream. Setter checks retain 5632 completed fixtures per stream. Another 512 private-input constructions receive no completion or prefix credit. The factory's incidental registers and flags, physical private frames, faults, opaque backend behavior, and final image integration remain unqualified. No original or recovered function runs.


## Convex bounds and renderer entry in readable C++

Convex bounds at `10015A50` and the Main factory entry at `005D4460` now use C++. Their complete native scope contains 60 bytes. Bounds retains four ordered x87 FLOAT loads and DOUBLE stores. The entry retains original-home capture, callback packets, and full results.

The 39-byte bounds objects match native instructions after a balanced frame transformation. This proves all binary32 inputs under the stated normal floating-point boundary. The control word remains unchanged. The Main entry passes 1152 static fixtures across five streams. Ten other convex function and helper maps remain unchanged under the new compiler policy.

Twelve compiler invocations produce ten final objects and two retained rejected objects. The rejected objects split public stores and read the first FLOAT too early. Only those two provider objects were refreshed. Evidence is in `.local/graphics/ogl-convex-bounds-readable-v1`.

Root adds the coordinated IA32strict source property. Exact emitted instructions support the conversion proof. Physical private frames, floating-point metadata, unmasked exceptions, unknown callbacks, opaque backend behavior, and final integration remain unqualified. No original or recovered function runs.


## Perspective matrix capture in readable C++

The complete renderer method at `10004750..100047F1` now uses C++ in `ogl_perspective_region.cpp`.
Its 162 native bytes capture projection and modelview matrices before publishing the transposed product.
Five shared scratch views, cached GL import, late original output home, and full pointer return remain explicit.
The three genuine FP children retain exact native code and bindings.
No new function or owner receives credit.

Twenty private CPP compilations pass, with ten final objects and ten archived policy witnesses.
The actual Debug and Release bodies each contain 358 bytes and no FP instructions.
Each configuration passes 1,200 native/current transport comparisons, with every selected root and integer-transfer instruction entered.
The proof uses identical native FP children, rather than a numerical approximation.
Ten owned PDB versions across five paths were hashed and removed.

Physical private-frame addresses, unknown dynamic register observers, backend behavior, and floating metadata remain unqualified.
The proof requires ordinary API contracts, intact private/control storage, valid x87 controls, and masked exceptions.
The borrowed read-only reference at `1006542C` does not establish table ownership.
Evidence is in `.local/graphics/ogl-perspective-capture-readable-v1`.
No target function, project build, archive, or linker ran.


## Material cache search in readable C++

The complete search at `1002E460..1002E4BC` now uses C++ in `ogl_material_cache.cpp`.
Its 93 native bytes retain late original key and output homes, child reads, and the full output-pointer result.
The genuine 504-byte comparator and three sibling functions remain unchanged.
Both real caller bodies retain exact native code and canonical bindings.
No new function or owner receives credit.

Eight first-pass private CPP compilations pass with the required `/Oy-` and `/Gy-` flags.
Both actual bodies contain 222 bytes.
Five evaluated instruction graphs and a scalar schedule pass 3,720 returns and enter 482 finite prefixes each.
Every selected native and actual instruction is entered.
Four owned PDB versions across four paths were hashed and removed.

Synthetic comparison effects test ordered reads without proving backend or concurrent reachability.
Finite cyclic prefixes receive no return credit.
Physical private frames, faults, hidden register observers, and transitive backend behavior remain unqualified.
The earlier perspective-reset return frontier stays native without recovery credit.
Evidence is in `.local/graphics/ogl-material-cache-search-readable-v1`.

## Material list allocation in readable C++

Two complete functions now use C++ in `ogl_material_resource.cpp`.
The native spans are `100296E0..10029757` and `10029760..1002983A`.
They contain 120 and 219 bytes.
They create display lists, allocate reference records, and publish each record through the material auxiliary array.
The complete DWORD result remains zero or one.

The allocation output starts with the captured object pointer, as in the native private cell.
The basic path reads the auxiliary count after its first two record stores.
The effect path captures the capability DWORD before allocation and reads the auxiliary pointer after record initialization.
All record stores retain their native widths and order.
No failed allocation receives an added cleanup call.

Twelve first-pass private compilations passed under the current source policies.
Twelve current objects cover both configurations, both native baselines, three genuine caller units, and the existing tables.
There are no failed compilations, historical objects, or compiler probes.
Six private PDB files were hashed and removed.
No headers, owners, or CMake properties changed.

Five instruction graphs per function match an independent scalar schedule.
The basic function passes 3,304 completed cases and 224 entered low-address prefixes per graph.
The effect function passes 3,316 completed cases and 212 entered prefixes per graph.
All 117 native instructions and 181 current instructions are reached.
Prefixes receive no return, physical fault, or exception equivalence credit.

The eleven original call sites compare the full result before any branch that uses returned flags.
A bounded register analysis retains live ECX and EDX across calls.
Concrete OpenGL targets use their genuine stack argument contracts.
Native ECX restoration and current incidental volatile values are not generally equal.
Returned volatile residue and replacement backends remain outside the proof.

The private output cell corresponds by role and value, without physical frame identity.
Public storage must not overlap the selected private and control region from entry ESP minus 64 bytes through ESP plus three.
Every caller byte from ESP plus four remains public.
Synthetic API mutations check instruction order, without claiming actual OpenGL side effects or asynchronous behavior.
No game function, recovered function, or shared build was run.

Evidence: `.local/graphics/ogl-material-list-allocation-readable-v1/evidence.json`.

## Material pass coordination in readable C++

The complete `10029010..100290A7` coordinator now uses C++ in `ogl_material_orchestrator.cpp`.
The native body contains 152 bytes and 47 instructions.
Its 15 state DWORD stores retain their original order and bit patterns.
The opaque, optional effect, and optional base calls keep their native sequence.
The full effect result remains unchanged unless a required builder fails.

The effect gate reads the low byte from the original third argument home after the opaque call.
The base gate reads the live object field at offset 48 hexadecimal after the optional effect call.
The first two stack arguments remain unread.
Original flag-home and field aliases are included in the instruction checks.
The stack cleanup remains 12 bytes.

Ten first-pass private compilations passed under the current source policies.
There are ten final objects, without failed compilations, historical objects, or compiler probes.
Five private PDB files were hashed and removed.
The native baseline, unchanged sibling, three genuine children, complete caller, and accepted allocation unit retain their checked bindings.
No headers, owners, or CMake properties changed.

Five instruction graphs match an independent scalar schedule.
Each graph passes 11,164 completed cases and 13,028 entered exception projections.
All 47 native, 82 Debug, and 51 Release instructions are reached.
Exception projections stop at the declared child boundary and receive no physical unwind or return credit.
Synthetic child effects check root instruction order, without proving actual backend side effects or alias reachability.

The first child receives the original EDX packet.
Later child input boundaries exclude incidental register inputs through their genuine OpenGL argument contracts.
Calls are not treated as register kills.
The sole native caller replaces EAX, ECX, and EDX before their next use.
Its next genuine function defines flags before its first call or branch.
Unknown hidden observers and replacement backends remain unqualified.

The selected root private and control region spans entry ESP minus 64 bytes through ESP plus three.
All bytes from ESP plus four remain public.
The model does not assign physical addresses to deeper child frames.
Whole return words, nonvolatile registers, and complete declared EAX results remain strict.
No target execution, shared build, or upload occurred.

Evidence: `.local/graphics/ogl-material-pass-coordinator-readable-v1/evidence.json`.

## Material cache insertion in readable C++

The complete `1002E4C0..1002E703` insertion function now uses C++ in `ogl_material_cache.cpp`.
The native body contains 580 bytes and 200 instructions.
The function allocates a 24-byte node, copies two key DWORDs, links the node, and balances the tree.
It returns the full address read from the original output argument home.
No new node layout, owner, or helper receives credit.

The key pointer is captured after node initialization.
The root is read before both key DWORDs, and both key reads precede their copy stores.
Each search comparison first publishes its cursor through the original second argument home.
After a nonempty search, the parent is reloaded from that same public home.
Tree fields and the final output home retain their individual native read and write order.

Fourteen private compilations passed, producing ten final objects and four historical provider objects.
Two rejected candidates omitted the public cursor store and parent reload.
Their sources, objects, commands, and counterexamples remain preserved.
Only the two provider objects were refreshed after each correction.
Seven private PDB versions across five original paths were hashed and removed.

Five decoded instruction graphs pass 4,321 completed static fixtures each.
All 200 native, 477 Debug, and 218 Release instructions are reached.
Comparison decisions use the genuine helper contract, without implementing substitute floating-point or string comparisons.
Synthetic API effects and two topology probes check ordering, without proving callback, concurrent, or malformed-tree reachability.
An independent symbolic check proves the existing initializer's four ordered zero stores and complete pointer result.

The complete native baseline, unchanged siblings, genuine comparison, and complete factory caller retain their checked bytes and bindings.
Every compiled source is checked against all 100 source-property blocks.
The helper unit has no property override and uses the genuine default policy.
Original argument homes remain public, including aliases with copied keys and unaligned output storage.
No headers, owners, or CMake properties changed.

The model's conservative private observer is distinct from the actual frame bounds recorded in the packet.
Every caller byte from entry ESP plus four remains public.
The complete outer return word, nonvolatile registers, and eight-byte stack cleanup are checked.
Ordinary allocator and runtime success contracts remain explicit.
Physical frames, unknown hidden register observers, faults, unwind behavior, and asynchronous effects remain unqualified.

Evidence: `.local/graphics/ogl-material-cache-insert-readable-v1/evidence.json`.


## Material destruction in readable C++

`destroy_ogl_material_10028910` now uses readable C++ in the existing lifetime unit.
The complete native span is `10028910..10028A14`, with 261 bytes and 76 instructions.
Both private configurations emit 549 bytes and 148 instructions.
Nine reference releases retain their field reads, callback order, and later zero stores.
Cache removal preserves the repeated count reads, both allocator calls, and the late auxiliary pointer read.

The existing void result contract remains unchanged.
The sole native deleting caller defines the complete returned pointer after this call.
The genuine auxiliary release entry defines its unused incoming volatile lanes before use.
No callback result, hidden register carrier, helper recovery, or new owner is invented.
The existing twelve-byte auxiliary table retains its native words and read-only protection.

Five decoded graphs match an independent scalar description for 511 completed fixtures and sixteen entered call prefixes each.
Every selected instruction is reached.
The model uses the exact selected root frame union, including complete return words.
All caller bytes above the entry return word remain public.
Private formal roles, opaque backends, synthetic effects, and physical unwind limits remain explicit.
Insertion580's deeper allocator-frame observer frontier stays unresolved and is recorded separately.

Eighteen private compiler invocations succeeded, producing sixteen final objects and two archived provider objects.
All compiled sources are checked against all 101 source-property blocks.
Four unchanged siblings, the deleting caller, and retained cache and constructor code maps pass static checks.
No header, CMake property, or data owner changed.
No original or recovered function was executed.

Evidence: `.local/graphics/ogl-material-lifetime-readable-v1/evidence.json`.


## Material auxiliary teardown in readable C++

Three complete native bodies now use readable C++ in the existing lifetime unit.
Auxiliary destruction covers `10028A20..10028A63`, with 68 bytes.
The deleting wrappers cover `1002DD60..1002DD81` and `1002DD90..1002DDB1`, with 34 bytes each.
The group has 136 native bytes and adds no helper, function, or data owner.

The auxiliary loop retains its signed count gates, one child read per iteration, and the count reload after each callback.
It clears only nonnull child fields after their release calls.
The current body restores its frame before the genuine base tail jump.
Both deleting wrappers read the original flag BYTE after destruction and return the complete captured pointer.
Each selected body emits 70 bytes in both private configurations.

Five decoded streams match a scalar description over 2,331 fixtures.
Completed returns and entered prefixes are counted separately for each function.
Every selected root instruction is reached.
The prior material destructor, reader, and existing helper code maps remain unchanged.
Existing auxiliary and reference tables retain their native words and read-only protection.

Twelve first-pass private compilations succeed without failures, rejected objects, or probes.
All 101 source-property blocks remain unchanged across the unrelated core command update.
The packet retains both CMake snapshots and the exact compile-time policy.
Private helper frames, opaque backends, synthetic effects, and physical fault or unwind behavior remain explicitly bounded.
No original or recovered function was executed.

Evidence: `.local/graphics/ogl-material-aux-lifetime-readable-v1/evidence.json`.

## Material display-list completion in readable C++

Two complete material finish functions now use readable C++ in the existing build unit.
Their native addresses are `10029840..1002997A` and `10029980..10029AC0`.
They cover 636 native bytes and retain full DWORD zero or one results.
No helper, owner, header, or CMake rule was added.

Both functions retain the cached disable target and fresh capability reads.
They preserve the original argument homes, including late BYTE loads and the effect loop's two live skip words.
Successful publication retains every field store and the final fresh count read.
Failure retains the release callback and both later auxiliary and count reads.

Sixteen private compiler snapshots passed on their first attempts.
Four sibling bodies, the complete caller units, and the accepted begin functions preserve code and relocations.
The existing sixty-byte reference tables remain read-only and unchanged.
Debug and Release bodies contain 644 and 679 bytes for the two functions.

Five instruction streams match a separate scalar ledger.
Each function has 1,493 completed returns and 111 entered exception or low-address prefixes per stream.
Four private-control collisions per function are excluded.
All selected native and current instructions are reached.

The known caller windows preserve EAX without reading the other volatile registers or flags.
Some restore ECX, while others forward it through RET.
These windows do not prove transitive register or flag deadness.
The selected frame interval extends from 160 bytes below entry through the complete return word.
Deeper child frames, hidden observers, physical faults, unwind, concurrency, and backend behavior remain unqualified.

Evidence: `.local/graphics/ogl-material-finish-readable-v1/evidence.json`.


## Material queue submission in readable C++

The queue flush at `10046180..10046387` now uses readable C++ in `ogl_material_draw_dispatch.cpp`.
The complete native body contains 520 bytes.
The following byte at `10046388` is alignment padding and receives no recovery credit.
The evidence packet is `.local/graphics/ogl-material-queue-readable-v1`.

The function keeps the cached initial pass offset and the later original argument-home reads.
It preserves callback reloads, texture binding, chain submission, and node-clear order.
GL calls retain their genuine void interfaces and complete argument words.
Borrowed data views remain declarations, with no new owner or storage extent claim.

Ten first-pass private compiles passed under the existing source flags.
Debug emits 1,353 bytes, and Release emits 635 bytes.
Both assembly baselines match all 520 native bytes after genuine relocation binding.
The existing array-reset function and its prior template bodies keep their exact code and relocation maps.
Five owned PDB versions were hashed before removal.

Five decoded streams and a separate scalar schedule each pass 422 completed cases and 50 entered prefixes.
Every selected root instruction is covered.
One private-control collision is excluded.
The excluded region contains the measured 172-byte private depth and the full four-byte return word.
Prefixes include cyclic lists and synthetic escaping callbacks, with no return, fault, or unwind credit.
Physical private frames, deeper backends, hidden register observers, and asynchronous behavior remain outside this proof.

Four genuine native caller windows are bound without invented C++ caller fixtures.
Their concrete load and flag gates have explicit limits at ordinary API boundaries.
No CALL or RET is treated as a register definition.
CMake, shared headers, and existing owners remain unchanged.


## Material multitexture teardown in readable C++

The complete function at 1004A7A0 through 1004A98C now uses readable C++. Its native span contains 493 bytes. The following alignment byte receives no credit. The source preserves mode branches, cached imports and the late original argument-home read.

Both native baselines match all 493 bytes after real relocations. Three assembly siblings keep their complete code and relocation maps. The current queue caller also keeps its maps. The model compares five decoded graphs and a separate scalar ledger. Each graph has 1,132 returns and 44 entered API exception prefixes.

All root instructions and selected reset-helper instructions are covered. The private input interval includes 228 bytes below entry and the complete return word. Two readonly compiler literal cells provide exact float argument bits. Physical literal reads, deeper GL frames, arbitrary callbacks and broader register effects remain unqualified. Prefixes receive no return or unwind identity credit.

Ten private compiler invocations produced eight current objects and two historical objects. The rejected Debug object retains an extra capacity read that the corrected branch removes. Its Release counterpart already had equivalent code. Five PDB versions were hashed before removal across four owned paths. No header, CMake, data owner or inventory count changed.

Evidence remains in `.local/graphics/ogl-material-multitexture-end-readable-v1`. No original or recovered function ran. No project build, archive or link occurred.


## Material multitexture setup in readable C++

The complete function at 1004A470 through 1004A79D now uses readable C++. Its native span contains 814 bytes. It preserves nested capacity checks, cached imports and all four original pointer homes. The polygon-offset arguments retain their exact 32-bit representations through genuine float API parameters.

Both native baselines match all 814 bytes after real relocations. Three neighboring functions and their existing field helpers keep complete code and relocation maps. The unchanged 51-byte lighting dependency receives no new recovery credit. Five decoded graphs and a separate scalar ledger pass 2,200 fixtures. Each graph has 2,168 returns and 32 entered API exception prefixes.

Every selected root, lighting and reached field-helper instruction is covered. The private input interval includes 240 bytes below entry and the complete return word. All caller argument bytes remain public. Deeper GL behavior, physical frames, arbitrary callbacks and wider register effects remain unqualified. Prefixes receive no return or unwind identity credit.

Ten private compiler invocations produced ten current objects without failures or rejected source versions. Five PDB versions were hashed before removal across five owned paths. No header, CMake, data owner or inventory count changed. Evidence remains in `.local/graphics/ogl-material-multitexture-begin-readable-v1`.
# Polygon draw conversion

The complete polygon draw function at `100492C0..10049423` now uses readable C++.
It covers 356 native bytes in the existing geometry unit.
The following NOP at `10049424` is alignment and receives no recovery credit.

The function writes the material stamp into the original first argument slot.
It reloads that slot after a positive coefficient loop.
The reverse flag remains a late BYTE read after `glBegin`.
Reverse indexing preserves the native 32-bit wrap before its signed test.
Forward loops reload the vertex count after the normal callback.

Textured loops read the vertex import for each call.
Untextured loops capture that import once after the positive count test.
All other GL calls retain their native import-read order.
The coefficient helper remains unchanged, with 368 native bytes and a two-word stack cleanup.
Its incoming EDX value is overwritten before use.
The helper receives no new function credit.

Five instruction streams match an independent scalar model for 3,258 returns and 860 selected partial paths each.
All 131 native, 313 Debug, and 165 Release instructions are entered.
The conservative private exclusion range extends 512 bytes below the entry stack pointer.
The observed maximum depths are 28 native bytes, 188 Debug bytes, and 40 Release bytes.

Eight private compiler attempts produced eight current C++ objects without failures or historical replacements.
Four PDB versions were hash-recorded before removal at four paths.
Four geometry siblings and all current environment and dispatch function maps remain unchanged.
No header, data owner, helper, source unit, or CMake rule was added.

The proof covers the void function contracts and selected public memory and callback order.
Physical tail calls, incidental return registers, floating-point state inside the helper, and complete GL backend behavior remain unproven.
No original or rebuilt target ran.

Evidence: `.local/graphics/ogl-material-polygon-readable-v1/evidence.json`.

# Effect polygon conversion

The complete effect polygon function at `10049430..10049819` now uses readable C++.
It covers 1,002 native bytes in the existing geometry unit.
The following NOP at `1004981A` is alignment and receives no recovery credit.

The function preserves the initial texture-unit snapshots and later capability reads.
It overwrites the original first argument slot with the material stamp, then the first coordinate pointer.
One path overwrites the sixth argument slot with a coordinate difference.
Only later loop iterations reload that slot.
The second coordinate callback uses a fresh target only after the first callback returns.
The final four pointer arguments remain late reads after `glEnd`.

The private color object is a real array of four 32-bit floats.
It contains three ones and the exact alpha bits from the original argument slot.
The standard four-byte copy and compiled SSE moves preserve signaling-NaN patterns without arithmetic or conversion.
The proof compares the sixteen input bytes and does not equate private pointer addresses.

Five instruction streams match an independent scalar model for 3,362 returns and 1,178 selected partial paths each.
All 339 native, 775 Debug, and 375 Release instructions are entered.
Debug contains 2,958 code bytes, two alignment bytes, and 44 bytes of compiler metadata.
Release contains 1,117 code bytes.
The private exclusion range conservatively extends 1,024 bytes below the entry stack pointer.
The observed maximum depths are 60 native bytes, 444 Debug bytes, and 80 Release bytes.

Eight first-pass private compiler attempts produced eight current objects without failures or historical replacements.
Four PDB versions were hash-recorded before removal at four paths.
Four geometry siblings and all environment and dispatch function maps remain unchanged.
No header, original data owner, helper, source unit, or CMake rule was added.
The compiler creates one immutable white constant per configuration, with no original-owner credit.

The 368-byte coefficient helper and 413-byte reflection helper remain genuine unchanged dependencies.
The coefficient helper still needs a renderer compiler path for extended x87 arithmetic before its C++ conversion.
Using ordinary MSVC double arithmetic would not preserve that precision.
The existing 814-byte multitexture function remains the real final delegate.
These dependencies receive no new recovery credit.

Normal cookie and stack-guard checks use their genuine runtime contracts.
Physical pointer identity, tail calls, incidental registers, helper floating-point state, and complete GL backend behavior remain unproven.
No original or rebuilt target ran.

Evidence: `.local/graphics/ogl-effect-material-polygon-readable-v1/evidence.json`.

## Bitmap pixel writers in readable C++

Nine complete native bodies now use readable C++ in the existing `bmp_pixels.cpp` unit.

| Address | Native bytes | Purpose |
| --- | --- | --- |
| `00446E70` | 31 | Copy four color bytes and return the destination pointer |
| `005D54C0` | 43 | Write a BGRA pixel |
| `005D54F0` | 71 | Write an RGB565 pixel |
| `005D5540` | 85 | Write an ARGB1555 pixel |
| `005D55A0` | 82 | Write an ARGB4444 pixel |
| `005D5600` | 27 | Write an alpha byte |
| `005D74E0` | 27 | Write an intensity byte |
| `005D7500` | 501 | Dispatch all seven bitmap formats |
| `005D7720` | 41 | Write an RGB pixel |

The bodies cover 908 native bytes. The dispatcher admits formats three through nine and retains the native invalid-format return.
Its four-byte private color remains uninitialized until the complete copy helper writes every byte.
The native and compiled dispatcher models use their respective complete helper bodies.
The copy preserves its short forward overlap behavior and reads both final bytes before either final store.

The copy helper always returns the destination pointer in EAX with four bytes of stack cleanup.
The existing header now declares that pointer result. The eight writers return void with 12 bytes of stack cleanup.
The first four compiler objects used the inherited void declaration; those objects and their complete input headers remain as history.
The final comparison checks the full pointer result, without extra recovery credit for the type correction.

The writers retain the exact public read and store widths, original argument slots, and unsigned address arithmetic.
BGRA reads its high color word after the first two byte stores. RGB reads the complete color word after its first store.
Those reads remain observable when pixel output overlaps the original color argument.
Each format retains its native order for stride, buffer, and coordinate reads.

Five instruction streams agree with the scalar model on 14,639 completed cases and 146 interrupted prefixes per stream.
Nine public-receiver fixtures inside the private stack region remain excluded, with no return or coverage credit.
Every executable instruction is entered: 295 native, 641 Debug, and 316 Release instructions.
One Debug NOP after the final return is unreachable padding. It receives no executable coverage credit.
The conservative private stack region is 512 bytes; observed depths are 40 native, 140 Debug, and 28 Release bytes.

Eight compiler attempts succeed: four current objects and four historical objects from the corrected pointer declaration.
Four observed PDB versions were hash-recorded before removal at two paths.
One existing source unit and one existing header changed. No storage owner, helper, or production file was added.
All 101 CMake property blocks remain unchanged. No target ran.

The native dispatch table contains 28 immutable bytes and receives no storage-owner credit.
The caller record retains 300 raw near references in 34 catalog regions, plus 23 unowned raw references.
These byte scans do not prove complete control flow or all hidden register consumers.
Physical private pointers, code aliases, fault contexts, and deeper caller behavior remain unproven.
The renderer coefficient and material-chain bodies still need genuine extended-precision compiler integration.

Evidence: `.local/graphics/bitmap-pixel-writers-readable-v1/evidence.json`.

## Extended x87 material coefficients

The complete coefficient helper at `10043200..1004336F` now uses readable C++.
It covers 368 native bytes. The next function's three bytes at `10043370` receive no recovery credit.

The shared `ogl_material_draw_extended.cpp` unit uses the existing Clang compiler with an 80-bit `long double`.
A compile-time check requires a 64-bit significand and the extended exponent range.
One custom CMake rule adds its generated object through the existing target pattern.
The rule keeps the existing configuration runtime flags and dependency-file policy.
The original 101 source-property blocks remain byte-identical; one generated-object block raises the count to 102.
The new source does not enter the normal MSVC source list.

The helper preserves every Float32 read, Float32 store, and raw DWORD copy in native order.
Raw control words keep their original bits until a later floating-point load interprets them.
Private 80-bit carriers force genuine floating-point transfers and preserve the ordered addition tree.
Each result subtracts its four-term extended sum from a late bound-field read.
The function keeps its existing fastcall receiver, void result, and eight-byte stack cleanup.
Its incoming EDX and two stack arguments remain unused.

Two static proofs pass for the native body, two native compiler baselines, and two current compiler outputs.
The symbolic proof uses arbitrary data in 138 input words at one valid receiver.
All five streams produce the same 56 public accesses, 28 stores, and ordered hardware-operation expressions.
Raw DWORD copies remain distinct from Float32 loads and quieting.
Only exact 80-bit round trips and reloads of already quieted, exact Float32 values are simplified.
These expressions retain the hardware operations and input bits; they do not replace data with an unknown.

The numeric proof completes 1,435 cases and 176 interrupted prefixes per stream.
It retains all IEEE32 input classes, exact Fraction arithmetic under masked PC64 rounding, and the selected sticky invalid flag.
Four initial public-object fixtures inside the private stack region remain excluded, with no return or coverage credit.
The arithmetic case `2^60 + 1 - 2^60` retains one in the extended intermediate; a Float64 intermediate loses it.
Every selected instruction is entered: 106 native instructions and 239 instructions in each current output.
The conservative private region is 1,024 bytes; observed depths are 60 native bytes and 576 compiled bytes.

Six private compiler attempts succeed on their first pass, with no historical or probe objects.
The new helper contains 1,243 compiled bytes in each configuration.
The four remaining geometry function maps and their private compiler constants stay unchanged.
Two PDB versions were hash-recorded before removal at two paths.
One existing unit, one shared new unit, and the CMake rule changed. No header, helper, or storage owner was added.

The floating-point reference context uses [Intel's NaN rules](https://cdrdv2-public.intel.com/874241/253665-090-sdm-vol-1.pdf).
The numeric tie convention also follows [QEMU's x87 implementation](https://qemu.googlesource.com/qemu/+/69562648f9c35382041d96dc267768cbcc008a41/fpu/softfloat-specialize.c.inc).
Those references supply instruction semantics, with no claim that a game or runtime component ran.

The proof covers masked PC64 completion and the selected public memory and invalid-flag observations.
The complete FP environment, other status flags, saved instruction/data pointers, unmasked faults, and physical private aliases remain unproven.
Five raw call sites in four native caller regions support the bounded caller audit.
No target, CMake configuration, project build, archive, or linker ran.
Full EXE/DLL integration and complete game replacement remain unfinished.

Evidence: `.local/graphics/ogl-material-coefficients-readable-v1/evidence.json`.

## Model frame flag in C++

The existing selection unit now implements `model_frame_enabled_00551880` in C++.
The native body at `0x00551880..0x00551885` reads one byte from `0x00BF6E04` and returns it in AL.
The C++ function keeps the byte result, calling convention, and volatile read.
The assembly caller now imports this function instead of defining a second body.

The retained text disassembly contains nineteen direct calls to this address.
Each caller first uses AL in a byte store or a byte test, after optional register pops.
The audit does not cover indirect calls or uses of the caller result after that first observation.
The Release compiler emits the same six instruction bytes, apart from the unresolved address relocation.
The Debug compiler zero-extends the byte into EAX. The public byte return contract does not define the upper bits.

Private Debug and Release C++ objects compile successfully. The remaining assembly also assembles with SafeSEH.
No component build, link, original executable, or original DLL ran.
The existing state view remains external. This change adds no recovered storage owner.
Evidence: `.local/graphics/model-frame-enabled-readable-v1/evidence.json`.

## Extended lateral selection in C++

The lateral selector at `0x00551920..0x0055194A` now uses a C++ switch in the existing extended graphics unit.
The function keeps its public symbol and returns one extended value in ST0.
Indices zero, one, and two select the native Float32 views at `0x00BF6D84`, `0x00BF6D9C`, and `0x00BF6DB4`.
All other unsigned indices select `0x00BF6DBC`.
Each branch performs one volatile Float32 read with the same native FLD operation.

Private Debug and Release compiler objects pass a static instruction and relocation check.
The four branch partitions cover every unsigned 32-bit index and arbitrary bits in the four external Float32 values.
The compiler uses a private address table for the first three indices. Its three relocations select the expected native views.
All instructions for the existing material coefficient function remain unchanged in both configurations.
The remaining selection assembly assembles with SafeSEH and imports the C++ selector.
The existing dependency file tracks the added header. No CMake change is necessary.

Five native direct calls first use ST0 through a Float32 store or multiplication.
Indirect callers, private stack aliases, the complete floating-point environment, and unmasked fault timing remain unproven.
The suspension and steering functions retain assembly. This change adds no recovered storage owner.
No component build, link, original executable, or original DLL ran.
Evidence: `.local/graphics/model-selection-extended-readable-v1/evidence.json`.

## Material reference deletion in C++

The existing material resource unit now implements `delete_ogl_material_reference_1002de60` without inline assembly.
The native body covers fifty-seven bytes at `0x1002DE60..0x1002DE98` in `rend_ogl.dll`.
The function reads the list identifier before it publishes the native reference table.
Then it deletes the OpenGL list, clears the identifier, and destroys the named base.
It reads the original caller flag byte after base destruction and frees the object when bit zero is set.
The function returns the original receiver and removes one stack argument.

Private Debug and Release objects compile successfully.
A focused instruction evaluator compares both compiler outputs with the native instructions in 1,536 cases.
The cases cover all 256 flag bytes, three list identifiers, and unchanged or adversarial callback mutations.
The callbacks can change the object and caller flag between calls.
All streams produce the same public reads, writes, call arguments, returned receiver, preserved registers, and stack cleanup.
Debug compiler checks follow their successful stack-balance path in this comparison.

Native entries at `0x100667C8`, `0x100667DC`, and `0x100667F0` point to the same destructor.
The OpenGL import at `0x10065200` identifies `glDeleteLists`.
The existing declarations, tables, and CMake rules remain unchanged.
Private stack aliases, API exceptions, compiler check failures, caller-saved registers, and EFLAGS remain unproven.
No component build, link, original executable, or original DLL ran.
Evidence: `.local/graphics/material-reference-delete-readable-v1/evidence.json`.

## Basic adapter deletion in C++

The basic adapter unit now implements `delete_ogl_basic_adapter_1000a7e0` without inline assembly.
The native body covers forty-seven bytes at `0x1000A7E0..0x1000A80E`.
The function keeps the secondary receiver and computes the allocation with unsigned 32-bit subtraction of four.
It passes a null receiver to base destruction when that allocation is zero.
After base destruction, it reads bit zero from the original caller flag byte.
It frees a nonzero allocation when that bit is set, then returns the allocation and removes one stack argument.

Private Debug and Release objects compile successfully.
A focused instruction evaluator compares both compiler outputs with the native instructions in 5,120 cases.
The cases cover all 256 flag bytes, ten receiver values, and unchanged or adversarial late flags.
Receiver values include zero, four, unsigned wrap boundaries, and the signed boundary.
All streams produce the same public flag read, call packets, allocation result, preserved registers, and stack cleanup.
Invalid receiver cases establish matching call packets only. They do not establish successful base destruction.

The native table entry at `0x10065784` points to this deleting method.
The existing declaration, tables, allocation helper, and CMake rules remain unchanged.
Private stack aliases, API exceptions, caller-saved registers, and EFLAGS remain unproven.
No component build, link, original executable, or original DLL ran.
Evidence: `.local/graphics/basic-adapter-delete-readable-v1/evidence.json`.

## Shader cache key copy in C++

The shader cache unit now implements `copy_ogl_shader_key_10023490` without inline assembly.
The native body covers thirty-three bytes at `0x10023490..0x100234B0`.
It captures the source address, copies thirty-two text bytes through the existing recovered `strncpy` provider, then reads the source payload.
It stores that payload at destination offset `0x20` and returns the destination.
The native cache insertion calls this function at `0x10023200`.

Private Debug and Release objects compile successfully.
A focused instruction evaluator compares both compiler outputs with the native instructions in 108 cases.
The cases cover nine source/destination offsets, six payload words, and unchanged or adversarial callback mutations.
The offsets include equality and overlap. The callback can change both payloads and the original source argument home.
All streams retain the captured source address and produce the same public reads, writes, copy packet, returned destination, and stack cleanup.
Callee-preserved registers also match. Debug compiler checks follow their successful stack-balance path.

The wrapper proof treats the shared `strncpy` provider as an external dependency.
It does not establish that provider's internal copy behavior or general overlap safety.
Private stack aliases, dependency exceptions, compiler check failures, caller-saved registers, and EFLAGS remain unproven.
The copy conversion changes no declarations or CMake rules.
No component build, link, original executable, or original DLL ran.
Evidence: `.local/graphics/shader-key-copy-readable-v1/evidence.json`.

## Shader cache key comparison in C++

The shader cache unit now implements `less_ogl_shader_key_100234f0` without inline assembly.
The native body covers thirty-nine bytes at `0x100234F0..0x10023516`.
Identical input pointers return one in AL without a text comparison. The upper twenty-four bits come from the right pointer.
Distinct pointers use the existing recovered text comparator with a length of thirty-two.
AL becomes one for a negative signed comparison result, or zero otherwise. The upper twenty-four result bits remain unchanged.
The C++ function preserves the complete DWORD return and captures the right pointer before either branch.

Private Debug and Release objects compile successfully.
A focused instruction evaluator compares both compiler outputs with native instructions in 13,824 cases.
The cases cover every low-byte value across six upper-bit classes, equal pointers, distinct pointers, and both comparison signs.
Additional cases change the original right argument home during the text comparison.
All streams produce the same complete EAX result, public argument read, comparison packet, preserved registers, and stack cleanup.
Debug compiler checks follow their successful stack-balance path.

The native cache insertion calls this function at `0x1002321D` and tests AL at `0x10023222`.
The shared text comparator remains an external dependency in this wrapper proof.
Private stack aliases, dependency exceptions, compiler check failures, other caller-saved registers, and EFLAGS remain unproven.
The comparison conversion changes no key copy, declarations, or CMake rules.
No component build, link, original executable, or original DLL ran.
Evidence: `.local/graphics/shader-key-compare-readable-v1/evidence.json`.

## Convex region deletion in C++

The convex region unit now implements `delete_ogl_convex_region_10015ab0` without inline assembly.
The native body covers fifty-eight bytes at `0x10015AB0..0x10015AE9`.
It publishes the secondary table at the receiver, then the primary table at receiver minus four.
It retains unsigned address wrap, the base receiver translation, the late caller flag read, and the conditional free.
The function returns the allocation and removes one stack argument.
The private volatile allocation snapshot keeps the native zero-allocation guard after both table stores.

Private Debug and Release objects compile successfully.
A focused instruction evaluator compares both compiler outputs with native instructions in 5,120 cases.
The cases cover all 256 flag bytes, ten receiver values, and unchanged or adversarial late flags.
Receiver values include zero, four, unsigned wrap boundaries, and the signed boundary.
All streams produce the same public table writes, flag read, call packets, allocation result, preserved registers, and stack cleanup.
Invalid receiver cases compare abstract writes and call packets only. They do not establish successful memory access or base destruction.

Fresh binary bytes and the native table entry at `0x10065F20` establish this function boundary.
The initial full decompiler export contains no separate body at this address.
Existing creation, setters, tables, declarations, and CMake rules remain unchanged.
Private stack aliases, API exceptions, caller-saved registers, and EFLAGS remain unproven.
No component build, link, original executable, or original DLL ran.
Evidence: `.local/graphics/convex-region-delete-readable-v1/evidence.json`.

## Shader cache insertion in C++

The shader cache unit now implements `insert_ogl_shader_cache_100231c0` without inline assembly.
The native body covers 568 bytes at `0x100231C0..0x100233F7`.
It allocates a fifty-two-byte node, initializes its header, and copies its thirty-six-byte key through the existing helper.
The first root read follows the key copy. Each comparison reloads the original public key argument.
The function links the node, performs the native color changes and rotations, clears the root color, and increments the count.
It reloads the output argument before publication and returns that output pointer. Allocation failure publishes the native sentinel.

The C++ implementation reuses the existing material cache structure and retains the native field read and write order.
Private Debug and Release objects compile successfully.
A focused instruction evaluator compares both outputs with native instructions in 2,072 cases.
The cases include all four-key permutations, sorted and reversed sequences, deeper random trees, callback argument changes, output aliases, and allocation failures.
An independent check verifies tree ordering, parent links, node counts, root color, red-child rules, and equal black heights after normal insertions.
All streams produce the same public access and call traces, public final memory, output pointer, preserved registers, and stack cleanup.

The cases exercise 193 of 196 native instructions.
Two alternate inner-rotation stores and their associated jump remain outside case coverage. Direct static checks retain the corresponding source branches and compiler stores.
The cases exclude malformed graphs, private stack aliases, exceptions, other caller-saved registers, and EFLAGS.
The five helper providers remain explicit dependencies in this proof.
Current compiler instruction bytes and relocations for the earlier key copy and comparison remain unchanged in both configurations.
The existing unit now contains only C++. No new source file, header change, or CMake change is necessary.

No component build, link, original executable, or original DLL ran.
Evidence: `.local/graphics/shader-cache-insert-readable-v1/evidence.json`.


## Model blend and offsets in readable C++

Main `00565770..005657D8` and `00565C30..00565CBB` now use the existing graphics extended-precision unit.
These two existing C++ functions contained assembly blocks.
The complete native spans total 245 bytes.
This work completes those functions without adding bodies, headers, units, helpers, or owners.

The blend function loads the value before its flag branch.
It stores Float32 bits, then compares the retained extended value with the late memory operand.
A true ordered x87 comparison retains NaN invalid behavior.
Its tail publishes the captured pointer to the original argument home before restoring the frame and jumping to the offsets function.
The lower clamp returns without that publication.

The offsets function calls the genuine configuration provider.
Two default stores occur before the configuration value load.
The negative branch retains both writes to the same destination.
All public reads, writes, widths, and original argument-home aliases remain observable.
No readonly or mutable public read is removed from the model.

Native and current instruction graphs match an ordered scalar ledger for 2,258 completed cases and four entered low-address prefixes per stream.
Five decoded streams cover every selected instruction, including the real configuration provider.
Two control-word overlaps are excluded.
The selected private union covers 64 bytes below entry and the complete four-byte return word.
All caller storage above that return word remains public.

The rational operators cover three x87 precision controls and four rounding modes.
Cases include signed zero, subnormals, infinities, NaNs, and retained values that round at the public Float32 store.
Canonical extended spills preserve the value without further rounding.
The scalar ledger shares those exact rational operators with the instruction evaluator.
It is not an independent hardware floating-point oracle.

The proof requires mapped storage, masked exceptions, no pending unmasked exception, and one available x87 stack slot.
Other floating-point status, metadata, trap timing, physical private addresses, and asynchronous observations remain outside this proof.
Listed real caller definitions close meaningful return observations.
Wider hidden register observations and final flags remain bounded frontiers.
No call or return is treated as a register definition.

Private compilation made 27 attempts with 26 successes and one failure before object generation.
The packet retains 16 current C++ objects, two current assembler objects, and eight historical C++ objects.
Five remaining state functions and both earlier extended-precision functions retain their code and relocations.
One sibling gains only five unreachable alignment bytes after its return.
All 103 CMake property blocks and the current compiler rules are bound.

PDB cleanup removed eight versions from six paths.
Two removed versions have saved hashes.
Six hashes were calculated in memory but lost when ledger serialization failed after deletion.
The packet records that evidence gap without replacement hashes or compiler reruns.
No original or recovered function, component build, archive, link, or executable ran.
Evidence: `.local/graphics/model-render-blend-offsets-readable-v1/evidence.json`.
