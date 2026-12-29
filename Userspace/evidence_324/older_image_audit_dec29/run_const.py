import sys,csv,collections
sys.path.insert(0,'.')
import const_check as c, emurun as e
IMG={'ea5fcb98':('GLEngine','/home/sam/g5logs/g181/wr_imgs/gleng_ea5fcb98'),'3b8fd502':('GLEngine','/home/sam/g5logs/g181/wr_imgs/gleng_3b8fd502'),'3e00644a':('GLEngine','/home/sam/g5logs/g181/wr_imgs/gleng_3e00644a'),'76ef8913':('VA','/home/sam/g5logs/g181/wr_imgs/va_76ef8913')}
HEAD={'GLEngine':'/home/sam/g5logs/g181/emu/j137/GLEngine_rebuilt','VA':'/home/sam/g5logs/g181/wr_imgs/head_va'}
L={}
def img(p):
    if p not in L: L[p]=e.Img(p,0)
    return L[p]
out=open('old_vs_head_const.tsv','w'); out.write('corpus\tfunction\tcredit_image\told_addr\thead_addr\tloads_compared\tunresolved\tmismatches\tfirst\n')
cnt=collections.Counter()
for l in open('old_vs_head_audit.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='corpus' or q[4] not in IMG: continue
    if q[5] in('UNAVAILABLE-IMAGE','NO-FUNCTION-IN-OLD'): continue
    corp,name,state,ha,m=q[0],q[1],q[2],q[3],q[4]; oa=int(q[6],16); osz=int(q[7])
    r=c.compare(img(IMG[m][1]),oa,osz,img(HEAD[corp]),int(ha,16),osz)
    out.write('\t'.join([corp,name,m,hex(oa),ha,str(r['n']),str(r['unres']),str(r['mismatch']),r['first']])+'\n')
    cnt['mismatch' if r['mismatch'] else 'ok']+=1
print(cnt)
