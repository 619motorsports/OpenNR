#!/usr/bin/env python3
"""
nr2003_3do.py - Read, write, inspect, convert, and view NR2003 .3do files.

This tool uses only the Python standard library. It implements the exact
Papyrus PersistentObject Archive format recovered from NR2003 (rts.dll
0x10001E20..0x10002000, config.exe 0x00407020..0x00416590, and NR2003.exe
0x005E0750..0x005E2DF0).

Commands:
  inspect     Show a readable scene tree and summary for a .3do file.
  dump        Save the parsed .3do object graph as JSON.
  write       Write a .3do binary file from a full JSON dump.
  roundtrip   Read a .3do file and write it back to verify lossless output.
  export-obj  Convert a .3do file to Wavefront .obj and .mtl files.
  import-obj  Build a valid NR2003 .3do file from a Wavefront .obj file.
  view        Open an interactive 3D viewer window (tkinter).
"""

from __future__ import annotations

import argparse
import base64
import io
import json
import math
import os
import struct
import sys
import time
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Tuple


# ---------------------------------------------------------------------------
# Low-level Papyrus Archive reader and writer (rts.dll 0x10001E20..0x10002000)
# ---------------------------------------------------------------------------

class ArchiveError(Exception):
    """Raised when a .3do archive cannot be parsed or written."""


class ArchiveReader:
    """Reads a Papyrus PersistentObject binary stream."""

    def __init__(self, data: bytes) -> None:
        self._data = data
        self._mv = memoryview(data)
        self.pos = 0
        self.size = len(data)
        self.id_to_obj: Dict[int, "Descriptor"] = {}
        self.class_id_to_name: Dict[int, str] = {}

    def remaining(self) -> int:
        return self.size - self.pos

    def read_bytes(self, n: int) -> bytes:
        if n < 0 or self.pos + n > self.size:
            raise ArchiveError(
                f"Unexpected end of file at offset 0x{self.pos:x} "
                f"(needed {n} bytes, {self.remaining()} left)"
            )
        out = bytes(self._mv[self.pos : self.pos + n])
        self.pos += n
        return out

    def read_u8(self) -> int:
        val = self._data[self.pos] if self.pos < self.size else -1
        if val < 0:
            raise ArchiveError(f"Unexpected EOF reading uint8 at 0x{self.pos:x}")
        self.pos += 1
        return val

    def read_i32(self) -> int:
        return struct.unpack("<i", self.read_bytes(4))[0]

    def read_u32(self) -> int:
        return struct.unpack("<I", self.read_bytes(4))[0]

    def read_f32(self) -> float:
        return struct.unpack("<f", self.read_bytes(4))[0]

    def read_f64(self) -> float:
        return struct.unpack("<d", self.read_bytes(8))[0]

    def read_f64_tuple(self, count: int) -> List[float]:
        if count == 0:
            return []
        return list(struct.unpack(f"<{count}d", self.read_bytes(count * 8)))

    def read_f32_tuple(self, count: int) -> List[float]:
        if count == 0:
            return []
        return list(struct.unpack(f"<{count}f", self.read_bytes(count * 4)))

    def read_u32_tuple(self, count: int) -> List[int]:
        if count == 0:
            return []
        return list(struct.unpack(f"<{count}I", self.read_bytes(count * 4)))

    def read_pointer_bytes(self) -> Optional[bytes]:
        """Archive::transferPointer (rts.dll 0x10001EA0)."""
        n = self.read_u32()
        if n == 0:
            return None
        return self.read_bytes(n)

    def read_pointer_only(self) -> int:
        """Archive::transferPointerButNotData (rts.dll 0x10001F50)."""
        return self.read_u32()

    def read_string(self) -> Optional[str]:
        """Archive::transferString (rts.dll 0x10001E60)."""
        raw = self.read_pointer_bytes()
        if raw is None:
            return None
        if raw.endswith(b"\x00"):
            raw = raw[:-1]
        return raw.decode("latin-1")

    def read_double_array(self) -> Optional[List[float]]:
        raw = self.read_pointer_bytes()
        if raw is None:
            return None
        if len(raw) % 8 != 0:
            raise ArchiveError(
                f"Double array byte length {len(raw)} is not a multiple of 8"
            )
        n = len(raw) // 8
        return list(struct.unpack(f"<{n}d", raw))

    def read_u32_array(self) -> Optional[List[int]]:
        raw = self.read_pointer_bytes()
        if raw is None:
            return None
        if len(raw) % 4 != 0:
            raise ArchiveError(
                f"Uint32 array byte length {len(raw)} is not a multiple of 4"
            )
        n = len(raw) // 4
        return list(struct.unpack(f"<{n}I", raw))

    def read_object(self) -> Optional["Descriptor"]:
        """Archive::transferPersistentObject read path (rts.dll 0x10002000)."""
        obj_id = self.read_u32()
        if obj_id == 0:
            return None
        existing = self.id_to_obj.get(obj_id)
        if existing is not None:
            return existing

        class_id = self.read_u32()
        class_name = self.class_id_to_name.get(class_id)
        if class_name is None:
            class_name = self.read_string()
            if class_name is None:
                raise ArchiveError(
                    f"Missing class name for class_id {class_id} at 0x{self.pos:x}"
                )
            self.class_id_to_name[class_id] = class_name

        cls = DESCRIPTOR_REGISTRY.get(class_name)
        if cls is None:
            raise ArchiveError(
                f"Unsupported descriptor class '{class_name}' "
                f"(obj_id={obj_id}, class_id={class_id}, offset=0x{self.pos:x})"
            )

        obj = cls()
        obj._obj_id = obj_id
        self.id_to_obj[obj_id] = obj
        obj.read(self)
        return obj


class ArchiveWriter:
    """Writes a Papyrus PersistentObject binary stream."""

    def __init__(self) -> None:
        self._buf = io.BytesIO()
        self.next_identifier = 1
        self.obj_to_id: Dict[int, int] = {}
        self.name_to_class_id: Dict[str, int] = {}

    def getvalue(self) -> bytes:
        return self._buf.getvalue()

    def write_bytes(self, data: bytes) -> None:
        self._buf.write(data)

    def write_u8(self, value: int) -> None:
        self._buf.write(bytes((value & 0xFF,)))

    def write_i32(self, value: int) -> None:
        self._buf.write(struct.pack("<i", value))

    def write_u32(self, value: int) -> None:
        self._buf.write(struct.pack("<I", value))

    def write_f32(self, value: float) -> None:
        self._buf.write(struct.pack("<f", value))

    def write_f64(self, value: float) -> None:
        self._buf.write(struct.pack("<d", value))

    def write_f64_tuple(self, values: Sequence[float]) -> None:
        if values:
            self._buf.write(struct.pack(f"<{len(values)}d", *values))

    def write_f32_tuple(self, values: Sequence[float]) -> None:
        if values:
            self._buf.write(struct.pack(f"<{len(values)}f", *values))

    def write_u32_tuple(self, values: Sequence[int]) -> None:
        if values:
            self._buf.write(struct.pack(f"<{len(values)}I", *values))

    def write_pointer_bytes(self, data: Optional[bytes]) -> None:
        """Archive::transferPointer write path (rts.dll 0x10001EA0)."""
        if data is None or len(data) == 0:
            self.write_u32(0)
            return
        self.write_u32(len(data))
        self.write_bytes(data)

    def write_pointer_only(self, byte_count: int) -> None:
        """Archive::transferPointerButNotData write path (rts.dll 0x10001F50)."""
        self.write_u32(byte_count)

    def write_string(self, text: Optional[str]) -> None:
        """Archive::transferString write path (rts.dll 0x10001E60)."""
        if text is None:
            self.write_u32(0)
            return
        raw = text.encode("latin-1") + b"\x00"
        self.write_u32(len(raw))
        self.write_bytes(raw)

    def write_double_array(self, values: Optional[Sequence[float]]) -> None:
        if values is None or len(values) == 0:
            self.write_u32(0)
            return
        self.write_u32(len(values) * 8)
        self._buf.write(struct.pack(f"<{len(values)}d", *values))

    def write_u32_array(self, values: Optional[Sequence[int]]) -> None:
        if values is None or len(values) == 0:
            self.write_u32(0)
            return
        self.write_u32(len(values) * 4)
        self._buf.write(struct.pack(f"<{len(values)}I", *values))

    def write_object(self, obj: Optional["Descriptor"]) -> None:
        """Archive::transferPersistentObject write path (rts.dll 0x10002000)."""
        if obj is None:
            self.write_u32(0)
            return
        key = id(obj)
        existing = self.obj_to_id.get(key)
        if existing is not None:
            self.write_u32(existing)
            return

        obj_id = self.next_identifier
        self.next_identifier += 1
        self.write_u32(obj_id)

        class_name = obj.CLASS_NAME
        class_id = self.name_to_class_id.get(class_name)
        if class_id is None:
            class_id = self.next_identifier
            self.next_identifier += 1
            self.write_u32(class_id)
            self.write_string(class_name)
            self.name_to_class_id[class_name] = class_id
        else:
            self.write_u32(class_id)

        self.obj_to_id[key] = obj_id
        obj.write(self)


# ---------------------------------------------------------------------------
# Descriptor base classes and full NR2003 3DO descriptor hierarchy
# ---------------------------------------------------------------------------

DESCRIPTOR_REGISTRY: Dict[str, type] = {}


def register_descriptor(cls: type) -> type:
    DESCRIPTOR_REGISTRY[cls.CLASS_NAME] = cls
    return cls


class Descriptor:
    """Base NodeDescriptor (config.exe 0x00413290)."""

    CLASS_NAME = "NodeDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        self._obj_id: int = 0
        self.node_version: int = 1
        self.name: Optional[str] = name

    def _read_node_base(self, r: ArchiveReader) -> None:
        self.node_version = r.read_u32()
        if self.node_version != 1:
            raise ArchiveError(
                f"{self.CLASS_NAME}: unexpected NodeDescriptor version {self.node_version}"
            )
        self.name = r.read_string()

    def _write_node_base(self, w: ArchiveWriter) -> None:
        w.write_u32(self.node_version)
        w.write_string(self.name)

    def read(self, r: ArchiveReader) -> None:
        self._read_node_base(r)

    def write(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)

    def children(self) -> List[Tuple[str, Optional["Descriptor"]]]:
        return []

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        return {
            "class": self.CLASS_NAME,
            "name": self.name,
            "node_version": self.node_version,
        }

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        self.name = d.get("name")
        self.node_version = int(d.get("node_version", 1))


