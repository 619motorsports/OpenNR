#!/usr/bin/env python3
"""Generate portable ELF (x86_64) and Mach-O (arm64) data-view assembly and headers.

Reads any OpenNR2003 COFF data-view or static-view JSON manifest
(tools/*-data-views.json, tools/*-static-views.json) and translates every
MSVC-mangled C++ data symbol and i386 cdecl extern "C" symbol into exact
Itanium C++ ABI / Unix C symbols with zero COFF or PE dependencies.
"""
from pathlib import Path
import argparse
import hashlib
import json
import math
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
IDENT_RE = re.compile(r'^[A-Za-z_][A-Za-z0-9_]*$')

# Extra Main zero-state view appended by tools/make-main-data.py (line 1236).
MAIN_EXTRA_VIEWS = (
    ('?server_model_interfaces_00c12030@core@nr2003@@3PAEA', 0x00C12030),
)

# Zero-filled owner windows for Schema B (zero_start / zero_bytes) manifests.
# Each entry: (owner_symbol, base_address, size_or_None_for_manifest, alignment)
ZERO_MODULE_WINDOWS = {
    'main': (
        ('?main_zero_prefix_00760b30@core@nr2003@@3PAEA', 0x00760B30, 0x4D0, 4),
        ('?main_zero_state_00761000@core@nr2003@@3PAEA', 0x00761000, None, 4096),
    ),
    'server': (
        ('?server_zero_prefix_0075fba0@server@nr2003@@3PAEA', 0x0075FBA0, 0x460, 4),
        ('?server_zero_state_00760000@server@nr2003@@3PAEA', 0x00760000, None, 4096),
    ),
    'config': (
        ('?config_runtime_zero_00436618@config@menus@nr2003@@3PAEA', 0x00436618, 0x674, 4),
        ('?config_indices_zero_00436d98@config@menus@nr2003@@3PAEA', 0x00436D98, 0x268, 4),
        ('?config_zero_state_00437000@config@menus@nr2003@@3PAEA', 0x00437000, None, 4096),
    ),
}


def translate_symbol(raw_name):
    """Translate a Win32 i386 COFF data symbol to ELF and Mach-O Itanium/C symbols.

    Returns a dict:
        raw: original COFF symbol string
        is_cpp: True for MSVC C++ mangled data symbols, False for extern "C"
        parts: list of C++ namespace/identifier parts (or [c_name] for extern "C")
        elf: exact ELF symbol name (x86_64-linux-gnu)
        macho: exact Mach-O symbol name (arm64-apple-darwin, leading underscore)
    """
    if not raw_name or '\0' in raw_name:
        raise ValueError(f'Invalid empty or NUL symbol name: {raw_name!r}')

    if raw_name.startswith('?'):
        if '@@3' not in raw_name:
            raise ValueError(f'Unsupported MSVC symbol (expected @@3 data variable): {raw_name}')
        lhs, _ = raw_name[1:].split('@@3', 1)
        raw_parts = lhs.split('@')
        parts = list(reversed(raw_parts))
        for part in parts:
            if not IDENT_RE.match(part):
                raise ValueError(f'Unsupported MSVC identifier component {part!r} in {raw_name}')
        if len(parts) == 1:
            elf_name = parts[0]
        else:
            encoded = ''.join(f'{len(part)}{part}' for part in parts)
            elf_name = f'_ZN{encoded}E'
        return {
            'raw': raw_name,
            'is_cpp': True,
            'parts': parts,
            'elf': elf_name,
            'macho': '_' + elf_name,
        }

    # Win32 i386 cdecl extern "C" symbols carry a single leading underscore.
    if not raw_name.startswith('_'):
        raise ValueError(f'Expected leading underscore on i386 C symbol: {raw_name}')
    c_name = raw_name[1:]
    if not IDENT_RE.match(c_name):
        raise ValueError(f'Unsupported C identifier {c_name!r} from {raw_name}')
    return {
        'raw': raw_name,
        'is_cpp': False,
        'parts': [c_name],
        'elf': c_name,
        'macho': '_' + c_name,
    }


