"""Copy local component resources or startup data without loading the PE."""
from pathlib import Path
import argparse
import hashlib
import json
import struct
import sys

import pefile


ROOT = Path(__file__).resolve().parents[1]


def resource_name(entry):
    if entry.name is None:
        if not 0 <= entry.id <= 0xffff:
            raise ValueError('A resource ID exceeds the RES format limit.')
        return struct.pack('<HH', 0xffff, entry.id), {'id': entry.id}
    text = str(entry.name)
    if '\0' in text:
        raise ValueError('A resource name contains a null character.')
    return text.encode('utf-16le') + b'\0\0', {'name': text}


def aligned(data):
    return data + b'\0' * (-len(data) % 4)


def make_resources(source, output):
    source = source.resolve(strict=True)
    output = output.resolve()
    if not source.is_relative_to((ROOT / 'NR_stock').resolve()):
        raise ValueError('Read component images from NR_stock.')
    if not output.is_relative_to((ROOT / '.local').resolve()):
        raise ValueError('Write resource bundles under .local. They contain original assets.')
    if output.suffix.lower() != '.res':
        raise ValueError('Use a .res output filename.')
    data = source.read_bytes()
    pe = pefile.PE(data=data, fast_load=True)
    try:
        if pe.FILE_HEADER.Machine != 0x14c:
            raise ValueError('The component is not a 32-bit x86 PE image.')
        pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_RESOURCE']])
        directory = getattr(pe, 'DIRECTORY_ENTRY_RESOURCE', None)
        if directory is None:
            raise ValueError('The component has no resource directory.')
        # The null record identifies the 32-bit RES format.
        bundle = bytearray(struct.pack('<II', 0, 32) + b'\xff\xff\0\0' * 2 + bytes(16))
        records = []
        identities = set()
        for resource_type in directory.entries:
            type_bytes, type_name = resource_name(resource_type)
            if not hasattr(resource_type, 'directory') or not resource_type.directory.entries:
                raise ValueError('An empty resource branch cannot enter a RES file.')
            for resource in resource_type.directory.entries:
                name_bytes, name = resource_name(resource)
                if not hasattr(resource, 'directory') or not resource.directory.entries:
                    raise ValueError('An empty resource branch cannot enter a RES file.')
                for language in resource.directory.entries:
                    if language.name is not None or not hasattr(language, 'data'):
                        raise ValueError('A resource language is not a numeric leaf.')
                    if not 0 <= language.id <= 0xffff:
                        raise ValueError('A resource language exceeds the RES format limit.')
                    entry = language.data.struct
                    if entry.CodePage != 0 or entry.Reserved != 0:
                        raise ValueError('RES cannot retain this resource code page or reserved field.')
                    payload = pe.get_data(entry.OffsetToData, entry.Size)
                    if len(payload) != entry.Size:
                        raise ValueError('A resource payload is incomplete.')
                    identity = (type_bytes, name_bytes, language.id)
                    if identity in identities:
                        raise ValueError('The component contains a duplicate resource identity.')
                    identities.add(identity)
                    names = aligned(type_bytes + name_bytes)
                    metadata = struct.pack('<IHHII', 0, 0x1030, language.id, 0, 0)
                    header = struct.pack('<II', len(payload), 8 + len(names) + len(metadata)) + names + metadata
                    bundle.extend(header)
                    bundle.extend(aligned(payload))
                    records.append({'type': type_name, 'name': name, 'language': language.id,
                                    'bytes': len(payload), 'sha256': hashlib.sha256(payload).hexdigest()})
    finally:
        pe.close()
    if source.read_bytes() != data:
        raise ValueError('The original component changed during extraction.')
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(bundle)
    manifest = {'source': str(source.relative_to(ROOT)), 'source_sha256': hashlib.sha256(data).hexdigest(),
                'output': str(output.relative_to(ROOT)), 'output_sha256': hashlib.sha256(bundle).hexdigest(),
                'resources': records, 'scope': 'Resource payloads and type/name/language identities only. No executable code, PE startup, import/export binding, or replacement component is supplied.'}
    output.with_suffix('.res.json').write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')
    return len(records)


