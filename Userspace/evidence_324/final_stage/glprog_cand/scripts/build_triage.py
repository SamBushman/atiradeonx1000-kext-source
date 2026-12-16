#!/usr/bin/env python3
"""build_triage.py: glprog in-process DIFF rows (F d2dc273e) -> rows for gldptr_triage.tsv (prefix glprog_rz:/glprog_ctx:/glprog_imp:). fork G, Dec 16."""
import json,collections,re,sys,os
D=os.path.expanduser('~/g5logs/g181/gp')
EV='Userspace/evidence_324/final_stage/glprog_cand'
tab={}
for k in ('rz','ctx','imp'):
    for l in open(f'{D}/new_{k}.tsv'):
        f=l.rstrip('\n').split('\t')
        if len(f)>=9 and f[2]=='DIFF': tab[(k,f[0])]=dict(name=f[1],common=f[3],inf=f[4],n14=f[5],ctl=f[6],mm=f[7],rd=f[8])
trials=json.load(open(f'{D}/trials2.json'))
T=collections.defaultdict(list)
for o in trials: T[(o[0],o[1])].append(o)
def mix(k,i):
    c=collections.Counter()
    for o in T[(k,i)]:
        s,r=o[5],o[6]
        if s in(10,11) and r in(10,11): c['both fault']+=1
        elif s in(10,11) and r==0: c['stock faults, rebuilt completes']+=1
        elif r in(10,11) and s==0: c['rebuilt faults, stock completes']+=1
        elif s==0 and r==0: c['both complete, r3/digest differ']+=1
        else: c['status %d/%d'%(s,r)]+=1
    return '; '.join('%d %s'%(v,k2) for k2,v in c.most_common())
def head(k,i):
    t=tab[(k,i)]
    return (f"F table d2dc273e: real_differ {t['rd']} of {t['inf']} informative trials, control_differ {t['ctl']}, mismatch_differ {t['mm']}; the real run lists {len(T[(k,i)])} differing trials ({mix(k,i)}). ")
# REPAIR per-trial results
rep=collections.defaultdict(collections.Counter)
for fn in ('rep1A.tsv','rep1B.tsv'):
    for l in open(f'{D}/{fn}'):
        r=l.rstrip('\n').split('\t')
        if len(r)<5: continue
        m=re.search(r'stock st=(\d+) r3=(\w+) dg=(\w+) \| rebuilt st=(\d+) r3=(\w+) dg=(\w+)',r[3])
        if not m: rep[(r[0],r[1])]['no result']+=1; continue
        s,r3s,dgs,rs,r3r,dgr=m.groups()
        if s=='0' and rs=='0': cl='complete in both, equal' if (r3s,dgs)==(r3r,dgr) else 'complete in both, DIFFER'
        elif s=='14' or rs=='14': cl='timeout (st 14)'
        elif s in('10','11') and rs in('10','11'): cl='both still fault'
        else: cl='other %s/%s'%(s,rs)
        rep[(r[0],r[1])][cl]+=1
def repl(k,i):
    c=rep.get((k,i))
    if not c: return ''
    return 'FNFUZZ_REPAIR rerun of each differing trial (fnfuzz_cov_pf, SEEDOFF=trial): '+', '.join('%d %s'%(v,k2) for k2,v in c.most_common())+'. '
rows=[]
def add(k,i,verdict,ev,state): rows.append((f"glprog_{k}:{i} {tab[(k,i)]['name']}",verdict,head(k,i)+ev,state))
GP="gdb ONE-mode census (scripts/census.sh, data/census.tsv): "
# ---- rz
add('rz','81','harness effect (wild store into an address that is mapped in one child only)',
 "One differing trial (41): stock st=10 (EA 0x02874fe1 INVALID_ADDRESS, stw r0,4(r2): head=*(ts+8) is wild), rebuilt st=0. FNFUZZ_ONERUN + FNFUZZ_MAPZERO=02874000 (data/mz_81.out): stock st=0 r3 50001a78 digest eae8fec9 = rebuilt st=0 r3 50001a78 digest eae8fec9. ",
 'closed (proven: mapzero equalisation, 1 of 1 differing trial)')
