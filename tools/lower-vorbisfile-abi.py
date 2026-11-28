"""Bind observed Win32 compiler interfaces without copying native instructions."""
from pathlib import Path
import argparse
import hashlib
import json
import re
import struct

ROOT = Path(__file__).resolve().parents[1]
SOURCE = '__regcall3___ftol'
TARGET = '@"\\01__ftol"'
REGISTERS = '{ i32, i32, i32 }'


def lower(source, output):
    source = source.resolve(strict=True)
    output = output.resolve()
    if source == output or source.is_relative_to((ROOT / 'NR_stock').resolve()):
        raise ValueError('Keep original files and compiler input unchanged.')
    if not any(output.is_relative_to(ROOT / folder) for folder in ('.local', 'build')):
        raise ValueError('Write generated IR under .local or build.')
    original = source.read_bytes()
    text = original.decode('utf-8').replace('\r\n', '\n')
    if not re.search(r'^source_filename = ".*vorbisfile_fp\.cpp"$', text, re.M):
        raise ValueError('Expected the dedicated Vorbis floating-point unit.')
    if not re.search(r'^target triple = "i686-pc-windows-msvc[^"\n]*"$', text, re.M):
        raise ValueError('Expected the Win32 Clang target.')
    if '@llvm.lrint.i32.f80' not in text or 'constrained.lrint' in text:
        raise ValueError('The PCM rule must lower to the hardware rounding intrinsic.')
    if '%ftol.abi.' in text:
        raise ValueError('The input already contains ABI lowering names.')
    types = re.findall(r'^(%"[^"\n]*::FtolRegisters") = type \{ i32, i32, i32 \}$', text, re.M)
    if len(types) != 1:
        raise ValueError('Expected one three-register _ftol result type.')
    result_type = re.escape(types[0])
    declaration = re.compile(
        r'^declare dllimport x86_regcallcc void @' + SOURCE +
        r'\(ptr [^\n]*?sret\(' + result_type +
        r'\) align 4, x86_fp80 noundef\)([^\n]*)$', re.M)
    call = re.compile(
        r'^(\s*)call x86_regcallcc void @' + SOURCE +
        r'\(ptr [^\n]*?sret\(' + result_type +
        r'\) align 4 (%[a-zA-Z0-9_.]+), x86_fp80 ([^\n)]+)\)([^\n]*)$', re.M)
    if len(declaration.findall(text)) != 1 or len(call.findall(text)) != 1:
        raise ValueError('The frontend _ftol declaration or call shape changed.')

    def replace_call(match):
        indent, destination, argument, suffix = match.groups()
        rows = [
            f'%ftol.abi.result = call x86_regcallcc {REGISTERS} {TARGET}(x86_fp80 {argument}){suffix}',
            f'%ftol.abi.low = extractvalue {REGISTERS} %ftol.abi.result, 0',
            f'%ftol.abi.high = extractvalue {REGISTERS} %ftol.abi.result, 2',
            f'%ftol.abi.high_ptr = getelementptr i8, ptr {destination}, i32 8',
            f'store i32 %ftol.abi.low, ptr {destination}, align 4',
            f'store i32 %ftol.abi.high, ptr %ftol.abi.high_ptr, align 4',
        ]
        return '\n'.join(indent + row for row in rows)

    text = call.sub(replace_call, text)
    text = declaration.sub(
        lambda match: f'declare dllimport x86_regcallcc {REGISTERS} {TARGET}(x86_fp80 noundef){match[1]}', text)
    if SOURCE in text:
        raise ValueError('An unlowered _ftol reference remains.')
    output.parent.mkdir(parents=True, exist_ok=True)
    encoded = text.encode('utf-8')
    output.write_bytes(encoded)
    return {
        'input_sha256': hashlib.sha256(original).hexdigest(),
        'output_sha256': hashlib.sha256(encoded).hexdigest(),
        'input': 'ST0: extended precision',
        'defined_result': ['EAX: low word', 'EDX: high word'],
        'unused_result': 'ECX: caller scratch',
        'provider': 'MSVCRT.dll!_ftol',
        'hidden_return_buffer': False,
        'machine_code_embedded': False,
    }