def infer_module(manifest_path, data):
    """Infer zero-module name ('main', 'server', 'config') from manifest metadata or filename."""
    stem = manifest_path.name.lower()
    if stem.startswith('main-'):
        return 'main'
    if stem.startswith('server-'):
        return 'server'
    if stem.startswith('config-'):
        return 'config'
    owner_sym = data.get('owner_symbol', '')
    if 'config_zero_state' in owner_sym:
        return 'config'
    if 'server_zero_state' in owner_sym:
        return 'server'
    if 'main_zero_state' in owner_sym:
        return 'main'
    raise ValueError(f'Cannot infer zero-module for {manifest_path}; pass --module explicitly.')


def load_manifest(manifest_path, module=None, include_main_extra=True):
    """Load either Schema A (owners/views) or Schema B (zero_start/zero_bytes) manifest.

    Returns (schema, owners_list, views_list):
        owners_list: [{'sym': translated, 'bytes': int, 'align': int, 'section_tag': str}]
        views_list:  [{'sym': translated, 'owner': translated, 'offset': int, 'bytes': int}]
    """
    data = json.loads(manifest_path.read_text(encoding='utf-8'))

    if 'owners' in data:
        owners = []
        owner_map = {}
        for row in data['owners']:
            raw = row['name']
            size = row['bytes']
            if type(size) is not int or size <= 0:
                raise ValueError(f'Invalid owner byte size for {raw}: {size}')
            if raw in owner_map:
                raise ValueError(f'Duplicate owner in {manifest_path}: {raw}')
            sym = translate_symbol(raw)
            align = 16 if size >= 16 else 4
            entry = {
                'sym': sym,
                'bytes': size,
                'align': align,
                'section_tag': sym['elf'],
            }
            owners.append(entry)
            owner_map[raw] = entry

        views = []
        seen_views = set()
        for row in data['views']:
            raw = row['name']
            owner_raw = row['owner']
            offset = row['offset']
            size = row.get('bytes', 0)
            if raw in seen_views:
                raise ValueError(f'Duplicate view in {manifest_path}: {raw}')
            if owner_raw not in owner_map:
                raise ValueError(f'Unknown owner {owner_raw} for view {raw}')
            owner = owner_map[owner_raw]
            if type(offset) is not int or type(size) is not int or offset < 0 or size < 0 or offset + size > owner['bytes']:
                raise ValueError(f'View {raw} out of bounds for owner {owner_raw} ({offset}+{size} > {owner["bytes"]})')
            seen_views.add(raw)
            views.append({
                'sym': translate_symbol(raw),
                'owner': owner['sym'],
                'offset': offset,
                'bytes': size,
            })
        return 'static', owners, views

    if 'zero_start' in data and 'zero_bytes' in data:
        mod = module or infer_module(manifest_path, data)
        if mod not in ZERO_MODULE_WINDOWS:
            raise ValueError(f'Unknown zero-module {mod!r}')
        zero_start = data['zero_start']
        zero_bytes = data['zero_bytes']

        windows = []
        owners = []
        for raw_owner, base_addr, win_size, align in ZERO_MODULE_WINDOWS[mod]:
            if win_size is None:
                if base_addr != zero_start:
                    raise ValueError(f'Manifest zero_start 0x{zero_start:x} != expected 0x{base_addr:x}')
                win_size = zero_bytes
                if 'owner_symbol' in data and data['owner_symbol'] != raw_owner:
                    raw_owner = data['owner_symbol']
            sym = translate_symbol(raw_owner)
            entry = {
                'sym': sym,
                'bytes': win_size,
                'align': align,
                'section_tag': sym['elf'],
            }
            owners.append(entry)
            windows.append((base_addr, base_addr + win_size, entry))

        raw_views = list(data['views'])
        if mod == 'main' and include_main_extra:
            existing = {row['name'] for row in raw_views}
            for extra_name, extra_addr in MAIN_EXTRA_VIEWS:
                if extra_name not in existing:
                    raw_views.append({'name': extra_name, 'native_address': extra_addr})

        views = []
        seen_views = set()
        for row in raw_views:
            raw = row['name']
            addr = row['native_address']
            if raw in seen_views:
                raise ValueError(f'Duplicate view in {manifest_path}: {raw}')
            if type(addr) is not int:
                raise ValueError(f'Invalid native_address for {raw}: {addr!r}')
            matched = None
            for lo, hi, owner in windows:
                if lo <= addr < hi:
                    matched = (owner, addr - lo)
                    break
            if matched is None:
                raise ValueError(f'Address 0x{addr:x} for {raw} outside all {mod} zero windows')
            seen_views.add(raw)
            views.append({
                'sym': translate_symbol(raw),
                'owner': matched[0]['sym'],
                'offset': matched[1],
                'bytes': 0,
            })
        return 'zero', owners, views

    raise ValueError(f'Unrecognized manifest schema in {manifest_path}')