add('rz','225','harness effect (wild store into the stock image; guard/protection asymmetry #327/#328), reasoned, not proven',
 GP+"trial 94: both images store (stw rX,12(r2)) to the SAME address 0x97baf2b4, which is inside the stock image's text (KERN_PROTECTION_FAILURE in both ONE-mode runs). In the forked runs the stock child's text is probably made copy-on-write writable by the harness guard (vm_protect COPY, #328) so the stock store would succeed and the stock faults later (st 11) while the rebuilt child's store hits the read-only stock text (st 10). Digests equal. The address cannot be zero-mapped (shared region), so no mapzero proof. ",
 'closed for the observed trial (both fault, digest equal); equivalence past the fault not shown')
add('rz','254','verdict-script artefact (r3 of a double-returning function)',
 "The ledger return type is d (iiidddddddddddd): in the mode-0 run r3 is a leftover register, the harness itself scores these trials AT (agree: digest equal, f1 compared in mode 1) and lists no DT line; inproc_verdicts.py compares r3 for every non-void row, so the single differing trial (r3 only, st 0/0, digest equal) is the script's, not the harness'. ",
 'closed (script artefact; mode-1 f1 agrees on all trials)')
add('rz','259','harness effect (both fault; order of two wild float loads), reasoned, not proven',
 GP+"trial 147: both fault in the same function with the same base r6=0xfffffffb: stock lfs f12,8(r6) EA 3 (PROTECTION), rebuilt lfs f0,4(r6) EA 0xffffffff (INVALID): the two images load different members of the same wild object first. "+repl('rz','259'),
 'closed for the observed trials (both fault, digests equal); equivalence past the fault not shown')
add('rz','295','stock-driver-bug #321 (known, no code change)',
 "Both differing trials (4, 93): the byte index read from record+4 is 37 and 38 (arena words via gdb at the stock entry), i.e. offset 8+idx = 45/46 >= 36 = the 0x24-byte descriptor copy; the function reads its own uninitialised frame past the copy in both images (stock r1+0x40 layout reproduced in the head, part_015.c). r3 differs at stock-fill 0/5a5a5a5a and equal-fill 5a5a5a5a / c3c3c3c3 (2 DT of 150 in all three runs): the words past the copy are not a stack-fill word but frame/caller content. Domain split over all 150 trials (data/census4.tsv, idx = word at record+4 read at the stock _exit): idx 0..27 (inside the 36-byte copy) 46 of 46 agree; idx >= 28 or negative: 102 agree and 2 differ (the two above). ",
 'closed (documented #321: stock-driver-bug, uninitialised frame read present in the stock; not a rebuilt-only defect)')
add('rz','431','harness effect (both fault; evaluation order of two wild loads), proven on trial 2 and by 15/15 fault-class',
 "All 15 differing trials fault in both images, digests equal. Trial 2 by gdb: stock lwz r2,16(r3) with r3=0 (EA 0x10, PROTECTION) first; rebuilt lwz r0,16(r4) with r4=0x59905794 (INVALID) first; both operands of RegisterCanMerge(a,b) are bad pointers and each image touches them in the opposite order (same two loads, different instruction order). The census samples 8 trials: the same pair of sites each time. "+repl('rz','431'),
 'closed (every differing trial faults on both sides, digests equal); equivalence past the fault not shown')
add('rz','491','harness effect (both fault; order of two wild string-rep loads), reasoned, not proven',
 GP+"8 of the 38 differing trials sampled: stock lwz r10,-12(r1x) vs rebuilt lwz r11,-12(r2x): the rep-length word of this string vs the argument string, in opposite order. "+repl('rz','491'),
 'closed for the observed trials (all 38 fault on both sides, digests equal); equivalence past the fault not shown')
add('rz','542','deliberate (D28, #225: _S_refill bounds fix)',
 "Domain proof from the real run (106 distinct differing trials, AT/DT lines): all have n = arg0 equal to 0 or above 128 (n==0: 32, n>128 incl. >2^31: 74); the trials with n in 1..128 agree 44 of 44. Where the stock completes (15 trials) the rebuilt returns NULL (r3=0) as D28 states; where the stock faults/aborts (SIGBUS 32, SIGSEGV 22, SIGABRT 37 trials) the rebuilt completes (st 0). ",
 'closed (deliberate D28; domain n==0 or n>128 matches the deviation exactly)')
