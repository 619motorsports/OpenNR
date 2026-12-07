"""Bind source-built Main, Server, and Config entries to native SEH3 helpers."""
from pathlib import Path
import argparse
import hashlib
import json
import runpy
import struct
import subprocess

ROOT = Path(__file__).resolve().parents[1]
ENTRY = '?crt_process_entry_006c6600@core@nr2003@@YAXXZ'
SCOPE = '__sehtable$' + ENTRY
SCOPE_VIEW = '?crt_process_scope_006ffa78@core@nr2003@@3QBUCrtSehScope@12@B'
BINDINGS = {
    '__except_handler3': '?crt_seh_handler_006ca5d0@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z',
    '_main_GetVersion_006e9128': '__imp__GetVersion@0',
}
CONFIG_ENTRY = '?config_process_entry_00424e82@@YAXXZ'
CONFIG_NLG = '?config_seh_notification_00433b18@config@menus@nr2003@@3PAIA'
MAIN_NLG = '?crt_seh_notification_0075cf10@core@nr2003@@3PAIA'
CONFIG_HELPERS = {
    'handler': BINDINGS['__except_handler3'],
    'guard': '?crt_seh_guard_006c8058@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@PAPAX@Z',
    'local_unwind': '?crt_seh_local_unwind_006c807a@core@nr2003@@YAXPAXH@Z',
    'notify': '?crt_seh_notify_006c810e@core@nr2003@@YGXH@Z',
}
SERVER_ENTRY = '?crt_process_entry_006c6110@server@nr2003@@YAXXZ'
ENTRY_BINDINGS = {
    'main': (ENTRY, BINDINGS, '006C6600', '006CA5D0', '006FFA78'),
    'config': (CONFIG_ENTRY, {'__except_handler3': CONFIG_HELPERS['handler']}, '00424E82', '0042791C', None),
    'server': (SERVER_ENTRY, {'__except_handler3':
        '?crt_seh_handler_006ca0e0@server@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z'},
        '006C6110', '006CA0E0', '006FEA78'),
}


def coff(data):
    machine, count, _, table, total, optional, _ = struct.unpack_from('<HHIIIHH', data)
    if machine != 0x14c or optional or table < 20 + 40 * count:
        raise ValueError('Expected an ordinary source-built i386 COFF object.')
    strings = table + 18 * total
    string_bytes, = struct.unpack_from('<I', data, strings)
    if strings + string_bytes != len(data):
        raise ValueError('Incomplete COFF string table.')
    symbols = {}
    index = 0
    while index < total:
        raw, value, section, kind, storage, auxiliary = struct.unpack_from('<8sIhHBB', data, table + 18 * index)
        if raw[:4] == bytes(4):
            offset, = struct.unpack_from('<I', raw, 4)
            if not 4 <= offset < string_bytes:
                raise ValueError('Invalid COFF symbol name.')
            name = data[strings + offset:strings + string_bytes].split(b'\0', 1)[0].decode()
        else:
            name = raw.split(b'\0', 1)[0].decode()
        symbols[index] = (name, value, section, kind, storage, auxiliary)
        index += auxiliary + 1
    if index != total:
        raise ValueError('Incomplete COFF auxiliary records.')
    sections = []
    for index in range(count):
        header = 20 + 40 * index
        size, raw, relocations = struct.unpack_from('<III', data, header + 16)
        relocation_count, = struct.unpack_from('<H', data, header + 32)
        flags, = struct.unpack_from('<I', data, header + 36)
        rels = [struct.unpack_from('<IIH', data, relocations + 10 * item) for item in range(relocation_count)]
        sections.append((size, flags, data[raw:raw + size] if raw else bytes(), rels))
    return sections, symbols


def protect_witnesses(inputs, outputs):
    sources = [path.resolve(strict=True) for path in inputs]
    targets = [path.resolve() for path in outputs]
    if len(set(targets)) != len(targets):
        raise ValueError('Generated component outputs overlap.')
    roots = [(ROOT / folder).resolve() for folder in ('.local', 'build')]
    for source in sources:
        if source.is_relative_to((ROOT / 'NR_stock').resolve()):
            raise ValueError('Keep original files outside component binding inputs.')
    for target in targets:
        if not any(target.is_relative_to(root) for root in roots):
            raise ValueError('Write generated objects under .local or build.')
        if target in sources or (target.exists() and any(target.samefile(source) for source in sources)):
            raise ValueError('A generated output aliases a compiler witness.')