class SceneBaseDescriptor(Descriptor):
    """SceneBase (config.exe 0x004132F0): NodeDescriptor + version(1)."""

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.scene_version: int = 1

    def _read_scene_base(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.scene_version = r.read_u32()
        if self.scene_version != 1:
            raise ArchiveError(
                f"{self.CLASS_NAME}: unexpected SceneBase version {self.scene_version}"
            )

    def _write_scene_base(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_u32(self.scene_version)


class TransformBaseDescriptor(SceneBaseDescriptor):
    """TransformBase (config.exe 0x00413350): SceneBase + version(1) + 6 doubles bounds."""

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.transform_base_version: int = 1
        self.bounds: List[float] = [0.0, 0.0, 0.0, 0.0, 0.0, 0.0]

    def _read_transform_base(self, r: ArchiveReader) -> None:
        self._read_scene_base(r)
        self.transform_base_version = r.read_u32()
        if self.transform_base_version != 1:
            raise ArchiveError(
                f"{self.CLASS_NAME}: unexpected TransformBase version {self.transform_base_version}"
            )
        self.bounds = r.read_f64_tuple(6)

    def _write_transform_base(self, w: ArchiveWriter) -> None:
        self._write_scene_base(w)
        w.write_u32(self.transform_base_version)
        w.write_f64_tuple(self.bounds)


# --- Scene graph nodes ---

@register_descriptor
class EmptyDescriptor(Descriptor):
    """EmptyDescriptor (config.exe 0x00416570)."""

    CLASS_NAME = "EmptyDescriptor"


@register_descriptor
class GroupDescriptor(TransformBaseDescriptor):
    """GroupDescriptor (config.exe 0x004133C0)."""

    CLASS_NAME = "GroupDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.child_count: int = 0
        self.has_child_array: bool = False
        self.child_nodes: List[Optional[Descriptor]] = []

    def read(self, r: ArchiveReader) -> None:
        self._read_transform_base(r)
        self.version = r.read_u32()
        self.child_count = r.read_u32()
        arr_bytes = r.read_pointer_only()
        self.has_child_array = arr_bytes != 0
        self.child_nodes = []
        if self.has_child_array:
            for _ in range(self.child_count):
                self.child_nodes.append(r.read_object())

    def write(self, w: ArchiveWriter) -> None:
        self._write_transform_base(w)
        w.write_u32(self.version)
        count = len(self.child_nodes) if self.has_child_array else self.child_count
        w.write_u32(count)
        if self.has_child_array and count > 0:
            w.write_pointer_only(count * 4)
            for child in self.child_nodes:
                w.write_object(child)
        else:
            w.write_pointer_only(0)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [(f"[{i}]", c) for i, c in enumerate(self.child_nodes)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "bounds": self.bounds,
            "version": self.version,
            "child_count": self.child_count,
            "has_child_array": self.has_child_array,
            "children": [ctx.ref(c) for c in self.child_nodes],
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.bounds = [float(x) for x in d.get("bounds", [0.0] * 6)]
        self.version = int(d.get("version", 1))
        self.child_nodes = [ctx.resolve(c) for c in d.get("children", [])]
        self.child_count = int(d.get("child_count", len(self.child_nodes)))
        self.has_child_array = bool(d.get("has_child_array", len(self.child_nodes) > 0))


@register_descriptor
class LodSwitchDescriptor(TransformBaseDescriptor):
    """LodSwitchDescriptor (config.exe 0x00413480)."""

    CLASS_NAME = "LodSwitchDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 2
        self.child_count: int = 0
        self.center: List[float] = [0.0, 0.0, 0.0]
        self.flag: int = 0
        self.distances: Optional[List[float]] = []
        self.has_child_array: bool = False
        self.child_nodes: List[Optional[Descriptor]] = []

    def read(self, r: ArchiveReader) -> None:
        self._read_transform_base(r)
        self.version = r.read_i32()
        if self.version > 2:
            raise ArchiveError(f"Unsupported LodSwitchDescriptor version {self.version}")
        self.child_count = r.read_u32()
        self.center = r.read_f64_tuple(3)
        if self.version > 1:
            self.flag = r.read_u8()
        else:
            self.flag = 0
        self.distances = r.read_double_array()
        arr_bytes = r.read_pointer_only()
        self.has_child_array = arr_bytes != 0
        self.child_nodes = []
        if self.has_child_array:
            for _ in range(self.child_count):
                self.child_nodes.append(r.read_object())

    def write(self, w: ArchiveWriter) -> None:
        self._write_transform_base(w)
        w.write_i32(self.version)
        count = len(self.child_nodes) if self.has_child_array else self.child_count
        w.write_u32(count)
        w.write_f64_tuple(self.center)
        if self.version > 1:
            w.write_u8(self.flag)
        w.write_double_array(self.distances)
        if self.has_child_array and count > 0:
            w.write_pointer_only(count * 4)
            for child in self.child_nodes:
                w.write_object(child)
        else:
            w.write_pointer_only(0)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        out: List[Tuple[str, Optional[Descriptor]]] = []
        dists = self.distances or []
        for i, c in enumerate(self.child_nodes):
            label = f"lod[{i}] (dist={dists[i]:g})" if i < len(dists) else f"lod[{i}]"
            out.append((label, c))
        return out

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "bounds": self.bounds,
            "version": self.version,
            "child_count": self.child_count,
            "center": self.center,
            "flag": self.flag,
            "distances": self.distances,
            "has_child_array": self.has_child_array,
            "children": [ctx.ref(c) for c in self.child_nodes],
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.bounds = [float(x) for x in d.get("bounds", [0.0] * 6)]
        self.version = int(d.get("version", 2))
        self.center = [float(x) for x in d.get("center", [0.0, 0.0, 0.0])]
        self.flag = int(d.get("flag", 0))
        raw_dist = d.get("distances")
        self.distances = None if raw_dist is None else [float(x) for x in raw_dist]
        self.child_nodes = [ctx.resolve(c) for c in d.get("children", [])]
        self.child_count = int(d.get("child_count", len(self.child_nodes)))
        self.has_child_array = bool(d.get("has_child_array", len(self.child_nodes) > 0))


@register_descriptor
class StateSwitchDescriptor(TransformBaseDescriptor):
    """StateSwitchDescriptor (config.exe 0x004135D0)."""

    CLASS_NAME = "StateSwitchDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 2
        self.variable_name: Optional[str] = None
        self.flag: int = 0
        self.child_count: int = 0
        self.default_value: float = 0.0
        self.thresholds: Optional[List[float]] = []
        self.has_child_array: bool = False
        self.child_nodes: List[Optional[Descriptor]] = []

    def read(self, r: ArchiveReader) -> None:
        self._read_transform_base(r)
        self.version = r.read_i32()
        if self.version < 1:
            raise ArchiveError(f"Unsupported StateSwitchDescriptor version {self.version}")
        self.variable_name = r.read_string()
        if self.version >= 2:
            self.flag = r.read_u8()
        else:
            self.flag = 0
        self.child_count = r.read_u32()
        self.default_value = r.read_f64()
        self.thresholds = r.read_double_array()
        arr_bytes = r.read_pointer_only()
        self.has_child_array = arr_bytes != 0
        self.child_nodes = []
        if self.has_child_array:
            for _ in range(self.child_count):
                self.child_nodes.append(r.read_object())

    def write(self, w: ArchiveWriter) -> None:
        self._write_transform_base(w)
        w.write_i32(self.version)
        w.write_string(self.variable_name)
        if self.version >= 2:
            w.write_u8(self.flag)
        count = len(self.child_nodes) if self.has_child_array else self.child_count
        w.write_u32(count)
        w.write_f64(self.default_value)
        w.write_double_array(self.thresholds)
        if self.has_child_array and count > 0:
            w.write_pointer_only(count * 4)
            for child in self.child_nodes:
                w.write_object(child)
        else:
            w.write_pointer_only(0)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        out: List[Tuple[str, Optional[Descriptor]]] = []
        th = self.thresholds or []
        var = self.variable_name or "state"
        for i, c in enumerate(self.child_nodes):
            if i + 1 < len(th):
                label = f"{var}[{i}] ({th[i]:g}..{th[i + 1]:g})"
            else:
                label = f"{var}[{i}]"
            out.append((label, c))
        return out

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "bounds": self.bounds,
            "version": self.version,
            "variable_name": self.variable_name,
            "flag": self.flag,
            "child_count": self.child_count,
            "default_value": self.default_value,
            "thresholds": self.thresholds,
            "has_child_array": self.has_child_array,
            "children": [ctx.ref(c) for c in self.child_nodes],
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.bounds = [float(x) for x in d.get("bounds", [0.0] * 6)]
        self.version = int(d.get("version", 2))
        self.variable_name = d.get("variable_name")
        self.flag = int(d.get("flag", 0))
        self.default_value = float(d.get("default_value", 0.0))
        raw_th = d.get("thresholds")
        self.thresholds = None if raw_th is None else [float(x) for x in raw_th]
        self.child_nodes = [ctx.resolve(c) for c in d.get("children", [])]
        self.child_count = int(d.get("child_count", len(self.child_nodes)))
        self.has_child_array = bool(d.get("has_child_array", len(self.child_nodes) > 0))


@register_descriptor
class TransformDescriptor(TransformBaseDescriptor):
    """TransformDescriptor (config.exe 0x00413780)."""

    CLASS_NAME = "TransformDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.translation: List[float] = [0.0, 0.0, 0.0]
        self.euler: List[float] = [0.0, 0.0, 0.0]
        self.child: Optional[Descriptor] = None

    def _read_transform_body(self, r: ArchiveReader) -> None:
        self._read_transform_base(r)
        self.version = r.read_u32()
        vals = r.read_f64_tuple(6)
        self.translation = vals[:3]
        self.euler = vals[3:]
        self.child = r.read_object()

    def _write_transform_body(self, w: ArchiveWriter) -> None:
        self._write_transform_base(w)
        w.write_u32(self.version)
        w.write_f64_tuple(self.translation)
        w.write_f64_tuple(self.euler)
        w.write_object(self.child)

    def read(self, r: ArchiveReader) -> None:
        self._read_transform_body(r)

    def write(self, w: ArchiveWriter) -> None:
        self._write_transform_body(w)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("child", self.child)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "bounds": self.bounds,
            "version": self.version,
            "translation": self.translation,
            "euler": self.euler,
            "child": ctx.ref(self.child),
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.bounds = [float(x) for x in d.get("bounds", [0.0] * 6)]
        self.version = int(d.get("version", 1))
        self.translation = [float(x) for x in d.get("translation", [0.0, 0.0, 0.0])]
        self.euler = [float(x) for x in d.get("euler", [0.0, 0.0, 0.0])]
        self.child = ctx.resolve(d.get("child"))


@register_descriptor
class BillboardDescriptor(TransformDescriptor):
    """BillboardDescriptor (config.exe 0x00413910)."""

    CLASS_NAME = "BillboardDescriptor"


@register_descriptor
class AnimatedTransformDescriptor(TransformDescriptor):
    """AnimatedTransformDescriptor (config.exe 0x00413870)."""

    CLASS_NAME = "AnimatedTransformDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.anim_version: int = 1
        self.scalar_name: Optional[str] = None
        self.key_count: int = 0
        # Each key is (time_i32, qx, qy, qz, qw, tx, ty, tz) = 32 bytes.
        self.keys: Optional[List[Dict[str, Any]]] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_transform_body(r)
        self.anim_version = r.read_u32()
        self.scalar_name = r.read_string()
        self.key_count = r.read_u32()
        raw = r.read_pointer_bytes()
        if raw is None:
            self.keys = None
        else:
            count = len(raw) // 32
            self.keys = []
            for i in range(count):
                t, qx, qy, qz, qw, tx, ty, tz = struct.unpack_from("<ifffffff", raw, i * 32)
                self.keys.append({
                    "time": t,
                    "rotation": [qx, qy, qz, qw],
                    "translation": [tx, ty, tz],
                })

    def write(self, w: ArchiveWriter) -> None:
        self._write_transform_body(w)
        w.write_u32(self.anim_version)
        w.write_string(self.scalar_name)
        count = len(self.keys) if self.keys is not None else self.key_count
        w.write_u32(count)
        if self.keys is None or len(self.keys) == 0:
            w.write_pointer_bytes(None)
        else:
            chunks = []
            for k in self.keys:
                rot = k["rotation"]
                tr = k["translation"]
                chunks.append(struct.pack(
                    "<ifffffff",
                    int(k["time"]),
                    float(rot[0]), float(rot[1]), float(rot[2]), float(rot[3]),
                    float(tr[0]), float(tr[1]), float(tr[2]),
                ))
            w.write_pointer_bytes(b"".join(chunks))

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "anim_version": self.anim_version,
            "scalar_name": self.scalar_name,
            "key_count": self.key_count,
            "keys": self.keys,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.anim_version = int(d.get("anim_version", 1))
        self.scalar_name = d.get("scalar_name")
        self.keys = d.get("keys")
        self.key_count = int(d.get("key_count", len(self.keys) if self.keys else 0))


@register_descriptor
class SelfLightingDescriptor(TransformBaseDescriptor):
    """SelfLightingDescriptor (config.exe 0x00413A00)."""

    CLASS_NAME = "SelfLightingDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.flags: List[int] = [0, 0, 0]
        self.params: List[float] = [0.0] * 9
        self.child: Optional[Descriptor] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_transform_base(r)
        self.version = r.read_u32()
        self.flags = [r.read_u8(), r.read_u8(), r.read_u8()]
        self.params = r.read_f64_tuple(9)
        self.child = r.read_object()

    def write(self, w: ArchiveWriter) -> None:
        self._write_transform_base(w)
        w.write_u32(self.version)
        for b in self.flags:
            w.write_u8(b)
        w.write_f64_tuple(self.params)
        w.write_object(self.child)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("child", self.child)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "bounds": self.bounds,
            "version": self.version,
            "flags": self.flags,
            "params": self.params,
            "child": ctx.ref(self.child),
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.bounds = [float(x) for x in d.get("bounds", [0.0] * 6)]
        self.version = int(d.get("version", 1))
        self.flags = [int(x) for x in d.get("flags", [0, 0, 0])]
        self.params = [float(x) for x in d.get("params", [0.0] * 9)]
        self.child = ctx.resolve(d.get("child"))


@register_descriptor
class AppNodeDescriptor(TransformBaseDescriptor):
    """AppNodeDescriptor (config.exe 0x00416590)."""

    CLASS_NAME = "AppNodeDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.app_type: int = 0
        self.payload: bytes = b""
        self.child: Optional[Descriptor] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_transform_base(r)
        self.version = r.read_u32()
        self.app_type = r.read_u32()
        size = r.read_u32()
        self.payload = r.read_bytes(size) if size > 0 else b""
        self.child = r.read_object()

    def write(self, w: ArchiveWriter) -> None:
        self._write_transform_base(w)
        w.write_u32(self.version)
        w.write_u32(self.app_type)
        w.write_u32(len(self.payload))
        if self.payload:
            w.write_bytes(self.payload)
        w.write_object(self.child)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("child", self.child)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "bounds": self.bounds,
            "version": self.version,
            "app_type": self.app_type,
            "payload_b64": base64.b64encode(self.payload).decode("ascii"),
            "child": ctx.ref(self.child),
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.bounds = [float(x) for x in d.get("bounds", [0.0] * 6)]
        self.version = int(d.get("version", 1))
        self.app_type = int(d.get("app_type", 0))
        self.payload = base64.b64decode(d.get("payload_b64", ""))
        self.child = ctx.resolve(d.get("child"))


# --- Shapes, Materials, Textures, Lights, Portals ---

@register_descriptor
class ShapeDescriptor(SceneBaseDescriptor):
    """ShapeDescriptor (config.exe 0x00415F40)."""

    CLASS_NAME = "ShapeDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.appearance: Optional[Descriptor] = None
        self.geometry: Optional[Descriptor] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_scene_base(r)
        self.version = r.read_u32()
        self.appearance = r.read_object()
        self.geometry = r.read_object()

    def write(self, w: ArchiveWriter) -> None:
        self._write_scene_base(w)
        w.write_u32(self.version)
        w.write_object(self.appearance)
        w.write_object(self.geometry)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("appearance", self.appearance), ("geometry", self.geometry)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "appearance": ctx.ref(self.appearance),
            "geometry": ctx.ref(self.geometry),
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 1))
        self.appearance = ctx.resolve(d.get("appearance"))
        self.geometry = ctx.resolve(d.get("geometry"))


@register_descriptor
class TextureDescriptor(Descriptor):
    """TextureDescriptor (NR2003.exe 0x005E29E0 / config.exe 0x00415970)."""

    CLASS_NAME = "TextureDescriptor"

    def __init__(self, name: Optional[str] = None, filename: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 2
        self.filename: Optional[str] = filename
        self.flag: int = 0

    def read(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.version = r.read_i32()
        self.filename = r.read_string()
        if self.version >= 2:
            self.flag = r.read_u8()
        else:
            self.flag = 0

    def write(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_i32(self.version)
        w.write_string(self.filename)
        if self.version >= 2:
            w.write_u8(self.flag)

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "filename": self.filename,
            "flag": self.flag,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 2))
        self.filename = d.get("filename")
        self.flag = int(d.get("flag", 0))


@register_descriptor
class AppearanceDescriptor(Descriptor):
    """AppearanceDescriptor (NR2003.exe 0x005E2DF0 / config.exe 0x00415D80)."""

    CLASS_NAME = "AppearanceDescriptor"
    TEX_SLOTS = (
        "base_texture",
        "detail_texture",
        "light_map",
        "bump_map",
        "environment_map",
        "specular_map",
        "morph_texture",
    )

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 2
        self.textures: List[Optional[Descriptor]] = [None] * 7
        self.ambient: List[float] = [0.2, 0.2, 0.2]
        self.diffuse: List[float] = [0.8, 0.8, 0.8]
        self.specular: List[float] = [0.0, 0.0, 0.0]
        self.shininess: float = 0.0
        self.reflectivity: float = 0.0
        self.opacity: float = 1.0
        self.flags: int = 0

    def read(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.version = r.read_i32()
        if self.version > 2:
            raise ArchiveError(f"Unsupported AppearanceDescriptor version {self.version}")
        self.textures = [r.read_object() for _ in range(6)]
        if self.version >= 2:
            self.textures.append(r.read_object())
        else:
            self.textures.append(None)
        self.ambient = r.read_f64_tuple(3)
        self.diffuse = r.read_f64_tuple(3)
        self.specular = r.read_f64_tuple(3)
        self.shininess = r.read_f64()
        self.reflectivity = r.read_f64()
        self.opacity = r.read_f64()
        self.flags = r.read_u32()

    def write(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_i32(self.version)
        for i in range(6):
            w.write_object(self.textures[i] if i < len(self.textures) else None)
        if self.version >= 2:
            w.write_object(self.textures[6] if len(self.textures) > 6 else None)
        w.write_f64_tuple(self.ambient)
        w.write_f64_tuple(self.diffuse)
        w.write_f64_tuple(self.specular)
        w.write_f64(self.shininess)
        w.write_f64(self.reflectivity)
        w.write_f64(self.opacity)
        w.write_u32(self.flags)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [
            (slot, tex)
            for slot, tex in zip(self.TEX_SLOTS, self.textures)
            if tex is not None
        ]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "textures": {
                slot: ctx.ref(self.textures[i])
                for i, slot in enumerate(self.TEX_SLOTS)
            },
            "ambient": self.ambient,
            "diffuse": self.diffuse,
            "specular": self.specular,
            "shininess": self.shininess,
            "reflectivity": self.reflectivity,
            "opacity": self.opacity,
            "flags": self.flags,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 2))
        tex_map = d.get("textures", {})
        self.textures = [ctx.resolve(tex_map.get(slot)) for slot in self.TEX_SLOTS]
        self.ambient = [float(x) for x in d.get("ambient", [0.2, 0.2, 0.2])]
        self.diffuse = [float(x) for x in d.get("diffuse", [0.8, 0.8, 0.8])]
        self.specular = [float(x) for x in d.get("specular", [0.0, 0.0, 0.0])]
        self.shininess = float(d.get("shininess", 0.0))
        self.reflectivity = float(d.get("reflectivity", 0.0))
        self.opacity = float(d.get("opacity", 1.0))
        self.flags = int(d.get("flags", 0))


@register_descriptor
class PointLightDescriptor(SceneBaseDescriptor):
    """PointLightDescriptor (config.exe 0x00415FC0)."""

    CLASS_NAME = "PointLightDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 3
        self.range_value: float = 4.0
        self.legacy_color: Optional[List[float]] = None
        self.diffuse: List[float] = [1.0, 1.0, 1.0]
        self.ambient: List[float] = [0.0, 0.0, 0.0]
        self.position: List[float] = [0.0, 0.0, 0.0]

    def read(self, r: ArchiveReader) -> None:
        self._read_scene_base(r)
        self.version = r.read_i32()
        if self.version >= 2:
            self.range_value = r.read_f64()
        else:
            self.range_value = 4.0
        if self.version < 3:
            self.legacy_color = r.read_f64_tuple(6)
            col = self.legacy_color
            self.diffuse = [col[0] * col[4], col[1] * col[4], col[2] * col[4]]
            self.ambient = [col[0] * col[5], col[1] * col[5], col[2] * col[5]]
        else:
            self.legacy_color = None
            self.diffuse = r.read_f32_tuple(3)
            self.ambient = r.read_f32_tuple(3)
        self.position = r.read_f64_tuple(3)

    def write(self, w: ArchiveWriter) -> None:
        self._write_scene_base(w)
        w.write_i32(self.version)
        if self.version >= 2:
            w.write_f64(self.range_value)
        if self.version < 3:
            vals = self.legacy_color or [1.0, 1.0, 1.0, 1.0, 1.0, 0.0]
            w.write_f64_tuple(vals)
        else:
            w.write_f32_tuple(self.diffuse)
            w.write_f32_tuple(self.ambient)
        w.write_f64_tuple(self.position)

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "range": self.range_value,
            "legacy_color": self.legacy_color,
            "diffuse": self.diffuse,
            "ambient": self.ambient,
            "position": self.position,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 3))
        self.range_value = float(d.get("range", 4.0))
        lc = d.get("legacy_color")
        self.legacy_color = None if lc is None else [float(x) for x in lc]
        self.diffuse = [float(x) for x in d.get("diffuse", [1.0, 1.0, 1.0])]
        self.ambient = [float(x) for x in d.get("ambient", [0.0, 0.0, 0.0])]
        self.position = [float(x) for x in d.get("position", [0.0, 0.0, 0.0])]


