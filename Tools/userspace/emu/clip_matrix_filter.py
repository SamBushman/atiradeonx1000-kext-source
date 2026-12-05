# clip_matrix_filter.py MATRIX_OUT - summarises the output of the _gleExecuteClippedVertexArray context matrix (issue #312 criterion 2; Tools/userspace/emu/clip_matrix.sh): verdict counts, and the recorded indirect-call rows
# whose r3..r9 differ after dropping residue (f-registers and r10: the callees take at most 7 arguments) and stack addresses (frame layout)
import re,sys,collections
verd=collections.Counter(); diffs=[]; tags=set(); raw=0
for l in open(sys.argv[1],errors='replace'):
    l=l.rstrip('\n'); p=l.split(' ',1)
    if len(p)<2: continue
    tag,rest=p; tags.add(tag)
    m=re.match(r'\s*_gleExecuteClippedVertexArray\s+(\S+)\s+(.*)',rest)
    if m: verd[m.group(1)]+=1; 
    if m and m.group(1) not in('IDENTICAL','REORDERED'): diffs.append((tag,'VERDICT',rest.strip()[:200]))
    if rest.lstrip().startswith('WILDCALL ') and 'DIFF' in rest:
        raw+=1
        regs=re.findall(r'([rf])(\d+)\*?: (0x[0-9a-f]+|\d+) vs (0x[0-9a-f]+|\d+)',rest)
        real=[]
        for k,n,a,b in regs:
            n=int(n); a=int(a,0); b=int(b,0)
            if k=='f' or n>9: continue                 # callees take r3..r9 (7 args); f-regs and r10 are residue
            if 0x7f000000<=a<0x80000000 and 0x7f000000<=b<0x80000000: continue   # stack addresses (frame layout)
            real.append('%s%d %#x vs %#x'%(k,n,a,b))
        if real: diffs.append((tag,'WILD',rest.strip()[:60]+' :: '+'; '.join(real)))
print('runs',len(tags),'verdicts',dict(verd),'raw wildcall DIFF rows',raw,'after filter',len([d for d in diffs if d[1]=='WILD']))
for d in diffs[:40]: print(*d)
