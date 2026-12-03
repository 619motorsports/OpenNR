#!/usr/bin/env python3
"""
NR2003 .lyt and .win Layout Tool (read, write, inspect, edit, roundtrip, view).

Pure Python standard library, zero external dependencies.
Supports standalone .lyt/.win files as well as reading directly from Papyrus .dat
archives using `archive.dat:entry.lyt` syntax (with built-in PKWARE DCL explode).

Binary formats recovered from static analysis of NR2003.exe (src/menus/):
  - .lyt (load_view_layout_0060de10, create_layout_resource_0060d680):
      16-byte header: <IIII (version=8, record_size=0x471, reserved0=0, reserved1=0)
      N * 0x471-byte (1137-byte) LayoutControl records, ending with a zero-name sentinel.
  - .win (initialize_view_object_006134b0):
      140-byte (0x8C) ViewObject window descriptor:
        0x00..0x20: char[33] name
        0x21..0x24: int32 x
        0x25..0x28: int32 y
        0x29..0x2C: uint32 width
        0x2D..0x30: uint32 height
        0x31..0x7A: reserved (74 bytes)
        0x7B:       uint8 header_flag
        0x7C..0x87: runtime/reserved (12 bytes)
        0x88..0x8B: uint32 max_control_id
"""

from __future__ import annotations

import argparse
import json
import os
import struct
import sys
from dataclasses import dataclass, field
from typing import Any, Dict, List, Optional, Tuple


# ---------------------------------------------------------------------------
# Constants & Widget Kind Metadata
# ---------------------------------------------------------------------------

LYT_HEADER_VERSION = 8
LYT_RECORD_SIZE = 0x471  # 1137 bytes
LYT_HEADER_SIZE = 16
WIN_FILE_SIZE = 0x8C     # 140 bytes

# (name, category, fill_hex, outline_hex)
WIDGET_KINDS: Dict[int, Tuple[str, str, str, str]] = {
    0:  ("Button",          "button",   "#2b5b84", "#66b2ff"),
    1:  ("LabelButton",     "button",   "#2b6b74", "#66d9ef"),
    2:  ("CompositeButton", "button",   "#3b5998", "#8ab4f8"),
    3:  ("ToggleButton",    "button",   "#4a5588", "#9fa8da"),
    4:  ("TextInput",       "input",    "#2e5c3e", "#69f0ae"),
    5:  ("TextLabel",       "label",    "#5c4d2e", "#ffd54f"),
    6:  ("Rectangle",       "rect",     "#424242", "#bdbdbd"),
    8:  ("MultilineText",   "label",    "#614a29", "#ffca28"),
    9:  ("Bitmap",          "bitmap",   "#3e2f5b", "#b388ff"),
    11: ("Viewport",        "viewport", "#1b4d4d", "#1de9b6"),
    12: ("Slider",          "slider",   "#6d3b2b", "#ff8a65"),
    13: ("RepeatButton",    "slider",   "#7a442e", "#ffab91"),
    14: ("SliderGroup",     "group",    "#543326", "#ff7043"),
    15: ("ScrollGroup",     "group",    "#264754", "#4fc3f7"),
    16: ("ListBox",         "table",    "#1f4e5f", "#4dd0e1"),
    17: ("Dropdown",        "dropdown", "#5c2e5c", "#ea80fc"),
    18: ("RadioGroup",      "group",    "#4a2c54", "#ce93d8"),
    19: ("Table",           "table",    "#1c4a6b", "#40c4ff"),
    21: ("BitmapObserver",  "bitmap",   "#4a3569", "#d1c4e9"),
    22: ("Group",           "group",    "#37474f", "#90a4ae"),
    23: ("DecimalInput",    "input",    "#2e6347", "#a5d6a7"),
    25: ("BitmapAlt",       "bitmap",   "#453366", "#b39ddb"),
    26: ("TextEditor",      "input",    "#265947", "#80cbc4"),
}

GROUP_KINDS = {14, 15, 17, 18, 22}

ANCHOR_MODES = {
    -1:  "none",
    100: "top_left",
    101: "top_right",
    102: "bottom_left",
    103: "bottom_right",
}


def kind_info(kind: int) -> Tuple[str, str, str, str]:
    return WIDGET_KINDS.get(kind, (f"Kind_{kind}", "other", "#444444", "#cccccc"))


# ---------------------------------------------------------------------------
# PKWARE DCL Explode & Papyrus .DAT Archive Reader
# ---------------------------------------------------------------------------

def pkware_explode(src: bytes) -> bytes:
    """Decompress PKWARE Data Compression Library (DCL) imploded stream (blast)."""
    pos = 0
    bitbuf = 0
    bitcnt = 0
    n = len(src)

    def bits(need: int) -> int:
        nonlocal pos, bitbuf, bitcnt
        val = bitbuf
        while bitcnt < need:
            if pos >= n:
                raise EOFError("Unexpected EOF in PKWARE DCL stream")
            val |= src[pos] << bitcnt
            pos += 1
            bitcnt += 8
        bitbuf = val >> need
        bitcnt -= need
        return val & ((1 << need) - 1)

    def build_huffman(rep: bytes) -> Tuple[List[int], List[int], int]:
        lengths: List[int] = []
        for b in rep:
            count = (b >> 4) + 1
            length = b & 0x0F
            lengths.extend([length] * count)
        maxbits = max(lengths)
        cnt = [0] * (maxbits + 1)
        for length in lengths:
            cnt[length] += 1
        offs = [0] * (maxbits + 1)
        for length in range(1, maxbits):
            offs[length + 1] = offs[length] + cnt[length]
        syms = [0] * len(lengths)
        for sym, length in enumerate(lengths):
            syms[offs[length]] = sym
            offs[length] += 1
        return cnt, syms, maxbits

    def decode(huff: Tuple[List[int], List[int], int]) -> int:
        cnt, syms, maxbits = huff
        code = 0
        first = 0
        index = 0
        for length in range(1, maxbits + 1):
            code |= bits(1) ^ 1
            c = cnt[length]
            if code - c < first:
                return syms[index + (code - first)]
            index += c
            first = (first + c) << 1
            code <<= 1
        raise ValueError("Invalid Huffman code in PKWARE DCL stream")

    litlen = bytes([
        11, 124, 8, 7, 28, 7, 188, 13, 76, 4, 10, 8, 12, 10, 12, 10, 8, 23, 8,
        9, 7, 6, 7, 8, 7, 6, 55, 8, 23, 24, 12, 11, 7, 9, 11, 12, 6, 7, 22, 5,
        7, 24, 6, 11, 9, 6, 7, 22, 7, 11, 38, 7, 9, 8, 25, 11, 8, 11, 9, 12,
        8, 12, 5, 38, 5, 38, 5, 11, 7, 5, 6, 21, 6, 10, 53, 8, 7, 24, 10, 27,
        44, 253, 253, 253, 252, 252, 252, 13, 12, 45, 12, 45, 12, 61, 12, 45,
        44, 173,
    ])
    lenlen = bytes([2, 35, 36, 53, 38, 23])
    distlen = bytes([2, 20, 53, 230, 247, 151, 248])
    base = (3, 2, 4, 5, 6, 7, 8, 9, 10, 12, 16, 24, 40, 72, 136, 264)
    extra = (0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8)

    litcode = build_huffman(litlen)
    lencode = build_huffman(lenlen)
    distcode = build_huffman(distlen)

    lit = bits(8)
    if lit > 1:
        raise ValueError(f"Invalid PKWARE literal mode: {lit}")
    dict_bits = bits(8)
    if dict_bits < 4 or dict_bits > 6:
        raise ValueError(f"Invalid PKWARE dictionary bits: {dict_bits}")

    out = bytearray()
    while True:
        if bits(1):
            sym = decode(lencode)
            length = base[sym] + bits(extra[sym])
            if length == 519:
                break
            eb = 2 if length == 2 else dict_bits
            dist = (decode(distcode) << eb) + bits(eb) + 1
            if dist > len(out):
                raise ValueError(f"Invalid PKWARE distance {dist} > {len(out)}")
            for _ in range(length):
                out.append(out[-dist])
        else:
            out.append(decode(litcode) if lit else bits(8))
    return bytes(out)


@dataclass
class DatEntry:
    name: str
    flags: int
    uncompressed_size: int
    compressed_size: int
    offset: int