@register_descriptor
class InfiniteLightDescriptor(SceneBaseDescriptor):
    """InfiniteLightDescriptor (config.exe 0x00416140)."""

    CLASS_NAME = "InfiniteLightDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 2
        self.legacy_color: Optional[List[float]] = None
        self.diffuse: List[float] = [1.0, 1.0, 1.0]
        self.ambient: List[float] = [0.0, 0.0, 0.0]
        self.direction: List[float] = [0.0, 0.0, 1.0]

    def read(self, r: ArchiveReader) -> None:
        self._read_scene_base(r)
        self.version = r.read_i32()
        if self.version < 2:
            self.legacy_color = r.read_f64_tuple(6)
            col = self.legacy_color
            self.diffuse = [col[0] * col[4], col[1] * col[4], col[2] * col[4]]
            self.ambient = [col[0] * col[5], col[1] * col[5], col[2] * col[5]]
        else:
            self.legacy_color = None
            self.diffuse = r.read_f32_tuple(3)
            self.ambient = r.read_f32_tuple(3)
        self.direction = r.read_f64_tuple(3)

    def write(self, w: ArchiveWriter) -> None:
        self._write_scene_base(w)
        w.write_i32(self.version)
        if self.version < 2:
            vals = self.legacy_color or [1.0, 1.0, 1.0, 1.0, 1.0, 0.0]
            w.write_f64_tuple(vals)
        else:
            w.write_f32_tuple(self.diffuse)
            w.write_f32_tuple(self.ambient)
        w.write_f64_tuple(self.direction)

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "legacy_color": self.legacy_color,
            "diffuse": self.diffuse,
            "ambient": self.ambient,
            "direction": self.direction,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 2))
        lc = d.get("legacy_color")
        self.legacy_color = None if lc is None else [float(x) for x in lc]
        self.diffuse = [float(x) for x in d.get("diffuse", [1.0, 1.0, 1.0])]
        self.ambient = [float(x) for x in d.get("ambient", [0.0, 0.0, 0.0])]
        self.direction = [float(x) for x in d.get("direction", [0.0, 0.0, 1.0])]


@register_descriptor
class PortalDescriptor(SceneBaseDescriptor):
    """PortalDescriptor (config.exe 0x00416290)."""

    CLASS_NAME = "PortalDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.child: Optional[Descriptor] = None
        self.index_count: int = 0
        self.indices: Optional[List[int]] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_scene_base(r)
        self.version = r.read_u32()
        self.child = r.read_object()
        self.index_count = r.read_u32()
        self.indices = r.read_u32_array()

    def write(self, w: ArchiveWriter) -> None:
        self._write_scene_base(w)
        w.write_u32(self.version)
        w.write_object(self.child)
        count = len(self.indices) if self.indices is not None else self.index_count
        w.write_u32(count)
        w.write_u32_array(self.indices)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("child", self.child)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "child": ctx.ref(self.child),
            "index_count": self.index_count,
            "indices": self.indices if ctx.include_geometry else None,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 1))
        self.child = ctx.resolve(d.get("child"))
        raw = d.get("indices")
        self.indices = None if raw is None else [int(x) for x in raw]
        self.index_count = int(d.get("index_count", len(self.indices) if self.indices else 0))


# --- Geometry and Primitives ---

@register_descriptor
class GeometryDescriptor(Descriptor):
    """GeometryDescriptor (config.exe 0x004158F0)."""

    CLASS_NAME = "GeometryDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.vertex_list: Optional[Descriptor] = None
        self.primitives: Optional[Descriptor] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.version = r.read_u32()
        self.vertex_list = r.read_object()
        self.primitives = r.read_object()

    def write(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_u32(self.version)
        w.write_object(self.vertex_list)
        w.write_object(self.primitives)

    def iter_primitives(self) -> List["PrimitiveBaseDescriptor"]:
        out: List[PrimitiveBaseDescriptor] = []
        cur = self.primitives
        seen = set()
        while isinstance(cur, PrimitiveBaseDescriptor) and id(cur) not in seen:
            seen.add(id(cur))
            out.append(cur)
            cur = cur.next_prim
        return out

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("vertex_list", self.vertex_list), ("primitives", self.primitives)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "vertex_list": ctx.ref(self.vertex_list),
            "primitives": ctx.ref(self.primitives),
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 1))
        self.vertex_list = ctx.resolve(d.get("vertex_list"))
        self.primitives = ctx.resolve(d.get("primitives"))


class PrimitiveBaseDescriptor(Descriptor):
    """PrimitiveBase (config.exe 0x00415580): NodeDescriptor + v1 + next_prim."""

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.prim_base_version: int = 1
        self.next_prim: Optional[Descriptor] = None

    def _read_prim_base(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.prim_base_version = r.read_u32()
        self.next_prim = r.read_object()

    def _write_prim_base(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_u32(self.prim_base_version)
        w.write_object(self.next_prim)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("next", self.next_prim)] if self.next_prim is not None else []

    def triangulate(self) -> List[Tuple[int, int, int]]:
        return []


class IndexedPrimitiveDescriptor(PrimitiveBaseDescriptor):
    """Shared serialization for TriList / TriStrip / TriFan (config.exe 0x004155F0..0x00415730)."""

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.index_count: int = 0
        self.indices: Optional[List[int]] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_prim_base(r)
        self.version = r.read_u32()
        self.index_count = r.read_u32()
        self.indices = r.read_u32_array()

    def write(self, w: ArchiveWriter) -> None:
        self._write_prim_base(w)
        w.write_u32(self.version)
        count = len(self.indices) if self.indices is not None else self.index_count
        w.write_u32(count)
        w.write_u32_array(self.indices)

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "prim_base_version": self.prim_base_version,
            "next": ctx.ref(self.next_prim),
            "version": self.version,
            "index_count": self.index_count,
            "indices": self.indices if ctx.include_geometry else None,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.prim_base_version = int(d.get("prim_base_version", 1))
        self.next_prim = ctx.resolve(d.get("next"))
        self.version = int(d.get("version", 1))
        raw = d.get("indices")
        self.indices = None if raw is None else [int(x) for x in raw]
        self.index_count = int(d.get("index_count", len(self.indices) if self.indices else 0))


@register_descriptor
class TriListDescriptor(IndexedPrimitiveDescriptor):
    """TriListDescriptor (config.exe 0x004115E0 / 0x00415730)."""

    CLASS_NAME = "TriListDescriptor"

    def triangulate(self) -> List[Tuple[int, int, int]]:
        idx = self.indices or []
        out: List[Tuple[int, int, int]] = []
        for i in range(0, len(idx) - 2, 3):
            a, b, c = idx[i], idx[i + 1], idx[i + 2]
            if a != b and b != c and a != c:
                out.append((a, b, c))
        return out


@register_descriptor
class TriStripDescriptor(IndexedPrimitiveDescriptor):
    """TriStripDescriptor (config.exe 0x00411270 / 0x004155F0)."""

    CLASS_NAME = "TriStripDescriptor"

    def triangulate(self) -> List[Tuple[int, int, int]]:
        # Exact alternating winding from visit_tri_strip_00411270:
        # second starts at 2 -> (idx[0], idx[2], idx[1]), then (idx[1], idx[2], idx[3]), ...
        idx = self.indices or []
        out: List[Tuple[int, int, int]] = []
        second = 2
        for i in range(len(idx) - 2):
            a = idx[i]
            c = idx[i + (3 - second)]
            if a != c:
                b = idx[i + second]
                if a != b and b != c:
                    out.append((a, b, c))
            second = 3 - second
        return out


@register_descriptor
class TriFanDescriptor(IndexedPrimitiveDescriptor):
    """TriFanDescriptor (config.exe 0x00411440 / 0x00415690)."""

    CLASS_NAME = "TriFanDescriptor"

    def triangulate(self) -> List[Tuple[int, int, int]]:
        idx = self.indices or []
        if len(idx) < 3:
            return []
        root = idx[0]
        out: List[Tuple[int, int, int]] = []
        for i in range(1, len(idx) - 1):
            a, b, c = root, idx[i], idx[i + 1]
            if a != b and b != c and a != c:
                out.append((a, b, c))
        return out


@register_descriptor
class BiCubicPatchDescriptor(PrimitiveBaseDescriptor):
    """BiCubicPatchDescriptor (config.exe 0x00415870)."""

    CLASS_NAME = "BiCubicPatchDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.control_indices: List[int] = [0] * 16
        self.pair_a: bytes = b"\x00" * 8
        self.pair_b: bytes = b"\x00" * 8
        self.quad_a: bytes = b"\x00" * 16
        self.quad_b: bytes = b"\x00" * 16

    def read(self, r: ArchiveReader) -> None:
        self._read_prim_base(r)
        self.version = r.read_u32()
        self.control_indices = r.read_u32_tuple(16)
        self.pair_a = r.read_bytes(8)
        self.pair_b = r.read_bytes(8)
        self.quad_a = r.read_bytes(16)
        self.quad_b = r.read_bytes(16)

    def write(self, w: ArchiveWriter) -> None:
        self._write_prim_base(w)
        w.write_u32(self.version)
        w.write_u32_tuple(self.control_indices)
        w.write_bytes(self.pair_a)
        w.write_bytes(self.pair_b)
        w.write_bytes(self.quad_a)
        w.write_bytes(self.quad_b)

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "prim_base_version": self.prim_base_version,
            "next": ctx.ref(self.next_prim),
            "version": self.version,
            "control_indices": self.control_indices,
            "pair_a_b64": base64.b64encode(self.pair_a).decode("ascii"),
            "pair_b_b64": base64.b64encode(self.pair_b).decode("ascii"),
            "quad_a_b64": base64.b64encode(self.quad_a).decode("ascii"),
            "quad_b_b64": base64.b64encode(self.quad_b).decode("ascii"),
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.prim_base_version = int(d.get("prim_base_version", 1))
        self.next_prim = ctx.resolve(d.get("next"))
        self.version = int(d.get("version", 1))
        self.control_indices = [int(x) for x in d.get("control_indices", [0] * 16)]
        self.pair_a = base64.b64decode(d.get("pair_a_b64", ""))
        self.pair_b = base64.b64decode(d.get("pair_b_b64", ""))
        self.quad_a = base64.b64decode(d.get("quad_a_b64", ""))
        self.quad_b = base64.b64decode(d.get("quad_b_b64", ""))


# --- Vertex Lists & Texture Channels ---

class VertexChannelsData:
    """Embedded 24-slot VertexChannels block (server.exe 0x005E0750 / config.exe 0x00413BD0)."""

    def __init__(self) -> None:
        self.version: int = 3
        self.slots: List[Optional[List[float]]] = [None] * 24

    def read(self, r: ArchiveReader) -> None:
        self.version = r.read_i32()
        if self.version > 3:
            raise ArchiveError(f"Unsupported VertexChannels version {self.version}")
        self.slots = [None] * 24
        for i in range(4):
            self.slots[i] = r.read_double_array()
        start = 8 if self.version < 3 else 4
        for i in range(start, 24):
            self.slots[i] = r.read_double_array()

    def write(self, w: ArchiveWriter) -> None:
        w.write_i32(self.version)
        for i in range(4):
            w.write_double_array(self.slots[i])
        start = 8 if self.version < 3 else 4
        for i in range(start, 24):
            w.write_double_array(self.slots[i])

    def to_dict(self, include_geometry: bool) -> Dict[str, Any]:
        if include_geometry:
            return {"version": self.version, "slots": self.slots}
        return {
            "version": self.version,
            "present_slots": [i for i, s in enumerate(self.slots) if s is not None],
        }

    def from_dict(self, d: Dict[str, Any]) -> None:
        self.version = int(d.get("version", 3))
        raw = d.get("slots")
        if raw is not None:
            self.slots = [
                None if s is None else [float(v) for v in s] for s in raw
            ]
            while len(self.slots) < 24:
                self.slots.append(None)
        else:
            self.slots = [None] * 24


class VertexListBaseDescriptor(Descriptor):
    """VertexListDescriptor base (config.exe 0x00413B70)."""

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.vl_base_version: int = 1

    def _read_vl_base(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.vl_base_version = r.read_u32()

    def _write_vl_base(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_u32(self.vl_base_version)

    def get_positions(self) -> List[Tuple[float, float, float]]:
        return []

    def get_normals(self) -> Optional[List[Tuple[float, float, float]]]:
        return None

    def get_uvs(self) -> Optional[List[Tuple[float, float]]]:
        return None


@register_descriptor
class TextureCoordsDescriptor(Descriptor):
    """TextureCoordsDescriptor (config.exe 0x00413E60)."""

    CLASS_NAME = "TextureCoordsDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.vertex_count: int = 0
        self.channels = VertexChannelsData()

    def read(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.version = r.read_u32()
        self.vertex_count = r.read_u32()
        self.channels.read(r)

    def write(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_u32(self.version)
        w.write_u32(self.vertex_count)
        self.channels.write(w)

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "vertex_count": self.vertex_count,
            "channels": self.channels.to_dict(ctx.include_geometry),
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 1))
        self.vertex_count = int(d.get("vertex_count", 0))
        self.channels.from_dict(d.get("channels", {}))


@register_descriptor
class PlainVertexListDescriptor(VertexListBaseDescriptor):
    """PlainVertexListDescriptor (server.exe 0x005E0D00 / config.exe 0x00414180)."""

    CLASS_NAME = "PlainVertexListDescriptor"
    PLANE_NAMES = ("x", "y", "z", "w", "nx", "ny", "nz")

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.vertex_count: int = 0
        # 7 optional double arrays: x, y, z, w, nx, ny, nz
        self.planes: List[Optional[List[float]]] = [None] * 7
        self.channels = VertexChannelsData()

    def read(self, r: ArchiveReader) -> None:
        self._read_vl_base(r)
        self.version = r.read_u32()
        self.vertex_count = r.read_u32()
        self.planes = [r.read_double_array() for _ in range(7)]
        self.channels.read(r)

    def write(self, w: ArchiveWriter) -> None:
        self._write_vl_base(w)
        w.write_u32(self.version)
        w.write_u32(self.vertex_count)
        for p in self.planes:
            w.write_double_array(p)
        self.channels.write(w)

    def get_positions(self) -> List[Tuple[float, float, float]]:
        xs, ys, zs = self.planes[0], self.planes[1], self.planes[2]
        if xs is None or ys is None or zs is None:
            return []
        return list(zip(xs, ys, zs))

    def get_normals(self) -> Optional[List[Tuple[float, float, float]]]:
        nx, ny, nz = self.planes[4], self.planes[5], self.planes[6]
        if nx is None or ny is None or nz is None:
            return None
        return list(zip(nx, ny, nz))

    def get_uvs(self) -> Optional[List[Tuple[float, float]]]:
        u, v = self.channels.slots[0], self.channels.slots[1]
        if u is None or v is None:
            return None
        return list(zip(u, v))

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "vl_base_version": self.vl_base_version,
            "version": self.version,
            "vertex_count": self.vertex_count,
            "channels": self.channels.to_dict(ctx.include_geometry),
        })
        if ctx.include_geometry:
            d["planes"] = {
                name: self.planes[i] for i, name in enumerate(self.PLANE_NAMES)
            }
        else:
            d["present_planes"] = [
                name for i, name in enumerate(self.PLANE_NAMES) if self.planes[i] is not None
            ]
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.vl_base_version = int(d.get("vl_base_version", 1))
        self.version = int(d.get("version", 1))
        self.vertex_count = int(d.get("vertex_count", 0))
        planes_map = d.get("planes", {})
        self.planes = [
            None if planes_map.get(name) is None else [float(v) for v in planes_map[name]]
            for name in self.PLANE_NAMES
        ]
        self.channels.from_dict(d.get("channels", {}))


@register_descriptor
class RegionMorphVertexListDescriptor(VertexListBaseDescriptor):
    """RegionMorphVertexListDescriptor (server.exe 0x005E0E60 / config.exe 0x004142E0)."""

    CLASS_NAME = "RegionMorphVertexListDescriptor"
    PLANE_NAMES = ("x", "y", "z", "w", "nx", "ny", "nz", "extra")

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.vertex_count: int = 0
        # 8 optional double arrays (0x74..0x90)
        self.planes: List[Optional[List[float]]] = [None] * 8
        self.channels = VertexChannelsData()
        self.regions: List[Dict[str, Any]] = []

    def read(self, r: ArchiveReader) -> None:
        self._read_vl_base(r)
        self.version = r.read_u32()
        self.vertex_count = r.read_u32()
        self.planes = [r.read_double_array() for _ in range(8)]
        self.channels.read(r)
        region_count = r.read_u32()
        self.regions = []
        for _ in range(region_count):
            r_name = r.read_string()
            f04 = r.read_u32()
            f08 = r.read_u32()
            r_vcount = r.read_u32()
            r_planes = [r.read_double_array() for _ in range(8)]
            r_indices = r.read_u32_array()
            self.regions.append({
                "name": r_name,
                "field_04": f04,
                "field_08": f08,
                "vertex_count": r_vcount,
                "planes": r_planes,
                "indices": r_indices,
            })

    def write(self, w: ArchiveWriter) -> None:
        self._write_vl_base(w)
        w.write_u32(self.version)
        w.write_u32(self.vertex_count)
        for p in self.planes:
            w.write_double_array(p)
        self.channels.write(w)
        w.write_u32(len(self.regions))
        for reg in self.regions:
            w.write_string(reg["name"])
            w.write_u32(int(reg["field_04"]))
            w.write_u32(int(reg["field_08"]))
            w.write_u32(int(reg["vertex_count"]))
            for p in reg["planes"]:
                w.write_double_array(p)
            w.write_u32_array(reg["indices"])

    def get_positions(self) -> List[Tuple[float, float, float]]:
        xs, ys, zs = self.planes[0], self.planes[1], self.planes[2]
        if xs is None or ys is None or zs is None:
            return []
        return list(zip(xs, ys, zs))

    def get_normals(self) -> Optional[List[Tuple[float, float, float]]]:
        nx, ny, nz = self.planes[4], self.planes[5], self.planes[6]
        if nx is None or ny is None or nz is None:
            return None
        return list(zip(nx, ny, nz))

    def get_uvs(self) -> Optional[List[Tuple[float, float]]]:
        u, v = self.channels.slots[0], self.channels.slots[1]
        if u is None or v is None:
            return None
        return list(zip(u, v))

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "vl_base_version": self.vl_base_version,
            "version": self.version,
            "vertex_count": self.vertex_count,
            "region_count": len(self.regions),
            "channels": self.channels.to_dict(ctx.include_geometry),
        })
        if ctx.include_geometry:
            d["planes"] = {
                name: self.planes[i] for i, name in enumerate(self.PLANE_NAMES)
            }
            d["regions"] = self.regions
        else:
            d["present_planes"] = [
                name for i, name in enumerate(self.PLANE_NAMES) if self.planes[i] is not None
            ]
            d["regions"] = [
                {"name": reg["name"], "vertex_count": reg["vertex_count"]}
                for reg in self.regions
            ]
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.vl_base_version = int(d.get("vl_base_version", 1))
        self.version = int(d.get("version", 1))
        self.vertex_count = int(d.get("vertex_count", 0))
        planes_map = d.get("planes", {})
        self.planes = [
            None if planes_map.get(name) is None else [float(v) for v in planes_map[name]]
            for name in self.PLANE_NAMES
        ]
        self.channels.from_dict(d.get("channels", {}))
        self.regions = d.get("regions", [])


