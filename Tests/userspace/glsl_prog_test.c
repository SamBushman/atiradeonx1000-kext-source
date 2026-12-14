/* glsl_prog_test.c - program-level (multi-shader-object link) differential of the rebuilt libGLProgrammability against the stock one, issue #181. See the second comment block. */
#include "safe_fork.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <dirent.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/stat.h>


/* glsl_prog_test STOCK REBUILT SETS_DIR OUT_DIR [filter]   (issue #181)
 * The GL engine links PROGRAMS: several attached shader objects (vertex + fragment, or several of one stage) with ONE linker (ShConstructLinker(0)) at the engine's
 * default optimisation level 3 (glContext+0x7594). glsl_test compiles and links one shader at a time at level 0/1, so the multi-object link paths (MergeCompilers,
 * FindChunkDelta, UpdateOperations, OptimizeFunctionIO, RemoveUnusedRegisters, ...) were never driven. A set is the files SET__N.vert / SET__N.frag of SETS_DIR, attached in
 * name order. Output per image: every compile log + program text, the link log, the linker's program / binding table / stats / pp stream, the ShGet* query exports.
 * GT_LEVEL=n selects the optimisation level (default 3), GT_STACKFILL as in glsl_test. Same fork-per-image/byte-compare scheme. */
typedef int (*init_t)(void);
typedef void *(*mk_t)(int, int);
typedef void *(*mkl1_t)(int);
typedef int (*compile_t)(void *, const char *const *, int, int, unsigned);
typedef const char *(*log_t)(void *);
typedef void (*destroy_t)(void *);
typedef void *(*getpp_t)(void *);
typedef int (*abr_t)(void *, unsigned long, const char *);
static char *slurp(const char *path, long *len) {
    FILE *f = fopen(path, "rb"); if (!f) return NULL;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    char *b = malloc(n + 1); if (fread(b, 1, n, f) != (size_t)n) { fclose(f); return NULL; } b[n] = 0; fclose(f); if (len) *len = n; return b;
}
static void api_queries(FILE *out, void *L, void *lk, int lang) {
   /* issue #181 criterion 2: the linker / binding-table query exports a GL driver calls after a link (BindingTable find/get methods, TGenericLinker getActive methods), same queries on both images */
                typedef int (*q0_t)(void *); typedef int (*q2_t)(void *, int); typedef int (*q3_t)(void *, const char *);
                typedef int (*act_t)(void *, unsigned long, long, long *, long *, unsigned long *, char *);
                typedef int (*uti_t)(void *, long, long *, unsigned long *, unsigned char *);
                q0_t nat = dlsym(L, "ShGetNumActiveAttributes"), nau = dlsym(L, "ShGetNumActiveUniforms"), mal = dlsym(L, "ShGetMaxAttributeLength"), mul = dlsym(L, "ShGetMaxUniformLength"), uus = dlsym(L, "ShGetActiveUserUniformsSize");
                q3_t gal = dlsym(L, "ShGetAttribLocation"), gul = dlsym(L, "ShGetUniformLocation"); q2_t nslp = dlsym(L, "ShGetNumShaderLocalParams"), slpt = dlsym(L, "ShGetShaderLocalParamRemapTable");
                act_t gaa = dlsym(L, "ShGetActiveAttrib"), gau = dlsym(L, "ShGetActiveUniform"); uti_t uti = dlsym(L, "ShGetUniformTypeInfo");
                int na = nat ? nat(lk) : -1, nu = nau ? nau(lk) : -1;
                fprintf(out, "--- api: attribs %d (max len %d) uniforms %d (max len %d) user uniform size %d, local params %d/%d, remap table %s\n", na, mal ? mal(lk) : -1, nu, mul ? mul(lk) : -1, uus ? uus(lk) : -1, nslp ? nslp(lk, lang) : -1, nslp ? nslp(lk, 1 - lang) : -1, slpt && slpt(lk, lang) ? "present" : "none");
                for (int i = 0; i < na && i < 64; i++) { char nm[256] = ""; long ln = -7, sz = -7; unsigned long ty = 0xdead; int r = gaa ? gaa(lk, i, 256, &ln, &sz, &ty, nm) : -9;
                    fprintf(out, "  attrib %d: r=%d len=%ld size=%ld type=%lx name=%s loc=%d\n", i, r, ln, sz, ty, nm, gal ? gal(lk, nm) : -9); }
                for (int i = 0; i < nu && i < 64; i++) { char nm[256] = ""; long ln = -7, sz = -7, sz2 = -7; unsigned long ty = 0xdead, ty2 = 0xdead; unsigned char su = 0xee; int r = gau ? gau(lk, i, 256, &ln, &sz, &ty, nm) : -9; int r2 = uti ? uti(lk, i, &sz2, &ty2, &su) : -9; char el[300]; snprintf(el, sizeof el, "%s[1]", nm);
                    fprintf(out, "  uniform %d: r=%d len=%ld size=%ld type=%lx name=%s loc=%d loc1=%d | typeinfo r=%d size=%ld type=%lx stage=%02x\n", i, r, ln, sz, ty, nm, gul ? gul(lk, nm) : -9, gul ? gul(lk, el) : -9, r2, sz2, ty2, su); }
                { static const char *probe[] = { "gl_Vertex", "pos", "a", "nosuch", "gl_ModelViewMatrix", "u", "m4" }; for (int i = 0; i < 7; i++) { fprintf(out, "  probe %s:", probe[i]); fflush(out); fprintf(out, " attrib=%d", gal ? gal(lk, probe[i]) : -9); fflush(out); fprintf(out, " uniform=%d\n", gul ? gul(lk, probe[i]) : -9); fflush(out); } }
            }

