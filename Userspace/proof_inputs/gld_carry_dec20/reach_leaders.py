import sys,os,struct
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace/emu'))
import solve_reach as sr
img=sr.Image(sys.argv[1]); 
def word(a):
    for vm,vs,fo,fs,_ in img.segs:
        if vm<=a<vm+vs: return struct.unpack('>I',img.d[fo+a-vm:fo+a-vm+4])[0]
for arg in sys.argv[2:]:
    nm,a=arg.split('='); a=int(a,16)
    lo,hi=img.func_of(a); ins=img.insns(a,min(hi,a+0x8000)); 
    seen=set(); L={a}; jt=[]; work=[a]; tbl=set()
    while work:
        p=work.pop()
        while p in ins and p not in seen:
            seen.add(p); i=ins[p]; m=i.mnemonic; nxt=p+4
            if m=='blr': L.add(nxt); break
            if m=='bctr':
                k=None
                for b in range(1,14):
                    q=ins.get(p-4*b)
                    if q is not None and q.mnemonic.startswith('cmpl'):
                        try: k=int(q.op_str.split(',')[-1].strip(),0); break
                        except: pass
                tb=p+4
                if k is not None:
                    jt.append('%x(%d)'%(tb,k+1))
                    for e in range(k+1):
                        w=word(tb+4*e); t=(tb+w)&0xffffffff; tbl.add(tb+4*e)
                        if t in ins: L.add(t); work.append(t)
                L.add(nxt); break
            if m.startswith('b') and m not in('bl','bla','blrl','bctrl','bdnzl'):
                try: t=int(i.op_str.split(',')[-1].strip(),0)
                except: t=None
                if t is not None and t in ins:
                    L.add(t); work.append(t)
                if m in('b','ba'): L.add(nxt); break
                L.add(nxt)
            elif m in('bl','bctrl','blrl','bdnzl'): L.add(nxt)
            p=nxt
    L={x for x in L if x in seen}
    lo_=min(seen); hi_=max(seen)+4
    print(nm,'extent %x..%x (%d B) code-span; instrs reached %d'%(lo_,hi_,hi_-lo_,len(seen)),'leaders',len(L),'jt',jt or '-'); print(' ',','.join('%x'%x for x in sorted(L)))
