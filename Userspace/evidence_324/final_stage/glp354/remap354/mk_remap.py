import re,collections,bisect,sys
def nm(p):
    d={}
    for l in open(p):
        f=l.split()
        if len(f)==3 and f[1] in 'tT': d.setdefault(f[2],[]).append(int(f[0],16))
    return d
n230=nm('nm_d230.txt'); n354=nm('nm_b27.txt')
a2n230=collections.defaultdict(list)
for n,al in n230.items():
    for a in al: a2n230[a].append(n)
lead={}
for l in open('/tmp/aud/eh/lead354.tsv'):
    p=l.rstrip('\n').split('\t'); lead[int(p[2],16)]=([int(x,16) for x in p[4].split(',')],p[1])
dis={}
for l in open('/tmp/aud/eh/head_text.txt'):
    m=re.match(r'^([0-9a-f]{8})\t(\S+)\s*(.*)$',l.rstrip('\n'))
    if m: dis[int(m.group(1),16)]=(m.group(2),m.group(3))
allsyms=sorted(a for al in n354.values() for a in al)
def nxt(a):
    i=bisect.bisect_right(allsyms,a); return allsyms[i] if i<len(allsyms) else a+4
CALLS=('bl','bla','blrl','bctrl','bcl','bcctrl','bclrl')
def blocks(start,end):
    reach=set(); st=[start]; lead={start}
    while st:
        a=st.pop()
        while start<=a<end and a not in reach:
            reach.add(a)
            mn,op=dis.get(a,('?',''))
            tgt=re.search(r'0x([0-9a-f]+)\s*$',op)
            t=int(tgt.group(1),16) if tgt else None
            if mn in CALLS:
                if not (mn=='bcl' and t==a+4): lead.add(a+4)
                a+=4; continue
            if mn.startswith('b'):
                uncond = mn in ('b','ba','blr','bctr') 
                if t is not None and not mn.endswith('lr') and not mn.endswith('ctr') and start<=t<end:
                    lead.add(t); st.append(t)
                lead.add(a+4)
                if uncond: break
                a+=4; continue
            a+=4
    return sorted(x for x in lead if x in reach and x<end)
ok=0;bad=[]
for a,(ref,n) in lead.items():
    g=blocks(a,nxt(a))
    if g==ref: ok+=1
    else: bad.append((n,hex(a),len(g),len(ref)))
print('self-check vs H leaders: match',ok,'mismatch',len(bad),bad[:6])
