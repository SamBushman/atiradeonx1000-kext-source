# dr_drive.py (runs on the G5): per-case real runs + combined sc/rot controls for one D-row test (fork G)
# usage: python3 dr_drive.py TAG SPECTPL LED GB ROWS(comma) IMP ROTOFF [watchidx,...]
import sys,os,subprocess,re
tag,tpl,led,gb,rows,imp,rotoff=sys.argv[1:8]; widx=[int(x) for x in sys.argv[8].split(',')] if len(sys.argv)>8 and sys.argv[8] else []
home=os.path.expanduser('~/rung3/g181_g1'); os.chdir(home)
cases=[l.rstrip('\n') for l in open('cases_%s.txt'%tag) if l.strip()]
env=dict(os.environ); env.update(IMP=imp,LED=led,GB=gb,FNFUZZ_GCALL_REALHEAP='1',FNFUZZ_ARENA_KB='512',FNFUZZ_GMHEAP_KB='200',ROTNAMES=rows,ROTOFF=rotoff,FNFUZZ_WATCHDUMP='1',FNFUZZ_VERBOSE="0",FNFUZZ_MASKHEAP=os.environ.get('MH',''))
out=[]
def run(spec,outd,mode,n):
    e=dict(env); e['SPEC']=spec; e['OUT']=outd
    subprocess.run(['sh','gc_run.sh',mode,str(n)],env=e,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    return open(outd+'/'+mode+'.out',errors='replace').read()
T=open(tpl).read()
for i,c in enumerate(cases):
    sp='spec_%s_%d.txt'%(tag,i); open(sp,'w').write(T.replace('@@',c))
    od='out_%s_c%d'%(tag,i); subprocess.run(['rm','-rf',od])
    t=run(sp,od,'real',2)
    diff=[m.group(1) for m in re.finditer(r'^DIFF (\S+)',t,re.M)]
    at=[l for l in t.split('\n') if (l.startswith('DIFF ') or l.startswith('AT ')) and l.split()[1] in rows.split(',')]
    st=re.findall(r'stock st=(\d+) r3=([0-9a-f]+).*?rebuilt st=(\d+) r3=([0-9a-f]+)',at[0]) if at else []
    st=[(x[1],x[3]) for x in st]
    w={}
    for m in re.finditer(r'\[([SR]) watch(\d+)\+(\d+) raw ([0-9a-f]+) -> ([0-9a-f]+)\]',t):
        if int(m.group(3)) in widx or m.group(2)!='0': w.setdefault(m.group(1),{})[(m.group(2),int(m.group(3)))]=m.group(4)
    wd=' '.join('%s:%s'%(k,','.join('w%s+%d=%s'%(a[0],a[1],v) for a,v in sorted(d.items())[:12])) for k,d in sorted(w.items()))
    print('CASE %-3d %-48s rows-differing=%s stock/head r3=%s %s'%(i,c[:48],','.join(d for d in diff if d in rows.split(',')) or '-',st[0] if st else '?',wd))
allc='|'.join(cases)
sp='spec_%s_all.txt'%tag; 
# combined: alternatives only usable when the template has a single @@; join with |
open(sp,'w').write(T.replace('@@',allc))
for mode,n in (('real',60),('sc',60),('rot',60)):
    od='out_%s_all'%tag
    if mode=='real': subprocess.run(['rm','-rf',od])
    t=run(sp,od,mode,n)
    d=[m.group(1) for m in re.finditer(r'^DIFF (\S+)',t,re.M) if m.group(1) in rows.split(',')]
    s=re.search(r'^fnfuzz: .*',t,re.M)
    print('ALL',mode,'rows differing:',d or '-', (s.group(0)[:100] if s else 'NO SUMMARY'))
