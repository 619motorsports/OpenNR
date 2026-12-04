"""Publish compiled renderer interface points in their real readonly records."""
from pathlib import Path
import argparse
import hashlib
import json
import runpy
import struct

ROOT = Path(__file__).resolve().parents[1]
DIGEST = '73a3eaf2875023e9b7a6057e299f0fa1fac99d32de6efb0a07e9724c27682840'
START, SIZE = 0x100662e4, 80
SECTION = '.rdata$R'
OWNER = '_ogl_compiled_adapter_words_100662e4'
WORDS = (
    0x10023040, 0x10023050, 0, 0x10022bc0, 0x10022bd0, 0x10016c20,
    0x10057a30, 0x10057a30, 0x10005b00, 0x10005bf0, 0x10005a30,
    0x10057a30, 0x10057a30, 0x10005bd0, 0x10005bd0, 0x10005c80,
    0x10057a30, 0x10057a30, 0x10005a30, 0x10057a30,
)
TARGETS = {
    0x10023040: '?add_reference_ogl_archive_10023040@graphics@nr@@YIXPAX@Z',
    0x10023050: '?release_ogl_archive_10023050@graphics@nr@@YI_NPAX@Z',
    0x10022bc0: '?ogl_compiled_name_10022bc0@graphics@nr@@YAPBDXZ',
    0x10022bd0: '?delete_ogl_resource_adapter_10022bd0@graphics@nr@@YIPAXPAX0I@Z',
    0x10016c20: '?ogl_resource_adapter_identity_10016c20@graphics@nr@@YIPAXPAX@Z',
    0x10057a30: '?ogl_shared_exit_callback_10057a30@graphics@nr@@YAXXZ',
    0x10005b00: '?ogl_default_false_10005b00@graphics@nr@@YI_NPAX@Z',
    0x10005bf0: '?ogl_empty_one_word_10005bf0@graphics@nr@@YGXI@Z',
    0x10005a30: '?ogl_default_true_10005a30@graphics@nr@@YI_NPAX@Z',
    0x10005bd0: '?ogl_empty_three_words_10005bd0@graphics@nr@@YEXPAXIII@Z',
    0x10005c80: '?ogl_empty_two_words_10005c80@graphics@nr@@YGXII@Z',
    0x1001e4a0: '?get_ogl_resource_auxiliary_vector_1001e4a0@graphics@nr@@YEPAXPAX0@Z',
    0x10022c50: '?ogl_compiled_name_10022c50@graphics@nr@@YAPBDXZ',
    0x10022c60: '?delete_ogl_resource_instance_10022c60@graphics@nr@@YIPAXPAX0I@Z',
    0x10016c30: '?ogl_resource_instance_identity_10016c30@graphics@nr@@YIPAXPAX@Z',
    0x10022c00: '?capture_ogl_tso_child_10022c00@graphics@nr@@YEXPAX0@Z',
    0x10022c10: '?set_ogl_tso_child_vector_10022c10@graphics@nr@@YEXPAXIII@Z',
    0x10022c20: '?test_ogl_resource_instance_child_10022c20@graphics@nr@@YI_NPAX@Z',
    0x10022c30: '?forward_ogl_tso_phase34_10022c30@graphics@nr@@YEXPAX@Z',
    0x10022c40: '?forward_ogl_tso_phase38_10022c40@graphics@nr@@YEXPAX@Z',
    0x1005954c: '?ogl_purecall_1005954c@graphics@nr@@YAXXZ',
}
VIEWS = (
    ('?ogl_resource_adapter_reference_table_100662e4@graphics@nr@@3QBEB', 0),
    ('?ogl_resource_adapter_table_100662f0@graphics@nr@@3QBEB', 12),
)
INSTANCE_START = 0x10066334
INSTANCE_OWNER = '_ogl_compiled_instance_words_10066334'
INSTANCE_WORDS = (
    0x1001e4a0, 0x10023040, 0x10023050, 0x10022c50, 0x10022c60, 0x10016c30,
    0x10057a30, 0x10057a30, 0x10005b00, 0x10022c00, 0x10005a30, 0x10057a30,
    0x10057a30, 0x10022c10, 0x10005bd0, 0x10005c80, 0x10057a30, 0x10057a30,
    0x10022c20, 0x10057a30, 0x10022c30, 0x10022c40, 0x1005954c,
)
INSTANCE_VIEWS = (
    ('?ogl_resource_instance_table_10066334@graphics@nr@@3PAPAXA', 0),
    ('?ogl_resource_instance_table_10066338@graphics@nr@@3PAPAXA', 4),
    ('?ogl_resource_instance_table_10066340@graphics@nr@@3PAPAXA', 12),
    ('?ogl_resource_instance_table_1006638c@graphics@nr@@3PAPAXA', 88),
)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def native_data(start=START, words=WORDS):
    size_bytes = 4 * len(words)
    image = (ROOT / 'NR_stock/Papyrus/NASCAR Racing 2003 Season/rend_ogl.dll').read_bytes()
    if digest(image) != DIGEST:
        raise ValueError('The original renderer does not match the recovered image.')
    pe, = struct.unpack_from('<I', image, 60)
    machine, count = struct.unpack_from('<HH', image, pe + 4)
    optional_size, = struct.unpack_from('<H', image, pe + 20)
    optional = pe + 24
    magic, = struct.unpack_from('<H', image, optional)
    base, = struct.unpack_from('<I', image, optional + 28)
    sections = [struct.unpack_from('<8sIIII12xI', image, optional + optional_size + 40 * i)
                for i in range(count)]
    if (machine, magic, base) != (0x14c, 0x10b, 0x10000000):
        raise ValueError('Expected the original Win32 renderer image.')

    def offset(rva, size):
        section, = [s for s in sections if s[2] <= rva and rva + size <= s[2] + s[3]]
        return section[4] + rva - section[2], section

    at, section = offset(start - base, size_bytes)
    payload = image[at:at + size_bytes]
    if payload != struct.pack(f'<{len(words)}I', *words) or section[5] & 0xe0000040 != 0x40000040:
        raise ValueError('The exact native readonly records changed.')
    rva, size = struct.unpack_from('<II', image, optional + 96 + 5 * 8)
    cursor, _ = offset(rva, size)
    end, relocations = cursor + size, []
    while cursor < end:
        page, block_size = struct.unpack_from('<II', image, cursor)
        if block_size < 8 or block_size % 2 or cursor + block_size > end:
            raise ValueError('Invalid native relocation block.')
        for entry_at in range(cursor + 8, cursor + block_size, 2):
            entry, = struct.unpack_from('<H', image, entry_at)
            address = base + page + (entry & 0xfff)
            if start <= address < start + size_bytes:
                relocations.append((address - start, entry >> 12))
        cursor += block_size
    if sorted(relocations) != [(4 * i, 3) for i, word in enumerate(words) if word]:
        raise ValueError('The native code-pointer HIGHLOW records changed.')
    return dict(native_sha256=digest(payload), native_HIGHLOW=relocations,
                native_section_flags=section[5])


