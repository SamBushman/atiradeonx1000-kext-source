import sys,re,subprocess
# usage: callerstores.py FILE ADDR LEN : report stores d(r1) with d >= framesize (writes into the caller's frame) after the stwu
out=subprocess.run(['python3','macho_ppc_dis.py',sys.argv[1],'dis',sys.argv[2],sys.argv[3]],capture_output=True,text=True).stdout.splitlines()[1:]
fs=None
for l in out:
    m=re.match(r'([0-9a-f]+)\s+(\S+)\s+(.*)',l); a,mn,op=m.groups()
    m2=re.match(r'r1, -(0x[0-9a-f]+)\(r1\)',op)
    if mn=='stwu' and m2 and fs is None: fs=int(m2.group(1),16); print('frame',hex(fs),'at',a); continue
    m3=re.match(r'\S+, (-?0x[0-9a-f]+|-?\d+)\(r1\)$',op)
    if fs and mn.startswith(('st','lm')) and m3 and mn!='stwu':
        d=int(m3.group(1),0)
        if d>=fs and mn.startswith('st'): print('CALLER-FRAME STORE',a,mn,op,'(caller sp+%#x)'%(d-fs))
    if mn=='stmw' and 'r1)' in op and fs is None: pass
