import sys, bisect, struct, re
sys.path.insert(0, '.')
import r3live as R
# stock symbols
syms = []
for l in open('/home/sam/g5logs/g181/pl_cmp/with.tsv'):
    p = l.rstrip('\n').split('\t')
    if p[0] == 'GLEngine' and p[2].startswith('0x') and p[3].isdigit(): syms.append((int(p[2], 16), int(p[3]), p[1]))
syms.sort(); sst = [s for s, z, n in syms]
def sowner(a):
    i = bisect.bisect_right(sst, a) - 1
    if i >= 0 and syms[i][0] <= a < syms[i][0] + syms[i][1]: return syms[i][2]
    return '?'
def sstart(a):
    i = bisect.bisect_right(sst, a) - 1
    return syms[i][0] if i >= 0 and syms[i][0] <= a < syms[i][0] + syms[i][1] else None
S = R.Img('../j137/GLEngine_stockcopy', 0x1000, 0x1c0000, sowner); S.owner_start = sstart
H = R.Img('../j137/GLEngine_rebuilt', 0x1000, 0x1d0000, lambda a: 'x')
starts = set(t for t in H.calls if any(k == 'bl' for _, k in H.calls[t]))
for off in range(0, len(H.mem) - 3, 4):
    if H.mem[off:off+4] == b'\x7c\x08\x02\xa6': starts.add(H.lo + off)
hst = sorted(starts)
def hstart(a):
    i = bisect.bisect_right(hst, a) - 1; return hst[i] if i >= 0 else None
H.owner = lambda a: '%x' % (hstart(a) or 0); H.owner_start = hstart
ledgers = {}
for f in ('../j137/ledger.tsv', '../j161/ledger.tsv'):
    for l in open(f):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 6 and not l.startswith('#'): ledgers[p[1]] = (int(p[2], 16), int(p[3], 16))
callee = [('_gleBindRenderbuffer', 0xcd4bc, 0xe7410), ('_gleConvolutionFilter1D', 0xd3be8, 0xee320), ('_gleConvolutionFilter2D', 0xd3cc8, 0xee410)]
exec_names = '''_glAccum_Exec _glAttachObjectARB_Exec _glBegin_Exec _glBindAttribLocationARB_Exec _glBindBuffer_Exec _glBindFramebufferEXT_Exec _glBindProgramARB_Exec _glBindRenderbufferEXT_Exec _glBindTexture_Exec _glClear_Exec _glCompileShaderARB_Exec _glConvolutionFilter1D_Exec _glConvolutionFilter2D_Exec _glCopyColorTable_Exec _glCopyPixels_Exec _glDeleteBuffers_Exec _glDeleteFencesAPPLE_Exec _glDeleteFramebuffersEXT_Exec _glDeleteObjectARB_Exec _glDeleteProgramsARB_Exec _glDeleteQueries_Exec _glDeleteVertexArraysEXT_Exec _glDetachObjectARB_Exec _glDisableVertexAttribArrayARB_Exec'''.split()
tot = {}
out = open('r3live_report.txt', 'w')
def P(*a):
    s = ' '.join(str(x) for x in a); print(s); out.write(s + '\n')
for img, tag, tg in ((S, 'stock', [(n, s) for n, s, h in callee]), (H, 'head', [(n, h) for n, s, h in callee])):
    for n, t in tg:
        rep = []; chase(img := img, t, 4, {t}, rep, n) if False else R.chase(img, t, 4, {t}, rep, n)
        P('==', tag, n, hex(t), 'direct call sites:', len(img.calls.get(t, [])), 'live/unknown findings:', len(rep))
        for r in rep: P('   ', r)
for tag, img, idx in (('stock', S, 0), ('head', H, 1)):
    nl = 0; nsites = 0
    for n in exec_names:
        if n not in ledgers: P('  (no ledger entry for %s)' % n); continue
        t = ledgers[n][idx]; sites = img.calls.get(t, []); nsites += len(sites)
        rep = []; R.chase(img, t, 4, {t}, rep, n)
        P('==', tag, n, hex(t), 'direct call sites:', len(sites), 'findings:', len(rep))
        for r in rep: P('   ', r)
        nl += len(rep)
    P('TOTAL', tag, 'void Exec entries audited:', len(exec_names), 'call sites', nsites, 'findings', nl)
