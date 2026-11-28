"""Generate private C++ asset data from stock images."""
from hashlib import sha256
from pathlib import Path
from struct import unpack
import sys


embedded_images = {
    'binkw32.dll': (0x38640, 0x3a00,
        'e055d8d357f145b869c99911fcb82eaf4b2717e6b411fa50726ae8b550dfb73d'),
    'rend_dxg.dll': (0xa3c20, 0x4000,
        '2e3c3d40329382548f1d0eebff1e5dd86e42638d52d61ad5854a8324cd3f4369'),
}

dxg_programs = {
    'effect_10097e58': (0x097e58, 0x958, 'dd84b9c5c5e5b3f09389ad8c08ff8a0186d2761878687f57c31657877d4eb879'),
    'effect_100987b8': (0x0987b8, 0x85a, '14d53f1c8ab3fc191d56d52d80e68c8f5b707a35e9714e13d77684e0758ea0ed'),
    'effect_10099018': (0x099018, 0x5eb, '6a6f80399bd5400eb61ed7ead8a57a2d7c4bb2bc55686a8433e6ff133d588875'),
    'effect_10099608': (0x099608, 0x589, '9b5af98289b6452718e2feb031d0ace4856ed02ab3795225406334849b0aedbf'),
    'shader_10095538': (0x095538, 0x1816, '360505086ffa305bef7d0768111790782df1765b348598d12e280f9260f0bd89'),
    'shader_10096d50': (0x096d50, 0x1e0, 'bbfb332dd8cd1004cf975ff36f0e809e40c0414578da28c6bf9ce3b19ea4123a'),
    'shader_10099bb0': (0x099bb0, 0x296, 'e40e9ad1aa782b76c5b2aaf5c5249b2c052081b66bec04b6820c8d9ba4945e4c'),
}

dxg_grammars = {
    'shader': (0xab3a0, 0x7a8, '6f9d9ead57f4cf1e4b9210f4f55e9a159de54d5cd1ffc5996965785e5d7ce3a1'),
    'effect': (0xabb48, 0x912, '253a3b30fb9004ec45f2f6cef4637e1416ec06eddcfd24f11907a507e818a940'),
    'vertex_declaration': (0xaecc8, 0x1d4, '31e8c840954015fb89e374daf8fd7230b07f32ad17599e58930e134a4584d64c'),
}


def read_asset(image, offset, length, digest):
    image.seek(offset)
    data = image.read(length)
    if len(data) != length or sha256(data).hexdigest() != digest:
        raise SystemExit(f'Asset range at 0x{offset:x} does not match {image.name}.')
    return data


def initializer(data):
    return ''.join(
        '    ' + ', '.join(f'0x{value:02x}' for value in data[row:row + 16]) + ',\n'
        for row in range(0, len(data), 16))


def write_dxg_programs(source, output):
    private_build = Path(__file__).resolve().parents[1] / '.local'
    if (source.name.lower() != 'rend_dxg.dll' or source.resolve() == output.resolve()
            or not output.resolve().is_relative_to(private_build)):
        raise SystemExit('Read stock rend_dxg.dll and write the programs under .local.')
    definitions = ['namespace nr::graphics {\n']
    with source.open('rb') as image:
        for label, span in dxg_programs.items():
            kind, address = label.split('_')
            payload = read_asset(image, *span)
            definitions.append(f'extern const char dxg_{kind}_source_{address}[0x{len(payload):x}] = {{\n'
                               + initializer(payload) + '};\n')
        for kind, span in dxg_grammars.items():
            payload = read_asset(image, *span)
            words = unpack(f'<{len(payload) // 2}h', payload)
            rows = ''.join(
                '    ' + ', '.join(map(str, words[row:row + 16])) + ',\n'
                for row in range(0, len(words), 16))
            definitions.append(f'extern const short dxg_{kind}_grammar[{len(words)}] = {{\n'
                               + rows + '};\n')
    definitions.append('}\n')
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text('\n'.join(definitions), encoding='ascii')


if len(sys.argv) == 4 and sys.argv[1] == '--dxg-programs':
    write_dxg_programs(*map(Path, sys.argv[2:]))
    raise SystemExit
if len(sys.argv) != 3:
    raise SystemExit('Usage: make-embedded-image.py [--dxg-programs] STOCK_DLL OUTPUT')
source, output = map(Path, sys.argv[1:])
if source.resolve() == output.resolve():
    raise SystemExit('The generated include must not replace the stock DLL.')

try:
    offset, length, digest = embedded_images[source.name.lower()]
except KeyError:
    raise SystemExit(f'No embedded image is mapped for {source.name}.')
with source.open('rb') as image:
    pixels = read_asset(image, offset, length, digest)

output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(initializer(pixels), encoding='ascii')
