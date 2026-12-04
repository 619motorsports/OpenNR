"""Build Config data and publish its real storage points and initializer endpoint."""
from pathlib import Path
import argparse
import hashlib
import json
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
DIGEST = 'fa403f159bd137fb0dc4ce2d77bae88440c783a08cfd23b0e9f31ecbd20ac0a3'
ZERO_START, ZERO_BYTES = 0x437000, 0x11598
NAMES = {
    '.data$CT': (0x4327e8, b'TriListDescriptor\0'),
    '.data$CG': (0x432814, b'GeometryDescriptor\0'),
}
CPP_START, CPP_BYTES = 0x432000, 184
CPP_SECTION = '.data$CI'
CPP_OWNER = '?crt_cpp_initializers_00432000@config@menus@nr2003@@3RCR6AXXZC'
CPP_ENTRY_SUFFIX = '@config@menus@nr2003@@YAXXZ'
FLOAT_CONSTANTS = {
    '.rdata$CO': (0x42f850, bytes.fromhex('0000803f'),
                 '?startup_float_numerator_0042f850@config@menus@nr2003@@3MB'),
    '.rdata$CP': (0x42f858, bytes.fromhex('cdcc0c40'),
                 '?startup_float_divisor_0042f858@config@menus@nr2003@@3MB'),
}

C_START, C_BYTES = 0x4320bc, 16
C_SECTION = '.data$CK'
C_OWNER = '?crt_c_initializers_004320bc@config@menus@nr2003@@3RCR6AXXZC'
C_END = '?crt_c_initializers_end_004320cc@config@menus@nr2003@@3RCR6AXXZC'
C_INITIALIZERS = (
    (0x4320c0, 0x424a97, '?initialize_onexit_vector_00424a97@config@menus@nr2003@@YAXXZ'),
    (0x4320c4, 0x4255a9, '?initialize_stream_table_004255a9@config@menus@nr2003@@YAXXZ'),
    (0x4320c8, 0x42ba2f, '?initialize_multibyte_0042ba2f@config@menus@nr2003@@YAXXZ'),
)
STREAM_START, STREAM_BYTES = 0x433370, 0x280
STREAM_SECTION = '.data$CL'
STREAM_VIEW = '?crt_inline_stream_records_00433370@config@menus@nr2003@@3RCEC'
STREAM_POINTS = {
    STREAM_VIEW: 0,
    '?crt_stdout_00433390@config@menus@nr2003@@3PAEA': 0x20,
    '?crt_stderr_004333b0@config@menus@nr2003@@3PAEA': 0x40,
}
STREAM_BUFFER_OFFSET = 0x10580
CPP_END = '?crt_cpp_initializers_end_004320b8@config@menus@nr2003@@3RCR6AXXZC'
INITIALIZED_ZERO_WINDOWS = {
    '.data$CS': (0x436618, 0x674, '?config_runtime_zero_00436618@config@menus@nr2003@@3PAEA'),
    '.data$CU': (0x436d98, 0x268, '?config_indices_zero_00436d98@config@menus@nr2003@@3PAEA'),
}