def rename_object(source, objcopy, output, bindings):
    source = source.resolve(strict=True)
    output = output.resolve()
    if source.is_relative_to((ROOT / 'NR_stock').resolve()) or source == output:
        raise ValueError('Keep original files and the compiler witness unchanged.')
    if not any(output.is_relative_to((ROOT / folder).resolve()) for folder in ('.local', 'build')):
        raise ValueError('Write generated objects under .local or build.')
    original = source.read_bytes()
    sections, symbols = coff(original)
    for name in bindings:
        symbol, = [s for s in symbols.values() if s[0] == name]
        kind = 32 if name == '__except_handler3' else 0
        if symbol[1:5] != (0, 0, kind, 2):
            raise ValueError(f'Expected an undefined compiler/import binding: {name}')
    output.parent.mkdir(parents=True, exist_ok=True)
    command = [str(objcopy)]
    for old, new in bindings.items():
        command += ['--redefine-sym', old + '=' + new]
    subprocess.run(command + [str(source), str(output)], check=True)
    bound = output.read_bytes()
    bound_sections, bound_symbols = coff(bound)
    if len(sections) != len(bound_sections):
        raise ValueError('Binding changed the compiled sections.')
    for before, after in zip(sections, bound_sections):
        # LLVM may materialize loader-zero bytes in an uninitialized section.
        same_data = before[2] == after[2] or (
            before[1] & 0x80
            and all(len(section[2]) in (0, section[0]) and not any(section[2])
                    for section in (before, after))
        )
        if before[:2] != after[:2] or not same_data or len(before[3]) != len(after[3]):
            raise ValueError('Binding changed compiled bytes or allocation.')
        for left, right in zip(before[3], after[3]):
            if (left[0], left[2]) != (right[0], right[2]):
                raise ValueError('Binding changed relocation positions or kinds.')
            a, b = symbols[left[1]], bound_symbols[right[1]]
            if b != (bindings.get(a[0], a[0]), *a[1:]):
                raise ValueError('Binding changed an unrelated symbol target.')
    if source.read_bytes() != original:
        raise ValueError('The compiler witness changed while binding.')
    return bound


def config_debug_description(role, raw, number, section, offset, kind, index, symbols):
    header = 20 + (number - 1) * 40
    name = raw[header:header + 8].split(b'\0')[0]
    size, flags, data, relocations = section
    if name != b'.debug$S' or not flags & 0x02000000 or flags & (0x20 | 0x80000000) or data[:4] != b'\x04\0\0\0':
        raise ValueError('Unexpected non-code Config notification reference.')
    labels = {'entry': 'nr2003::menus::config::config_seh_notification_00433b18',
              'notify': 'nr2003::core::crt_seh_notification_0075cf10'}
    if role not in labels or symbols[index][0] != CONFIG_NLG:
        raise ValueError('Unexpected Config CodeView notification owner.')
    found = []
    cursor = 4
    while cursor < len(data):
        subsection, length = struct.unpack_from('<II', data, cursor)
        first, last = cursor + 8, cursor + 8 + length
        if last > len(data):
            raise ValueError('Truncated CodeView subsection.')
        if subsection == 0xf1:
            at = first
            while at < last:
                length, record_kind = struct.unpack_from('<HH', data, at)
                end = at + length + 2
                if length < 2 or end > last:
                    raise ValueError('Truncated CodeView symbol record.')
                if at <= offset < end:
                    targets = sorted((off - at, typ, target) for off, target, typ in relocations if at <= off < end)
                    expected = [(8, 11, index), (12, 10, index)]
                    label_end = data.index(0, at + 14, end)
                    type_index, = struct.unpack_from('<I', data, at + 4)
                    if (record_kind != 0x110d or end - at < 15 or
                            (offset - at, kind) not in ((8, 11), (12, 10)) or
                            targets != expected or data[at + 8:at + 14] != bytes(6) or
                            data[at + 14:label_end].decode() != labels[role] or type_index < 0x1000):
                        raise ValueError('Expected the exact C13 S_GDATA32 notification field pair.')
                    found.append({'role': role, 'section': number, 'record_start': at,
                                  'record_hex': data[at:end].hex(), 'source_label': labels[role],
                                  'type_server_index': type_index, 'target_symbol_index': index})
                at = end
        cursor = (last + 3) & ~3
    if len(found) != 1:
        raise ValueError('Expected one exact CodeView notification description.')
    return found[0]