def inspect_owner(data, start=START, section_name=SECTION, owner_name=OWNER, words=WORDS):
    size_bytes = 4 * len(words)
    fixups = sum(word != 0 for word in words)
    machine, count, _, table, total, optional, _ = struct.unpack_from('<HHIIIHH', data)
    if machine != 0x14c or optional or table < 20 + 40 * count:
        raise ValueError('Expected an ordinary source-built i386 COFF object.')
    string_at = table + total * 18
    string_size, = struct.unpack_from('<I', data, string_at)
    if string_size < 4 or string_at + string_size != len(data):
        raise ValueError('Invalid COFF string table.')
    strings, symbols, index = data[string_at:], {}, 0
    while index < total:
        name, value, section, kind, storage, auxiliary = struct.unpack_from('<8sIhHBB', data, table + index * 18)
        if name[:4] == bytes(4):
            at, = struct.unpack_from('<I', name, 4)
            if not 4 <= at < string_size or 0 not in strings[at:]:
                raise ValueError('Invalid COFF symbol name.')
            name = strings[at:].split(b'\0', 1)[0]
        else:
            name = name.split(b'\0', 1)[0]
        symbols[index] = (name.decode('ascii'), value, section, kind, storage, auxiliary)
        index += 1 + auxiliary
    if index != total:
        raise ValueError('Invalid auxiliary symbol records.')
    owners = []
    for number in range(1, count + 1):
        header = struct.unpack_from('<8sIIIIIIHHI', data, 20 + (number - 1) * 40)
        name, _, _, size, raw, relocations, _, nrel, _, flags = header
        if (size and flags & 0x20) or name.startswith(b'.CRT'):
            raise ValueError('Interface data must add no code or runtime initializer.')
        if name.rstrip(b'\0').decode('ascii') == section_name:
            owners.append((number, size, raw, relocations, nrel, flags))
    number, size, raw, rel, nrel, flags = owners[0] if len(owners) == 1 else (0,) * 6
    if (size, nrel, flags) != (size_bytes, fixups, 0x40300040) or data[raw:raw + size] != bytes(size_bytes):
        raise ValueError(f'Expected {size_bytes} readonly bytes and {fixups} symbolic code fixups.')
    owner, = [row for row in symbols.values() if row[0] == owner_name]
    if owner[1:] != (0, number, 0, 2, 0):
        raise ValueError('The real strong data owner must cover the whole section.')
    records = sorted(struct.unpack_from('<IIH', data, rel + 10 * i) for i in range(nrel))
    bindings = []
    for (at, index, kind), (expected_at, address) in zip(records, ((4 * i, w) for i, w in enumerate(words) if w)):
        symbol = symbols[index]
        if (at != expected_at or kind != 6 or symbol[0] != TARGETS[address]
                or symbol[1:3] != (0, 0) or symbol[3] not in (0, 32) or symbol[4:] != (2, 0)):
            raise ValueError('An interface record must bind its real source entry.')
        bindings.append(dict(native_address=start + at, native_entry=address,
                             source_symbol=symbol[0], source_COFF_kind=symbol[3]))
    return bindings


