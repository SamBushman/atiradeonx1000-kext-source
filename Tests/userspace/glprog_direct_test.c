/* glprog_direct_test.c - direct-call differential of exported libGLProgrammability entry points that no shader path calls (issue #181 criterion 2).
 *
 *   glprog_direct_test STOCK REBUILT OUT_DIR        (each image in its own forked child, outputs compared byte for byte; also `--one LIB` to stdout)
 *
 * The functions here are exported (C++ methods and C helpers a GL driver or a linker client could call) but nothing inside the image calls them on a path the
 * shader tests drive. Objects are built with the image's own exported constructors / setters (so the layout is the image's), the function under test is called, and the
 * result plus the object's non-pointer fields are printed. Covered: ParseSymbol::{TrimNameToBase,PopDirectIndex}, ParseOperand::{PopDirectIndex,Clear,operator=},
 * Binding::operator=, BindingTable::GetAttribBindingNameByLocation, TAllocation::checkAllocList, PrintAttribute/PrintParam/PrintOutput/PrintTemp (and their ncpy / scpy /
 * handleDigit helpers), the flex buffer API yy_scan_string / yy_scan_bytes / yy_scan_buffer / yy_switch_to_buffer / yy_delete_buffer and PaParseComment (yyinput),
 * TSymbolTable::copyTable on a real compiled symbol table (TSymbolTableLevel::clone -> TVariable/TFunction copy constructors -> TType::copyType, rb-tree find/erase/copy),
 * TPPStreamCompiler::getTableString through the compiler. */
#include "safe_fork.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/stat.h>