class DatArchive:
    """Read-only parser for Papyrus NR2003 .dat archives."""

    def __init__(self, path: str) -> None:
        self.path = path
        with open(path, "rb") as f:
            self._data = f.read()
        if len(self._data) < 10:
            raise ValueError(f"File too small to be a .dat archive: {path}")
        neg_count = struct.unpack_from("<h", self._data, 0)[0]
        dir_size = struct.unpack_from("<I", self._data, 2)[0]
        self.entry_count = -neg_count if neg_count < 0 else neg_count
        self.dir_end = 10 + dir_size
        if self.dir_end > len(self._data):
            raise ValueError(f"Invalid .dat directory size {dir_size} in {path}")
        self.entries: List[DatEntry] = []
        self._by_name: Dict[str, DatEntry] = {}
        pos = 10
        while pos < self.dir_end:
            flags, uncomp, comp, off, nlen = struct.unpack_from("<HIIIB", self._data, pos)
            name = self._data[pos + 15 : pos + 15 + nlen].decode("ascii", errors="replace")
            entry = DatEntry(name=name, flags=flags, uncompressed_size=uncomp,
                             compressed_size=comp, offset=off)
            self.entries.append(entry)
            self._by_name[name.lower()] = entry
            pos += 16 + nlen

    def list_entries(self, extensions: Optional[Tuple[str, ...]] = None) -> List[DatEntry]:
        if not extensions:
            return list(self.entries)
        exts = tuple(e.lower() for e in extensions)
        return [e for e in self.entries if e.name.lower().endswith(exts)]

    def has_entry(self, name: str) -> bool:
        return name.lower() in self._by_name

    def read_entry(self, name: str) -> bytes:
        key = name.lower()
        if key not in self._by_name:
            raise KeyError(f"Entry {name!r} not found in {self.path}")
        entry = self._by_name[key]
        chunk = self._data[entry.offset : entry.offset + entry.compressed_size]
        if entry.flags & 0x0200:
            raw = pkware_explode(chunk)
        else:
            raw = chunk
        if len(raw) != entry.uncompressed_size:
            raise ValueError(
                f"Decompressed size mismatch for {entry.name}: "
                f"got {len(raw)}, expected {entry.uncompressed_size}"
            )
        return raw


def split_target_spec(spec: str) -> Tuple[Optional[str], str]:
    """
    Parse `archive.dat:entry.lyt` vs plain file path `foo.lyt`.
    Handles Windows drive letters like `H:\\OpenNR2003\\...\\layout.dat:mainmenu.lyt`.
    Returns (dat_path_or_None, file_or_entry_name).
    """
    idx = spec.rfind(":")
    if idx > 1:
        candidate_dat = spec[:idx]
        candidate_entry = spec[idx + 1 :]
        if candidate_dat.lower().endswith(".dat") and candidate_entry:
            return candidate_dat, candidate_entry
    return None, spec


def load_target_bytes(spec: str) -> Tuple[bytes, str, Optional[DatArchive]]:
    """Load raw bytes from a direct file or `archive.dat:entry` spec."""
    dat_path, name = split_target_spec(spec)
    if dat_path is not None:
        archive = DatArchive(dat_path)
        return archive.read_entry(name), name, archive
    with open(name, "rb") as f:
        return f.read(), os.path.basename(name), None


# ---------------------------------------------------------------------------
# String Packing / Unpacking Helpers
# ---------------------------------------------------------------------------

def _read_cstr(buf: bytes, offset: int, size: int) -> Tuple[str, Optional[str]]:
    """
    Read a NUL-terminated fixed-size ASCII string field.
    Returns (string, trailing_hex_or_None) where trailing_hex is only set if
    non-zero bytes exist after the first NUL (guaranteeing bit-exact roundtrip).
    """
    chunk = buf[offset : offset + size]
    nul = chunk.find(0)
    if nul == -1:
        return chunk.decode("latin1"), None
    text = chunk[:nul].decode("latin1")
    tail = chunk[nul + 1 :]
    if any(b != 0 for b in tail):
        return text, chunk.hex()
    return text, None


def _write_cstr(dst: bytearray, offset: int, size: int, text: str,
                raw_hex: Optional[str] = None) -> None:
    if raw_hex is not None:
        raw = bytes.fromhex(raw_hex)
        if len(raw) != size:
            raise ValueError(f"raw_hex length {len(raw)} != field size {size}")
        nul = raw.find(0)
        raw_text = (raw if nul == -1 else raw[:nul]).decode("latin1")
        if raw_text == text:
            dst[offset : offset + size] = raw
            return
    encoded = text.encode("latin1")[: size - 1]
    dst[offset : offset + size] = encoded + b"\x00" * (size - len(encoded))


def _decode_table_columns(chunk: bytes) -> List[Dict[str, int]]:
    """Decode packed 5-byte column definitions in kind 19 (Table) at 0x32F."""
    cols: List[Dict[str, int]] = []
    pos = 0
    while pos + 5 <= len(chunk):
        if chunk[pos : pos + 5] == b"\xff\xff\xff\xff\xff":
            break
        w_or_x, align, next_val = struct.unpack_from("<HBH", chunk, pos)
        if w_or_x == 0 and align == 0 and next_val == 0:
            break
        cols.append({"width": w_or_x, "align": align, "offset": next_val})
        pos += 5
    return cols


# ---------------------------------------------------------------------------
# .WIN Binary Format (140-byte ViewObject descriptor)
# ---------------------------------------------------------------------------

@dataclass
class WindowFile:
    name: str = ""
    x: int = 0
    y: int = 0
    width: int = 800
    height: int = 600
    header_flag: int = 0
    max_control_id: int = 0
    reserved_31_hex: Optional[str] = None
    reserved_7c_hex: Optional[str] = None
    name_raw_hex: Optional[str] = None

    @classmethod
    def from_bytes(cls, data: bytes) -> "WindowFile":
        if len(data) != WIN_FILE_SIZE:
            raise ValueError(f"Expected {WIN_FILE_SIZE}-byte .win file, got {len(data)}")
        name, name_raw = _read_cstr(data, 0x00, 0x21)
        x, y, width, height = struct.unpack_from("<iiII", data, 0x21)
        res31 = data[0x31:0x7B]
        header_flag = data[0x7B]
        res7c = data[0x7C:0x88]
        max_cid = struct.unpack_from("<I", data, 0x88)[0]
        return cls(
            name=name,
            x=x,
            y=y,
            width=width,
            height=height,
            header_flag=header_flag,
            max_control_id=max_cid,
            reserved_31_hex=res31.hex() if any(res31) else None,
            reserved_7c_hex=res7c.hex() if any(res7c) else None,
            name_raw_hex=name_raw,
        )

    def to_bytes(self) -> bytes:
        out = bytearray(WIN_FILE_SIZE)
        _write_cstr(out, 0x00, 0x21, self.name, self.name_raw_hex)
        struct.pack_into("<iiII", out, 0x21, self.x, self.y, self.width, self.height)
        if self.reserved_31_hex:
            b31 = bytes.fromhex(self.reserved_31_hex)
            if len(b31) != 0x4A:
                raise ValueError("reserved_31_hex must be 74 bytes")
            out[0x31:0x7B] = b31
        out[0x7B] = self.header_flag & 0xFF
        if self.reserved_7c_hex:
            b7c = bytes.fromhex(self.reserved_7c_hex)
            if len(b7c) != 0x0C:
                raise ValueError("reserved_7c_hex must be 12 bytes")
            out[0x7C:0x88] = b7c
        struct.pack_into("<I", out, 0x88, self.max_control_id)
        return bytes(out)

    def to_dict(self) -> Dict[str, Any]:
        d: Dict[str, Any] = {
            "format": "nr2003_win",
            "name": self.name,
            "rect": {"x": self.x, "y": self.y, "width": self.width, "height": self.height},
            "header_flag": self.header_flag,
            "max_control_id": self.max_control_id,
        }
        if self.reserved_31_hex:
            d["reserved_31_hex"] = self.reserved_31_hex
        if self.reserved_7c_hex:
            d["reserved_7c_hex"] = self.reserved_7c_hex
        if self.name_raw_hex:
            d["name_raw_hex"] = self.name_raw_hex
        return d

    @classmethod
    def from_dict(cls, d: Dict[str, Any]) -> "WindowFile":
        rect = d.get("rect", {})
        return cls(
            name=d.get("name", ""),
            x=int(rect.get("x", 0)),
            y=int(rect.get("y", 0)),
            width=int(rect.get("width", 800)),
            height=int(rect.get("height", 600)),
            header_flag=int(d.get("header_flag", 0)),
            max_control_id=int(d.get("max_control_id", 0)),
            reserved_31_hex=d.get("reserved_31_hex"),
            reserved_7c_hex=d.get("reserved_7c_hex"),
            name_raw_hex=d.get("name_raw_hex"),
        )


# ---------------------------------------------------------------------------
# .LYT Binary Format (16-byte header + N * 0x471-byte LayoutControl records)
# ---------------------------------------------------------------------------

