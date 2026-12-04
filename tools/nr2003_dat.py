#!/usr/bin/env python3
"""NR2003 (.dat) archive reader, writer, verifier, and CLI tool.

Binary format recovered via static analysis of NR2003 rts.dll:
  - Archive parser:  rts.dll 0x1000A030 (RtsArchiveManagerOpaque::parse_1000a030)
  - Entry open:      rts.dll 0x10008DF0 (RtsArchiveFileOpaque::open_entry_10008df0)
  - Decompressor:    rts.dll 0x10016020 (rts_explode_10016020, PKWARE DCL explode)
  - Compressor:      rts.dll 0x100031A0 (rts_file_write_compressed_100031a0, PKWARE DCL implode)
  - DCL tables:      rts.dll 0x1002C148..0x1002C517

Format summary:
  Version 2 (all NR2003 stock .dat archives, raw_count <= 0):
    Header (10 bytes, little-endian):
      int16   raw_count     (-entry_count, <= 0)
      uint32  table_bytes   (byte size of directory table)
      uint32  extra_header  (0 in all stock NR2003 archives)
    Directory table (table_bytes bytes, count = -raw_count entries):
      uint8   flags0             (5 in all stock NR2003 archives)
      uint8   flags1             (flags1 & 7: 0 = stored, 2 = PKWARE DCL)
      uint32  uncompressed_size
      uint32  compressed_size    (equals uncompressed_size when stored)
      uint32  data_offset        (absolute offset from start of .dat file)
      uint8   name_len
      char    name[name_len]     (ASCII filename)
      uint8   nul                (0x00 terminator; total stride = name_len + 16)
    Data region:
      Contiguous entry payloads starting at 10 + table_bytes.

  Version 1 (legacy fixed-name format supported by rts.dll, raw_count > 0):
    Header (2 bytes, little-endian):
      int16   raw_count     (entry_count, > 0)
    Directory table (raw_count * 27 bytes):
      uint8   flags0
      uint8   flags1
      uint32  uncompressed_size
      uint32  compressed_size
      char    name[13]      (NUL-terminated, max 12 chars)
      uint32  data_offset   (absolute offset from start of .dat file)

Filename lookup in rts.dll is case-insensitive (ASCII lowercased).
Pure Python standard library only; zero external dependencies.
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass
import fnmatch
import os
from pathlib import Path
import struct
import sys
import tempfile
from typing import Dict, Iterable, Iterator, List, Optional, Sequence, Tuple, Union


# ---------------------------------------------------------------------------
# Constants
# ---------------------------------------------------------------------------

FLAG_STORED = 0
FLAG_COMPRESSED = 2
DEFAULT_FLAGS0 = 5

V1_ENTRY_SIZE = 27
V2_HEADER_SIZE = 10

# PKWARE DCL Huffman tables extracted from rts.dll (0x1002C148..0x1002C517)
_DIST_BITS: Tuple[int, ...] = (
    2, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
)
_DIST_CODES: Tuple[int, ...] = (
    3, 13, 5, 25, 9, 17, 1, 62, 30, 46, 14, 54, 22, 38, 6, 58,
    26, 42, 10, 50, 18, 34, 66, 2, 124, 60, 92, 28, 108, 44, 76, 12,
    116, 52, 84, 20, 100, 36, 68, 4, 120, 56, 88, 24, 104, 40, 72, 8,
    240, 112, 176, 48, 208, 80, 144, 16, 224, 96, 160, 32, 192, 64, 128, 0,
)
_LEN_EXTRA: Tuple[int, ...] = (
    0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8,
)
_LEN_BASE: Tuple[int, ...] = (
    0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 14, 22, 38, 70, 134, 262,
)
_LEN_BITS: Tuple[int, ...] = (
    3, 2, 3, 3, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 7, 7,
)
_LEN_CODES: Tuple[int, ...] = (
    5, 3, 1, 6, 10, 2, 12, 20, 4, 24, 8, 48, 16, 32, 64, 0,
)
_LIT_BITS: Tuple[int, ...] = (
    11, 12, 12, 12, 12, 12, 12, 12, 12, 8, 7, 12, 12, 7, 12, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 12, 12, 12, 12, 12,
    4, 10, 8, 12, 10, 12, 10, 8, 7, 7, 8, 9, 7, 6, 7, 8,
    7, 6, 7, 7, 7, 7, 8, 7, 7, 8, 8, 12, 11, 7, 9, 11,
    12, 6, 7, 6, 6, 5, 7, 8, 8, 6, 11, 9, 6, 7, 6, 6,
    7, 11, 6, 6, 6, 7, 9, 8, 9, 9, 11, 8, 11, 9, 12, 8,
    12, 5, 6, 6, 6, 5, 6, 6, 6, 5, 11, 7, 5, 6, 5, 5,
    6, 10, 5, 5, 5, 5, 8, 7, 8, 8, 10, 11, 11, 12, 12, 12,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    13, 12, 13, 13, 13, 12, 13, 13, 13, 12, 13, 13, 13, 13, 12, 13,
    13, 13, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
)
_LIT_CODES: Tuple[int, ...] = (
    1168, 4064, 2016, 3040, 992, 3552, 1504, 2528,
    480, 184, 98, 3808, 1760, 34, 2784, 736,
    3296, 1248, 2272, 224, 3936, 1888, 2912, 864,
    3424, 1376, 4672, 2400, 352, 3680, 1632, 2656,
    15, 592, 56, 608, 80, 3168, 912, 216,
    66, 2, 88, 432, 124, 41, 60, 152,
    92, 9, 28, 108, 44, 76, 24, 12,
    116, 232, 104, 1120, 144, 52, 176, 1808,
    2144, 49, 84, 17, 33, 23, 20, 168,
    40, 1, 784, 304, 62, 100, 30, 46,
    36, 1296, 14, 54, 22, 68, 48, 200,
    464, 208, 272, 72, 1552, 336, 96, 136,
    4000, 7, 38, 6, 58, 27, 26, 42,
    10, 11, 528, 4, 19, 50, 3, 29,
    18, 400, 13, 21, 5, 25, 8, 120,
    240, 112, 656, 1040, 16, 1952, 2976, 928,
    576, 7232, 3136, 5184, 1088, 6208, 2112, 4160,
    64, 8064, 3968, 6016, 1920, 7040, 2944, 4992,
    896, 7552, 3456, 5504, 1408, 6528, 2432, 4480,
    384, 7808, 3712, 5760, 1664, 6784, 2688, 4736,
    640, 7296, 3200, 5248, 1152, 6272, 2176, 4224,
    128, 7936, 3840, 5888, 1792, 6912, 2816, 4864,
    3488, 1440, 2464, 416, 3744, 1696, 2720, 672,
    3232, 1184, 2208, 160, 3872, 1824, 2848, 800,
    3360, 1312, 2336, 288, 3616, 1568, 2592, 544,
    3104, 1056, 2080, 32, 4032, 1984, 3008, 960,
    3520, 1472, 2496, 448, 3776, 1728, 2752, 704,
    3264, 1216, 2240, 192, 3904, 1856, 2880, 832,
    768, 3392, 7424, 3328, 5376, 1344, 1280, 6400,
    2304, 2368, 4352, 256, 7680, 3584, 320, 5632,
    1536, 6656, 3648, 1600, 2624, 2560, 4608, 512,
    7168, 3072, 5120, 1024, 6144, 2048, 4096, 0,
)


def _build_lookup_table(bits: Sequence[int], codes: Sequence[int]) -> bytes:
    """Build a 256-entry LSB-first lookup table matching rts_explode_lookup_10016560."""
    table = bytearray(256)
    for idx in range(len(bits) - 1, -1, -1):
        stride = 1 << bits[idx]
        val = codes[idx]
        while val < 256:
            table[val] = idx
            val += stride
    return bytes(table)


def _build_ascii_literal_tables() -> Tuple[bytes, bytes, bytes, bytes, bytes]:
    """Build the split ASCII literal decode tables matching rts_explode_literals_100165a0."""
    lit_bits = bytearray(_LIT_BITS)
    tbl_main = bytearray(256)
    tbl_s4 = bytearray(256)
    tbl_s6 = bytearray(128)
    tbl_s8 = bytearray(256)
    for idx in range(255, -1, -1):
        code = _LIT_CODES[idx]
        b = lit_bits[idx]
        if b <= 8:
            val = code
            target = tbl_main
            limit = 256
        elif code & 0xFF:
            tbl_main[code & 0xFF] = 0xFF
            if code & 0x3F:
                b -= 4
                lit_bits[idx] = b
                val = code >> 4
                target = tbl_s4
                limit = 256
            else:
                b -= 6
                lit_bits[idx] = b
                val = code >> 6
                target = tbl_s6
                limit = 128
        else:
            b -= 8
            lit_bits[idx] = b
            val = code >> 8
            target = tbl_s8
            limit = 256
        stride = 1 << b
        while val < limit:
            target[val] = idx
            val += stride
    return bytes(lit_bits), bytes(tbl_main), bytes(tbl_s4), bytes(tbl_s6), bytes(tbl_s8)


_DIST_LOOKUP = _build_lookup_table(_DIST_BITS, _DIST_CODES)
_LEN_LOOKUP = _build_lookup_table(_LEN_BITS, _LEN_CODES)
_ASCII_LIT_BITS, _ASCII_MAIN, _ASCII_S4, _ASCII_S6, _ASCII_S8 = _build_ascii_literal_tables()

# Precompute length encoding table for copy_len in 2..518 (raw_len = copy_len - 2 in 0..516)
_ENC_LEN_CODE: List[int] = [0] * 519
_ENC_LEN_BITS: List[int] = [0] * 519
for _copy_len in range(2, 519):
    _raw = _copy_len - 2
    for _idx in range(15, -1, -1):
        if _raw >= _LEN_BASE[_idx]:
            _extra = _raw - _LEN_BASE[_idx]
            _ebits = _LEN_EXTRA[_idx]
            # Full token: bit 1 (length flag) + len huffman code + extra bits
            _code = 1 | (_LEN_CODES[_idx] << 1) | (_extra << (1 + _LEN_BITS[_idx]))
            _ENC_LEN_CODE[_copy_len] = _code
            _ENC_LEN_BITS[_copy_len] = 1 + _LEN_BITS[_idx] + _ebits
            break

# EOS token: bit 1 + LEN_CODES[15] (7 bits, value 0) + 0xFF (8 bits)
_EOS_CODE = 1 | (_LEN_CODES[15] << 1) | (0xFF << (1 + _LEN_BITS[15]))
_EOS_BITS = 1 + _LEN_BITS[15] + 8


# ---------------------------------------------------------------------------
# Exceptions
# ---------------------------------------------------------------------------

class DatError(Exception):
    """Raised when a .dat archive or PKWARE DCL stream is malformed."""


# ---------------------------------------------------------------------------
# PKWARE DCL Decompression (explode) & Compression (implode)
# ---------------------------------------------------------------------------

def dcl_explode(data: bytes, expected_size: Optional[int] = None) -> bytes:
    """Decompress a PKWARE DCL stream (matches rts.dll rts_explode_10016020)."""
    n = len(data)
    if n < 4:
        raise DatError(f"DCL stream too short ({n} bytes)")

    mode = data[0]
    dict_bits = data[1]
    if mode not in (0, 1):
        raise DatError(f"Unsupported DCL literal mode: {mode}")
    if dict_bits not in (4, 5, 6):
        raise DatError(f"Unsupported DCL dictionary size bits: {dict_bits}")

    dict_mask = (1 << dict_bits) - 1
    out = bytearray()
    pos = 2
    bitbuf = 0
    nbits = 0

    # Local bindings for inner-loop speed
    len_lookup = _LEN_LOOKUP
    len_bits = _LEN_BITS
    len_extra = _LEN_EXTRA
    len_base = _LEN_BASE
    dist_lookup = _DIST_LOOKUP
    dist_bits_tbl = _DIST_BITS
    ascii_lit_bits = _ASCII_LIT_BITS
    ascii_main = _ASCII_MAIN
    ascii_s4 = _ASCII_S4
    ascii_s6 = _ASCII_S6
    ascii_s8 = _ASCII_S8

    while True:
        while nbits < 24 and pos < n:
            bitbuf |= data[pos] << nbits
            nbits += 8
            pos += 1
        if nbits < 1:
            raise DatError("Unexpected end of DCL stream before EOS")

        is_match = bitbuf & 1
        bitbuf >>= 1
        nbits -= 1

        if not is_match:
            if mode == 0:
                if nbits < 8:
                    raise DatError("Unexpected end of DCL stream reading binary literal")
                out.append(bitbuf & 0xFF)
                bitbuf >>= 8
                nbits -= 8
            else:
                if nbits < 16 and pos < n:
                    while nbits < 24 and pos < n:
                        bitbuf |= data[pos] << nbits
                        nbits += 8
                        pos += 1
                low8 = bitbuf & 0xFF
                if low8:
                    val = ascii_main[low8]
                    if val == 0xFF:
                        if low8 & 0x3F:
                            if nbits < 4:
                                raise DatError("Unexpected end of DCL stream reading ASCII literal")
                            bitbuf >>= 4
                            nbits -= 4
                            val = ascii_s4[bitbuf & 0xFF]
                        else:
                            if nbits < 6:
                                raise DatError("Unexpected end of DCL stream reading ASCII literal")
                            bitbuf >>= 6
                            nbits -= 6
                            val = ascii_s6[bitbuf & 0x7F]
                else:
                    if nbits < 8:
                        raise DatError("Unexpected end of DCL stream reading ASCII literal")
                    bitbuf >>= 8
                    nbits -= 8
                    val = ascii_s8[bitbuf & 0xFF]
                cbits = ascii_lit_bits[val]
                if nbits < cbits:
                    raise DatError("Unexpected end of DCL stream consuming ASCII literal")
                bitbuf >>= cbits
                nbits -= cbits
                out.append(val)
        else:
            idx = len_lookup[bitbuf & 0xFF]
            lbits = len_bits[idx]
            if nbits < lbits:
                raise DatError("Unexpected end of DCL stream reading length code")
            bitbuf >>= lbits
            nbits -= lbits

            ebits = len_extra[idx]
            if ebits:
                if nbits < ebits:
                    while nbits < 24 and pos < n:
                        bitbuf |= data[pos] << nbits
                        nbits += 8
                        pos += 1
                    if nbits < ebits:
                        raise DatError("Unexpected end of DCL stream reading length extra bits")
                extra = bitbuf & ((1 << ebits) - 1)
                bitbuf >>= ebits
                nbits -= ebits
                raw_len = len_base[idx] + extra
            else:
                raw_len = idx

            if raw_len == 517:  # 0x205 -> EOS (token 0x305 in rts.dll)
                break

            copy_len = raw_len + 2

            while nbits < 16 and pos < n:
                bitbuf |= data[pos] << nbits
                nbits += 8
                pos += 1

            dist_hi = dist_lookup[bitbuf & 0xFF]
            dbits = dist_bits_tbl[dist_hi]
            if nbits < dbits:
                raise DatError("Unexpected end of DCL stream reading distance code")
            bitbuf >>= dbits
            nbits -= dbits

            if copy_len == 2:
                if nbits < 2:
                    raise DatError("Unexpected end of DCL stream reading 2-byte match distance")
                distance = ((dist_hi << 2) | (bitbuf & 3)) + 1
                bitbuf >>= 2
                nbits -= 2
            else:
                if nbits < dict_bits:
                    raise DatError("Unexpected end of DCL stream reading match distance")
                distance = ((dist_hi << dict_bits) | (bitbuf & dict_mask)) + 1
                bitbuf >>= dict_bits
                nbits -= dict_bits

            out_len = len(out)
            if distance > out_len:
                raise DatError(f"Invalid DCL back-reference distance {distance} > output size {out_len}")

            src_start = out_len - distance
            if distance >= copy_len:
                out.extend(out[src_start:src_start + copy_len])
            else:
                # Overlapping copy (RLE pattern)
                pattern = bytes(out[src_start:])
                reps, rem = divmod(copy_len, distance)
                out.extend(pattern * reps)
                if rem:
                    out.extend(pattern[:rem])

    if expected_size is not None and len(out) != expected_size:
        raise DatError(
            f"Decompressed size mismatch: got {len(out)} bytes, expected {expected_size}"
        )
    return bytes(out)


def dcl_implode(data: bytes, dict_bits: int = 6) -> bytes:
    """Compress bytes into a PKWARE DCL binary stream (mode=0, default 4096-byte window).

    Matches the stream format produced by rts.dll rts_file_write_compressed_100031a0
    and accepted by rts.dll rts_explode_10016020.
    """
    if dict_bits not in (4, 5, 6):
        raise ValueError(f"dict_bits must be 4, 5, or 6, got {dict_bits}")

    window_size = 64 << dict_bits  # 1024, 2048, or 4096
    dict_mask = (1 << dict_bits) - 1
    max_match = 518
    max_chain = 64

    n = len(data)
    out = bytearray((0, dict_bits))  # mode=0 (binary), dict_bits
    bitbuf = 0
    nbits = 0

    enc_len_code = _ENC_LEN_CODE
    enc_len_bits = _ENC_LEN_BITS
    dist_codes = _DIST_CODES
    dist_bits_tbl = _DIST_BITS

    # 3-byte hash chains + 2-byte last-position table for short matches (dist <= 256)
    head3: Dict[bytes, int] = {}
    prev = [-1] * n
    last2: Dict[bytes, int] = {}

    i = 0
    while i < n:
        best_len = 0
        best_dist = 0
        limit = min(max_match, n - i)

        if limit >= 3:
            key3 = data[i:i + 3]
            cand = head3.get(key3, -1)
            min_pos = i - window_size
            steps = 0
            while cand >= min_pos and cand >= 0 and steps < max_chain:
                if best_len < 3 or data[cand + best_len] == data[i + best_len]:
                    # Fast prefix check
                    m = 3
                    while m < limit and data[cand + m] == data[i + m]:
                        m += 1
                    if m > best_len:
                        best_len = m
                        best_dist = i - cand
                        if m == limit:
                            break
                cand = prev[cand]
                steps += 1

        if best_len < 3 and limit >= 2:
            key2 = data[i:i + 2]
            cand2 = last2.get(key2, -1)
            if cand2 >= 0 and (i - cand2) <= 256:
                best_len = 2
                best_dist = i - cand2

        if best_len >= 2:
            # Emit match length token
            bitbuf |= enc_len_code[best_len] << nbits
            nbits += enc_len_bits[best_len]
            # Emit distance
            d = best_dist - 1
            if best_len == 2:
                d_hi = d >> 2
                d_lo = d & 3
                bitbuf |= dist_codes[d_hi] << nbits
                nbits += dist_bits_tbl[d_hi]
                bitbuf |= d_lo << nbits
                nbits += 2
            else:
                d_hi = d >> dict_bits
                d_lo = d & dict_mask
                bitbuf |= dist_codes[d_hi] << nbits
                nbits += dist_bits_tbl[d_hi]
                bitbuf |= d_lo << nbits
                nbits += dict_bits

            while nbits >= 8:
                out.append(bitbuf & 0xFF)
                bitbuf >>= 8
                nbits -= 8

            # Update hash tables for all skipped positions
            end_pos = i + best_len
            for j in range(i, end_pos):
                if j + 3 <= n:
                    k3 = data[j:j + 3]
                    prev[j] = head3.get(k3, -1)
                    head3[k3] = j
                if j + 2 <= n:
                    last2[data[j:j + 2]] = j
            i = end_pos
        else:
            # Emit binary literal: bit 0 + 8-bit byte
            bitbuf |= (data[i] << 1) << nbits
            nbits += 9
            while nbits >= 8:
                out.append(bitbuf & 0xFF)
                bitbuf >>= 8
                nbits -= 8

            if i + 3 <= n:
                k3 = data[i:i + 3]
                prev[i] = head3.get(k3, -1)
                head3[k3] = i
            if i + 2 <= n:
                last2[data[i:i + 2]] = i
            i += 1

    # Emit EOS token
    bitbuf |= _EOS_CODE << nbits
    nbits += _EOS_BITS
    while nbits > 0:
        out.append(bitbuf & 0xFF)
        bitbuf >>= 8
        nbits -= 8

    # rts_explode_10016020 rejects streams with <= 4 bytes (received <= 4 -> error 3)
    while len(out) <= 4:
        out.append(0)

    return bytes(out)


# ---------------------------------------------------------------------------
# DAT Archive Data Model
# ---------------------------------------------------------------------------

@dataclass
class DatEntry:
    """Metadata for a single entry inside an NR2003 .dat archive."""
    name: str
    uncompressed_size: int
    compressed_size: int
    offset: int
    flags0: int = DEFAULT_FLAGS0
    flags1: int = FLAG_STORED

    @property
    def compression_method(self) -> int:
        return self.flags1 & 0x07

    @property
    def is_compressed(self) -> bool:
        return self.compression_method == FLAG_COMPRESSED

    @property
    def method_name(self) -> str:
        m = self.compression_method
        if m == FLAG_STORED:
            return "STORE"
        if m == FLAG_COMPRESSED:
            return "DCL"
        return f"UNK({m})"


@dataclass
class _EntryPayload:
    """Internal representation of an entry's backing data."""
    entry: DatEntry
    # Either (raw_bytes is not None) for in-memory/modified entries,
    # or raw_bytes is None and payload is read from archive's source bytes/file.
    raw_bytes: Optional[bytes] = None


