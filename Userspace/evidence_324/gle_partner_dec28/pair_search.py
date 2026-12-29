import sys,subprocess,os,random,concurrent.futures as cf
D='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gle_partner_dec28/'
rows=[l.rstrip('\n').split('\t') for l in open('/tmp/g_listexec_cur.tsv') if l.strip()]
led={r[1]:r for r in rows}
tgt=['_glAlphaFunc_ListExec','_glBindProgramARB_ListExec','_glClearAccum_ListExec']
static={}
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/GLEngine.tsv'):
    q=l.rstrip('\n').split('\t')
    if not l.startswith('#') and len(q)>7: static[q[1]]=q
for n in tgt:
    if n not in led:
        s=static[n]; led[n]=['9%d'%tgt.index(n),n,s[2][2:],s[4][2:],s[3],'ip','i']
random.seed(3)
cands=[n for n,r in led.items() if r[5]=='ip' and n not in tgt]
random.shuffle(cands); cands=cands[:42]
os.makedirs(D+'pairs',exist_ok=True); open('/tmp/g_empty.spec','w').write('')
hdr='#anchor\t_gliAttachDrawable\t107ad8\t12b470'
def run(job):
    a,b=job; tag='%s_%s'%(tgt.index(a),cands.index(b)); lf=D+'pairs/l_%s.tsv'%tag; out='sd_out/gpairL_%s'%tag
    ra=list(led[a]); ra[6]='i'; rb=list(led[b]); rb[6]='i'
    open(lf,'w').write(hdr+'\n'+'\t'.join(ra)+'\n'+'\t'.join(rb)+'\n')
    subprocess.run(['python3','specdev.py','--spec','/tmp/g_empty.spec','--ledger',lf,'--corpus','gleng','--trials','60','--jobs','1','--env','FLOATARGS PROFILE_GRAPH LISTCTX','--out',out],capture_output=True,cwd='/home/sam/g5logs/g181/emu')
    t=[l.rstrip('\n').split('\t') for l in open('/home/sam/g5logs/g181/emu/'+out+'/table.tsv')][1:]
    r=[x for x in t if x[0]==a][0]
    return a,b,r[1],r[3],r[6],r[7]
with cf.ThreadPoolExecutor(5) as ex:
    for res in ex.map(run,[(a,b) for a in tgt for b in cands]): print('\t'.join(res),flush=True)
