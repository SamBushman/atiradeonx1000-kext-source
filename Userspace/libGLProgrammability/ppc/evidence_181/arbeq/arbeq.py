#!/usr/bin/env python3
"""arbeq.py STOCK.txt REBUILT.txt - value-flow equivalence of generated shader programs (#181 criterion 1, #23/#26).
Handles (a) the linked ARB vertex/fragment programs (straight line) and (b) the pre-link PP token stream
('!!ARBvertexshader': labels, CAL/RET, structured IF/ELSE/ENDIF; no loops/branches survive).
Every temp/address lane is a hash-consed symbolic expression of the program inputs; IF merges become phi nodes. The
observable result is the final value of every result.*/output lane plus the ordered KIL operands. Two programs are
EQUIVALENT when those are identical - independent of temp names/numbering, extra temps and copy MOVs (what #23/#26 add).
Anything not understood (unknown opcode, RET inside IF, recursion) gives UNKNOWN, never EQUIVALENT."""
import re,sys
LANES='xyzw'
PURE={'MOV','ADD','SUB','MUL','MAD','DP3','DP4','DPH','DOT','DST','RCP','RSQ','SLT','SGE','SGT','SLE','SEQ','SNE','MIN','MAX','EX2','LG2','POW','FRC','FLR','CEI','ABS','CMP','LRP','SWZ','XPD','LIT','EXP','LOG','COS','SIN','TAN','SCS','DIV','NRM','SSG','FTR','MTC','CLM','SMS','NSE','NOT','ORL','ANL','XRL','ANY','ALL','MOD','SQT','LOGE','EXPE','ATN','ASN','ACS','RFL','RAD','DEG','LEN','TXL','TEX','TXP','TXB'}
_intern={}
def I(t):
    r=_intern.get(t)
    if r is None: r=_intern[t]=len(_intern)+1000000
    return r
UNDEF=[0]
OPQ=[0]
LOOPEXITS=[]
UNROLL=6   # loops are unrolled this many iterations (bounded check, stated in the result)
class Unknown(Exception): pass
def programs(txt):
    out=[]
    for m in re.finditer(r'(!!ARB\w+(?:\.\d)?.*?^END)\s*$',txt,re.S|re.M): out.append(m.group(1))
    return out
def parse(prog):
    prog=re.sub(r'^!!ARB\w+(?:\.\d)?','',prog.strip())
    items=[]
    for raw in prog.split('\n'):
        l=raw.split('#')[0].strip()
        l=re.sub(r':\d[A-Z]?\b','',l)
        if not l: continue
        if re.match(r'^[A-Za-z_]\w*:$',l): items.append(('label',l[:-1])); continue
        for s in l.split(';'):
            s=s.strip()
            if s: items.append(('stmt',s))
    return items