def build(source, output):
    source, output = source.resolve(strict=True), output.resolve()
    if source == output or output.is_relative_to((ROOT / 'src').resolve()):
        raise ValueError('Keep separate compiler and published objects outside src.')
    stock_path = ROOT / 'NR_stock/Papyrus/NASCAR Racing 2003 Season/rend_ogl.dll'
    native = native_data() if stock_path.exists() else {}
    compiled = source.read_bytes()
    bindings = inspect_owner(compiled)
    instance_native = native_data(INSTANCE_START, INSTANCE_WORDS) if stock_path.exists() else {}
    instance_bindings = inspect_owner(compiled, INSTANCE_START, '.rdata$S', INSTANCE_OWNER, INSTANCE_WORDS)
    views = [dict(name=name, owner=OWNER, offset=at, bytes=0) for name, at in VIEWS]
    instance_views = [dict(name=name, owner=INSTANCE_OWNER, offset=at, bytes=0) for name, at in INSTANCE_VIEWS]
    recipe = output.with_suffix('.recipe.json')
    recipe.write_text(json.dumps(dict(source_sha256=digest(compiled),
                                     owners=[dict(name=OWNER, bytes=SIZE),
                                             dict(name=INSTANCE_OWNER, bytes=4 * len(INSTANCE_WORDS))],
                                     views=[*views, *instance_views]), indent=2) + '\n', encoding='utf-8')
    publisher = runpy.run_path(str(ROOT / 'tools/publish-coff-views.py'))['publish_views']
    publisher(source, recipe, output)
    facts = dict(original_sha256=DIGEST, native_start=START, native_end_exclusive=START + SIZE,
                 **native, raw_coff_sha256=digest(compiled), output_sha256=digest(output.read_bytes()),
                 source_sha256=digest((ROOT / 'src/graphics/ogl_compiled_state_tables.cpp').read_bytes()),
                 owner_symbol=OWNER, owner_bytes=SIZE, point_views=views, code_bindings=bindings,
                 scope='Bounded physical readonly records only. No original table/class extent, new provider behavior, lifetime/fault closure or final renderer image claim.')
    facts['instance_records'] = dict(native_start=INSTANCE_START,
                                    native_end_exclusive=INSTANCE_START + 4 * len(INSTANCE_WORDS),
                                    **instance_native, owner_symbol=INSTANCE_OWNER,
                                    owner_bytes=4 * len(INSTANCE_WORDS),
                                    point_views=instance_views, code_bindings=instance_bindings)
    output.with_suffix('.layout.json').write_text(json.dumps(facts, indent=2) + '\n', encoding='utf-8')
    return facts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', required=True, type=Path, dest='source')
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    facts = build(args.source, args.output)
    print(f"Published {len(facts['point_views']) + len(facts['instance_records']['point_views'])} renderer interface points in {SIZE + 4 * len(INSTANCE_WORDS)} RO bytes. No component code ran.")


if __name__ == '__main__':
    main()
