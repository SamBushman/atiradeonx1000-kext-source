#!/usr/bin/env python3
"""ledger_exact.py CORPUS : exact per-row head3xx6->head3xx7 classification using the object files of the two builds
(function offsets inside each .o + per-.o image base solved from the image nm; every .o base is consistent). No lumping, no membership assumption."""
import sys,re,runpy,io,contextlib,collections
corp=sys.argv[1]
CF={'GLDriver':('gld','objnm_gld_r383d.txt','objnm_gld_78b9ceda.txt'),'VA':('va','objnm_va_h6.txt','objnm_va_h7.txt'),'GLEngine':('gleng','objnm_gleng_h6.txt','objnm_gleng_h7.txt'),'libGLProgrammability':('glprog','objnm_glprog_h6.txt','objnm_glprog_h7.txt')}
t,n6,n7=CF[corp][0],CF[corp][1],CF[corp][2]
B='/home/sam/g5logs/g181/h7/'
sys.path.insert(0,B+'objmap')
import objmap as O
sys.argv=['x',corp]
with contextlib.redirect_stdout(io.StringIO()):
    g=runpy.run_path(B+'ledgerdiff/ledger_diff.py')
cmp=g['cmp_extent'];rows=g['rows']
szf=lambda h: (B+'objmap/objsz_%s_%s.txt'%(t,h)) if t in('glprog','va') else None
o6,_=O.load(B+'objmap/'+n6,B+f'dp/nm_{t}_old.txt',szf('h6'));o7,_=O.load(B+'objmap/'+n7,B+f'dp/nm_{t}_new.txt',szf('h7'))
def table(o):
    t_={};ends=[]
    bases=sorted((b,f) for f,(b,L,_) in o.items())
    for f,(b,L,_) in o.items():
        nxtb=[x for x,_ in bases if x>b];
        for k,(off,n) in enumerate(L):
            end=b+L[k+1][0] if k+1<len(L) else (min(nxtb) if nxtb else None)
            t_[n]=(b+off,end,f)
    return t_
t6=table(o6);t7=table(o7)
import subprocess
def demalias(t_):
    names=list(t_)
    dm=subprocess.run(['c++filt'],input='\n'.join(n[1:] if n.startswith('_') else n for n in names),capture_output=True,text=True).stdout.split('\n')
    k=collections.defaultdict(list)
    def fz(x):
        x=x.replace('std::basic_string<char, std::char_traits<char>, std::allocator<char> >','std::string')
        x=x.replace('std::basic_string<char, std::char_traits<char>, pool_allocator<char> >','std::string')
        x=x.replace('~','dtor_')
        return re.sub(r'[^A-Za-z0-9]','',x)
    for n,d in zip(names,dm):
        d0=re.sub(r'\((?:[^()]*|\([^()]*\))*\)(\s*const)?$','',d) if d.endswith(')') or d.endswith('const') else d
        k[re.sub(r'\(.*$','',d).replace('::','__').replace('~','dtor_')].append(n)
        k['FZ:'+fz(d0)].append(n)
    return k
d6=demalias(t6);d7=demalias(t7)
res=[]
CLAIM6=set();CLAIM7=set()
ROWALIAS=[('std__string___M_replace_safe___gnu_cxx____normal_iterator_char_const','__ZNSs15_M_replace_safeIN9__gnu_cxx17__normal_iteratorIPKcSsEEEERSsNS1_IPcSsEES7_T_S8_'),
('std__string___M_replace_safe_char__','__ZNSs15_M_replace_safeIPcEERSsN9__gnu_cxx17__normal_iteratorIS0_SsEES4_T_S5_'),
('std__string___S_construct___gnu_cxx____normal_iterator_char_const','__ZNSs12_S_constructIN9__gnu_cxx17__normal_iteratorIPKcSsEEEEPcT_S6_RKSaIcESt20forward_iterator_tag'),
('std__string___S_construct_char__','__ZNSs12_S_constructIPcEES0_T_S1_RKSaIcESt20forward_iterator_tag'),
('std__vector_TIntermNode__pool_allocator_TIntermNode______M_range_insert','__ZNSt6vectorIP11TIntermNode14pool_allocatorIS1_EE15_M_range_insertIN9__gnu_cxx17__normal_iteratorIPS1_S4_EEEEvS9_T_SA_St20forward_iterator_tag'),
('std____uninitialized_copy_aux___gnu_cxx____normal_iterator_TPoolAllocator','__ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPN14TPoolAllocator11tAllocStateESt6vectorIS3_SaIS3_EEEES8_ET0_T_SA_S9_12__false_type'),
('std____uninitialized_copy_aux___gnu_cxx____normal_iterator_TParameter','__ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10TParameterSt6vectorIS2_14pool_allocatorIS2_EEEES8_ET0_T_SA_S9_12__false_type'),
('std____uninitialized_copy_aux___gnu_cxx____normal_iterator_TTypeLine','__ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9TTypeLineSt6vectorIS2_14pool_allocatorIS2_EEEES8_ET0_T_SA_S9_12__false_type')]
def pick(t_,n,dk,stock):
    for pre,sym in ROWALIAS:
        if n.startswith(pre) and sym in t_ and t_[sym][1]: return t_[sym]
    for c in (n,'lbl_'+n,'_'+n,n[1:] if n.startswith('_') else None,'_raw_entry_%x'%stock if stock else None):
        if c and c in t_ and t_[c][1]:
            (CLAIM6 if t_ is t6 else CLAIM7).add(c); return t_[c]
    c=dk.get(n,[])
    if len(c)==1 and t_[c[0]][1]:
        (CLAIM6 if t_ is t6 else CLAIM7).add(c[0]); return t_[c[0]]
    c=dk.get('FZ:'+re.sub(r'[^A-Za-z0-9]','',n.replace('std__string','stdstring')),[])
    if len(c)==1 and t_[c[0]][1]:
        (CLAIM6 if t_ is t6 else CLAIM7).add(c[0]); return t_[c[0]]
    return None
for n,r in rows.items():
    try: stk=int(r[2],16)
    except Exception: stk=None
    x6=pick(t6,n,d6,stk);x7=pick(t7,n,d7,stk)
    if x6 and x7:
        a6,e6,f6=x6;a7,e7,f7=x7
        c,why=cmp(a6,e6,a7,e7)
        res.append((n,c,hex(a6),hex(a7),e6-a6,why+' [exact: obj %s]'%f6.split('/')[-1]))
    else:
        res.append((n,'not-in-objs','','','', 'no corpus object symbol in h6/h7 build (crt/stub code from toolchain; not a function of the corpus build)'))
import pickle
pickle.dump((CLAIM6,CLAIM7,t6,t7),open(B+f'objmap/claims_{t}.pkl','wb'))
with open(B+f'objmap/exact_{t}.tsv','w') as f:
    f.write('row\tclass\th6_addr\th7_addr\textent_bytes\tnote\n')
    for r in res: f.write('\t'.join(str(x) for x in r)+'\n')
print(corp,len(res),dict(collections.Counter(r[1] for r in res)))