@dataclass
class LayoutRecord:
    index: int = 0
    is_sentinel: bool = False
    name: str = ""
    kind: int = 0
    x: int = 0
    y: int = 0
    width: int = 0
    height: int = 0
    flags: int = 0
    anim_mode: int = 0
    anim_count: int = 0
    anim_params: List[int] = field(default_factory=lambda: [0] * 24)
    identity_enabled: int = 0
    scaled: int = 0
    sound_1: str = ""
    sound_1_volume: int = 0
    sound_2: str = ""
    sound_2_volume: int = 0
    slots: List[str] = field(default_factory=lambda: ["", "", "", ""])
    art_slots: List[str] = field(default_factory=lambda: ["", "", "", ""])
    optional_color: str = ""
    alt_rgba: List[int] = field(default_factory=lambda: [0, 0, 0, 0])
    rect_rgba: List[int] = field(default_factory=lambda: [0, 0, 0, 0])
    extra_2fd: List[int] = field(default_factory=lambda: [0, 0])
    font_1: str = ""
    font_2: str = ""
    text_id: int = 0
    message_id: int = 0
    bitmap_path: str = ""
    art_4: str = ""
    text_mode: int = 0
    params: List[int] = field(default_factory=lambda: [0, 0, 0, 0, 0])
    text_offset_x: List[int] = field(default_factory=lambda: [0, 0])
    text_offset_y: List[int] = field(default_factory=lambda: [0, 0])
    control_id: int = 0
    parent_group_id: int = -1
    group_id: int = 0
    anchor_target_index: int = 0
    anchor_mode: int = -1
    extra_465: List[int] = field(default_factory=lambda: [0, 0])
    runtime_ptr: int = 0
    # Optional lossless preservation for non-ASCII / trailing bytes
    bitmap_raw_hex: Optional[str] = None
    table_columns: Optional[List[Dict[str, int]]] = None
    raw_field_hex: Dict[str, str] = field(default_factory=dict)

    @property
    def kind_name(self) -> str:
        return kind_info(self.kind)[0]

    @property
    def category(self) -> str:
        return kind_info(self.kind)[1]

    @classmethod
    def from_bytes(cls, buf: bytes, index: int = 0) -> "LayoutRecord":
        if len(buf) != LYT_RECORD_SIZE:
            raise ValueError(f"Expected {LYT_RECORD_SIZE}-byte record, got {len(buf)}")
        is_sentinel = buf[0] == 0
        raw_tails: Dict[str, str] = {}

        def rc(off: int, sz: int, key: str) -> str:
            s, tail = _read_cstr(buf, off, sz)
            if tail is not None:
                raw_tails[key] = tail
            return s

        name = rc(0x000, 0x100, "name")
        kind, x, y, width, height, flags = struct.unpack_from("<IiiiiI", buf, 0x100)
        anim_mode, anim_count = struct.unpack_from("<ii", buf, 0x118)
        anim_params = list(struct.unpack_from("<24I", buf, 0x120))
        identity_enabled = buf[0x180]
        scaled = buf[0x181]
        sound_1 = rc(0x182, 0x21, "sound_1")
        sound_1_volume = struct.unpack_from("<i", buf, 0x1A3)[0]
        sound_2 = rc(0x1A7, 0x21, "sound_2")
        sound_2_volume = struct.unpack_from("<i", buf, 0x1C8)[0]

        slots = [
            rc(0x1CC, 0x21, "slot_0"),
            rc(0x1ED, 0x21, "slot_1"),
            rc(0x20E, 0x21, "slot_2"),
            rc(0x22F, 0x21, "slot_3"),
        ]
        art_slots = [
            rc(0x250, 0x21, "art_0"),
            rc(0x271, 0x21, "art_1"),
            rc(0x292, 0x21, "art_2"),
            rc(0x2B3, 0x21, "art_3"),
        ]
        optional_color = rc(0x2D4, 0x21, "optional_color")
        alt_rgba = list(buf[0x2F5:0x2F9])
        rect_rgba = list(buf[0x2F9:0x2FD])
        extra_2fd = list(struct.unpack_from("<2I", buf, 0x2FD))
        font_1 = rc(0x305, 0x11, "font_1")
        font_2 = rc(0x316, 0x11, "font_2")
        text_id, message_id = struct.unpack_from("<II", buf, 0x327)

        bmp_chunk = buf[0x32F:0x3B0]
        bitmap_path, bitmap_raw = _read_cstr(buf, 0x32F, 0x81)
        table_columns = None
        if kind == 19 and any(bmp_chunk):
            table_columns = _decode_table_columns(bmp_chunk)
            bitmap_raw = bmp_chunk.hex()
            bitmap_path = ""

        art_4 = rc(0x3B0, 0x81, "art_4")
        text_mode = struct.unpack_from("<I", buf, 0x431)[0]
        params = list(struct.unpack_from("<5i", buf, 0x435))
        text_offset_x = list(struct.unpack_from("<2i", buf, 0x449))
        text_offset_y = list(struct.unpack_from("<2i", buf, 0x451))
        control_id = struct.unpack_from("<I", buf, 0x459)[0]
        parent_group_id, group_id, anchor_target_index, anchor_mode = struct.unpack_from(
            "<hhhh", buf, 0x45D
        )
        extra_465 = list(struct.unpack_from("<2I", buf, 0x465))
        runtime_ptr = struct.unpack_from("<I", buf, 0x46D)[0]

        return cls(
            index=index,
            is_sentinel=is_sentinel,
            name=name,
            kind=kind,
            x=x,
            y=y,
            width=width,
            height=height,
            flags=flags,
            anim_mode=anim_mode,
            anim_count=anim_count,
            anim_params=anim_params,
            identity_enabled=identity_enabled,
            scaled=scaled,
            sound_1=sound_1,
            sound_1_volume=sound_1_volume,
            sound_2=sound_2,
            sound_2_volume=sound_2_volume,
            slots=slots,
            art_slots=art_slots,
            optional_color=optional_color,
            alt_rgba=alt_rgba,
            rect_rgba=rect_rgba,
            extra_2fd=extra_2fd,
            font_1=font_1,
            font_2=font_2,
            text_id=text_id,
            message_id=message_id,
            bitmap_path=bitmap_path,
            art_4=art_4,
            text_mode=text_mode,
            params=params,
            text_offset_x=text_offset_x,
            text_offset_y=text_offset_y,
            control_id=control_id,
            parent_group_id=parent_group_id,
            group_id=group_id,
            anchor_target_index=anchor_target_index,
            anchor_mode=anchor_mode,
            extra_465=extra_465,
            runtime_ptr=runtime_ptr,
            bitmap_raw_hex=bitmap_raw,
            table_columns=table_columns,
            raw_field_hex=raw_tails,
        )

    def to_bytes(self) -> bytes:
        out = bytearray(LYT_RECORD_SIZE)
        if self.is_sentinel and not self.name and not self.raw_field_hex:
            # Sentinel record is normally all zeroes, unless fields are explicitly set
            pass
        rt = self.raw_field_hex
        _write_cstr(out, 0x000, 0x100, self.name, rt.get("name"))
        struct.pack_into(
            "<IiiiiI", out, 0x100,
            self.kind, self.x, self.y, self.width, self.height, self.flags,
        )
        struct.pack_into("<ii", out, 0x118, self.anim_mode, self.anim_count)
        ap = (list(self.anim_params) + [0] * 24)[:24]
        struct.pack_into("<24I", out, 0x120, *ap)
        out[0x180] = self.identity_enabled & 0xFF
        out[0x181] = self.scaled & 0xFF
        _write_cstr(out, 0x182, 0x21, self.sound_1, rt.get("sound_1"))
        struct.pack_into("<i", out, 0x1A3, self.sound_1_volume)
        _write_cstr(out, 0x1A7, 0x21, self.sound_2, rt.get("sound_2"))
        struct.pack_into("<i", out, 0x1C8, self.sound_2_volume)

        sl = (list(self.slots) + ["", "", "", ""])[:4]
        for i, off in enumerate((0x1CC, 0x1ED, 0x20E, 0x22F)):
            _write_cstr(out, off, 0x21, sl[i], rt.get(f"slot_{i}"))

        ar = (list(self.art_slots) + ["", "", "", ""])[:4]
        for i, off in enumerate((0x250, 0x271, 0x292, 0x2B3)):
            _write_cstr(out, off, 0x21, ar[i], rt.get(f"art_{i}"))

        _write_cstr(out, 0x2D4, 0x21, self.optional_color, rt.get("optional_color"))
        out[0x2F5:0x2F9] = bytes((list(self.alt_rgba) + [0, 0, 0, 0])[:4])
        out[0x2F9:0x2FD] = bytes((list(self.rect_rgba) + [0, 0, 0, 0])[:4])
        e2fd = (list(self.extra_2fd) + [0, 0])[:2]
        struct.pack_into("<2I", out, 0x2FD, *e2fd)
        _write_cstr(out, 0x305, 0x11, self.font_1, rt.get("font_1"))
        _write_cstr(out, 0x316, 0x11, self.font_2, rt.get("font_2"))
        struct.pack_into("<II", out, 0x327, self.text_id, self.message_id)

        if self.kind == 19 and self.bitmap_raw_hex is not None:
            raw = bytes.fromhex(self.bitmap_raw_hex)
            if len(raw) != 0x81:
                raise ValueError(f"bitmap_raw_hex length {len(raw)} != 129")
            out[0x32F:0x3B0] = raw
        else:
            _write_cstr(out, 0x32F, 0x81, self.bitmap_path, self.bitmap_raw_hex)

        _write_cstr(out, 0x3B0, 0x81, self.art_4, rt.get("art_4"))
        struct.pack_into("<I", out, 0x431, self.text_mode)
        pm = (list(self.params) + [0] * 5)[:5]
        struct.pack_into("<5i", out, 0x435, *pm)
        tx = (list(self.text_offset_x) + [0, 0])[:2]
        ty = (list(self.text_offset_y) + [0, 0])[:2]
        struct.pack_into("<2i", out, 0x449, *tx)
        struct.pack_into("<2i", out, 0x451, *ty)
        struct.pack_into("<I", out, 0x459, self.control_id)
        struct.pack_into(
            "<hhhh", out, 0x45D,
            self.parent_group_id, self.group_id,
            self.anchor_target_index, self.anchor_mode,
        )
        e465 = (list(self.extra_465) + [0, 0])[:2]
        struct.pack_into("<2I", out, 0x465, *e465)
        struct.pack_into("<I", out, 0x46D, self.runtime_ptr)
        return bytes(out)

    def to_dict(self) -> Dict[str, Any]:
        if self.is_sentinel and all(b == 0 for b in self.to_bytes()):
            return {"index": self.index, "sentinel": True}
        d: Dict[str, Any] = {
            "index": self.index,
            "name": self.name,
            "kind": self.kind,
            "kind_name": self.kind_name,
            "rect": {"x": self.x, "y": self.y, "width": self.width, "height": self.height},
            "flags": self.flags,
            "control_id": self.control_id,
            "parent_group_id": self.parent_group_id,
            "group_id": self.group_id,
        }
        if self.anchor_mode != -1 or self.anchor_target_index != 0:
            d["anchor"] = {
                "target_index": self.anchor_target_index,
                "mode": self.anchor_mode,
                "mode_name": ANCHOR_MODES.get(self.anchor_mode, str(self.anchor_mode)),
            }
        if self.text_id or self.message_id or self.text_mode:
            d["text_id"] = self.text_id
            d["message_id"] = self.message_id
            d["text_mode"] = self.text_mode
        if self.font_1 or self.font_2:
            d["fonts"] = [self.font_1, self.font_2]
        if any(self.slots):
            d["slots"] = list(self.slots)
        if any(self.art_slots):
            d["art_slots"] = list(self.art_slots)
        if self.optional_color:
            d["optional_color"] = self.optional_color
        if self.bitmap_path:
            d["bitmap_path"] = self.bitmap_path
        if self.art_4:
            d["art_4"] = self.art_4
        if self.table_columns is not None:
            d["table_columns"] = self.table_columns
        if self.bitmap_raw_hex is not None:
            d["bitmap_raw_hex"] = self.bitmap_raw_hex
        if any(self.rect_rgba):
            d["rect_rgba"] = list(self.rect_rgba)
        if any(self.alt_rgba):
            d["alt_rgba"] = list(self.alt_rgba)
        if self.identity_enabled or self.scaled:
            d["identity_enabled"] = self.identity_enabled
            d["scaled"] = self.scaled
        if self.sound_1 or self.sound_1_volume or self.sound_2 or self.sound_2_volume:
            d["sounds"] = {
                "sound_1": self.sound_1,
                "sound_1_volume": self.sound_1_volume,
                "sound_2": self.sound_2,
                "sound_2_volume": self.sound_2_volume,
            }
        if self.anim_mode or self.anim_count or any(self.anim_params):
            d["animation"] = {
                "mode": self.anim_mode,
                "count": self.anim_count,
                "params": list(self.anim_params),
            }
        if any(self.params):
            d["params"] = list(self.params)
        if any(self.text_offset_x) or any(self.text_offset_y):
            d["text_offset_x"] = list(self.text_offset_x)
            d["text_offset_y"] = list(self.text_offset_y)
        if any(self.extra_2fd):
            d["extra_2fd"] = list(self.extra_2fd)
        if any(self.extra_465):
            d["extra_465"] = list(self.extra_465)
        if self.runtime_ptr:
            d["runtime_ptr"] = self.runtime_ptr
        if self.raw_field_hex:
            d["raw_field_hex"] = dict(self.raw_field_hex)
        return d

    @classmethod
    def from_dict(cls, d: Dict[str, Any], index: int = 0) -> "LayoutRecord":
        if d.get("sentinel"):
            return cls(index=index, is_sentinel=True, anchor_mode=0, parent_group_id=0)
        rect = d.get("rect", {})
        anchor = d.get("anchor", {})
        fonts = d.get("fonts", ["", ""])
        sounds = d.get("sounds", {})
        anim = d.get("animation", {})
        return cls(
            index=d.get("index", index),
            is_sentinel=False,
            name=d.get("name", ""),
            kind=int(d.get("kind", 0)),
            x=int(rect.get("x", 0)),
            y=int(rect.get("y", 0)),
            width=int(rect.get("width", 0)),
            height=int(rect.get("height", 0)),
            flags=int(d.get("flags", 0)),
            anim_mode=int(anim.get("mode", 0)),
            anim_count=int(anim.get("count", 0)),
            anim_params=list(anim.get("params", [0] * 24)),
            identity_enabled=int(d.get("identity_enabled", 0)),
            scaled=int(d.get("scaled", 0)),
            sound_1=sounds.get("sound_1", ""),
            sound_1_volume=int(sounds.get("sound_1_volume", 0)),
            sound_2=sounds.get("sound_2", ""),
            sound_2_volume=int(sounds.get("sound_2_volume", 0)),
            slots=list(d.get("slots", ["", "", "", ""])),
            art_slots=list(d.get("art_slots", ["", "", "", ""])),
            optional_color=d.get("optional_color", ""),
            alt_rgba=list(d.get("alt_rgba", [0, 0, 0, 0])),
            rect_rgba=list(d.get("rect_rgba", [0, 0, 0, 0])),
            extra_2fd=list(d.get("extra_2fd", [0, 0])),
            font_1=fonts[0] if len(fonts) > 0 else "",
            font_2=fonts[1] if len(fonts) > 1 else "",
            text_id=int(d.get("text_id", 0)),
            message_id=int(d.get("message_id", 0)),
            bitmap_path=d.get("bitmap_path", ""),
            art_4=d.get("art_4", ""),
            text_mode=int(d.get("text_mode", 0)),
            params=list(d.get("params", [0, 0, 0, 0, 0])),
            text_offset_x=list(d.get("text_offset_x", [0, 0])),
            text_offset_y=list(d.get("text_offset_y", [0, 0])),
            control_id=int(d.get("control_id", 0)),
            parent_group_id=int(d.get("parent_group_id", -1)),
            group_id=int(d.get("group_id", 0)),
            anchor_target_index=int(anchor.get("target_index", 0)),
            anchor_mode=int(anchor.get("mode", -1)),
            extra_465=list(d.get("extra_465", [0, 0])),
            runtime_ptr=int(d.get("runtime_ptr", 0)),
            bitmap_raw_hex=d.get("bitmap_raw_hex"),
            table_columns=d.get("table_columns"),
            raw_field_hex=dict(d.get("raw_field_hex", {})),
        )


