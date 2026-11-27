# Audio flag setters

The setters at `004548D0` and `004548E0` store the low byte of their stack arguments in separate global bytes.

The Release object matches both stock instruction sequences.

Evidence is `.local/core/audio-flag-setters-004548d0-evidence.txt`.

## Flag bridges

`apply_audio_flag_004531f0` and `apply_audio_flag_00453200` forward their 32-bit arguments to the corresponding setters. Their C++ bodies compile to tail jumps.

Stock first copied each argument through EAX. The C++ tail jumps do not preserve that caller-saved register side effect. The resolved direct caller at `0x00443FC0` does not use EAX after these calls; indirect callers are not ruled out.

Evidence is `.local/core/audio-flag-bridges-004531f0-evidence.txt`.

## Volume setter

`set_audio_volume_004f37c0` compares its input with the track bounds. It stores zero below `track_zero_006ea454`, one above `track_one_006e97d8`, or the input bits otherwise.

The x87 unit performs the stock comparisons and sets their status bits. The C++ body handles the status tests, branches, and stores. Two x87 comparisons remain in inline assembly because plain C++ comparisons use different instructions in this build.

An unordered comparison reaches the input-copy path. The Release object keeps both x87 compare sequences and the status masks. It does not match the stock bytes exactly.

Evidence is `.local/core/audio-volume-setter-004f37c0-evidence.txt`.