class DatArchive:
    """Reader and writer for NR2003 (.dat) archive files.

    Usage:
        with DatArchive.open("layout.dat") as dat:
            names = dat.namelist()
            raw = dat.read_file("bestlaps.lyt")

        dat = DatArchive()
        dat.add_file("hello.txt", b"hello world", compress=True)
        dat.write("out.dat")
    """

    def __init__(self, *, version: int = 2, extra_header: int = 0) -> None:
        if version not in (1, 2):
            raise ValueError(f"Unsupported DAT version: {version}")
        self.version: int = version
        self.extra_header: int = extra_header
        self.source_path: Optional[Path] = None
        self._source_file = None
        self._source_bytes: Optional[bytes] = None
        self._file_size: int = 0
        self._table_end: int = 0
        self._items: List[_EntryPayload] = []
        self._index: Dict[str, int] = {}

    @classmethod
    def open(cls, path: Union[str, os.PathLike]) -> "DatArchive":
        """Open an existing .dat archive from disk."""
        p = Path(path)
        f = p.open("rb")
        try:
            archive = cls._parse_stream(f, file_size=p.stat().st_size)
            archive.source_path = p
            archive._source_file = f
            return archive
        except Exception:
            f.close()
            raise

    @classmethod
    def from_bytes(cls, data: bytes) -> "DatArchive":
        """Parse a .dat archive from an in-memory bytes buffer."""
        import io
        buf = io.BytesIO(data)
        archive = cls._parse_stream(buf, file_size=len(data))
        archive._source_bytes = data
        return archive

    @classmethod
    def _parse_stream(cls, stream, *, file_size: int) -> "DatArchive":
        stream.seek(0)
        head2 = stream.read(2)
        if len(head2) < 2:
            raise DatError("File too small to contain DAT header")
        (raw_count,) = struct.unpack("<h", head2)

        if raw_count > 0:
            # Version 1: fixed 27-byte entries
            count = raw_count
            table_bytes = count * V1_ENTRY_SIZE
            table = stream.read(table_bytes)
            if len(table) != table_bytes:
                raise DatError(
                    f"Truncated v1 directory table: got {len(table)} bytes, expected {table_bytes}"
                )
            archive = cls(version=1, extra_header=0)
            archive._file_size = file_size
            archive._table_end = 2 + table_bytes
            for i in range(count):
                base = i * V1_ENTRY_SIZE
                f0, f1, usz, csz = struct.unpack_from("<BBII", table, base)
                raw_name = table[base + 10:base + 23]
                nul_idx = raw_name.find(0)
                if nul_idx >= 0:
                    raw_name = raw_name[:nul_idx]
                name = raw_name.decode("ascii", errors="replace")
                (offset,) = struct.unpack_from("<I", table, base + 23)
                entry = DatEntry(
                    name=name,
                    uncompressed_size=usz,
                    compressed_size=csz,
                    offset=offset,
                    flags0=f0,
                    flags1=f1,
                )
                archive._append_loaded(entry)
            return archive

        # Version 2: raw_count <= 0, variable-length entries
        count = -raw_count
        head8 = stream.read(8)
        if len(head8) < 8:
            raise DatError("Truncated v2 DAT header")
        table_bytes, extra_header = struct.unpack("<II", head8)
        if count > 0 and table_bytes == 0:
            raise DatError("Invalid v2 DAT header: non-zero entry count with zero table_bytes")
        table = stream.read(table_bytes)
        if len(table) != table_bytes:
            raise DatError(
                f"Truncated v2 directory table: got {len(table)} bytes, expected {table_bytes}"
            )

        archive = cls(version=2, extra_header=extra_header)
        archive._file_size = file_size
        archive._table_end = V2_HEADER_SIZE + table_bytes

        cursor = 0
        for i in range(count):
            if cursor + 15 > table_bytes:
                raise DatError(f"Truncated v2 directory entry {i} at table offset {cursor}")
            f0, f1, usz, csz, offset, name_len = struct.unpack_from("<BBIIIB", table, cursor)
            stride = name_len + 16
            if cursor + stride > table_bytes:
                raise DatError(
                    f"Truncated v2 entry {i} name (len={name_len}) at table offset {cursor}"
                )
            name = table[cursor + 15:cursor + 15 + name_len].decode("ascii", errors="replace")
            entry = DatEntry(
                name=name,
                uncompressed_size=usz,
                compressed_size=csz,
                offset=offset,
                flags0=f0,
                flags1=f1,
            )
            archive._append_loaded(entry)
            cursor += stride

        return archive

    @staticmethod
    def _norm_key(name: str) -> str:
        return name.replace("/", "\\").lower()

    def _append_loaded(self, entry: DatEntry) -> None:
        key = self._norm_key(entry.name)
        if key not in self._index:
            self._index[key] = len(self._items)
        self._items.append(_EntryPayload(entry=entry, raw_bytes=None))

    def close(self) -> None:
        if self._source_file is not None:
            self._source_file.close()
            self._source_file = None

    def __enter__(self) -> "DatArchive":
        return self

    def __exit__(self, exc_type, exc, tb) -> None:
        self.close()

    @property
    def entries(self) -> List[DatEntry]:
        return [item.entry for item in self._items]

    def namelist(self) -> List[str]:
        return [item.entry.name for item in self._items]

    def __len__(self) -> int:
        return len(self._items)

    def __contains__(self, name: object) -> bool:
        if not isinstance(name, str):
            return False
        return self._norm_key(name) in self._index

    def __iter__(self) -> Iterator[DatEntry]:
        return (item.entry for item in self._items)

    def get_entry(self, name: str) -> DatEntry:
        idx = self._index.get(self._norm_key(name))
        if idx is None:
            raise KeyError(name)
        return self._items[idx].entry

    def _resolve_item(self, name_or_entry: Union[str, DatEntry]) -> _EntryPayload:
        if isinstance(name_or_entry, DatEntry):
            for item in self._items:
                if item.entry is name_or_entry:
                    return item
            idx = self._index.get(self._norm_key(name_or_entry.name))
            if idx is None:
                raise KeyError(name_or_entry.name)
            return self._items[idx]
        idx = self._index.get(self._norm_key(name_or_entry))
        if idx is None:
            raise KeyError(name_or_entry)
        return self._items[idx]

    def read_raw(self, name_or_entry: Union[str, DatEntry]) -> bytes:
        """Return the raw stored/compressed payload bytes for an entry."""
        item = self._resolve_item(name_or_entry)
        if item.raw_bytes is not None:
            return item.raw_bytes
        entry = item.entry
        size = entry.compressed_size if entry.is_compressed else entry.uncompressed_size
        if entry.offset + size > self._file_size:
            raise DatError(
                f"Entry {entry.name!r} out of bounds: offset={entry.offset}, "
                f"size={size}, archive_size={self._file_size}"
            )
        if self._source_bytes is not None:
            return self._source_bytes[entry.offset:entry.offset + size]
        if self._source_file is None:
            raise DatError("Archive backing file is closed")
        self._source_file.seek(entry.offset)
        raw = self._source_file.read(size)
        if len(raw) != size:
            raise DatError(
                f"Short read for {entry.name!r}: got {len(raw)} bytes, expected {size}"
            )
        return raw

    def read_file(self, name_or_entry: Union[str, DatEntry]) -> bytes:
        """Read and decompress (if needed) an entry's contents."""
        item = self._resolve_item(name_or_entry)
        entry = item.entry
        raw = self.read_raw(item.entry)
        method = entry.compression_method
        if method == FLAG_STORED:
            return raw
        if method == FLAG_COMPRESSED:
            return dcl_explode(raw, expected_size=entry.uncompressed_size)
        raise DatError(f"Unsupported compression flags1={entry.flags1} on entry {entry.name!r}")

    def add_file(
        self,
        name: str,
        data: bytes,
        *,
        compress: bool = True,
        flags0: int = DEFAULT_FLAGS0,
        replace: bool = False,
    ) -> DatEntry:
        """Add (or replace, if replace=True) an entry in the archive."""
        clean_name = name.strip()
        if not clean_name:
            raise ValueError("Entry name cannot be empty")
        name_bytes = clean_name.encode("ascii")
        if len(name_bytes) > 255:
            raise ValueError(f"Entry name exceeds 255 bytes: {clean_name!r}")

        key = self._norm_key(clean_name)
        existing_idx = self._index.get(key)
        if existing_idx is not None and not replace:
            raise FileExistsError(f"Entry already exists in archive: {clean_name!r}")

        if compress:
            payload = dcl_implode(data)
            flags1 = FLAG_COMPRESSED
            csz = len(payload)
        else:
            payload = bytes(data)
            flags1 = FLAG_STORED
            csz = len(payload)

        entry = DatEntry(
            name=clean_name,
            uncompressed_size=len(data),
            compressed_size=csz,
            offset=0,
            flags0=flags0,
            flags1=flags1,
        )
        new_item = _EntryPayload(entry=entry, raw_bytes=payload)
        if existing_idx is not None:
            self._items[existing_idx] = new_item
        else:
            self._index[key] = len(self._items)
            self._items.append(new_item)
        return entry

    def set_file(
        self,
        name: str,
        data: bytes,
        *,
        compress: Optional[bool] = None,
        flags0: Optional[int] = None,
    ) -> DatEntry:
        """Add or replace an entry. Preserves existing compression/flags0 on replace if omitted."""
        key = self._norm_key(name.strip())
        existing_idx = self._index.get(key)
        if existing_idx is not None:
            old = self._items[existing_idx].entry
            use_compress = old.is_compressed if compress is None else compress
            use_flags0 = old.flags0 if flags0 is None else flags0
        else:
            use_compress = True if compress is None else compress
            use_flags0 = DEFAULT_FLAGS0 if flags0 is None else flags0
        return self.add_file(
            name, data, compress=use_compress, flags0=use_flags0, replace=True
        )

    def remove_file(self, name: str) -> DatEntry:
        """Remove an entry by name (case-insensitive)."""
        key = self._norm_key(name)
        idx = self._index.get(key)
        if idx is None:
            raise KeyError(name)
        removed = self._items.pop(idx).entry
        self._index = {}
        for i, item in enumerate(self._items):
            k = self._norm_key(item.entry.name)
            if k not in self._index:
                self._index[k] = i
        return removed

    def to_bytes(self, *, version: Optional[int] = None) -> bytes:
        """Serialize the archive to a complete .dat byte stream."""
        ver = self.version if version is None else version
        if ver not in (1, 2):
            raise ValueError(f"Unsupported DAT version: {ver}")

        count = len(self._items)
        if count > 32767:
            raise DatError(f"Too many entries ({count}); NR2003 DAT int16 limit is 32767")

        # Materialize raw payloads before computing offsets
        payloads: List[bytes] = []
        for item in self._items:
            payloads.append(self.read_raw(item.entry))

        if ver == 1:
            table_bytes = count * V1_ENTRY_SIZE
            data_cursor = 2 + table_bytes
            out = bytearray()
            out.extend(struct.pack("<h", count))
            for item, raw in zip(self._items, payloads):
                entry = item.entry
                name_b = entry.name.encode("ascii")
                if len(name_b) > 12:
                    raise DatError(f"v1 DAT entry name exceeds 12 chars: {entry.name!r}")
                padded_name = name_b + b"\x00" * (13 - len(name_b))
                csz = len(raw)
                out.extend(
                    struct.pack(
                        "<BBII",
                        entry.flags0,
                        entry.flags1,
                        entry.uncompressed_size,
                        csz,
                    )
                )
                out.extend(padded_name)
                out.extend(struct.pack("<I", data_cursor))
                data_cursor += csz
            for raw in payloads:
                out.extend(raw)
            return bytes(out)

        # Version 2
        encoded_names = [item.entry.name.encode("ascii") for item in self._items]
        for nb in encoded_names:
            if len(nb) > 255:
                raise DatError(f"v2 DAT entry name exceeds 255 bytes: {nb!r}")
        table_bytes = sum(len(nb) + 16 for nb in encoded_names)
        data_cursor = V2_HEADER_SIZE + table_bytes

        out = bytearray()
        out.extend(struct.pack("<hII", -count, table_bytes, self.extra_header))
        for item, nb, raw in zip(self._items, encoded_names, payloads):
            entry = item.entry
            csz = len(raw)
            out.extend(
                struct.pack(
                    "<BBIIIB",
                    entry.flags0,
                    entry.flags1,
                    entry.uncompressed_size,
                    csz,
                    data_cursor,
                    len(nb),
                )
            )
            out.extend(nb)
            out.append(0)
            data_cursor += csz
        for raw in payloads:
            out.extend(raw)
        return bytes(out)

    def write(self, out_path: Union[str, os.PathLike], *, version: Optional[int] = None) -> None:
        """Write the archive to disk (safe atomic replace if overwriting source_path)."""
        target = Path(out_path)
        target.parent.mkdir(parents=True, exist_ok=True)
        blob = self.to_bytes(version=version)

        same_as_source = (
            self.source_path is not None
            and target.resolve() == self.source_path.resolve()
        )
        if same_as_source:
            fd, tmp_name = tempfile.mkstemp(prefix=".dat_tmp_", dir=str(target.parent))
            try:
                with os.fdopen(fd, "wb") as tf:
                    tf.write(blob)
                self.close()
                os.replace(tmp_name, target)
            except Exception:
                if os.path.exists(tmp_name):
                    os.unlink(tmp_name)
                raise
        else:
            target.write_bytes(blob)

    def verify(self, *, strict: bool = False) -> List[str]:
        """Validate header, entry table, bounds, flags, and full decompression of every entry.

        Returns a list of error messages (empty list means the archive is valid).
        When strict=True, duplicate case-insensitive names (which occur in stock
        NR2003 layout.dat) are also reported as errors.
        """
        errors: List[str] = []
        seen: Dict[str, str] = {}

        for i, item in enumerate(self._items):
            entry = item.entry
            low = self._norm_key(entry.name)
            if low in seen and strict:
                errors.append(
                    f"[{i}] Duplicate case-insensitive name: {entry.name!r} (conflicts with {seen[low]!r})"
                )
            if low not in seen:
                seen[low] = entry.name

            method = entry.compression_method
            if method not in (FLAG_STORED, FLAG_COMPRESSED):
                errors.append(f"[{i}] {entry.name}: unsupported flags1=0x{entry.flags1:02x}")
                continue

            if item.raw_bytes is None:
                payload_size = entry.compressed_size if entry.is_compressed else entry.uncompressed_size
                if entry.offset < self._table_end:
                    errors.append(
                        f"[{i}] {entry.name}: offset {entry.offset} overlaps header/table (end={self._table_end})"
                    )
                    continue
                if entry.offset + payload_size > self._file_size:
                    errors.append(
                        f"[{i}] {entry.name}: payload [{entry.offset}..{entry.offset + payload_size}] "
                        f"exceeds file size {self._file_size}"
                    )
                    continue

            try:
                data = self.read_file(entry)
                if len(data) != entry.uncompressed_size:
                    errors.append(
                        f"[{i}] {entry.name}: decoded size {len(data)} != header uncompressed_size {entry.uncompressed_size}"
                    )
            except Exception as exc:
                errors.append(f"[{i}] {entry.name}: decompression/read failed: {exc}")

        return errors


