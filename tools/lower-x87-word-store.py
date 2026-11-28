"""Lower observed x87-to-word stores without copying native instructions."""
import argparse
import hashlib
import json
import re
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
PROFILES={
    'short_model_auxiliary.cpp': {
        'decode_packet_005a0030': ('receiver+192',),
        'accept_frame_005a01e0': ('receiver+192',)},
    'short_model_packet_state.cpp': {
        'decode_short_model_state_005a2fd0':
            ('home+4','scratch','receiver+5388','receiver+5396','receiver+5460')},
    'short_model_unpack.cpp': {
        'unpack_short_frame_005a2cc0':
            tuple('output-home+'+str(offset) for offset in range(0,24,4))},
    'track_frame.cpp': {'calculate_track_frame_005f5960': ('receiver+8',)},
    'server_track_frame': {'calculate_track_range_frame_005f5470': ('receiver+8',)},
    'game_server_track_velocity.cpp': {
        'prepare_track_pose_0052c540': (
            'scratch+8','scratch+20','scratch+24','output+0','output+4','output+8')},
}
FUNCTION=re.compile(r'(^define [^\n]+@"([^"\n]+)"[^\n]*\{\n)(.*?)(^\})',re.M|re.S)
ROUND=re.compile(r'^(  )(%[\w.]+) = (?:tail )?call float @llvm\.experimental\.constrained\.fptrunc\.f32\.f80\(x86_fp80 (%[\w.]+), metadata !"round\.dynamic", metadata !"fpexcept\.strict"\)([^\n]*)$',re.M)


