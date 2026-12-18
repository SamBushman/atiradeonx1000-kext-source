import re,sys,collections,bisect
def load(p):
    d={};lab={};cur=None;order=[]
    for l in open(p,errors='replace'):
        m=re.match(r'^([0-9a-f]{8,16})\t(\S+)\t?(.*)$',l.rstrip('\n'))
        if m:
            a=int(m.group(1),16); d[a]=(m.group(2),m.group(3)); order.append(a)
            if cur is not None and lab.get(cur,1) is None: lab[cur]=a
        else:
            m=re.match(r'^(\S+):$',l.strip())
            if m: cur=m.group(1); lab.setdefault(cur,None)
    return d,lab
S,SL=load(sys.argv[1]); H,HL=load(sys.argv[2]); led=sys.argv[3]
sa=sorted(S); ha=sorted(H)
def win(D,A,a,n):
    i=bisect.bisect_left(A,a); return [D[x] for x in A[i:i+n]]
ZERO=('0x0','0','__mh_bundle_header','__mh_dylib_header','__mh_execute_header')
CB=('beq','bne','bgt','blt','ble','bge','beqlr','bnelr','bgtlr','bltlr','belr','bgelr')
def test(ins,stock):
    alias={'r3'}
    for k,(op,args) in enumerate(ins):
        a=[x.strip() for x in args.split(',')]
        if op in('bl','bla','bctrl','blrl'): return False if stock else None
        if op in('mr','or') and len(a)>=2 and a[1] in alias and (op=='mr' or a[-1]==a[1]): alias.add(a[0])
        if op in('cmpwi','cmplwi') and a[-1] in ZERO and (a[-2] in alias or not stock):
            nxt=ins[k+1:k+7]
            if any(j[0].startswith(CB) or j[0] in('beq','bne') for j in nxt): return True
        if op in('mr.','or.') and (a[1] in alias or not stock): return True
        if stock and a and a[0] in alias and op in('lwz','li','addi','lbz','lhz','add','rlwinm','lfs','lfd') : alias.discard(a[0])
    return False
c=collections.Counter(); keeps=[];lacks=[];nohead=[];nostock=[]
for l in open(led):
    r=l.rstrip('\n').split('\t')
    try: a=int(r[0],16); n=r[2]
    except: continue
    c['ledger']+=1
    if a not in S: nostock.append(n); continue
    if not test(win(S,sa,a,16),True): continue
    c['cand']+=1
    h=HL.get(n) or HL.get('_'+n) or HL.get(n.lstrip('_')) or HL.get('_raw_entry_%x'%a) or HL.get('__raw_entry_%x'%a)
    if h is None:
        key=n.replace('__',' ').split()[-1] if '__' in n else n
        cs=[x for x in HL if HL[x] and key in x and not x.startswith('_raw')]
        if len(cs)>=1: h=HL[cs[0]]
    if h is None: nohead.append(n); continue
    (keeps if test(win(H,ha,h,40),False) else lacks).append(n)
print(led.split('/')[1],dict(c),'keeps',len(keeps),'lacks',len(lacks),'nohead',len(nohead),'stock-not-found',len(nostock))
print(' lacks:',lacks); print(' nohead:',nohead[:15]); open('nostock_'+led.split('/')[1]+'.txt','w').write('\n'.join(nostock))