def inline_stream_bytes(pointer):
    payload = bytearray(STREAM_BYTES)
    fields = {0: pointer, 8: pointer, 0x0c: 0x101, 0x18: 0x1000,
              0x2c: 2, 0x30: 1, 0x4c: 2, 0x50: 2}
    for offset, value in fields.items():
        struct.pack_into('<I', payload, offset, value)
    return bytes(payload)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def native_data():
    path = ROOT / 'NR_stock/Papyrus/NASCAR Racing 2003 Season/config.exe'
    data = path.read_bytes()
    if digest(data) != DIGEST:
        raise ValueError('The original Config image does not match the recovered image.')
    pe, = struct.unpack_from('<I', data, 60)
    machine, count = struct.unpack_from('<HH', data, pe + 4)
    optional_size, = struct.unpack_from('<H', data, pe + 20)
    sections = [struct.unpack_from('<8sIIII12xI', data, pe + 24 + optional_size + 40 * i)
                for i in range(count)]
    section, = [s for s in sections if s[0].rstrip(b'\0') == b'.data']
    if machine != 0x14c or section[1:] != (0x16598, 0x32000, 0x5000, 0x32000, 0xc0000040):
        raise ValueError('The native Config data section changed.')
    for address, payload in NAMES.values():
        offset = address - 0x400000 - section[2] + section[4]
        if data[offset:offset + len(payload)] != payload:
            raise ValueError('A native descriptor name changed.')
    offset = CPP_START - 0x400000 - section[2] + section[4]
    cpp_initializers = struct.unpack_from('<46I', data, offset)
    if cpp_initializers[0] != 0 or not all(cpp_initializers[1:]):
        raise ValueError('The native C++ initializer range must have one leading null.')
    offset = C_START - 0x400000 - section[2] + section[4]
    expected = (0, *(target for _, target, _ in C_INITIALIZERS))
    if struct.unpack_from('<4I', data, offset) != expected:
        raise ValueError('The native C-initializer range changed.')
    offset = STREAM_START - 0x400000 - section[2] + section[4]
    if data[offset:offset + STREAM_BYTES] != inline_stream_bytes(ZERO_START + STREAM_BUFFER_OFFSET):
        raise ValueError('The native inline stream storage changed.')
    for start, size, _ in INITIALIZED_ZERO_WINDOWS.values():
        offset = start - 0x400000 - section[2] + section[4]
        if data[offset:offset + size] != bytes(size):
            raise ValueError('The native initialized zero window changed.')
    readonly, = [s for s in sections if s[0].rstrip(b'\0') == b'.rdata']
    if readonly[5] != 0x40000040:
        raise ValueError('The native Config constants must remain readonly.')
    for address, payload, _ in FLOAT_CONSTANTS.values():
        relative = address - 0x400000 - readonly[2]
        if not 0 <= relative <= readonly[3] - len(payload):
            raise ValueError('A native Config float is outside its file-backed section.')
        offset = readonly[4] + relative
        if data[offset:offset + len(payload)] != payload:
            raise ValueError('A native Config float constant changed.')
    reloc_rva, reloc_bytes = struct.unpack_from('<II', data, pe + 24 + 96 + 5 * 8)
    characteristics, = struct.unpack_from('<H', data, pe + 22)
    if not characteristics & 1 or (reloc_rva, reloc_bytes) != (0, 0):
        raise ValueError('Expected fixed-base Config pointer literals and stripped relocations.')
    return section, cpp_initializers