@dataclass
class LayoutFile:
    version: int = LYT_HEADER_VERSION
    record_size: int = LYT_RECORD_SIZE
    reserved0: int = 0
    reserved1: int = 0
    records: List[LayoutRecord] = field(default_factory=list)

    @property
    def active_records(self) -> List[LayoutRecord]:
        return [r for r in self.records if not r.is_sentinel]

    @classmethod
    def from_bytes(cls, data: bytes) -> "LayoutFile":
        if len(data) < LYT_HEADER_SIZE:
            raise ValueError(f"File too short ({len(data)} bytes) for .lyt header")
        ver, rec_sz, r0, r1 = struct.unpack_from("<4I", data, 0)
        if ver != LYT_HEADER_VERSION or rec_sz != LYT_RECORD_SIZE:
            raise ValueError(
                f"Invalid .lyt header: version={ver} (expected {LYT_HEADER_VERSION}), "
                f"record_size={rec_sz:#x} (expected {LYT_RECORD_SIZE:#x})"
            )
        payload = len(data) - LYT_HEADER_SIZE
        if payload % LYT_RECORD_SIZE != 0:
            raise ValueError(
                f"Invalid .lyt payload size {payload} (not a multiple of {LYT_RECORD_SIZE:#x})"
            )
        count = payload // LYT_RECORD_SIZE
        records = [
            LayoutRecord.from_bytes(
                data[LYT_HEADER_SIZE + i * LYT_RECORD_SIZE : LYT_HEADER_SIZE + (i + 1) * LYT_RECORD_SIZE],
                index=i,
            )
            for i in range(count)
        ]
        return cls(version=ver, record_size=rec_sz, reserved0=r0, reserved1=r1, records=records)

    def to_bytes(self) -> bytes:
        out = bytearray()
        out.extend(struct.pack("<4I", self.version, self.record_size, self.reserved0, self.reserved1))
        for rec in self.records:
            out.extend(rec.to_bytes())
        return bytes(out)

    def to_dict(self) -> Dict[str, Any]:
        return {
            "format": "nr2003_lyt",
            "header": {
                "version": self.version,
                "record_size": self.record_size,
                "reserved0": self.reserved0,
                "reserved1": self.reserved1,
            },
            "record_count": len(self.active_records),
            "records": [r.to_dict() for r in self.records],
        }

    @classmethod
    def from_dict(cls, d: Dict[str, Any]) -> "LayoutFile":
        hdr = d.get("header", {})
        raw_records = d.get("records", [])
        records = [LayoutRecord.from_dict(rd, index=i) for i, rd in enumerate(raw_records)]
        return cls(
            version=int(hdr.get("version", LYT_HEADER_VERSION)),
            record_size=int(hdr.get("record_size", LYT_RECORD_SIZE)),
            reserved0=int(hdr.get("reserved0", 0)),
            reserved1=int(hdr.get("reserved1", 0)),
            records=records,
        )

    def build_hierarchy(self) -> Tuple[List[LayoutRecord], Dict[int, List[LayoutRecord]]]:
        """
        Reconstruct parent -> children tree using group_id (0x45F) and parent_group_id (0x45D).
        Returns (top_level_records, children_by_parent_index).
        """
        active = self.active_records
        group_owner: Dict[int, int] = {}
        children: Dict[int, List[LayoutRecord]] = {}
        roots: List[LayoutRecord] = []

        for rec in active:
            p_idx = group_owner.get(rec.parent_group_id) if rec.parent_group_id >= 0 else None
            if p_idx is not None:
                children.setdefault(p_idx, []).append(rec)
            else:
                roots.append(rec)
            if rec.kind in GROUP_KINDS and rec.group_id >= 0:
                group_owner[rec.group_id] = rec.index

        return roots, children

    def resolve_rects(self, view_w: int = 800, view_h: int = 600) -> Dict[int, Tuple[int, int, int, int]]:
        """
        Compute effective (x, y, w, h) for every active record, applying
        position_layout_0060d4d0 anchor rules (anchor_mode 100..103) and
        computing bounding boxes for zero-sized groups from their children.
        """
        active = self.active_records
        rects: Dict[int, Tuple[int, int, int, int]] = {}
        for r in active:
            rects[r.index] = (r.x, r.y, r.width, r.height)

        # Apply anchor rules (NR2003.exe 0060D4D0)
        for r in active:
            if 100 <= r.anchor_mode <= 103:
                anchor = r.anchor_mode - 100
                if r.anchor_target_index >= 0 and r.anchor_target_index in rects:
                    tx, ty, tw, th = rects[r.anchor_target_index]
                    left, top, right, bottom = tx, ty, tx + tw, ty + th
                else:
                    left, top, right, bottom = 0, 0, view_w, view_h
                rx = r.x + (right if (anchor & 1) else left)
                ry = r.y + (bottom if (anchor & 2) else top)
                rects[r.index] = (rx, ry, r.width, r.height)

        # Infer group bounding boxes when width/height == 0
        _, children = self.build_hierarchy()
        def compute_group_box(idx: int) -> Tuple[int, int, int, int]:
            x, y, w, h = rects[idx]
            kids = children.get(idx, [])
            if (w == 0 or h == 0) and kids:
                xs: List[int] = []
                ys: List[int] = []
                x2s: List[int] = []
                y2s: List[int] = []
                for k in kids:
                    kx, ky, kw, kh = compute_group_box(k.index)
                    if kw > 0 or kh > 0:
                        xs.append(kx)
                        ys.append(ky)
                        x2s.append(kx + max(kw, 12))
                        y2s.append(ky + max(kh, 12))
                if xs:
                    gx, gy = min(xs), min(ys)
                    rects[idx] = (gx, gy, max(x2s) - gx, max(y2s) - gy)
            return rects[idx]

        for r in active:
            if r.kind in GROUP_KINDS:
                compute_group_box(r.index)

        return rects