def locale_qualifier_lines(image):
    def quote(raw):
        return json.dumps(raw.split(b'\0', 1)[0].decode('ascii'))

    def at(address):
        offset = address - 0x400000
        return quote(image[offset:image.index(0, offset)])

    for name, offset, count in (('country', 0x0c7da8, 23), ('language', 0x0c7e60, 65)):
        yield f'constexpr LocaleAlias {name}_aliases[]{{'
        for pointer, alias in struct.iter_unpack('<I4s', image[offset:offset + count * 8]):
            yield f'    {{{at(pointer)}, {quote(alias)}}},'
        yield '};'

    yield 'constexpr LANGID excluded_country_languages[]{'
    values = struct.unpack_from('<10H', image, 0x0c7d94)
    yield '    ' + ', '.join(hex(value) for value in values) + ','
    yield '};'
    yield 'constexpr LegacyLocale legacy_locales[]{'
    for entry in struct.iter_unpack('<I8sI4sI4s8s8s', image[0x0c78f0:0x0c7d94]):
        locale, hex_id, language, language_short, country, country_short, oem, ansi = entry
        fields = (hex(locale), quote(hex_id), at(language), quote(language_short),
                  at(country), quote(country_short), quote(oem), quote(ansi))
        yield '    {' + ', '.join(fields) + '},'
    yield '};'


def make_sierraup_startup_data(source, output):
    source = source.resolve(strict=True)
    output = output.resolve()
    if not source.is_relative_to((ROOT / 'NR_stock').resolve()):
        raise ValueError('Read the SierraUp image from NR_stock.')
    if not output.is_relative_to((ROOT / '.local').resolve()):
        raise ValueError('Keep the original startup data under .local.')
    image = source.read_bytes()
    expected = '56f21b881c1fecbad69914352ee60290e92ef951f4c01eee21f6afec2d317bef'
    if hashlib.sha256(image).hexdigest() != expected:
        raise ValueError('The SierraUp image does not match the recovered input.')
    output.mkdir(parents=True, exist_ok=True)

    payload = image[0x0c3f30:0x0c4260]
    lines = ('"' + ''.join(f'\\x{byte:02x}' for byte in payload[offset:offset + 16]) + '"'
             for offset in range(0, len(payload), 16))
    (output / 'sierraup-startup-key.inc').write_text('\n'.join(lines) + '\n', encoding='ascii')
    (output / 'sierraup-qualifier-data.inc').write_text(
        '\n'.join(locale_qualifier_lines(image)) + '\n', encoding='ascii')
    cursor_offsets = (('cursor_xor_004a9008', 0xa9008), ('cursor_and_004a9088', 0xa9088))
    cursor_lines = []
    for name, start in cursor_offsets:
        cursor_lines.append(f'constexpr BYTE {name}[]{{')
        for row in range(start, start + 128, 16):
            cursor_lines.append('    ' + ', '.join(f'0x{byte:02x}' for byte in image[row:row + 16]) + ',')
        cursor_lines.append('};')
    (output / 'sierraup-cursor-data.inc').write_text('\n'.join(cursor_lines) + '\n', encoding='ascii')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path, help='Original EXE or DLL under NR_stock')
    parser.add_argument('output', type=Path, help='Private output under .local')
    parser.add_argument('--sierraup-startup-data', action='store_true')
    args = parser.parse_args()
    try:
        if args.sierraup_startup_data:
            make_sierraup_startup_data(args.source, args.output)
            print(f'Wrote private SierraUp startup data to {args.output}. No component code ran.')
            return
        count = make_resources(args.source, args.output)
    except (ValueError, OSError, pefile.PEFormatError) as error:
        parser.exit(1, str(error) + '\n')
    print(f'Wrote {count} resources to {args.output}. No component code ran.')


if __name__ == '__main__':
    main()