add('rz','543','deliberate (consequence of D28, #225)',
 "All 23 differing trials have newSz = arg2 = 0 (reallocate(p, oldSz, 0) -> allocate(0) -> _S_refill(0)); newSz 1..128: 43 of 43 agree, newSz>128: 70 of 70 agree; newSz==0: 23 differ, 14 agree (both fault alike). Trial 0 by gdb: stock allocate -> _S_refill crashes (PROTECTION, NULL); rebuilt _S_refill returns NULL (D28) -> allocate throws std::bad_alloc -> terminate -> abort (SIGABRT, st 6). ",
 'closed (deliberate D28 consequence)')
add('rz','619','harness effect (guard asymmetry #327: indirect call through a wild vtable slot), reasoned, not proven',
 GP+"trials 30, 76: both images jump to pc 0 (KERN_PROTECTION_FAILURE at 0x0, no handlers, no guard) at the call **(*(*entry)+0x38). In the forked runs the rebuilt child has the harness guard on indirect calls (status 31 = guard hit) while the stock text cannot be guarded (#327), so stock st=10 / rebuilt st=31 for the same wild call; digests equal. ",
 'closed (both reach the same wild indirect call; digests equal; status 31 is the harness guard)')
add('rz','656','harness effect (both fault; order of two wild loads), reasoned, not proven',
 GP+"8 of 28 sampled: both fault at the same string-append site (std::basic_string<char,..,pool_allocator>::append), signals differ. "+repl('rz','656'),
 'closed for the observed trials (28 of 28 fault on both sides, digests equal); equivalence past the fault not shown')
add('rz','664','harness effect (both fault; order of two wild loads), reasoned, not proven',
 GP+"8 of 8 trials: both fault in std::basic_string<..>::_M_mutate, stock SIGSEGV / rebuilt SIGBUS in all 8. "+repl('rz','664'),
 'closed for the observed trials (8 of 8 fault on both sides, digests equal); equivalence past the fault not shown')
add('rz','672','harness effect (both fault; order of two wild loads), reasoned, not proven',
 GP+"2 of 2: std::vector<TParameter,pool_allocator>::_M_insert_aux faults in both, stock EA 0/3 (PROTECTION) vs rebuilt EA 0xfffffffc/0xffffffff (INVALID). "+repl('rz','672'),
 'closed for the observed trials (2 of 2 fault on both sides, digests equal); under FNFUZZ_REPAIR both trials run to the end in both images with equal results')
# ---- ctx / imp pairs
for k,i,nm in (('ctx','73','_lBuildFloatValue'),('imp','71','_lBuildFloatValue')):
    add(k,i,'verdict-script artefact (r3 of a double-returning function)',
     "Ledger return type d (iii->d): every differing trial is r3 only, status 0/0, digest equal, mode 0. In mode 0 r3 is not the return value (stock r3 = its incoming arg0, rebuilt r3 = another leftover); the harness scores all of them AT (agree) and prints no DT line for the row; mode 1 (f1) agrees in every trial. inproc_verdicts.py compares r3 for every non-void row. ",
     'closed (script artefact)')
for k,i in (('ctx','95'),('imp','93')):
    add(k,i,'harness effect (both fault; order of two wild string-rep loads), reasoned, not proven',
     GP+"sampled trials: stock lwz r2,-12(r9) vs rebuilt lwz r0,-12(r10) in TInfoSinkBase::append(const string&): the rep-length of this' string vs the argument string, opposite order. "+repl(k,i),
     'closed for the observed trials (every differing trial faults on both sides, digests equal); equivalence past the fault not shown')
for k,i in (('ctx','156'),('imp','135')):
    add(k,i,'harness effect (wild table index read from image data), proven by the domain split',
     "GetSymbolTable(languageIndex) returns SymbolTables[languageIndex]; the table has 4 slots (stock a7b7e7fc..a7b7e808, loop bound a7b7e809). Over the real runs: index 0..3 agree in all trials ("+('51' if k=='ctx' else '49')+" of "+('51' if k=='ctx' else '49')+"); every differing trial ("+('19' if k=='ctx' else '24')+") has index >= 4 (min "+('1024' if k=='ctx' else '529')+"), the load lwzx r3,r2,r0 reads past the table into whatever follows in each image (stock EA a7b80cd8.. INVALID, rebuilt reads mapped memory). ",
     'closed (proven: in-range indices agree, all differences out of range)')