static FILE *out; static void *L;
#define SYM(name) ({ const char *n_ = name; void *s_ = dlsym(L, n_[0] == '_' ? n_ + 1 : n_);   /* nm spelling (`__ZN..`) -> dlsym spelling (one underscore less) */ if (!s_) fprintf(out, "MISSING %s\n", name); s_; })
typedef void *(*vp_t)(void *);                       /* int/void* f(this) */
typedef void *(*vpp_t)(void *, void *);
typedef void *(*vpl_t)(void *, long);
static void words(const char *tag, void *p, int off, int n) {
    unsigned *w = (unsigned *)((char *)p + off); fprintf(out, "%s:", tag);
    for (int i = 0; i < n; i++) { if (w[i] > 0x100000 && w[i] < 0xc0000000u) fprintf(out, " P"); else fprintf(out, " %x", w[i]); }
    fprintf(out, "\n");
}
static void run(const char *lib) {
    L = dlopen(lib, RTLD_NOW | RTLD_LOCAL); if (!L) { fprintf(out, "DLOPEN FAILED %s\n", dlerror()); return; }
    int (*init)(void) = SYM("ShInitialize"); fprintf(out, "init=%d\n", init()); fflush(out);
    /* ---- ParseSymbol */
    { void (*ctor)(void *) = SYM("__ZN11ParseSymbolC1Ev"), (*setname)(void *, const char *) = SYM("__ZN11ParseSymbol7SetNameEPKc"), (*trim)(void *) = SYM("__ZN11ParseSymbol14TrimNameToBaseEv"),
        (*addidx)(void *, unsigned) = SYM("__ZN11ParseSymbol14AddDirectIndexEj"), (*pop)(void *) = SYM("__ZN11ParseSymbol14PopDirectIndexEv");
      static const char *nm[] = { "a.b", "arr[3]", "plain", "x[1].y", "[", ".", "long_name_with_many_characters.field[7].z" };
      for (int i = 0; i < 7; i++) { char *s = calloc(1, 0x64); ctor(s); setname(s, nm[i]); trim(s); fprintf(out, "trim '%s' -> '%s' hash=%u len=%u\n", nm[i], *(char **)(s + 0x14) ? *(char **)(s + 0x14) : "(null)", *(unsigned *)(s + 0x1c), *(unsigned *)(s + 0x20)); fflush(out); }
      for (int n = 1; n <= 5; n += 2) { char *s = calloc(1, 0x64); ctor(s); for (int k = 0; k < n; k++) addidx(s, 10 * (k + 1)); fprintf(out, "popdirect n=%d before:", n); for (int k = 0; k < n; k++) fprintf(out, " %u", (*(unsigned **)(s + 0x18))[k]);
        pop(s); fprintf(out, " | count=%u after:", *(unsigned *)(s + 0x24)); for (int k = 0; k < n; k++) fprintf(out, " %u", (*(unsigned **)(s + 0x18))[k]); fprintf(out, "\n"); fflush(out); } }
    /* ---- ParseOperand */
    { void (*ctor)(void *) = SYM("__ZN12ParseOperandC1Ev"), (*addidx)(void *, unsigned) = SYM("__ZN12ParseOperand14AddDirectIndexEj"), (*addsw)(void *, unsigned char) = SYM("__ZN12ParseOperand10AddSwizzleEh"),
        (*pop)(void *) = SYM("__ZN12ParseOperand14PopDirectIndexEv"), (*clr)(void *) = SYM("__ZN12ParseOperand5ClearEv"); void *(*asg)(void *, void *) = SYM("__ZN12ParseOperandaSERS_");
      char *a = calloc(1, 0x38), *b = calloc(1, 0x38); ctor(a); ctor(b);
      *(unsigned *)a = 3; *(unsigned *)(a + 4) = 5; *(unsigned short *)(a + 0x18) = 0x1234; *(unsigned *)(a + 0x24) = 7; *(unsigned *)(a + 0x28) = 9; *(unsigned *)(a + 0x2c) = 11;
      for (unsigned k = 0; k < 4; k++) { addidx(a, 100 + k); addsw(a, (unsigned char)(k + 1)); }
      words("operand src", a, 0, 14); pop(a); words("operand after pop", a, 0, 14); fprintf(out, "idx0=%u\n", **(unsigned **)(a + 0x1c));
      void *r = asg(b, a); fprintf(out, "assign returns this=%d\n", r == b); words("operand dst", b, 0, 14);
      if (*(unsigned *)(b + 0x20)) fprintf(out, "dst idx0=%u cnt=%u\n", **(unsigned **)(b + 0x1c), *(unsigned *)(b + 0x20)); asg(a, a); words("operand self-assign", a, 0, 14);
      clr(a); words("operand cleared", a, 0, 14); fflush(out); }
    /* ---- Binding, BindingTable */
    { void (*ctor)(void *) = SYM("__ZN7BindingC1Ev"), (*setname)(void *, const char *) = SYM("__ZN7Binding7SetNameEPKc"), (*setloc)(void *, int) = SYM("__ZN7Binding11SetLocationEi"),
        (*setact)(void *, int) = SYM("__ZN7Binding14SetActiveIndexEi"), (*setcli)(void *, int) = SYM("__ZN7Binding16SetClientRequestEb"), (*setbi)(void *, int) = SYM("__ZN7Binding10SetBuiltInEb"),
        (*setty)(void *, int) = SYM("__ZN7Binding13SetOpenGLTypeEt"), (*setdec)(void *, unsigned long) = SYM("__ZN7Binding10SetDecSizeEm"), (*setact2)(void *, unsigned long) = SYM("__ZN7Binding13SetActualSizeEm");
      void *(*asg)(void *, void *) = SYM("__ZN7BindingaSERS_");
      char *a = calloc(1, 0x38), *b = calloc(1, 0x38); ctor(a); ctor(b); setname(a, "binding_name"); setloc(a, 4); setact(a, 2); setcli(a, 1); setbi(a, 1); setty(a, 0x8b52); setdec(a, 3); setact2(a, 5); a[0x34] = 1; a[0x35] = 1;
      words("binding src", a, 0, 14); fprintf(out, "name=%s\n", *(char **)(a + 8)); void *r = asg(b, a); fprintf(out, "assign returns this=%d\n", r == b); words("binding dst", b, 0, 14); fprintf(out, "name=%s\n", *(char **)(b + 8)); asg(b, b); words("binding self", b, 0, 14);
      void (*btc)(void *, unsigned) = SYM("__ZN12BindingTableC1Ej"); int (*ins)(void *, void *) = SYM("__ZN12BindingTable19InsertAttribBindingEP7Binding"); const char *(*byloc)(void *, long) = SYM("__ZN12BindingTable30GetAttribBindingNameByLocationEl");
      char *bt = calloc(1, 0x48); btc(bt, 0x80); static const char *an[3] = { "pos", "col", "tex0" };
      for (int i = 0; i < 3; i++) { char *x = calloc(1, 0x38); ctor(x); setname(x, an[i]); setloc(x, i * 2); setty(x, 0x8b52); setact2(x, 1); setdec(x, 1); fprintf(out, "insert %s -> %d\n", an[i], ins(bt, x)); }
      for (long loc = -1; loc < 7; loc++) { const char *s = byloc(bt, loc); fprintf(out, "attrib name at location %ld: %s\n", loc, s ? s : "(null)"); } fflush(out); }
    /* ---- TAllocation::checkAllocList (empty list) */
    { void (*chk)(void *) = SYM("__ZNK11TAllocation14checkAllocListEv"); chk(NULL); fprintf(out, "checkAllocList(NULL) returned\n"); fflush(out); }
    /* ---- Print helpers (token = binding class in bits 16..19, ordinal) */
    { char *(*pf[4])(unsigned, unsigned) = { SYM("__Z14PrintAttribute14_PPStreamToken"), SYM("__Z10PrintParam14_PPStreamToken"), SYM("__Z11PrintOutput14_PPStreamToken"), SYM("__Z9PrintTemp14_PPStreamToken") };
      static const char *pn[4] = { "PrintAttribute", "PrintParam", "PrintOutput", "PrintTemp" }; static const unsigned ord[] = { 0, 7, 10, 99, 123, 1000, 0xffff, 70000 };
      for (int f = 0; f < 4; f++) for (unsigned cls = 0; cls < 16; cls++) for (int o = 0; o < 8; o += (cls == 0 || cls == 15) ? 1 : 3) {
          unsigned tok = (cls << 16) | (cls * 37 & 0xffff); char *s = pf[f] ? pf[f](tok, ord[o]) : NULL; fprintf(out, "%s(cls %u ord %u) = %s\n", pn[f], cls, ord[o], s ? s : "(null)"); fflush(out); } }
    /* ---- flex buffer API + PaParseComment (yyinput) */
    { void *(*scs)(const char *) = SYM("__Z14yy_scan_stringPKc"), *(*scb)(const char *, int) = SYM("__Z13yy_scan_bytesPKci"), *(*scbuf)(char *, unsigned) = SYM("__Z14yy_scan_bufferPcj");
      void (*sw)(void *) = SYM("__Z19yy_switch_to_bufferP15yy_buffer_state"), (*del)(void *) = SYM("__Z16yy_delete_bufferP15yy_buffer_state"), (*fl)(void *) = SYM("__Z15yy_flush_bufferP15yy_buffer_state");
      int (*pc)(int *, void *) = SYM("__Z14PaParseCommentRiR13TParseContext");
      void *b1 = scs("float x; /* c */"), *b2 = scb("abcdef", 6); char *raw = calloc(1, 32); strcpy(raw, "int y;"); void *b3 = scbuf(raw, 8);   /* 6 chars + 2 NUL */
      void *bb[3] = { b1, b2, b3 }; for (int i = 0; i < 3; i++) { fprintf(out, "buffer %d:", i + 1); if (bb[i]) { unsigned *w = (unsigned *)bb[i]; fprintf(out, " size=%u n_chars=%u own=%u interactive=%u bol=%u fill=%u status=%u chars='%.12s'", w[3], w[4], w[5], w[6], w[7], w[8], w[9], *(char **)(w + 1) ? *(char **)(w + 1) : ""); } fprintf(out, "\n"); }
      fl(b2); fprintf(out, "after flush: n_chars=%u\n", ((unsigned *)b2)[4]);
      sw(b1); static const char *cm[] = { "text\nmore **/ rest", "x*/y", "a**b*/", "\n\n*/" }; int line = 0;
      for (int i = 0; i < 4; i++) { void *b = scs(cm[i]); sw(b); line = 0; int rc = pc ? pc(&line, NULL) : -9; fprintf(out, "PaParseComment('%s') = %d lines=%d\n", cm[i], rc, line); fflush(out); del(b); }
      del(b3); del(b2); del(b1); fprintf(out, "flex buffers deleted\n"); fflush(out); }
    /* ---- TSymbolTable::copyTable on a compiled symbol table, TPPStreamCompiler::getTableString */
    { void *(*mk)(int, int) = SYM("ShConstructCompiler"); int (*comp)(void *, const char *const *, int, int, unsigned) = SYM("ShCompile"); void *(*gst)(int) = SYM("__Z14GetSymbolTablei"); const char *(*gts)(void *) = SYM("__ZN17TPPStreamCompiler14getTableStringEv");
      void (*copy)(void *, void *) = SYM("__ZN12TSymbolTable9copyTableERKS_"); void (*des)(void *) = SYM("ShDestruct");
      /* srcs[0]: struct typed locals / parameters (no uniform structure); srcs[1]: a uniform structure - the backport (#15 members of uniform structures, #24) deliberately changes how its members are bound, so a difference only here is that feature */
      static const char *srcs[2] = { "struct S { vec3 a; float b[2]; mat2 m; }; uniform vec3 ua; varying vec4 v; float f(float x, S s) { return x + s.b[1]; } void main() { S s; s.a = ua; s.b[0] = 1.0; s.b[1] = 2.0; s.m = mat2(1.0); v = vec4(f(ua.x, s)); gl_Position = v; }",
                                     "struct S { vec3 a; float b[2]; mat2 m; }; uniform S u; varying vec4 v; float f(float x, S s) { return x + s.b[1]; } void main() { v = vec4(f(u.a.x, u)); gl_Position = v; }" };
      for (int si = 0; si < 2; si++) { const char *src = srcs[si];
      for (int lvl = 0; lvl <= 3; lvl += 3) {
        void *h = mk(0, 0); const char *s1[1] = { src }; int rc = comp(h, s1, 1, lvl, 0); fprintf(out, "compile source %d level %d rc=%d\n", si, lvl, rc); fflush(out);
        void *st = gst(0); fprintf(out, "symbol table %s\n", st ? "present" : "(null)"); fflush(out);
        if (st && copy) { unsigned *dst = calloc(1, 64); copy(dst, st); fprintf(out, "copyTable: levels=%u nextId=%u src nextId=%u\n", (dst[1] - dst[0]) >> 2, dst[3], ((unsigned *)st)[3]); fflush(out); }
        { void *cobj = ((void *(**)(void *))(*(void ***)h))[2](h); const char *ts = (gts && cobj) ? gts(cobj) : NULL; fprintf(out, "getTableString: %s\n", ts ? ts : "(null)"); fflush(out); }
        { void *cobj = ((void *(**)(void *))(*(void ***)h))[2](h); void *(*slot)(void *) = *(void *(**)(void *))(*(char **)cobj + 0x3c);   /* TPPStreamCompiler vtable slot 0x3c = TCompiler::getNewCompilationAllocator (pop + push of the compiler's pool allocator at +0x10) */
          void *al = slot ? slot(cobj) : NULL; fprintf(out, "getNewCompilationAllocator -> this+0x10: %d\n", al == (char *)cobj + 0x10); fflush(out); }
        des(h); } } }
    { int (*fin)(void) = SYM("ShFinalize"); if (fin) fin(); }
    fprintf(out, "END\n");
}
/* Expected stock-vs-rebuilt differences: intentional OpenGL2 backport behaviour (the rebuilt image keeps it by mandate). Each line is the exact `diff stock rebuilt` line.
 * G1 (#23 d1d95cb8 call result copied to a temporary + #26 d9e9a761 caller/callee temporaries no longer share slots; jointly - control images ctl_c1/c2/c3 each lack it): extra CompilerTemp1.
 * G2 (#15 157e1347 + #24 a61388b1 members of uniform structures are uniforms; control image ctl_c4 = c1 + that reverted gives DIRECT identical): u.a becomes a PP_BIND_PARAM_PROGRAM_LOCAL param, u.* temp listing renumbered.
 * Any diff line not in this list FAILS the test. Proof: Userspace/libGLProgrammability/ppc/evidence_324/direct_test_explained.md */
