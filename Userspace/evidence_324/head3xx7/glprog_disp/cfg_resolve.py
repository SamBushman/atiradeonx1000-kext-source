"""Flow-sensitive constant propagation over a function's CFG (PIC base, addis/addi/lis/ori/li/or/stack spill-reload); returns the register state at a given address."""
import re,sys
sys.path.insert(0,'.')
import disp_resolve as D
BR=('b','bl','bc','beq','bne','blt','bgt','ble','bge','bdnz','bdz','bso','bns','beq+','bne+','blt+','bgt+','ble+','bge+','bne-','beq-','blt-','bgt-','ble-','bge-')
VOL=['r0','r2','r3','r4','r5','r6','r7','r8','r9','r10','r11','r12']
def meet(a,b):
    return {k:v for k,v in a.items() if k in b and b[k]==v}
def num(t): return D.num(t)
def step(st,a,mn,op):
    R,SP=st
    R=dict(R);SP=dict(SP)
    o=[x.strip() for x in op.split(',')] if op else []
    def g(r): return R.get(r)
    try:
        if mn=='bcl': R['lr']=a+4
        elif mn=='mfspr' and o[1]=='lr':
            if 'lr' in R: R[o[0]]=R['lr']
            else: R.pop(o[0],None)
        elif mn=='bl':
            for r in VOL: R.pop(r,None)
            R.pop('lr',None) if False else None
        elif mn in('addis','addi','li','lis'):
            if mn=='li': base,imm=0,o[1]
            elif mn=='lis': base,imm=0,None
            else: base=0 if o[1]=='0' else g(o[1]); imm=o[2]
            if mn=='lis': v=(num(o[1])<<16)&0xffffffff
            elif base is None: v=None
            elif mn=='addis': v=(base+(num(imm)<<16))&0xffffffff
            else: v=(base+D.sx(num(imm)))&0xffffffff
            if v is None: R.pop(o[0],None)
            else: R[o[0]]=v
        elif mn=='or' and len(o)==3 and o[1]==o[2]:
            if o[1] in R: R[o[0]]=R[o[1]]
            else: R.pop(o[0],None)
        elif mn=='ori' and o[1] in R: R[o[0]]=R[o[1]]|num(o[2])
        elif mn in('stw','stwu') and o[1].endswith('(r1)'):
            d=D.sx(num(o[1].split('(')[0])); 
            if o[0] in R: SP[d]=R[o[0]]
            else: SP.pop(d,None)
        elif mn=='lwz' and o[1].endswith('(r1)'):
            d=D.sx(num(o[1].split('(')[0]))
            if d in SP: R[o[0]]=SP[d]
            else: R.pop(o[0],None)
        elif mn.startswith(('st','cmp','b','mt','fc','fm','fs','fa','fd')) or mn in('nop','sync','isync','eieio'): pass
        else:
            if o and re.match(r'r\d+$',o[0]): R.pop(o[0],None)
    except Exception:
        if o and re.match(r'r\d+$',o[0]): R.pop(o[0],None)
    return (R,SP)
def solve(ins):
    idx={a:i for i,(a,_,_) in enumerate(ins)}
    IN={0:({},{})}
    work=[0]
    while work:
        i=work.pop(); a,mn,op=ins[i]
        out=step(IN[i],a,mn,op)
        succ=[]
        tgt=None
        if mn.startswith('b') and mn not in('bctr','bctrl','blr'):
            try: tgt=int(op.split(',')[-1],0)
            except: tgt=None
        uncond=mn in('b','blr','bctr')
        if mn=='bl': succ=[i+1]
        elif mn.startswith('b') and mn not in('bctrl',):
            if mn not in('blr','bctr') and tgt in idx: succ.append(idx[tgt])
            if not uncond and i+1<len(ins): succ.append(i+1)
        elif i+1<len(ins): succ=[i+1]
        for j in succ:
            if j not in IN: IN[j]=out; work.append(j)
            else:
                m=(meet(IN[j][0],out[0]),meet(IN[j][1],out[1]))
                if m!=IN[j]: IN[j]=m; work.append(j)
    def fix(work):
        while work:
            i=work.pop(); a,mn,op=ins[i]
            out=step(IN[i],a,mn,op)
            succ=[];tgt=None
            if mn.startswith('b') and mn not in('bctr','bctrl','blr'):
                try: tgt=int(op.split(',')[-1],0)
                except: tgt=None
            uncond=mn in('b','blr','bctr')
            if mn=='bl': succ=[i+1]
            elif mn.startswith('b') and mn not in('bctrl',):
                if mn not in('blr','bctr') and tgt in idx: succ.append(idx[tgt])
                if not uncond and i+1<len(ins): succ.append(i+1)
            elif i+1<len(ins): succ=[i+1]
            for j in succ:
                if j not in IN: IN[j]=out; work.append(j)
                else:
                    m=(meet(IN[j][0],out[0]),meet(IN[j][1],out[1]))
                    if m!=IN[j]: IN[j]=m; work.append(j)
    pre=set(IN)
    # indirect (jump-table) targets: seed unreached block leaders with the meet of the state at every bctr
    bc=[i for i in IN if ins[i][1]=='bctr']
    if bc:
        S=IN[bc[0]]
        for i in bc[1:]: S=(meet(S[0],IN[i][0]),meet(S[1],IN[i][1]))
        # leaders: first unreached instruction after a reached unconditional branch, or any unreached branch target
        changed=True
        while changed:
            changed=False
            for k,(a,mn,op) in enumerate(ins):
                if k in IN: continue
                prev=ins[k-1][1] if k else ''
                is_t=any(k==idx.get(int(o2.split(',')[-1],0)) for (_,m2,o2) in [] )
                if k and (k-1 in IN) and prev in('b','blr','bctr') or True:
                    # a leader if previous instr is an unconditional branch/return or nop padding
                    if k==0 or prev in('b','blr','bctr','nop') or (k-1 not in IN):
                        pass
                # seed the lowest unreached instruction whose predecessor is reached-uncond or unreached nop-run end
            un=[k for k in range(len(ins)) if k not in IN]
            if not un: break
            # seed every unreached instruction that is the target of some branch, or follows an unconditional branch
            tg=set()
            for (_,m2,o2) in ins:
                if m2.startswith('b') and m2 not in('bctr','bctrl','blr'):
                    try: tg.add(idx.get(int(o2.split(',')[-1],0)))
                    except: pass
            seeds=[k for k in un if k in tg or (k>0 and ins[k-1][1] in('b','blr','bctr'))]
            for k in seeds:
                if k not in IN: IN[k]=S; changed=True
            if changed: fix(list(IN.keys())[:0]+seeds)
    out={ins[i][0]:IN[i] for i in IN}
    out['_seeded']={ins[i][0] for i in IN if i not in pre}
    return out
