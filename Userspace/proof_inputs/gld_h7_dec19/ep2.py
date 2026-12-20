import sys,re,random,os
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Userspace/proof_inputs/gld_h7_dec19'))
import emu_cov_gld as E
S='/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad/'
L=set(int(x,16) for x in open(S+'ep_leaders.txt').read().split())
U=set(int(x,16) for x in open(S+'ep_unhit.txt').read().split())
def build(v,tag):
    """v: dict recs=[{off:val}], syms=[{off:val}], ctx={off:val}, sh={off:val}, ps={off:val}, nslots, used"""
    s='_'+tag; o=[]
    o+=['type EPSLOTS%s 0x1000'%s]+['  set 0x%x 0x01000000'%(0x10+0x28*i) for i in v.get('used',())]
    o+=['type EPHWB%s 0x1000'%s]
    o+=['type EPST%s 0x1000'%s,'  ptr 0x24 EPARR','  ptr 0x54 EPSLOTS%s'%s,'  set 0x58 %d'%v.get('nslots',0),'  ptr 0x1c EPHWB%s'%s]
    for off,val in v.get('ps',{}).items(): o.append('  set 0x%x 0x%x'%(off,val))
    o+=['type EPHW%s 0x40'%s,'  ptr 0x0 EPST%s'%s,'type EPPA%s 0x40'%s,'  ptr 0x0 EPHW%s'%s]
    o+=['type EPRECS%s 0x1000'%s]
    for i,r in enumerate(v['recs']):
        for off,val in r.items(): o.append('  set 0x%x 0x%x'%(0x74*i+off,val))
    o+=['type EPSYMS%s 0x1000'%s]
    for i,y in enumerate(v['syms']):
        for off,val in y.items(): o.append('  set 0x%x 0x%x'%(0x54*i+off,val))
    o+=['type EPSH%s 0x1000'%s,'  ptr 0x0 EPPA%s'%s,'  ptr 0x24 EPARR','  set 0x14 %d'%len(v['recs']),'  ptr 0x18 EPRECS%s'%s,'  ptr 0x20 EPSYMS%s'%s,'  set 0x1c %d'%len(v['syms'])]
    for off,val in v.get('sh',{}).items(): o.append('  set 0x%x 0x%x'%(off,val))
    o+=['type EPCTX%s 0x3000'%s,'  fnqp 0xc 0 EPBUF','  fnqp 0x10 1 EPBUF2','  fnqp 0x14 2 EPBUF2','  fnq 0x18 8 0','  fnq 0x1344 9 0','  set 0x44 0x%x'%v.get('flags',0)]
    for off,val in v.get('ctx',{}).items(): o.append('  set 0x%x 0x%x'%(off,val))
    f=['func extvsPrepareHardwareProgram','  arg 0 ptr EPCTX%s'%s,'  arg 1 ptr EPSH%s'%s]
    return o,f
HDR=['type EPBUF 0x400','type EPBUF2 0x2000','type EPARR 0x400']
def spec(vs):
    t=[];f=[]
    for k,v in enumerate(vs):
        a,b=build(v,'v%d'%k); t+=a; f+=b
    return '\n'.join(HDR+t+f)+'\n'
def cov(v):
    r,ret,c=E.run(spec([v]),0x5f810,'t'); return r,ret,c&L
if __name__=='__main__':
    v=dict(recs=[{0:0x8782,4:1,8:0x8730}],syms=[])
    r,ret,c=cov(v); print(r[:60],ret,len(c),len(c&U))
