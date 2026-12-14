/* glsl_test.c - differential test of the GLSL front end / code generator of the rebuilt libGLProgrammability against the stock one.
 *
 *   glsl_test STOCK.dylib REBUILT.dylib SHADER_DIR OUT_DIR [name-substring]
 *   glsl_test --one LIB.dylib SHADER_FILE          (one image, in this process, output on stdout: for gdb)
 *
 * For every SHADER_DIR/NAME.vert|frag, each image is run in its own forked child (a crash or hang in one image cannot hide the other's result):
 *   variant A  ShCompile(handle, src, 1, 0, 0)  parse + type check only          -> return code, info log
 *   variant B  ShCompile(handle, src, 1, 1, 1)  + intermediate tree dump + code gen -> return code, info log (contains the tree)
 *   variant C  ShCompile(handle, src, 1, 1, 0)  code gen only                    -> return code, info log, generated ARB program text
 * and writes OUT_DIR/<stock|rebuilt>_NAME.txt. The parent then compares the two files for every shader and prints DIFF / CRASH lines.
 * The EShLanguage argument is 0 for .vert, 1 for .frag. */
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

typedef int (*init_t)(void);
typedef void *(*mk_t)(int, int);
typedef int (*compile_t)(void *, const char *const *, int, int, unsigned);
typedef const char *(*log_t)(void *);
typedef void (*destroy_t)(void *);
typedef void *(*getpp_t)(void *);

static char *slurp(const char *path, long *len) {
    FILE *f = fopen(path, "rb"); if (!f) return NULL;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    char *b = malloc(n + 1); if (fread(b, 1, n, f) != (size_t)n) { fclose(f); return NULL; } b[n] = 0; fclose(f); if (len) *len = n; return b;
}

/* GT_STACKFILL=<hex word>: fill 64 KB of stack below the caller with that word right before each library call (issue #181: an uninitialised stack read in either image
 * makes the output depend on the fill word; run once with 0 and once with 5a5a5a5a and compare). Unset: no fill (the original behaviour). */
static unsigned gt_fill; static int gt_fill_on;
static void __attribute__((noinline)) stack_fill(void) { volatile unsigned buf[16384]; for (int i = 0; i < 16384; i++) buf[i] = gt_fill; }
#define FILL() do { if (gt_fill_on) stack_fill(); } while (0)