def inspect_owner(data, owner_name, cpp_initializers):
    machine, count, _, table, total, optional, _ = struct.unpack_from('<HHIIIHH', data)
    if machine != 0x14c or optional or table < 20 + 40 * count:
        raise ValueError('Expected a regular source-built Win32 COFF object.')
    string_at = table + total * 18
    string_size, = struct.unpack_from('<I', data, string_at)
    if string_size < 4 or string_at + string_size != len(data):
        raise ValueError('Invalid COFF string table.')
    strings = data[string_at:]
    symbols = {}
    index = 0
    while index < total:
        name, value, section, kind, storage, auxiliary = struct.unpack_from('<8sIhHBB', data, table + index * 18)
        if name[:4] == bytes(4):
            offset, = struct.unpack_from('<I', name, 4)
            if not 4 <= offset < string_size or 0 not in strings[offset:]:
                raise ValueError('Invalid COFF symbol name.')
            name = strings[offset:].split(b'\0', 1)[0]
        else:
            name = name.split(b'\0', 1)[0]
        symbols[index] = (name.decode('ascii'), value, section, kind, storage, auxiliary)
        index += 1 + auxiliary
    if index != total:
        raise ValueError('Invalid auxiliary symbol records.')
    sections = {}
    readonly = {}
    writable = set()
    for number in range(1, count + 1):
        at = 20 + (number - 1) * 40
        name, _, _, size, raw, relocations, _, nrel, _, flags = struct.unpack_from('<8sIIIIIIHHI', data, at)
        name = name.rstrip(b'\0').decode('ascii')
        if name.startswith('/'):
            offset = int(name[1:])
            if not 4 <= offset < string_size or 0 not in strings[offset:]:
                raise ValueError('Invalid COFF section name.')
            name = strings[offset:].split(b'\0', 1)[0].decode('ascii')
        if (flags & 0x20 and size) or name.startswith('.CRT'):
            raise ValueError('The Config data owner must add no code or runtime initializer.')
        if size and flags & 0x80000000 and flags & (0x40 | 0x80):
            if name in sections:
                raise ValueError('Duplicate allocated data section.')
            sections[name] = (number, size, raw, relocations, nrel, flags)
            writable.add(name)
        elif size and flags & 0x40 and not flags & 0x80000000 and not name.startswith(('.debug', '.drectve')):
            if name in readonly:
                raise ValueError('Duplicate allocated readonly data section.')
            readonly[name] = (number, size, raw, relocations, nrel, flags)
    if writable != {'.bss$CF', C_SECTION, CPP_SECTION, STREAM_SECTION, *NAMES, *INITIALIZED_ZERO_WINDOWS}:
        raise ValueError('Unexpected writable storage in the Config data owner.')
    if set(readonly) != set(FLOAT_CONSTANTS):
        raise ValueError('Unexpected readonly storage in the Config data owner.')
    for name, (_, payload, symbol_name) in FLOAT_CONSTANTS.items():
        number, size, raw, _, nrel, flags = readonly[name]
        if (size, nrel, flags) != (4, 0, 0x40300040) or data[raw:raw + size] != payload:
            raise ValueError('Expected an independent exact readonly Config float32 owner.')
        symbol, = [s for s in symbols.values() if s[0] == symbol_name]
        if symbol[1:] != (0, number, 0, 2, 0):
            raise ValueError('A Config float must own its whole separate compiled section.')
    number, size, raw, _, nrel, flags = sections['.bss$CF']
    if (size, raw, nrel, flags) != (ZERO_BYTES, 0, 0, 0xc0d00080):
        raise ValueError('Expected the whole aligned, file-byte-free Config zero tail.')
    owner, = [s for s in symbols.values() if s[0] == owner_name]
    if owner[1:] != (0, number, 0, 2, 0):
        raise ValueError('The zero owner must be a real strong whole-section data symbol.')
    zero_number = number
    for name, (_, payload) in NAMES.items():
        _, size, raw, _, nrel, flags = sections[name]
        if size != len(payload) or nrel or flags != 0xc0300040 or data[raw:raw + size] != payload:
            raise ValueError('Expected a separate exact writable descriptor-name payload.')
    for section_name, (_, expected_size, symbol_name) in INITIALIZED_ZERO_WINDOWS.items():
        number, size, raw, _, nrel, flags = sections[section_name]
        if (size != expected_size or nrel or flags & 0xff0fffff != 0xc0000040
                or data[raw:raw + size] != bytes(size)):
            raise ValueError('Expected an exact file-backed zero window.')
        symbol, = [s for s in symbols.values() if s[0] == symbol_name]
        if symbol[1:] != (0, number, 0, 2, 0):
            raise ValueError('A zero window must own its whole compiled section.')
    bindings = []
    number, size, raw, rel, nrel, flags = sections[CPP_SECTION]
    expected_cpp_relocs = len(cpp_initializers) - 1 if cpp_initializers is not None else 45
    if ((size, nrel, flags) != (CPP_BYTES, expected_cpp_relocs, 0xc0400040)
            or data[raw:raw + size] != bytes(CPP_BYTES)):
        raise ValueError('Expected the exact initialized C++ callback range.')
    table_owner, = [s for s in symbols.values() if s[0] == CPP_OWNER]
    if table_owner[1:] != (0, number, 0, 2, 0):
        raise ValueError('The C++ initializer begin must own its whole compiled section.')
    records = sorted(struct.unpack_from('<IIH', data, rel + 10 * i) for i in range(nrel))
    if cpp_initializers is not None:
        for i, ((offset, index, kind), target_address) in enumerate(zip(records, cpp_initializers[1:]), 1):
            target_name, *metadata = symbols[index]
            if (offset != i * 4 or kind != 6 or metadata != [0, 0, 32, 2, 0]
                    or not target_name.endswith(f'_{target_address:08x}{CPP_ENTRY_SUFFIX}')):
                raise ValueError('A C++ initializer must bind its exact native entry to typed source.')
            bindings.append(dict(native_address=CPP_START + offset, native_entry=target_address, source_symbol=target_name))
    number, size, raw, rel, nrel, flags = sections[C_SECTION]
    if ((size, nrel, flags) != (C_BYTES, len(C_INITIALIZERS), 0xc0300040)
            or data[raw:raw + size] != bytes(C_BYTES)):
        raise ValueError('Expected the exact initialized C-callback range.')
    table_owner, = [s for s in symbols.values() if s[0] == C_OWNER]
    if table_owner[1:] != (0, number, 0, 2, 0):
        raise ValueError('The C-initializer begin must own its whole compiled section.')
    records = sorted(struct.unpack_from('<IIH', data, rel + 10 * i) for i in range(nrel))
    for (offset, index, kind), (address, target_address, target_name) in zip(records, C_INITIALIZERS):
        if (offset != address - C_START or kind != 6
                or symbols[index] != (target_name, 0, 0, 32, 2, 0)):
            raise ValueError('A C-initializer must bind its real typed source callback.')
        bindings.append(dict(native_address=address, native_entry=target_address, source_symbol=target_name))
    number, size, raw, rel, nrel, flags = sections[STREAM_SECTION]
    if ((size, nrel, flags) != (STREAM_BYTES, 2, 0xc0400040)
            or data[raw:raw + size] != inline_stream_bytes(STREAM_BUFFER_OFFSET)):
        raise ValueError('Expected the exact initialized inline stream storage.')
    stream_owner, = [s for s in symbols.values()
                     if s[0].startswith('?config_inline_stream_storage_00433370@config@menus@nr2003@@')]
    if stream_owner[1:] != (0, number, 0, 2, 0):
        raise ValueError('The inline stream owner must cover its whole compiled section.')
    records = sorted(struct.unpack_from('<IIH', data, rel + 10 * i) for i in range(nrel))
    for (offset, index, kind), expected_offset in zip(records, (0, 8)):
        if (offset != expected_offset or kind != 6
                or symbols[index] != (owner_name, 0, zero_number, 0, 2, 0)):
            raise ValueError('An inline stream pointer must bind the real zero owner.')
    return bindings, stream_owner[0]


