import sys,struct,collections
sys.path.insert(0,'.')
import emurun as e, r3flow
from capstone import *
import os; CORP=os.environ.get('CORP','GLEngine'); I=e.Img(os.environ.get('IMGP','j137/GLEngine_stockcopy'),0); t=I.text[0] if isinstance(I.text,list) else I.text; lo,hi=t
words=struct.unpack('>%dI'%((hi-lo)//4),bytes(I.mem[lo:hi]))
fn=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.split('\t')
    if p[0]==CORP and p[2].startswith('0x'): fn.append((int(p[2],16),p[1]))
fn.sort()
import bisect
def name(a):
    i=bisect.bisect(fn,(a,'~'))-1; return '%s+0x%x'%(fn[i][1],a-fn[i][0])
tg=collections.defaultdict(list)
for k,w in enumerate(words):
    if (w>>26)==18 and not (w&2):
        d=w&0x3fffffc; d=d-0x4000000 if d&0x2000000 else d
        tg[(lo+4*k+d)&0xffffffff].append((k,'bl' if w&1 else 'b'))
for a in map(lambda x:int(x,16),sys.argv[1:]):
    print('==',hex(a),name(a))
    for k,m in tg[a]:
        print(' caller',m,hex(lo+4*k),name(lo+4*k),r3flow.classify(words,lo,k) if m=='bl' else '')
        if m=='bl':
            for j in range(k,k+8):
                g=list(r3flow.md.disasm(struct.pack('>I',words[j]),lo+4*j))
                print('    %x %s %s'%(lo+4*j,g[0].mnemonic,g[0].op_str) if g else '    ?')
