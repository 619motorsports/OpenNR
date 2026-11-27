# Audio flag setters

The setters at `004548D0` and `004548E0` store the low byte of their stack arguments in separate global bytes.

The Release object matches both stock instruction sequences.

Evidence is `.local/core/audio-flag-setters-004548d0-evidence.txt`.

## Volume setter

`set_audio_volume_004f37c0` compares its input with the track bounds. It stores zero below `track_zero_006ea454`, one above `track_one_006e97d8`, or the input bits otherwise.

The x87 unit performs the stock comparisons and sets their status bits. The C++ body handles the status tests, branches, and stores. Two x87 comparisons remain in inline assembly because plain C++ comparisons use different instructions in this build.

An unordered comparison reaches the input-copy path. The Release object keeps both x87 compare sequences and the status masks. It does not match the stock bytes exactly.

Evidence is `.local/core/audio-volume-setter-004f37c0-evidence.txt`.
