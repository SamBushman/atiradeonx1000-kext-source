#!/usr/bin/env python3
"""G Dec 28: emulator partner search for spec46 rows whose next-row (f-twin) partner gives rot DT 0. usage partner_search.py ROW CAND,CAND,..  -> prints row cand rot_dt rot_both_normal stock-normal"""
import sys,subprocess,os,re
D='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/'
led={l.split('\t')[1]:l.rstrip('\n') for l in open(D+'retype216_dec28/ledger_46.tsv') if not l.startswith('#')}
row=sys.argv[1]; spec=sys.argv[3] if len(sys.argv)>3 else D+'retype216_dec28/spec46.spec'
for c in sys.argv[2].split(','):
    out='/home/sam/g5logs/g181/emu/sd_out/ps_%s_%s'%(row[3:],c[3:])
    lf='/tmp/ps_%s_%s.tsv'%(row[3:],c[3:])
    open(lf,'w').write('#anchor\t_gliAttachDrawable\t107ad8\t12b470\n'+led[row]+'\n'+led[c]+'\n')
    r=subprocess.run(['python3','specdev.py','--spec',spec,'--ledger',lf,'--corpus','gleng','--trials','60','--jobs','3','--out',out,'--env','ARENA_KB=256','--blocks-s',D+'internal159_dec28/blocks_cf_all.tsv'],cwd='/home/sam/g5logs/g181/emu',capture_output=True,text=True)
    t=[l.split('\t') for l in open(out+'/table.tsv')][1]
    print(row,c,'verdict',t[1],'rot_dt',t[6],'rot_both',t[7],'informative',t[3],flush=True)