def lower_integer(source, output):
    source = source.resolve(strict=True)
    output = output.resolve()
    if source == output or source.is_relative_to((ROOT / 'NR_stock').resolve()):
        raise ValueError('Keep original files and compiler input unchanged.')
    if not any(output.is_relative_to(ROOT / folder) for folder in ('.local', 'build')):
        raise ValueError('Write generated objects under .local or build.')
    original = source.read_bytes()
    if len(original) < 20:
        raise ValueError('Truncated compiler object.')
    machine, sections, _, table, count, optional, _ = struct.unpack_from('<HHIIIHH', original)
    strings = table + count * 18
    if machine != 0x14c or optional or not 20 + sections * 40 <= table <= strings <= len(original) - 4:
        raise ValueError('Expected an ordinary i386 compiler object.')
    string_bytes, = struct.unpack_from('<I', original, strings)
    if string_bytes < 4 or strings + string_bytes != len(original):
        raise ValueError('Expected a complete COFF string table.')
    ranges = []
    for number in range(sections):
        size, start = struct.unpack_from('<II', original, 20 + number * 40 + 16)
        if size:
            if start < 20 + sections * 40 or start + size > table:
                raise ValueError('Section bytes overlap compiler metadata.')
            ranges.append((start, start + size))
    mapping = {
        '_native_allmul_10003310@16': '__allmul',
        '_native_alldiv_10003350@16': '__alldiv',
    }
    data = bytearray(original)
    found = {}
    index = 0
    names = set()
    while index < count:
        at = table + index * 18
        raw, _, section, kind, storage, auxiliary = struct.unpack_from('<8sIhHBB', original, at)
        if raw[:4] == bytes(4):
            offset, = struct.unpack_from('<I', raw, 4)
            if not 4 <= offset < string_bytes or 0 not in original[strings + offset:strings + string_bytes]:
                raise ValueError('Invalid COFF symbol name.')
            name = original[strings + offset:strings + string_bytes].split(b'\0', 1)[0].decode('utf-8')
        else:
            name = raw.rstrip(b'\0').decode('utf-8')
        names.add(name)
        if name in mapping:
            if name in found or storage != 2 or kind != 0x20 or section <= 0:
                raise ValueError('Expected one real definition for each compiler helper.')
            replacement = mapping[name].encode('ascii')
            if len(replacement) > 8:
                raise ValueError('The canonical helper name must fit the COFF entry.')
            data[at:at + 8] = replacement.ljust(8, b'\0')
            found[name] = mapping[name]
        index += 1 + auxiliary
    if index != count or set(found) != set(mapping) or names & set(mapping.values()):
        raise ValueError('Missing helper or unexpected recursive compiler dependency.')
    if any(data[start:end] != original[start:end] for start, end in ranges):
        raise ValueError('Compiler section bytes changed.')
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(data)
    return {
        'input_sha256': hashlib.sha256(original).hexdigest(),
        'output_sha256': hashlib.sha256(data).hexdigest(),
        'renamed_definitions': found,
        'new_symbols': 0,
        'section_bytes_changed': False,
        'symbol_indices_changed': False,
        'relocations_changed': False,
        'calling_convention': 'stdcall, two signed64 inputs, RET16, EDX:EAX result',
    }


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--manifest', type=Path)
    parser.add_argument('--integer-runtime', action='store_true')
    args = parser.parse_args()
    result = (lower_integer if args.integer_runtime else lower)(args.source, args.output)
    if args.manifest:
        destination = args.manifest.resolve()
        if not any(destination.is_relative_to(ROOT / folder) for folder in ('.local', 'build')):
            raise ValueError('Write ABI receipts under .local or build.')
        args.manifest.parent.mkdir(parents=True, exist_ok=True)
        args.manifest.write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(result))


if __name__ == '__main__':
    main()
