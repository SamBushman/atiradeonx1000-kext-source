import sys
src=sys.argv[1]; s=open(src).read()
a="    for (int q = (k < 8 ? k : 8); q < 8; q++) ia[q] = gen_int();\n"
assert s.count(a)==1
ins=a+'''    /* FNFUZZ_ARGSET="idx:hexval,hexval,..;idx:..": after generation integer argument idx is replaced by a seeded pick from the list (valid-enum rows; fork G Dec 19). Same picks in the stock and rebuilt runs of a trial (rnd32 stream shared). */
    { const char *as = getenv("FNFUZZ_ARGSET"); while (as && *as) { int ix = (int)strtol(as, (char **)&as, 10); if (*as == 58) as++; unsigned vals[64]; int nv = 0; while (*as && *as != 59 && nv < 64) { vals[nv++] = (unsigned)strtoul(as, (char **)&as, 16); if (*as == 44) as++; } if (*as == 59) as++; if (nv && ix >= 0 && ix < 8) ia[ix] = vals[rnd32() % nv]; } }
'''
s=s.replace(a,ins)
b="    if (ngfuncs) apply_graph(c->name, ia, sa);\n"
assert s.count(b)==1
s=s.replace(b,'''    { const char *ss = getenv("FNFUZZ_STACKSET"); if (ss) { char *e; int ix = (int)strtol(ss, &e, 10); if (*e == 58 && ix >= 0 && ix < 16) sa[ix] = (unsigned)strtoul(e + 1, NULL, 16); } }   /* fork G Dec 19: FNFUZZ_STACKSET=idx:hexval sets one caller-stack word (9th+ argument) */
'''+b)
open(sys.argv[2],'w').write(s)
