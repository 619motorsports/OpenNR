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
import struct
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
        rts_init = _load_rts_static_initializers() if manifest_path.name == 'rts-data-views.json' else None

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
            if rts_init is not None:
                if raw == '_rts_image_prefix':
                    entry['init_bytes'] = rts_init['prefix_bytes']
                    entry['readonly'] = False
                elif sym['elf'] in rts_init['texts']:
                    entry['init_bytes'] = rts_init['texts'][sym['elf']]
                    entry['readonly'] = True
            owners.append(entry)
            owner_map[raw] = entry

        rts_iso_bss = rts_init['iso_bss'] if rts_init is not None else {}
        rts_iso_items = rts_init['iso_items'] if rts_init is not None else {}
        rts_iso_aliases = rts_init['iso_aliases'] if rts_init is not None else {}
        if rts_init is not None:
            for extra_owner in rts_init['extra_owners']:
                owners.append(extra_owner)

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
            if raw in rts_iso_items:
                iso_spec = rts_iso_items[raw]
                sym = translate_symbol(raw)
                owners.append({
                    'sym': sym,
                    'bytes': iso_spec['bytes'],
                    'align': iso_spec.get('align', 8),
                    'section_tag': sym['elf'],
                    'init_items': iso_spec['items'],
                    'readonly': False,
                })
                continue
            if raw in rts_iso_bss:
                iso_size, iso_align = rts_iso_bss[raw]
                sym = translate_symbol(raw)
                owners.append({
                    'sym': sym,
                    'bytes': iso_size,
                    'align': iso_align,
                    'section_tag': sym['elf'],
                })
                continue
            if raw in rts_iso_aliases:
                target_raw, target_off = rts_iso_aliases[raw]
                views.append({
                    'sym': translate_symbol(raw),
                    'owner': translate_symbol(target_raw),
                    'offset': target_off,
                    'bytes': 8,
                })
                continue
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

        # CRT-internal pointer / pointer-array globals in Main that are only accessed by C++
        # symbol name, whose 32-bit offsets are 4 bytes apart from adjacent globals (or whose
        # LP64 array size exceeds the 32-bit slot). Give them dedicated LP64 .bss storage.
        MAIN_LP64_ISOLATED_VIEWS = {
            '?crt_heap_handle_00faeb68@core@nr2003@@3PAXA': (8, 8),
            '?crt_descriptor_blocks_00faeb80@core@nr2003@@3PAPAUCrtDescriptor@12@A': (64 * 8, 8),
            '?exit_next_00fafcac@core@nr2003@@3PAP6AXXZA': (8, 8),
            '?exit_functions_00fafcb0@core@nr2003@@3PAP6AXXZA': (8, 8),
            '?crt_command_line_00fafcb4@core@nr2003@@3PADA': (8, 8),
            '?crt_environment_vector_00f9f21c@core@nr2003@@3PAPADA': (8, 8),
            '?crt_banner_callback_00f9f4cc@core@nr2003@@3P6AXXZA': (8, 8),
            '?crt_new_handler_00f9f4d8@core@nr2003@@3R6AHI@ZA': (8, 8),
            '?crt_message_box_api_00f9f55c@core@nr2003@@3P6GHXZA': (8, 8),
            '?crt_active_window_api_00f9f560@core@nr2003@@3P6GHXZA': (8, 8),
            '?crt_last_popup_api_00f9f564@core@nr2003@@3P6GHXZA': (8, 8),
            '?wave_voice_pool_00a57430@menus@nr2003@@3PAUWaveVoicePool@12@A': (8, 8),
            '?wave_voice_storage_00a57438@menus@nr2003@@3UWaveVoicePoolStorage@12@A': (0x11440, 16),
            '?audio_channels_00a68880@menus@nr2003@@3PAUAudioChannelRecord@12@A': (256 * 80, 16),
            '?audio_completed_ring_00a6bd80@menus@nr2003@@3PAUAudioReferenceRingNode@12@A': (64 * 16, 16),
            '?audio_completed_head_00a6bf80@menus@nr2003@@3PAUAudioReferenceRingNode@12@A': (8, 8),
            '?audio_completed_tail_00a6bf84@menus@nr2003@@3PAUAudioReferenceRingNode@12@A': (8, 8),
            '?audio_root_lists_00a6bf88@menus@nr2003@@3PAUAudioRootList@12@A': (3 * 32, 8),
            '?audio_registration_lists_00a6bfb8@menus@nr2003@@3PAUAudioChannelList@12@A': (3 * 32, 8),
            '?audio_root_current_00a6bfe8@menus@nr2003@@3PAUAudioRoot@12@A': (8, 8),
            '?audio_registration_ring_00a6bff0@menus@nr2003@@3PAUAudioReferenceRingNode@12@A': (64 * 16, 16),
            '?audio_registration_head_00a6c1f0@menus@nr2003@@3PAUAudioReferenceRingNode@12@A': (8, 8),
            '?audio_registration_tail_00a6c1f4@menus@nr2003@@3PAUAudioReferenceRingNode@12@A': (8, 8),
            '?audio_backend_00a6c244@menus@nr2003@@3PAUAudioBackend@12@A': (8, 8),
            '?compressed_wave_storage_00ac6af8@menus@nr2003@@3UCompressedWavePoolStorage@12@A': (0x6000, 16),
            '?compressed_wave_pool_00acc8ac@menus@nr2003@@3PAUCompressedWavePool@12@A': (8, 8),
            '?audio_root_pool_00acc8b0@menus@nr2003@@3PAUAudioRootPool@12@A': (8, 8),
            '?audio_root_storage_00acc8b8@menus@nr2003@@3UAudioRootPoolStorage@12@A': (384, 16),
            '?audio_channel_node_pool_00fa2960@menus@nr2003@@3UAudioChannelNodePool@12@A': (1600, 16),
            '?audio_channel_queue_pool_00fa2c80@menus@nr2003@@3UAudioChannelQueuePool@12@A': (24704, 16),
            '?audio_root_node_pool_00fa5cc0@menus@nr2003@@3UAudioRootNodePool@12@A': (256, 16),
            '?audio_registration_node_pool_00fa5d40@menus@nr2003@@3UAudioRegistrationNodePool@12@A': (24640, 16),
            '?backend_two_storage_00acc98c@menus@nr2003@@3UBackendTwoPoolStorage@12@A': (64, 8),
            '?backend_two_sound_00acc9a8@menus@nr2003@@3PAUIDirectSound@@A': (8, 8),
            '?backend_two_primary_00acc9ac@menus@nr2003@@3PAUIDirectSoundBuffer@@A': (8, 8),
            '?backend_two_listener_00acc9b0@menus@nr2003@@3PAUIDirectSound3DListener@@A': (8, 8),
            '?backend_two_current_00acc9b4@menus@nr2003@@3PAUAudioBackend@12@A': (8, 8),
            '?backend_three_storage_00acc9bc@menus@nr2003@@3UBackendTwoPoolStorage@12@A': (64, 8),
            '?backend_three_sound_00acc9d8@menus@nr2003@@3PAUIDirectSound@@A': (8, 8),
            '?backend_three_primary_00acc9dc@menus@nr2003@@3PAUIDirectSoundBuffer@@A': (8, 8),
            '?backend_three_listener_00acc9e0@menus@nr2003@@3PAUIDirectSound3DListener@@A': (8, 8),
            '?backend_three_current_00acc9e4@menus@nr2003@@3PAUAudioBackend@12@A': (8, 8),
            '?backend_one_storage_00acc9ec@menus@nr2003@@3UBackendTwoPoolStorage@12@A': (64, 8),
            '?backend_one_sound_00acca08@menus@nr2003@@3PAUIDirectSound@@A': (8, 8),
            '?backend_one_primary_00acca0c@menus@nr2003@@3PAUIDirectSoundBuffer@@A': (8, 8),
            '?backend_one_listener_00acca10@menus@nr2003@@3PAUIDirectSound3DListener@@A': (8, 8),
            '?backend_one_current_00acca14@menus@nr2003@@3PAUAudioBackend@12@A': (8, 8),
        }
        SERVER_LP64_ISOLATED_VIEWS = {
            '?wave_voice_pool_00a564a0@server@nr2003@@3PAUWaveVoicePool@menus@2@A': (8, 8),
            '?wave_voice_storage_00a564a8@server@nr2003@@3UWaveVoicePoolStorage@menus@2@A': (0x11440, 16),
            '?audio_channels_00a678f0@server@nr2003@@3PAUAudioChannelRecord@menus@2@A': (256 * 80, 16),
            '?audio_completed_ring_00a6adf0@server@nr2003@@3PAUAudioReferenceRingNode@menus@2@A': (64 * 16, 16),
            '?audio_completed_head_00a6aff0@server@nr2003@@3PAUAudioReferenceRingNode@menus@2@A': (8, 8),
            '?audio_completed_tail_00a6aff4@server@nr2003@@3PAUAudioReferenceRingNode@menus@2@A': (8, 8),
            '?audio_root_lists_00a6aff8@server@nr2003@@3PAUAudioRootList@menus@2@A': (3 * 32, 8),
            '?audio_registration_lists_00a6b028@server@nr2003@@3PAUAudioChannelList@menus@2@A': (3 * 32, 8),
            '?audio_root_current_00a6b058@server@nr2003@@3PAUAudioRoot@menus@2@A': (8, 8),
            '?audio_registration_ring_00a6b060@server@nr2003@@3PAUAudioReferenceRingNode@menus@2@A': (64 * 16, 16),
            '?audio_registration_head_00a6b260@server@nr2003@@3PAUAudioReferenceRingNode@menus@2@A': (8, 8),
            '?audio_registration_tail_00a6b264@server@nr2003@@3PAUAudioReferenceRingNode@menus@2@A': (8, 8),
            '?compressed_wave_storage_00ac5b68@server@nr2003@@3UCompressedWavePoolStorage@menus@2@A': (0x6000, 16),
            '?compressed_wave_pool_00acb91c@server@nr2003@@3PAUCompressedWavePool@menus@2@A': (8, 8),
            '?audio_channel_node_pool_00fa19c0@server@nr2003@@3UAudioChannelNodePool@menus@2@A': (1600, 16),
            '?audio_channel_queue_pool_00fa1ce0@server@nr2003@@3UAudioChannelQueuePool@menus@2@A': (24704, 16),
            '?audio_root_node_pool_00fa4d20@server@nr2003@@3UAudioRootNodePool@menus@2@A': (256, 16),
            '?audio_registration_node_pool_00fa4da0@server@nr2003@@3UAudioRegistrationNodePool@menus@2@A': (24640, 16),
        }

        views = []
        seen_views = set()
        for row in raw_views:
            raw = row['name']
            addr = row['native_address']
            if raw in seen_views:
                raise ValueError(f'Duplicate view in {manifest_path}: {raw}')
            if type(addr) is not int:
                raise ValueError(f'Invalid native_address for {raw}: {addr!r}')
            iso_table = MAIN_LP64_ISOLATED_VIEWS if mod == 'main' else (
                SERVER_LP64_ISOLATED_VIEWS if mod == 'server' else None
            )
            if iso_table and raw in iso_table:
                iso_size, iso_align = iso_table[raw]
                sym = translate_symbol(raw)
                seen_views.add(raw)
                owners.append({
                    'sym': sym,
                    'bytes': iso_size,
                    'align': iso_align,
                    'section_tag': sym['elf'],
                })
                continue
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