def lower(source,output):
    source=source.resolve(strict=True); output=output.resolve()
    if source==output or source.is_relative_to(ROOT/'NR_stock'):
        raise ValueError('Keep compiler input and original files unchanged.')
    if not any(output.is_relative_to(ROOT/folder) for folder in ('.local','build')):
        raise ValueError('Write compiler IR under build or .local.')
    raw=source.read_bytes(); text=raw.decode().replace('\r\n','\n')
    filename=re.search(r'^source_filename = "([^"\n]+)"$',text,re.M)
    profile=PROFILES.get(Path(filename[1].replace('\\','/')).name) if filename else None
    if filename and Path(filename[1].replace('\\','/')).name == 'track_frame.cpp' and '?calculate_track_range_frame_005f5470@' in text:
        profile=PROFILES['server_track_frame']
    if profile is None:
        raise ValueError('Expected an observed x87 word-store unit.')
    if not re.search(r'^target triple = "i686-pc-windows-msvc[^"\n]*"$',text,re.M):
        raise ValueError('Expected Win32 MSVC ABI compiler IR.')
    changed=[]
    def function(match):
        head,name,body,tail=match.groups()
        entries=[entry for entry in profile if entry in name]
        if not entries: return match[0]
        if len(entries)!=1:
            raise ValueError('Ambiguous native entry.')
        entry=entries[0]; expected=profile[entry]; observed=[]
        rounds=list(ROUND.finditer(body))
        if len(rounds)!=len(expected):
            raise ValueError('The observed narrowing count changed.')
        geps={result:(base,int(offset)) for result,base,offset in re.findall(
            r'^  (%[\w.]+) = getelementptr inbounds(?: nuw)? i8, ptr (%[\w.]+), i32 (\d+)(?:, !dbg !\d+)?$',body,re.M)}
        frames=set(re.findall(r'^  (%[\w.]+) = (?:tail )?call ptr @llvm\.frameaddress\.p0\(i32 0\)',body,re.M))
        loads=dict(re.findall(r'^  (%[\w.]+) = load (?:atomic )?volatile i32, ptr (%[\w.]+)(?: acquire)?, align 4',body,re.M))
        pointers=dict(re.findall(r'^  (%[\w.]+) = inttoptr i32 (%[\w.]+) to ptr',body,re.M))
        pose = entry == 'prepare_track_pose_0052c540'
        direct_receiver = 'short_model_auxiliary' in filename[1] or pose
        replace_atomic_float = pose or entry == 'calculate_track_range_frame_005f5470'
        receiver=re.search(r'\(ptr [^,\n]*? (%[\w.]+)[,)]',head)[1] if direct_receiver else None
        if receiver is None:
            receivers=[pointer for pointer,word in pointers.items()
                if word in loads and loads[word] in geps
                and geps[loads[word]][0] in frames and geps[loads[word]][1]==8]
            if len(receivers)!=1: raise ValueError('Expected one captured receiver home.')
            receiver=receivers[0]
        code = re.sub(r'^[ \t]*#dbg_.*\n','',body,flags=re.M)
        if pose:
            scratch,=re.findall(r'^  (%[\w.]+) = alloca %struct\.Scratch, align 4',body,re.M)
            output,=(pointer for pointer,word in pointers.items()
                     if word in loads and geps.get(loads[word])==(scratch,16))
        for rounding in reversed(rounds):
            indent,result,value,suffix=rounding.groups()
            if replace_atomic_float:
                store_pattern=r'^  store (atomic )?(volatile )?float '+re.escape(result)+r', ptr (%[\w.]+)( release)?, align 4([^\n]*)$'
                stores=list(re.finditer(store_pattern,body,re.M))
                if len(stores)!=1 or len(re.findall(re.escape(result)+r'(?![\w.])',code))!=2:
                    raise ValueError('The narrowed value must feed one float store.')
                store=stores[0]
                atomic,volatile,target,release,metadata=store.groups()
                if bool(atomic)!=bool(release) or (atomic and not volatile):
                    raise ValueError('Unexpected float-store ordering.')
                if atomic:
                    store_line=f'  store {volatile or ""}float {result}, ptr {target}, align 4{metadata}'
                    body=body[:store.start()]+store_line+body[store.end():]
                stores=[target]
            else:
                cast=re.findall(r'^  (%[\w.]+) = bitcast float '+re.escape(result)+r' to i32(?:, !dbg !\d+)?$',body,re.M)
                if len(cast)!=1 or len(re.findall(re.escape(result)+r'(?![\w.])',body))!=2:
                    raise ValueError('The narrowed value must feed one raw-word bitcast.')
                word=cast[0]
                phis=re.findall(r'^  (%[\w.]+) = phi i32 ([^\n]+)$',body,re.M)
                uses=[target for target,arms in phis if re.search(re.escape(word)+r'(?![\w.])',arms)]
                if uses:
                    if len(uses)!=1: raise ValueError('Ambiguous word-store merge.')
                    word=uses[0]
                stores=re.findall(r'^  store (?:atomic )?volatile i32 '+re.escape(word)+r', ptr (%[\w.]+)(?: release)?, align 4(?:, !dbg !\d+)?(?:, !DIAssignID !\d+)?$',body,re.M)
                if len(stores)!=1: raise ValueError('Expected one volatile word publication.')
            target=stores[0]
            if pose and target==output:
                location='output+0'
            elif pose and target in geps and geps[target][0] in (scratch,output):
                base,offset=geps[target]
                location=('scratch+' if base==scratch else 'output+')+str(offset)
            elif re.search(r'^  '+re.escape(target)+r' = alloca i32, align 4(?:, !DIAssignID !\d+)?$',body,re.M):
                location='scratch'
            elif target in pointers and pointers[target] in loads and loads[pointers[target]] in geps:
                base,offset=geps[loads[pointers[target]]]
                if base not in frames: raise ValueError('Expected an output pointer from a public home.')
                location='output-home+'+str(offset-8)
            elif target in geps:
                base,offset=geps[target]
                if base==receiver: location='receiver+'+str(offset)
                elif base in frames: location='home+'+str(offset-8)
                else: raise ValueError('Unexpected word-store base.')
            else: raise ValueError('Unexpected word-store address.')
            observed.append(location)
            metadata=re.sub(r' #\d+\b','',suffix)
            if metadata and not re.fullmatch(r', !dbg !\d+',metadata):
                raise ValueError('Unexpected conversion call attributes.')
            replacement=indent+result+' = fptrunc x86_fp80 '+value+' to float'+metadata
            body=body[:rounding.start()]+replacement+body[rounding.end():]
        if sorted(observed)!=sorted(expected):
            raise ValueError('The native word-store destinations changed.')
        changed.append(entry)
        return head+body+tail
    result=FUNCTION.sub(function,text)
    if sorted(changed)!=sorted(profile):
        raise ValueError('Every observed entry must be lowered exactly once.')
    output.parent.mkdir(parents=True,exist_ok=True); encoded=result.encode(); output.write_bytes(encoded)
    return dict(source=str(source),source_sha256=hashlib.sha256(raw).hexdigest(),output=str(output),output_sha256=hashlib.sha256(encoded).hexdigest(),stores=changed,
        scope='Transport-only lowering. Final x87 store uses caller control and hardware flags; actual-object comparison remains required.')


def main():
    parser=argparse.ArgumentParser(); parser.add_argument('source',type=Path); parser.add_argument('output',type=Path)
    args=parser.parse_args(); print(json.dumps(lower(args.source,args.output)))

if __name__=='__main__': main()