def _read_vertex_rows(r: ArchiveReader, num_channels: int, row_count: int) -> Tuple[List[bool], List[List[Optional[List[float]]]]]:
    present = [r.read_pointer_only() != 0 for _ in range(num_channels)]
    rows: List[List[Optional[List[float]]]] = []
    for _ in range(row_count):
        row_data: List[Optional[List[float]]] = []
        for ch in range(num_channels):
            if present[ch]:
                row_data.append(r.read_double_array())
            else:
                row_data.append(None)
        rows.append(row_data)
    return present, rows


def _write_vertex_rows(w: ArchiveWriter, present: List[bool], rows: List[List[Optional[List[float]]]], row_count: int) -> None:
    for p in present:
        w.write_pointer_only(row_count * 4 if (p and row_count > 0) else 0)
    for row_data in rows:
        for ch, p in enumerate(present):
            if p:
                w.write_double_array(row_data[ch])


@register_descriptor
class MorphVertexListDescriptor(VertexListBaseDescriptor):
    """MorphVertexListDescriptor (config.exe 0x004146C0)."""

    CLASS_NAME = "MorphVertexListDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 2
        self.vertex_count: int = 0
        self.frame_count: int = 0
        # Groups: pos(4), norm(3), uv0(4), then 4 or 5 groups of 4
        self.groups: List[Tuple[List[bool], List[List[Optional[List[float]]]]]] = []

    def _read_morph_body(self, r: ArchiveReader) -> None:
        self._read_vl_base(r)
        self.version = r.read_i32()
        self.vertex_count = r.read_u32()
        self.frame_count = r.read_u32()
        self.groups = []
        self.groups.append(_read_vertex_rows(r, 4, self.frame_count))
        self.groups.append(_read_vertex_rows(r, 3, self.frame_count))
        self.groups.append(_read_vertex_rows(r, 4, self.frame_count))
        extra_groups = 4 if self.version < 2 else 5
        for _ in range(extra_groups):
            self.groups.append(_read_vertex_rows(r, 4, self.frame_count))

    def _write_morph_body(self, w: ArchiveWriter) -> None:
        self._write_vl_base(w)
        w.write_i32(self.version)
        w.write_u32(self.vertex_count)
        w.write_u32(self.frame_count)
        for present, rows in self.groups:
            _write_vertex_rows(w, present, rows, self.frame_count)

    def read(self, r: ArchiveReader) -> None:
        self._read_morph_body(r)

    def write(self, w: ArchiveWriter) -> None:
        self._write_morph_body(w)

    def get_positions(self) -> List[Tuple[float, float, float]]:
        if not self.groups or not self.groups[0][1]:
            return []
        row0 = self.groups[0][1][0]
        xs, ys, zs = row0[0], row0[1], row0[2]
        if xs is None or ys is None or zs is None:
            return []
        return list(zip(xs, ys, zs))

    def get_normals(self) -> Optional[List[Tuple[float, float, float]]]:
        if len(self.groups) < 2 or not self.groups[1][1]:
            return None
        row0 = self.groups[1][1][0]
        nx, ny, nz = row0[0], row0[1], row0[2]
        if nx is None or ny is None or nz is None:
            return None
        return list(zip(nx, ny, nz))

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "vl_base_version": self.vl_base_version,
            "version": self.version,
            "vertex_count": self.vertex_count,
            "frame_count": self.frame_count,
        })
        if ctx.include_geometry:
            d["groups"] = [{"present": p, "rows": rows} for p, rows in self.groups]
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.vl_base_version = int(d.get("vl_base_version", 1))
        self.version = int(d.get("version", 2))
        self.vertex_count = int(d.get("vertex_count", 0))
        self.frame_count = int(d.get("frame_count", 0))
        self.groups = [(g["present"], g["rows"]) for g in d.get("groups", [])]


class DerivedMorphVertexListDescriptor(MorphVertexListDescriptor):
    """Shared base for LodMorphVertexListDescriptor and StateMorphVertexListDescriptor."""

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.derived_version: int = 1
        self.keys: Optional[List[float]] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_morph_body(r)
        self.derived_version = r.read_u32()
        self.keys = r.read_double_array()

    def write(self, w: ArchiveWriter) -> None:
        self._write_morph_body(w)
        w.write_u32(self.derived_version)
        w.write_double_array(self.keys)

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({"derived_version": self.derived_version, "keys": self.keys})
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.derived_version = int(d.get("derived_version", 1))
        raw = d.get("keys")
        self.keys = None if raw is None else [float(x) for x in raw]


@register_descriptor
class LodMorphVertexListDescriptor(DerivedMorphVertexListDescriptor):
    """LodMorphVertexListDescriptor (config.exe 0x00415100)."""

    CLASS_NAME = "LodMorphVertexListDescriptor"


@register_descriptor
class StateMorphVertexListDescriptor(DerivedMorphVertexListDescriptor):
    """StateMorphVertexListDescriptor (config.exe 0x00415170)."""

    CLASS_NAME = "StateMorphVertexListDescriptor"


@register_descriptor
class SpanningVertexListDescriptor(VertexListBaseDescriptor):
    """SpanningVertexListDescriptor (config.exe 0x004151E0)."""

    CLASS_NAME = "SpanningVertexListDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.vertex_count: int = 0
        self.span_count: int = 0
        self.has_targets: bool = False
        self.targets: List[Optional[Descriptor]] = []
        self.weights_group: Tuple[List[bool], List[List[Optional[List[float]]]]] = ([False], [])
        self.pos_group: Tuple[List[bool], List[List[Optional[List[float]]]]] = ([False] * 4, [])
        self.norm_group: Tuple[List[bool], List[List[Optional[List[float]]]]] = ([False] * 3, [])
        self.channels = VertexChannelsData()

    def read(self, r: ArchiveReader) -> None:
        self._read_vl_base(r)
        self.version = r.read_u32()
        self.vertex_count = r.read_u32()
        self.span_count = r.read_u32()
        arr_bytes = r.read_pointer_only()
        self.has_targets = arr_bytes != 0
        self.targets = []
        if self.has_targets:
            for _ in range(self.span_count):
                self.targets.append(r.read_object())
        self.weights_group = _read_vertex_rows(r, 1, self.span_count)
        self.pos_group = _read_vertex_rows(r, 4, self.span_count)
        self.norm_group = _read_vertex_rows(r, 3, self.span_count)
        self.channels.read(r)

    def write(self, w: ArchiveWriter) -> None:
        self._write_vl_base(w)
        w.write_u32(self.version)
        w.write_u32(self.vertex_count)
        w.write_u32(self.span_count)
        if self.has_targets and self.span_count > 0:
            w.write_pointer_only(self.span_count * 4)
            for t in self.targets:
                w.write_object(t)
        else:
            w.write_pointer_only(0)
        _write_vertex_rows(w, self.weights_group[0], self.weights_group[1], self.span_count)
        _write_vertex_rows(w, self.pos_group[0], self.pos_group[1], self.span_count)
        _write_vertex_rows(w, self.norm_group[0], self.norm_group[1], self.span_count)
        self.channels.write(w)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [(f"target[{i}]", t) for i, t in enumerate(self.targets)]

    def get_positions(self) -> List[Tuple[float, float, float]]:
        if not self.pos_group[1]:
            return []
        row0 = self.pos_group[1][0]
        xs, ys, zs = row0[0], row0[1], row0[2]
        if xs is None or ys is None or zs is None:
            return []
        return list(zip(xs, ys, zs))

    def get_uvs(self) -> Optional[List[Tuple[float, float]]]:
        u, v = self.channels.slots[0], self.channels.slots[1]
        if u is None or v is None:
            return None
        return list(zip(u, v))

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "vl_base_version": self.vl_base_version,
            "version": self.version,
            "vertex_count": self.vertex_count,
            "span_count": self.span_count,
            "has_targets": self.has_targets,
            "targets": [ctx.ref(t) for t in self.targets],
            "channels": self.channels.to_dict(ctx.include_geometry),
        })
        if ctx.include_geometry:
            d["weights_group"] = {"present": self.weights_group[0], "rows": self.weights_group[1]}
            d["pos_group"] = {"present": self.pos_group[0], "rows": self.pos_group[1]}
            d["norm_group"] = {"present": self.norm_group[0], "rows": self.norm_group[1]}
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.vl_base_version = int(d.get("vl_base_version", 1))
        self.version = int(d.get("version", 1))
        self.vertex_count = int(d.get("vertex_count", 0))
        self.span_count = int(d.get("span_count", 0))
        self.targets = [ctx.resolve(t) for t in d.get("targets", [])]
        self.has_targets = bool(d.get("has_targets", len(self.targets) > 0))
        wg = d.get("weights_group", {"present": [False], "rows": []})
        pg = d.get("pos_group", {"present": [False] * 4, "rows": []})
        ng = d.get("norm_group", {"present": [False] * 3, "rows": []})
        self.weights_group = (wg["present"], wg["rows"])
        self.pos_group = (pg["present"], pg["rows"])
        self.norm_group = (ng["present"], ng["rows"])
        self.channels.from_dict(d.get("channels", {}))


# --- Progressive mesh & TSO descriptors ---

@register_descriptor
class ProgressiveModificationDescriptor(Descriptor):
    """ProgressiveModificationDescriptor (config.exe 0x00416330)."""

    CLASS_NAME = "ProgressiveModificationDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.w0c: int = 0
        self.count_a: int = 0
        self.indices_a: Optional[List[int]] = None
        self.child_a: Optional[Descriptor] = None
        self.w1c: int = 0
        self.count_b: int = 0
        self.indices_b: Optional[List[int]] = None
        self.child_b: Optional[Descriptor] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.version = r.read_u32()
        self.w0c = r.read_u32()
        self.count_a = r.read_u32()
        self.indices_a = r.read_u32_array()
        self.child_a = r.read_object()
        self.w1c = r.read_u32()
        self.count_b = r.read_u32()
        self.indices_b = r.read_u32_array()
        self.child_b = r.read_object()

    def write(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_u32(self.version)
        w.write_u32(self.w0c)
        w.write_u32(len(self.indices_a) if self.indices_a is not None else self.count_a)
        w.write_u32_array(self.indices_a)
        w.write_object(self.child_a)
        w.write_u32(self.w1c)
        w.write_u32(len(self.indices_b) if self.indices_b is not None else self.count_b)
        w.write_u32_array(self.indices_b)
        w.write_object(self.child_b)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("child_a", self.child_a), ("child_b", self.child_b)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "w0c": self.w0c,
            "count_a": self.count_a,
            "indices_a": self.indices_a if ctx.include_geometry else None,
            "child_a": ctx.ref(self.child_a),
            "w1c": self.w1c,
            "count_b": self.count_b,
            "indices_b": self.indices_b if ctx.include_geometry else None,
            "child_b": ctx.ref(self.child_b),
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 1))
        self.w0c = int(d.get("w0c", 0))
        self.count_a = int(d.get("count_a", 0))
        self.indices_a = d.get("indices_a")
        self.child_a = ctx.resolve(d.get("child_a"))
        self.w1c = int(d.get("w1c", 0))
        self.count_b = int(d.get("count_b", 0))
        self.indices_b = d.get("indices_b")
        self.child_b = ctx.resolve(d.get("child_b"))


@register_descriptor
class ProgressiveMeshDescriptor(SceneBaseDescriptor):
    """ProgressiveMeshDescriptor (config.exe 0x00416440)."""

    CLASS_NAME = "ProgressiveMeshDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 1
        self.child_0c: Optional[Descriptor] = None
        self.child_10: Optional[Descriptor] = None
        self.child_14: Optional[Descriptor] = None
        self.w18: int = 0
        self.w1c: int = 0
        self.mod_count: int = 0
        self.has_mods: bool = False
        self.mods: List[Optional[Descriptor]] = []

    def read(self, r: ArchiveReader) -> None:
        self._read_scene_base(r)
        self.version = r.read_u32()
        self.child_0c = r.read_object()
        self.child_10 = r.read_object()
        self.child_14 = r.read_object()
        self.w18 = r.read_u32()
        self.w1c = r.read_u32()
        self.mod_count = r.read_u32()
        self.has_mods = r.read_pointer_only() != 0
        self.mods = []
        if self.has_mods:
            for _ in range(self.mod_count):
                self.mods.append(r.read_object())

    def write(self, w: ArchiveWriter) -> None:
        self._write_scene_base(w)
        w.write_u32(self.version)
        w.write_object(self.child_0c)
        w.write_object(self.child_10)
        w.write_object(self.child_14)
        w.write_u32(self.w18)
        w.write_u32(self.w1c)
        count = len(self.mods) if self.has_mods else self.mod_count
        w.write_u32(count)
        if self.has_mods and count > 0:
            w.write_pointer_only(count * 4)
            for m in self.mods:
                w.write_object(m)
        else:
            w.write_pointer_only(0)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        out = [
            ("child_0c", self.child_0c),
            ("child_10", self.child_10),
            ("child_14", self.child_14),
        ]
        out.extend((f"mod[{i}]", m) for i, m in enumerate(self.mods))
        return out

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "child_0c": ctx.ref(self.child_0c),
            "child_10": ctx.ref(self.child_10),
            "child_14": ctx.ref(self.child_14),
            "w18": self.w18,
            "w1c": self.w1c,
            "mod_count": self.mod_count,
            "has_mods": self.has_mods,
            "mods": [ctx.ref(m) for m in self.mods],
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 1))
        self.child_0c = ctx.resolve(d.get("child_0c"))
        self.child_10 = ctx.resolve(d.get("child_10"))
        self.child_14 = ctx.resolve(d.get("child_14"))
        self.w18 = int(d.get("w18", 0))
        self.w1c = int(d.get("w1c", 0))
        self.mods = [ctx.resolve(m) for m in d.get("mods", [])]
        self.mod_count = int(d.get("mod_count", len(self.mods)))
        self.has_mods = bool(d.get("has_mods", len(self.mods) > 0))


