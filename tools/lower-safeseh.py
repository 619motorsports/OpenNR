"""Convert two named, compiler-produced Win32 handler pointers to SafeSEH metadata.

This only changes COFF metadata. It never creates instructions or handler symbols.
The input stays unchanged. Existing file offsets and symbol indexes stay unchanged.
"""
import argparse
import hashlib
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROFILES = {
    'ogl_exception_safe.cpp': {
        'source': 'src/graphics/ogl_exception_safe.cpp',
        'anchor': '_ogl_seh_safe_handlers',
        'handlers': (
            '?ogl_exception_handler_10061aa8@graphics@nr@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z',
            '?guard_ogl_unwind_100619d0@graphics@nr@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@PAPAX@Z',
        ),
    },
    'crt_seh_safe.cpp': {
        'source': 'src/core/crt_seh_safe.cpp',
        'anchor': '_crt_seh_safe_handlers',
        'handlers': (
            '?crt_seh_handler_006ca5d0@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z',
            '?crt_seh_guard_006c8058@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@PAPAX@Z',
        ),
    },
}
# IMAGE_SCN_ALIGN_4BYTES | IMAGE_SCN_LNK_INFO | IMAGE_SCN_LNK_REMOVE.
SXDATA_FLAGS = 0x00300A00
# Widths of standard i386 relocations. Reject unknown and overflow forms.
RELOCATION_WIDTHS = {0: 0, 1: 2, 2: 2, 6: 4, 7: 4, 9: 2,
                     10: 2, 11: 4, 12: 4, 13: 1, 20: 4}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def parse_coff(data):
    """Check all tables before exposing mutable ranges. No bigobj or image input."""
    require(len(data) >= 20, 'Expected a complete standard COFF header.')
    machine, count, timestamp, symoff, symcount, optional, flags = struct.unpack_from(
        '<HHIIIHH', data)
    require(machine == 0x14C and 0 < count < 0x7FFF and optional == 0 and flags == 0,
            'Expected a plain i386 compiler object, not an image or bigobj.')
    table_end = 20 + count * 40
    require(table_end <= len(data), 'Truncated section table.')
    require(symcount > 0 and symoff >= table_end and
            symoff + symcount * 18 + 4 <= len(data), 'Invalid symbol table range.')
    string_offset = symoff + symcount * 18
    string_size = struct.unpack_from('<I', data, string_offset)[0]
    require(string_size >= 4 and string_offset + string_size == len(data),
            'Expected one complete trailing COFF string table.')
    strings = data[string_offset:string_offset + string_size]
    spans = [(0, table_end, 'headers'),
             (symoff, string_offset, 'symbols'),
             (string_offset, len(data), 'strings')]

    def string_at(offset):
        require(4 <= offset < len(strings), 'Invalid long-name string offset.')
        end = strings.find(b'\0', offset)
        require(end != -1, 'Unterminated COFF name.')
        return strings[offset:end].decode('ascii')

    def name_at(raw, section=False):
        if section and raw.startswith(b'/'):
            digits = raw[1:].rstrip(b'\0')
            require(digits.isdigit(), 'Unsupported long section-name encoding.')
            return string_at(int(digits))
        if not section and raw[:4] == b'\0' * 4:
            return string_at(struct.unpack_from('<I', raw, 4)[0])
        name, zero, tail = raw.partition(b'\0')
        require(not zero or not any(tail), 'Nonzero short-name padding.')
        return name.decode('ascii')

    def span(offset, size, label):
        require(offset >= table_end and size > 0 and offset + size <= len(data),
                'Invalid range for ' + label + '.')
        spans.append((offset, offset + size, label))

    sections = []
    for index in range(count):
        offset = 20 + index * 40
        fields = struct.unpack_from('<8sIIIIIIHHI', data, offset)
        raw_name, virtual_size, address, size, raw, reloc, lines, nr, nl, chars = fields
        name = name_at(raw_name, section=True)
        require(virtual_size == 0 and address == 0, 'Unexpected section virtual layout.')
        require(lines == 0 and nl == 0, 'Legacy line-number tables are not supported.')
        require(not chars & 0x01000000 and nr != 0xFFFF,
                'Relocation-overflow sections are not supported.')
        if size and raw:
            span(raw, size, 'section ' + str(index + 1))
        else:
            require(raw == 0 and (size == 0 or chars & 0x80),
                    'Missing initialized section payload.')
        if nr:
            span(reloc, nr * 10, 'relocations ' + str(index + 1))
        else:
            require(reloc == 0, 'Unexpected empty relocation-table pointer.')
        sections.append(dict(number=index + 1, offset=offset, name=name, size=size,
                             raw=raw, reloc=reloc, count=nr, flags=chars))
    spans.sort()
    for previous, current in zip(spans, spans[1:]):
        require(previous[1] <= current[0], 'Overlapping COFF tables or section payloads.')

    symbols = {}
    index = 0
    while index < symcount:
        offset = symoff + index * 18
        raw_name, value, section, kind, storage, aux = struct.unpack_from('<8sIhHBB', data, offset)
        require(index + aux < symcount, 'Truncated auxiliary symbol records.')
        require(-2 <= section <= count, 'Invalid symbol section number.')
        name = name_at(raw_name)
        if section > 0:
            require(value <= sections[section - 1]['size'], 'Symbol outside its section.')
        symbols[index] = dict(index=index, offset=offset, name=name, value=value,
                              section=section, kind=kind, storage=storage, aux=aux)
        index += 1 + aux
    for section in sections:
        relocations = []
        for index in range(section['count']):
            offset = section['reloc'] + index * 10
            address, symbol, kind = struct.unpack_from('<IIH', data, offset)
            require(symbol in symbols, 'Relocation targets an absent or auxiliary symbol.')
            require(kind in RELOCATION_WIDTHS, 'Unsupported i386 relocation kind.')
            require(address + RELOCATION_WIDTHS[kind] <= section['size'],
                    'Relocation extends beyond its section.')
            relocations.append((address, symbol, kind))
        section['relocations'] = relocations
    return sections, symbols


