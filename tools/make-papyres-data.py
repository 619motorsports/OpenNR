"""Generate PapyRes storage from the local stock DLL. Keep output local."""
from pathlib import Path
import argparse
import hashlib
import json
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
DIGEST = '01bebf103161dd20cdd8c6430eb028d187be47a52f7e5cf89a61bdf9c0bdf343'
BASE, DATA, ZERO, END = 0x10000000, 0x10006000, 0x10009000, 0x10009120
LITERALS = {
    0x1000538c: 'runtime_caption_1000538c', 0x100053b4: 'runtime_separator_100053b4',
    0x100053b8: 'runtime_prefix_100053b8', 0x100053d4: 'runtime_ellipsis_100053d4',
    0x100053d8: 'unknown_program_100053d8', 0x10005438: 'last_popup_name_10005438',
    0x1000544c: 'active_window_name_1000544c', 0x1000545c: 'message_box_name_1000545c',
    0x10005468: 'user_library_name_10005468',
}
CODE = {0x10002863: ('initialize_multibyte_10002863', ''),
        0x100011e6: ('quick_exit_100011e6', 'std::uint32_t')}


def generate(stock, output):
    raw = stock.read_bytes()
    if hashlib.sha256(raw).hexdigest() != DIGEST:
        raise ValueError('The stock PapyRes DLL does not match the recovered image.')
    output = output.resolve()
    if not any(output.is_relative_to((ROOT / name).resolve()) for name in ('.local', 'build')):
        raise ValueError('Generated data must stay under .local or build.')
    pe, = struct.unpack_from('<I', raw, 60)
    count, = struct.unpack_from('<H', raw, pe + 6)
    optional_size, = struct.unpack_from('<H', raw, pe + 20)
    sections = [struct.unpack_from('<8sIIII', raw, pe + 24 + optional_size + 40 * i) for i in range(count)]

    def read(address, size):
        rva = address - BASE
        for _, _, start, stored, offset in sections:
            if start <= rva and rva + size <= start + stored:
                return raw[offset + rva - start:offset + rva - start + size]
        raise ValueError(f'Unmapped original range: {address:08X}+{size:X}')

    data_section, = [s for s in sections if s[0].rstrip(b'\0') == b'.data']
    if data_section[1:4] != (END - DATA, DATA - BASE, ZERO - DATA):
        raise ValueError('The original data layout changed.')
    relocation_rva, relocation_bytes = struct.unpack_from('<II', raw, pe + 24 + 96 + 5 * 8)
    relocation_data = read(BASE + relocation_rva, relocation_bytes)
    sites = []
    cursor = 0
    while cursor < len(relocation_data):
        page, size = struct.unpack_from('<II', relocation_data, cursor)
        if size < 8 or size % 2 or cursor + size > len(relocation_data):
            raise ValueError('Invalid original relocation block.')
        for at in range(cursor + 8, cursor + size, 2):
            encoded, = struct.unpack_from('<H', relocation_data, at)
            kind, delta = encoded >> 12, encoded & 4095
            if kind == 3:
                sites.append(BASE + page + delta)
            elif kind != 0:
                raise ValueError('Unexpected original relocation kind.')
        cursor += size
    fixups = {site: struct.unpack('<I', read(site, 4))[0] for site in sites if DATA <= site < ZERO}
    if len(fixups) != 88:
        raise ValueError('The original data pointer inventory changed.')
    strings = sorted(set(LITERALS) | {target for target in fixups.values() if 0x10005100 <= target < 0x10006000})
    groups = []
    for address in strings:
        window = read(address, min(512, 0x10006000 - address))
        terminator = window.find(b'\0')
        if terminator < 0:
            raise ValueError('A readonly string target has no bounded terminator.')
        end = (address + terminator + 4) & ~3
        if groups and address <= groups[-1][1]:
            groups[-1][1] = max(groups[-1][1], end)
        else:
            groups.append([address, end])
    if any(begin <= site < end for begin, end in groups for site in sites):
        raise ValueError('A string window contains an original pointer relocation.')

    def octets(data):
        last = len(data.rstrip(b'\0'))
        if not last:
            return '{}'
        lines = [', '.join(f'0x{value:02x}' for value in data[i:min(i + 16, last)]) for i in range(0, last, 16)]
        return '{\n        ' + ',\n        '.join(lines) + '\n    }'

    lines = ['#include <cstddef>', '#include <cstdint>', 'static_assert(sizeof(void*) == 4);',
             'namespace nr2003::runtime::resource {']
    for name, parameters in CODE.values():
        lines.append(f'void __cdecl {name}({parameters});')
    lines += ['}', '#pragma pack(push, 1)', 'struct PapyResData {']
    fields = []
    cursor = DATA
    for site, target in sorted(fixups.items()):
        if cursor < site:
            name = f'bytes_{cursor:08x}'
            lines.append(f'    std::uint8_t {name}[{site - cursor}];')
            fields.append((cursor, name, read(cursor, site - cursor)))
        name = f'pointer_{site:08x}'
        if target in CODE:
            lines.append(f'    void (__cdecl* {name})({CODE[target][1]});')
        else:
            lines.append(f'    const std::uint8_t* {name};')
        fields.append((site, name, target))
        cursor = site + 4
    if cursor < ZERO:
        name = f'bytes_{cursor:08x}'
        lines.append(f'    std::uint8_t {name}[{ZERO - cursor}];')
        fields.append((cursor, name, read(cursor, ZERO - cursor)))
    # Native base-relative accesses need one physical owner after linking.
    lines += [f'    std::uint8_t loader_zero_tail[{END - ZERO}];', '};', '#pragma pack(pop)',
              f'static_assert(sizeof(PapyResData) == {END - DATA});',
              f'static_assert(offsetof(PapyResData, loader_zero_tail) == {ZERO - DATA});']
    for address, name, value in fields:
        lines.append(f'static_assert(offsetof(PapyResData, {name}) == {address - DATA});')
    lines += ['#pragma section(".papy$A", read, write)', 'extern "C" {',
              '__declspec(allocate(".papy$A")) __declspec(align(4096)) extern PapyResData papyres_prefix_10006000;']
    owners = [{'name': '_papyres_prefix_10006000', 'bytes': END - DATA}]
    for index, (begin, end) in enumerate(groups):
        name = f'papyres_readonly_{begin:08x}'
        section = f'.rdata$Papy{index}'
        lines += [f'#pragma section("{section}", read)',
                  f'__declspec(allocate("{section}")) __declspec(align(4)) extern const std::uint8_t {name}[{end - begin}] = {octets(read(begin, end - begin))};']
        owners.append({'name': '_' + name, 'bytes': end - begin})

    def pointer(target):
        if target in CODE:
            return '&nr2003::runtime::resource::' + CODE[target][0]
        if DATA <= target < END:
            return f'reinterpret_cast<const std::uint8_t*>(&papyres_prefix_10006000) + {target - DATA}'
        for begin, end in groups:
            if begin <= target < end:
                return f'papyres_readonly_{begin:08x} + {target - begin}'
        raise ValueError(f'Unbound original pointer: {target:08X}')

    lines.append('__declspec(allocate(".papy$A")) __declspec(align(4096)) PapyResData papyres_prefix_10006000 = {')
    lines.extend('    ' + (octets(value) if isinstance(value, bytes) else pointer(value)) + ',' for _, _, value in fields)
    lines += ['    {},', '};', '}']
    views = [{'name': '?image_data_10006000@resource@runtime@nr2003@@3PAEA', 'owner': '_papyres_prefix_10006000', 'offset': 0, 'bytes': 0}]
    for address, name in LITERALS.items():
        begin, end = next((a, b) for a, b in groups if a <= address < b)
        views.append({'name': f'?{name}@resource@runtime@nr2003@@3QBDB', 'owner': f'_papyres_readonly_{begin:08x}', 'offset': address - begin, 'bytes': 0})
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    facts = {'original_sha256': DIGEST, 'generated_sha256': hashlib.sha256(output.read_bytes()).hexdigest(),
             'data_base': DATA, 'initialized_bytes': ZERO - DATA, 'zero_tail_bytes': END - ZERO,
             'zero_tail_storage': 'Stored zeros in the same physical owner; not a separate BSS section.',
             'pointer_targets': [{'site': site, 'target': target} for site, target in sorted(fixups.items())],
             'readonly_groups': [{'begin': a, 'bytes': b - a} for a, b in groups], 'owners': owners, 'views': views,
             'scope': 'Generated physical storage and symbolic pointers only. No inferred source class, compiler qualification, final PE placement, startup or DLL replacement claim.'}
    output.with_suffix('.layout.json').write_text(json.dumps(facts, indent=2) + '\n', encoding='utf-8')
    return facts