static const char *const expected_diff[] = {
    "> 22:  (\"gl__CompilerTemp1_GL_FLOAT\" Id: 1 Type: GL_FLOAT)",                                  /* G1 */
    "> 19:  (\"gl__CompilerTemp1_GL_FLOAT\" Id: 1 Type: GL_FLOAT)",                                  /* G1 */
    "> 0: PP_BIND_PARAM_PROGRAM_LOCAL:0",                                                          /* G2 */
    ">     (\"u.a\" Id: 361 Type: GL_FLOAT_VEC3_ARB)",                                              /* G2 */
    "< 15:  (\"u.a\" Id: 361 Type: GL_FLOAT_VEC3_ARB)",                                            /* G2 */
    "< 16:  (\"u.b[0]\" Id: 361 Type: GL_FLOAT Array position: 0 (declared size: 2), Indices:0)",   /* G2 */
    "< 17:  (\"u.b[1]\" Id: 361 Type: GL_FLOAT Array position: 1 (declared size: 2), Indices:1)",   /* G2 */
    "< 18:  (\"u.m\" Id: 361 Type: GL_FLOAT_MAT2_ARB)",                                            /* G2 */
    "> 15:  (\"u.b[0]\" Id: 361 Type: GL_FLOAT Array position: 0 (declared size: 2), Indices:0)",   /* G2 */
    "> 16:  (\"u.b[1]\" Id: 361 Type: GL_FLOAT Array position: 1 (declared size: 2), Indices:1)",   /* G2 */
    "> 17:  (\"u.m\" Id: 361 Type: GL_FLOAT_MAT2_ARB)",                                            /* G2 */
};
int main(int argc, char **argv) {
    if (argc == 3 && !strcmp(argv[1], "--one")) { out = stdout; run(argv[2]); return 0; }
    if (argc < 4) { fprintf(stderr, "usage: glprog_direct_test STOCK REBUILT OUT_DIR | --one LIB\n"); return 2; }
    mkdir(argv[3], 0755); const char *tag[2] = { "stock", "rebuilt" }; int st[2]; char p[2][1100];
    for (int k = 0; k < 2; k++) { snprintf(p[k], sizeof p[k], "%s/%s.txt", argv[3], tag[k]); pid_t pid = fnf_fork(__FILE__, __LINE__, 0, 0);
        if (pid == 0) { alarm(120); out = fopen(p[k], "w"); setvbuf(out, NULL, _IOFBF, 1 << 16); run(argv[1 + k]); fflush(out); fclose(out); _exit(0); }
        waitpid(pid, &st[k], 0); if (WIFSIGNALED(st[k])) { FILE *f = fopen(p[k], "a"); fprintf(f, "CRASHED signal %d\n", WTERMSIG(st[k])); fclose(f); } }
    char cmd[2300]; snprintf(cmd, sizeof cmd, "cmp -s %s %s", p[0], p[1]); int ident = system(cmd) == 0, sameexit = st[0] == st[1], nexp = 0, nunexp = 0;
    if (!ident) { snprintf(cmd, sizeof cmd, "diff %s %s", p[0], p[1]); FILE *d = popen(cmd, "r"); char ln[1024];
        while (d && fgets(ln, sizeof ln, d)) { if (ln[0] != '<' && ln[0] != '>') continue; ln[strcspn(ln, "\n")] = 0; int ok = 0;
            for (unsigned e = 0; e < sizeof expected_diff / sizeof *expected_diff; e++) if (!strcmp(ln, expected_diff[e])) ok = 1;
            if (ok) nexp++; else { nunexp++; printf("UNEXPECTED DIFF LINE: %s\n", ln); } }
        if (d) pclose(d); }
    int pass = sameexit && nunexp == 0;
    printf("DIRECT: %s (stock %s %d, rebuilt %s %d; %d expected-backport diff lines, %d unexpected)\nRESULT: %s\n", ident ? "identical" : pass ? "PASS-with-expected-diffs" : "DIFFERENT", WIFSIGNALED(st[0]) ? "signal" : "exit", WIFSIGNALED(st[0]) ? WTERMSIG(st[0]) : WEXITSTATUS(st[0]), WIFSIGNALED(st[1]) ? "signal" : "exit", WIFSIGNALED(st[1]) ? WTERMSIG(st[1]) : WEXITSTATUS(st[1]), nexp, nunexp, pass ? "PASS" : "FAIL");
    return 0;
}