def emit_portable_asm(manifest_path, schema, owners, views):
    """Emit a single preprocessed .S assembly file supporting ELF x86_64 and Mach-O arm64."""
    lines = [
        f'/* Auto-generated by tools/make-portable-data-views.py from {manifest_path.name} */',
        f'/* Schema: {schema}, owners: {len(owners)}, views: {len(views)} */',
        '/* Supports Linux ELF (x86_64/arm64) and macOS Mach-O (arm64/x86_64). */',
        '',
        '#if defined(__APPLE__)',
        '',
        '/* Mach-O backing storage (__DATA,__bss) */',
        '.section __DATA,__bss',
    ]
    for owner in owners:
        p2 = int(math.log2(owner['align']))
        sym = owner['sym']['macho']
        lines.extend([
            f'.p2align {p2}',
            f'.globl {sym}',
            f'{sym}:',
            f'.space {owner["bytes"]}',
        ])
    lines.extend([
        '',
        '/* Mach-O data-view aliases */',
    ])
    for view in views:
        vsym = view['sym']['macho']
        osym = view['owner']['macho']
        off = view['offset']
        lines.extend([
            f'.globl {vsym}',
            f'{vsym} = {osym} + {off}',
        ])

    lines.extend([
        '',
        '#else /* ELF */',
        '',
        '/* ELF backing storage (.bss.*) */',
    ])
    for owner in owners:
        sym = owner['sym']['elf']
        size = owner['bytes']
        lines.extend([
            f'.section .bss.{owner["section_tag"]},"aw",@nobits',
            f'.balign {owner["align"]}',
            f'.globl {sym}',
            f'.type {sym}, @object',
            f'.size {sym}, {size}',
            f'{sym}:',
            f'.zero {size}',
        ])
    lines.extend([
        '',
        '/* ELF data-view aliases */',
    ])
    for view in views:
        vsym = view['sym']['elf']
        osym = view['owner']['elf']
        off = view['offset']
        lines.append(f'.globl {vsym}')
        lines.append(f'.type {vsym}, @object')
        if view['bytes'] > 0:
            lines.append(f'.size {vsym}, {view["bytes"]}')
        lines.append(f'.set {vsym}, {osym} + {off}')

    lines.extend([
        '',
        '.section .note.GNU-stack,"",@progbits',
        '#endif',
        '',
    ])
    return '\n'.join(lines)


def emit_asm_inc(manifest_path, schema, owners, views):
    """Emit a C++ header of top-level __asm__ directives to #include inside an owner TU."""
    lines = [
        f'// Auto-generated by tools/make-portable-data-views.py from {manifest_path.name}',
        f'// Schema: {schema}, owners: {len(owners)}, views: {len(views)}',
        '// Include at the end of the translation unit that defines the backing owners.',
        '#pragma once',
        '',
        '#if defined(__APPLE__)',
    ]
    for view in views:
        vsym = view['sym']['macho']
        osym = view['owner']['macho']
        off = view['offset']
        lines.append(f'__asm__(".globl {vsym}\\n{vsym} = {osym} + {off}\\n");')
    lines.append('#else')
    for view in views:
        vsym = view['sym']['elf']
        osym = view['owner']['elf']
        off = view['offset']
        size_line = f'.size {vsym}, {view["bytes"]}\\n' if view['bytes'] > 0 else ''
        lines.append(f'__asm__(".globl {vsym}\\n.type {vsym}, @object\\n{size_line}.set {vsym}, {osym} + {off}\\n");')
    lines.extend([
        '#endif',
        '',
    ])
    return '\n'.join(lines)


