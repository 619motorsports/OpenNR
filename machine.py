class Machine:
    def __init__(self,rows,ro,case):
        self.rows=rows;self.pc=min(rows);self.mem=ro.copy();self.case=case;self.trace=[];self.seen=set();self.fpu=[];self.status=0;self.flags=(False,False,False,False,False);self.calls=0;self.samples=0
        self.reg={r:0x1000+i for i,r in enumerate(['eax','ebx','ecx','edx','esi','edi','ebp','esp'])};self.reg.update(ecx=SELF,esp=S);self.saved=self.reg.copy()
        self.write(S,0xd00dfeed,4);self.write(S+4,case['index'],4);self.write(S+8,case['value'],4);self.write(S+12,case['damage'],4)
        self.write(SELF,OWNERS[0],4)
        for i,(owner,table) in enumerate(zip(OWNERS,TABLES)):
            self.write(owner,table,4);self.write(owner+0x59b,case['mode'],1);self.write(table+8,QUERY+i,4);self.write(table+12,FINISH+i,4)
        for a in CONSTANTS:
            for j,v in enumerate(pe.get_data(a-BASE,4)):self.mem[a+j]=v
        table=pe.get_data(0x520d80-BASE,108)
        for j,v in enumerate(table):self.mem[0x520d80+j]=v
    def public(self,at,n):return S+4<=at and at+n<=S+16 or at==SELF or any(o<=at<o+0x1000 for o in OWNERS) or any(t<=at<t+16 for t in TABLES) or at in CONSTANTS
    def write(self,at,value,n):
        for j in range(n):self.mem[at+j]=(value>>(8*j))&255
    def read(self,at,n):
        try:v=sum(self.mem[at+j]<<(8*j) for j in range(n))
        except KeyError:raise AssertionError(('unmapped',hex(at),n,hex(self.pc)))
        if self.public(at,n):self.trace.append(('read',at,n,v))
        return v
    def store(self,at,v,n):
        self.write(at,v,n)
        if self.public(at,n):self.trace.append(('write',at,n,v&((1<<(8*n))-1)))
    def width(self,x):return 1 if x.startswith('byte') or x in ['al','ah','bl','bh','cl','ch','dl','dh'] else 2 if x.startswith('word') or x in ['ax','bx','cx','dx','si','di','bp','sp'] else 10 if x.startswith('tbyte') else 8 if x.startswith('qword') else 4
    def getreg(self,x):
        if x in ['si','di','bp','sp']:return self.reg[{'si':'esi','di':'edi','bp':'ebp','sp':'esp'}[x]]&65535
        if x in self.reg:return self.reg[x]
        if x in ['al','ah','ax','bl','bh','bx','cl','ch','cx','dl','dh','dx']:
            p={'a':'eax','b':'ebx','c':'ecx','d':'edx'}[x[0]];return (self.reg[p]>>(8 if x.endswith('h') else 0))&((1<<(16 if x.endswith('x') else 8))-1)
        raise AssertionError(x)
    def setreg(self,x,v):
        if x in ['si','di','bp','sp']:
            parent={'si':'esi','di':'edi','bp':'ebp','sp':'esp'}[x];self.reg[parent]=(self.reg[parent]&0xffff0000)|(v&65535);return
        if x in self.reg:self.reg[x]=v&M;return
        p={'a':'eax','b':'ebx','c':'ecx','d':'edx'}[x[0]];shift=8 if x.endswith('h') else 0;mask=((1<<(16 if x.endswith('x') else 8))-1)<<shift;self.reg[p]=(self.reg[p]&~mask)|((v<<shift)&mask)
    def addr(self,x):
        x=x[x.index('[')+1:x.index(']')].replace(' ','')
        for r in self.reg:x=re.sub(r'\b'+r+r'\b',str(self.reg[r]),x)
        assert re.fullmatch(r'[0-9a-fx+*\-]+',x),x
        return eval(x,{'__builtins__':{}})&M
    def get(self,x):
        if '[' in x:return self.read(self.addr(x),self.width(x))
        try:return self.getreg(x)
        except AssertionError:return int(x,0)&M
    def put(self,x,v):
        if '[' in x:self.store(self.addr(x),v,self.width(x))
        else:self.setreg(x,v)
    def push(self,v):self.reg['esp']-=4;self.write(self.reg['esp'],v,4)
    def pop(self):v=self.read(self.reg['esp'],4);self.reg['esp']+=4;return v
    def condition(self,op):
        z,c,p,s,o=self.flags
        return {'je':z,'jne':not z,'jl':s!=o,'jg':not z and s==o,'jge':s==o,'jb':c,'jbe':c or z,'ja':not c and not z,'jae':not c,'jp':p,'jnp':not p}[op]
    def callback(self,target):
        sp=self.reg['esp'];n=COUNTS.get(target,0);args=[self.read(sp+4+4*j,4) for j in range(n)];owner=self.reg['ecx'];st0=None
        if QUERY<=target<QUERY+4:kind='query';result=self.case['damage']
        elif FINISH<=target<FINISH+4:kind='finish';result=0
        elif target==0x520910:
            kind='sample';result=0;st0=FP.decode(self.case['samples'][min(self.samples,1)],4).quiet();self.samples+=1
        else:
            assert target in COUNTS,hex(target);kind=hex(target);result=self.case['result']
        assert not self.fpu,('live ST0 before callback',hex(target))
        self.trace.append(('call',kind,owner,*args));self.calls+=1
        if self.case['mutate']:
            owner_index=self.calls%4;self.write(SELF,OWNERS[owner_index],4)
            self.write(OWNERS[owner_index]+0x59b,self.case['later_mode'],1)
            for i,v in enumerate(self.case['homes']):self.write(S+4+4*i,v,4)
        self.reg.update(eax=result,ecx=0xdeadbeef,edx=0xcafebabe);self.flags=(False,False,False,False,False)
        if st0:self.fpu.append(st0)
        self.pc=self.pop();self.reg['esp']+=4*n
    def run(self):
        for step in range(4000):
            if self.pc==0xd00dfeed:
                assert self.reg['esp']==S+(16 if self.root==0x536660 else 36) and not self.fpu
                assert self.cw==self.initial_cw
                assert all(self.reg[r]==self.saved[r] for r in ['ebx','ebp','esi','edi'])
                return self.trace,self.reg['eax']&255
            self.seen.add(self.pc);size,op,arg=self.rows[self.pc];nxt=self.pc+size;parts=arg.split(', ') if arg else []
            if op in ['mov','movzx']:self.put(parts[0],self.get(parts[1]))
            elif op=='lea':self.put(parts[0],self.addr(parts[1]))
            elif op=='push':self.push(self.get(arg))
            elif op=='pop':self.put(arg,self.pop())
            elif op in ['add','sub','and','or','xor','test','cmp']:
                a=self.get(parts[0]);b=self.get(parts[1]);bits=self.width(parts[0])*8;limit=(1<<bits)-1;a&=limit;b&=limit
                v=(a+b if op=='add' else a-b if op in ['sub','cmp'] else a&b if op in ['and','test'] else a|b if op=='or' else a^b)&limit
                c=a+b>limit if op=='add' else a<b if op in ['sub','cmp'] else False;s=bool(v&(1<<(bits-1)));o=bool((~(a^b)&(a^v) if op=='add' else (a^b)&(a^v) if op in ['sub','cmp'] else 0)&(1<<(bits-1)))
                self.flags=(v==0,c,(v&255).bit_count()%2==0,s,o)
                if op not in ['test','cmp']:self.put(parts[0],v)
            elif op.startswith('set'):self.put(arg,int(self.condition('j'+op[3:])))
            elif op=='call':
                target=self.get(arg);self.push(nxt)
                if target in self.entries:nxt=self.entries[target]
                else:nxt=self.callback(target)
            elif op=='jmp':nxt=self.get(arg)
            elif op.startswith('j'):
                if self.condition(op):nxt=int(arg,0)
            elif op=='ret':nxt=self.pop();self.reg['esp']+=int(arg,0) if arg else 0
            elif op in ['fnstcw','fldcw']:
                if op=='fnstcw':self.put(arg,self.cw)
                else:self.cw=self.get(arg)
            elif op=='fistp':
                assert (self.cw>>10)&3==3
                v=self.fpu.pop();n=int(v.value) if v.kind=='finite' else 1<<63
                if not -(1<<63)<=n<(1<<63):n=1<<63
                self.put(arg,n&((1<<64)-1))
            elif op in ['fmul','fmulp','fsub','fsubp','fsubr','fidiv','fadd','faddp','fdiv','fdivr']:
                dest=0;pop=op in ['fmulp','faddp','fsubp']
                if len(parts)==2:
                    dest=int(parts[0][3:-1]) if '(' in parts[0] else 0;src=int(parts[1][3:-1]) if '(' in parts[1] else 0;left=self.fpu[-1-dest];right=self.fpu[-1-src]
                elif arg.startswith('st'):
                    left=self.fpu[-1];right=self.fpu[-1-int(arg[3:-1])]
                else:
                    left=self.fpu[-1]
                    if op=='fidiv':v=self.get(arg);right=FP(v-(1<<32) if v&0x80000000 else v)
                    else:right=FP.decode(self.get(arg),self.width(arg)).quiet()
                if op in ['fsubr','fdivr']:left,right=right,left
                self.fpu[-1-dest]=numeric('sub' if op.startswith('fsub') else 'div' if op in ['fidiv','fdiv','fdivr'] else 'add' if op.startswith('fadd') else 'mul',left,right)
                if pop:self.fpu.pop()
            elif op=='leave':self.reg['esp']=self.reg['ebp'];self.reg['ebp']=self.pop()
            elif op=='wait':pass
            elif op=='imul':self.put(parts[0],self.get(parts[1])*self.get(parts[2]))
            elif op=='shl':self.put(parts[0],self.get(parts[0])<<((self.get(parts[1]) if len(parts)>1 else 1)&31))
            elif op=='fild':
                n=self.width(arg);v=self.get(arg);self.fpu.append(FP(v-(1<<(8*n)) if v>>(8*n-1) else v))
            elif op=='fldz':self.fpu.append(FP(0))
            elif op=='inc':
                v=(self.get(arg)+1)&((1<<(8*self.width(arg)))-1);self.put(arg,v)
            elif op=='shr':self.put(parts[0],self.get(parts[0])>>((self.get(parts[1]) if len(parts)>1 else 1)&31))
            elif op=='fst':self.put(arg,self.fpu[-1].encode(self.width(arg)))
            elif op=='dec':self.put(arg,self.get(arg)-1)
            elif op=='rep':
                assert arg.startswith('stosd')
                while self.reg['ecx']:
                    self.store(self.reg['edi'],self.reg['eax'],4);self.reg['edi']=(self.reg['edi']+4)&M;self.reg['ecx']-=1
            elif op in ['stosw','stosb']:
                n=2 if op=='stosw' else 1;self.store(self.reg['edi'],self.reg['eax'],n);self.reg['edi']=(self.reg['edi']+n)&M
            elif op=='fchs':self.fpu[-1]=self.fpu[-1].negate()
            elif op=='fabs':
                v=self.fpu[-1];self.fpu[-1]=FP(abs(v.value),False,v.kind,v.payload)
            elif op=='fld':
                if arg.startswith('st'):v=self.fpu[-1-int(arg[3:-1])]
                else:v=FP.decode(self.get(arg),self.width(arg)).quiet()
                self.fpu.append(v)
            elif op=='fxch':k=int(arg[3:-1]);self.fpu[-1],self.fpu[-1-k]=self.fpu[-1-k],self.fpu[-1]
            elif op in ['fcom','fcomp','fcompp']:
                other=self.fpu[-2] if op=='fcompp' else self.fpu[-1-int(arg[3:-1])] if arg.startswith('st') else FP.decode(self.get(arg),self.width(arg)).quiet()
                relation=self.fpu[-1].compare(other);self.status={'less':0x100,'equal':0x4000,'greater':0,'unordered':0x4500}[relation];self.fpu.pop() if op!='fcom' else None
                if op=='fcompp':self.fpu.pop()
            elif op=='fnstsw':self.put(arg,self.status)
            elif op=='fstp':
                value=self.fpu.pop()
                if not arg.startswith('st'):self.put(arg,value.encode(self.width(arg)))
            elif op=='nop':pass
            else:raise AssertionError((hex(self.pc),op,arg))
            self.pc=nxt
        raise AssertionError('step limit')