def lower(source, output, unit):
    source = source.resolve(strict=True)
    output = output.resolve()
    require(source != output and source.suffix.lower() == '.obj' and output.suffix.lower() == '.obj',
            'Use distinct input and output .obj paths.')
    require(not source.is_relative_to(ROOT / 'NR_stock'), 'Do not read original game files.')
    require(any(output.is_relative_to(ROOT / folder) for folder in ('.local', 'build')),
            'Write generated objects under build or .local.')
    profile = PROFILES[unit]
    data = source.read_bytes()
    sections, symbols = parse_coff(data)

    def unique(name):
        matches = [symbol for symbol in symbols.values() if symbol['name'] == name]
        require(len(matches) == 1, 'Expected exactly one symbol: ' + name)
        return matches[0]

    targets = [section for section in sections if section['name'] == '.nrseh']
    require(len(targets) == 1 and not any(section['name'] == '.sxdata' for section in sections),
            'Expected one unlowered .nrseh section and no .sxdata section.')
    target = targets[0]
    require(target['size'] == 8 and target['raw'] != 0 and target['count'] == 2 and
            target['flags'] == 0x40300040,
            'Expected eight read-only initialized bytes, four-byte alignment, and two relocations.')
    require(data[target['raw']:target['raw'] + 8] == b'\0' * 8,
            'Handler pointer addends must be zero.')
    require(all(not section['size'] or not section['flags'] & (0x20 | 0x20000000)
                for section in sections), 'Metadata objects must not contain instructions.')
    require(all(not section['size'] or section['raw'] for section in sections),
            'Metadata objects must not define uninitialized storage.')
    anchor = unique(profile['anchor'])
    require((anchor['value'], anchor['section'], anchor['kind'], anchor['storage'], anchor['aux']) ==
            (0, target['number'], 0, 2, 0), 'Expected the C data anchor at metadata offset zero.')
    handlers = [unique(name) for name in profile['handlers']]
    for handler in handlers:
        require((handler['value'], handler['section'], handler['kind'], handler['storage'], handler['aux']) ==
                (0, 0, 0x20, 2, 0), 'Handlers must be existing undefined external functions.')
    require(target['relocations'] == [(index * 4, handler['index'], 6)
                                      for index, handler in enumerate(handlers)],
            'Expected ordered IMAGE_REL_I386_DIR32 relocations to the two named handlers.')
    external_names = {profile['anchor'], *profile['handlers']}
    require({symbol['name'] for symbol in symbols.values() if symbol['storage'] == 2} == external_names,
            'Unexpected external symbol in the compiler metadata object.')
    feature = unique('@feat.00')
    require(feature['section'] == -1 and feature['storage'] == 3 and
            feature['kind'] == 0 and feature['aux'] == 0 and feature['value'] & 1,
            'The compiler must already declare SafeSEH compatibility in @feat.00.')
    section_symbol = unique('.nrseh')
    require((section_symbol['value'], section_symbol['section'], section_symbol['kind'],
             section_symbol['storage'], section_symbol['aux']) == (0, target['number'], 0, 3, 1),
            'Expected one non-COMDAT section-definition auxiliary record.')
    auxoff = section_symbol['offset'] + 18
    length, nr, nl, checksum, number, selection, reserved, high = struct.unpack_from(
        '<IHHIhBBh', data, auxoff)
    require((length, nr, nl, number, selection, reserved, high) == (8, 2, 0, 0, 0, 0, 0),
            'Unexpected .nrseh section auxiliary record.')
    require({symbol['index'] for symbol in symbols.values()
             if symbol['section'] == target['number']} == {anchor['index'], section_symbol['index']},
            'Unexpected symbol inside the metadata section.')
    require(all(symbol != anchor['index'] and symbol != section_symbol['index']
                for section in sections for _, symbol, _ in section['relocations']),
            'The extraction anchor and metadata section must not have address consumers.')
    for symbol in symbols.values():
        if symbol['storage'] == 103:
            require(symbol['name'] == '.file' and symbol['aux'] > 0 and symbol['section'] == -2,
                    'Unexpected source-file symbol.')
            start = symbol['offset'] + 18
            filename = data[start:start + symbol['aux'] * 18].rstrip(b'\0').decode('utf-8')
            require(filename.replace('\\', '/').rsplit('/', 1)[-1] == unit,
                    'Compiler source-file identity does not match the selected unit.')

    result = bytearray(data)
    edits = []

    def replace(offset, payload):
        require(offset >= 0 and offset + len(payload) <= len(data), 'Invalid metadata patch range.')
        require(all(offset + len(payload) <= first or last <= offset for first, last in edits),
                'Overlapping metadata patches.')
        edits.append((offset, offset + len(payload)))
        result[offset:offset + len(payload)] = payload

    replace(target['offset'], b'.sxdata\0')
    replace(target['offset'] + 24, struct.pack('<I', 0))
    replace(target['offset'] + 32, struct.pack('<H', 0))
    replace(target['offset'] + 36, struct.pack('<I', SXDATA_FLAGS))
    replace(target['raw'], struct.pack('<II', *(handler['index'] for handler in handlers)))
    # Leave the former table as zero padding. Moving tables would change identities.
    replace(target['reloc'], b'\0' * 20)
    replace(section_symbol['offset'], b'.sxdata\0')
    replace(auxoff + 4, struct.pack('<H', 0))
    replace(auxoff + 8, struct.pack('<I', 0))
    encoded = bytes(result)
    after_sections, after_symbols = parse_coff(encoded)
    require(len(encoded) == len(data), 'COFF file length changed.')
    cursor = 0
    for first, last in sorted(edits):
        require(encoded[cursor:first] == data[cursor:first], 'Unrelated COFF bytes changed.')
        cursor = last
    require(encoded[cursor:] == data[cursor:], 'Unrelated trailing COFF bytes changed.')
    require(symbols.keys() == after_symbols.keys(), 'Symbol-table indexes changed.')
    for index, symbol in symbols.items():
        expected = dict(symbol)
        if index == section_symbol['index']:
            expected['name'] = '.sxdata'
        require(after_symbols[index] == expected, 'Unrelated symbol identity changed.')
    for before, after in zip(sections, after_sections):
        expected = dict(before)
        if before['number'] == target['number']:
            expected.update(name='.sxdata', reloc=0, count=0, flags=SXDATA_FLAGS, relocations=[])
        require(after == expected, 'Unrelated section or relocation identity changed.')
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(encoded)
    return dict(source=str(source), source_sha256=hashlib.sha256(data).hexdigest(),
                output=str(output), output_sha256=hashlib.sha256(encoded).hexdigest(),
                selected_source=profile['source'], anchor=profile['anchor'],
                handlers=[dict(name=handler['name'], symbol_index=handler['index'])
                          for handler in handlers], section_flags=hex(SXDATA_FLAGS),
                recovered_function_credit=0,
                scope='Compiler/linker metadata only. Actual archive and SAFESEH image checks remain required.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--unit', required=True, choices=PROFILES)
    args = parser.parse_args()
    print(json.dumps(lower(args.source, args.output, args.unit)))


if __name__ == '__main__':
    main()