def detect_and_parse(data: bytes, filename: str = "") -> LayoutFile | WindowFile:
    """Auto-detect .lyt vs .win from binary content."""
    if len(data) == WIN_FILE_SIZE and (
        filename.lower().endswith(".win")
        or struct.unpack_from("<2I", data, 0) != (LYT_HEADER_VERSION, LYT_RECORD_SIZE)
    ):
        return WindowFile.from_bytes(data)
    if len(data) >= LYT_HEADER_SIZE:
        ver, rec_sz = struct.unpack_from("<2I", data, 0)
        if ver == LYT_HEADER_VERSION and rec_sz == LYT_RECORD_SIZE:
            return LayoutFile.from_bytes(data)
    raise ValueError(
        f"Unrecognized file format for {filename or '<buffer>'} ({len(data)} bytes)"
    )


# ---------------------------------------------------------------------------
# CLI Subcommands
# ---------------------------------------------------------------------------

def cmd_list(args: argparse.Namespace) -> int:
    archive = DatArchive(args.archive)
    exts = (".lyt", ".win") if not args.all else None
    entries = archive.list_entries(exts)
    print(f"Archive: {args.archive} ({len(entries)} shown / {len(archive.entries)} total)")
    for e in entries:
        comp_tag = "PKW" if (e.flags & 0x0200) else "RAW"
        print(f"  {e.name:32s} {comp_tag}  uncomp={e.uncompressed_size:7d}  comp={e.compressed_size:6d}")
    return 0


def cmd_inspect(args: argparse.Namespace) -> int:
    raw, name, _ = load_target_bytes(args.target)
    obj = detect_and_parse(raw, name)
    if isinstance(obj, WindowFile):
        print(f"Window (.win): {name}")
        print(f"  name:           {obj.name!r}")
        print(f"  rect:           x={obj.x}, y={obj.y}, width={obj.width}, height={obj.height}")
        print(f"  header_flag:    {obj.header_flag}")
        print(f"  max_control_id: {obj.max_control_id}")
        return 0

    active = obj.active_records
    kind_counts: Dict[int, int] = {}
    for r in active:
        kind_counts[r.kind] = kind_counts.get(r.kind, 0) + 1

    print(f"Layout (.lyt): {name}")
    print(f"  header:   version={obj.version}, record_size={obj.record_size:#x}")
    print(f"  records:  {len(active)} active ({len(obj.records)} total including sentinel)")
    print("  kinds:    " + ", ".join(
        f"{kind_info(k)[0]}({k})={c}" for k, c in sorted(kind_counts.items())
    ))
    print()

    def fmt_record(r: LayoutRecord) -> str:
        extras: List[str] = []
        if r.text_id:
            extras.append(f"text_id={r.text_id}")
        if r.font_1:
            extras.append(f"font={r.font_1}")
        if r.bitmap_path:
            extras.append(f"art={r.bitmap_path}")
        elif any(r.art_slots):
            extras.append(f"art={r.art_slots[0]}")
        elif r.slots[0]:
            extras.append(f"slot0={r.slots[0]}")
        if any(r.rect_rgba):
            extras.append(f"rgba={tuple(r.rect_rgba)}")
        if r.table_columns:
            extras.append(f"cols={len(r.table_columns)}")
        if r.anchor_mode != -1:
            am = ANCHOR_MODES.get(r.anchor_mode, str(r.anchor_mode))
            extras.append(f"anchor={am}@{r.anchor_target_index}")
        extra_str = ("  " + " ".join(extras)) if extras else ""
        return (
            f"[{r.index:3d}] {r.kind_name:15s} ({r.x:4d},{r.y:4d} {r.width:4d}x{r.height:<4d}) "
            f"id={r.control_id:<3d} {r.name}{extra_str}"
        )

    if args.flat:
        for r in active:
            print("  " + fmt_record(r))
    else:
        roots, children = obj.build_hierarchy()

        def dump_tree(rec: LayoutRecord, depth: int) -> None:
            indent = "  " * (depth + 1)
            print(f"{indent}{fmt_record(rec)}")
            for ch in children.get(rec.index, []):
                dump_tree(ch, depth + 1)

        for r in roots:
            dump_tree(r, 0)
    return 0