for k,i in (('ctx','214'),('imp','175')):
    add(k,i,'harness effect (out-of-contract flag value used as an index into a local array), reasoned, not proven',
     "Binding::GetString indexes formatStrings[IsClientRequest()] (8-byte local array, IsClientRequest = *(this+0x2c), 0/1 for a real Binding). In all 45 differing trials of the two rows (data/census3.tsv: word at this+0x2c, S ONE-mode at _exit) the value is >= 6 (never 0/1): the same rlwinm r3,r3,2,0,29; lwzx r3,r3,r24 reads a word above the frame, which differs between the two frame layouts (stock frame 112 bytes/array at r1+64, rebuilt 176/r1+56); the following strlen faults or not accordingly. Disassembly of both functions read (formatStrings pointers are loaded from the image data in both: no stock address literal in the head). ",
     'closed for the observed trials; in-contract values (0/1) were not driven (random arenas never produce them)')
for k,i in (('ctx','220'),('imp','181')):
    add(k,i,'deliberate (D15/D16: #15 column search added to the not-found path)',
     "Every differing trial: stock returns 0xffffffff (not found, no fault); the head faults at lwz r0,12(r29) = found->hash inside the added column-name search loop (FindAttribBindingLocationByName: _bka<C>_<name>_<J> chain walk), which reads hash-chain entries of other buckets that the stock never touches. ",
     'closed (deliberate D15/D16; the added loop on a wild hash table; not mapped trial by trial)')
for k,i in (('ctx','223'),('imp','184')):
    add(k,i,'deliberate (D15/D16: #15 column search added to the not-found path)',
     "Every differing trial: stock returns 0xffffffff, the head faults at lwz r0,12(r30) in the added suffix/column loop of FindClientUniformBindingLocationByName. ",
     'closed (deliberate D15/D16)')
for k,i in (('ctx','224'),('imp','185')):
    add(k,i,'harness effect (both fault / OOB local-array read), reasoned, not proven',
     GP+"BindingTable::GetString walks a wild list: stock faults in Binding::IsClientRequest (lwz r3,44(r3)) or strlen, rebuilt in strlen after the same OOB formatStrings index read as Binding::GetString (row 214/175). "+repl(k,i),
     'closed for the observed trials; equivalence past the fault not shown')
for k,i in (('ctx','229'),('imp','196'),('ctx','230'),('ctx','233')):
    add(k,i,'harness effect (both fault; strlen of a wild string pointer), reasoned, not proven',
     GP+"both images fault in strlen / TInfoSinkBase::append on wild pointers of the table walk; EAs differ (they come from different wild words / evaluation order). "+repl(k,i),
     'closed for the observed trials (every differing trial faults on both sides, digests equal); equivalence past the fault not shown')
for k,i in (('ctx','243'),('imp','212')):
    add(k,i,'deliberate (D15: glGetActiveUniform lookup changed by the #15 backport)',
     "The head's getActiveUniform finds the binding with gl2_reportedUniformAt(*(this+4), index) (one uniform per matrix, part_009.c 3767); the stock walks the list with Binding::GetActiveIndex (lwz r3,32(r3)). The sampled stock-side faults of the differing trials are at that walk (Binding::GetActiveIndex), the sampled head-side faults in strlen (new matrix name split). Wild tables only. ",
     'classified by function-level deviation (D15); the individual differing words are not mapped')
for k,i in (('ctx','245'),('imp','214')):
    add(k,i,'deliberate (D15: glGetActiveAttrib lookup changed by the #15 backport)',
     "As getActiveUniform: head uses gl2_reportedAttribAt(*(this+4), index) + gl2_attribSplit (part_009.c 3875), stock walks with Binding::GetActiveIndex. Digest-differing trials ("+('imp 214 trials 61 and 79' if k=='imp' else 'none in this run')+"): arena diff (data/ar): the stock stored zeros into the out-parameters (lengthOut etc.: stock found a binding in the wild table, r3=1) while the head's lookup returned NULL (nothing stored, r3=0), or the reverse. ",
     'classified by function-level deviation (D15); the individual differing words are not mapped')
for k,i in (('ctx','344'),('imp','333')):
    add(k,i,'harness effect (opcode outside the 113-entry mnemonic table; table read past its end), reasoned, not proven',
     "_ppstreamOpString has 113 entries (0..0x70; rebuilt ebbd4..ebd98). All 7 differing trials (ctx 5 + imp 2, PREDUMP of each) have opcode (word0>>18&0xff) = 253, 238, 208, 188, 241, 208, 240 (all > 0x70). Trial ctx 38 by gdb: table[208] = 0xa7b7c00c (\"\") in the stock, 0x01e072c8 (garbage bytes 01 dd 88..) in the head, matching the arena diff (stock wrote ';' '\\n' and *outLen=2; head wrote 12 garbage bytes + '\\n' and *outLen=13). In-table opcodes were not separately counted. ",
     'closed for the observed trials (domain: opcode >= 0x71); in-table opcodes not separately counted')