@register_descriptor
class TSODescriptor(Descriptor):
    """TSODescriptor (config.exe 0x00409930)."""

    CLASS_NAME = "TSODescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 3
        self.filename: Optional[str] = None
        self.extra_name: Optional[str] = None
        self.flag: int = 0

    def read(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.version = r.read_i32()
        self.filename = r.read_string()
        self.extra_name = r.read_string() if self.version >= 2 else None
        self.flag = r.read_u8() if self.version >= 3 else 0

    def write(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_i32(self.version)
        w.write_string(self.filename)
        if self.version >= 2:
            w.write_string(self.extra_name)
        if self.version >= 3:
            w.write_u8(self.flag)

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "filename": self.filename,
            "extra_name": self.extra_name,
            "flag": self.flag,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 3))
        self.filename = d.get("filename")
        self.extra_name = d.get("extra_name")
        self.flag = int(d.get("flag", 0))


@register_descriptor
class TSOReferenceDescriptor(Descriptor):
    """TSOReferenceDescriptor (config.exe 0x00409DB0)."""

    CLASS_NAME = "TSOReferenceDescriptor"

    def __init__(self, name: Optional[str] = None) -> None:
        super().__init__(name)
        self.version: int = 6
        self.transform: List[float] = [0.0] * 6
        self.tso: Optional[Descriptor] = None
        self.flags: int = 0
        self.absent_record: int = 1
        self.record_raw: Optional[bytes] = None
        self.row_count: int = 0
        self.rows_raw: bytes = b""
        self.tag: Optional[str] = None

    def read(self, r: ArchiveReader) -> None:
        self._read_node_base(r)
        self.version = r.read_i32()
        self.transform = r.read_f64_tuple(6)
        self.tso = r.read_object()
        self.flags = 0
        self.absent_record = 1
        self.record_raw = None
        self.row_count = 0
        self.rows_raw = b""
        if self.version > 1:
            transfer_rows = True
            if self.version in (2, 3):
                if self.version == 2:
                    transfer_rows = False
            else:
                self.flags = r.read_u32()
            self.absent_record = r.read_u8()
            if self.absent_record == 0 or self.version < 5:
                self.record_raw = r.read_bytes(0x2C)
            if transfer_rows:
                self.row_count = r.read_u32()
                if self.row_count > 0:
                    self.rows_raw = r.read_bytes(self.row_count * 0x28)
        self.tag = r.read_string() if self.version >= 6 else None

    def write(self, w: ArchiveWriter) -> None:
        self._write_node_base(w)
        w.write_i32(self.version)
        w.write_f64_tuple(self.transform)
        w.write_object(self.tso)
        if self.version > 1:
            transfer_rows = self.version != 2
            if self.version not in (2, 3):
                w.write_u32(self.flags)
            w.write_u8(self.absent_record)
            if self.record_raw is not None:
                w.write_bytes(self.record_raw)
            if transfer_rows:
                w.write_u32(self.row_count)
                if self.row_count > 0:
                    w.write_bytes(self.rows_raw)
        if self.version >= 6:
            w.write_string(self.tag)

    def children(self) -> List[Tuple[str, Optional[Descriptor]]]:
        return [("tso", self.tso)]

    def to_dict(self, ctx: "_JsonDumpCtx") -> Dict[str, Any]:
        d = super().to_dict(ctx)
        d.update({
            "version": self.version,
            "transform": self.transform,
            "tso": ctx.ref(self.tso),
            "flags": self.flags,
            "absent_record": self.absent_record,
            "record_b64": None if self.record_raw is None else base64.b64encode(self.record_raw).decode("ascii"),
            "row_count": self.row_count,
            "rows_b64": base64.b64encode(self.rows_raw).decode("ascii"),
            "tag": self.tag,
        })
        return d

    def from_dict(self, d: Dict[str, Any], ctx: "_JsonLoadCtx") -> None:
        super().from_dict(d, ctx)
        self.version = int(d.get("version", 6))
        self.transform = [float(x) for x in d.get("transform", [0.0] * 6)]
        self.tso = ctx.resolve(d.get("tso"))
        self.flags = int(d.get("flags", 0))
        self.absent_record = int(d.get("absent_record", 1))
        rb = d.get("record_b64")
        self.record_raw = None if rb is None else base64.b64decode(rb)
        self.row_count = int(d.get("row_count", 0))
        self.rows_raw = base64.b64decode(d.get("rows_b64", ""))
        self.tag = d.get("tag")


# ---------------------------------------------------------------------------
# High-level .3do file load/save & JSON graph serialization
# ---------------------------------------------------------------------------

def read_3do_bytes(data: bytes) -> Tuple[Optional[Descriptor], int]:
    """Parse raw .3do bytes and return (root_descriptor, bytes_consumed)."""
    reader = ArchiveReader(data)
    root = reader.read_object()
    return root, reader.pos


def read_3do(path: Path) -> Tuple[Optional[Descriptor], int, int]:
    """Read a .3do file from disk. Returns (root, bytes_consumed, total_bytes)."""
    data = path.read_bytes()
    root, consumed = read_3do_bytes(data)
    return root, consumed, len(data)


def write_3do_bytes(root: Optional[Descriptor]) -> bytes:
    """Serialize a root descriptor graph back to NR2003 .3do binary bytes."""
    writer = ArchiveWriter()
    writer.write_object(root)
    return writer.getvalue()


def write_3do(path: Path, root: Optional[Descriptor]) -> int:
    """Write a root descriptor graph to a .3do file. Returns bytes written."""
    data = write_3do_bytes(root)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    return len(data)


class _JsonDumpCtx:
    """Serializes a DAG of Descriptors with shared references preserved."""

    def __init__(self, include_geometry: bool = False) -> None:
        self.include_geometry = include_geometry
        self.id_map: Dict[int, int] = {}
        self.objects: Dict[str, Dict[str, Any]] = {}
        self._next_id = 1

    def ref(self, obj: Optional[Descriptor]) -> Optional[int]:
        if obj is None:
            return None
        key = id(obj)
        existing = self.id_map.get(key)
        if existing is not None:
            return existing
        oid = self._next_id
        self._next_id += 1
        self.id_map[key] = oid
        self.objects[str(oid)] = obj.to_dict(self)
        return oid


class _JsonLoadCtx:
    """Rebuilds a DAG of Descriptors from a JSON dump."""

    def __init__(self, objects: Dict[str, Dict[str, Any]]) -> None:
        self._raw = objects
        self._built: Dict[int, Descriptor] = {}

    def resolve(self, ref_id: Optional[int]) -> Optional[Descriptor]:
        if ref_id is None:
            return None
        oid = int(ref_id)
        existing = self._built.get(oid)
        if existing is not None:
            return existing
        spec = self._raw.get(str(oid))
        if spec is None:
            raise ArchiveError(f"JSON dump references missing object id {oid}")
        cls_name = spec.get("class")
        cls = DESCRIPTOR_REGISTRY.get(cls_name)
        if cls is None:
            raise ArchiveError(f"Unknown descriptor class '{cls_name}' in JSON")
        obj = cls()
        self._built[oid] = obj
        obj.from_dict(spec, self)
        return obj


def descriptor_to_json_dict(
    root: Optional[Descriptor], include_geometry: bool = False
) -> Dict[str, Any]:
    ctx = _JsonDumpCtx(include_geometry=include_geometry)
    root_id = ctx.ref(root)
    return {
        "format": "NR2003_3DO",
        "include_geometry": include_geometry,
        "root": root_id,
        "objects": ctx.objects,
    }


def descriptor_from_json_dict(data: Dict[str, Any]) -> Optional[Descriptor]:
    if data.get("format") != "NR2003_3DO":
        raise ArchiveError("JSON file is not an NR2003_3DO dump")
    ctx = _JsonLoadCtx(data.get("objects", {}))
    return ctx.resolve(data.get("root"))


# ---------------------------------------------------------------------------
# Transform math & scene geometry extraction
# ---------------------------------------------------------------------------

Mat4 = List[List[float]]


def mat4_identity() -> Mat4:
    return [
        [1.0, 0.0, 0.0, 0.0],
        [0.0, 1.0, 0.0, 0.0],
        [0.0, 0.0, 1.0, 0.0],
        [0.0, 0.0, 0.0, 1.0],
    ]


def mat4_mul(a: Mat4, b: Mat4) -> Mat4:
    out = [[0.0] * 4 for _ in range(4)]
    for i in range(4):
        ai0, ai1, ai2, ai3 = a[i]
        for j in range(4):
            out[i][j] = (
                ai0 * b[0][j] + ai1 * b[1][j] + ai2 * b[2][j] + ai3 * b[3][j]
            )
    return out


def mat4_from_translation_euler(
    translation: Sequence[float], euler: Sequence[float]
) -> Mat4:
    """Build 4x4 transform from NR2003 translation (x,y,z) and Euler (yaw,pitch,roll) in radians."""
    tx, ty, tz = translation
    yaw, pitch, roll = euler
    cz, sz = math.cos(yaw), math.sin(yaw)
    cy, sy = math.cos(pitch), math.sin(pitch)
    cx, sx = math.cos(roll), math.sin(roll)
    # Rz(yaw) * Ry(pitch) * Rx(roll)
    return [
        [cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx, tx],
        [sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx, ty],
        [-sy, cy * sx, cy * cx, tz],
        [0.0, 0.0, 0.0, 1.0],
    ]


def mat4_transform_point(m: Mat4, p: Tuple[float, float, float]) -> Tuple[float, float, float]:
    x, y, z = p
    return (
        m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3],
        m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3],
        m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3],
    )


def mat4_transform_dir(m: Mat4, d: Tuple[float, float, float]) -> Tuple[float, float, float]:
    x, y, z = d
    nx = m[0][0] * x + m[0][1] * y + m[0][2] * z
    ny = m[1][0] * x + m[1][1] * y + m[1][2] * z
    nz = m[2][0] * x + m[2][1] * y + m[2][2] * z
    length = math.sqrt(nx * nx + ny * ny + nz * nz)
    if length > 1e-12:
        return (nx / length, ny / length, nz / length)
    return (0.0, 0.0, 1.0)


@dataclass
class ExtractedMesh:
    """One extracted ShapeDescriptor mesh in world coordinates."""

    name: str
    path: str
    positions: List[Tuple[float, float, float]]
    normals: Optional[List[Tuple[float, float, float]]]
    uvs: Optional[List[Tuple[float, float]]]
    triangles: List[Tuple[int, int, int]]
    material_name: str
    diffuse: Tuple[float, float, float]
    ambient: Tuple[float, float, float]
    specular: Tuple[float, float, float]
    shininess: float
    opacity: float
    texture: Optional[str]


@dataclass
class SceneMetadata:
    """Collected LOD and StateSwitch metadata for filtering and UI controls."""

    max_lod_count: int = 0
    state_switches: Dict[str, List[str]] = field(default_factory=dict)
    root_bounds: Optional[List[float]] = None


def collect_scene_metadata(root: Optional[Descriptor]) -> SceneMetadata:
    meta = SceneMetadata()
    if isinstance(root, TransformBaseDescriptor):
        meta.root_bounds = list(root.bounds)
    visited = set()

    def walk(node: Optional[Descriptor]) -> None:
        if node is None or id(node) in visited:
            return
        visited.add(id(node))
        if isinstance(node, LodSwitchDescriptor):
            meta.max_lod_count = max(meta.max_lod_count, len(node.child_nodes))
        elif isinstance(node, StateSwitchDescriptor):
            var = node.variable_name or node.name or "state"
            th = node.thresholds or []
            labels: List[str] = []
            for i in range(len(node.child_nodes)):
                if i + 1 < len(th):
                    labels.append(f"{i}: {th[i]:g}..{th[i + 1]:g}")
                else:
                    labels.append(f"{i}")
            existing = meta.state_switches.get(var)
            if existing is None or len(labels) > len(existing):
                meta.state_switches[var] = labels
        for _, child in node.children():
            walk(child)

    walk(root)
    return meta


def extract_meshes(
    root: Optional[Descriptor],
    lod_index: Optional[int] = 0,
    state_selections: Optional[Dict[str, Optional[int]]] = None,
    all_states: bool = False,
) -> List[ExtractedMesh]:
    """Traverse the scene graph and extract triangulated meshes."""
    meshes: List[ExtractedMesh] = []
    state_sel = state_selections or {}
    shape_counter = 0

    def walk(node: Optional[Descriptor], xform: Mat4, path: str) -> None:
        nonlocal shape_counter
        if node is None:
            return

        if isinstance(node, TransformDescriptor):
            local = mat4_from_translation_euler(node.translation, node.euler)
            nxt = mat4_mul(xform, local)
            label = node.name or node.CLASS_NAME
            walk(node.child, nxt, f"{path}/{label}" if path else label)
            return

        if isinstance(node, GroupDescriptor):
            label = node.name or "Group"
            base_path = f"{path}/{label}" if path else label
            for i, child in enumerate(node.child_nodes):
                walk(child, xform, f"{base_path}[{i}]")
            return

        if isinstance(node, LodSwitchDescriptor):
            label = node.name or "LodSwitch"
            base_path = f"{path}/{label}" if path else label
            if not node.child_nodes:
                return
            if lod_index is None:
                for i, child in enumerate(node.child_nodes):
                    walk(child, xform, f"{base_path}/lod{i}")
            else:
                idx = max(0, min(lod_index, len(node.child_nodes) - 1))
                walk(node.child_nodes[idx], xform, f"{base_path}/lod{idx}")
            return

        if isinstance(node, StateSwitchDescriptor):
            var = node.variable_name or node.name or "state"
            base_path = f"{path}/{var}" if path else var
            if not node.child_nodes:
                return
            if all_states or (var in state_sel and state_sel[var] is None):
                for i, child in enumerate(node.child_nodes):
                    walk(child, xform, f"{base_path}[{i}]")
            else:
                idx = state_sel.get(var, 0)
                if idx is None:
                    idx = 0
                idx = max(0, min(int(idx), len(node.child_nodes) - 1))
                walk(node.child_nodes[idx], xform, f"{base_path}[{idx}]")
            return

        if isinstance(node, (SelfLightingDescriptor, AppNodeDescriptor, PortalDescriptor)):
            walk(node.child, xform, path)
            return

        if isinstance(node, ShapeDescriptor):
            shape_counter += 1
            geom = node.geometry
            if not isinstance(geom, GeometryDescriptor):
                return
            vl = geom.vertex_list
            if not isinstance(vl, VertexListBaseDescriptor):
                return
            raw_pos = vl.get_positions()
            if not raw_pos:
                return
            tris: List[Tuple[int, int, int]] = []
            for prim in geom.iter_primitives():
                tris.extend(prim.triangulate())
            if not tris:
                return

            positions = [mat4_transform_point(xform, p) for p in raw_pos]
            raw_norm = vl.get_normals()
            normals = (
                [mat4_transform_dir(xform, n) for n in raw_norm]
                if raw_norm is not None
                else None
            )
            uvs = vl.get_uvs()

            app = node.appearance
            diffuse = (0.75, 0.75, 0.78)
            ambient = (0.2, 0.2, 0.2)
            specular = (0.0, 0.0, 0.0)
            shininess = 0.0
            opacity = 1.0
            texture: Optional[str] = None
            mat_name = f"mat_{shape_counter}"
            if isinstance(app, AppearanceDescriptor):
                diffuse = (app.diffuse[0], app.diffuse[1], app.diffuse[2])
                ambient = (app.ambient[0], app.ambient[1], app.ambient[2])
                specular = (app.specular[0], app.specular[1], app.specular[2])
                shininess = app.shininess
                opacity = app.opacity
                base_tex = app.textures[0] if app.textures else None
                if isinstance(base_tex, TextureDescriptor) and base_tex.filename:
                    texture = base_tex.filename
                mat_name = app.name or (
                    Path(texture).stem if texture else f"mat_{app._obj_id or shape_counter}"
                )

            shape_name = node.name or f"shape_{shape_counter}"
            meshes.append(
                ExtractedMesh(
                    name=shape_name,
                    path=f"{path}/{shape_name}" if path else shape_name,
                    positions=positions,
                    normals=normals,
                    uvs=uvs,
                    triangles=tris,
                    material_name=mat_name,
                    diffuse=diffuse,
                    ambient=ambient,
                    specular=specular,
                    shininess=shininess,
                    opacity=opacity,
                    texture=texture,
                )
            )

    walk(root, mat4_identity(), "")
    return meshes