def cmd_dump_json(args: argparse.Namespace) -> int:
    raw, name, _ = load_target_bytes(args.target)
    obj = detect_and_parse(raw, name)
    data = obj.to_dict()
    with open(args.out_json, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2)
    print(f"Wrote {args.out_json} ({data['format']})")
    return 0


def cmd_build(args: argparse.Namespace) -> int:
    with open(args.in_json, "r", encoding="utf-8") as f:
        data = json.load(f)
    fmt = data.get("format")
    if fmt == "nr2003_lyt":
        out_bytes = LayoutFile.from_dict(data).to_bytes()
    elif fmt == "nr2003_win":
        out_bytes = WindowFile.from_dict(data).to_bytes()
    else:
        raise ValueError(f"Unknown JSON format field: {fmt!r} (expected 'nr2003_lyt' or 'nr2003_win')")
    with open(args.out_file, "wb") as f:
        f.write(out_bytes)
    print(f"Built {args.out_file} ({len(out_bytes)} bytes, {fmt})")
    return 0


def _roundtrip_bytes(raw: bytes, name: str) -> Tuple[bool, str]:
    obj = detect_and_parse(raw, name)
    # Full pipeline: binary -> model -> JSON -> model -> binary
    js = json.dumps(obj.to_dict())
    parsed_json = json.loads(js)
    if isinstance(obj, LayoutFile):
        rebuilt = LayoutFile.from_dict(parsed_json).to_bytes()
    else:
        rebuilt = WindowFile.from_dict(parsed_json).to_bytes()
    if rebuilt == raw:
        return True, f"OK ({len(raw)} bytes)"
    # Locate first mismatch
    limit = min(len(raw), len(rebuilt))
    diff_at = next((i for i in range(limit) if raw[i] != rebuilt[i]), limit)
    return False, (
        f"MISMATCH at byte {diff_at:#x} "
        f"(orig={len(raw)}B, rebuilt={len(rebuilt)}B)"
    )


def cmd_roundtrip(args: argparse.Namespace) -> int:
    if args.all and args.target.lower().endswith(".dat"):
        archive = DatArchive(args.target)
        entries = archive.list_entries((".lyt", ".win"))
        passed = 0
        failed = 0
        for e in entries:
            raw = archive.read_entry(e.name)
            ok, msg = _roundtrip_bytes(raw, e.name)
            if ok:
                passed += 1
            else:
                failed += 1
                print(f"  FAIL {e.name}: {msg}")
        print(f"Roundtrip summary for {args.target}: {passed}/{len(entries)} passed, {failed} failed")
        return 0 if failed == 0 else 1

    raw, name, _ = load_target_bytes(args.target)
    ok, msg = _roundtrip_bytes(raw, name)
    status = "PASS" if ok else "FAIL"
    print(f"[{status}] {name}: {msg}")
    return 0 if ok else 1


# ---------------------------------------------------------------------------
# Interactive 2D Visual Layout Viewer (Pure stdlib tkinter)
# ---------------------------------------------------------------------------

