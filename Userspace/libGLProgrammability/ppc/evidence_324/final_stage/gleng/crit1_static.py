#!/usr/bin/env python3
"""crit1_static.py - GLEngine #324 criterion 1, static check of the rows with no caller / no data word (Dec 15).
Inputs: stock_gleng.bin (thin ppc Mach-O, md5 02f4a285...), stock_gleng.dis (otool -tV of it), callers_gleng.p.tsv (the tool's caller scan), the 17 exports.
Per row: (a) branch targets in the stock disassembly equal to the entry (bl/b/bc*), (b) aligned 32-bit words equal to the entry in every non-__text section (data word), (c) the instruction before the entry (fall-through into it), (d) exported?, then verdict."""
import struct,re,sys,csv
b=open('stock_gleng.bin','rb').read()
assert struct.unpack('>I',b[:4])[0]==0xfeedface
ncmds=struct.unpack('>I',b[16:20])[0]; off=28; secs=[]
for _ in range(ncmds):
    cmd,sz=struct.unpack('>II',b[off:off+8])
    if cmd==1:
        nsec=struct.unpack('>I',b[off+48:off+52])[0]; so=off+56
        for i in range(nsec):
            sn=b[so:so+16].rstrip(b'\0').decode(); sg=b[so+16:so+32].rstrip(b'\0').decode()
            addr,size,fo=struct.unpack('>III',b[so+32:so+44]); typ=struct.unpack('>I',b[so+64:so+68])[0]&0xff
            secs.append((sg,sn,addr,size,fo,typ)); so+=68
    off+=sz
EXPORTS={0x107ad8:'_gliAttachDrawable',0x1250c:'_gliAttachDrawableWithOptions',0x29a4:'_gliChoosePixelFormat',0x107838:'_gliCopyAttributes',0x2d18:'_gliCreateContext',0x2f93c:'_gliDestroyContext',0x2c00:'_gliDestroyPixelFormat',0x2bcc:'_gliDestroyRendererInfo',0x1077e4:'_gliGetAttribute',0x2238:'_gliGetInteger',0x13f4:'_gliGetVersion',0x13c4:'_gliInitializeLibrary',0x2aa8:'_gliQueryRendererInfo',0x1077f0:'_gliSetAttribute',0x2061c:'_gliSetInteger',0x107ae0:'_gliSwapBuffers',0x558f4:'_gliTerminateLibrary'}
words={}   # addr -> list of (section, vmaddr)
for sg,sn,addr,size,fo,typ in secs:
    if (sg,sn)==('__TEXT','__text') or typ in (1,):   # code and zerofill/bss skipped
        continue
    if typ==1: continue
    for i in range(0,size-3,4):
        w=struct.unpack('>I',b[fo+i:fo+i+4])[0]
        words.setdefault(w,[]).append((sn,addr+i))
dis=open('stock_gleng.dis',errors='replace').read().split('\n')
lab={}; pl=None
for l in dis:
    if l.endswith(':') and not l.startswith('0'): pl=l[:-1]
    else:
        m=re.match(r'^([0-9a-f]{8})\t',l)
        if m and pl: lab[int(m.group(1),16)]=pl; pl=None
br={}; prev={}; last=None; insn={}
rx=re.compile(r'^([0-9a-f]{8})\t(\S+)\t?(.*)$')
for l in dis:
    m=rx.match(l)
    if not m: continue
    a=int(m.group(1),16); mn=m.group(2); op=m.group(3)
    insn[a]=(mn,op)
    if mn in ('b','bl','ba','bla') or mn.startswith('b') and re.match(r'^b(c|dnz|dz|eq|ne|lt|gt|le|ge|ns|ns|so|un|ge)',mn):
        t=re.search(r'0x([0-9a-f]+)\s*(;|$)',op)
        if t: br.setdefault(int(t.group(1),16),[]).append((a,mn))
rows=[]; allc={}; byname={}
for l in open(sys.argv[1]):
    r0=l.rstrip('\n').split('\t'); allc[int(r0[2],16)]=(r0[1],r0[0]); byname[r0[1]]=r0[0]
for l in open(sys.argv[1]):
    r=l.rstrip('\n').split('\t'); k=r[0]; m=dict(x.split('=') for x in r[3].split() if '=' in x)
    if k=='UNREFERENCED' or (k=='TAILCALLED_ONLY' and m.get('data_refs')=='0') or k=='READ': rows.append((k,r[1],int(r[2],16),r[3]))
print('rows',len(rows),file=sys.stderr)
out=[]
for k,name,a,note in rows:
    brs=br.get(a,[]); dw=words.get(a,[])
    pi=None
    for d in (4,):
        pi=insn.get(a-d)
    fall = pi is not None and pi[0] not in ('blr','b','bctr','ba') and not (pi[0]=='bctr')
    ex=EXPORTS.get(a,'')
    first=insn.get(a,('?',''))
    if ex: v='exported'
    elif k=='READ': v='FIX (r3 pass-through, branch g324-gleng-fpr-ladders-r3)'
    elif k=='TAILCALLED_ONLY' and len(brs)>0 and a==0x8b68: v='FIX (r3 pass-through, branch g324-gleng-fpr-ladders-r3)'
    elif brs or dw: v='NOT CLOSED: reference found'
    elif fall and (a-4) in lab and lab[a-4] in byname: v='fragment: stock label %s at 0x%x falls into it; parent row %s class %s -> classify with the parent row'%(lab[a-4],a-4,lab[a-4],byname[lab[a-4]])
    elif fall and (a-4) in lab: v='fragment: stock label %s at 0x%x falls into it; parent has NO candidate row (4-byte entry stub) -> the parent\'s r3 comes from this body; parent has %d branch refs and %d data words: NOT CLOSED (not void-by-evidence)'%(lab[a-4],a-4,len(br.get(a-4,[])),len(words.get(a-4,[])))
    elif fall and (a-4) in allc: v='fragment: entered by fall-through from %s (%s, 0x%x); not a separate function, its r3 is the parent\'s -> classify with the parent row'%(allc[a-4][0],allc[a-4][1],a-4)
    elif fall: v='NOT CLOSED: entered by fall-through from 0x%x (no candidate row there)'%(a-4)
    else: v='void-by-evidence'
    out.append((k,name,'0x%x'%a,len(brs),len(dw),'fallthrough_from:%s'%(pi[0] if pi else '-') if fall else 'no_fallthrough(prev=%s)'%(pi[0] if pi else '-'),ex or '-', '%s %s'%first, v))
w=csv.writer(sys.stdout,delimiter='\t',lineterminator='\n'); w.writerow(['class','name','stock_addr','branch_refs','data_word_refs','entered_by_fallthrough','exported','first_insn','verdict'])
for o in out: w.writerow(o)
