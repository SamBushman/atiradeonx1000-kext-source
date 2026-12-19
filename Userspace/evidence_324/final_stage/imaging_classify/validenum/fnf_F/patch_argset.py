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
# FNFUZZ_TWICE: second patch (fork G): run the call once before the measured call (same arguments, same ctx), so the function sees state stored by a first call
s=open(sys.argv[2]).read()
c="    if (mode == 0) { unsigned long long r = ((fi_t)fn)(ia[0]"
assert s.count(c)==1
first="    if (mode == 0 && getenv(\"FNFUZZ_TWICE\")) { ((fi_t)fn)(ia[0], ia[1], ia[2], ia[3], ia[4], ia[5], ia[6], ia[7], sa[0], sa[1], sa[2], sa[3], sa[4], sa[5], sa[6], sa[7], sa[8], sa[9], sa[10], sa[11], sa[12], sa[13], sa[14], sa[15], da[0], da[1], da[2], da[3], da[4], da[5], da[6], da[7], da[8], da[9], da[10], da[11], da[12]); }   /* fork G Dec 19: FNFUZZ_TWICE=1 */\n"
s=s.replace(c,first+c); open(sys.argv[2],'w').write(s)
# FNFUZZ_CTXPOKE (fork G): bytes written into the LISTCTX ctx after its construction: "off:val,off:val" hex
s=open(sys.argv[2]).read()
a="        ia[0] = (unsigned)ctx;\n"
assert s.count(a)==1
s=s.replace(a,a+"        { const char *cp = getenv(\"FNFUZZ_CTXPOKE\"); unsigned o, v; int nn; while (cp && *cp && sscanf(cp, \"%x:%x%n\", &o, &v, &nn) == 2) { if (o < 0x8000) ctx[o] = (unsigned char)v; cp += nn; if (*cp == 44) cp++; } }   /* fork G Dec 19 */\n")
open(sys.argv[2],'w').write(s)
