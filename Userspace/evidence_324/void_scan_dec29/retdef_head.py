#!/usr/bin/env python3
"""retdef_head.py (G, Dec 29): runs retdef.py's exact r3/f1 definedness analysis on the HEAD images of record.
Function table = text symbols of the head image (size = distance to the next text symbol, cap 0x10000), so interprocedural call summaries resolve inside the head image.
usage: retdef_head.py OUT.tsv corpus [corpus...]   (images: see HEAD below, md5-verified in README)"""
import sys,os,bisect
sys.path.insert(0,'/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/retdef_dec28'); sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import retdef as R, emurun as e
D='/home/sam/g5logs/g181/'
HEAD={'GLEngine':D+'emu/j137/GLEngine_rebuilt','GLDriver':D+'emu/gld/h7_gld','libGLProgrammability':D+'wr_imgs/head_glprog','VA':D+'wr_imgs/head_va','GA':D+'wr_imgs/head_ga','libGL':D+'wr_imgs/head_libgl'}
R.STOCK.update(HEAD)
class HA(R.Analyzer):
    def __init__(s,corpus):
        s.corpus=corpus; s.img=R.Img(HEAD[corpus]); s.memo={}; s.inprog=set(); s.fns={}
        I=e.Img(HEAD[corpus],0)
        tx=[(a,b) for n,a,b,*_ in I.sects if n=='__text'] or [(a,b) for n,a,b in [(x[0],x[1],x[2]) for x in I.sects] if n=='__text']
        lo=min(a for a,b in tx); hi=max(a+b for a,b in tx)
        syms={}
        for n,t,a in I.syms:
            if lo<=a<hi: syms.setdefault(a,n)
        addrs=sorted(syms)
        for k,a in enumerate(addrs):
            nxt=addrs[k+1] if k+1<len(addrs) else hi
            s.fns[a]=(syms[a],min(nxt-a,0x10000))
        s.starts=addrs
R.Analyzer=HA
if __name__=='__main__': R.main()