def emit_verify_cpp(manifest_path, views):
    """Emit a freestanding C++ TU referencing every view symbol by its C++ namespace/name."""
    lines = [
        f'// Auto-generated symbol-match verification TU for {manifest_path.name}',
        f'// References all {len(views)} data-view symbols using pure C++ declarations.',
        '',
    ]
    refs = []
    for view in views:
        sym = view['sym']
        if sym['is_cpp']:
            ns_parts = sym['parts'][:-1]
            ident = sym['parts'][-1]
            if ns_parts:
                ns = '::'.join(ns_parts)
                lines.append(f'namespace {ns} {{ extern unsigned char {ident}[]; }}')
                refs.append(f'&::{ns}::{ident}[0]')
            else:
                lines.append(f'extern unsigned char {ident}[];')
                refs.append(f'&::{ident}[0]')
        else:
            c_name = sym['parts'][0]
            lines.append(f'extern "C" unsigned char {c_name}[];')
            refs.append(f'&::{c_name}[0]')
    lines.extend([
        '',
        'extern "C" const void* const nr2003_verify_view_refs[] = {',
        *(f'    {ref},' for ref in refs),
        '};',
        '',
    ])
    return '\n'.join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifest', type=Path, help='Path to tools/*-data-views.json or *-static-views.json')
    parser.add_argument('--output', '-o', type=Path, required=True, help='Output .S, .inc, or .cpp path')
    parser.add_argument('--mode', choices=('asm', 'asm-inc', 'verify-cpp'), default='asm',
                        help='Output mode: standalone portable .S (asm), C++ #include aliases (asm-inc), or C++ test TU (verify-cpp)')
    parser.add_argument('--module', choices=('main', 'server', 'config'), default=None,
                        help='Optional explicit module name for zero-data manifests')
    parser.add_argument('--no-main-extra', action='store_true',
                        help='Do not append MAIN_EXTRA_VIEWS when processing main-data-views.json')
    parser.add_argument('--summary-json', type=Path, default=None,
                        help='Optional path to write a JSON summary of translated symbols')
    args = parser.parse_args()

    manifest_path = args.manifest.resolve(strict=True)
    output_path = args.output.resolve()
    if output_path.is_relative_to((ROOT / 'NR_stock').resolve()):
        parser.exit(1, 'Refusing to write inside NR_stock.\n')

    try:
        schema, owners, views = load_manifest(
            manifest_path,
            module=args.module,
            include_main_extra=not args.no_main_extra,
        )
    except (OSError, ValueError, KeyError, json.JSONDecodeError) as exc:
        parser.exit(1, f'{exc}\n')

    if args.mode == 'asm':
        content = emit_portable_asm(manifest_path, schema, owners, views)
    elif args.mode == 'asm-inc':
        content = emit_asm_inc(manifest_path, schema, owners, views)
    else:
        content = emit_verify_cpp(manifest_path, views)

    output_path.parent.mkdir(parents=True, exist_ok=True)
    output_path.write_text(content, encoding='utf-8', newline='\n')

    if args.summary_json is not None:
        summary = {
            'manifest': str(manifest_path),
            'manifest_sha256': hashlib.sha256(manifest_path.read_bytes()).hexdigest(),
            'schema': schema,
            'mode': args.mode,
            'owner_count': len(owners),
            'view_count': len(views),
            'output': str(output_path),
        }
        args.summary_json.parent.mkdir(parents=True, exist_ok=True)
        args.summary_json.write_text(json.dumps(summary, indent=2) + '\n', encoding='utf-8')

    print(f'Generated {args.mode} for {manifest_path.name}: {len(owners)} owners, {len(views)} views -> {output_path}')


if __name__ == '__main__':
    main()