def _decode_c_string_literal(raw):
    """Decode a C/C++ narrow or UTF-16 string literal body (without outer quotes) into codepoints."""
    out = []
    i = 0
    n = len(raw)
    simple = {
        'n': 0x0A, 'r': 0x0D, 't': 0x09, 'v': 0x0B, 'b': 0x08,
        'f': 0x0C, 'a': 0x07, '\\': 0x5C, '"': 0x22, "'": 0x27, '?': 0x3F,
    }
    while i < n:
        ch = raw[i]
        if ch != '\\':
            out.append(ord(ch))
            i += 1
            continue
        i += 1
        if i >= n:
            raise ValueError(f'Dangling backslash in string literal: {raw!r}')
        esc = raw[i]
        if esc in simple:
            out.append(simple[esc])
            i += 1
        elif esc == 'x':
            i += 1
            hex_digits = []
            while i < n and raw[i] in '0123456789abcdefABCDEF' and len(hex_digits) < 2:
                hex_digits.append(raw[i])
                i += 1
            if not hex_digits:
                raise ValueError(f'Invalid \\x escape in {raw!r}')
            out.append(int(''.join(hex_digits), 16))
        elif '0' <= esc <= '7':
            oct_digits = []
            while i < n and '0' <= raw[i] <= '7' and len(oct_digits) < 3:
                oct_digits.append(raw[i])
                i += 1
            out.append(int(''.join(oct_digits), 8))
        else:
            raise ValueError(f'Unsupported escape \\{esc} in {raw!r}')
    return out


