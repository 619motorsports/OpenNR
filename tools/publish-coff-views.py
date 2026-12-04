"""Publish data views in a compiled Win32 COFF owner without adding storage."""
from pathlib import Path
import argparse
import hashlib
import json
import struct


ROOT = Path(__file__).resolve().parents[1]


def publish_views(source, recipe_path, output):
    source = source.resolve(strict=True)
    output = output.resolve()
    if source.is_relative_to((ROOT / 'NR_stock').resolve()):
        raise ValueError('Use a recovered compiler object, not an original game file.')
    if output.is_relative_to((ROOT / 'NR_stock').resolve()) or output.is_relative_to((ROOT / 'src').resolve()):
        raise ValueError('Do not overwrite NR_stock or src with compiler objects.')
    if source == output:
        raise ValueError('Keep the input compiler witness unchanged.')
    original = source.read_bytes()
    recipe = json.loads(recipe_path.read_text(encoding='utf-8'))
    if 'source_sha256' in recipe and hashlib.sha256(original).hexdigest() != recipe['source_sha256'].lower():
        raise ValueError('The compiler object does not match the recipe.')
    if len(original) < 20:
        raise ValueError('Truncated COFF header.')
    machine, count, _, table, symbol_count, optional, _ = struct.unpack_from('<HHIIIHH', original)
    if machine != 0x14c or optional != 0 or 20 + count * 40 > len(original):
        raise ValueError('Expected an ordinary i386 COFF object.')
    string_start = table + symbol_count * 18
    if table < 20 + count * 40 or string_start + 4 > len(original):
        raise ValueError('Invalid COFF symbol table.')
    string_size, = struct.unpack_from('<I', original, string_start)
    if string_size < 4 or string_start + string_size != len(original):
        raise ValueError('Expected a complete trailing COFF string table.')
    strings = bytearray(original[string_start:])
    symbols = {}
    index = 0
    while index < symbol_count:
        raw, value, section, kind, storage, auxiliary = struct.unpack_from('<8sIhHBB', original, table + index * 18)
        if raw[:4] == bytes(4):
            offset, = struct.unpack_from('<I', raw, 4)
            if not 4 <= offset < string_size or 0 not in strings[offset:]:
                raise ValueError('Invalid COFF symbol name.')
            name = bytes(strings[offset:]).split(b'\0', 1)[0].decode('utf-8')
        else:
            name = raw.split(b'\0', 1)[0].decode('utf-8')
        symbols.setdefault(name, []).append((value, section, kind, storage, auxiliary))
        index += 1 + auxiliary
    if index != symbol_count:
        raise ValueError('Truncated auxiliary symbol records.')
    owners = {}
    for owner in recipe['owners']:
        name, size = owner['name'], owner['bytes']
        matches = symbols.get(name, [])
        if name in owners or len(matches) != 1 or type(size) is not int or size <= 0:
            raise ValueError(f'Invalid or ambiguous owner: {name}')
        value, section, kind, storage, auxiliary = matches[0]
        expected_storage = owner.get('symbol_storage', 2)
        if type(expected_storage) is not int or expected_storage not in (2, 3):
            raise ValueError(f'Invalid data-owner symbol storage: {name}')
        if not 1 <= section <= count or kind != 0 or storage != expected_storage or auxiliary:
            raise ValueError(f'The owner does not match its declared data-symbol storage: {name}')
        header = 20 + (section - 1) * 40
        section_size, = struct.unpack_from('<I', original, header + 16)
        flags, = struct.unpack_from('<I', original, header + 36)
        if flags & (0x20 | 0x02000000) or not flags & (0x40 | 0x80):
            raise ValueError(f'The owner is not allocated data: {name}')
        if value != 0 or size != section_size:
            raise ValueError(f'The declared owner must cover its whole compiled section: {name}')
        owners[name] = (value, section, size)
    records = bytearray()
    published = []
    for view in recipe['views']:
        name, offset = view['name'], view['offset']
        size = view.get('bytes', 0)
        if not name or '\0' in name or name in symbols:
            raise ValueError(f'Duplicate or invalid view name: {name}')
        value, section, owner_size = owners[view['owner']]
        if type(offset) is not int or type(size) is not int or offset < 0 or size < 0 or offset + size > owner_size:
            raise ValueError(f'The view exceeds its owner: {name}')
        encoded = name.encode('utf-8')
        if len(encoded) <= 8:
            field = encoded.ljust(8, b'\0')
        else:
            field = struct.pack('<II', 0, len(strings))
            strings.extend(encoded + b'\0')
        records.extend(struct.pack('<8sIhHBB', field, value + offset, section, 0, 2, 0))
        symbols[name] = [(value + offset, section, 0, 2, 0)]
        published.append({'name': name, 'owner': view['owner'], 'offset': offset,
                          'bytes': size, 'section': section, 'value': value + offset})
    if not published:
        raise ValueError('The recipe has no data views.')
    struct.pack_into('<I', strings, 0, len(strings))
    result = bytearray(original[:string_start]) + records + strings
    struct.pack_into('<I', result, 12, symbol_count + len(published))
    if source.read_bytes() != original:
        raise ValueError('The compiler witness changed during publication.')
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(result)
    manifest = {'source': str(source), 'source_sha256': hashlib.sha256(original).hexdigest(),
                'recipe_sha256': hashlib.sha256(recipe_path.read_bytes()).hexdigest(),
                'output': str(output), 'output_sha256': hashlib.sha256(result).hexdigest(),
                'views': published,
                'scope': 'Strong data symbols only. Section bytes, relocations, original symbol indices, and allocation sizes stay unchanged. Final PE placement remains a separate link check.'}
    output.with_suffix(output.suffix + '.views.json').write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')
    return len(published)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('recipe', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    try:
        count = publish_views(args.source, args.recipe, args.output)
    except (OSError, ValueError, KeyError, struct.error) as error:
        parser.exit(1, f'{error}\n')
    print(f'Published {count} strong data views. No component code ran.')


if __name__ == '__main__':
    main()
