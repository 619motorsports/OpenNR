"""Render private RTS image data, then compare parent-built i386 COFF witnesses.

This tool only reads original files. It never loads or executes game code.
The output is image-byte ownership, not a recovered native class definition.
"""
from pathlib import Path
import argparse
import collections
import hashlib
import json
import re
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
PACKET = ROOT / '.local/physics/rts-image-data-emission-v1'
FACTS = ROOT / '.local/physics/rts-module-data-manifest-v1'
EXPECTED = '2e75405b927c9c34f21f489d5250cef0098f0b64ba9a5d137f9eedff1127c623'
PREFIX = '_rts_image_prefix'
TAIL = '_rts_image_zero'
PROVIDER_ROOT = '.local/physics/rts-native-locale-initializers-v1'
RETAINED_ARCHIVE = (
    '.local/physics/rts-whole-data-owner-cutover-v1/retained-pre-cutover-coff-archive.json',
    'c359499348262301b0f3b3f83f20a6325943e8389224e54d7c5fab467c8094f2')
PROVIDER_ARCHIVE = (
    PROVIDER_ROOT + '/object-archive.json',
    'd18134f1fc4b61b9b2913273164a2c2d4c91b71136362767dca1667310f5da69')
INITIALIZER_ROOT = '.local/physics/rts-native-module-initializers-v1'
INITIALIZER_ARCHIVE = (
    INITIALIZER_ROOT + '/object-archive.json',
    '50266e16b2b5ceef69b79bc8f6ded827c7017412cdc49d3e1fa64322378f7e44')
DIRECT_VIEWS = (
    '.local/physics/rts-loader-entry-v1/qualified-view-map.json',
    'a768705655adb305f1f0e619117555c20a752bbd42ed68c9e8a4a0fe4e15e023')