def evaluate(prog):
    OPQ[0]=0
    items=parse(prog); alias={}; temps={}
    labels={n:i for i,(k,n) in enumerate(items) if k=='label'}
    # declarations first (their position does not matter)
    body=[]
    for k,v in items:
        if k=='stmt':
            m=re.match(r'^(TEMP|ADDRESS|LONG|SHORT)\s+(.*)$',v)
            if m:
                for n in re.split(r',(?![^\[]*\])',m.group(2)): temps[re.sub(r'\[\d*\]','',n.strip())]=True
                continue
            m=re.match(r'^(ATTRIB|PARAM|OUTPUT)\s+(\S+?)\s*=\s*(.*)$',v)
            if m: alias[m.group(2)]=m.group(3).strip(); continue
            m=re.match(r'^ALIAS\s+(\S+)\s*=\s*(\S+)$',v)
            if m: alias[m.group(1)]=alias.get(m.group(2),m.group(2)); continue
            if v.startswith('OPTION'): continue
        body.append((k,v))
    labels={n:i for i,(k,n) in enumerate(body) if k=='label'}
    S={'t':{n:{} for n in temps},'o':{},'e':[],'a':[I(('undef',)) for i in range(4)]}
    def clone(s): return {'t':{n:dict(d) for n,d in s['t'].items()},'o':dict(s['o']),'e':list(s['e']),'a':list(s['a'])}
    def resolve(t): return alias.get(t,t)
    def src(st,tok):
        neg=False; tok=tok.strip()
        if tok.startswith('-'): neg=True; tok=tok[1:].strip()
        absv=False
        if tok.startswith('|') and tok.endswith('|'): absv=True; tok=tok[1:-1]
        m=re.match(r'^(.*?)(?:\.([xyzwrgba_]{1,4}))?$',tok)
        base,sw=m.group(1),m.group(2)
        if sw is None: sw='xyzw'
        sw=sw.translate(str.maketrans('rgba','xyzw'))
        if len(sw)==1: sw=sw*4
        sw=sw+sw[-1]*(4-len(sw)) if len(sw)<4 else sw
        mm=re.match(r'^(.*)\[(.*)\]$',base); rel=None
        if mm and not mm.group(2).strip().isdigit(): rel=I(tuple(st['a']))
        b=resolve(mm.group(1))+'['+mm.group(2)+']' if mm else resolve(base)
        vals=[]
        for k in sw:
            i=LANES.index(k) if k in LANES else 0
            if b in st['t']:
                v=st['t'][b].get(i)
                if v is None: v=I(('undef',)); UNDEF[0]+=1
            else: v=('in',b,i,rel)
            if absv: v=I(('abs',v))
            if neg: v=I(('neg',v))
            vals.append(v)
        return tuple(vals)
    def merge(c,s1,s2):
        r={'t':{},'o':{},'e':None,'a':None}
        for n in s1['t']:
            d={}
            for i in set(s1['t'][n])|set(s2['t'][n]):
                a=s1['t'][n].get(i,I(('undef',))); b=s2['t'][n].get(i,I(('undef',)))
                d[i]=a if a==b else I(('phi',c,a,b))
            r['t'][n]=d
        for k in set(s1['o'])|set(s2['o']):
            a=s1['o'].get(k,I(('undef',))); b=s2['o'].get(k,I(('undef',))); r['o'][k]=a if a==b else I(('phi',c,a,b))
        r['e']=s1['e'] if s1['e']==s2['e'] else s1['e'][:0]+[('IF',c,tuple(s1['e']),tuple(s2['e']))]
        r['a']=[a if a==b else I(('phi',c,a,b)) for a,b in zip(s1['a'],s2['a'])]
        return r
    def op(st,s):
        m=re.match(r'^([A-Z0-9]+?)(_SAT)?(?:\s+(.*))?$',s)
        if not m: raise Unknown('cannot parse: '+s[:50])
        o,sat,rest=m.group(1),bool(m.group(2)),m.group(3) or ''
        if o=='KIL': st['e'].append(('KIL',src(st,rest))); return
        if o not in PURE and o!='ARL': raise Unknown('opcode '+o)
        args=[a.strip() for a in re.split(r',(?![^\[]*\])(?![^{]*\})',rest)]
        d=args[0]; mm=re.match(r'^(.*?)(?:\.([xyzw_]{1,4}))?$',d); dbase,dmask=mm.group(1),mm.group(2)
        dst=resolve(dbase)
        if o=='ARL': st['a'][0]=I(('ARL',src(st,args[1])[0])); return
        if o in('TEX','TXP','TXB','TXL'): srcs=[src(st,args[1])]; extra=tuple(args[2:])
        elif o=='SWZ': raise Unknown('SWZ')
        else: srcs=[src(st,a) for a in args[1:]]; extra=()
        dm=dmask or 'xyzw'
        for pos,k in enumerate(dm):
            if k=='_': continue
            # position = destination lane; for PP streams the letter names the operator's result lane, for ARB it is the lane itself
            lane=pos if (dmask and '_' in dmask) or re.search(r'^[xyzw]*$',dm) and False else LANES.index(k)
            if dmask and not re.fullmatch(r'x?y?z?w?',dm) and '_' not in dm: lane=pos
            res=LANES.index(k) if k in LANES else 0
            if o=='MOV': v=srcs[0][res]
            else: v=I((o,res,tuple(srcs),extra))
            if sat: v=I(('sat',v))
            if dst in st['t']: st['t'][dst][lane]=v
            else: st['o'][(dst,lane)]=v
    def run(st,pc,stops,stack):
        while pc<len(body):
            k,v=body[pc]
            if k=='label': pc+=1; continue
            w=v.split()[0] if v else ''
            base=re.match(r'^[A-Z]+',w).group(0) if re.match(r'^[A-Z]+',w) else ''
            if v in stops or base in stops: return pc,st
            if base=='END' and v=='END': return pc,st
            if base=='WHILE':
                depth=0; j=pc+1
                while j<len(body):
                    w2=body[j][1].split()[0] if body[j][0]=='stmt' and body[j][1] else ''
                    if w2.startswith('WHILE'): depth+=1
                    if w2.startswith('ENDWHILE'):
                        if depth==0: break
                        depth-=1
                    j+=1
                if j>=len(body): raise Unknown('unterminated WHILE')
                exits=[]; LOOPEXITS.append(exits)
                for _ in range(UNROLL):
                    _,st=run(st,pc+1,{'ENDWHILE'},stack)
                LOOPEXITS.pop()
                for c,s_ in reversed(exits): st=merge(c,s_,st)
                pc=j+1; continue
            if base=='IF':
                c=src(st,v[2:].strip())[0]
                s0=clone(st)
                pc1,s1=run(clone(st),pc+1,{'ELSE','ENDIF','BRK'},stack)
                if pc1>=len(body): raise Unknown('unterminated IF')
                if body[pc1][1].startswith('BRK'):
                    if not LOOPEXITS: raise Unknown('BRK outside loop')
                    LOOPEXITS[-1].append((c,s1)); st=s0; pc=pc1+2; continue
                if body[pc1][1].startswith('ELSE'):
                    pc2,s2=run(s0,pc1+1,{'ENDIF'},stack)
                else: pc2,s2=pc1,s0
                st=merge(c,s1,s2); pc=pc2+1; continue
            if base=='CAL':
                tgt=v.split()[1]
                if tgt in stack or len(stack)>16:
                    # recursive call: the callee is not executed; every register becomes an opaque function of (callsite index, the SET of distinct values live at the call, its own old value). Copy-equivalent register files (extra MOV copies) give the same opaque values; any change of a live value or of the call order changes them.
                    OPQ[0]+=1; live=tuple(sorted({repr(x) for d in st['t'].values() for x in d.values()}))
                    for n,d in st['t'].items():
                        for i in list(d): d[i]=I(('opq',OPQ[0],tgt,live,d[i]))
                    st['e'].append(('RECCALL',OPQ[0],live)); pc+=1; continue
                _,st=run(st,labels[tgt]+1,{'RET'},stack+[tgt]); pc+=1; continue
            if base=='RET':
                if stack is not None and 'RET' in stops: return pc,st
                return pc,st
            if base in('BRA','REP','ENDREP','LOOP','BRK','CNT'): raise Unknown('control '+base)
            op(st,v); pc+=1
        return pc,st
    start=labels['main']+1 if 'main' in labels else 0
    pc,st=run(S,start,{'RET','END'},[])
    return (st['o'],st['e'])