typedef int (*abr_t)(void *, unsigned long, const char *);
static void run_child(const char *lib, const char *shader, int lang, const char *outpath) {
    if (strcmp(outpath, "/dev/stdout")) alarm(60);   /* not in --one (gdb) mode */
    FILE *out = fopen(outpath, "w"); if (!out) _exit(2);
    setvbuf(out, NULL, _IOFBF, 1 << 16);
    void *L = dlopen(lib, RTLD_NOW | RTLD_LOCAL);
    if (!L) { fprintf(out, "DLOPEN FAILED %s\n", dlerror()); fclose(out); _exit(3); }
    init_t init = dlsym(L, "ShInitialize"); mk_t mk = dlsym(L, "ShConstructCompiler"); compile_t comp = dlsym(L, "ShCompile");
    log_t lg = dlsym(L, "ShGetInfoLog"); destroy_t des = dlsym(L, "ShDestruct"); getpp_t getpp = dlsym(L, "ShGetCompilerShaderToProgramString");
    mk_t mkl = dlsym(L, "ShConstructLinker"); int (*link)(void *, void **, int, int, int) = dlsym(L, "ShLink");
    const char *(*getlp)(void *) = dlsym(L, "ShGetLinkerShaderToProgramString"), *(*getlb)(void *) = dlsym(L, "ShGetLinkerBindingTable");
    const char *(*getls)(void *) = dlsym(L, "ShGetLinkerStats"), *(*getlpp)(void *) = dlsym(L, "ShGetLinkerPPStream");
    { const char *sf = getenv("GT_STACKFILL"); if (sf) { gt_fill = (unsigned)strtoul(sf, NULL, 16); gt_fill_on = 1; } }
    FILL();
    fprintf(out, "init=%d\n", init());
    static const struct { int mode; unsigned dbg; const char *name; } var[4] = { { 0, 0, "A parse" }, { 1, 1, "B tree+codegen" }, { 1, 0, "C codegen" }, { 1, 0, "D codegen+link" } };
    /* GT_LEVEL=n (issue #181): the optimisation level the GL engine passes to ShCompile / ShLink (it initialises glContext+0x7594 = 3, GLEngine part_000.c); variants B/C/D and the link use n instead of 1 / 0. Unset: the original 1 / 0. */
    const char *glev = getenv("GT_LEVEL"); int lvl = glev ? atoi(glev) : -1;
    const char *only = getenv("GT_VARIANTS");   /* debugging: e.g. GT_VARIANTS=AC runs just those variants, in that order */
    for (int vi = 0; vi < (only ? (int)strlen(only) : 4); vi++) {
        int v = only ? only[vi] - 'A' : vi;
        FILL();
        void *h = mk(lang, 0);
        const char *s[1] = { shader };
        FILL();
        int rc = comp(h, s, 1, (lvl >= 0 && var[v].mode) ? lvl : var[v].mode, var[v].dbg);
        const char *l = lg(h);
        fprintf(out, "== variant %s: rc=%d\n--- log (%d bytes)\n%s\n", var[v].name, rc, l ? (int)strlen(l) : -1, l ? l : "(null)");
        void *pp = getpp(h);   /* the generated ARB program text (or "No Shader Program generated.") */
        fprintf(out, "--- program (%s)\n%s\n", pp ? "string" : "none", pp ? (const char *)pp : "(null)");
        if (v == 3 && rc) {   /* what the GL driver does next: link the compiled shader; the linker owns the final program text, binding table and statistics */
            void *lk = mkl(lang, 0);
            if (getenv("GT_API")) { abr_t abr0 = dlsym(L, "ShAttributeBindingRequest"); static const char *rq[4] = { "pos", "a", "a0", "nosuch" }; for (int i = 0; abr0 && i < 4; i++) fprintf(out, "--- bind request %d %s: %d\n", i + 1, rq[i], abr0(lk, i + 1, rq[i])); }
            void *hs[1] = { h };
            int lrc = link(lk, hs, 1, lvl >= 0 ? lvl : 0, 0);
            const char *ll = lg(lk);
            fprintf(out, "== link: rc=%d\n--- log (%d bytes)\n%s\n", lrc, ll ? (int)strlen(ll) : -1, ll ? ll : "(null)");
            const char *(*fn[4])(void *) = { getlp, getlb, getls, getlpp };
            static const char *fname[4] = { "program", "binding table", "stats", "pp stream" };
            for (int q = 0; q < 4; q++) { const char *t = fn[q] ? fn[q](lk) : NULL; fprintf(out, "--- linker %s (%s)\n%s\n", fname[q], t ? "string" : "none", t ? t : "(null)"); }
            if (getenv("GT_API") && lrc) {   /* issue #181 criterion 2: the linker / binding-table query exports a GL driver calls after a link (BindingTable find/get methods, TGenericLinker getActive methods), same queries on both images */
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
            des(lk);
        }
        des(h);
        fflush(out);
    }
    if (getenv("GT_API")) { int (*fin)(void) = dlsym(L, "ShFinalize"); if (fin) { fprintf(out, "--- ShFinalize\n"); fflush(out); fin(); fprintf(out, "--- ShFinalize returned\n"); } }   /* TPoolAllocator::popAll / FreeGlobalPools with a live pool */
    fprintf(out, "END\n"); fclose(out); _exit(0);
}

static int cmp_names(const void *a, const void *b) { return strcmp(*(char **)a, *(char **)b); }

int main(int argc, char **argv) {
    if (argc == 4 && !strcmp(argv[1], "--one")) {   /* debugging (gdb): glsl_test --one LIB SHADER_FILE  - compile in this process, output to stdout */
        char *src = slurp(argv[3], NULL); if (!src) return 2;
        run_child(argv[2], src, strstr(argv[3], ".frag") ? 1 : 0, "/dev/stdout");
    }
    if (argc < 5) { fprintf(stderr, "usage: glsl_test STOCK REBUILT SHADER_DIR OUT_DIR [filter]\n"); return 2; }
    const char *libs[2] = { argv[1], argv[2] }, *tag[2] = { "stock", "rebuilt" };
    const char *dir = argv[3], *outdir = argv[4], *filter = argc > 5 ? argv[5] : NULL;
    mkdir(outdir, 0755);
    DIR *d = opendir(dir); struct dirent *e; char *names[4096]; int nn = 0;
    while ((e = readdir(d)) && nn < 4096) { size_t l = strlen(e->d_name); if (l > 5 && (!strcmp(e->d_name + l - 5, ".vert") || !strcmp(e->d_name + l - 5, ".frag")) && (!filter || strstr(e->d_name, filter))) names[nn++] = strdup(e->d_name); }
    closedir(d); qsort(names, nn, sizeof *names, cmp_names);
    int ndiff = 0, ncrash = 0, nsame = 0;
    for (int i = 0; i < nn; i++) {
        char path[1024]; snprintf(path, sizeof path, "%s/%s", dir, names[i]);
        char *src = slurp(path, NULL); if (!src) continue;
        int lang = strstr(names[i], ".frag") ? 1 : 0;
        int status[2] = { 0, 0 };
        for (int k = 0; k < 2; k++) {
            char op[1100]; snprintf(op, sizeof op, "%s/%s_%s.txt", outdir, tag[k], names[i]);
            pid_t p = fnf_fork(__FILE__, __LINE__, 0, 0);
            if (p == 0) run_child(libs[k], src, lang, op);
            int st = 0; waitpid(p, &st, 0); status[k] = st;
            if (WIFSIGNALED(st)) { FILE *f = fopen(op, "a"); if (f) { fprintf(f, "CRASHED signal %d\n", WTERMSIG(st)); fclose(f); } }
        }
        char a[1100], b[1100]; snprintf(a, sizeof a, "%s/stock_%s.txt", outdir, names[i]); snprintf(b, sizeof b, "%s/rebuilt_%s.txt", outdir, names[i]);
        char *ta = slurp(a, NULL), *tb = slurp(b, NULL);
        int same = ta && tb && !strcmp(ta, tb) && status[0] == status[1];
        if (same && WIFSIGNALED(status[0]) && WIFSIGNALED(status[1]) && WTERMSIG(status[0]) == WTERMSIG(status[1])) { nsame++; printf("SAME-CRASH %s: both images die with signal %d after identical output (the stock's own bug, reproduced)\n", names[i], WTERMSIG(status[0])); }
        else if (WIFSIGNALED(status[0]) || WIFSIGNALED(status[1])) { ncrash++; printf("CRASH %s: stock %s%d, rebuilt %s%d\n", names[i], WIFSIGNALED(status[0]) ? "signal " : "exit ", WIFSIGNALED(status[0]) ? WTERMSIG(status[0]) : WEXITSTATUS(status[0]), WIFSIGNALED(status[1]) ? "signal " : "exit ", WIFSIGNALED(status[1]) ? WTERMSIG(status[1]) : WEXITSTATUS(status[1])); }
        else if (!same) { ndiff++; printf("DIFF %s\n", names[i]); }
        else nsame++;
        free(ta); free(tb); free(src);
    }
    printf("GLSL: %d shaders, %d identical, %d different, %d crashed\nRESULT: %s\n", nn, nsame, ndiff, ncrash, (ndiff == 0 && ncrash == 0) ? "PASS" : "FAIL");
    return 0;
}