static void run_set(const char *lib, char **files, char **srcs, int n, const char *outpath) {
    alarm(60);
    FILE *out = fopen(outpath, "w"); if (!out) _exit(2);
    setvbuf(out, NULL, _IOFBF, 1 << 16);
    void *L = dlopen(lib, RTLD_NOW | RTLD_LOCAL);
    if (!L) { fprintf(out, "DLOPEN FAILED %s\n", dlerror()); fclose(out); _exit(3); }
    init_t init = dlsym(L, "ShInitialize"); mk_t mk = dlsym(L, "ShConstructCompiler"); compile_t comp = dlsym(L, "ShCompile");
    log_t lg = dlsym(L, "ShGetInfoLog"); destroy_t des = dlsym(L, "ShDestruct"); getpp_t getpp = dlsym(L, "ShGetCompilerShaderToProgramString");
    mkl1_t mkl = dlsym(L, "ShConstructLinker"); int (*link)(void *, void **, int, int, int) = dlsym(L, "ShLink");
    const char *(*getlp)(void *) = dlsym(L, "ShGetLinkerShaderToProgramString"), *(*getlb)(void *) = dlsym(L, "ShGetLinkerBindingTable");
    const char *(*getls)(void *) = dlsym(L, "ShGetLinkerStats"), *(*getlpp)(void *) = dlsym(L, "ShGetLinkerPPStream");
    const char *lv = getenv("GT_LEVEL"); int lvl = lv ? atoi(lv) : 3;
    fprintf(out, "init=%d level=%d\n", init(), lvl);
    void *hs[16]; int ok = 0;
    for (int i = 0; i < n && i < 16; i++) {
        int lang = strstr(files[i], ".frag") ? 1 : 0;
        hs[i] = mk(lang, 0); const char *s1[1] = { srcs[i] };
        int rc = comp(hs[i], s1, 1, lvl, 0); const char *l = lg(hs[i]); ok += rc != 0;
        fprintf(out, "== compile %s: rc=%d\n--- log (%d bytes)\n%s\n", files[i], rc, l ? (int)strlen(l) : -1, l ? l : "(null)");
        void *pp = getpp(hs[i]); fprintf(out, "--- program (%s)\n%s\n", pp ? "string" : "none", pp ? (const char *)pp : "(null)");
    }
    void *lk = mkl(0);
    if (getenv("GT_API")) { abr_t abr0 = dlsym(L, "ShAttributeBindingRequest"); static const char *rq[4] = { "pos", "a", "a0", "nosuch" }; for (int i = 0; abr0 && i < 4; i++) fprintf(out, "--- bind request %d %s: %d\n", i + 1, rq[i], abr0(lk, i + 1, rq[i])); }
    int lrc = link(lk, hs, n, lvl, 0); const char *ll = lg(lk);
    fprintf(out, "== link: rc=%d\n--- log (%d bytes)\n%s\n", lrc, ll ? (int)strlen(ll) : -1, ll ? ll : "(null)");
    const char *(*fn[4])(void *) = { getlp, getlb, getls, getlpp }; static const char *fname[4] = { "program", "binding table", "stats", "pp stream" };
    for (int q = 0; q < 4; q++) { const char *t = fn[q] ? fn[q](lk) : NULL; fprintf(out, "--- linker %s (%s)\n%s\n", fname[q], t ? "string" : "none", t ? t : "(null)"); }
    if (getenv("GT_API") && lrc) api_queries(out, L, lk, 0);
    fflush(out); des(lk); for (int i = 0; i < n && i < 16; i++) des(hs[i]);
    if (getenv("GT_API")) { int (*fin)(void) = dlsym(L, "ShFinalize"); if (fin) { fprintf(out, "--- ShFinalize\n"); fflush(out); fin(); fprintf(out, "--- ShFinalize returned\n"); } }
    fprintf(out, "END\n"); fclose(out); _exit(0);
}
static int cmp_names(const void *a, const void *b) { return strcmp(*(char **)a, *(char **)b); }
int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: glsl_prog_test STOCK REBUILT SETS_DIR OUT_DIR [filter]\n"); return 2; }
    const char *libs[2] = { argv[1], argv[2] }, *tag[2] = { "stock", "rebuilt" };
    const char *dir = argv[3], *outdir = argv[4], *filter = argc > 5 ? argv[5] : NULL;
    mkdir(outdir, 0755);
    DIR *d = opendir(dir); struct dirent *e; char *names[4096]; int nn = 0;
    while ((e = readdir(d)) && nn < 4096) { size_t l = strlen(e->d_name); if (l > 5 && (!strcmp(e->d_name + l - 5, ".vert") || !strcmp(e->d_name + l - 5, ".frag")) && strstr(e->d_name, "__") && (!filter || strstr(e->d_name, filter))) names[nn++] = strdup(e->d_name); }
    closedir(d); qsort(names, nn, sizeof *names, cmp_names);
    int nsets = 0, ndiff = 0, ncrash = 0, nsame = 0;
    for (int i = 0; i < nn; ) {
        char set[256]; strcpy(set, names[i]); *strstr(set, "__") = 0;
        int j = i; char *files[16], *srcs[16]; int n = 0;
        while (j < nn) { char s2[256]; strcpy(s2, names[j]); *strstr(s2, "__") = 0; if (strcmp(s2, set)) break; if (n < 16) { char path[1024]; snprintf(path, sizeof path, "%s/%s", dir, names[j]); files[n] = names[j]; srcs[n] = slurp(path, NULL); if (srcs[n]) n++; } j++; }
        i = j; nsets++;
        int status[2] = { 0, 0 };
        for (int k = 0; k < 2; k++) {
            char op[1100]; snprintf(op, sizeof op, "%s/%s_%s.txt", outdir, tag[k], set);
            pid_t p = fnf_fork(__FILE__, __LINE__, 0, 0); if (p == 0) run_set(libs[k], files, srcs, n, op);
            int st = 0; waitpid(p, &st, 0); status[k] = st;
            if (WIFSIGNALED(st)) { FILE *f = fopen(op, "a"); if (f) { fprintf(f, "CRASHED signal %d\n", WTERMSIG(st)); fclose(f); } }
        }
        char a[1100], b[1100]; snprintf(a, sizeof a, "%s/stock_%s.txt", outdir, set); snprintf(b, sizeof b, "%s/rebuilt_%s.txt", outdir, set);
        char *ta = slurp(a, NULL), *tb = slurp(b, NULL); int same = ta && tb && !strcmp(ta, tb) && status[0] == status[1];
        if (same && WIFSIGNALED(status[0]) && WTERMSIG(status[0]) == WTERMSIG(status[1])) { nsame++; printf("SAME-CRASH %s: both images die with signal %d after identical output\n", set, WTERMSIG(status[0])); }
        else if (WIFSIGNALED(status[0]) || WIFSIGNALED(status[1])) { ncrash++; printf("CRASH %s: stock %s%d, rebuilt %s%d\n", set, WIFSIGNALED(status[0]) ? "signal " : "exit ", WIFSIGNALED(status[0]) ? WTERMSIG(status[0]) : WEXITSTATUS(status[0]), WIFSIGNALED(status[1]) ? "signal " : "exit ", WIFSIGNALED(status[1]) ? WTERMSIG(status[1]) : WEXITSTATUS(status[1])); }
        else if (!same) { ndiff++; printf("DIFF %s\n", set); } else nsame++;
        free(ta); free(tb);
    }
    printf("GLSL-PROG: %d sets, %d identical, %d different, %d crashed\nRESULT: %s\n", nsets, nsame, ndiff, ncrash, (ndiff == 0 && ncrash == 0) ? "PASS" : "FAIL");
    return 0;
}
