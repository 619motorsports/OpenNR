"""Bind track conversions to the native ST0 and integer-register ABI."""
import argparse
import hashlib
import json
import re
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
SOURCE='__regcall3__legacy_ftol_006c5018'
PROVIDER='__regcall3__ftol_006c5018'
TARGET='@"\\01_ftol_006c5018"'
REGISTERS='{ i32, i32, i32 }'
VALUE=r'%[\w.]+'


def lower(source,output):
    source=source.resolve(strict=True); output=output.resolve()
    if source==output or source.is_relative_to(ROOT/'NR_stock'):
        raise ValueError('Keep compiler input and original files unchanged.')
    if not any(output.is_relative_to(ROOT/folder) for folder in ('.local','build')):
        raise ValueError('Write generated IR under build or .local.')
    raw=source.read_bytes(); text=raw.decode().replace('\r\n','\n')
    filename=re.search(r'^source_filename = "[^"\n]*(track_frame|game_server_track_velocity)\.cpp"$',text,re.M)
    if not filename:
        raise ValueError('Expected a track frame or velocity compiler unit.')
    defines_provider=filename[1]=='track_frame'
    if not re.search(r'^target triple = "i686-pc-windows-msvc[^"\n]*"$',text,re.M):
        raise ValueError('Expected Win32 MSVC ABI compiler IR.')
    types=re.findall(r'^(%"[^"\n]*::FtolRegisters") = type \{ i32, i32, i32 \}$',text,re.M)
    if len(types)!=1: raise ValueError('Expected one three-register result type.')
    kind=types[0]; result_type=re.escape(kind)
    if defines_provider:
        definition=re.compile(r'^define ([^\n]*?)x86_regcallcc void @'+PROVIDER+
            r'\(ptr [^\n]*?sret\('+result_type+r'\) align 4 [^\n]*?('+VALUE+
            r'), x86_fp80 noundef ('+VALUE+r')\)([^\n]*)\{\n(.*?)^\}',re.M|re.S)
        matches=list(definition.finditer(text))
        if len(matches)!=1: raise ValueError('Expected one genuine conversion definition.')
        match=matches[0]; prefix,buffer,argument,suffix,body=match.groups()
        rename=lambda value:re.sub(r'%(\d+)\b',lambda m:'%ftol.value.'+m[1],value)
        buffer=rename(buffer); argument=rename(argument); body=rename(body)
        ret=re.compile(r'^  ret void((?:, !dbg !\d+)?)$',re.M)
        if len(ret.findall(body))!=1: raise ValueError('The result definition shape changed.')
        rows=[]
        for index in range(3):
            rows.extend([f'  %ftol.ptr.{index} = getelementptr i8, ptr {buffer}, i32 {index*4}',
                f'  %ftol.word.{index} = load i32, ptr %ftol.ptr.{index}, align 4',
                f'  %ftol.regs.{index} = insertvalue {REGISTERS} '+
                ('poison' if index==0 else f'%ftol.regs.{index-1}')+f', i32 %ftol.word.{index}, {index}'])
        rows.append(f'  ret {REGISTERS} %ftol.regs.2')
        body=ret.sub(lambda m:'\n'.join(rows)+m[1],body)
        body=f'  {buffer} = alloca {kind}, align 4\n'+body
        replacement=f'define {prefix}x86_regcallcc {REGISTERS} {TARGET}(x86_fp80 noundef {argument}){suffix}{{\n'+body+'}'
        text=text[:match.start()]+replacement+text[match.end():]
    call=re.compile(r'^(  )call x86_regcallcc void @'+SOURCE+
        r'\(ptr [^\n]*?sret\('+result_type+r'\) align 4 ('+VALUE+
        r'), x86_fp80 (noundef '+VALUE+r')\)([^\n]*)$',re.M)
    calls=[]
    def replace_call(match):
        indent,destination,argument,suffix=match.groups(); index=len(calls); calls.append(index)
        stem=f'%ftol.call.{index}'
        return '\n'.join(indent+row for row in [
            f'{stem} = call x86_regcallcc {REGISTERS} {TARGET}(x86_fp80 {argument}){suffix}',
            f'{stem}.low = extractvalue {REGISTERS} {stem}, 0',
            f'{stem}.high = extractvalue {REGISTERS} {stem}, 2',
            f'{stem}.high_ptr = getelementptr i8, ptr {destination}, i32 8',
            f'store i32 {stem}.low, ptr {destination}, align 4',
            f'store i32 {stem}.high, ptr {stem}.high_ptr, align 4'])
    text=call.sub(replace_call,text)
    declaration=re.compile(r'^declare [^\n]*x86_regcallcc void @'+SOURCE+r'\([^\n]*\) [^\n]*\n',re.M)
    bound_declaration='' if defines_provider else f'declare x86_regcallcc {REGISTERS} {TARGET}(x86_fp80)\n'
    text,count=declaration.subn(lambda _:bound_declaration,text)
    if len(calls)!=2 or count!=1 or re.search('@(?:'+SOURCE+'|'+PROVIDER+r')\b',text):
        raise ValueError('Both native conversion calls must use the register result.')
    if defines_provider:
        intrinsic='llvm.experimental.constrained.llrint.i64.f80'
        rounding=re.compile(r'@'+re.escape(intrinsic)+r'\(x86_fp80 ('+VALUE+r'), metadata !"round.dynamic", metadata !"fpexcept.strict"\)')
        text,count=rounding.subn(lambda m:'@llvm.llrint.i64.f80(x86_fp80 '+m[1]+')',text)
        declaration='declare i64 @'+intrinsic+'(x86_fp80, metadata, metadata)'
        if count!=1 or text.count(declaration)!=1:
            raise ValueError('Expected one hardware integer-rounding builtin.')
        text=text.replace(declaration,'declare i64 @llvm.llrint.i64.f80(x86_fp80)')
    output.parent.mkdir(parents=True,exist_ok=True); encoded=text.encode(); output.write_bytes(encoded)
    return dict(source_sha256=hashlib.sha256(raw).hexdigest(),output_sha256=hashlib.sha256(encoded).hexdigest(),
        provider='Main006C5018',calls=len(calls),hidden_return_buffer=False,
        input='ST0',result=['EAX: low','ECX: scratch','EDX: high'],
        scope='Register transport and direct hardware rounding. Actual-byte comparison remains required.')


def main():
    parser=argparse.ArgumentParser(); parser.add_argument('source',type=Path); parser.add_argument('output',type=Path)
    args=parser.parse_args(); print(json.dumps(lower(args.source,args.output)))


if __name__=='__main__': main()
