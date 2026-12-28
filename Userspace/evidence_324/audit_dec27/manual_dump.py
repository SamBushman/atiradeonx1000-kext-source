import sys,struct
sys.path.insert(0,'.')
import emurun as e, r3flow
IM={'GLEngine':'j137/GLEngine_stockcopy','GLDriver':'gld/stock_gld','GA':'stk/ga_ATIRadeonX1000GA','VA':'stk/va_ATIRadeonX1000VADriver','libGLProgrammability':'stk/libGLProgrammability.dylib'}
rows=[l.split()[:3] for l in sys.stdin if l.strip()]
cache={}
for c,n,a in rows:
    I=cache.setdefault(c,e.Img(IM[c],0)); ai=int(a,16)
    print('=====',c,n,a)
    # independent brute force over every aligned word of every section (not just text)
    hits=[]
    for s in I.sects:
        sa=int(s[1],16) if isinstance(s[1],str) else s[1]; sz=int(s[2],16) if isinstance(s[2],str) else s[2]
        if sz==0 or s[0] in('__bss','__common'): continue
        b=bytes(I.mem[sa:sa+sz])
        for k in range(0,sz-3,4):
            w=struct.unpack('>I',b[k:k+4])[0]; pc=sa+k
            if (w>>26)==18:
                d=w&0x3fffffc; d=d-0x4000000 if d&0x2000000 else d
                t=d if w&2 else (pc+d)&0xffffffff
                if t==ai: hits.append(('b%s%s'%('l' if w&1 else '','a' if w&2 else ''),pc,s[0]))
            if w==ai: hits.append(('data-word',pc,s[0]))
    for h in hits[:4]:
        print(' HIT',h[0],hex(h[1]),h[2])
        if h[0] in('bl','b'):
            for j in range(0,9 if h[0]=='bl' else 2):
                pc=h[1]+4*j; w=struct.unpack('>I',bytes(I.mem[pc:pc+4]))[0]; g=r3flow.dis1(w,pc)
                print('    %x  %08x %s'%(pc,w,(g.mnemonic+' '+g.op_str) if g else '??'))
    print(' total hits',len(hits),'(bl/b:',sum(1 for h in hits if h[0] in('bl','b')),')')