def build(stock, output, compiler, configuration):
    output = output.resolve()
    if not output.is_relative_to((ROOT / '.local/papyres-build').resolve()):
        raise ValueError('Keep PapyRes build data under .local/papyres-build.')
    source = output.with_suffix('.cpp')
    facts = generate(stock, source)
    raw = output.with_suffix('.raw.obj')
    runtime = 'dll_dbg' if configuration == 'Debug' else 'dll'
    subprocess.run([str(compiler), '--target=i686-pc-windows-msvc', '-std=c++17',
                    '-fno-addrsig', '-O2', '-Wall', '-Wextra', '-Werror',
                    '-fms-runtime-lib=' + runtime, '-c', str(source), '-o', str(raw)],
                   check=True)
    recipe = output.with_suffix('.views.json')
    recipe.write_text(json.dumps(dict(source_sha256=hashlib.sha256(raw.read_bytes()).hexdigest(),
                                     owners=facts['owners'], views=facts['views']), indent=2) + '\n',
                      encoding='utf-8')
    subprocess.run([sys.executable, str(ROOT / 'tools/publish-coff-views.py'),
                    str(raw), str(recipe), '--output', str(output)], check=True)
    raw.unlink()
    return facts


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--stock', type=Path, default=ROOT / 'NR_stock/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll')
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--build', action='store_true')
    parser.add_argument('--compiler', type=Path)
    parser.add_argument('--configuration', choices=('Debug', 'Release'), default='Release')
    args = parser.parse_args()
    if args.build:
        if args.compiler is None:
            parser.error('--build requires --compiler')
        facts = build(args.stock, args.output, args.compiler, args.configuration)
    else:
        facts = generate(args.stock, args.output)
    print(f"Generated {facts['initialized_bytes']} initialized bytes, {facts['zero_tail_bytes']} zero bytes, and {len(facts['pointer_targets'])} symbolic pointers. No original target code ran.")