def cmd_view(args: argparse.Namespace) -> int:
    try:
        import tkinter as tk
        from tkinter import ttk
    except ImportError as exc:
        print(f"Error: tkinter is required for the visual viewer ({exc})", file=sys.stderr)
        return 1

    raw, name, archive = load_target_bytes(args.target)
    obj = detect_and_parse(raw, name)
    win_info: Optional[WindowFile] = None
    layout: Optional[LayoutFile] = None

    if isinstance(obj, WindowFile):
        win_info = obj
        # Try to load companion .lyt automatically
        stem = os.path.splitext(name)[0]
        lyt_name = stem + ".lyt"
        if archive is not None and archive.has_entry(lyt_name):
            layout = LayoutFile.from_bytes(archive.read_entry(lyt_name))
            name = f"{name} + {lyt_name}"
        else:
            dat_path, file_path = split_target_spec(args.target)
            if dat_path is None:
                sibling = os.path.splitext(file_path)[0] + ".lyt"
                if os.path.isfile(sibling):
                    with open(sibling, "rb") as f:
                        layout = LayoutFile.from_bytes(f.read())
                    name = f"{name} + {os.path.basename(sibling)}"
    else:
        layout = obj
        # Try to load companion .win for exact window dimensions
        stem = os.path.splitext(name)[0]
        win_name = stem + ".win"
        if archive is not None and archive.has_entry(win_name):
            win_info = WindowFile.from_bytes(archive.read_entry(win_name))
        else:
            dat_path, file_path = split_target_spec(args.target)
            if dat_path is None:
                sibling = os.path.splitext(file_path)[0] + ".win"
                if os.path.isfile(sibling):
                    with open(sibling, "rb") as f:
                        win_info = WindowFile.from_bytes(f.read())

    view_w = win_info.width if (win_info and win_info.width > 0) else 800
    view_h = win_info.height if (win_info and win_info.height > 0) else 600
    records = layout.active_records if layout else []
    roots, children = layout.build_hierarchy() if layout else ([], {})
    rects = layout.resolve_rects(view_w, view_h) if layout else {}
    rec_by_idx = {r.index: r for r in records}

    # Precompute subtree descendants for group show/hide toggles
    descendants: Dict[int, List[int]] = {}
    def collect_desc(idx: int) -> List[int]:
        res = [idx]
        for ch in children.get(idx, []):
            res.extend(collect_desc(ch.index))
        descendants[idx] = res
        return res
    for r in roots:
        collect_desc(r.index)

    visible: Dict[int, bool] = {r.index: True for r in records}
    selected_idx: Optional[int] = None
    zoom_var_val = 1.0

    root = tk.Tk()
    root.title(f"NR2003 Layout Viewer - {name} ({view_w}x{view_h}, {len(records)} controls)")
    root.geometry("1380x820")
    root.configure(bg="#1e1e1e")

    style = ttk.Style(root)
    try:
        style.theme_use("clam")
    except tk.TclError:
        pass
    style.configure("Treeview", background="#252526", foreground="#d4d4d4",
                    fieldbackground="#252526", rowheight=20)
    style.map("Treeview", background=[("selected", "#094771")])

    # --- Top Toolbar ---
    toolbar = ttk.Frame(root, padding=4)
    toolbar.pack(side=tk.TOP, fill=tk.X)

    ttk.Label(toolbar, text="Zoom:").pack(side=tk.LEFT, padx=(4, 2))
    zoom_var = tk.StringVar(value="100%")
    zoom_combo = ttk.Combobox(
        toolbar, textvariable=zoom_var, width=7, state="readonly",
        values=("50%", "75%", "100%", "125%", "150%", "200%"),
    )
    zoom_combo.pack(side=tk.LEFT, padx=2)

    ttk.Label(toolbar, text="  Filter:").pack(side=tk.LEFT, padx=(8, 2))
    cat_var = tk.StringVar(value="all")
    cat_combo = ttk.Combobox(
        toolbar, textvariable=cat_var, width=11, state="readonly",
        values=("all", "button", "label", "input", "dropdown", "table", "slider", "group", "bitmap", "rect", "viewport"),
    )
    cat_combo.pack(side=tk.LEFT, padx=2)

    show_labels_var = tk.BooleanVar(value=True)
    show_grid_var = tk.BooleanVar(value=True)
    show_groups_var = tk.BooleanVar(value=True)
    show_zero_var = tk.BooleanVar(value=False)

    ttk.Checkbutton(toolbar, text="Labels", variable=show_labels_var).pack(side=tk.LEFT, padx=6)
    ttk.Checkbutton(toolbar, text="Grid", variable=show_grid_var).pack(side=tk.LEFT, padx=4)
    ttk.Checkbutton(toolbar, text="Group Boxes", variable=show_groups_var).pack(side=tk.LEFT, padx=4)
    ttk.Checkbutton(toolbar, text="Zero-Size Markers", variable=show_zero_var).pack(side=tk.LEFT, padx=4)

    # Legend strip
    legend_frame = ttk.Frame(toolbar)
    legend_frame.pack(side=tk.RIGHT, padx=6)
    for label_txt, col in (
        ("Btn", "#66b2ff"), ("Lbl", "#ffd54f"), ("In", "#69f0ae"),
        ("Ddn", "#ea80fc"), ("Tbl", "#40c4ff"), ("Sli", "#ff8a65"),
        ("Grp", "#90a4ae"), ("Bmp", "#b388ff"), ("Vpt", "#1de9b6"),
    ):
        tk.Label(legend_frame, text=label_txt, bg=col, fg="#111111",
                 font=("Segoe UI", 8, "bold"), padx=4).pack(side=tk.LEFT, padx=1)

    # --- Main 3-Pane Split ---
    paned = ttk.PanedWindow(root, orient=tk.HORIZONTAL)
    paned.pack(side=tk.TOP, fill=tk.BOTH, expand=True)

    # Left Pane: Search + Group/Control Tree
    left_frame = ttk.Frame(paned, width=300)
    paned.add(left_frame, weight=1)

    search_bar = ttk.Frame(left_frame, padding=3)
    search_bar.pack(side=tk.TOP, fill=tk.X)
    ttk.Label(search_bar, text="Search:").pack(side=tk.LEFT)
    search_var = tk.StringVar()
    search_entry = ttk.Entry(search_bar, textvariable=search_var)
    search_entry.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=4)

    btn_bar = ttk.Frame(left_frame, padding=(3, 0, 3, 3))
    btn_bar.pack(side=tk.TOP, fill=tk.X)
    toggle_btn = ttk.Button(btn_bar, text="Toggle Vis")
    toggle_btn.pack(side=tk.LEFT, padx=2)
    show_all_btn = ttk.Button(btn_bar, text="Show All")
    show_all_btn.pack(side=tk.LEFT, padx=2)
    hide_all_btn = ttk.Button(btn_bar, text="Hide All")
    hide_all_btn.pack(side=tk.LEFT, padx=2)

    tree_wrap = ttk.Frame(left_frame)
    tree_wrap.pack(side=tk.TOP, fill=tk.BOTH, expand=True)
    tree = ttk.Treeview(tree_wrap, columns=("vis", "kind"), show="tree headings", selectmode="browse")
    tree.heading("#0", text="Control / Group")
    tree.heading("vis", text="Vis")
    tree.heading("kind", text="Kind")
    tree.column("#0", width=180, stretch=True)
    tree.column("vis", width=34, anchor=tk.CENTER, stretch=False)
    tree.column("kind", width=86, stretch=False)
    tree_ysb = ttk.Scrollbar(tree_wrap, orient=tk.VERTICAL, command=tree.yview)
    tree.configure(yscrollcommand=tree_ysb.set)
    tree.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)
    tree_ysb.pack(side=tk.RIGHT, fill=tk.Y)

    # Center Pane: Scrollable 2D Canvas
    center_frame = ttk.Frame(paned)
    paned.add(center_frame, weight=4)
    canvas = tk.Canvas(center_frame, bg="#141414", highlightthickness=0)
    c_xsb = ttk.Scrollbar(center_frame, orient=tk.HORIZONTAL, command=canvas.xview)
    c_ysb = ttk.Scrollbar(center_frame, orient=tk.VERTICAL, command=canvas.yview)
    canvas.configure(xscrollcommand=c_xsb.set, yscrollcommand=c_ysb.set)
    c_ysb.pack(side=tk.RIGHT, fill=tk.Y)
    c_xsb.pack(side=tk.BOTTOM, fill=tk.X)
    canvas.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)

    # Right Pane: Property Inspector
    right_frame = ttk.Frame(paned, width=320)
    paned.add(right_frame, weight=1)
    ttk.Label(right_frame, text="Property Inspector", font=("Segoe UI", 10, "bold"),
              padding=4).pack(side=tk.TOP, anchor=tk.W)
    prop_text = tk.Text(
        right_frame, wrap=tk.WORD, bg="#1e1e1e", fg="#d4d4d4",
        font=("Consolas", 9), relief=tk.FLAT, padx=6, pady=6, state=tk.DISABLED,
    )
    prop_ysb = ttk.Scrollbar(right_frame, orient=tk.VERTICAL, command=prop_text.yview)
    prop_text.configure(yscrollcommand=prop_ysb.set)
    prop_ysb.pack(side=tk.RIGHT, fill=tk.Y)
    prop_text.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)

    # Status Bar
    status_var = tk.StringVar(value=f"Loaded {name} ({view_w}x{view_h}, {len(records)} controls)")
    status_bar = ttk.Label(root, textvariable=status_var, relief=tk.SUNKEN, anchor=tk.W, padding=(6, 2))
    status_bar.pack(side=tk.BOTTOM, fill=tk.X)

    # --- Tree Population ---
    tree_iid_by_idx: Dict[int, str] = {}

    def populate_tree() -> None:
        tree.delete(*tree.get_children())
        tree_iid_by_idx.clear()
        query = search_var.get().strip().lower()
        cat_filter = cat_var.get()

        def matches(r: LayoutRecord) -> bool:
            if cat_filter != "all" and r.category != cat_filter:
                return False
            if query and query not in r.name.lower() and query not in r.kind_name.lower():
                return False
            return True

        def subtree_matches(r: LayoutRecord) -> bool:
            if matches(r):
                return True
            return any(subtree_matches(ch) for ch in children.get(r.index, []))

        def insert_node(parent_iid: str, r: LayoutRecord) -> None:
            if not subtree_matches(r):
                return
            vis_mark = "ON" if visible[r.index] else "off"
            iid = str(r.index)
            tree.insert(
                parent_iid, tk.END, iid=iid,
                text=r.name or f"<{r.kind_name}_{r.index}>",
                values=(vis_mark, r.kind_name),
                open=(r.kind in GROUP_KINDS),
            )
            tree_iid_by_idx[r.index] = iid
            for ch in children.get(r.index, []):
                insert_node(iid, ch)

        for r in roots:
            insert_node("", r)

    # --- Property Inspector ---
    def show_properties(idx: Optional[int]) -> None:
        prop_text.configure(state=tk.NORMAL)
        prop_text.delete("1.0", tk.END)
        if idx is None or idx not in rec_by_idx:
            if win_info is not None:
                prop_text.insert(tk.END, json.dumps(win_info.to_dict(), indent=2))
            else:
                prop_text.insert(tk.END, "Click a control on the canvas or tree to inspect.")
        else:
            r = rec_by_idx[idx]
            rx, ry, rw, rh = rects[idx]
            info = r.to_dict()
            if (rx, ry, rw, rh) != (r.x, r.y, r.width, r.height):
                info["resolved_rect"] = {"x": rx, "y": ry, "width": rw, "height": rh}
            prop_text.insert(tk.END, json.dumps(info, indent=2))
        prop_text.configure(state=tk.DISABLED)

    # --- Canvas Rendering ---
    drawn_order: List[int] = []
    PAD = 24

    def redraw(*_args: Any) -> None:
        nonlocal zoom_var_val
        try:
            zoom_var_val = float(zoom_var.get().rstrip("%")) / 100.0
        except ValueError:
            zoom_var_val = 1.0
        z = zoom_var_val
        canvas.delete("all")
        drawn_order.clear()

        cw = int(view_w * z)
        ch = int(view_h * z)
        canvas.configure(scrollregion=(0, 0, cw + PAD * 2, ch + PAD * 2))

        # Viewport background
        canvas.create_rectangle(PAD, PAD, PAD + cw, PAD + ch, fill="#101218", outline="#607d8b", width=2)

        # Grid (every 50px in layout space)
        if show_grid_var.get():
            for gx in range(50, view_w, 50):
                px = PAD + gx * z
                canvas.create_line(px, PAD, px, PAD + ch, fill="#1f2430")
            for gy in range(50, view_h, 50):
                py = PAD + gy * z
                canvas.create_line(PAD, py, PAD + cw, py, fill="#1f2430")

        cat_filter = cat_var.get()
        show_lbl = show_labels_var.get()
        show_grp = show_groups_var.get()
        show_zero = show_zero_var.get()

        # Draw back-to-front: bitmaps/rects first, then groups, then interactive widgets
        def layer_key(r: LayoutRecord) -> Tuple[int, int]:
            if r.kind in (9, 25):
                return (0, r.index)
            if r.kind == 6:
                return (1, r.index)
            if r.kind in GROUP_KINDS:
                return (2, r.index)
            return (3, r.index)

        for r in sorted(records, key=layer_key):
            if not visible.get(r.index, True):
                continue
            if cat_filter != "all" and r.category != cat_filter:
                continue
            if r.kind in GROUP_KINDS and not show_grp:
                continue

            rx, ry, rw, rh = rects[r.index]
            if rw <= 0 and rh <= 0:
                if not show_zero:
                    continue
                rw, rh = 16, 16

            # Skip huge off-screen animated banners unless selected
            if (rw > view_w * 2 or rh > view_h * 2) and r.index != selected_idx:
                continue

            _, _, fill_col, out_col = kind_info(r.kind)
            is_sel = r.index == selected_idx
            x1 = PAD + rx * z
            y1 = PAD + ry * z
            x2 = PAD + (rx + max(rw, 4)) * z
            y2 = PAD + (ry + max(rh, 4)) * z

            if r.kind == 6 and any(r.rect_rgba):
                rr, rg, rb, _ra = r.rect_rgba
                fill_col = f"#{rr:02x}{rg:02x}{rb:02x}"

            dash = (4, 3) if r.kind in GROUP_KINDS else None
            stipple = "gray25" if r.kind in (9, 25, 11) else ""
            outline = "#ffff00" if is_sel else out_col
            width = 3 if is_sel else (1 if r.kind in GROUP_KINDS else 2)

            if r.kind in GROUP_KINDS:
                canvas.create_rectangle(x1, y1, x2, y2, outline=outline, width=width, dash=dash)
            else:
                canvas.create_rectangle(
                    x1, y1, x2, y2,
                    fill=fill_col, stipple=stipple, outline=outline, width=width,
                )
            drawn_order.append(r.index)

            if show_lbl and (x2 - x1) >= 24 and (y2 - y1) >= 12:
                canvas.create_text(
                    x1 + 3, y1 + 2, anchor=tk.NW,
                    text=r.name, fill="#ffffff" if not is_sel else "#ffff00",
                    font=("Segoe UI", max(7, int(8 * min(z, 1.2)))),
                )

    def select_control(idx: Optional[int], sync_tree: bool = True) -> None:
        nonlocal selected_idx
        selected_idx = idx
        if sync_tree and idx is not None and idx in tree_iid_by_idx:
            iid = tree_iid_by_idx[idx]
            tree.selection_set(iid)
            tree.see(iid)
        show_properties(idx)
        redraw()
        if idx is not None and idx in rec_by_idx:
            r = rec_by_idx[idx]
            rx, ry, rw, rh = rects[idx]
            status_var.set(f"Selected [{idx}] {r.name} ({r.kind_name}) rect=({rx},{ry} {rw}x{rh})")

    # --- Event Handlers ---
    def on_tree_select(_evt: Any) -> None:
        sel = tree.selection()
        if not sel:
            return
        select_control(int(sel[0]), sync_tree=False)

    def toggle_selected_visibility(_evt: Any = None) -> None:
        sel = tree.selection()
        if not sel:
            return
        idx = int(sel[0])
        new_state = not visible[idx]
        for sub_idx in descendants.get(idx, [idx]):
            visible[sub_idx] = new_state
            if sub_idx in tree_iid_by_idx:
                r = rec_by_idx[sub_idx]
                tree.item(tree_iid_by_idx[sub_idx], values=("ON" if new_state else "off", r.kind_name))
        redraw()

    def set_all_visibility(state: bool) -> None:
        for r in records:
            visible[r.index] = state
            if r.index in tree_iid_by_idx:
                tree.item(tree_iid_by_idx[r.index], values=("ON" if state else "off", r.kind_name))
        redraw()

    last_click_hits: List[int] = []
    last_click_pos: Tuple[int, int] = (-9999, -9999)

    def on_canvas_click(evt: Any) -> None:
        nonlocal last_click_hits, last_click_pos
        cx = canvas.canvasx(evt.x)
        cy = canvas.canvasy(evt.y)
        lx = int((cx - PAD) / zoom_var_val)
        ly = int((cy - PAD) / zoom_var_val)
        hits: List[int] = []
        for idx in reversed(drawn_order):
            rx, ry, rw, rh = rects[idx]
            w_eff = max(rw, 16) if rw <= 0 else rw
            h_eff = max(rh, 16) if rh <= 0 else rh
            if rx <= lx <= rx + w_eff and ry <= ly <= ry + h_eff:
                hits.append(idx)
        if not hits:
            select_control(None, sync_tree=False)
            return
        # Cycle through stacked controls if clicking same spot
        if abs(lx - last_click_pos[0]) <= 3 and abs(ly - last_click_pos[1]) <= 3 and hits == last_click_hits:
            if selected_idx in hits:
                nxt = (hits.index(selected_idx) + 1) % len(hits)
                select_control(hits[nxt])
                return
        last_click_hits = hits
        last_click_pos = (lx, ly)
        select_control(hits[0])

    def on_canvas_motion(evt: Any) -> None:
        cx = canvas.canvasx(evt.x)
        cy = canvas.canvasy(evt.y)
        lx = int((cx - PAD) / zoom_var_val)
        ly = int((cy - PAD) / zoom_var_val)
        hovered = ""
        for idx in reversed(drawn_order):
            rx, ry, rw, rh = rects[idx]
            w_eff = max(rw, 16) if rw <= 0 else rw
            h_eff = max(rh, 16) if rh <= 0 else rh
            if rx <= lx <= rx + w_eff and ry <= ly <= ry + h_eff:
                r = rec_by_idx[idx]
                hovered = f"  |  Hover: [{idx}] {r.name} ({r.kind_name})"
                break
        status_var.set(f"Cursor: ({lx}, {ly}){hovered}")

    tree.bind("<<TreeviewSelect>>", on_tree_select)
    tree.bind("<Double-1>", toggle_selected_visibility)
    tree.bind("<space>", toggle_selected_visibility)
    toggle_btn.configure(command=toggle_selected_visibility)
    show_all_btn.configure(command=lambda: set_all_visibility(True))
    hide_all_btn.configure(command=lambda: set_all_visibility(False))
    canvas.bind("<Button-1>", on_canvas_click)
    canvas.bind("<Motion>", on_canvas_motion)

    zoom_combo.bind("<<ComboboxSelected>>", redraw)
    cat_combo.bind("<<ComboboxSelected>>", lambda _e: (populate_tree(), redraw()))
    search_var.trace_add("write", lambda *_a: populate_tree())
    show_labels_var.trace_add("write", redraw)
    show_grid_var.trace_add("write", redraw)
    show_groups_var.trace_add("write", redraw)
    show_zero_var.trace_add("write", redraw)

    populate_tree()
    show_properties(None)
    redraw()
    root.mainloop()
    return 0