# ---------------------------------------------------------------------------
# Tree inspection & statistics
# ---------------------------------------------------------------------------

def collect_stats(root: Optional[Descriptor]) -> Dict[str, Any]:
    counts: Dict[str, int] = {}
    unique_objs: Dict[int, Descriptor] = {}
    textures: List[str] = []
    state_vars: List[str] = []
    total_vertices = 0
    total_triangles = 0

    def walk(node: Optional[Descriptor]) -> None:
        nonlocal total_vertices, total_triangles
        if node is None or id(node) in unique_objs:
            return
        unique_objs[id(node)] = node
        counts[node.CLASS_NAME] = counts.get(node.CLASS_NAME, 0) + 1
        if isinstance(node, TextureDescriptor) and node.filename:
            if node.filename not in textures:
                textures.append(node.filename)
        elif isinstance(node, StateSwitchDescriptor) and node.variable_name:
            if node.variable_name not in state_vars:
                state_vars.append(node.variable_name)
        elif isinstance(node, PlainVertexListDescriptor):
            total_vertices += node.vertex_count
        elif isinstance(node, RegionMorphVertexListDescriptor):
            total_vertices += node.vertex_count
        elif isinstance(node, MorphVertexListDescriptor):
            total_vertices += node.vertex_count
        elif isinstance(node, SpanningVertexListDescriptor):
            total_vertices += node.vertex_count
        elif isinstance(node, IndexedPrimitiveDescriptor):
            total_triangles += len(node.triangulate())

        for _, child in node.children():
            walk(child)

    walk(root)
    return {
        "unique_objects": len(unique_objs),
        "class_counts": dict(sorted(counts.items())),
        "total_vertices": total_vertices,
        "total_triangles": total_triangles,
        "textures": textures,
        "state_variables": state_vars,
    }


def format_tree(root: Optional[Descriptor], max_depth: Optional[int] = None) -> str:
    lines: List[str] = []
    seen = set()

    def describe(node: Descriptor) -> str:
        parts = [node.CLASS_NAME]
        if node.name:
            parts.append(f'"{node.name}"')
        if isinstance(node, TextureDescriptor) and node.filename:
            parts.append(f'file="{node.filename}"')
        elif isinstance(node, AppearanceDescriptor):
            d = node.diffuse
            parts.append(f"Kd=({d[0]:.2f},{d[1]:.2f},{d[2]:.2f}) alpha={node.opacity:.2f}")
        elif isinstance(node, LodSwitchDescriptor):
            dists = ", ".join(f"{x:g}" for x in (node.distances or []))
            parts.append(f"lods={len(node.child_nodes)} dists=[{dists}]")
        elif isinstance(node, StateSwitchDescriptor):
            parts.append(
                f'var="{node.variable_name}" branches={len(node.child_nodes)} '
                f"default={node.default_value:g}"
            )
        elif isinstance(node, GroupDescriptor):
            parts.append(f"children={len(node.child_nodes)}")
        elif isinstance(node, AnimatedTransformDescriptor):
            parts.append(f'scalar="{node.scalar_name}" keys={node.key_count}')
        elif isinstance(node, TransformDescriptor):
            t = node.translation
            e = node.euler
            parts.append(
                f"pos=({t[0]:.3f},{t[1]:.3f},{t[2]:.3f}) "
                f"rot=({e[0]:.3f},{e[1]:.3f},{e[2]:.3f})"
            )
        elif isinstance(node, PlainVertexListDescriptor):
            parts.append(f"verts={node.vertex_count}")
        elif isinstance(node, RegionMorphVertexListDescriptor):
            parts.append(f"verts={node.vertex_count} regions={len(node.regions)}")
        elif isinstance(node, IndexedPrimitiveDescriptor):
            parts.append(f"indices={node.index_count} tris={len(node.triangulate())}")
        if isinstance(node, TransformBaseDescriptor):
            b = node.bounds
            parts.append(
                f"bbox=[({b[0]:.2f},{b[1]:.2f},{b[2]:.2f})..({b[3]:.2f},{b[4]:.2f},{b[5]:.2f})]"
            )
        return " ".join(parts)

    def walk(node: Optional[Descriptor], prefix: str, label: str, depth: int) -> None:
        tag = f"{label}: " if label else ""
        if node is None:
            lines.append(f"{prefix}{tag}<null>")
            return
        if id(node) in seen:
            lines.append(
                f"{prefix}{tag}[shared ref #{node._obj_id} {node.CLASS_NAME}"
                f"{' ' + repr(node.name) if node.name else ''}]"
            )
            return
        seen.add(id(node))
        lines.append(f"{prefix}{tag}{describe(node)}")
        if max_depth is not None and depth >= max_depth:
            kids = node.children()
            if kids:
                lines.append(f"{prefix}  ... ({len(kids)} children hidden)")
            return
        kids = node.children()
        for idx, (k_label, child) in enumerate(kids):
            is_last = idx == len(kids) - 1
            branch = "`-- " if is_last else "|-- "
            next_prefix = prefix + ("    " if is_last else "|   ")
            # Emit child with tree connector
            walk_child(child, prefix + branch, next_prefix, k_label, depth + 1)

    def walk_child(
        node: Optional[Descriptor],
        line_prefix: str,
        child_prefix: str,
        label: str,
        depth: int,
    ) -> None:
        tag = f"{label}: " if label else ""
        if node is None:
            lines.append(f"{line_prefix}{tag}<null>")
            return
        if id(node) in seen:
            lines.append(
                f"{line_prefix}{tag}[shared ref #{node._obj_id} {node.CLASS_NAME}"
                f"{' ' + repr(node.name) if node.name else ''}]"
            )
            return
        seen.add(id(node))
        lines.append(f"{line_prefix}{tag}{describe(node)}")
        if max_depth is not None and depth >= max_depth:
            kids = node.children()
            if kids:
                lines.append(f"{child_prefix}... ({len(kids)} children hidden)")
            return
        kids = node.children()
        for idx, (k_label, child) in enumerate(kids):
            is_last = idx == len(kids) - 1
            branch = "`-- " if is_last else "|-- "
            next_prefix = child_prefix + ("    " if is_last else "|   ")
            walk_child(child, child_prefix + branch, next_prefix, k_label, depth + 1)

    walk(root, "", "", 0)
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# Wavefront OBJ + MTL export and import
# ---------------------------------------------------------------------------

def _sanitize_obj_name(name: str) -> str:
    clean = "".join(ch if (ch.isalnum() or ch in "_-.") else "_" for ch in name)
    return clean or "unnamed"


def export_obj(
    meshes: List[ExtractedMesh],
    obj_path: Path,
    write_mtl: bool = True,
) -> Tuple[int, int, int]:
    """Write extracted meshes to Wavefront .obj (and optional .mtl)."""
    obj_path.parent.mkdir(parents=True, exist_ok=True)
    mtl_path = obj_path.with_suffix(".mtl")
    materials: Dict[str, ExtractedMesh] = {}

    v_offset = 1
    vt_offset = 1
    vn_offset = 1
    total_v = 0
    total_f = 0

    with obj_path.open("w", encoding="utf-8", newline="\n") as out:
        out.write("# Exported by tools/nr2003_3do.py\n")
        if write_mtl:
            out.write(f"mtllib {mtl_path.name}\n")

        for idx, mesh in enumerate(meshes):
            gname = _sanitize_obj_name(f"{mesh.name}_{idx}")
            mname = _sanitize_obj_name(mesh.material_name)
            if mname not in materials:
                materials[mname] = mesh

            out.write(f"\ng {gname}\n")
            if write_mtl:
                out.write(f"usemtl {mname}\n")

            for x, y, z in mesh.positions:
                out.write(f"v {x:.6f} {y:.6f} {z:.6f}\n")
            has_uv = mesh.uvs is not None and len(mesh.uvs) == len(mesh.positions)
            if has_uv and mesh.uvs is not None:
                for u, v in mesh.uvs:
                    out.write(f"vt {u:.6f} {1.0 - v:.6f}\n")
            has_n = mesh.normals is not None and len(mesh.normals) == len(mesh.positions)
            if has_n and mesh.normals is not None:
                for nx, ny, nz in mesh.normals:
                    out.write(f"vn {nx:.6f} {ny:.6f} {nz:.6f}\n")

            n_verts = len(mesh.positions)
            for a, b, c in mesh.triangles:
                if a >= n_verts or b >= n_verts or c >= n_verts:
                    continue
                if has_uv and has_n:
                    out.write(
                        f"f {a + v_offset}/{a + vt_offset}/{a + vn_offset} "
                        f"{b + v_offset}/{b + vt_offset}/{b + vn_offset} "
                        f"{c + v_offset}/{c + vt_offset}/{c + vn_offset}\n"
                    )
                elif has_uv:
                    out.write(
                        f"f {a + v_offset}/{a + vt_offset} "
                        f"{b + v_offset}/{b + vt_offset} "
                        f"{c + v_offset}/{c + vt_offset}\n"
                    )
                elif has_n:
                    out.write(
                        f"f {a + v_offset}//{a + vn_offset} "
                        f"{b + v_offset}//{b + vn_offset} "
                        f"{c + v_offset}//{c + vn_offset}\n"
                    )
                else:
                    out.write(f"f {a + v_offset} {b + v_offset} {c + v_offset}\n")
                total_f += 1

            v_offset += n_verts
            total_v += n_verts
            if has_uv:
                vt_offset += n_verts
            if has_n:
                vn_offset += n_verts

    if write_mtl:
        with mtl_path.open("w", encoding="utf-8", newline="\n") as mout:
            mout.write("# Exported by tools/nr2003_3do.py\n")
            for mname, mesh in materials.items():
                mout.write(f"\nnewmtl {mname}\n")
                mout.write(
                    f"Ka {mesh.ambient[0]:.4f} {mesh.ambient[1]:.4f} {mesh.ambient[2]:.4f}\n"
                )
                mout.write(
                    f"Kd {mesh.diffuse[0]:.4f} {mesh.diffuse[1]:.4f} {mesh.diffuse[2]:.4f}\n"
                )
                mout.write(
                    f"Ks {mesh.specular[0]:.4f} {mesh.specular[1]:.4f} {mesh.specular[2]:.4f}\n"
                )
                mout.write(f"Ns {mesh.shininess:.4f}\n")
                mout.write(f"d {mesh.opacity:.4f}\n")
                if mesh.texture:
                    mout.write(f"map_Kd {mesh.texture}\n")

    return len(meshes), total_v, total_f


def import_obj_to_3do(obj_path: Path) -> GroupDescriptor:
    """Build a valid NR2003 .3do GroupDescriptor tree from a Wavefront .obj (+ optional .mtl)."""
    positions: List[Tuple[float, float, float]] = []
    normals: List[Tuple[float, float, float]] = []
    uvs: List[Tuple[float, float]] = []
    mtl_defs: Dict[str, Dict[str, Any]] = {}
    groups: Dict[Tuple[str, str], List[Tuple[Tuple[int, int, int], ...]]] = {}
    cur_group = obj_path.stem
    cur_mtl = "default"

    def parse_mtl(mtl_path: Path) -> None:
        if not mtl_path.is_file():
            return
        active: Optional[Dict[str, Any]] = None
        for raw in mtl_path.read_text(encoding="utf-8", errors="replace").splitlines():
            line = raw.strip()
            if not line or line.startswith("#"):
                continue
            parts = line.split()
            cmd = parts[0]
            if cmd == "newmtl" and len(parts) >= 2:
                active = {
                    "ambient": [0.2, 0.2, 0.2],
                    "diffuse": [0.8, 0.8, 0.8],
                    "specular": [0.0, 0.0, 0.0],
                    "shininess": 0.0,
                    "opacity": 1.0,
                    "texture": None,
                }
                mtl_defs[parts[1]] = active
            elif active is not None:
                if cmd == "Ka" and len(parts) >= 4:
                    active["ambient"] = [float(parts[1]), float(parts[2]), float(parts[3])]
                elif cmd == "Kd" and len(parts) >= 4:
                    active["diffuse"] = [float(parts[1]), float(parts[2]), float(parts[3])]
                elif cmd == "Ks" and len(parts) >= 4:
                    active["specular"] = [float(parts[1]), float(parts[2]), float(parts[3])]
                elif cmd == "Ns" and len(parts) >= 2:
                    active["shininess"] = float(parts[1])
                elif cmd == "d" and len(parts) >= 2:
                    active["opacity"] = float(parts[1])
                elif cmd == "map_Kd" and len(parts) >= 2:
                    active["texture"] = " ".join(parts[1:])

    for raw in obj_path.read_text(encoding="utf-8", errors="replace").splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        parts = line.split()
        cmd = parts[0]
        if cmd == "mtllib" and len(parts) >= 2:
            parse_mtl(obj_path.parent / " ".join(parts[1:]))
        elif cmd == "v" and len(parts) >= 4:
            positions.append((float(parts[1]), float(parts[2]), float(parts[3])))
        elif cmd == "vn" and len(parts) >= 4:
            normals.append((float(parts[1]), float(parts[2]), float(parts[3])))
        elif cmd == "vt" and len(parts) >= 3:
            uvs.append((float(parts[1]), 1.0 - float(parts[2])))
        elif cmd in ("g", "o") and len(parts) >= 2:
            cur_group = parts[1]
        elif cmd == "usemtl" and len(parts) >= 2:
            cur_mtl = parts[1]
        elif cmd == "f" and len(parts) >= 4:
            face_verts: List[Tuple[int, int, int]] = []
            for tok in parts[1:]:
                comps = tok.split("/")
                vi = int(comps[0])
                vi = vi - 1 if vi > 0 else len(positions) + vi
                ti = -1
                if len(comps) >= 2 and comps[1]:
                    ti = int(comps[1])
                    ti = ti - 1 if ti > 0 else len(uvs) + ti
                ni = -1
                if len(comps) >= 3 and comps[2]:
                    ni = int(comps[2])
                    ni = ni - 1 if ni > 0 else len(normals) + ni
                face_verts.append((vi, ti, ni))
            key = (cur_group, cur_mtl)
            bucket = groups.setdefault(key, [])
            for i in range(1, len(face_verts) - 1):
                bucket.append((face_verts[0], face_verts[i], face_verts[i + 1]))

    root = GroupDescriptor(name=obj_path.stem)
    all_min = [float("inf")] * 3
    all_max = [float("-inf")] * 3
    appearances: Dict[str, AppearanceDescriptor] = {}

    for (gname, mname), tris in groups.items():
        if not tris:
            continue
        vert_map: Dict[Tuple[int, int, int], int] = {}
        xs: List[float] = []
        ys: List[float] = []
        zs: List[float] = []
        nxs: List[float] = []
        nys: List[float] = []
        nzs: List[float] = []
        us: List[float] = []
        vs: List[float] = []
        has_n = any(v[2] >= 0 for t in tris for v in t)
        has_uv = any(v[1] >= 0 for t in tris for v in t)
        indices: List[int] = []

        for tri in tris:
            for key in tri:
                idx = vert_map.get(key)
                if idx is None:
                    idx = len(xs)
                    vert_map[key] = idx
                    px, py, pz = positions[key[0]]
                    xs.append(px)
                    ys.append(py)
                    zs.append(pz)
                    all_min[0] = min(all_min[0], px)
                    all_min[1] = min(all_min[1], py)
                    all_min[2] = min(all_min[2], pz)
                    all_max[0] = max(all_max[0], px)
                    all_max[1] = max(all_max[1], py)
                    all_max[2] = max(all_max[2], pz)
                    if has_n:
                        nx, ny, nz = normals[key[2]] if key[2] >= 0 else (0.0, 0.0, 1.0)
                        nxs.append(nx)
                        nys.append(ny)
                        nzs.append(nz)
                    if has_uv:
                        u, v = uvs[key[1]] if key[1] >= 0 else (0.0, 0.0)
                        us.append(u)
                        vs.append(v)
                indices.append(idx)

        vl = PlainVertexListDescriptor()
        vl.vertex_count = len(xs)
        vl.planes[0] = xs
        vl.planes[1] = ys
        vl.planes[2] = zs
        if has_n:
            vl.planes[4] = nxs
            vl.planes[5] = nys
            vl.planes[6] = nzs
        if has_uv:
            vl.channels.slots[0] = us
            vl.channels.slots[1] = vs

        prim = TriListDescriptor()
        prim.index_count = len(indices)
        prim.indices = indices

        geom = GeometryDescriptor()
        geom.vertex_list = vl
        geom.primitives = prim

        app = appearances.get(mname)
        if app is None:
            app = AppearanceDescriptor(name=mname)
            mdef = mtl_defs.get(mname)
            if mdef:
                app.ambient = mdef["ambient"]
                app.diffuse = mdef["diffuse"]
                app.specular = mdef["specular"]
                app.shininess = mdef["shininess"]
                app.opacity = mdef["opacity"]
                if mdef["texture"]:
                    app.textures[0] = TextureDescriptor(filename=mdef["texture"])
            appearances[mname] = app

        shape = ShapeDescriptor(name=gname)
        shape.appearance = app
        shape.geometry = geom
        root.child_nodes.append(shape)

    root.child_count = len(root.child_nodes)
    root.has_child_array = root.child_count > 0
    if all_min[0] != float("inf"):
        root.bounds = all_min + all_max
    return root


