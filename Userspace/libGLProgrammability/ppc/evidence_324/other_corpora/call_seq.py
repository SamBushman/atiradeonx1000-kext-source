import re,sys
dis=open(sys.argv[1],errors='replace').read().split('\n'); cfile=sys.argv[2]; rows=[l.split('\t') for l in open(sys.argv[3]) if l.strip()]
ins={}
for l in dis:
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
    if m: ins[int(m.group(1),16)]=(m.group(2),m.group(3))
t=open(cfile,errors='replace').read()
KW=set('if while for switch return sizeof'.split())
for q in rows:
    name,addr,size=q[1],int(q[2],16),int(q[3])
    end=addr+size; seq=[]
    for a in range(addr,end,4):
        if a not in ins: continue
        mn,op=ins[a]
        if mn in('bl','b'):
            m=re.search(r'stub for: (\S+)',op)
            if m: seq.append(m.group(1)+('' if mn=='bl' else ' [TAIL]'))
            else:
                mm=re.match(r'0x([0-9a-f]+)',op)
                if mm:
                    tg=int(mm.group(1),16)
                    if not(addr<=tg<end): seq.append(('0x%x'%tg)+('' if mn=='bl' else ' [TAIL out]'))
                    elif mn=='bl': seq.append('0x%x'%tg)
        elif mn in('bctrl','blrl'): seq.append('indirect')
    m=re.search(r'/\* %s @ 0x%x \(\d+ bytes\) \*/\n(.*?)(?=\n/\* \S+ @ 0x|\Z)'%(re.escape(name),addr),t,re.S)
    body=m.group(1) if m else ''
    body=re.sub(r'/\*.*?\*/','',body,flags=re.S); body=re.sub(r'"(\\.|[^"\\])*"','""',body)
    cs=[x for x in re.findall(r'(?<![\w.>])(_?\w+)\s*\(',body) if x not in KW and x not in('int','char','unsigned','code','undefined4','undefined','void')]
    print('%s %s: stock calls %s'%(name,hex(addr),seq)); print('   C calls  %s'%cs)