def _translate_rts_binding(msvc_name):
    """Translate an MSVC mangled RTS function binding to its exact ELF Itanium symbol."""
    if not msvc_name.startswith('?') or '@@' not in msvc_name:
        raise ValueError(f'Unsupported RTS binding: {msvc_name}')
    lhs, rhs = msvc_name[1:].split('@@', 1)
    parts = list(reversed(lhs.split('@')))
    encoded = ''.join(f'{len(p)}{p}' for p in parts)
    prefix = f'_ZN{encoded}E'
    # Exact parameter signatures observed in src/runtime/rts_image_data_static.cpp
    sig_map = {
        'YAXXZ': 'v',
        'YAHXZ': 'v',
        'YAEXZ': 'v',
        'YAXZZ': 'z',
        'YAXH@Z': 'i',
        'YAXP6AXPAHPAI@ZPAPAX1@Z': 'PFvPiPjEPPvS2_',
    }
    if rhs not in sig_map:
        raise ValueError(f'Unsupported RTS function signature {rhs!r} in {msvc_name}')
    return prefix + sig_map[rhs]


def _load_rts_static_initializers():
    """Parse initialized data bytes, string literals, and pointer tables from rts_image_data_static.cpp."""
    src_path = ROOT / 'src' / 'runtime' / 'rts_image_data_static.cpp'
    text = src_path.read_text(encoding='utf-8')

    # 1. Extract all 189 rts_text_* literals.
    texts = {}
    text_re = re.compile(
        r'^extern "C" __declspec\(allocate\([^\)]+\)\) const (char|char16_t) '
        r'(rts_text_\w+)\[(\d+)\] = (u?)"(.*)";$',
        re.MULTILINE,
    )
    for kind, name, count_s, u_prefix, body in text_re.findall(text):
        count = int(count_s)
        cps = _decode_c_string_literal(body)
        if kind == 'char':
            buf = bytearray(count)
            for idx, cp in enumerate(cps):
                buf[idx] = cp & 0xFF
            texts[name] = bytes(buf)
        else:
            buf = bytearray(count * 2)
            for idx, cp in enumerate(cps):
                struct.pack_into('<H', buf, idx * 2, cp & 0xFFFF)
            texts[name] = bytes(buf)

    # 2. Extract all 73 rts_binding_* MSVC -> ELF mappings.
    bindings = {}
    bind_re = re.compile(
        r'extern "C" const unsigned char (rts_binding_\d+)\[\] __asm__\("([^"]+)"\);'
    )
    for bname, msvc in bind_re.findall(text):
        bindings[bname] = _translate_rts_binding(msvc)

    # 3. Extract exact byte offsets of every field in RtsImagePrefix.
    offsets = {}
    for fname, off_s in re.findall(
        r'static_assert\(__builtin_offsetof\(RtsImagePrefix,\s*(\w+)\)\s*==\s*(\d+)\);',
        text,
    ):
        offsets[fname] = int(off_s)

    # 4. Populate the 20480-byte _rts_image_prefix buffer from the static initializer.
    prefix_buf = bytearray(20480)
    init_start = text.index('RtsImagePrefix rts_image_prefix = {')
    init_body = text[init_start:]

    # Parse every "// <ADDR> <field_name>" section in the initializer.
    sec_re = re.compile(r'^\s*//\s+([0-9A-Fa-f]+)\s+(\w+)\s*$', re.MULTILINE)
    matches = list(sec_re.finditer(init_body))
    runtime_msg_ptrs = {}
    for idx, m in enumerate(matches):
        addr = int(m.group(1), 16)
        fname = m.group(2)
        chunk_start = m.end()
        chunk_end = matches[idx + 1].start() if idx + 1 < len(matches) else len(init_body)
        chunk = init_body[chunk_start:chunk_end].strip()
        off = offsets.get(fname, addr - 0x1002B000)

        if fname.startswith('bytes_'):
            hex_vals = re.findall(r'0x([0-9a-fA-F]{2})', chunk)
            for i, h in enumerate(hex_vals):
                prefix_buf[off + i] = int(h, 16)
        elif fname == 'field_1002f434':
            nums = [int(x) for x in re.findall(r'-?\d+', chunk)]
            for i, v in enumerate(nums):
                struct.pack_into('<H', prefix_buf, off + i * 2, v)
        elif fname in ('field_1002fcec', 'field_1002fd20'):
            nums = [int(x) for x in re.findall(r'-?\d+', chunk)]
            for i, v in enumerate(nums):
                struct.pack_into('<i', prefix_buf, off + i * 4, v)
        elif 0x1002CE94 <= addr <= 0x1002CF1C and (addr - 0x1002CE94) % 8 == 0:
            tm = re.search(r'(rts_text_\w+)', chunk)
            if tm:
                runtime_msg_ptrs[addr] = tm.group(1)

    # 5. Build LP64-isolated initialized pointer/struct tables.
    # Static lock buffers backing rts_profile_lock_table_1002cae0 slots 1, 9, 13, 17.
    extra_owners = []
    for slot in (1, 9, 13, 17):
        ename = f'_nr_rts_static_lock_{slot}'
        extra_owners.append({
            'sym': {'raw': '_' + ename, 'is_cpp': False, 'parts': [ename], 'elf': ename, 'macho': '_' + ename},
            'bytes': 64,
            'align': 8,
            'section_tag': ename,
        })

    def quad_list(entries):
        return {'bytes': len(entries) * 8, 'align': 8, 'items': entries}

    # rts_cpp_initializers[55]: slot 0 is null, slots 1..54 are rts_binding_000..053.
    cpp_inits = [('quad_zero', 1)] + [('quad_sym', bindings[f'rts_binding_{i:03d}'], 0) for i in range(54)]
    crt_inits = [
        ('quad_zero', 1),
        ('quad_sym', bindings['rts_binding_054'], 0),
        ('quad_sym', bindings['rts_binding_055'], 0),
        ('quad_sym', bindings['rts_binding_056'], 0),
    ]
    preterm = [
        ('quad_zero', 1),
        ('quad_sym', bindings['rts_binding_057'], 0),
        ('quad_zero', 1),
    ]
    lock_table_items = []
    for slot in range(48):
        if slot in (1, 9, 13, 17):
            lock_table_items.append(('quad_sym', f'_nr_rts_static_lock_{slot}', 0))
        else:
            lock_table_items.append(('quad_zero', 1))

    # rts_iob_1002c860[20]: each RtsFile is 48 bytes on LP64.
    iob_items = [
        # [0] stdin
        ('quad_sym', 'rts_image_zero', 168832),
        ('long', 0), ('long', 0),
        ('quad_sym', 'rts_image_zero', 168832),
        ('long', 0x101), ('long', 0), ('long', 0), ('long', 0x1000),
        ('quad_zero', 1),
        # [1] stdout
        ('quad_zero', 3),
        ('long', 2), ('long', 1), ('long', 0), ('long', 0),
        ('quad_zero', 1),
        # [2] stderr
        ('quad_zero', 3),
        ('long', 2), ('long', 2), ('long', 0), ('long', 0),
        ('quad_zero', 1),
        # [3..19] unused
        ('zero', 17 * 48),
    ]

    # rts_runtime_messages_1002ce90[18]: {int32 number; pad32; const char* text;} = 16 bytes each.
    rt_msg_items = []
    for i in range(18):
        code_off = (0x1002CE90 - 0x1002B000) + i * 8
        code = struct.unpack_from('<i', prefix_buf, code_off)[0]
        ptr_sym = runtime_msg_ptrs[0x1002CE94 + i * 8]
        rt_msg_items.extend([('long', code), ('long', 0), ('quad_sym', ptr_sym, 0)])

    iso_items = {
        '?rts_cpp_initializers@physics@nr@@3PAP6AXXZA': quad_list(cpp_inits),
        '?rts_crt_initializers@physics@nr@@3PAP6AXXZA': quad_list(crt_inits),
        '?rts_preterm_1002b0f4@physics@nr@@3PAP6AXXZA': quad_list(preterm),
        '?rts_term_1002b100@physics@nr@@3PAP6AXXZA': quad_list([('quad_zero', 1)]),
        '_rts_exported_data_1002b23c': quad_list([('quad_sym', bindings['rts_binding_058'], 0)]),
        '?rts_exported_profile_ptr_1002b618@physics@nr@@3PAVProgramProfile@@A':
            quad_list([('quad_sym', 'rts_image_zero', 94176)]),
        '?rts_memory_unavailable_1002bb94@physics@nr@@3P6AEXZA':
            quad_list([('quad_sym', bindings['rts_binding_059'], 0)]),
        '?rts_memory_dispatch_enabled_1002bb98@physics@nr@@3P6AEXZA':
            quad_list([('quad_sym', bindings['rts_binding_060'], 0)]),
        '?rts_memory_direct_enabled_1002bb9c@physics@nr@@3P6AEXZA':
            quad_list([('quad_sym', bindings['rts_binding_061'], 0)]),
        '?rts_memory_dispatch_1002bba0@physics@nr@@3P6AXP6AXPAHPAI@ZPAPAX1@ZA':
            quad_list([('quad_sym', bindings['rts_binding_062'], 0)]),
        '?rts_fp_initialization@physics@nr@@3P6AXXZA':
            quad_list([('quad_sym', bindings['rts_binding_063'], 0)]),
        '?rts_error_exit_1002c600@physics@nr@@3P6AXH@ZA':
            quad_list([('quad_sym', bindings['rts_binding_065'], 0)]),
        '?rts_format_null_text_pointer_1002c610@network@nr2003@@3RBDB':
            quad_list([('quad_sym', 'rts_text_10025560', 0)]),
        '?rts_format_null_wide_pointer_1002c614@network@nr2003@@3RB_WB':
            quad_list([('quad_sym', 'rts_text_10025550', 0)]),
        '?rts_profile_character_pointer_1002c630@physics@nr@@3PAGA':
            quad_list([('quad_sym', 'rts_image_prefix', 5690)]),
        '?rts_float_dispatch@physics@nr@@3URtsFloatDispatch@12@C':
            quad_list([('quad_sym', bindings['rts_binding_066'], 0)] * 6),
        '?rts_iob_1002c860@physics@nr@@3PAURtsFile@12@A':
            {'bytes': 20 * 48, 'align': 8, 'items': iob_items},
        '?rts_profile_lock_table_1002cae0@physics@nr@@3PAPAU_RTL_CRITICAL_SECTION@@A':
            quad_list(lock_table_items),
        '?rts_runtime_messages_1002ce90@physics@nr@@3PAURtsRuntimeMessage@12@A':
            {'bytes': 18 * 16, 'align': 8, 'items': rt_msg_items},
        '_rts_profile_old_current_1002ef40':
            quad_list([('quad_sym', 'rts_image_prefix', 7968)]),
    }

    iso_aliases = {
        '_rts_exported_data_1002b618': ('?rts_exported_profile_ptr_1002b618@physics@nr@@3PAVProgramProfile@@A', 0),
    }

    iso_bss = {
        '?rts_error_callback_1003bd30@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd34@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd38@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd3c@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd40@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd44@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd48@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd4c@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd50@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd58@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd5c@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd60@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd64@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd68@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd6c@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_error_callback_1003bd70@network@nr2003@@3R6AXXZA': (8, 8),
        '?rts_directory_finder_1003bd78@physics@nr@@3PAEA': (16, 8),
        '?rts_file_log_handle_1003bdec@network@nr2003@@3RAXA': (8, 8),
        '?rts_file_failed_load_callback_1003bdf0@physics@nr@@3PAEA': (8, 8),
        '?rts_reserved_memory_profile_1003df00@physics@nr@@3URtsUnsignedProfile@12@A': (64, 8),
        '?rts_statistics_profile_1003df30@physics@nr@@3URtsBooleanProfile@12@A': (64, 8),
        '?rts_empty_pools_profile_1003ef80@physics@nr@@3URtsUnsignedProfile@12@A': (64, 8),
        '?rts_block_size_profile_1003efb0@physics@nr@@3URtsUnsignedProfile@12@A': (64, 8),
        '?rts_pool_size_profile_1003efe0@physics@nr@@3URtsUnsignedProfile@12@A': (64, 8),
        '?rts_custom_regions_1003f010@physics@nr@@3PAURtsCustomRegion@12@A': (256 * 256, 16),
        '?rts_custom_large_head_1004511c@physics@nr@@3PAIA': (8, 8),
        '?rts_deferred_profile_head_1004ce70@physics@nr@@3PAUSeriesProfileValue@core@nr2003@@A': (8, 8),
        '?rts_cached_profile_file_1004ce78@physics@nr@@3PAXA': (8, 8),
        '?rts_cached_profile_section_1004ce80@physics@nr@@3PAXA': (8, 8),
        '?rts_cached_profile_section_name_1004ce84@physics@nr@@3PBDB': (8, 8),
        '?rts_profile_defaults_head_1004ce88@physics@nr@@3RCRAXC': (8, 8),
        '?rts_runtime_handle_1004ea44@network@nr2003@@3RAXA': (8, 8),
        '?stream_source_pool_1004ea50@menus@nr2003@@3PAPAXA': (8, 8),
        '?rts_environment_block@physics@nr@@3PADA': (8, 8),
        '?rts_argv@physics@nr@@3PAPADA': (8, 8),
        '?rts_environ@physics@nr@@3PAPADA': (8, 8),
        '?rts_pgmptr@physics@nr@@3PADA': (8, 8),
        '?rts_stream_temporary_buffers_10058c08@physics@nr@@3RCRADC': (16, 8),
        '?rts_error_banner_callback_10058d48@physics@nr@@3P6AXXZA': (8, 8),
        '?rts_pnhHeap@physics@nr@@3R6AHI@ZA': (8, 8),
        '?rts_message_box_10058dc8@physics@nr@@3P6GHXZA': (8, 8),
        '?rts_active_window_10058dcc@physics@nr@@3P6GHXZA': (8, 8),
        '?rts_last_active_popup_10058dd0@physics@nr@@3P6GHXZA': (8, 8),
        '?rts_profile_small_heap_cursor_10059230@physics@nr@@3PAXA': (8, 8),
        '?rts_profile_small_heap_entries_10059240@physics@nr@@3PAXA': (8, 8),
        '?rts_profile_heap_handle_10059248@physics@nr@@3PAXA': (8, 8),
        '?rts_lowio_pages_10059260@physics@nr@@3RCRAXC': (64 * 8, 8),
        '?rts_stream_table_10059364@physics@nr@@3RCRAURtsFile@12@C': (8, 8),
        '?rts_onexit_end_1005a38c@physics@nr@@3PAP6AXXZA': (8, 8),
        '?rts_onexit_begin_1005a390@physics@nr@@3PAP6AXXZA': (8, 8),
        '?rts_acmdln@physics@nr@@3PADA': (8, 8),
        '?rts_raw_dll_main_1005a398@physics@nr@@3P6GHPAUHINSTANCE__@@IPAX@ZA': (8, 8),
    }

    return {
        'prefix_bytes': bytes(prefix_buf),
        'texts': texts,
        'extra_owners': extra_owners,
        'iso_items': iso_items,
        'iso_aliases': iso_aliases,
        'iso_bss': iso_bss,
    }