def bind_config(entry, provider, helpers, objcopy, output):
    inputs = [entry, provider, *helpers]
    generated = [output, output.with_suffix('.abi.obj'), output.with_suffix('.binding.json'),
                 output.with_name('module.binding.json')]
    generated += [output.parent / 'seh' / (role + '.obj') for role in CONFIG_HELPERS]
    protect_witnesses(inputs, generated)
    original = {path: path.read_bytes() for path in inputs}
    if len(helpers) != len(CONFIG_HELPERS) or len(set(path.resolve() for path in inputs)) != len(CONFIG_HELPERS) + 2:
        raise ValueError('Supply the distinct entry, providers, and every Config helper object.')
    owners = {}
    for role, name in CONFIG_HELPERS.items():
        matches = []
        for path in helpers:
            sections, symbols = coff(original[path])
            for symbol in symbols.values():
                if symbol[0] == name and symbol[2] > 0 and symbol[3:5] == (32, 2):
                    matches.append(path)
        if len(matches) != 1:
            raise ValueError(f'Expected one real Config helper definition: {role}')
        owners[role] = matches[0]
    if len(set(owners.values())) != len(CONFIG_HELPERS):
        raise ValueError('Each Config helper must use its own actual compiler object.')
    provider_sections, provider_symbols = coff(original[provider])
    if any(s[0] == CONFIG_ENTRY and s[2] > 0 for s in provider_symbols.values()):
        raise ValueError('The ordinary Config providers must not also define the entry.')
    bind(entry, objcopy, output, module='config')
    objects = [('entry', output.read_bytes()), ('providers', original[provider])]
    records = []
    for role, path in owners.items():
        target = output.parent / 'seh' / (role + '.obj')
        if path.resolve().is_relative_to((ROOT / 'NR_stock').resolve()) or path.resolve() == target.resolve():
            raise ValueError('Keep original files and compiler witnesses unchanged.')
        target.parent.mkdir(parents=True, exist_ok=True)
        if role == 'notify':
            _, notify_syms = coff(original[path])
            if any(s[0] == MAIN_NLG for s in notify_syms.values()):
                raw = rename_object(path, objcopy, target, {MAIN_NLG: CONFIG_NLG})
            else:
                raw = original[path]
                target.write_bytes(raw)
        else:
            raw = original[path]
            target.write_bytes(raw)
        if target.read_bytes() != raw:
            raise ValueError('The isolated Config helper output changed.')
        objects.append((role, raw))
        records.append({'role': role, 'source': str(path.resolve()), 'output': str(target.resolve()),
                        'source_sha256': hashlib.sha256(original[path]).hexdigest(),
                        'output_sha256': hashlib.sha256(raw).hexdigest(),
                        'actual_strong_symbol': CONFIG_HELPERS[role]})
    definitions, runtime, descriptions = [], [], {}
    for role, raw in objects:
        sections, symbols = coff(raw)
        if any('crt_seh_notification_0075cf10' in s[0] for s in symbols.values()):
            raise ValueError('A typed Main notification binding remains in the Config module.')
        for index, symbol in symbols.items():
            if symbol[0] == CONFIG_NLG and symbol[2] > 0:
                size, flags, payload, relocations = sections[symbol[2] - 1]
                if (role != 'entry' or symbol[1] != 0 or symbol[3:5] != (0, 2) or
                        size != 16 or payload != bytes.fromhex('20059319000000000000000000000000') or
                        relocations or flags & 0x20 or flags & 0x80000040 != 0x80000040 or (flags >> 20) & 15 < 3):
                    raise ValueError('Expected the sole real initialized, aligned Config notification record.')
                definitions.append({'role': role, 'symbol': symbol})
        for number, section in enumerate(sections, 1):
            for offset, index, kind in section[3]:
                if symbols[index][0] != CONFIG_NLG:
                    continue
                if section[1] & 0x20:
                    if (role != 'notify' or kind != 6 or offset != 3 or
                            section[2] != bytes.fromhex('5351bb000000008b4d08894b08894304896b0c595bc20400') or
                            symbols[index][1:5] != (0, 0, 0, 2)):
                        raise ValueError('Expected only the real bounded Config notification stores.')
                    runtime.append({'role': role, 'section': number, 'offset': offset, 'kind': kind})
                else:
                    item = config_debug_description(role, raw, number, section, offset, kind, index, symbols)
                    descriptions[(role, number, item['record_start'])] = item
    if runtime and (len(definitions) != 1 or len(runtime) != 1 or (descriptions and {k[0] for k in descriptions} != {'entry', 'notify'}) or len(descriptions) not in (0, 2)):
        raise ValueError('Config notification ownership or exact runtime/debug references changed.')
    if any(path.read_bytes() != raw for path, raw in original.items()):
        raise ValueError('A Config compiler witness changed while binding.')
    manifest = {'module': 'config', 'entry': str(entry.resolve()), 'providers': str(provider.resolve()),
                'provider_sha256': hashlib.sha256(original[provider]).hexdigest(), 'helpers': records,
                'notification_definitions': definitions, 'notification_runtime_references': runtime,
                'notification_debug_descriptions': list(descriptions.values()),
                'same_compiled_section_bytes': True, 'scope_view_published': False,
                'scope': 'Config-only object bindings. No Main data, shim, new instructions, final PE, or Windows exception-delivery proof.'}
    output.with_name('module.binding.json').write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')