# ---------------------------------------------------------------------------
# Helpers for CLI
# ---------------------------------------------------------------------------

def _matches_patterns(name: str, patterns: Sequence[str]) -> bool:
    if not patterns:
        return True
    norm_name = name.replace("/", "\\").lower()
    return any(fnmatch.fnmatchcase(norm_name, pat.replace("/", "\\").lower()) for pat in patterns)


def _safe_extract_path(out_dir: Path, entry_name: str) -> Path:
    normalized = entry_name.replace("\\", "/")
    parts = [p for p in normalized.split("/") if p not in ("", ".")]
    if not parts or any(p == ".." for p in parts) or normalized.startswith("/"):
        raise DatError(f"Unsafe archive entry path: {entry_name!r}")
    target = (out_dir / Path(*parts)).resolve()
    root = out_dir.resolve()
    if root not in target.parents and target != root:
        raise DatError(f"Path traversal blocked for entry: {entry_name!r}")
    return target


# ---------------------------------------------------------------------------
# CLI Commands
# ---------------------------------------------------------------------------

def cmd_list(args: argparse.Namespace) -> int:
    with DatArchive.open(args.archive) as dat:
        matched = [e for e in dat.entries if _matches_patterns(e.name, args.patterns)]
        total_u = 0
        total_c = 0
        print(
            f"Archive: {args.archive} (v{dat.version}, {len(dat)} entries, "
            f"extra=0x{dat.extra_header:08x})"
        )
        print(f"{'Idx':>5}  {'Size':>10}  {'CompSize':>10}  {'Ratio':>6}  {'Offset':>10}  {'Flags':>7}  {'Meth':<5}  Name")
        print("-" * 82)
        for idx, e in enumerate(dat.entries):
            if not _matches_patterns(e.name, args.patterns):
                continue
            total_u += e.uncompressed_size
            total_c += e.compressed_size
            ratio = (
                f"{(e.compressed_size / e.uncompressed_size) * 100.0:5.1f}%"
                if e.uncompressed_size > 0
                else "  0.0%"
            )
            flags_str = f"{e.flags0:02x}/{e.flags1:02x}"
            print(
                f"{idx:5d}  {e.uncompressed_size:10d}  {e.compressed_size:10d}  "
                f"{ratio:>6}  {e.offset:10d}  {flags_str:>7}  {e.method_name:<5}  {e.name}"
            )
        print("-" * 82)
        print(f"Matched {len(matched)} / {len(dat)} entries | Uncompressed: {total_u:,} bytes | Stored: {total_c:,} bytes")
    return 0