# ---------------------------------------------------------------------------
# Entry Point
# ---------------------------------------------------------------------------

def build_arg_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        prog="nr2003_lyt.py",
        description="Read, write, inspect, edit, roundtrip, and visually view NR2003 .lyt/.win files.",
    )
    sub = p.add_subparsers(dest="command", required=True)

    p_list = sub.add_parser("list", help="List .lyt/.win entries inside a Papyrus .dat archive")
    p_list.add_argument("archive", help="Path to .dat archive (e.g. layout.dat)")
    p_list.add_argument("--all", action="store_true", help="List all files, not just .lyt/.win")
    p_list.set_defaults(func=cmd_list)

    p_insp = sub.add_parser("inspect", help="Inspect hierarchy, controls, and properties of a .lyt/.win file")
    p_insp.add_argument("target", help="File path or archive.dat:entry.lyt|win")
    p_insp.add_argument("--flat", action="store_true", help="Print flat record list instead of group tree")
    p_insp.set_defaults(func=cmd_inspect)

    p_dump = sub.add_parser("dump-json", help="Export editable JSON representation of a .lyt/.win file")
    p_dump.add_argument("target", help="File path or archive.dat:entry.lyt|win")
    p_dump.add_argument("out_json", help="Output JSON file path")
    p_dump.set_defaults(func=cmd_dump_json)

    p_build = sub.add_parser("build", help="Build binary .lyt/.win file from JSON")
    p_build.add_argument("in_json", help="Input JSON file path")
    p_build.add_argument("out_file", help="Output .lyt or .win file path")
    p_build.set_defaults(func=cmd_build)

    p_rt = sub.add_parser("roundtrip", help="Verify lossless binary -> JSON -> binary round-trip")
    p_rt.add_argument("target", help="File path, archive.dat:entry, or archive.dat (with --all)")
    p_rt.add_argument("--all", action="store_true", help="Test all .lyt and .win entries in a .dat archive")
    p_rt.set_defaults(func=cmd_roundtrip)

    p_view = sub.add_parser("view", help="Open interactive 2D visual layout viewer (tkinter)")
    p_view.add_argument("target", help="File path or archive.dat:entry.lyt|win")
    p_view.set_defaults(func=cmd_view)

    return p


def main(argv: Optional[List[str]] = None) -> int:
    parser = build_arg_parser()
    args = parser.parse_args(argv)
    return int(args.func(args))


if __name__ == "__main__":
    raise SystemExit(main())