def bind(source, objcopy, output, module='main'):
    entry_name, bindings, native_entry, native_handler, native_scope = ENTRY_BINDINGS[module]
    scope_name = '__sehtable$' + entry_name
    generated = [output, output.with_suffix('.abi.obj'), output.with_suffix('.binding.json')]
    if module == 'main':
        generated += [output.with_suffix('.scope.json'), output.with_suffix(output.suffix + '.views.json')]
    protect_witnesses([source], generated)
    source = source.resolve(strict=True)
    output = output.resolve()
    if source.is_relative_to((ROOT / 'NR_stock').resolve()) or source == output:
        raise ValueError('Keep original files and the compiler witness unchanged.')
    if not any(output.is_relative_to((ROOT / folder).resolve()) for folder in ('.local', 'build')):
        raise ValueError('Write generated objects under .local or build.')
    original = source.read_bytes()
    sections, symbols = coff(original)
    selected = lambda name: [symbol for symbol in symbols.values() if symbol[0] == name]
    entry, = selected(entry_name)
    if entry[2] <= 0 or entry[1] or entry[3] != 32 or entry[4] != 2:
        raise ValueError(f'Missing canonical {module} entry definition.')
    if not selected(scope_name):
        # Portable non-SEH entry: rename any present import bindings (e.g. GetVersion) and pass through.
        present_bindings = {k: v for k, v in bindings.items() if selected(k)}
        if present_bindings:
            bound = rename_object(source, objcopy, output, present_bindings)
        else:
            output.parent.mkdir(parents=True, exist_ok=True)
            output.write_bytes(original)
            bound = original
        manifest = {'module': module, 'source': str(source), 'source_sha256': hashlib.sha256(original).hexdigest(),
                    'output_sha256': hashlib.sha256(bound).hexdigest(),
                    'native_entry': native_entry, 'bindings': present_bindings,
                    'same_compiled_section_bytes': True, 'scope_view_published': False,
                    'scope': 'Portable non-SEH entry object.'}
        output.with_suffix('.binding.json').write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')
        return
    scope, = selected(scope_name)
    code = sections[entry[2] - 1][2]
    # Native notification reads through this exact passed frame geometry.
    if code[:6] != bytes.fromhex('558bec6aff68') or code[10:11] != b'\x68' or code[15:29] != bytes.fromhex('64a1000000005064892500000000'):
        raise ValueError(f'The {module} entry does not retain the native SEH3 frame ABI.')
    frame_bindings = {offset: (symbols[target][0], kind) for offset, target, kind in sections[entry[2] - 1][3]}
    if frame_bindings.get(6) != (scope_name, 6) or frame_bindings.get(11) != ('__except_handler3', 6):
        raise ValueError('The registered frame must use its real scope and native dispatcher binding.')
    if scope[1] or scope[2] <= 0 or scope[3:] != (0, 3, 0):
        raise ValueError('Expected the local compiler-owned SEH3 scope symbol.')
    size, flags, payload, relocations = sections[scope[2] - 1]
    if size != 12 or flags & (0x20 | 0x80000000) or payload[:4] != b'\xff' * 4:
        raise ValueError('Expected one readonly native-shaped SEH3 scope record.')
    if sorted((offset, kind) for offset, _, kind in relocations) != [(4, 6), (8, 6)]:
        raise ValueError('The scope must bind its actual filter and handler.')
    for offset, target, _ in relocations:
        symbol = symbols[target]
        addend, = struct.unpack_from('<I', payload, offset)
        if symbol[2] <= 0 or not sections[symbol[2] - 1][1] & 0x20 or symbol[1] + addend >= sections[symbol[2] - 1][0]:
            raise ValueError('Invalid compiled filter or handler target.')
    for name in bindings:
        symbol, = selected(name)
        kind = 32 if name == '__except_handler3' else 0
        if symbol[1:5] != (0, 0, kind, 2):
            raise ValueError(f'Expected an undefined compiler/import binding: {name}')
    if selected('__except_handler4') or selected(SCOPE_VIEW):
        raise ValueError('Do not substitute SEH4 or duplicate the scope backing.')
    intermediate = output.with_suffix('.abi.obj')
    bound = rename_object(source, objcopy, intermediate, bindings)
    if module == 'main':
        recipe = {
            'source_sha256': hashlib.sha256(bound).hexdigest(),
            'owners': [{'name': SCOPE, 'bytes': 12, 'symbol_storage': 3}],
            'views': [{'name': SCOPE_VIEW, 'owner': SCOPE, 'offset': 0, 'bytes': 12, 'native_address': 0x6ffa78}],
        }
        recipe_path = output.with_suffix('.scope.json')
        recipe_path.write_text(json.dumps(recipe, indent=2) + '\n', encoding='utf-8')
        publisher = runpy.run_path(str(ROOT / 'tools/publish-coff-views.py'))['publish_views']
        publisher(intermediate, recipe_path, output)
    else:
        output.write_bytes(bound)
    manifest = {'module': module, 'source': str(source), 'source_sha256': hashlib.sha256(original).hexdigest(),
                'output_sha256': hashlib.sha256(output.read_bytes()).hexdigest(),
                'native_entry': native_entry, 'native_dispatcher': native_handler, 'native_scope': native_scope,
                'bindings': bindings, 'scope_bytes': 12, 'same_compiled_section_bytes': True,
                'scope_view_published': module == 'main',
                'scope': 'Native SEH3 frame and compiler-owned scope. No wrapper, extra storage, default dispatcher fallback, target execution, or final PE qualification.'}
    output.with_suffix('.binding.json').write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, required=True)
    parser.add_argument('--objcopy', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--module', choices=ENTRY_BINDINGS, default='main')
    parser.add_argument('--helper-objects', nargs=len(CONFIG_HELPERS), type=Path)
    parser.add_argument('--provider-object', type=Path)
    args = parser.parse_args()
    try:
        if args.module == 'config':
            if not args.helper_objects or not args.provider_object:
                raise ValueError('Config needs its ordinary provider object and every helper object.')
            bind_config(args.object, args.provider_object, args.helper_objects, args.objcopy, args.output)
        else:
            if args.helper_objects or args.provider_object:
                raise ValueError('Config helper arguments require the Config entry.')
            bind(args.object, args.objcopy, args.output, args.module)
    except (OSError, ValueError, KeyError, struct.error, subprocess.CalledProcessError) as error:
        parser.exit(1, f'{error}\n')
    print(f'Bound the {args.module} entry to its native SEH3 helpers. No component code ran.')


if __name__ == '__main__':
    main()