def build(compiler, views_path, output):
    output = output.resolve()
    if output.is_relative_to((ROOT / 'src').resolve()):
        raise ValueError('Do not write Config data build products under src.')
    if compiler.name.lower() != 'cl.exe':
        raise ValueError('Use the MSVC x86 compiler for the Config data owner.')
    stock_path = ROOT / 'NR_stock/Papyrus/NASCAR Racing 2003 Season/config.exe'
    section, cpp_initializers = native_data() if stock_path.exists() else (
        (b'.data', 0x16598, 0x32000, 0x5000, 0x32000, 0xc0000040), None)
    source = ROOT / 'src/menus/config_image_data.cpp'
    source_hash = digest(source.read_bytes().replace(b'\r\n', b'\n'))
    manifest = json.loads(views_path.read_bytes())
    if (manifest['original_sha256'], manifest['owner_source_sha256'],
            manifest['zero_start'], manifest['zero_bytes']) != (DIGEST, source_hash, ZERO_START, ZERO_BYTES):
        raise ValueError('The Config view manifest does not match its source and native owner.')
    owner = manifest['owner_symbol']
    allowed = ((ZERO_START, ZERO_BYTES, owner), *INITIALIZED_ZERO_WINDOWS.values())
    names = {window_owner for _, _, window_owner in allowed}
    views = []
    for view in manifest['views']:
        name, address = view['name'], view['native_address']
        window = next((w for w in allowed if type(address) is int and w[0] <= address < w[0] + w[1]), None)
        if not name or name in names or window is None:
            raise ValueError('Invalid or duplicate Config zero-data point.')
        names.add(name)
        views.append(dict(name=name, owner=window[2], offset=address - window[0], bytes=0))
    output.parent.mkdir(parents=True, exist_ok=True)
    raw = output.with_suffix('.raw.obj')
    subprocess.run([str(compiler), '/nologo', '/c', '/std:c++17', '/W4', '/WX', '/Zl',
                    '/Fo' + str(raw), str(source)], check=True)
    compiled = raw.read_bytes()
    bindings, stream_owner = inspect_owner(compiled, owner, cpp_initializers)
    recipe = output.with_suffix('.recipe.json')
    c_end_view = dict(name=C_END, owner=C_OWNER, offset=C_BYTES, bytes=0)
    stream_views = [dict(name=name, owner=stream_owner, offset=offset, bytes=0)
                    for name, offset in STREAM_POINTS.items()]
    cpp_end_view = dict(name=CPP_END, owner=CPP_OWNER, offset=CPP_BYTES, bytes=0)
    owners = [dict(name=window_owner, bytes=size) for _, size, window_owner in allowed]
    owners.extend([dict(name=C_OWNER, bytes=C_BYTES),
                   dict(name=stream_owner, bytes=STREAM_BYTES), dict(name=CPP_OWNER, bytes=CPP_BYTES)])
    recipe.write_text(json.dumps(dict(source_sha256=digest(compiled),
                                     owners=owners, views=[*views, c_end_view, *stream_views, cpp_end_view]), indent=2) + '\n', encoding='utf-8')
    subprocess.run([sys.executable, str(ROOT / 'tools/publish-coff-views.py'),
                    str(raw), str(recipe), '--output', str(output)], check=True)
    if digest(source.read_bytes().replace(b'\r\n', b'\n')) != source_hash or raw.read_bytes() != compiled:
        raise ValueError('A compiler input changed during Config data publication.')
    facts = dict(original_sha256=DIGEST, source_sha256=source_hash, raw_coff_sha256=digest(compiled),
                 output_sha256=digest(output.read_bytes()), manifest_sha256=digest(views_path.read_bytes()),
                 zero_start=ZERO_START, zero_bytes=ZERO_BYTES, raw_zero_bytes=0, owner_symbol=owner,
                 point_views=views, positive_name_bytes=37, initializer_bindings=bindings,
                 native_base_relocations=dict(stripped=True, rva=0, bytes=0),
                 readonly_float_constants=[dict(native_address=address, bytes=payload.hex(),
                                                owner_symbol=symbol)
                                           for address, payload, symbol in FLOAT_CONSTANTS.values()],
                 c_initializer_range=dict(native_start=C_START, native_end_exclusive=C_START + C_BYTES,
                                          bytes=C_BYTES, owner_symbol=C_OWNER, end_view=c_end_view,
                                          native_object_extent_not_claimed=True),
                 cpp_initializer_range=dict(native_start=CPP_START, native_end_exclusive=CPP_START + CPP_BYTES,
                                            bytes=CPP_BYTES, owner_symbol=CPP_OWNER, end_view=cpp_end_view),
                 inline_stream_storage=dict(native_start=STREAM_START,
                                            native_end_exclusive=STREAM_START + STREAM_BYTES,
                                            bytes=STREAM_BYTES, owner_symbol=stream_owner,
                                            compiled_alignment=8,
                                            point_views=stream_views,
                                            pointer_fields=[dict(offset=offset, owner=owner,
                                                                 addend=STREAM_BUFFER_OFFSET)
                                                            for offset in (0, 8)]),
                 initialized_zero_windows=[dict(native_start=start, bytes=size, owner_symbol=window_owner)
                                           for start, size, window_owner in INITIALIZED_ZERO_WINDOWS.values()],
                 native_section=[part.decode('ascii').rstrip('\0') if isinstance(part, bytes) else part for part in section],
                 scope='Config loader-zero storage, two writable names, readonly float constants, typed C and C++ initializer ranges, and initialized inline stream storage. No broader object extent, complete initializer behavior or final PE placement claim.')
    output.with_suffix('.layout.json').write_text(json.dumps(facts, indent=2) + '\n', encoding='utf-8')
    raw.unlink()
    return facts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True, type=Path)
    parser.add_argument('--views', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    facts = build(args.compiler, args.views, args.output)
    print(f"Published {len(facts['point_views'])} Config zero points, {len(STREAM_POINTS)} stream points and two initializer endpoints. No component code ran.")


if __name__ == '__main__':
    main()
