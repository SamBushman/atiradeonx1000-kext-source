import sys,subprocess
keys={'throw_logic':0x97c12d90,'throw_domain':0x97c12e18,'throw_invalid':0x97c12ea0,'throw_length':0x97c12f28,'throw_out_of_range':0x97c12fb0,'throw_runtime':0x97c13038,'throw_range':0x97c130c0,'throw_overflow':0x97c13148,'throw_underflow':0x97c131d0,'mutate':0x97c13484,'copy':0x97c1376c,'copy_sub':0x97c13810,'reserve':0x97c145e8,'assign':0x97c14b60,'s_create':0x97c16430,'m_destroy':0x97c165cc,'plus_pc':0x97c16708,'plus_cs':0x97c167c4,'plus_ss':0x97c16848,'repl1':0x97c16a34,'repl2':0x97c16ae4,'repl3':0x97c16b94,'repl4':0x97c16c44,'opnew':0x97c17268,'dalloc':0x97c17424,'calloc_char':0x97c17544,'opnewa':0x97c17b30,'logic_ctor':0x97c17b6c,'runtime_ctor':0x97c17dd4,'set_new_handler':0x97c19050,'set_terminate':0x97c19e98,'set_unexpected':0x97c19f0c}
PSEUDO=['opnew_h','opnew_h2','term_throw','unexp_throw']
mode,lib,out=sys.argv[1:4]
nm=subprocess.run(['ssh','G5','nm '+lib],capture_output=True,text=True).stdout
d={}
for l in nm.split('\n'):
    p=l.split()
    if len(p)==3 and p[1] in 'tT': d.setdefault(p[2],int(p[0],16))
f=open(out,'w')
if mode=='stock':
    f.write('PPParserCreate %x\n'%d['_PPParserCreate'])
    for k,a in keys.items(): f.write('%s %x\n'%(k,a))
    f.write('ctor_cstr %x\n'%0x97c13970)
    for k in PSEUDO: f.write('%s %x\n'%(k,0x97c17268))
else:
    f.write('PPParserCreate %x\n'%d['_PPParserCreate'])
    for k,a in keys.items(): f.write('%s %x\n'%(k,d['_raw_entry_%x'%a]))
    f.write('ctor_cstr %x\n'%d['__ZNSsC4EPKcRKSaIcE'])
    for k in PSEUDO: f.write('%s %x\n'%(k,d['_raw_entry_97c17268']))