def cmd_extract(args: argparse.Namespace) -> int:
    out_dir = Path(args.out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    count = 0
    total_bytes = 0
    with DatArchive.open(args.archive) as dat:
        for entry in dat.entries:
            if not _matches_patterns(entry.name, args.patterns):
                continue
            dest = _safe_extract_path(out_dir, entry.name)
            dest.parent.mkdir(parents=True, exist_ok=True)
            data = dat.read_file(entry)
            dest.write_bytes(data)
            count += 1
            total_bytes += len(data)
            if args.verbose:
                print(f"  extracted {entry.name} ({len(data):,} bytes)")
    print(f"Extracted {count} files ({total_bytes:,} bytes) to {out_dir}")
    return 0


def cmd_pack(args: argparse.Namespace) -> int:
    in_dir = Path(args.in_dir)
    if not in_dir.is_dir():
        print(f"Error: input directory does not exist: {in_dir}", file=sys.stderr)
        return 1

    compress = not args.store
    version = 1 if args.v1 else 2
    dat = DatArchive(version=version)

    files = sorted(p for p in in_dir.rglob("*") if p.is_file())
    for p in files:
        rel = "\\".join(p.relative_to(in_dir).parts)
        data = p.read_bytes()
        dat.add_file(rel, data, compress=compress)
        if args.verbose:
            e = dat.get_entry(rel)
            print(f"  packed {rel} ({e.uncompressed_size:,} -> {e.compressed_size:,} bytes, {e.method_name})")

    dat.write(args.out_dat, version=version)
    out_size = Path(args.out_dat).stat().st_size
    print(f"Packed {len(files)} files into {args.out_dat} ({out_size:,} bytes, v{version}, {'DCL' if compress else 'STORE'})")
    return 0


def cmd_add_or_replace(args: argparse.Namespace, *, replace: bool) -> int:
    if args.name and len(args.files) != 1:
        print("Error: --name can only be used with a single input file", file=sys.stderr)
        return 1

    out_path = args.output or args.archive
    compress_opt: Optional[bool]
    if args.compress:
        compress_opt = True
    elif args.store:
        compress_opt = False
    else:
        compress_opt = None if replace else True

    with DatArchive.open(args.archive) as dat:
        for file_arg in args.files:
            src = Path(file_arg)
            if not src.is_file():
                print(f"Error: input file not found: {src}", file=sys.stderr)
                return 1
            entry_name = args.name if args.name else src.name
            data = src.read_bytes()
            if replace:
                if entry_name not in dat and not args.upsert:
                    print(f"Error: entry {entry_name!r} not found in archive (use --upsert or 'add')", file=sys.stderr)
                    return 1
                e = dat.set_file(entry_name, data, compress=compress_opt)
                action = "replaced"
            else:
                e = dat.add_file(entry_name, data, compress=bool(compress_opt), replace=False)
                action = "added"
            print(f"  {action} {e.name} ({e.uncompressed_size:,} -> {e.compressed_size:,} bytes, {e.method_name})")
        dat.write(out_path)
    print(f"Wrote updated archive to {out_path}")
    return 0


def cmd_remove(args: argparse.Namespace) -> int:
    out_path = args.output or args.archive
    removed_names: List[str] = []
    with DatArchive.open(args.archive) as dat:
        to_remove = [e.name for e in dat.entries if _matches_patterns(e.name, args.patterns)]
        if not to_remove:
            print("Error: no matching entries found to remove", file=sys.stderr)
            return 1
        for name in to_remove:
            dat.remove_file(name)
            removed_names.append(name)
            print(f"  removed {name}")
        dat.write(out_path)
    print(f"Removed {len(removed_names)} entries and wrote {out_path}")
    return 0


def cmd_verify(args: argparse.Namespace) -> int:
    with DatArchive.open(args.archive) as dat:
        errors = dat.verify(strict=args.strict)
        if errors:
            print(f"FAILED: {args.archive} ({len(errors)} error(s)):", file=sys.stderr)
            for err in errors:
                print(f"  - {err}", file=sys.stderr)
            return 1
        total_u = sum(e.uncompressed_size for e in dat.entries)
        total_c = sum(e.compressed_size for e in dat.entries)
        comp_cnt = sum(1 for e in dat.entries if e.is_compressed)
        print(
            f"OK: {args.archive} (v{dat.version}, {len(dat)} entries: "
            f"{comp_cnt} DCL, {len(dat) - comp_cnt} STORE, "
            f"{total_u:,} uncompressed / {total_c:,} stored bytes)"
        )
    return 0


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="nr2003_dat.py",
        description="Read, list, extract, create, modify, and verify NR2003 .dat archive files.",
    )
    sub = parser.add_subparsers(dest="command", required=True)

    p_list = sub.add_parser("list", help="List entries in a .dat archive")
    p_list.add_argument("archive", help="Path to .dat archive")
    p_list.add_argument("patterns", nargs="*", help="Optional glob patterns (case-insensitive)")
    p_list.set_defaults(func=cmd_list)

    p_ext = sub.add_parser("extract", help="Extract entries from a .dat archive")
    p_ext.add_argument("archive", help="Path to .dat archive")
    p_ext.add_argument("out_dir", help="Destination directory")
    p_ext.add_argument("patterns", nargs="*", help="Optional glob patterns (case-insensitive)")
    p_ext.add_argument("-v", "--verbose", action="store_true", help="Print each extracted file")
    p_ext.set_defaults(func=cmd_extract)

    p_pack = sub.add_parser("pack", help="Pack a directory into a new .dat archive")
    p_pack.add_argument("in_dir", help="Input directory")
    p_pack.add_argument("out_dat", help="Output .dat path")
    mode_grp = p_pack.add_mutually_exclusive_group()
    mode_grp.add_argument("--compress", action="store_true", help="Compress entries with PKWARE DCL (default)")
    mode_grp.add_argument("--store", action="store_true", help="Store entries uncompressed")
    p_pack.add_argument("--v1", action="store_true", help="Write legacy v1 fixed-name DAT format")
    p_pack.add_argument("-v", "--verbose", action="store_true", help="Print each packed file")
    p_pack.set_defaults(func=cmd_pack)

    p_add = sub.add_parser("add", help="Add one or more files to a .dat archive")
    p_add.add_argument("archive", help="Path to .dat archive")
    p_add.add_argument("files", nargs="+", help="Files to add")
    p_add.add_argument("-o", "--output", help="Write updated archive to this path instead of in-place")
    p_add.add_argument("--name", help="Override archive entry name (single file only)")
    add_grp = p_add.add_mutually_exclusive_group()
    add_grp.add_argument("--compress", action="store_true", help="Compress added entries with PKWARE DCL (default)")
    add_grp.add_argument("--store", action="store_true", help="Store added entries uncompressed")
    p_add.set_defaults(func=lambda a: cmd_add_or_replace(a, replace=False))

    p_rep = sub.add_parser("replace", help="Replace one or more existing files in a .dat archive")
    p_rep.add_argument("archive", help="Path to .dat archive")
    p_rep.add_argument("files", nargs="+", help="Files to replace")
    p_rep.add_argument("-o", "--output", help="Write updated archive to this path instead of in-place")
    p_rep.add_argument("--name", help="Override archive entry name (single file only)")
    p_rep.add_argument("--upsert", action="store_true", help="Add entry if it does not already exist")
    rep_grp = p_rep.add_mutually_exclusive_group()
    rep_grp.add_argument("--compress", action="store_true", help="Compress replaced entries with PKWARE DCL")
    rep_grp.add_argument("--store", action="store_true", help="Store replaced entries uncompressed")
    p_rep.set_defaults(func=lambda a: cmd_add_or_replace(a, replace=True))

    p_rem = sub.add_parser("remove", help="Remove entries matching names or glob patterns")
    p_rem.add_argument("archive", help="Path to .dat archive")
    p_rem.add_argument("patterns", nargs="+", help="Entry names or glob patterns (case-insensitive)")
    p_rem.add_argument("-o", "--output", help="Write updated archive to this path instead of in-place")
    p_rem.set_defaults(func=cmd_remove)

    p_ver = sub.add_parser("verify", help="Verify header, directory table, bounds, and decompression")
    p_ver.add_argument("archive", help="Path to .dat archive")
    p_ver.add_argument("--strict", action="store_true", help="Also fail on duplicate case-insensitive entry names")
    p_ver.set_defaults(func=cmd_verify)

    return parser


def main(argv: Optional[Sequence[str]] = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)
    try:
        return args.func(args)
    except (DatError, FileExistsError, KeyError, ValueError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