VERIFIED_DATA_VIEWS = {
    'src/physics/rts_system_profile_exports.cpp': (
        ('_rts_additional_setup_1003bd24', 0x1003bd24, 1, 0x100044a6),
        ('_rts_request_result_1003bd28', 0x1003bd28, 4, 0x10004340),
        ('_rts_request_low_1003bd28', 0x1003bd28, 2, 0x1000430d),
        ('_rts_request_high_1003bd2a', 0x1003bd2a, 2, 0x10004316),
        ('_rts_request_high_byte_1003bd2a', 0x1003bd2a, 1, 0x10004375),
        ('_rts_request_disabled_1003bd2c', 0x1003bd2c, 1, 0x100042d1),
        ('_rts_confidentiality_text_1003bd2d', 0x1003bd2d, 1, 0x100042c1),
        ('_rts_system_probe_name_1002b21c', 0x1002b21c, 10, 0x10004408),
    ),
    'src/physics/rts_public_file_operations.cpp': (
        ('_rts_filename_forbidden_1002b2a4', 0x1002b2a4, 10, 0x10006b1b),
        ('_rts_reserved_filenames_1002b2b0', 0x1002b2b0, 28, 0x10006b39),
    ),
    'src/physics/rts_public_error_exports.cpp': (
        ('_rts_public_error_mode_1002b238', 0x1002b238, 4, 0x100051e2),
        ('_rts_public_error_stream_1003bd54', 0x1003bd54, 4, 0x10005041),
        ('_rts_public_error_newline_1002b242', 0x1002b242, 2, 0x1000501f),
        ('_rts_public_error_caption_1002b244', 0x1002b244, 9, 0x1000502b),
        ('_rts_public_error_line_format_1002b250', 0x1002b250, 4, 0x1000504f),
        ('_rts_public_fatal_newline_1002b254', 0x1002b254, 2, 0x100050bf),
        ('_rts_public_fatal_caption_1002b258', 0x1002b258, 14, 0x100050cb),
    ),
    'src/network/rts_product_version_queries.cpp': (
        ('_rts_trim_set_1002bb90', 0x1002bb90, 3, 0x10014578),
        ('_rts_version_query_prefix_1002bc78', 0x1002bc78, 26, 0x100148d3),
    ),
}
PROVIDERS = {
    0x100051d0: ('attempt-02-callbacks', 'rts_native_return_callbacks', 'rts_return_only_100051d0'),
    0x10016c16: ('attempt-02-callbacks', 'rts_native_return_callbacks', 'rts_return_only_10016c16'),
    0x1001bc57: ('attempt-04-rmw', 'rts_profile_locale_data', 'rts_initialize_locale_all_1001bc57'),
    0x1001ff0a: ('attempt-04-rmw', 'rts_profile_locale_data', 'rts_initialize_locale_time_1001ff0a'),
    0x10020479: ('attempt-04-rmw', 'rts_profile_locale_data', 'rts_initialize_locale_numeric_10020479'),
    0x10020685: ('attempt-04-rmw', 'rts_profile_locale_data', 'rts_initialize_locale_monetary_10020685'),
    0x100208f7: ('attempt-04-rmw', 'rts_profile_locale_data', 'rts_initialize_locale_characters_100208f7'),
    0x10020b3c: ('attempt-04-rmw', 'rts_profile_locale_data', 'rts_initialize_locale_collation_10020b3c'),
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def load(path):
    return json.loads(path.read_text(encoding='utf-8'))


def save(path, value):
    path.write_text(json.dumps(value, indent=2) + '\n', encoding='utf-8', newline='\n')


def require(condition, message):
    if not condition:
        raise ValueError(message)


def private(path):
    path = path.resolve()
    require(path.is_relative_to((ROOT / '.local').resolve()), 'Keep generated original data under .local.')
    return path


def coff(path, data=None):
    data = path.read_bytes() if data is None else data
    require(len(data) >= 20, f'Truncated COFF: {path}')
    machine, count, _, table, total, optional, _ = struct.unpack_from('<HHIIIHH', data)
    require(machine == 0x14c and optional == 0, f'Expected ordinary i386 COFF: {path}')
    strings_at = table + total * 18
    require(20 + count * 40 <= table and strings_at + 4 <= len(data), 'Invalid COFF tables.')
    strings_size, = struct.unpack_from('<I', data, strings_at)
    require(strings_size >= 4 and strings_at + strings_size <= len(data), 'Truncated COFF strings.')
    strings = data[strings_at:strings_at + strings_size]

    def name(raw):
        if raw[:4] == bytes(4):
            offset, = struct.unpack_from('<I', raw, 4)
            require(4 <= offset < len(strings), 'Invalid COFF string offset.')
            return strings[offset:].split(b'\0', 1)[0].decode('ascii')
        return raw.split(b'\0', 1)[0].decode('ascii')

    symbols = {}
    index = 0
    while index < total:
        raw, value, section, kind, storage, auxiliary = struct.unpack_from('<8sIhHBB', data, table + 18 * index)
        symbols[index] = dict(name=name(raw), value=value, section=section, kind=kind,
                              storage=storage, auxiliary=auxiliary)
        index += auxiliary + 1
    require(index == total, 'Truncated COFF auxiliary records.')
    sections = []
    for index in range(count):
        at = 20 + index * 40
        rawname = data[at:at + 8].split(b'\0', 1)[0]
        section_name = (strings[int(rawname[1:]):].split(b'\0', 1)[0].decode('ascii')
                        if rawname.startswith(b'/') else rawname.decode('ascii'))
        size, raw, rel, _, nrel, _, flags = struct.unpack_from('<IIIIHHI', data, at + 16)
        require(not flags & 0x01000000, 'COFF relocation overflow is not supported.')
        require(not raw or raw + size <= len(data), 'Truncated COFF section bytes.')
        require(not nrel or rel + nrel * 10 <= len(data), 'Truncated COFF relocations.')
        relocations = []
        for n in range(nrel):
            offset, target, kind = struct.unpack_from('<IIH', data, rel + 10 * n)
            require(target in symbols, 'Relocation names an auxiliary or missing symbol.')
            relocations.append(dict(offset=offset, target_index=target, target=symbols[target]['name'], kind=kind))
        sections.append(dict(name=section_name, size=size, raw=raw, flags=flags,
                             data=data[raw:raw + size] if raw else b'', relocations=relocations))
    return dict(path=path, sha256=sha(data), sections=sections, symbols=symbols, file_bytes=data)


def archived_objects(identity, field, prefix=None):
    path, expected = identity
    content = (ROOT / path).read_bytes()
    require(sha(content) == expected, f'Changed witness archive: {path}')
    objects = {}
    for key, row in json.loads(content)['objects'].items():
        logical = prefix + '/' + key if prefix else row['original_path']
        require(logical not in objects, f'Duplicate archived path: {logical}')
        data = bytes.fromhex(row[field])
        require(len(data) == row['bytes'] and sha(data) == row['sha256'],
                f'Changed archived COFF: {logical}')
        objects[logical] = coff(ROOT / logical, data)
    return objects


def strong(obj, name):
    return [s for s in obj['symbols'].values() if s['name'] == name and s['storage'] == 2 and s['section'] > 0]


def native_facts():
    names = ('manifest', 'source-recipe', 'pointer-initializers', 'typed-initializers', 'exact-owner-spans')
    facts = {name: load(FACTS / (name + '.json')) for name in names}
    manifest = facts['manifest']
    image = (ROOT / manifest['original']['path']).read_bytes()
    require(sha(image) == EXPECTED == manifest['original']['sha256'], 'Original RTS SHA-256 differs.')
    partition = manifest['data_partition']
    require((partition['start'], partition['initialized_prefix_bytes'], partition['loader_zero_tail_bytes'],
             partition['declared_virtual_end']) == (0x1002b000, 20480, 172956, 0x1005a39c),
            'Unexpected RTS .data declaration.')

    def read(address, size):
        for section in manifest['section_declarations']:
            delta = address - section['address']
            if 0 <= delta and delta + size <= section['raw_size']:
                start = section['raw_offset'] + delta
                return image[start:start + size]
        raise ValueError(f'Address is not backed by original bytes: {address:08x}+{size}')

    original = read(partition['start'], 20480)
    require(sha(original) == partition['prefix_sha256'], 'Manifest prefix SHA-256 differs.')
    chunks = b''.join(bytes.fromhex(c['bytes_hex']) for c in partition['prefix_chunks'])
    require(chunks == original, 'Manifest chunks do not cover the exact original prefix.')
    fields = facts['pointer-initializers']['fields']
    require(len(fields) == 325 and len({f['field'] for f in fields}) == 325, 'Expected 325 distinct fixups.')
    observed = {f['field']: f['original_target'] for f in manifest['original_relocation_fields']}
    require(observed == {f['field']: f['original_target'] for f in fields}, 'Pointer recipes differ from native fixups.')
    # Reparse native HIGHLOW blocks, independently of the completed manifest.
    pe, = struct.unpack_from('<I', image, 0x3c)
    reloc_rva, reloc_size = struct.unpack_from('<II', image, pe + 24 + 136)
    base = manifest['original']['image_base']
    cursor = base + reloc_rva
    end = cursor + reloc_size
    native = {}
    while cursor < end:
        page, size = struct.unpack('<II', read(cursor, 8))
        require(size >= 8 and size % 2 == 0 and cursor + size <= end, 'Invalid native relocation block.')
        for entry, in struct.iter_unpack('<H', read(cursor + 8, size - 8)):
            kind, offset = entry >> 12, entry & 4095
            field = base + page + offset
            if kind and partition['start'] <= field < partition['declared_virtual_end']:
                require(kind == 3 and field not in native, 'Unexpected or duplicate native fixup.')
                native[field], = struct.unpack('<I', read(field, 4))
        cursor += size
    require(cursor == end and native == observed, 'Native HIGHLOW coverage differs.')
    export_rva, = struct.unpack_from('<I', image, pe + 24 + 96)
    export_directory = read(base + export_rva, 40)
    count, = struct.unpack_from('<I', export_directory, 20)
    address_table, = struct.unpack_from('<I', export_directory, 28)
    addresses = [base + rva for rva, in struct.iter_unpack('<I', read(base + address_table, 4 * count))]
    data_export_addresses = sorted({address for address in addresses
        if partition['start'] <= address < partition['declared_virtual_end']})
    require(len(data_export_addresses) == 19, 'Unexpected RTS data export coverage.')
    for row in manifest['readonly_target_text']:
        value = bytes.fromhex(row['bytes_hex'])
        require(read(row['address'], row['size']) == value and sha(value) == row['sha256'],
                'Readonly text differs from original bytes.')
    return facts, original, read, data_export_addresses


def bindings(facts):
    recipe = facts['source-recipe']
    retained = archived_objects(RETAINED_ARCHIVE, 'bytes_hex')
    providers = archived_objects(PROVIDER_ARCHIVE, 'hex', PROVIDER_ROOT)
    objects = {Path(path).name: obj for path, obj in retained.items()}
    require(len(objects) == len(retained), 'Duplicate retained COFF basename.')
    for name, expected in recipe['retained_object_sha256'].items():
        require(name in objects and objects[name]['sha256'] == expected, f'Retained witness changed: {name}')
    selected = {}
    for address, (attempt, stem, identifier) in PROVIDERS.items():
        witnesses = []
        names = set()
        for configuration in ('Debug', 'Release'):
            path = ROOT / PROVIDER_ROOT / attempt / configuration / (stem + '.obj')
            obj = providers[path.relative_to(ROOT).as_posix()]
            candidates = [s for s in obj['symbols'].values()
                          if s['name'].startswith('?' + identifier + '@') and s['storage'] == 2
                          and s['section'] > 0 and s['kind'] == 0x20]
            require(len(candidates) == 1, f'Missing actual code binding: {identifier} in {path}')
            symbol = candidates[0]
            require(obj['sections'][symbol['section'] - 1]['flags'] & 0x20, 'Provider is not code.')
            names.add(symbol['name'])
            witnesses.append(dict(path=path.relative_to(ROOT).as_posix(), sha256=obj['sha256'],
                                  symbol=symbol,
                                  code_section_sha256=sha(obj['sections'][symbol['section'] - 1]['data']),
                                  code_section_bytes=obj['sections'][symbol['section'] - 1]['size'],
                                  code_qualification='NOT_GRANTED_BY_THIS_DATA_PACKET'))
            objects[path.relative_to(ROOT).as_posix()] = obj
        require(len(names) == 1, 'Provider spelling differs between configurations.')
        selected[address] = dict(name=names.pop(), witnesses=witnesses)
    for configuration in ('Debug', 'Release'):
        path = ROOT / PROVIDER_ROOT / 'attempt-05-string' / configuration / 'rts_profile_string_type.obj'
        objects[path.relative_to(ROOT).as_posix()] = providers[path.relative_to(ROOT).as_posix()]
    objects.update(archived_objects(INITIALIZER_ARCHIVE, 'complete_coff_hex', INITIALIZER_ROOT))
    definitions = collections.defaultdict(list)
    for key, obj in objects.items():
        for symbol in obj['symbols'].values():
            if symbol['storage'] == 2 and symbol['section'] > 0:
                definitions[symbol['name']].append(dict(object=obj['path'].relative_to(ROOT).as_posix(),
                    sha256=obj['sha256'], section=symbol['section'], value=symbol['value'], kind=symbol['kind'],
                    section_bytes=obj['sections'][symbol['section'] - 1]['size'],
                    section_sha256=sha(obj['sections'][symbol['section'] - 1]['data'])))
    additions = []
    for row in recipe['current_source_only_definitions']:
        identifier = row['cpp_name'].split('::')[-1]
        candidates = {s['name'] for obj in objects.values() for s in obj['symbols'].values()
                      if s['storage'] == 2 and s['name'].startswith('?' + identifier + '@physics@nr@@')}
        require(len(candidates) == 1, f'Missing actual COFF spelling for explicit addition: {identifier}')
        name = candidates.pop()
        references = [dict(object=obj['path'].relative_to(ROOT).as_posix(), sha256=obj['sha256'],
                           symbol=s) for obj in objects.values() for s in obj['symbols'].values()
                      if s['name'] == name and s['storage'] == 2]
        additions.append(dict(row, name=name, spelling_evidence=references,
                              binding_status='explicit-current-source-addition; not a retained strong definition'))
    return selected, definitions, additions


def cbytes(value):
    return '{' + ', '.join(f'0x{byte:02x}' for byte in value) + '}'


def literal(value, wide=False):
    # Fixed-width escapes cannot consume the next character. Include the final
    # terminator implicitly so the C++ array has the exact native extent.
    units = list(struct.unpack('<' + 'H' * (len(value) // 2), value)) if wide else list(value)
    require(units[-1] == 0, 'Text has no final terminator.')
    text = ''
    for unit in units[:-1]:
        if 32 <= unit < 127 and unit not in (34, 92):
            text += chr(unit)
        elif unit in (34, 92):
            text += '\\' + chr(unit)
        else:
            text += f'\\{unit:03o}' if unit < 256 else f'\\u{unit:04x}'
    return ('u' if wide else '') + '"' + text + '"'


def render(output):
    output = private(output)
    output.mkdir(parents=True, exist_ok=True)
    require(not any(output.iterdir()), 'Preserve the existing packet. Render into a new empty private directory.')
    facts, original, read, data_export_addresses = native_facts()
    selected, definitions, additions = bindings(facts)
    manifest = facts['manifest']
    partition = manifest['data_partition']
    start, split, end = partition['start'], partition['initialized_prefix_end'], partition['declared_virtual_end']
    aliases = []
    spans = {s['name']: s for s in facts['exact-owner-spans']['canonical_spans']}
    source_hashes = manifest['source_inventory']['current_source_hashes']
    stale_sources = []
    for path, expected in source_hashes.items():
        actual = sha((ROOT / path).read_bytes()) if (ROOT / path).exists() else None
        if actual != expected:
            stale_sources.append(dict(source_path=path, retained_source_sha256=expected, current_source_sha256=actual))
    stale_paths = {r['source_path'] for r in stale_sources}

    def data_view(row, name, size, authority):
        address = row['native_address']
        require(start <= address < end, f'Alias outside .data: {name}')
        owner, base = (PREFIX, start) if address < split else (TAIL, split)
        # A view can cross the initialized/BSS split. The strong symbol needs
        # only its address. Its historical storage extent remains separate.
        available = (split if address < split else end) - address
        aliases.append(dict(name=name, owner=owner, offset=address - base, bytes=min(size, available),
                            native_address=address, source_storage_bytes=size,
                            crosses_prefix_bss_boundary=size > available, authority=authority,
                            source_path=row['source_path'], stale_source_binding=row['source_path'] in stale_paths))

    for row in facts['source-recipe']['canonical_retained_symbol_records']:
        require(row['name'] != '__imp__rdtsc', 'Foreign MAIN import appeared in RTS aliases.')
        require(row['name'] in spans, 'Missing exact historical source span.')
        data_view(row, row['name'], spans[row['name']]['size'], 'actual-retained-strong-COFF-name')
    for row in additions:
        data_view(row, row['name'], row['bytes'], 'explicit-current-addition-with-actual-COFF-spelling')
    direct_path, direct_sha256 = DIRECT_VIEWS
    direct_content = (ROOT / direct_path).read_bytes()
    require(sha(direct_content) == direct_sha256, 'Changed direct-address view proof.')
    direct_views = json.loads(direct_content)['views']
    require(len(direct_views) == 83, 'Expected 83 additional direct-address views.')
    for row in direct_views:
        require(not row['reference_metadata'], 'A C++ reference cell is not a raw address view.')
        require(row['current_raw_symbol'] not in {a['name'] for a in aliases}, 'Duplicate direct-address view.')
        require(all(struct.unpack('<I', read(site, 4))[0] == row['native_address']
                    for site in row['native_authority_fields']), 'Original direct-address identity differs.')
        source = dict(native_address=row['native_address'], source_path=row['current_declarations'][0]['path'])
        data_view(source, row['current_raw_symbol'], 0, 'actual-two-compiler-direct-address-proof')
        require(aliases[-1]['owner'] == row['owner'] and aliases[-1]['offset'] == row['offset'],
                'Direct-address view does not match its whole owner.')
    for source, views in VERIFIED_DATA_VIEWS.items():
        for name, address, size, site in views:
            require(struct.unpack('<I', read(site, 4))[0] == address,
                    f'Native data operand differs for {name}.')
            row = dict(native_address=address, source_path=source)
            data_view(row, name, size, 'verified-native-data-operand')
    for address in data_export_addresses:
        row = dict(native_address=address, source_path='tools/make-rts-image-data.py')
        data_view(row, f'_rts_exported_data_{address:08x}', 0, 'native-export-address-only')
        if address == 0x1002b618:
            data_view(row, '?rts_exported_profile_ptr_1002b618@physics@nr@@3PAVProgramProfile@@A',
                      4, 'named-program-profile-pointer-export')

    # Separate readonly allocations preserve distinct native addresses even
    # when two texts have equal contents. Overlapping text ranges share storage.
    groups = []
    for row in sorted(manifest['readonly_target_text'], key=lambda r: r['address']):
        low, high = row['address'], row['address'] + row['size']
        if groups and low < groups[-1]['end']:
            group = groups[-1]
            require(group['element_bytes'] == row['element_bytes'], 'Overlapping texts use different element widths.')
            group['end'] = max(group['end'], high)
            group['targets'].append(row['address'])
        else:
            groups.append(dict(start=low, end=high, element_bytes=row['element_bytes'], targets=[low]))
    owners = [dict(name=PREFIX, bytes=20480, section='.rtsd$a'), dict(name=TAIL, bytes=172956, section='.rtsz')]
    text_targets = {}
    for group in groups:
        group['name'] = f"_rts_text_{group['start']:08x}"
        group['bytes'] = group['end'] - group['start']
        group['section'] = f".rtsro${group['start']:08x}"
        group['bytes_sha256'] = sha(read(group['start'], group['bytes']))
        owners.append({k: group[k] for k in ('name', 'bytes', 'section')})
        for address in group['targets']:
            text_targets[address] = (group['name'], address - group['start'])

    declarations = {}
    fixups = []
    missing = []
    code_bindings = {}
    data_names = {a['name']: a for a in aliases}

    def binding(name):
        if name not in declarations:
            declarations[name] = f'rts_binding_{len(declarations):03d}'
        return declarations[name]

    def data_address(address):
        require(start <= address < end, 'Data reference is outside .data.')
        owner, base = (PREFIX, start) if address < split else (TAIL, split)
        offset = address - base
        expression = (f'reinterpret_cast<const unsigned char*>(&{owner[1:]}) + {offset}'
                      if owner == PREFIX else f'{owner[1:]}.bytes + {offset}')
        return owner, offset, expression

    for field in sorted(facts['pointer-initializers']['fields'], key=lambda f: f['field']):
        target = field['original_target']
        kind = field['kind']
        addend = 0
        if field['target_section'] == '.rdata':
            require(target in text_targets, f'Missing readonly target identity: {target:08x}')
            symbol, addend = text_targets[target]
            expression = f'reinterpret_cast<const unsigned char*>({symbol[1:]})' + (f' + {addend}' if addend else '')
            if kind == 'retained-source-symbol-expression':
                retained = field['source_relocation']
                oldname = retained['target']
                # Compiler-local $SG names have object-local scope. Do not
                # invent external bindings for them. Their exact text identity
                # now names the corresponding readonly owner instead.
                if not oldname.startswith('$'):
                    if oldname not in {a['name'] for a in aliases}:
                        aliases.append(dict(name=oldname, owner=symbol, offset=addend - retained['addend'],
                                            bytes=0, native_address=target - retained['addend'],
                                            authority='retained-external-readonly-expression'))
        elif kind == 'retained-source-symbol-expression':
            source = field['source_relocation']
            symbol, addend = source['target'], source['addend']
            require(symbol != '__imp__rdtsc', 'Foreign MAIN IAT binding is excluded.')
            if field['target_section'] == '.data':
                require(symbol in data_names, f'Missing genuine data alias: {symbol}')
                require(data_names[symbol]['native_address'] + addend == target, 'Data alias target differs.')
                symbol, addend, expression = data_address(target)
            else:
                expression = binding(symbol) + (f' + {addend}' if addend else '')
                witnesses = [r for r in definitions.get(symbol, []) if r['kind'] == 0x20]
                if not witnesses:
                    missing.append(dict(field=field['field'], target=target, native_root_address=f'{target:08X}',
                        symbol=symbol, retained_source_path=source['source_path'],
                        reason='not observed in the pinned data/initializer COFF set; no missing-implementation conclusion'))
                code_bindings[symbol] = dict(native_address=target - addend, witnesses=witnesses,
                    qualification=('historical-definition-only; no current provider credit' if witnesses
                                   else 'NO_DEFINITION_WITNESS_IN_THIS_PACKET; no global implementation conclusion'))
        elif kind == 'interior-data-reference':
            symbol, addend, expression = data_address(target)
        elif kind == 'missing-genuine-code-provider':
            require(target in selected, f'Missing selected actual provider: {target:08x}')
            provider = selected[target]
            symbol = provider['name']
            expression = binding(symbol)
            code_bindings[symbol] = dict(native_address=target, **provider,
                                        qualification='address-binding-only; lifecycle qualification remains pending')
        else:
            raise ValueError(f'Unhandled pointer recipe: {kind}')
        offset = field['field'] - start
        require(struct.unpack_from('<I', original, offset)[0] == target, 'Pointer original bytes differ.')
        fixups.append(dict(field=field['field'], offset=offset, original_target=target,
                           width_bytes=4, original_field_bytes=read(field['field'], 4).hex(),
                           target=symbol, addend=addend, expression=expression, recipe_kind=kind,
                           retained_expression=field.get('source_relocation')))
    by_field = {f['field']: f for f in fixups}

    # Blocks are bounded only by native loop/stride facts in the typed recipes.
    blocks = []

    def block(address, size, declaration, initializer, semantic):
        require(start <= address < address + size <= split, 'Typed block exceeds initialized prefix.')
        blocks.append(dict(address=address, size=size, name=f'field_{address:08x}',
                           declaration=declaration, initializer=initializer, semantic=semantic))

    def pointer(address):
        if address in by_field:
            return by_field[address]['expression']
        require(read(address, 4) == bytes(4), 'Nonzero typed pointer has no HIGHLOW recipe.')
        return 'nullptr'

    typed = facts['typed-initializers']
    locale = typed['locale_fallback_records']
    rows = []
    for row in locale['rows']:
        address = row['address']
        require(read(address, 4) == struct.pack('<I', row['locale_id']), 'Locale identifier differs.')
        values = [str(row['locale_id'])]
        for name, offset in [('language_hex', 4), ('english_language', 12), ('language_abbreviation', 16),
                             ('english_country', 20), ('country_abbreviation', 24),
                             ('oem_code_page', 28), ('ansi_code_page', 36)]:
            value = row[name]
            if 'bytes_hex' in value:
                raw = bytes.fromhex(value['bytes_hex'])
                require(read(address + offset, len(raw)) == raw, 'Locale inline text differs.')
                values.append(cbytes(raw))
            else:
                require(by_field[address + offset]['original_target'] == value['address'], 'Locale pointer differs.')
                values.append(pointer(address + offset))
        rows.append('{' + ', '.join(values) + '}')
    require(len(rows) == locale['count'] and locale['record_bytes'] == 44, 'Locale bounds differ.')
    block(locale['start'], locale['count'] * 44, f"LocaleFallback {{name}}[{locale['count']}]",
          '{\n' + ',\n'.join('        ' + row for row in rows) + '\n    }', 'native locale fallback records')
    exclusions = typed['locale_exclusion_words']
    require(read(exclusions['start'], exclusions['count'] * 2) == struct.pack('<' + 'H' * exclusions['count'], *exclusions['values']),
            'Locale exclusion words differ.')
    block(exclusions['start'], exclusions['count'] * 2, f"unsigned short {{name}}[{exclusions['count']}]",
          '{' + ', '.join(map(str, exclusions['values'])) + '}', 'native excluded locale identifiers')
    for table in typed['locale_abbreviation_tables']:
        rows = []
        for row in table['rows']:
            raw = bytes.fromhex(row['replacement']['bytes_hex'])
            require(read(row['address'] + 4, 4) == raw and by_field[row['address']]['original_target'] == row['key_address'],
                    'Abbreviation record differs.')
            rows.append('{' + pointer(row['address']) + ', ' + cbytes(raw) + '}')
        require(len(rows) == table['count'] and table['record_bytes'] == 8, 'Abbreviation bounds differ.')
        block(table['start'], table['count'] * 8, f"Abbreviation {{name}}[{table['count']}]",
              '{\n' + ',\n'.join('        ' + row for row in rows) + '\n    }', table['name'])
    for calendar in typed['calendar_month_end_day_indices']:
        values = calendar['values']
        require(read(calendar['start'], len(values) * 4) == struct.pack('<' + 'i' * len(values), *values), 'Calendar values differ.')
        block(calendar['start'], len(values) * 4, f'int {{name}}[{len(values)}]',
              '{' + ', '.join(map(str, values)) + '}', calendar['meaning'])
    categories = facts['pointer-initializers']['native_category_records']
    for row in categories:
        address = row['address']
        block(address, 12, 'LocaleCategory {name}',
              '{' + ', '.join(pointer(address + offset) for offset in (0, 4, 8)) + '}', row['category'])
    slots = facts['pointer-initializers']['initial_time_text_slots']
    require(len(slots) == 43 and all(r['field_address'] == slots[0]['field_address'] + r['index'] * 4 for r in slots),
            'Time text slot extent differs.')
    block(slots[0]['field_address'], 43 * 4, 'const void* {name}[43]',
          '{\n' + ',\n'.join('        ' + pointer(row['field_address']) for row in slots) + '\n    }', 'native initial calendar text pointers')
    blocks.sort(key=lambda row: row['address'])
    require(all(a['address'] + a['size'] <= b['address'] for a, b in zip(blocks, blocks[1:])), 'Typed blocks overlap.')
    for field in fixups:
        if not any(b['address'] <= field['field'] < b['address'] + b['size'] for b in blocks):
            block(field['field'], 4, 'const void* {name}', field['expression'], field['recipe_kind'])
    blocks.sort(key=lambda row: row['address'])
    members = []
    cursor = start
    for item in blocks + [dict(address=split, size=0)]:
        require(item['address'] >= cursor, 'Pointer field overlaps typed storage.')
        if cursor < item['address']:
            value = read(cursor, item['address'] - cursor)
            # Short source rows keep the otherwise untyped image bytes readable.
            initializer = ('{}' if not any(value) else '{\n' + '\n'.join(
                '        ' + ', '.join(f'0x{x:02x}' for x in value[n:n + 16]) + ',' for n in range(0, len(value), 16)) + '\n    }')
            members.append(dict(address=cursor, size=len(value), name=f'bytes_{cursor:08x}',
                                declaration=f'unsigned char {{name}}[{len(value)}]', initializer=initializer,
                                semantic='original image bytes; no native object size is inferred'))
        if item['size']:
            members.append(item)
        cursor = item['address'] + item['size']
    require(sum(m['size'] for m in members) == 20480, 'An initialized interval was omitted.')

    lines = ['// Generated private original-data source. Do not publish original data or text.',
             '// Original rts.dll SHA-256: ' + EXPECTED,
             '// This aggregate owns image bytes. It does not define an original native class.',
             '// No constructor or executable initializer is permitted.',
             '#if !defined(__clang__) || !defined(_M_IX86)',
             '#error Use Clang targeting i686-pc-windows-msvc for exact symbol asm-label annotations.',
             '#endif', 'static_assert(sizeof(void*) == 4 && sizeof(int) == 4 && sizeof(unsigned short) == 2);',
             '#pragma pack(push, 1)',
             'struct LocaleFallback {', '    unsigned int locale_id;', '    unsigned char language_hex[8];',
             '    const void* english_language;', '    unsigned char language_abbreviation[4];',
             '    const void* english_country;', '    unsigned char country_abbreviation[4];',
             '    unsigned char oem_code_page[8];', '    unsigned char ansi_code_page[8];', '};',
             'struct Abbreviation { const void* key; unsigned char replacement[4]; };',
             'struct LocaleCategory { const void* name; const void* current_name; const void* initializer; };',
             'static_assert(sizeof(LocaleFallback) == 44 && sizeof(Abbreviation) == 8 && sizeof(LocaleCategory) == 12);',
             'static_assert(__builtin_offsetof(LocaleFallback, english_language) == 12);',
             'static_assert(__builtin_offsetof(LocaleFallback, english_country) == 20);',
             'struct RtsImagePrefix {']
    for member in members:
        lines += [f"    // RTS {member['address']:08X}: {member['semantic']}",
                  '    ' + member['declaration'].format(name=member['name']) + ';']
    lines += ['};', 'struct RtsImageZero { unsigned char bytes[172956]; };', '#pragma pack(pop)',
              'static_assert(sizeof(RtsImagePrefix) == 20480 && alignof(RtsImagePrefix) == 1);',
              'static_assert(sizeof(RtsImageZero) == 172956 && alignof(RtsImageZero) == 1);']
    for member in members:
        lines.append(f"static_assert(__builtin_offsetof(RtsImagePrefix, {member['name']}) == {member['address'] - start});")
    lines += ['#pragma section(".rtsd$a", read, write)',
              'extern "C" __declspec(allocate(".rtsd$a")) RtsImagePrefix rts_image_prefix;',
              '#pragma comment(linker, "/merge:.rtsz=.rtsd")',
              '#pragma clang section bss=".rtsz"',
              'extern "C" { RtsImageZero rts_image_zero; }',
              '#pragma clang section bss=""']
    for name, identifier in declarations.items():
        lines += ['// Address declaration only. This does not invent a callable prototype.',
                  f'extern "C" const unsigned char {identifier}[] __asm__({json.dumps(name)});']
    for group in groups:
        wide = group['element_bytes'] == 2
        value = read(group['start'], group['bytes'])
        ctype = 'char16_t' if wide else 'char'
        name = group['name'][1:]
        lines += [f'#pragma section("{group["section"]}", read)',
                  f'extern "C" __declspec(allocate("{group["section"]}")) const {ctype} {name}[{len(value) // group["element_bytes"]}] = {literal(value, wide)};',
                  f'static_assert(sizeof({name}) == {len(value)});']
    lines += ['extern "C" __declspec(allocate(".rtsd$a")) RtsImagePrefix rts_image_prefix = {']
    for member in members:
        lines += [f"    // {member['address']:08X} {member['name']}", '    ' + member['initializer'] + ',']
    lines += ['};', '']
    source = '\n'.join(lines)
    require('__imp__rdtsc' not in source and '__asm__(' in source, 'Invalid binding emission.')
    (output / 'rts-image-data.cpp').write_text(source, encoding='utf-8', newline='\n')
    save(output / 'source-alias-recipe.json', dict(owners=owners, views=aliases,
        scope='Strong data views only. Do not also link source definitions of these symbols.'))
    known = {a['name'] for a in aliases}
    unbound_views = [row for row in manifest['source_inventory']['undefined_addressed_views'] if row['symbol'] not in known]
    native_code_targets = [
        dict(address=address, native_root_address=f'{address:08X}', window_bytes=16,
             entry_window_hex=read(address, 16).hex(), entry_window_sha256=sha(read(address, 16)),
             scope='Original entry window only. This is not a recovered function extent or provider equivalence.')
        for address in sorted({f['original_target'] for f in facts['pointer-initializers']['fields']
                               if f['target_section'] == '.text'})]
    plan = dict(schema=1, original_sha256=EXPECTED,
        manifest_hashes={name: sha((FACTS / (name + '.json')).read_bytes()) for name in facts},
        direct_view_proof_sha256=direct_sha256,
        generated_source_sha256=sha(source.encode()), owners=owners, fixups=fixups, readonly_groups=groups,
        typed_blocks=[{k: b[k] for k in ('address', 'size', 'name', 'semantic')} for b in blocks],
        member_intervals=[dict(address=m['address'], bytes=m['size'], member=m['name']) for m in members],
        selected_new_code_bindings=selected, code_bindings=code_bindings, native_code_targets=native_code_targets,
        explicit_current_additions=additions, stale_source_bindings=stale_sources,
        missing_data_bindings=unbound_views, missing_initializer_data_bindings=[],
        missing_text_bindings=[], missing_code_address_bindings=missing,
        retained_reference_only_views_not_published=unbound_views,
        ownership_conflicts=[dict(name=a['name'], source_path=a.get('source_path'), native_address=a['native_address'])
                             for a in aliases if a.get('source_path')],
        excluded_binding=facts['source-recipe']['excluded_binding'],
        withdrawn_owner=facts['source-recipe']['withdrawn_owner'],
        qualifications=dict(compiler_comparison='PENDING_PARENT_RUN', final_PE_link='NOT_CLAIMED',
                            code_providers='NO_NEW_CREDIT', target_execution=False,
                            note='The eight code address bindings are real. Lifecycle and behavior qualification remain separate.'))
    save(output / 'emission-plan.json', plan)
    command = ('& "C:/Program Files/LLVM/bin/clang++.exe" --target=i686-pc-windows-msvc -std=c++17 '
               '-fms-extensions -fno-exceptions -fno-rtti -fno-addrsig -Werror=section -Werror=unknown-pragmas -O0 -c '
               f'"{output.as_posix()}/rts-image-data.cpp" -o "{output.as_posix()}/rts-image-data.obj"')
    commands = '\n'.join([
        '# Parent only. These commands compile recovered data source, not the original DLL.',
        f'if (Test-Path "{output.as_posix()}/rts-image-data.obj") {{ throw "Preserve the existing compiler witness. Use a new packet output directory." }}',
        command,
        'if ($LASTEXITCODE) { throw "RTS data owner compile failed" }',
        f'python tools/make-rts-image-data.py compare --packet "{output.as_posix()}" --object "{output.as_posix()}/rts-image-data.obj"',
        'if ($LASTEXITCODE) { throw "RTS byte, fixup, or BSS comparison failed" }',
        f'python tools/publish-coff-views.py "{output.as_posix()}/rts-image-data.obj" "{output.as_posix()}/publish-views.json" --output "{output.as_posix()}/rts-image-data.views.obj"',
        'if ($LASTEXITCODE) { throw "RTS strong-view publication failed" }',
        f'python tools/make-rts-image-data.py compare --packet "{output.as_posix()}" --object "{output.as_posix()}/rts-image-data.obj" --published "{output.as_posix()}/rts-image-data.views.obj"',
        'if ($LASTEXITCODE) { throw "RTS strong-view comparison failed" }',
        '# Do not link both this owner and the old data definitions. Final PE placement is a separate proof.', ''])
    (output / 'parent-commands.ps1').write_text(commands, encoding='utf-8', newline='\n')
    print(f'Rendered {len(original)} initialized bytes, 172956 BSS bytes, 325 fixups, {len(aliases)} strong-view recipes.')
    print(f'{len(unbound_views)} retained reference-only views remain explicitly unbound. No provider or link credit is granted.')
    print(f'{len(missing)} code expressions have no definition witness in this packet. No numeric fallback is emitted.')


def compiler_identification_metadata(obj, number):
    """Accept only address-free CodeView object/compiler identification records."""
    section = obj['sections'][number - 1]
    require(section['name'] == '.debug$S', 'Not CodeView symbol metadata.')
    flags = section['flags']
    # Read-only initialized bytes, discardable, and a valid COFF alignment.
    # No executable, writable, COMDAT, BSS, shared, or other section flags.
    require(flags & ~0x00f00000 == 0x42000040 and 1 <= (flags >> 20) & 15 <= 14,
            'CodeView metadata has allocated-code/data or unexpected section attributes.')
    require(not section['relocations'], 'Compiler identification must have no outgoing relocations.')
    for source in obj['sections']:
        require(all(obj['symbols'][r['target_index']]['section'] != number for r in source['relocations']),
                'A live relocation refers to compiler identification metadata.')
    symbols = [s for s in obj['symbols'].values() if s['section'] == number]
    require(len(symbols) == 1 and symbols[0] == dict(name='.debug$S', value=0, section=number,
            kind=0, storage=3, auxiliary=1), 'Debug metadata contains a data/code/public symbol.')
    data = section['data']
    require(section['raw'] > 0 and len(data) == section['size'] and len(data) >= 12,
            'Truncated compiler identification metadata.')
    signature, subsection, length = struct.unpack_from('<III', data)
    require(signature == 4 and subsection == 0xf1 and length == len(data) - 12,
            'Expected only one complete C13 symbols subsection.')

    def text(payload, offset):
        require(offset < len(payload) and 0 in payload[offset:], 'Unterminated CodeView identification string.')
        end = payload.index(0, offset)
        require(all(32 <= byte < 127 for byte in payload[offset:end]),
                'Compiler identification contains non-text bytes.')
        require(1 <= len(payload) - end <= 4 and not any(payload[end:]),
                'Unexpected bytes after CodeView identification string.')
        return payload[offset:end].decode('ascii')

    cursor = 12
    records = []
    while cursor < len(data):
        require(cursor + 4 <= len(data), 'Truncated CodeView identification record.')
        size, kind = struct.unpack_from('<HH', data, cursor)
        end = cursor + 2 + size
        require(size >= 2 and end <= len(data) and (size + 2) % 4 == 0,
                'Invalid CodeView identification record extent.')
        payload = data[cursor + 4:end]
        if kind == 0x1101:
            require(len(payload) >= 5 and struct.unpack_from('<I', payload)[0] == 0,
                    'Unexpected CodeView object-name signature.')
            records.append(dict(kind='S_OBJNAME', name=text(payload, 4)))
        elif kind == 0x113c:
            require(len(payload) >= 23, 'Truncated CodeView compiler record.')
            compilation_flags, machine, *versions = struct.unpack_from('<IH8H', payload)
            require(compilation_flags == 1 and machine == 7,
                    'Expected the data-only C++ i386 compiler identification record.')
            records.append(dict(kind='S_COMPILE3', flags=compilation_flags, machine=machine,
                                frontend_version=versions[:4], backend_version=versions[4:],
                                version=text(payload, 22)))
        else:
            raise ValueError(f'CodeView contains a non-identification record: {kind:04x}')
        cursor = end
    require(cursor == len(data) and [r['kind'] for r in records] == ['S_OBJNAME', 'S_COMPILE3'],
            'Expected exactly one object-name and one compiler-identification record.')
    return dict(section=number, name=section['name'], flags=f'0x{flags:08x}',
                file_bytes=len(data), sha256=sha(data), signature=signature, subsection='Symbols',
                records=records, incoming_relocations=0, outgoing_relocations=0,
                data_or_code_symbols=0, disposition='read-only discardable compiler-identification metadata only')


def compare(packet, object_path, published_path=None):
    packet = private(packet)
    plan = load(packet / 'emission-plan.json')
    aliases = load(packet / 'source-alias-recipe.json')
    facts, original, read, _ = native_facts()
    require(plan['original_sha256'] == EXPECTED, 'Wrong emission packet identity.')
    for name, expected in plan['manifest_hashes'].items():
        require(sha((FACTS / (name + '.json')).read_bytes()) == expected, 'Emission facts changed. Render a new packet.')
    require(sha((packet / 'rts-image-data.cpp').read_bytes()) == plan['generated_source_sha256'], 'Generated source changed.')
    object_path = private(object_path)
    obj = coff(object_path)
    owners = {}
    owner_sections = set()
    for row in plan['owners']:
        matches = strong(obj, row['name'])
        require(len(matches) == 1, f'Missing or duplicate whole owner: {row["name"]}')
        symbol = matches[0]
        section = obj['sections'][symbol['section'] - 1]
        require(symbol['kind'] == 0 and symbol['value'] == 0 and symbol['auxiliary'] == 0,
                'Owner is not an ordinary strong data symbol at offset zero.')
        require(section['size'] == row['bytes'] and section['name'] == row['section'], 'Owner section extent differs.')
        require(symbol['section'] not in owner_sections, 'Two owners share one compiled section.')
        require(not section['flags'] & (0x20 | 0x02000000 | 0x10000000 | 0x20000000), 'Executable, shared, or discardable owner storage.')
        require(section['flags'] & 0x40000000, 'Owner section is not readable.')
        owner_sections.add(symbol['section'])
        owners[row['name']] = (symbol, section)
    prefix = owners[PREFIX][1]
    tail = owners[TAIL][1]
    require(prefix['flags'] & 0x40 and prefix['flags'] & 0x80000000 and len(prefix['data']) == 20480,
            'Prefix must be writable initialized bytes.')
    require(tail['flags'] & 0x80 and tail['flags'] & 0x80000000 and tail['raw'] == 0
            and not tail['data'] and not tail['relocations'], 'Tail must be true zero BSS without file storage.')
    expected_fixups = {f['offset']: f for f in plan['fixups']}
    require(len(prefix['relocations']) == 325, 'Expected exactly 325 prefix relocations.')
    normalized = bytearray(prefix['data'])
    observed_fixups = []
    for relocation in prefix['relocations']:
        offset = relocation['offset']
        require(offset in expected_fixups and relocation['kind'] == 6, 'Unexpected fixup position or relocation type.')
        expected = expected_fixups.pop(offset)
        addend, = struct.unpack_from('<I', normalized, offset)
        target = relocation['target']
        symbol = obj['symbols'][relocation['target_index']]
        # Clang can use a section symbol for an address in this same object.
        if target != expected['target'] and symbol['section'] > 0:
            candidates = [row for row in plan['owners'] if row['name'] == expected['target']]
            require(len(candidates) == 1, 'Fixup names a different external binding.')
            owner_symbol, _ = owners[expected['target']]
            require(symbol['section'] == owner_symbol['section'], 'Fixup points into another section.')
            addend += symbol['value'] - owner_symbol['value']
        else:
            require(target == expected['target'], 'Fixup target spelling differs.')
        require(addend == expected['addend'], f'Fixup addend differs at {offset:04x}. Original VA fallback is forbidden.')
        struct.pack_into('<I', normalized, offset, expected['original_target'])
        observed_fixups.append(dict(offset=offset, actual_target=target, expected_target=expected['target'],
                                     addend=addend, native_target=expected['original_target']))
    require(not expected_fixups and bytes(normalized) == original, 'Not every initialized byte matches after target normalization.')
    for group in plan['readonly_groups']:
        section = owners[group['name']][1]
        require(not section['flags'] & 0x80000000 and section['flags'] & 0x40, 'Readonly text became writable or uninitialized.')
        require(not section['relocations'] and section['data'] == read(group['start'], group['bytes']), 'Readonly target bytes differ.')
    excluded_metadata = []
    for number, section in enumerate(obj['sections'], 1):
        require(not section['name'].startswith('.CRT') and not section['name'].startswith('.tls'), 'Dynamic initialization is forbidden.')
        if number not in owner_sections:
            if section['name'] == '.debug$S':
                excluded_metadata.append(compiler_identification_metadata(obj, number))
                continue
            require(not section['relocations'] and (section['size'] == 0 or section['name'] in ('.drectve', '.llvm_addrsig')),
                    f'Extra code, storage, or relocation section: {section["name"]}')
    expected_definitions = {row['name'] for row in plan['owners']}
    actual_definitions = {s['name'] for s in obj['symbols'].values() if s['storage'] == 2 and s['section'] > 0}
    require(actual_definitions == expected_definitions, 'The compiler emitted extra strong definitions.')
    save(packet / 'publish-views.json', dict(source_sha256=obj['sha256'], owners=aliases['owners'], views=aliases['views']))
    result = dict(schema=1, original_sha256=EXPECTED, source_sha256=plan['generated_source_sha256'],
                  object_sha256=obj['sha256'], initialized_bytes_compared=20480, normalized_prefix_sha256=sha(normalized),
                  native_HIGHLOW_targets_compared=325, fixups=sorted(observed_fixups, key=lambda r: r['offset']),
                  BSS_bytes=172956, BSS_file_bytes=0, readonly_targets=len(facts['manifest']['readonly_target_text']),
                  dynamic_initializers=0, extra_allocated_storage=0, original_VA_pointer_fallbacks=0,
                  published_strong_views='PENDING', final_PE_link='NOT_CLAIMED', provider_credit='NOT_GRANTED',
                  unresolved_code_providers=plan['missing_code_address_bindings'],
                  retained_reference_only_data_views=plan['missing_data_bindings'],
                  excluded_compiler_metadata=excluded_metadata)
    if published_path:
        published = coff(private(published_path))
        require(len(published['sections']) == len(obj['sections']), 'Publication changed section count.')
        for before, after in zip(obj['sections'], published['sections']):
            require(before == after, 'Publication mutated storage, section metadata, or relocations.')
        table, total = struct.unpack_from('<II', obj['file_bytes'], 8)
        string_start = table + total * 18
        before_bytes = bytearray(obj['file_bytes'][:string_start])
        after_bytes = bytearray(published['file_bytes'][:string_start])
        before_bytes[12:16] = after_bytes[12:16]
        require(before_bytes == after_bytes, 'Publication changed original COFF bytes other than the symbol count.')
        for index, symbol in obj['symbols'].items():
            require(published['symbols'].get(index) == symbol, 'Publication changed original symbol indices or values.')
        for view in aliases['views']:
            matches = strong(published, view['name'])
            require(len(matches) == 1, 'Missing or duplicate strong published alias.')
            symbol = matches[0]
            owner_symbol, section = owners[view['owner']]
            require(symbol['section'] == owner_symbol['section'] and symbol['value'] == view['offset']
                    and symbol['kind'] == 0 and symbol['auxiliary'] == 0, 'Published alias value or strength differs.')
            require(view['offset'] + view['bytes'] <= section['size'], 'Published alias exceeds owner.')
        expected_names = expected_definitions | {a['name'] for a in aliases['views']}
        require({s['name'] for s in published['symbols'].values() if s['storage'] == 2 and s['section'] > 0} == expected_names,
                'Publication added an unrequested strong definition.')
        result['published_strong_views'] = len(aliases['views'])
        result['published_object_sha256'] = published['sha256']
    save(packet / ('published-comparison.json' if published_path else 'compiler-comparison.json'), result)
    print(f'Compared every prefix byte and all 325 targets. True zero BSS: 172956 bytes. Strong views: {result["published_strong_views"]}.')


def build(output, compiler):
    output = private(output)
    require(output.is_relative_to(ROOT / '.local/rts-build'), 'Keep build products under .local/rts-build.')
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='emission-', dir=output.parent) as directory:
        packet = Path(directory)
        render(packet)
        raw = packet / 'rts-image-data.obj'
        published = packet / 'rts-image-data.views.obj'
        subprocess.run([str(compiler), '--target=i686-pc-windows-msvc', '-std=c++17',
                        '-fms-extensions', '-fno-exceptions', '-fno-rtti', '-fno-addrsig',
                        '-Werror=section', '-Werror=unknown-pragmas', '-O0', '-c',
                        str(packet / 'rts-image-data.cpp'), '-o', str(raw)], check=True)
        compare(packet, raw)
        subprocess.run([sys.executable, str(ROOT / 'tools/publish-coff-views.py'), str(raw),
                        str(packet / 'publish-views.json'), '--output', str(published)], check=True)
        compare(packet, raw, published)
        output.write_bytes(published.read_bytes())
        output.with_suffix('.cpp').write_bytes((packet / 'rts-image-data.cpp').read_bytes())
        save(output.with_suffix('.json'), load(packet / 'published-comparison.json'))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    emission = commands.add_parser('render', help='Render private typed source and parent-only proof commands.')
    emission.add_argument('--output', type=Path, default=PACKET)
    comparison = commands.add_parser('compare', help='Compare a parent-built COFF and prepare its pinned view recipe.')
    comparison.add_argument('--packet', type=Path, default=PACKET)
    comparison.add_argument('--object', type=Path, required=True)
    comparison.add_argument('--published', type=Path)
    production = commands.add_parser('build', help='Compile, check and publish the private whole-data owner.')
    production.add_argument('--output', type=Path, required=True)
    production.add_argument('--compiler', type=Path, required=True)
    args = parser.parse_args()
    if args.command == 'render':
        render(args.output)
    elif args.command == 'build':
        build(args.output, args.compiler)
    else:
        compare(args.packet, args.object, args.published)


if __name__ == '__main__':
    main()
