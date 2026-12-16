/* validtable_probe.c - D15/D16 valid-table probe (#324 queue, coordinator 02:35).
 *   validtable_probe LIB          prints one line per query to stdout; run once per image (stock, head), outputs diffed by validtable_run.sh
 * A real BindingTable (the image's own ctor + Insert* functions, Binding built with the image's setters) with N buckets and a set of attribute / uniform bindings
 * chosen to hit, miss, and collide in the hash chains (same char-sum "ab"/"ba"; N=1 puts everything in one chain, N=4 mixes). Queried through
 * FindAttribBindingLocationByName, FindClientUniformBindingLocationByName, and TGenericLinker::getActiveAttrib/getActiveUniform (the callers of gl2_reported*At). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
static void *L;
#define SYM(n) ({ const char *n_ = n; void *s_ = dlsym(L, n_ + 1); if (!s_) { printf("MISSING %s\n", n_); exit(2);} s_; })
typedef void (*v1)(void *);
static void (*b_ctor)(void *), (*setname)(void *, const char *), (*setloc)(void *, int), (*setcli)(void *, int), (*setty)(void *, int), (*setdec)(void *, unsigned long), (*setact)(void *, unsigned long);
static int (*ins_attr)(void *, void *), (*ins_cattr)(void *, void *), (*ins_uni)(void *, void *, int);
static int (*find_attr)(void *, const char *), (*find_uni)(void *, const char *);
static int (*gaa)(void *, long, long, long *, long *, unsigned long *, char *), (*gau)(void *, long, long, long *, long *, unsigned long *, char *);
static void *mk(const char *name, int loc, int client, int type) {
    char *b = calloc(1, 0x38); b_ctor(b); setname(b, name); setloc(b, loc); setcli(b, client); setty(b, type); setdec(b, 1); setact(b, 1); return b; }
static void run(int N, const char **an, int na, const char **un, int nu, const char **q, int nq) {
    void (*btc)(void *, unsigned) = SYM("__ZN12BindingTableC1Ej");
    char *t = calloc(1, 0x200); btc(t, N);
    for (int i = 0; i < na; i++) { int cl = (i & 1); printf("N=%d insA %s client=%d -> %d\n", N, an[i], cl, (cl ? ins_cattr : ins_attr)(t, mk(an[i], i, cl, 0x8b52))); }
    for (int i = 0; i < nu; i++) { int ty = strstr(un[i], "._bk") ? 0x8b52 : 0x1406; printf("N=%d insU %s -> %d\n", N, un[i], ins_uni(t, mk(un[i], -1, 0, ty), 0)); }
    for (int i = 0; i < nq; i++) printf("N=%d attr   '%s' = %d\n", N, q[i], find_attr(t, q[i]));
    for (int i = 0; i < nq; i++) printf("N=%d uniform '%s' = %d\n", N, q[i], find_uni(t, q[i]));
    char lk[0x100]; memset(lk, 0, sizeof lk); *(void **)(lk + 4) = t;
    for (int pass = 0; pass < 2; pass++) for (long k = -1; k <= 8; k++) { long len = -7, sz = -7; unsigned long ty = 0xdead; char nm[64]; memset(nm, 0, 64);
        int r = (pass ? gau : gaa)(lk, k, 64, &len, &sz, &ty, nm); printf("N=%d getActive%s %ld r=%d len=%ld size=%ld type=%lx name='%s'\n", N, pass ? "Uniform" : "Attrib", k, r, len, sz, ty, nm); }
    fflush(stdout);
}
int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IOLBF, 0); L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); if (!L) { printf("DLOPEN FAILED %s\n", dlerror()); return 1; }
    int (*init)(void) = SYM("_ShInitialize"); printf("init=%d\n", init());
    b_ctor = SYM("__ZN7BindingC1Ev"); setname = SYM("__ZN7Binding7SetNameEPKc"); setloc = SYM("__ZN7Binding11SetLocationEi"); setcli = SYM("__ZN7Binding16SetClientRequestEb");
    setty = SYM("__ZN7Binding13SetOpenGLTypeEt"); setdec = SYM("__ZN7Binding10SetDecSizeEm"); setact = SYM("__ZN7Binding13SetActualSizeEm");
    ins_attr = SYM("__ZN12BindingTable19InsertAttribBindingEP7Binding"); ins_cattr = SYM("__ZN12BindingTable25InsertClientAttribBindingEP7Binding"); ins_uni = SYM("__ZN12BindingTable19InsertSingleUniformEP7Bindingi");
    find_attr = SYM("__ZN12BindingTable31FindAttribBindingLocationByNameEPKc"); find_uni = SYM("__ZN12BindingTable38FindClientUniformBindingLocationByNameEPKc");
    gaa = SYM("__ZN14TGenericLinker15getActiveAttribEmlPlS0_PmPc"); gau = SYM("__ZN14TGenericLinker16getActiveUniformEmlPlS0_PmPc");
    /* names: hits, chain collisions (ab/ba same char sum; abc/bca/cab), prefix names, array form, matrix columns (m._bk2c0/_bk2c1 = 2-col non-square, n has only column 1 active), gl_ names */
    const char *an[] = { "pos", "ab", "ba", "color", "abc", "bca", "tex0", "_bka2_m_0", "m_0", "x" };
    const char *un[] = { "u", "ab", "ba", "arr[0]", "arr[1]", "m._bk2c0", "m._bk2c1", "n._bk2c1", "p[0]._bk3c0", "p[0]._bk3c1", "abc", "cab", "s.f" };
    const char *q[] = { "pos", "ab", "ba", "color", "abc", "bca", "cab", "tex0", "tex1", "m_0", "m", "n", "p", "x", "y", "u", "arr", "arr[0]", "arr[1]", "arr[2]", "m._bk2c0", "m._bk2c1", "n._bk2c1", "s.f", "s", "gl_Vertex", "zz", "u[0]" };
    int Ns[] = { 1, 4, 64 };
    for (int i = 0; i < 3; i++) run(Ns[i], an, 10, un, 13, q, 28);
    return 0;
}