for k,i in (('ctx','434'),('ctx','435'),('imp','432')):
    n={'ctx434':'38 of 38','ctx435':'28 of 28','imp432':'8 of 8 sampled'}[k+i]
    add(k,i,'harness effect (both fault; evaluation order of two wild string-rep loads), proven for the sampled trials',
     "std::string::compare faults in both images on every differing trial, digests equal. Census EA decomposition: for "+n+" trials the stock first-fault base (EA minus the -12 displacement) and the rebuilt one are exactly the two arena pointers *(this) and *(str) (data/census2.tsv words at the argument pointers), in swapped order (trial 1 by gdb: stock lwz r30,-12(r3) with r3=0x10 first, rebuilt lwz r0,-12(r4) with r4=0 first). "+repl(k,i),
     'closed (every differing trial faults on both sides, digests equal; bases explained for the sampled trials); equivalence past the fault not shown')
add('ctx','447','harness effect (allocator statics; stock data is read-only in the shared region), reasoned, not proven',
 "One differing trial (24): size=0xfffffffb. gdb ONE-mode: the statics _S_start_free/_S_end_free/_S_heap_size are zero in both images at the start of the child; with them zeroed the stock faults at its first store to its own static (pc 0x97c179ec, EA 0xa7b7bfd4, KERN_PROTECTION_FAILURE: stock __DATA lives in the read-only dyld shared region, #328) while the head proceeds to operator_new(huge) -> std::bad_alloc -> abort (st 6). _S_chunk_alloc is not changed by D28. ",
 'closed for the observed trial; equivalence not shown')
add('imp','118','reasoned, not proven (both fault; digest differs in 1 of 3 trials)',
 GP+"trials 6 and 92: both fault (stock TInfoSinkBase::append -12(r), rebuilt strlen), digests equal. Trial 106: both st 11 but digests differ (stock 5d350175, rebuilt e5234174); the digest is not reproducible across fnfuzz binaries (F343 one-row rerun: 22cdd9c4 vs c4a8fc85, fnfuzz_cov_pf: equal), so the difference was not traced to a store. "+repl('imp','118'),
 'open for trial 106 (digest difference in a both-fault trial not traced); trials 6, 92 closed (both fault)')
add('imp','140','harness effect (both fault; order of two wild accesses), reasoned, not proven',
 GP+"initializeSymbolTable: stock faults in GetSymbolTable (lwzx r3,r2,r0 with a wild language index, EA a7b7f7e4..) in all 8 sampled trials, the head in GetGlobalPoolAllocator (6) or GetSymbolTable (2): the two calls are evaluated in opposite order (GetSymbolTable out-of-range index: row imp 135, proven domain). "+repl('imp','140'),
 'closed for the observed trials (16 of 16 fault on both sides, digests equal); equivalence past the fault not shown')
add('imp','313','harness effect (both fault; order of two wild loads), reasoned, not proven',
 GP+"stock lwz r0,92(r2) vs rebuilt lwz r2,216(r9) in _InterpreterRasterOpMachine_Blending: different members of the same wild state first. "+repl('imp','313'),
 'closed for the observed trials (7 of 7 fault on both sides, digests equal); under FNFUZZ_REPAIR 6 of 7 run to the end in both images with equal results')
hdr='row\tverdict\tevidence\tstate\n'
out=[]
order=[('rz',['81','225','254','259','295','431','491','542','543','619','656','664','672']),('ctx',['73','95','156','214','220','223','224','229','230','233','243','245','344','434','435','447']),('imp',['71','93','118','135','140','175','181','184','185','196','212','214','313','333','432'])]
byrow={r[0].split(' ')[0]:r for r in rows}
for k,ids in order:
    for i in ids:
        key=f'glprog_{k}:{i}'
        r=byrow[key]; out.append('\t'.join([r[0],r[1],r[2].replace('\t',' ').replace('\n',' '),r[3]]))
open(f'{D}/glprog_rows.tsv','w').write('\n'.join(out)+'\n')
print(len(out),'rows')
cnt=collections.Counter(r[1].split(' (')[0] for r in rows); print(cnt)