def _emit_byte_lines(raw_bytes):
    out = []
    for i in range(0, len(raw_bytes), 16):
        chunk = raw_bytes[i:i + 16]
        out.append('.byte ' + ', '.join(f'0x{b:02x}' for b in chunk))
    return out


def _emit_item_lines(items, is_macho):
    out = []
    sym_prefix = '_' if is_macho else ''
    for item in items:
        kind = item[0]
        if kind == 'quad_sym':
            _, target, off = item
            expr = f'{sym_prefix}{target} + {off}' if off else f'{sym_prefix}{target}'
            out.append(f'.quad {expr}')
        elif kind == 'quad_zero':
            count = item[1]
            out.append(f'.space {count * 8}' if is_macho else f'.zero {count * 8}')
        elif kind == 'long':
            val = item[1] & 0xFFFFFFFF
            out.append(f'.long 0x{val:08x}')
        elif kind == 'zero':
            n = item[1]
            out.append(f'.space {n}' if is_macho else f'.zero {n}')
        else:
            raise ValueError(f'Unknown init item kind: {kind}')
    return out


def emit_portable_asm(manifest_path, schema, owners, views):
    """Emit a single preprocessed .S assembly file supporting ELF x86_64 and Mach-O arm64."""
    lines = [
        f'/* Auto-generated by tools/make-portable-data-views.py from {manifest_path.name} */',
        f'/* Schema: {schema}, owners: {len(owners)}, views: {len(views)} */',
        '/* Supports Linux ELF (x86_64/arm64) and macOS Mach-O (arm64/x86_64). */',
        '',
        '#if defined(__APPLE__)',
        '',
        '/* Mach-O backing storage */',
    ]
    for owner in owners:
        p2 = int(math.log2(owner['align']))
        sym = owner['sym']['macho']
        if 'init_bytes' in owner:
            sec = '__TEXT,__const' if owner.get('readonly') else '__DATA,__data'
            lines.extend([f'.section {sec}', f'.p2align {p2}', f'.globl {sym}', f'{sym}:'])
            lines.extend(_emit_byte_lines(owner['init_bytes']))
        elif 'init_items' in owner:
            lines.extend(['.section __DATA,__data', f'.p2align {p2}', f'.globl {sym}', f'{sym}:'])
            lines.extend(_emit_item_lines(owner['init_items'], is_macho=True))
        else:
            lines.extend([
                '.section __DATA,__bss',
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
        '/* ELF backing storage */',
    ])
    for owner in owners:
        sym = owner['sym']['elf']
        size = owner['bytes']
        tag = owner['section_tag']
        if 'init_bytes' in owner:
            sec = f'.section .rodata.{tag},"a",@progbits' if owner.get('readonly') else f'.section .data.{tag},"aw",@progbits'
            lines.extend([sec, f'.balign {owner["align"]}', f'.globl {sym}', f'.type {sym}, @object', f'.size {sym}, {size}', f'{sym}:'])
            lines.extend(_emit_byte_lines(owner['init_bytes']))
        elif 'init_items' in owner:
            lines.extend([f'.section .data.{tag},"aw",@progbits', f'.balign {owner["align"]}', f'.globl {sym}', f'.type {sym}, @object', f'.size {sym}, {size}', f'{sym}:'])
            lines.extend(_emit_item_lines(owner['init_items'], is_macho=False))
        else:
            lines.extend([
                f'.section .bss.{tag},"aw",@nobits',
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