# ---------------------------------------------------------------------------
# Interactive tkinter 3D Viewer (pure stdlib tkinter + math)
# ---------------------------------------------------------------------------

def launch_viewer(
    file_path: Path,
    root_desc: Optional[Descriptor],
    file_size: int,
    initial_lod: int = 0,
    initial_states: Optional[Dict[str, Optional[int]]] = None,
) -> None:
    """Open an interactive 3D viewer window using Python's built-in tkinter."""
    import tkinter as tk
    from tkinter import ttk

    meta = collect_scene_metadata(root_desc)
    stats_all = collect_stats(root_desc)

    class ViewerApp:
        def __init__(self) -> None:
            self.root = tk.Tk()
            self.root.title(f"NR2003 3DO Viewer - {file_path.name}")
            self.root.geometry("1200x780")
            self.root.minsize(820, 560)

            # Camera state (spherical orbit around target, Z-up NR2003 space)
            self.yaw = math.radians(35.0)
            self.pitch = math.radians(22.0)
            self.distance = 8.0
            self.target = [0.0, 0.0, 0.0]
            self.fov = 520.0

            # Interaction state
            self._drag_mode: Optional[str] = None
            self._last_xy = (0, 0)
            self._dragging = False
            self._pending_redraw: Optional[str] = None

            # Render options
            self.render_mode = tk.StringVar(value="both")
            self.show_bbox = tk.BooleanVar(value=True)
            self.show_axes = tk.BooleanVar(value=True)
            self.backface_cull = tk.BooleanVar(value=True)
            self.lod_var = tk.StringVar(value=str(initial_lod))

            # StateSwitch selectors
            self.state_vars_tk: Dict[str, tk.StringVar] = {}
            self.state_label_to_idx: Dict[str, Dict[str, Optional[int]]] = {}
            init_st = initial_states or {}
            for var, labels in meta.state_switches.items():
                mapping: Dict[str, Optional[int]] = {"All": None}
                for idx, lbl in enumerate(labels):
                    mapping[lbl] = idx
                self.state_label_to_idx[var] = mapping
                default_idx = init_st.get(var, 0)
                if default_idx is None:
                    default_lbl = "All"
                elif 0 <= default_idx < len(labels):
                    default_lbl = labels[default_idx]
                else:
                    default_lbl = labels[0] if labels else "All"
                self.state_vars_tk[var] = tk.StringVar(value=default_lbl)

            # Extracted meshes & visibility toggles
            self.meshes: List[ExtractedMesh] = []
            self.mesh_visible: List[tk.BooleanVar] = []
            self.bbox: List[float] = [-1.0, -1.0, -1.0, 1.0, 1.0, 1.0]

            self._build_ui()
            self._reload_meshes(fit_camera=True)

        def _build_ui(self) -> None:
            pane = ttk.PanedWindow(self.root, orient=tk.HORIZONTAL)
            pane.pack(fill=tk.BOTH, expand=True)

            # Left: 3D canvas
            canvas_frame = ttk.Frame(pane)
            self.canvas = tk.Canvas(
                canvas_frame, bg="#181c24", highlightthickness=0, cursor="fleur"
            )
            self.canvas.pack(fill=tk.BOTH, expand=True)

            help_bar = ttk.Label(
                canvas_frame,
                text="Left-drag: Orbit  |  Right-drag / Shift+Left: Pan  |  Wheel: Zoom  |  R: Reset camera",
                padding=(8, 4),
            )
            help_bar.pack(fill=tk.X)
            pane.add(canvas_frame, weight=4)

            # Right: control & stats sidebar
            side = ttk.Frame(pane, padding=8, width=300)
            pane.add(side, weight=1)

            # Stats section
            stats_box = ttk.LabelFrame(side, text="Model Stats", padding=6)
            stats_box.pack(fill=tk.X, pady=(0, 6))
            self.stats_label = ttk.Label(stats_box, justify=tk.LEFT, font=("Consolas", 9))
            self.stats_label.pack(fill=tk.X)

            # Display options
            disp_box = ttk.LabelFrame(side, text="Display", padding=6)
            disp_box.pack(fill=tk.X, pady=(0, 6))
            mode_row = ttk.Frame(disp_box)
            mode_row.pack(fill=tk.X)
            for label, val in (
                ("Shaded", "shaded"),
                ("Wire", "wireframe"),
                ("Both", "both"),
            ):
                ttk.Radiobutton(
                    mode_row,
                    text=label,
                    variable=self.render_mode,
                    value=val,
                    command=self.schedule_redraw,
                ).pack(side=tk.LEFT, padx=(0, 6))

            ttk.Checkbutton(
                disp_box, text="Bounding Box", variable=self.show_bbox, command=self.schedule_redraw
            ).pack(anchor=tk.W)
            ttk.Checkbutton(
                disp_box, text="Axes Gizmo", variable=self.show_axes, command=self.schedule_redraw
            ).pack(anchor=tk.W)
            ttk.Checkbutton(
                disp_box,
                text="Backface Culling",
                variable=self.backface_cull,
                command=self.schedule_redraw,
            ).pack(anchor=tk.W)
            ttk.Button(disp_box, text="Reset Camera (R)", command=self.reset_camera).pack(
                fill=tk.X, pady=(4, 0)
            )

            # LOD & StateSwitch controls
            if meta.max_lod_count > 1 or meta.state_switches:
                sw_box = ttk.LabelFrame(side, text="LOD & State Switches", padding=6)
                sw_box.pack(fill=tk.X, pady=(0, 6))
                if meta.max_lod_count > 1:
                    row = ttk.Frame(sw_box)
                    row.pack(fill=tk.X, pady=2)
                    ttk.Label(row, text="LOD:", width=12).pack(side=tk.LEFT)
                    lod_choices = [str(i) for i in range(meta.max_lod_count)] + ["All"]
                    cb = ttk.Combobox(
                        row, textvariable=self.lod_var, values=lod_choices, state="readonly", width=16
                    )
                    cb.pack(side=tk.RIGHT, fill=tk.X, expand=True)
                    cb.bind("<<ComboboxSelected>>", lambda _e: self._reload_meshes(False))

                for var, tk_var in self.state_vars_tk.items():
                    row = ttk.Frame(sw_box)
                    row.pack(fill=tk.X, pady=2)
                    ttk.Label(row, text=f"{var}:", width=12).pack(side=tk.LEFT)
                    choices = list(self.state_label_to_idx[var].keys())
                    cb = ttk.Combobox(
                        row, textvariable=tk_var, values=choices, state="readonly", width=16
                    )
                    cb.pack(side=tk.RIGHT, fill=tk.X, expand=True)
                    cb.bind("<<ComboboxSelected>>", lambda _e: self._reload_meshes(False))

            # Sub-object visibility checklist
            sub_box = ttk.LabelFrame(side, text="Sub-Objects / Shapes", padding=6)
            sub_box.pack(fill=tk.BOTH, expand=True)
            btn_row = ttk.Frame(sub_box)
            btn_row.pack(fill=tk.X, pady=(0, 4))
            ttk.Button(btn_row, text="Show All", command=lambda: self._set_all_visible(True)).pack(
                side=tk.LEFT, expand=True, fill=tk.X, padx=(0, 2)
            )
            ttk.Button(btn_row, text="Hide All", command=lambda: self._set_all_visible(False)).pack(
                side=tk.LEFT, expand=True, fill=tk.X, padx=(2, 0)
            )

            list_canvas = tk.Canvas(sub_box, highlightthickness=0)
            vscroll = ttk.Scrollbar(sub_box, orient=tk.VERTICAL, command=list_canvas.yview)
            self.sub_inner = ttk.Frame(list_canvas)
            self.sub_inner.bind(
                "<Configure>",
                lambda _e: list_canvas.configure(scrollregion=list_canvas.bbox("all")),
            )
            list_canvas.create_window((0, 0), window=self.sub_inner, anchor=tk.NW)
            list_canvas.configure(yscrollcommand=vscroll.set)
            list_canvas.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)
            vscroll.pack(side=tk.RIGHT, fill=tk.Y)

            # Bindings
            self.canvas.bind("<ButtonPress-1>", self._on_left_down)
            self.canvas.bind("<B1-Motion>", self._on_drag)
            self.canvas.bind("<ButtonRelease-1>", self._on_release)
            self.canvas.bind("<ButtonPress-3>", self._on_right_down)
            self.canvas.bind("<B3-Motion>", self._on_drag)
            self.canvas.bind("<ButtonRelease-3>", self._on_release)
            self.canvas.bind("<MouseWheel>", self._on_wheel)
            self.canvas.bind("<Button-4>", lambda _e: self._zoom(0.88))
            self.canvas.bind("<Button-5>", lambda _e: self._zoom(1.14))
            self.canvas.bind("<Configure>", lambda _e: self.schedule_redraw())
            self.root.bind("r", lambda _e: self.reset_camera())
            self.root.bind("R", lambda _e: self.reset_camera())

        def _set_all_visible(self, flag: bool) -> None:
            for v in self.mesh_visible:
                v.set(flag)
            self.schedule_redraw()

        def _reload_meshes(self, fit_camera: bool) -> None:
            lod_txt = self.lod_var.get()
            lod_idx: Optional[int] = None if lod_txt == "All" else int(lod_txt)
            state_sel: Dict[str, Optional[int]] = {}
            for var, tk_var in self.state_vars_tk.items():
                state_sel[var] = self.state_label_to_idx[var].get(tk_var.get(), 0)

            self.meshes = extract_meshes(root_desc, lod_index=lod_idx, state_selections=state_sel)

            for child in self.sub_inner.winfo_children():
                child.destroy()
            self.mesh_visible = []
            for idx, m in enumerate(self.meshes):
                var = tk.BooleanVar(value=True)
                self.mesh_visible.append(var)
                label = f"{m.name} ({len(m.triangles)} tris)"
                if m.texture:
                    label += f" [{m.texture}]"
                ttk.Checkbutton(
                    self.sub_inner, text=label, variable=var, command=self.schedule_redraw
                ).pack(anchor=tk.W)

            self._compute_bounds()
            if fit_camera:
                self.reset_camera()
            else:
                self.schedule_redraw()

        def _compute_bounds(self) -> None:
            bmin = [float("inf")] * 3
            bmax = [float("-inf")] * 3
            for m in self.meshes:
                for x, y, z in m.positions:
                    if x < bmin[0]:
                        bmin[0] = x
                    if y < bmin[1]:
                        bmin[1] = y
                    if z < bmin[2]:
                        bmin[2] = z
                    if x > bmax[0]:
                        bmax[0] = x
                    if y > bmax[1]:
                        bmax[1] = y
                    if z > bmax[2]:
                        bmax[2] = z
            if bmin[0] == float("inf"):
                if meta.root_bounds:
                    self.bbox = list(meta.root_bounds)
                else:
                    self.bbox = [-1.0, -1.0, -1.0, 1.0, 1.0, 1.0]
            else:
                self.bbox = bmin + bmax

        def reset_camera(self) -> None:
            cx = 0.5 * (self.bbox[0] + self.bbox[3])
            cy = 0.5 * (self.bbox[1] + self.bbox[4])
            cz = 0.5 * (self.bbox[2] + self.bbox[5])
            dx = self.bbox[3] - self.bbox[0]
            dy = self.bbox[4] - self.bbox[1]
            dz = self.bbox[5] - self.bbox[2]
            radius = max(0.5, 0.5 * math.sqrt(dx * dx + dy * dy + dz * dz))
            self.target = [cx, cy, cz]
            self.distance = radius * 2.6
            self.yaw = math.radians(35.0)
            self.pitch = math.radians(22.0)
            self.schedule_redraw()

        def _on_left_down(self, event: Any) -> None:
            shift = bool(event.state & 0x0001)
            self._drag_mode = "pan" if shift else "orbit"
            self._last_xy = (event.x, event.y)
            self._dragging = True

        def _on_right_down(self, event: Any) -> None:
            self._drag_mode = "pan"
            self._last_xy = (event.x, event.y)
            self._dragging = True

        def _on_drag(self, event: Any) -> None:
            dx = event.x - self._last_xy[0]
            dy = event.y - self._last_xy[1]
            self._last_xy = (event.x, event.y)
            if self._drag_mode == "orbit":
                self.yaw -= dx * 0.01
                self.pitch = max(
                    -math.pi * 0.48, min(math.pi * 0.48, self.pitch + dy * 0.01)
                )
            elif self._drag_mode == "pan":
                scale = self.distance / max(self.fov, 100.0)
                cy, sy = math.cos(self.yaw), math.sin(self.yaw)
                cp, sp = math.cos(self.pitch), math.sin(self.pitch)
                rx, ry, rz = -sy, cy, 0.0
                ux, uy, uz = -cy * sp, -sy * sp, cp
                self.target[0] += (-dx * rx + dy * ux) * scale
                self.target[1] += (-dx * ry + dy * uy) * scale
                self.target[2] += (-dx * rz + dy * uz) * scale
            self.schedule_redraw()

        def _on_release(self, _event: Any) -> None:
            self._drag_mode = None
            self._dragging = False
            self.schedule_redraw()

        def _on_wheel(self, event: Any) -> None:
            self._zoom(0.88 if event.delta > 0 else 1.14)

        def _zoom(self, factor: float) -> None:
            self.distance = max(0.05, min(100000.0, self.distance * factor))
            self.schedule_redraw()

        def schedule_redraw(self) -> None:
            if self._pending_redraw is None:
                self._pending_redraw = self.root.after(16, self._redraw)

        def _camera_basis(self) -> Tuple[Tuple[float, float, float], Tuple[float, float, float], Tuple[float, float, float], Tuple[float, float, float]]:
            cy, sy = math.cos(self.yaw), math.sin(self.yaw)
            cp, sp = math.cos(self.pitch), math.sin(self.pitch)
            eye = (
                self.target[0] + self.distance * cp * cy,
                self.target[1] + self.distance * cp * sy,
                self.target[2] + self.distance * sp,
            )
            # Forward vector from eye to target
            fx, fy, fz = -cp * cy, -cp * sy, -sp
            # Right vector (forward x world_up(0,0,1))
            rx, ry, rz = -sy, cy, 0.0
            # Camera up (right x forward)
            ux, uy, uz = -cy * sp, -sy * sp, cp
            return eye, (rx, ry, rz), (ux, uy, uz), (fx, fy, fz)

        def _project(
            self,
            pt: Tuple[float, float, float],
            eye: Tuple[float, float, float],
            right: Tuple[float, float, float],
            up: Tuple[float, float, float],
            fwd: Tuple[float, float, float],
            hw: float,
            hh: float,
            fov: float,
        ) -> Optional[Tuple[float, float, float]]:
            dx = pt[0] - eye[0]
            dy = pt[1] - eye[1]
            dz = pt[2] - eye[2]
            cz = dx * fwd[0] + dy * fwd[1] + dz * fwd[2]
            if cz <= 0.02:
                return None
            cx = dx * right[0] + dy * right[1] + dz * right[2]
            cy = dx * up[0] + dy * up[1] + dz * up[2]
            inv = fov / cz
            return (hw + cx * inv, hh - cy * inv, cz)

        def _redraw(self) -> None:
            self._pending_redraw = None
            t0 = time.perf_counter()
            self.canvas.delete("all")
            w = max(1, self.canvas.winfo_width())
            h = max(1, self.canvas.winfo_height())
            hw, hh = 0.5 * w, 0.5 * h
            fov = min(w, h) * 0.9
            self.fov = fov

            eye, right, up, fwd = self._camera_basis()
            # Light direction (slightly above and right of camera)
            lx = -fwd[0] * 0.7 + right[0] * 0.35 + up[0] * 0.6
            ly = -fwd[1] * 0.7 + right[1] * 0.35 + up[1] * 0.6
            lz = -fwd[2] * 0.7 + right[2] * 0.35 + up[2] * 0.6
            ll = math.sqrt(lx * lx + ly * ly + lz * lz) or 1.0
            lx, ly, lz = lx / ll, ly / ll, lz / ll

            mode = self.render_mode.get()
            cull = self.backface_cull.get()
            vis_verts = 0
            vis_tris = 0
            vis_shapes = 0

            # Collect visible triangles for painter's sort
            draw_tris: List[Tuple[float, float, float, float, float, float, float, str]] = []
            # While dragging very dense models, step through triangles to keep interaction smooth
            total_active_tris = sum(
                len(m.triangles)
                for m, v in zip(self.meshes, self.mesh_visible)
                if v.get()
            )
            step = 1
            if self._dragging and total_active_tris > 12000:
                step = max(1, total_active_tris // 8000)

            for mesh, vis_var in zip(self.meshes, self.mesh_visible):
                if not vis_var.get():
                    continue
                vis_shapes += 1
                vis_verts += len(mesh.positions)
                proj = [
                    self._project(p, eye, right, up, fwd, hw, hh, fov)
                    for p in mesh.positions
                ]
                kr, kg, kb = mesh.diffuse
                if kr + kg + kb < 0.08:
                    kr, kg, kb = 0.55, 0.60, 0.68
                tris = mesh.triangles
                n_pos = len(mesh.positions)
                for ti in range(0, len(tris), step):
                    a, b, c = tris[ti]
                    if a >= n_pos or b >= n_pos or c >= n_pos:
                        continue
                    pa, pb, pc = proj[a], proj[b], proj[c]
                    if pa is None or pb is None or pc is None:
                        continue
                    # 2D signed area for backface culling
                    cross2d = (pb[0] - pa[0]) * (pc[1] - pa[1]) - (pb[1] - pa[1]) * (pc[0] - pa[0])
                    if cull and cross2d > 0.0:
                        continue
                    vis_tris += 1
                    depth = (pa[2] + pb[2] + pc[2]) * (1.0 / 3.0)
                    if mode == "wireframe":
                        fill = ""
                    else:
                        v0, v1, v2 = mesh.positions[a], mesh.positions[b], mesh.positions[c]
                        e1x, e1y, e1z = v1[0] - v0[0], v1[1] - v0[1], v1[2] - v0[2]
                        e2x, e2y, e2z = v2[0] - v0[0], v2[1] - v0[1], v2[2] - v0[2]
                        nx = e1y * e2z - e1z * e2y
                        ny = e1z * e2x - e1x * e2z
                        nz = e1x * e2y - e1y * e2x
                        nl = math.sqrt(nx * nx + ny * ny + nz * nz)
                        ndotl = abs((nx * lx + ny * ly + nz * lz) / nl) if nl > 1e-12 else 0.5
                        shade = 0.25 + 0.75 * ndotl
                        r8 = max(0, min(255, int(kr * shade * 255)))
                        g8 = max(0, min(255, int(kg * shade * 255)))
                        b8 = max(0, min(255, int(kb * shade * 255)))
                        fill = f"#{r8:02x}{g8:02x}{b8:02x}"
                    draw_tris.append((depth, pa[0], pa[1], pb[0], pb[1], pc[0], pc[1], fill))

            draw_tris.sort(key=lambda item: item[0], reverse=True)
            outline = "#38bdf8" if mode == "wireframe" else ("#111827" if mode == "both" else "")
            create_poly = self.canvas.create_polygon
            for _d, x0, y0, x1, y1, x2, y2, fill in draw_tris:
                create_poly(x0, y0, x1, y1, x2, y2, fill=fill, outline=outline)

            # Optional bounding box wireframe
            if self.show_bbox.get():
                x0, y0, z0, x1, y1, z1 = self.bbox
                corners = [
                    (x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0),
                    (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1),
                ]
                pc = [self._project(c, eye, right, up, fwd, hw, hh, fov) for c in corners]
                edges = (
                    (0, 1), (1, 2), (2, 3), (3, 0),
                    (4, 5), (5, 6), (6, 7), (7, 4),
                    (0, 4), (1, 5), (2, 6), (3, 7),
                )
                for i, j in edges:
                    if pc[i] is not None and pc[j] is not None:
                        self.canvas.create_line(
                            pc[i][0], pc[i][1], pc[j][0], pc[j][1],
                            fill="#f59e0b", dash=(4, 3),
                        )

            # Optional 3D axes gizmo
            if self.show_axes.get():
                ox, oy, oz = self.target
                alen = max(0.3, self.distance * 0.14)
                p0 = self._project((ox, oy, oz), eye, right, up, fwd, hw, hh, fov)
                if p0 is not None:
                    for vec, col, lbl in (
                        ((ox + alen, oy, oz), "#ef4444", "X"),
                        ((ox, oy + alen, oz), "#22c55e", "Y"),
                        ((ox, oy, oz + alen), "#3b82f6", "Z"),
                    ):
                        p1 = self._project(vec, eye, right, up, fwd, hw, hh, fov)
                        if p1 is not None:
                            self.canvas.create_line(p0[0], p0[1], p1[0], p1[1], fill=col, width=2)
                            self.canvas.create_text(p1[0], p1[1], text=lbl, fill=col, font=("Consolas", 9, "bold"))

            dt_ms = (time.perf_counter() - t0) * 1000.0
            bx = self.bbox[3] - self.bbox[0]
            by = self.bbox[4] - self.bbox[1]
            bz = self.bbox[5] - self.bbox[2]
            self.stats_label.config(
                text=(
                    f"File:      {file_path.name} ({file_size:,} B)\n"
                    f"Objects:   {stats_all['unique_objects']}  |  Textures: {len(stats_all['textures'])}\n"
                    f"Shapes:    {vis_shapes} / {len(self.meshes)} visible\n"
                    f"Vertices:  {vis_verts:,} (file: {stats_all['total_vertices']:,})\n"
                    f"Triangles: {vis_tris:,} (file: {stats_all['total_triangles']:,})\n"
                    f"Bounds:    {bx:.2f} x {by:.2f} x {bz:.2f} m\n"
                    f"Frame:     {dt_ms:.1f} ms"
                    + (f" (1/{step} drag)" if step > 1 else "")
                )
            )

        def run(self) -> None:
            self.root.mainloop()

    ViewerApp().run()


# ---------------------------------------------------------------------------
# Command-line interface
# ---------------------------------------------------------------------------

def _parse_state_args(items: Sequence[str]) -> Dict[str, Optional[int]]:
    out: Dict[str, Optional[int]] = {}
    for item in items:
        if "=" not in item:
            raise SystemExit(f"Invalid --state value '{item}'. Use VAR=INDEX or VAR=all.")
        var, val = item.split("=", 1)
        out[var] = None if val.lower() == "all" else int(val)
    return out


def cmd_inspect(args: argparse.Namespace) -> int:
    path = Path(args.input)
    root, consumed, total = read_3do(path)
    stats = collect_stats(root)
    if args.json:
        payload = {
            "file": str(path),
            "size_bytes": total,
            "consumed_bytes": consumed,
            "stats": stats,
        }
        print(json.dumps(payload, indent=2))
        return 0

    print(f"File: {path} ({total:,} bytes, parsed {consumed:,} bytes)")
    if consumed != total:
        print(f"Warning: {total - consumed} trailing bytes after root object.")
    print(
        f"Summary: {stats['unique_objects']} objects, "
        f"{stats['total_vertices']:,} vertices, "
        f"{stats['total_triangles']:,} triangles, "
        f"{len(stats['textures'])} textures"
    )
    if stats["textures"]:
        print(f"Textures: {', '.join(stats['textures'])}")
    if stats["state_variables"]:
        print(f"State switches: {', '.join(stats['state_variables'])}")
    print("Classes:")
    for cls_name, cnt in stats["class_counts"].items():
        print(f"  {cls_name}: {cnt}")
    print("\nScene Tree:")
    print(format_tree(root, max_depth=args.max_depth))
    return 0


def cmd_dump(args: argparse.Namespace) -> int:
    path = Path(args.input)
    root, consumed, total = read_3do(path)
    payload = descriptor_to_json_dict(root, include_geometry=args.include_geometry)
    payload["source_file"] = path.name
    payload["source_bytes"] = total
    payload["consumed_bytes"] = consumed
    text = json.dumps(payload, indent=2)
    if args.output:
        out = Path(args.output)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(text, encoding="utf-8")
        print(f"Wrote JSON dump to {out} ({len(text):,} chars)")
    else:
        print(text)
    return 0


def cmd_write(args: argparse.Namespace) -> int:
    in_path = Path(args.input)
    out_path = Path(args.output)
    data = json.loads(in_path.read_text(encoding="utf-8"))
    root = descriptor_from_json_dict(data)
    written = write_3do(out_path, root)
    print(f"Wrote {out_path} ({written:,} bytes)")
    return 0


def cmd_roundtrip(args: argparse.Namespace) -> int:
    in_path = Path(args.input)
    out_path = Path(args.output)
    orig = in_path.read_bytes()
    root, consumed = read_3do_bytes(orig)
    rebuilt = write_3do_bytes(root)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_bytes(rebuilt)
    exact = orig == rebuilt
    print(
        f"Round-trip {in_path.name}: orig={len(orig):,} B, "
        f"parsed={consumed:,} B, rebuilt={len(rebuilt):,} B, "
        f"byte_exact={exact}"
    )
    if args.verify and not exact:
        first_diff = next(
            (i for i in range(min(len(orig), len(rebuilt))) if orig[i] != rebuilt[i]),
            min(len(orig), len(rebuilt)),
        )
        print(f"ERROR: First byte difference at offset 0x{first_diff:x}", file=sys.stderr)
        return 1
    return 0


def cmd_export_obj(args: argparse.Namespace) -> int:
    in_path = Path(args.input)
    out_path = Path(args.output)
    root, _consumed, _total = read_3do(in_path)
    lod_idx = None if args.all_lods else args.lod
    state_sel = _parse_state_args(args.state)
    meshes = extract_meshes(
        root, lod_index=lod_idx, state_selections=state_sel, all_states=args.all_states
    )
    n_mesh, n_vert, n_tri = export_obj(meshes, out_path, write_mtl=not args.no_mtl)
    print(
        f"Exported {n_mesh} shapes ({n_vert:,} vertices, {n_tri:,} triangles) to {out_path}"
    )
    return 0


def cmd_import_obj(args: argparse.Namespace) -> int:
    in_path = Path(args.input)
    out_path = Path(args.output)
    root = import_obj_to_3do(in_path)
    written = write_3do(out_path, root)
    print(f"Built {out_path} ({written:,} bytes, {root.child_count} shapes) from {in_path}")
    return 0


def cmd_view(args: argparse.Namespace) -> int:
    in_path = Path(args.input)
    root, _consumed, total = read_3do(in_path)
    state_sel = _parse_state_args(args.state)
    launch_viewer(
        in_path,
        root,
        total,
        initial_lod=args.lod,
        initial_states=state_sel,
    )
    return 0


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        prog="nr2003_3do.py",
        description=(
            "Read, write, inspect, convert, and view NR2003 .3do 3D model files. "
            "Uses only the Python standard library."
        ),
    )
    sub = p.add_subparsers(dest="command", required=True)

    sp_insp = sub.add_parser("inspect", help="Show the scene tree and stats for a .3do file.")
    sp_insp.add_argument("input", help="Path to the input .3do file.")
    sp_insp.add_argument("--max-depth", type=int, default=None, help="Limit tree depth.")
    sp_insp.add_argument("--json", action="store_true", help="Print summary stats as JSON.")
    sp_insp.set_defaults(func=cmd_inspect)

    sp_dump = sub.add_parser("dump", help="Dump the parsed .3do object graph as JSON.")
    sp_dump.add_argument("input", help="Path to the input .3do file.")
    sp_dump.add_argument("-o", "--output", default=None, help="Write JSON to this file.")
    sp_dump.add_argument(
        "--include-geometry",
        action="store_true",
        help="Include full vertex, UV, normal, and index arrays (required for 'write').",
    )
    sp_dump.set_defaults(func=cmd_dump)

    sp_write = sub.add_parser("write", help="Write a .3do binary file from a full JSON dump.")
    sp_write.add_argument("input", help="Path to a JSON file created with 'dump --include-geometry'.")
    sp_write.add_argument("output", help="Path to the output .3do file.")
    sp_write.set_defaults(func=cmd_write)

    sp_rt = sub.add_parser("roundtrip", help="Read a .3do file and write it back to binary.")
    sp_rt.add_argument("input", help="Path to the input .3do file.")
    sp_rt.add_argument("output", help="Path to the output .3do file.")
    sp_rt.add_argument(
        "--verify", action="store_true", help="Exit with an error if output is not byte-exact."
    )
    sp_rt.set_defaults(func=cmd_roundtrip)

    sp_exp = sub.add_parser("export-obj", help="Export a .3do file to Wavefront .obj + .mtl.")
    sp_exp.add_argument("input", help="Path to the input .3do file.")
    sp_exp.add_argument("output", help="Path to the output .obj file.")
    sp_exp.add_argument("--lod", type=int, default=0, help="LOD branch index to export (default: 0).")
    sp_exp.add_argument("--all-lods", action="store_true", help="Export all LOD branches.")
    sp_exp.add_argument(
        "--state",
        action="append",
        default=[],
        help="Select a StateSwitch branch as VAR=INDEX or VAR=all (repeatable).",
    )
    sp_exp.add_argument("--all-states", action="store_true", help="Export all StateSwitch branches.")
    sp_exp.add_argument("--no-mtl", action="store_true", help="Do not write a .mtl material file.")
    sp_exp.set_defaults(func=cmd_export_obj)

    sp_imp = sub.add_parser("import-obj", help="Build a valid NR2003 .3do file from a Wavefront .obj.")
    sp_imp.add_argument("input", help="Path to the input .obj file.")
    sp_imp.add_argument("output", help="Path to the output .3do file.")
    sp_imp.set_defaults(func=cmd_import_obj)

    sp_view = sub.add_parser("view", help="Open the interactive tkinter 3D viewer.")
    sp_view.add_argument("input", help="Path to the input .3do file.")
    sp_view.add_argument("--lod", type=int, default=0, help="Initial LOD index (default: 0).")
    sp_view.add_argument(
        "--state",
        action="append",
        default=[],
        help="Initial StateSwitch selection as VAR=INDEX or VAR=all (repeatable).",
    )
    sp_view.set_defaults(func=cmd_view)

    return p


def main(argv: Optional[Sequence[str]] = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)
    try:
        return args.func(args)
    except ArchiveError as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