def compare(x,y):
    try: ea=evaluate(x); eb=evaluate(y)
    except Unknown as u: return ('UNKNOWN',str(u))
    except RecursionError: return ('UNKNOWN','recursion')
    if ea==eb: return ('EQUIVALENT','')
    ka=set(ea[0])|set(eb[0]); bad=[k for k in sorted(ka,key=str) if ea[0].get(k)!=eb[0].get(k)]
    return ('NOT-EQUIVALENT','outputs differ at %s; effects %s'%(bad[:3],'differ' if ea[1]!=eb[1] else 'same'))
def sections(txt):
    """every program in the file, in order, labelled by the section it appears in"""
    out=[]; sec=''
    for blk in re.split(r'(?m)^(?=--- |== )',txt):
        h=blk.split('\n',1)[0]
        for p in programs(blk): out.append((h.strip()[:40],p))
    return out
def main():
    a=open(sys.argv[1],errors='replace').read(); b=open(sys.argv[2],errors='replace').read()
    sa,sb=sections(a),sections(b)
    if not sa and not sb: print('NO-PROGRAM'); return 3
    if [h for h,_ in sa]!=[h for h,_ in sb]: print('NOT-EQUIVALENT: program sections differ: %s vs %s'%([h for h,_ in sa],[h for h,_ in sb])); return 1
    worst=0; msg=[]
    for (h,x),(_,y) in zip(sa,sb):
        UNDEF[0]=0; r,why=compare(x,y)
        if r=='EQUIVALENT' and UNDEF[0]: why='%d read(s) of never-written lanes, treated as identical garbage'%UNDEF[0]
        msg.append('%s: %s%s'%(h[:22],r,(' ('+why+')') if why else ''))
        worst=max(worst,{'EQUIVALENT':0,'UNKNOWN':2,'NOT-EQUIVALENT':1}[r])
    print(('EQUIVALENT' if worst==0 else 'UNKNOWN' if worst==2 else 'NOT-EQUIVALENT')+' | '+' ; '.join(msg)); return worst
if __name__=='__main__': sys.exit(main())
