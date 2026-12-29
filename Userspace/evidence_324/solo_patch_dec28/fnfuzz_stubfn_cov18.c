/* fnfuzz.c - pure-function differential test of a rebuilt userspace image against the stock one (issue #68, criterion 1).
 *
 * FNFUZZ_ALARM_US=n (Dec 10, #282): the per-run watchdog in microseconds (default 300000); on a loaded machine a pure function that normally finishes in microseconds can hit 0.3 s in one of the RUNINIT runs and not the other, which the harness reports as "REBUILT READS UNINITIALISED STACK (st 14/0)" - rerun such a row with FNFUZZ_ALARM_US=5000000 before classifying it.
 * FNFUZZ_WATCHADDR=hexaddr (Dec 10): with FNFUZZ_INTERPOSE, print the two words at that arena address at every import call (find which call-out step writes a differing digest word).
 *
 *   fnfuzz LEDGER.tsv STOCK_IMAGE REBUILT_IMAGE [trials] [name-substring|@first,count]
 *
 * LEDGER.tsv comes from Tools/userspace/fnfuzz_gen.py (candidate functions: no indirect call, no hardware / atomic instruction, no import outside a
 * whitelist; addresses relative to an exported anchor present in both images). For every candidate and every trial the same arguments are built from a seed and
 * the function is called in a forked child of each image: pointer parameters (and a share of the unknown integer ones) point into a 128 KB scratch arena filled from
 * the seed, integers and floats are drawn from a mixed distribution (zero, small, powers of two, random, negative), the remaining argument registers get random values.
 * The child reports how it ended (normal / signal), r3 (integer results) or f1 (float results), and a digest of the whole arena after the call; words that
 * point into the image itself are replaced by a marker first (the two images have different layouts). The stock image is run twice per trial: a trial in which
 * the stock disagrees with itself (uninitialised stack, time, heap addresses) is dropped as nondeterministic.
 * Output: one line per function with a difference, a summary, RESULT. A function whose every trial ended in a signal in both images is reported as uninformative. */
#include <ctype.h>
#include "safe_fork.h"
#include "triallog_sync.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <dlfcn.h>
#include <unistd.h>
#include <signal.h>
#include <sys/ucontext.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/resource.h>
static void bc(const char *fmt, ...);
#include <sys/select.h>
#include <fcntl.h>
#include <stdarg.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <mach/mach.h>
#include <mach-o/loader.h>
#include <mach-o/nlist.h>
#include <mach-o/dyld.h>

#define ARENA_BASE 0x50000000u
static unsigned arena_size = 0x20000u;   /* FNFUZZ_ARENA_KB=N (N >= 128, <= 512) enlarges the arena (and with it the graph pool, which ends 0xa000 below the arena end) for specs whose objects need big buffers; the default is unchanged */
#define ARENA_SIZE arena_size
#define ARENA_MAX 0x80000u
#define ARENA_PTR_LO 0x1000u

typedef unsigned long long (*fi_t)(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, double, double, double, double, double, double, double, double, double, double, double, double, double);
typedef double (*fd_t)(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, double, double, double, double, double, double, double, double, double, double, double, double, double);

typedef struct { int status; unsigned r3, r4; unsigned long long f1; unsigned digest; unsigned args[8]; double dargs[4]; unsigned ncalls, trace, mask[5]; unsigned fix_valid, fix_src, fix_disp, fix_arg, fault_pc, fault_ra; } result_t;   /* ncalls / trace / mask: import-interposer mode (FNFUZZ_INTERPOSE=1) */
static unsigned cur_args[8]; static double cur_dargs[4];
typedef struct { int id; char name[96]; unsigned stock_addr, reb_off; int size; char pc[24]; char rc; } cand_t;

static cand_t *g_cs; static int g_nc; static unsigned long g_ap[2]; static unsigned g_astock, g_areb;   /* the ledger and the image anchors: a pointer into an image's text is named by the function it points at */
static unsigned long long rng_state;
static unsigned rnd32(void) { rng_state = rng_state * 6364136223846793005ULL + 1442695040888963407ULL; return (unsigned)(rng_state >> 32); }
static int objmode;   /* FNFUZZ_PROFILE=obj: every pointer is the address of a 0x40-byte object slot whose word 0 is a vtable pointer (implies FNFUZZ_VT): `**(obj + K)` chains and virtual calls on any pointer-typed field succeed */
static unsigned arena_ptr(void) { if (objmode) return ARENA_BASE + ARENA_PTR_LO + 0x40 * (rnd32() % ((ARENA_SIZE - 2 * ARENA_PTR_LO) / 0x40)); return ARENA_BASE + ARENA_PTR_LO + ((rnd32() % (ARENA_SIZE - 2 * ARENA_PTR_LO)) & ~3u); }

static int tiny, graph;   /* graph: the arena is mostly pointers to itself (a linked structure a function can walk two or three levels deep) */
static int narrow;   /* FNFUZZ_PROFILE=narrow: small integers only (no wild indexes into tables), so a difference in behaviour is a difference in the code, not in an out-of-range read */
static unsigned gen_int(void) {
    unsigned k = rnd32() % 20;
    if (tiny) { if (k < 5) return 0; if (k < 14) return 1 + rnd32() % 15; if (k < 17) return arena_ptr(); return (unsigned)-(int)(1 + rnd32() % 3); }
    if (narrow) { if (k < 5) return 0; if (k < 10) return 1 + rnd32() % 16; if (k < 12) return 1u << (rnd32() % 16); if (k < 14) return (1u << (rnd32() % 16)) - 1; if (k < 17) return arena_ptr(); if (k < 19) return (unsigned)-(int)(1 + rnd32() % 8); return rnd32() % 256; }
    if (k < 5) return 0;
    if (k < 9) return 1 + rnd32() % 16;
    if (k < 11) return 1u << (rnd32() % 32);
    if (k < 12) return (1u << (rnd32() % 32)) - 1;
    if (k < 15) return rnd32();
    if (k < 17) return arena_ptr();
    if (k < 19) return (unsigned)-(int)(1 + rnd32() % 16);
    return rnd32() % 4096;
}
/* FNFUZZ_NANMODE=1: half of the float arguments are special values (quiet NaN of both signs, +-Inf, -0, denormals, the largest float, +-1e300) and one arena word in 24 is a special float
   word: the plain values never reach the branch of a compare that only an unordered (NaN) operand takes (the stock's `cror eq,lt,eq; bne` against a decompiled `a < b`). */
static int nanmode;
static unsigned gs_rec_hash, gs_rec_n;
static int nancanon;   /* FNFUZZ_NANCANON: in the arena digest, the verbose dump and f1, every NaN bit pattern (either sign, any payload) counts as the same NaN: separates a difference in NaN sign/payload (which of two NaN operands an instruction passes on) from a difference in a value */
static inline unsigned nan_canon_w(unsigned v) { return (nancanon && (v & 0x7f800000u) == 0x7f800000u && (v & 0x7fffffu)) ? 0x7fc00000u : v; }
static const unsigned long long nan_dbl[] = { 0x7ff8000000000000ULL, 0xfff8000000000000ULL, 0x7ff0000000000000ULL, 0xfff0000000000000ULL, 0x8000000000000000ULL, 0x0000000000000001ULL, 0x000fffffffffffffULL, 0x47efffffe0000000ULL, 0x7e37e43c8800759cULL, 0xfe37e43c8800759cULL, 0x36a0000000000000ULL, 0x3810000000000000ULL };
static const unsigned nan_wrd[] = { 0x7fc00000u, 0xffc00000u, 0x7f800000u, 0xff800000u, 0x80000000u, 0x00000001u, 0x007fffffu, 0x7f7fffffu, 0xff7fffffu, 0x7fa00000u };
static double gen_double(int single) {
    unsigned k = rnd32() % 16; double v;
    if (nanmode && (rnd32() & 1)) { unsigned long long b = nan_dbl[rnd32() % (sizeof nan_dbl / sizeof *nan_dbl)]; memcpy(&v, &b, 8); return single ? (double)(float)v : v; }
    if (k < 3) v = 0; else if (k < 5) v = 1; else if (k < 6) v = -1; else if (k < 9) v = ((int)(rnd32() % 2001) - 1000) / 64.0;
    else if (k < 11) v = ((int)(rnd32() % 200001) - 100000) / 7.0; else if (k < 13) v = 0.5; else if (k < 14) v = 1e-6 * (rnd32() % 1000); else v = ((int)(rnd32() % 65) - 32) * 0.25;
    return single ? (double)(float)v : v;
}

static unsigned long long fnv(const unsigned char *p, size_t n, unsigned long long h) { while (n--) { h ^= *p++; h *= 1099511628211ULL; } return h; }

static int wfd; static const struct mach_header *img_hdr[2];
static unsigned rng_lo[16], rng_hi[16]; static int nrng;
static int in_image(unsigned v) { if (v >= 0xbf000000u && v < 0xc0000000u) return 1;   /* stack addresses differ between the images' frame layouts */
    for (int i = 0; i < nrng; i++) if (v >= rng_lo[i] && v < rng_hi[i]) return 1; return 0; }
static void image_ranges(const struct mach_header *mh) {   /* every segment of an image (slid): text AND data, whatever their distance; called for BOTH images, so a word that looks like an address of either is normalised the same way in both runs */
    const struct load_command *lc = (const struct load_command *)(mh + 1); unsigned tv = 0; int haveT = 0;
    for (unsigned i = 0; i < mh->ncmds; i++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize))
        if (lc->cmd == LC_SEGMENT) { const struct segment_command *sg = (const struct segment_command *)lc; if (!strcmp(sg->segname, "__TEXT")) { tv = sg->vmaddr; haveT = 1; } }
    unsigned slide = (unsigned)mh - (haveT ? tv : 0); lc = (const struct load_command *)(mh + 1);
    for (unsigned i = 0; i < mh->ncmds && nrng < 16; i++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize))
        if (lc->cmd == LC_SEGMENT) { const struct segment_command *sg = (const struct segment_command *)lc; if (sg->vmsize && strcmp(sg->segname, "__PAGEZERO")) { rng_lo[nrng] = sg->vmaddr + slide; rng_hi[nrng] = sg->vmaddr + slide + sg->vmsize; nrng++; } }
}

/* FNFUZZ_SOLO: the other image is not loaded, so its segment ranges are read from its FILE (fat or thin Mach-O, ppc slice) and placed as if it had been loaded at the lone image's address `base`
   (mh of the loaded one): then S-solo and R-solo normalise exactly the same address set (the union of both images' segments at one base), as the two-image sweep does. Without it a random arena word that
   lies between the stock's and the rebuilt's end is an image address for one run and a plain number for the other. */
static void image_ranges_from_file(const char *path, unsigned base) {
    FILE *f = fopen(path, "rb"); if (!f) return; unsigned char hb[8192]; size_t n = fread(hb, 1, sizeof hb, f); if (n < 64) { fclose(f); return; }
    unsigned off = 0; if (*(unsigned *)hb == 0xcafebabeu) { unsigned na = *(unsigned *)(hb + 4); for (unsigned i = 0; i < na && i < 8; i++) { unsigned *fa = (unsigned *)(hb + 8 + 20 * i); if (fa[0] == 18) off = fa[2]; } if (!off) { fclose(f); return; } fseek(f, off, SEEK_SET); n = fread(hb, 1, sizeof hb, f); }
    const struct mach_header *mh = (const struct mach_header *)hb; unsigned tv = 0;
    const struct load_command *lc = (const struct load_command *)(mh + 1);
    for (unsigned i = 0; i < mh->ncmds && (const unsigned char *)lc < hb + n - 8; i++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize))
        if (lc->cmd == LC_SEGMENT && !strcmp(((const struct segment_command *)lc)->segname, "__TEXT")) tv = ((const struct segment_command *)lc)->vmaddr;
    lc = (const struct load_command *)(mh + 1);
    for (unsigned i = 0; i < mh->ncmds && nrng < 16 && (const unsigned char *)lc < hb + n - 8; i++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize))
        if (lc->cmd == LC_SEGMENT) { const struct segment_command *sg = (const struct segment_command *)lc; if (sg->vmsize && strcmp(sg->segname, "__PAGEZERO")) { rng_lo[nrng] = base + (sg->vmaddr - tv); rng_hi[nrng] = base + (sg->vmaddr - tv) + sg->vmsize; nrng++; } }
    fclose(f);
}

static int g_solo_on; static const char *g_solo_other;   /* FNFUZZ_SOLO active; FNFUZZ_SOLO_OTHER = comma list of image FILES whose segment ranges join the normalised set (give the stock AND the rebuilt for every solo run of a pair) */
static void set_image_ranges(void) { nrng = 0; image_ranges(img_hdr[0]); if (!g_solo_on) image_ranges(img_hdr[1]); else if (g_solo_other) { char pb[1024]; const char *q = g_solo_other; while (*q) { size_t l = strcspn(q, ","); if (l && l < sizeof pb) { memcpy(pb, q, l); pb[l] = 0; image_ranges_from_file(pb, (unsigned)img_hdr[0]); } q += l; if (*q == ',') q++; } } }
/* ---- import interposer (FNFUZZ_INTERPOSE=1) -------------------------------------------------------------------------------------------------------------------------------
   The ledger of fnfuzz_gen.py FNFUZZ_IMPORTS=1 lists the functions the plain ledger had to leave out because they call an import. Here the library imports (Sh*, PP*, glg*, glp*, NS*, CF*, IO*, host_*,
   mach_*, sysctl, scandir, pthread_mutex_*) are replaced, in the child that runs the function, by recording stubs: every call is folded into a trace hash (import identity, the eight register
   arguments with image / stack addresses normalised, 16 bytes behind every argument that points into the arena) and answered with a value drawn from a per-trial PRNG that depends only on
   (seed, import, call number) - 0, a small integer, -1 or a pointer into a patterned 8 KB block outside the arena - so both images are fed the SAME answers as long as they make the same calls. What
   is compared on top of the plain result: the number of calls, the trace, the set of imports reached, and the block (a library structure the function may write to). Libc functions that are
   deterministic (malloc, free, memcpy, str*, ...) stay real. FNFUZZ_IMPORT_CTL=name makes the rebuilt side's stub for that import answer differently (a mismatch control: every function that
   calls it and uses the answer must then be reported). The slot tables come from the images' own indirect symbol tables: every lazy / non-lazy pointer whose symbol is in the stub class is overwritten. */
#define MAXSTUB 160
static int interpose, cur_img; static const char *imp_ctl;
static char stub_names[MAXSTUB][48]; static int nstub;
typedef struct { unsigned *slot; int idx; } slot_t;
static slot_t slots[2][512]; static int nslots[2];
static unsigned char retblk[0x2000];
static int nargs_tab[MAXSTUB];   /* FNFUZZ_IMPORT_NARGS=file (name<TAB>count, Tools/userspace/import_nargs.py): the argument registers a stub hashes; default 8 (r3..r10), which includes dead registers the images do not set alike */
static unsigned ncalls_c, trace_c, mask_c[5]; static unsigned long long ret_state;
static int in_gcall;   /* set while a `gcall` init function runs */
static int gs_malloc;   /* FNFUZZ_GRAPHSPEC: malloc/calloc/realloc/free are stubbed onto an arena heap (deterministic, digested, a free of a graph node is a no-op) */
static unsigned gm_next;
static unsigned gm_extra = 0xa000u, gm_blkmax = 0x4000u;   /* FNFUZZ_GMHEAP_KB=N (N >= 36, with FNFUZZ_ARENA_KB large enough): the graph-mode malloc heap is N KB (default 36), one block at most N/2 KB - the init calls of a gcall spec (atom table, string table) allocate more than 36 KB */
#define GM_LO (ARENA_BASE + arena_size - gm_extra)
#define GM_HI (ARENA_BASE + arena_size - 0x1000u)
/* Imports that spawn, signal or wait for a PROCESS are always stubbed (answer 0 for popen, -1 for the rest: the "could not" path of the caller), whatever their name: a real `popen("ps -wwp %d")`
   (GLDriver gld_printApplicationPath) inside a fuzz child hung the child, the watchdog's kill(child, SIGKILL) in run_one then panicked the G5's Tiger kernel (`mapping_alloc - empty mapping
   block detected`, user PC = the harness's _kill stub, LR = the instruction after `bl _kill`; deterministic, 3 crashes, Nov 12). The call is still recorded in the trace, so both images are
   compared on it; the code behind a successful popen (the fgets/index/rindex parse of the `ps` line) is not run by the fuzz. */
static int spawn_import(const char *n) {
    static const char *sp[] = { "popen", "pclose", "system", "fork", "vfork", "execve", "execv", "execvp", "execl", "execlp", "execle", "posix_spawn", "posix_spawnp", "kill", "killpg", "wait", "wait3", "wait4", "waitpid", NULL };
    if (*n == '_') n++;
    for (int i = 0; sp[i]; i++) if (!strcmp(n, sp[i])) return 1;
    return 0;
}
/* ---- mock/fault layer (FNFUZZ_INTERPOSE=1), Dec 18 ----------------------------------------------------------------------------------------------------------------------------
   FNFUZZ_FAULT="name:N:value[,...]"  the Nth call (1-based; N=0: EVERY call) of import `name` returns `value` (hex, or NULL) instead of the seeded answer; both images get the same schedule. For malloc/calloc/realloc the
                                      call is made real except the faulted one, which returns NULL (value ignored). FNFUZZ_FORCE is the same thing spelled for constant replies (N=0).
   FNFUZZ_BUFARG="name:ptrarg:lenarg[,...]"  the bytes behind argument ptrarg (length = argument lenarg, or `*K` = the word lenarg points to; cap 4096) are folded into the trace hash (words that are image or stack
                                      addresses normalised): what the function HANDS OVER (command streams, register-write structs, io_connect struct_in) is compared, not only the pointer.
   FNFUZZ_OUTBUF="name:ptrarg:lenarg[,...]"  an output buffer of the import is filled with seeded pattern bytes (same in both images) before return; `*K` as above.
   FNFUZZ_REPLYSEED=k                  mixes k into the per-trial PRNG: reply sets 0, 1, 2, 3 ... give different (still identical-in-both-images) answers and out-buffer patterns. */
static int fault_alloc;
/* OUT-parameter stores (fork G, Dec 18, for F's STACK-DEPENDENT specs): a FNFUZZ_STUBFN / FNFUZZ_FAULT value may carry `/rK+0xOFF=0xHEX[/rK+0xOFF=0xHEX..]`: on that (counted) stubbed or faulted call, after the return is chosen,
   the HEX bytes (big-endian, 1..16) are copied to (value of argument register rK at call entry) + OFF, in both images (the stubbed callee 'wrote through a pointer argument'; an SP-relative poke would be wrong, the frame layouts differ). */
typedef struct { int reg; unsigned off; unsigned char b[16]; int n; } outst_t;
static int parse_outs(const char *p, outst_t *o, int max) {   /* p points at the first '/' (or at the end); returns the number of stores */
    int k = 0; while (p && *p == '/' && k < max) { p++; if (*p != 'r') break; p++; int reg = (int)strtol(p, (char **)&p, 10); if (reg < 3 || reg > 10 || *p != '+') break; p++;
        unsigned off = (unsigned)strtoul(p, (char **)&p, 0); if (*p != '=') break; p++; if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) p += 2;
        const char *h = p; int nd = 0; while (isxdigit((unsigned char)*h)) { h++; nd++; } if (nd == 0 || nd > 32) break; int nb = (nd + 1) / 2; o[k].reg = reg; o[k].off = off; o[k].n = nb;
        for (int i = 0; i < nb; i++) { int hi = nd - 2 * (nb - i), lo = hi + 1; unsigned v = 0; if (hi >= 0) { char c = p[hi]; v = (c <= '9' ? c - '0' : (c | 32) - 'a' + 10) << 4; } { char c = p[lo]; v |= (c <= '9' ? c - '0' : (c | 32) - 'a' + 10); } o[k].b[i] = (unsigned char)v; }
        p = h; k++; }
    return k; }
static void apply_outs(const outst_t *o, int n, const unsigned *regs) { for (int i = 0; i < n; i++) { unsigned base = regs[o[i].reg - 3]; if (base) memcpy((void *)(uintptr_t)(base + o[i].off), o[i].b, o[i].n); } }
static struct { char name[48]; unsigned n, val; int is_null; char tname[48]; outst_t outs[4]; int nouts; } fault_tab[16]; static unsigned gb_build_named(const char *tname);
static int nfault, fault_last;   /* tname: value form `*TYPE` = the address of a fresh graph-spec node of that type (built when the call is faulted) */
static struct { char name[48]; int ptr, len, lenptr; } bufarg_tab[16], outbuf_tab[16]; static int nbufarg, noutbuf;
static unsigned cnt_stub[160], replyseed, fault_hits;
static void load_fault(void) {
    const char *e[2] = { getenv("FNFUZZ_FAULT"), getenv("FNFUZZ_FORCE") }; replyseed = getenv("FNFUZZ_REPLYSEED") ? (unsigned)strtoul(getenv("FNFUZZ_REPLYSEED"), 0, 0) : 0;
    for (int w = 0; w < 2; w++) { if (!e[w]) continue; char buf[512]; snprintf(buf, sizeof buf, "%s", e[w]);
        for (char *t = strtok(buf, ","); t && nfault < 16; t = strtok(NULL, ",")) { char nm[48], v[128]; unsigned n = 0; if (w == 0 ? sscanf(t, "%47[^:]:%u:%127s", nm, &n, v) != 3 : sscanf(t, "%47[^:]:%127s", nm, v) != 2) continue;
            snprintf(fault_tab[nfault].name, 48, "%s", nm[0] == '_' ? nm + 1 : nm); fault_tab[nfault].n = n; fault_tab[nfault].is_null = !strcmp(v, "NULL"); fault_tab[nfault].val = fault_tab[nfault].is_null || v[0] == '*' ? 0 : (unsigned)strtoul(v, 0, 16); fault_tab[nfault].tname[0] = 0; fault_tab[nfault].nouts = 0; { char *sl = strchr(v, '/'); if (sl) { fault_tab[nfault].nouts = parse_outs(sl, fault_tab[nfault].outs, 4); *sl = 0; } } fault_tab[nfault].is_null = !strcmp(v, "NULL"); fault_tab[nfault].val = fault_tab[nfault].is_null || v[0] == '*' ? 0 : (unsigned)strtoul(v, 0, 16); if (v[0] == '*') snprintf(fault_tab[nfault].tname, 48, "%s", v + 1); nfault++;
            if (!strcmp(nm, "malloc") || !strcmp(nm, "calloc") || !strcmp(nm, "realloc")) fault_alloc = 1; } }
    for (int w = 0; w < 2; w++) { const char *x = getenv(w ? "FNFUZZ_OUTBUF" : "FNFUZZ_BUFARG"); if (!x) continue; char buf[512]; snprintf(buf, sizeof buf, "%s", x);
        for (char *t = strtok(buf, ","); t; t = strtok(NULL, ",")) { char nm[48], l[16]; int pa; if (sscanf(t, "%47[^:]:%d:%15s", nm, &pa, l) != 3) continue; int *cnt = w ? &noutbuf : &nbufarg; if (*cnt >= 16) break;
            typeof(bufarg_tab[0]) *d = &(w ? outbuf_tab : bufarg_tab)[*cnt]; snprintf(d->name, 48, "%s", nm); d->ptr = pa; d->lenptr = l[0] == '*'; d->len = atoi(l + (l[0] == '*')); (*cnt)++; } }
}
static unsigned norm_word(unsigned w) { if (in_image(w)) return 0x1A6E0001; if (w >= 0xbf000000u && w < 0xc0000000u) return 0x57AC0001; return w; }
static int fault_for(int idx, unsigned callno, unsigned *val, int *isnull) { for (int i = 0; i < nfault; i++) if (!strcmp(fault_tab[i].name, stub_names[idx]) && (fault_tab[i].n == 0 || fault_tab[i].n == callno)) { *val = fault_tab[i].val; *isnull = fault_tab[i].is_null; fault_last = i; return 1; } return 0; }
static int buf_ok(unsigned v, unsigned n) { return n && n <= 4096 && ((v >= 0xbf000000u && v < 0xbffffff0u - n) || (v >= ARENA_BASE && (unsigned long long)v + n <= (unsigned long long)ARENA_BASE + ARENA_SIZE)); }
static int stub_class(const char *n) {
    static const char *pre[] = { "Sh", "PP", "glg", "glp", "NS", "CF", "IO", "io_", "host_", "mach_", "sysctl", "scandir", "pthread_mutex_", NULL };
    if (*n == '_') n++;
    { size_t L = strlen(n); if (L && n[L - 1] == '_') return 0; }   /* mach_task_self_ is a DATA symbol (the stock binds its non-lazy slot to the variable; the rebuilt through an external relocation): never overwrite a data slot with a function */
    {   /* FNFUZZ_INTERPOSE_SKIP=NS,CF: name prefixes the interposer leaves real (the stock's own printf$LDBLStub binds through NSLookupAndBindSymbolWithHint; stubbed, it jumps to the stub's return value) */
        const char *sk = getenv("FNFUZZ_INTERPOSE_SKIP");
        while (sk && *sk) { size_t L = strcspn(sk, ","); if (L && !strncmp(n, sk, L)) return 0; sk += L + (sk[L] == ',' ? 1 : 0); }
    }
    /* The dyld runtime-linker calls (NSIsSymbolNameDefinedWithHint / NSLookupAndBindSymbolWithHint / NSAddressOfSymbol, which the stock's and the rebuilt's printf$LDBLStub use, NSLinkModule / NSLookupSymbolInModule in GLEngine) return a CODE ADDRESS that the
       caller jumps to. A PRNG answer sent the fuzz child into random data (`_retblk`), which it then executed as code: random system calls with random registers, a UNINF verdict for every row that prints, and (Nov 12) kernel memory
       corruption that took the G5 down 6 times. They are never stubbed: the real linker binds the real libc function for both images. */
    if (!strncmp(n, "NSIsSymbol", 10) || !strncmp(n, "NSLookup", 8) || !strncmp(n, "NSAddressOf", 11) || !strncmp(n, "NSModule", 8) || !strncmp(n, "NSLink", 6) || !strncmp(n, "NSUnLink", 8) || !strncmp(n, "NSCreateObjectFile", 18) || !strncmp(n, "NSDestroyObjectFile", 19)) return 0;
    if (spawn_import(n)) return 1;
    for (int i = 0; pre[i]; i++) if (!strncmp(n, pre[i], strlen(pre[i]))) return 1;
    if ((gs_malloc || fault_alloc) && (!strcmp(n, "malloc") || !strcmp(n, "calloc") || !strcmp(n, "realloc") || !strcmp(n, "free"))) return 1;   /* fault_alloc: FNFUZZ_FAULT names an allocator: stub it, pass through to libc except at the faulted call */
    return 0;
}
static int stub_index(const char *n) {
    if (*n == '_') n++;
    for (int i = 0; i < nstub; i++) if (!strcmp(stub_names[i], n)) return i;
    if (nstub >= MAXSTUB) { fprintf(stderr, "too many imports\n"); exit(2); }
    snprintf(stub_names[nstub], sizeof stub_names[0], "%s", n); return nstub++;
}
static void collect_slots(int img, const struct mach_header *mh) {
    const struct load_command *lc = (const struct load_command *)(mh + 1); unsigned tv = 0; int haveT = 0;
    const struct symtab_command *st = NULL; const struct dysymtab_command *dy = NULL; const struct segment_command *le = NULL;
    for (unsigned i = 0; i < mh->ncmds; i++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize)) {
        if (lc->cmd == LC_SEGMENT) { const struct segment_command *sg = (const struct segment_command *)lc; if (!strcmp(sg->segname, "__TEXT")) { tv = sg->vmaddr; haveT = 1; } if (!strcmp(sg->segname, "__LINKEDIT")) le = sg; }
        if (lc->cmd == LC_SYMTAB) st = (const struct symtab_command *)lc;
        if (lc->cmd == LC_DYSYMTAB) dy = (const struct dysymtab_command *)lc;
    }
    if (!st || !dy || !le) { fprintf(stderr, "no symtab in image %d\n", img); exit(2); }
    unsigned slide = (unsigned)mh - (haveT ? tv : 0), lebase = le->vmaddr + slide - le->fileoff;
    const struct nlist *nl = (const struct nlist *)(lebase + st->symoff); const char *str = (const char *)(lebase + st->stroff); const unsigned *ind = (const unsigned *)(lebase + dy->indirectsymoff);
    lc = (const struct load_command *)(mh + 1);
    for (unsigned i = 0; i < mh->ncmds; i++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize)) {
        if (lc->cmd != LC_SEGMENT) continue;
        const struct segment_command *sg = (const struct segment_command *)lc; const struct section *sc = (const struct section *)(sg + 1);
        for (unsigned k = 0; k < sg->nsects; k++, sc++) {
            unsigned ty = sc->flags & 0xff; if (ty != 6 && ty != 7) continue;
            for (unsigned q = 0; q < sc->size / 4; q++) {
                unsigned is = ind[sc->reserved1 + q]; if (is & 0xc0000000u) continue;
                const char *nm = str + nl[is].n_un.n_strx; if (!stub_class(nm) || nslots[img] >= 512) continue;
                /* a symbol the image defines itself (the stock calls its own exported functions through lazy stubs, Apple gcc -fPIC; the rebuilt image calls them directly): stubbing it in the stock only
                   would compare the stock's stubbed result with the rebuilt's real call (glprog: 957 such slots in the stock, calls into PPStreamAddConstant, GetPPStreamTypeForGLType, ...). Not an import. */
                { int own = 0; for (unsigned y = 0; y < st->nsyms && !own; y++) if ((nl[y].n_type & N_TYPE) == N_SECT && (nl[y].n_type & N_EXT) && !strcmp(str + nl[y].n_un.n_strx, nm)) own = 1; if (own) continue; }
                slots[img][nslots[img]].slot = (unsigned *)(sc->addr + slide) + q; slots[img][nslots[img]].idx = stub_index(nm); nslots[img]++;
            }
        }
    }
}
static int gs_semantic(const char *nm, unsigned *a, unsigned *r);
/* FNFUZZ_STACKREC=IMPORT:ARG:WORDS[,...]: the import takes a record by pointer (glgProcessPixels(&record, ...)); when that argument points into the stack the WORDS words behind it enter the call trace
   (stack and image addresses normalised), so the words the function stored into its frame record are compared, not only the pointer. */
static struct { int idx, arg, words; } stackrec[16]; static int nstackrec;
static int g_maskpid = -1; static unsigned g_pid;   /* FNFUZZ_MASKPID, see report(); the child's own getpid(), read once per forked child */
static void maskpid_init(void) { if (g_maskpid < 0) { g_maskpid = getenv("FNFUZZ_MASKPID") != NULL; g_pid = (unsigned)getpid(); } }
static int endat_idx = -1; static unsigned endat_mask;
static char endon_names[8][48]; static int nendon;   /* FNFUZZ_ENDON=name[,name..] (cov16): an interposed import (name as nm prints it, e.g. __Unwind_Resume) whose call ends the trial after recording it */
static void report(int status, unsigned r3, unsigned r4, unsigned long long f1);   /* FNFUZZ_ENDATMASK (cov12): bit k = register r(3+k) is left out of the ENDAT event hash */
static unsigned stub_common(int idx, unsigned *a) {   /* 32-bit return: an `unsigned long long` is returned in r3:r4 (high word in r3), so the callers read 0 from r3 */
    if (in_gcall) { const char *nm0 = stub_names[idx];   /* an init call (gcall) allocates (before the call counter and the trace hash: the init sequence is setup, not behaviour of the function under test; its calls are not counted) from the REAL libc heap: its objects (cpp struct, atom tables) are outside the digested arena heap, so the rebuilt image's larger #version-carrying struct (D08) does not shift the harness heap */
        if (!strcmp(nm0, "malloc")) return (unsigned)(uintptr_t)malloc(a[0]);
        if (!strcmp(nm0, "calloc")) return (unsigned)(uintptr_t)calloc(a[0], a[1]);
        if (!strcmp(nm0, "realloc")) return (unsigned)(uintptr_t)realloc((void *)(uintptr_t)a[0], a[1]);
        if (!strcmp(nm0, "free")) { free((void *)(uintptr_t)a[0]); return 0; } }
    unsigned h = trace_c ? trace_c : 2166136261u; h = (h ^ (unsigned)idx) * 16777619u;
    ncalls_c++; mask_c[idx >> 5] |= 1u << (idx & 31);
    { static int bi = -1; if (bi < 0) bi = getenv("FNFUZZ_BCIMP") != NULL; if (bi) bc("I %u %s(%x %x %x %x) idx %d ra %x", ncalls_c, stub_names[idx], a[0], a[1], a[2], a[3], idx, (unsigned)__builtin_return_address(1)); }   /* FNFUZZ_BCIMP=1 (#273): every import call of the child as a UDP breadcrumb, so the last one before a hang is known */
    { static unsigned wa = 1; if (wa == 1) wa = getenv("FNFUZZ_WATCHADDR") ? (unsigned)strtoul(getenv("FNFUZZ_WATCHADDR"), 0, 16) : 0; if (wa) fprintf(stderr, "  [%s watch @%u %s: %08x %08x]\n", cur_img ? "R" : "S", ncalls_c, stub_names[idx], *(unsigned *)wa, *(unsigned *)(wa + 4)); }
    { static int dump = -1; if (dump < 0) dump = getenv("FNFUZZ_IMPDUMP") != NULL; if (dump) { fprintf(stderr, "  [%s call %u] %s(%x %x %x %x %x %x %x %x)\n", cur_img ? "rebuilt" : "stock", ncalls_c, stub_names[idx], a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); } }
    for (int i = 0; i < nargs_tab[idx]; i++) {
        if (idx == endat_idx && ((endat_mask >> i) & 1)) continue;
        unsigned v = a[i];
        if (v >= ARENA_BASE && v <= ARENA_BASE + ARENA_SIZE - 16) { h = (h ^ 0xA7E4A000u) * 16777619u; if (((unsigned)v & 3) == 0) { for (int k = 0; k < 4; k++) { unsigned w4 = ((unsigned *)v)[k]; if (in_image(w4)) w4 = 0x1A6E0001; maskpid_init(); if (g_maskpid && w4 == g_pid) w4 = 0x1A6E0004; for (int kb = 0; kb < 4; kb++) h = (h ^ ((w4 >> (8 * kb)) & 0xff)) * 16777619u; } } else for (int k = 0; k < 16; k++) h = (h ^ ((unsigned char *)v)[k]) * 16777619u; }   /* Dec 10 (#322): a word-aligned block is hashed word by word with an image pointer (a callback slot such as a hash table's hash/equals function) normalised: the two images place the same function at different addresses */
        else { int sr = -1; for (int q = 0; q < nstackrec; q++) if (stackrec[q].idx == idx && stackrec[q].arg == i) sr = stackrec[q].words;
               if (sr > 0 && v >= 0xbf000000u && v < 0xbffffff0u && (v & 3) == 0) { h = (h ^ 0x57ACEC00u) * 16777619u; for (int k = 0; k < sr; k++) { unsigned w = ((unsigned *)v)[k]; if (in_image(w)) w = 0x1A6E0001; h = (h ^ w) * 16777619u; if (getenv("FNFUZZ_RECDUMP")) { if (k % 8 == 0) fprintf(stderr, "\n   %s rec+%02x:", cur_img ? "R" : "S", k * 4); fprintf(stderr, " %08x", w); } } }
               else { if (in_image(v)) v = 0x1A6E0001; else if (v >= 0xbf000000u && v < 0xc0000000u) v = 0x57AC0001;   /* a stack address differs with the frame layout of the two images */
               h = (h ^ v) * 16777619u; } }
    }
    for (int q = 0; q < nbufarg; q++) if (!strcmp(bufarg_tab[q].name, stub_names[idx])) {
        unsigned v = a[bufarg_tab[q].ptr], n = bufarg_tab[q].lenptr ? (buf_ok(a[bufarg_tab[q].len], 4) ? *(unsigned *)a[bufarg_tab[q].len] : 0) : (bufarg_tab[q].len < 8 ? a[bufarg_tab[q].len] : 0);
        if (buf_ok(v, n)) { h = (h ^ 0xB0F00000u ^ n) * 16777619u; for (unsigned k = 0; k + 4 <= n; k += 4) { unsigned w = norm_word(*(unsigned *)(uintptr_t)(v + k)); h = (h ^ w) * 16777619u; }
            for (unsigned k = n & ~3u; k < n; k++) h = (h ^ *(unsigned char *)(uintptr_t)(v + k)) * 16777619u;
            { static int dmp = -1; if (dmp < 0) dmp = getenv("FNFUZZ_BUFDUMP") != NULL; if (dmp) { fprintf(stderr, "  [%s buf %s arg%d len %u]", cur_img ? "R" : "S", stub_names[idx], bufarg_tab[q].ptr, n); for (unsigned k = 0; k + 4 <= n && k < 256; k += 4) fprintf(stderr, " %08x", norm_word(*(unsigned *)(uintptr_t)(v + k))); fprintf(stderr, "\n"); } } }
        else h = (h ^ 0xB0F0BAD0u) * 16777619u; }
    trace_c = h; cnt_stub[idx]++;
    if (nendon) for (int q = 0; q < nendon; q++) if (!strcmp(stub_names[idx], endon_names[q])) { report(0, 0, 0, 0); _exit(0); }   /* cov16 FNFUZZ_ENDON: the call was recorded above; the trial ends as a normal return (r3 = 0) */
    { const char *nm = stub_names[idx]; unsigned fv; int fnull;
      int is_al = !strcmp(nm, "malloc") || !strcmp(nm, "calloc") || !strcmp(nm, "realloc") || !strcmp(nm, "free");
      if (fault_alloc && !gs_malloc && is_al) {   /* allocator under a fault schedule: real libc except the faulted call */
          if (!strcmp(nm, "free")) { free((void *)(uintptr_t)a[0]); return 0; }
          if (fault_for(idx, cnt_stub[idx], &fv, &fnull)) { fault_hits++; return 0; }
          if (!strcmp(nm, "malloc")) return (unsigned)(uintptr_t)malloc(a[0]);
          if (!strcmp(nm, "calloc")) return (unsigned)(uintptr_t)calloc(a[0], a[1]);
          return (unsigned)(uintptr_t)realloc((void *)(uintptr_t)a[0], a[1]); }
      if (fault_for(idx, cnt_stub[idx], &fv, &fnull)) { if (fault_tab[fault_last].tname[0]) fv = gb_build_named(fault_tab[fault_last].tname); apply_outs(fault_tab[fault_last].outs, fault_tab[fault_last].nouts, a); if (getenv("FNFUZZ_FAULTLOG")) fprintf(stderr, "FAULTHIT %s call %u -> %x img %d\n", nm, cnt_stub[idx], fv, cur_img);   /* also in graph-spec mode (fork G, Dec 18: it was skipped there, so FNFUZZ_FAULT never applied under FNFUZZ_GRAPHSPEC): the faulted call returns the value/NULL before the arena-heap stub */ fault_hits++; for (int q = 0; q < noutbuf; q++) (void)q; return fv; } }
    ret_state = ret_state * 6364136223846793005ULL + 1442695040888963407ULL + (unsigned)idx * 2654435761u + ncalls_c;
    unsigned k = (unsigned)(ret_state >> 40) % 20, r;
    if (k < 5) r = 0; else if (k < 7) r = 1; else if (k < 9) r = 2 + (unsigned)(ret_state >> 20) % 15; else if (k < 10) r = (unsigned)-1; else r = (unsigned)(uintptr_t)(retblk + (((unsigned)(ret_state >> 16) % 0x1000) & ~3u));
    if (strstr(stub_names[idx], "InfoLog")) r = (unsigned)(uintptr_t)(retblk + (((unsigned)(ret_state >> 16) % 0x1000) & ~3u));   /* a log string: callers strlen/strncpy it */
    int handled = gs_malloc && gs_semantic(stub_names[idx], a, &r);   /* graph-mode semantics: returned objects, list operations (declared with `ret` / `retpick` or built in) */
    int ctl = cur_img == 1 && imp_ctl && !strcmp(stub_names[idx], imp_ctl);
    { static int dump2 = -1; if (dump2 < 0) dump2 = getenv("FNFUZZ_IMPDUMP") != NULL; if (dump2) fprintf(stderr, "      -> %x\n", ctl ? ~r ^ 0x1234 : r); }   /* FNFUZZ_IMPDUMP: the answer the generic stub gives (a graph-mode semantic stub or a spawn_import answer may replace it) */
    if (spawn_import(stub_names[idx])) { r = !strcmp(stub_names[idx], "popen") ? 0 : (unsigned)-1; if (ctl) r = ~r ^ 0x1234; return r; }   /* never run: see spawn_import */
    if (ctl) r = ~r ^ 0x1234;
    if (handled) return r;   /* a modelled import writes exactly what its semantics say, no generic out-parameter words */
    /* out parameters: the library writes results through pointer arguments (ShGetUniformTypeInfo(.., &type, &size)); a caller that reads them must see defined values, not stack residue. Every argument that is a
       word-aligned stack address gets ONE word from the PRNG (a small value: types, counts, indexes), the same in both images; an arena pointer too (the arena digest compares what the function does with it) */
    /* behaviour the graph mocks need (the library's own semantics, identical for both images): PPStreamChunkListRemoveChunk(list, node) unlinks the node (list+0 first, node+8 next, list+8 count) instead of
       scribbling a random word over both, and a predicate (`...IsEqual`) writes nothing through its arguments */
    { const char *nm = stub_names[idx];
      if (gs_malloc && (!strcmp(nm, "malloc") || !strcmp(nm, "calloc") || !strcmp(nm, "realloc") || !strcmp(nm, "free"))) {
          { static int ml = -1; if (ml < 0) ml = getenv("FNFUZZ_MALLOCLOG") != NULL; if (ml) { unsigned hs = (!strcmp(nm, "free") || !strcmp(nm, "realloc")) && a[0] >= GM_LO + 16 && a[0] < GM_HI ? *(unsigned *)(uintptr_t)(a[0] - 16) : 0; fprintf(stderr, "MLOG %c %s a0 %u a1 %u hdrsize %u\n", cur_img ? 'R' : 'S', nm, a[0], a[1], hs); } }
          if (!strcmp(nm, "free")) return 0;
          unsigned sz = !strcmp(nm, "calloc") ? a[0] * a[1] : !strcmp(nm, "realloc") ? a[1] : a[0], old = 0; unsigned char *op = NULL;
          if (!strcmp(nm, "realloc") && a[0] >= GM_LO + 16 && a[0] < GM_HI) { op = (unsigned char *)a[0]; old = *(unsigned *)(op - 16); }
          if (gm_next < GM_LO) gm_next = GM_LO;
          unsigned need = (sz + 15) & ~15u; if (sz > gm_blkmax || gm_next + 16 + need > GM_HI) return 0;
          if (ctl) gm_next += 16;   /* mismatch control: the rebuilt side's blocks sit 16 bytes higher */
          unsigned char *b = (unsigned char *)gm_next + 16; gm_next += 16 + need; *(unsigned *)(b - 16) = sz;
          if (!strcmp(nm, "calloc")) memset(b, 0, sz); if (op) memcpy(b, op, old < sz ? old : sz);
          return (unsigned)(uintptr_t)b; } }
    { const char *nm = stub_names[idx]; size_t L = strlen(nm);
      if (!strcmp(nm, "PPStreamChunkListRemoveChunk") && a[0] >= ARENA_BASE && a[0] <= ARENA_BASE + ARENA_SIZE - 16 && a[1] >= ARENA_BASE && a[1] <= ARENA_BASE + ARENA_SIZE - 16) {
          unsigned *hd = (unsigned *)a[0], nx = *(unsigned *)(a[1] + 8);
          if (hd[0] == a[1]) hd[0] = nx; else { unsigned pp = hd[0]; for (int g = 0; g < 64 && pp >= ARENA_BASE && pp <= ARENA_BASE + ARENA_SIZE - 16; g++) { unsigned *pn = (unsigned *)(pp + 8); if (*pn == a[1]) { *pn = nx; break; } pp = *pn; } }
          if (hd[2]) hd[2]--;
          return r; }
      if (L >= 7 && !strcmp(nm + L - 7, "IsEqual")) return r; }
    for (int i = 0; i < nargs_tab[idx]; i++) {
        unsigned v = a[i];
        if ((v & 3) == 0 && ((v >= 0xbf000000u && v < 0xbffffff0u) || (v >= ARENA_BASE && v <= ARENA_BASE + ARENA_SIZE - 4))) {
            ret_state = ret_state * 6364136223846793005ULL + 1442695040888963407ULL; unsigned w = (unsigned)(ret_state >> 44) % 12; if (ctl) w = w * 7 + 5; *(unsigned *)v = w;
        }
    }
    for (int q = 0; q < noutbuf; q++) if (!strcmp(outbuf_tab[q].name, stub_names[idx])) {   /* seeded reply bytes, identical in both images */
        unsigned v = a[outbuf_tab[q].ptr], n = outbuf_tab[q].lenptr ? (buf_ok(a[outbuf_tab[q].len], 4) ? *(unsigned *)a[outbuf_tab[q].len] : 0) : (outbuf_tab[q].len < 8 ? a[outbuf_tab[q].len] : 0);
        if (buf_ok(v, n)) { unsigned long long x = ret_state ^ ((unsigned long long)replyseed << 32) ^ cnt_stub[idx]; for (unsigned k = 0; k < n; k++) { x = x * 6364136223846793005ULL + 1442695040888963407ULL; ((unsigned char *)(uintptr_t)v)[k] = (unsigned char)(x >> 56); } } }
    return r;
}
/* A stub's frames sit exactly where the image's own callee frames will be built next, so a stack slot the code under test reads before writing (an out-parameter a callee leaves alone, e.g.
   _PPEmulatorProgramSetupHandlesFromPPStream's local_2c after _gleVPGetResultOffset returned without writing it) holds the stub's spilled argument registers - junk that depends on the frame
   distance of each image (stock 0x5851f42d.., rebuilt a saved return address). The stub therefore clears its argument copy and scrubs the stack below itself on the way out: an uninitialised slot
   reads the same zero in both images, whatever the frame layouts. */
static void __attribute__((noinline)) scrub_below(void) { volatile unsigned buf[640]; for (int i = 0; i < 640; i++) buf[i] = 0; }
#define S1(n) static unsigned stb##n(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f, unsigned g, unsigned h) { volatile unsigned v[8] = { a, b, c, d, e, f, g, h }; unsigned r = stub_common(n, (unsigned *)v); for (int i = 0; i < 8; i++) v[i] = 0; scrub_below(); return r; }
#define R10(p) S1(p##0) S1(p##1) S1(p##2) S1(p##3) S1(p##4) S1(p##5) S1(p##6) S1(p##7) S1(p##8) S1(p##9)
S1(0) S1(1) S1(2) S1(3) S1(4) S1(5) S1(6) S1(7) S1(8) S1(9) R10(1) R10(2) R10(3) R10(4) R10(5) R10(6) R10(7) R10(8) R10(9) R10(10) R10(11) R10(12) R10(13) R10(14) R10(15)
#define T1(n) (void *)stb##n,
#define T10(p) T1(p##0) T1(p##1) T1(p##2) T1(p##3) T1(p##4) T1(p##5) T1(p##6) T1(p##7) T1(p##8) T1(p##9)
static void *stub_fns[MAXSTUB] = { T1(0) T1(1) T1(2) T1(3) T1(4) T1(5) T1(6) T1(7) T1(8) T1(9) T10(1) T10(2) T10(3) T10(4) T10(5) T10(6) T10(7) T10(8) T10(9) T10(10) T10(11) T10(12) T10(13) T10(14) T10(15) };
/* ---- fork G Dec 19, cov17: catch frame (libcatchframe.dylib built with Apple g++-4.0; Tests/userspace/catchframe/catchframe.cc) ----
   FNFUZZ_CFLIB=path enables it. FNFUZZ_CFADDRS=PS,AS,TS,PR,AR,TR = nm vaddr of ___gxx_personality_v0, ___cxa_allocate_exception, ___cxa_throw in the stock (S) and rebuilt (R) image.
   FNFUZZ_THROWAT=name[:k]: the interposed import `name` (as nm prints it) is replaced by cf_throw_stub, which throws an int through the image's own ___cxa_throw at its k-th call (default 1).
   The call under test then goes through cf_call (try/catch(...) in the catch frame); a caught exception ends the trial as a normal return with r3 = 0x4343 (the row must be an `i` row so r3 is compared), an exception that no handler takes ends in the image's terminate (SIGABRT). */
static void *cf_h; static unsigned cf_on, cf_thr_idx = -1, cf_k = 1, cf_addr[8]; static unsigned (*cf_throw_stub_p)(void); static int (*cf_init_p)(unsigned, unsigned, unsigned, unsigned, unsigned); static unsigned *cf_caught_p;
typedef unsigned long long (*cfcall_t)(fi_t, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned,
    double, double, double, double, double, double, double, double, double, double, double, double, double);
static cfcall_t cf_call_p; static unsigned cf_dereg[6]; static void *cf_dob; static void *cf_dbegin; static void (*cf_regfn)(void *, void *);   /* FNFUZZ_CFDEREG=DS,DR,BS,BR: vaddr/offset of ___deregister_frame_info in the stock/rebuilt image, and of the __eh_frame section start (the object key) of the stock/rebuilt image: before each trial the TESTED image's own unwinder deregisters the OTHER image's eh object, because the keymgr object list is process-wide and the tested unwinder otherwise runs init_object on the other image's frames first (Dec 19: stock 4 vs head 3 init_object groups) */
static int stub_index(const char *n);
static void cf_load(void) {
    const char *lib = getenv("FNFUZZ_CFLIB"); if (!lib) return;
    cf_h = dlopen(lib, RTLD_NOW | RTLD_LOCAL); if (!cf_h) { fprintf(stderr, "FNFUZZ_CFLIB: %s\n", dlerror()); exit(2); }
    cf_call_p = (cfcall_t)dlsym(cf_h, "cf_call"); cf_throw_stub_p = (unsigned (*)(void))dlsym(cf_h, "cf_throw_stub"); cf_init_p = (int (*)(unsigned, unsigned, unsigned, unsigned, unsigned))dlsym(cf_h, "cf_init"); cf_caught_p = (unsigned *)dlsym(cf_h, "cf_caught");
    if (!cf_call_p || !cf_throw_stub_p || !cf_init_p || !cf_caught_p) { fprintf(stderr, "FNFUZZ_CFLIB: missing symbol\n"); exit(2); }
    const char *ad = getenv("FNFUZZ_CFADDRS"); if (!ad || sscanf(ad, "%x,%x,%x,%x,%x,%x,%x,%x", &cf_addr[0], &cf_addr[1], &cf_addr[2], &cf_addr[3], &cf_addr[4], &cf_addr[5], &cf_addr[6], &cf_addr[8]) < 6) { fprintf(stderr, "FNFUZZ_CFADDRS=PS,AS,TS,PR,AR,TR needed\n"); exit(2); }
    { const char *dr = getenv("FNFUZZ_CFDEREG"); if (dr) sscanf(dr, "%x,%x,%x,%x,%x,%x", &cf_dereg[0], &cf_dereg[1], &cf_dereg[2], &cf_dereg[3], &cf_dereg[4], &cf_dereg[5]); }
    const char *ta = getenv("FNFUZZ_THROWAT"); if (ta) { char nm[64]; snprintf(nm, sizeof nm, "%s", ta); char *c = strchr(nm, ':'); if (c) { *c = 0; cf_k = (unsigned)atoi(c + 1); } cf_thr_idx = stub_index(nm); }
    cf_on = 1;
}
static void install_stubs(int img) { for (int i = 0; i < nslots[img]; i++) *slots[img][i].slot = (cf_on && slots[img][i].idx == (int)cf_thr_idx) ? (unsigned)(uintptr_t)cf_throw_stub_p : (unsigned)(uintptr_t)stub_fns[slots[img][i].idx]; }
static void load_stackrec(void) {
    const char *e = getenv("FNFUZZ_STACKREC"); if (!e) return; char buf[512]; snprintf(buf, sizeof buf, "%s", e);
    for (char *s = strtok(buf, ","); s && nstackrec < 16; s = strtok(NULL, ",")) { char nm[96]; int ar, wd; if (sscanf(s, "%95[^:]:%d:%d", nm, &ar, &wd) != 3) continue;
        for (int i = 0; i < nstub; i++) if (!strcmp(stub_names[i], nm)) { stackrec[nstackrec].idx = i; stackrec[nstackrec].arg = ar; stackrec[nstackrec].words = wd; nstackrec++; } }
}
static void load_nargs(void) {
    for (int i = 0; i < MAXSTUB; i++) nargs_tab[i] = 8;
    const char *fn = getenv("FNFUZZ_IMPORT_NARGS"); if (!fn) return; FILE *f = fopen(fn, "r"); if (!f) { perror(fn); exit(2); }
    char l[160], n[96]; int k, got = 0;
    while (fgets(l, sizeof l, f)) if (sscanf(l, "%95s %d", n, &k) == 2) for (int i = 0; i < nstub; i++) if (!strcmp(stub_names[i], n)) { nargs_tab[i] = k > 8 ? 8 : k; got++; }
    fclose(f);
    for (int i = 0; i < nstub; i++) { const char *nm = stub_names[i]; if (!strcmp(nm, "malloc") || !strcmp(nm, "free")) nargs_tab[i] = 1; else if (!strcmp(nm, "calloc") || !strcmp(nm, "realloc")) nargs_tab[i] = 2; else if (!strncmp(nm, "io_connect_method", 17) && nargs_tab[i] == 8) nargs_tab[i] = 6; }   /* MIG: (connect, index, in, inCnt, out, outCnt) */
    fprintf(stderr, "interposer: argument counts for %d of %d imports\n", got, nstub);
    {   /* name every stubbed import with the count it ended up with and where that count comes from (Dec 12: "2 of 6" must be explainable name by name) */
        fprintf(stderr, "interposer: imports:");
        for (int i = 0; i < nstub; i++) { const char *nm = stub_names[i]; int sp = !strcmp(nm, "malloc") || !strcmp(nm, "free") || !strcmp(nm, "calloc") || !strcmp(nm, "realloc");
            fprintf(stderr, " %s=%d%s", nm, nargs_tab[i], sp ? "(builtin)" : ""); }
        fprintf(stderr, "\n");
    }
    {   /* an import without a row hashes all eight argument registers, dead ones included (images do not leave dead registers alike: Dec 12 glDrawPixels_impl, glgConvertType 8 vs 4): name them */
        char miss[600] = ""; int nm_ = 0;
        for (int i = 0; i < nstub; i++) { const char *nm = stub_names[i]; if (!strcmp(nm, "malloc") || !strcmp(nm, "free") || !strcmp(nm, "calloc") || !strcmp(nm, "realloc")) continue;
            int have = 0; FILE *g = fopen(fn, "r"); char l2[160], n2[96]; int k2; while (g && fgets(l2, sizeof l2, g)) if (sscanf(l2, "%95s %d", n2, &k2) == 2 && !strcmp(n2, nm)) have = 1; if (g) fclose(g);
            if (!have) { nm_++; if (strlen(miss) + strlen(nm) + 2 < sizeof miss) { strcat(miss, " "); strcat(miss, nm); } } }
        if (nm_) fprintf(stderr, "interposer: WARNING %d imports have NO argument count in %s (default 8, dead registers hashed):%s\n", nm_, fn, miss);
    }
}
static void init_retblk(void) { unsigned *w = (unsigned *)retblk; unsigned long long x = 88172645463325252ULL; for (unsigned i = 0; i < sizeof retblk / 4; i++) { x ^= x << 13; x ^= x >> 7; x ^= x << 17; unsigned k = (unsigned)(x >> 32) % 8; w[i] = k < 2 ? 0 : k < 6 ? (unsigned)(x >> 40) % 64 : (unsigned)(uintptr_t)(retblk + (((unsigned)(x >> 36) % 0x1ff0) & ~3u)); } }

/* ---- image globals (FNFUZZ_DATA=file, spec directives gcopy/gptr/gset/gwatch) ---------------------------------------------------------------------------------------------------
   Some functions read and write the image's own variables (`_gle_io_data`, `_glep_plugin_head`): file lines `name<TAB>stock_addr<TAB>rebuilt_addr` (hex; Tools/userspace/gleng_data_addrs.py: stock from the
   Ghidra symbol map, rebuilt from nm). Both images sit at their own slide, so an address is anchor + (address - anchor address) as for functions. After the call every watched word is folded into the
   digest; a word that points into the image's text is replaced by the id of the function it points at (the two images lay their functions out differently, but the slot must name the same function). */
static struct { char name[48]; unsigned st, rb; } gdat[512]; static int ngdat;
static struct { unsigned *p; int words; int *chain; int nchain; int fin; int nodig; } cur_watch[8]; static int ncur_watch;   /* chain != NULL: `gwatchp` - p is a harness @cell and the words are found AFTER the call, by following the pointer chain (the object a gcall created, e.g. the first operation record inside a PPStream) */
static unsigned *watch_words(int q, int *n) { *n = cur_watch[q].words; if (!cur_watch[q].chain) return cur_watch[q].p; unsigned a = *cur_watch[q].p; for (int k = 0; k < cur_watch[q].nchain; k++) { if (a < 0x1000 || (a & 3)) { *n = 0; return cur_watch[q].p; } a = *(unsigned *)(a + (unsigned)cur_watch[q].chain[k]); } if (a < 0x1000 || (a & 3)) { *n = 0; return cur_watch[q].p; } return (unsigned *)(a + (unsigned)cur_watch[q].fin); }
/* `gcall @CELL FUNC [arg..]` (FNFUZZ_GCALL_REALHEAP=1: the init function allocates from the real libc heap in imp mode; args: number | @CELL | s:TEXT, `~` = space, `^` = newline, `%` = `#` (a literal # would start a comment in the spec line), `|` separates alternatives drawn per trial; glob directives apply to every `func` block of a name, not per alternative) results live in harness cells (names starting with `@`): one word per cell and image, usable as `dval OFF @CELL DELTA` / `gptr @CELL TYPE`; the cell is zeroed at the start of every trial */
static char gcell_name[32][48]; static unsigned gcell_val[2][32]; static int ngcell;
static unsigned *gcell(const char *name) { for (int i = 0; i < ngcell; i++) if (!strcmp(gcell_name[i], name)) return &gcell_val[cur_img][i]; if (ngcell >= 32) { fprintf(stderr, "graph spec: too many @cells\n"); _exit(9); } snprintf(gcell_name[ngcell], sizeof gcell_name[0], "%s", name); return &gcell_val[cur_img][ngcell++]; }
static unsigned *gaddr(const char *name) { if (name[0] == '@') return gcell(name); for (int i = 0; i < ngdat; i++) if (!strcmp(gdat[i].name, name)) return (unsigned *)(g_ap[cur_img] + (cur_img ? gdat[i].rb - g_areb : gdat[i].st - g_astock)); fprintf(stderr, "no data symbol %s in FNFUZZ_DATA\n", name); _exit(9); }
static unsigned fn_token(unsigned v) {
    if (!in_image(v)) return v;
    for (int i = 0; i < ngdat; i++) if ((unsigned)(g_ap[cur_img] + (cur_img ? gdat[i].rb - g_areb : gdat[i].st - g_astock)) == v) return 0x4D000000u + (unsigned)i;   /* a global or function named in FNFUZZ_DATA */
    for (int i = 0; i < g_nc; i++) { unsigned a = (unsigned)(g_ap[cur_img] + (cur_img ? g_cs[i].reb_off - g_areb : g_cs[i].stock_addr - g_astock)); if (a == v) return 0x4E000000u + (unsigned)g_cs[i].id; }
    return 0x1A6E0001;
}
/* FNFUZZ_REPAIR=1 (fault-driven pointer repair): a random arena makes most functions fault on the first NULL / wild pointer field they dereference, in both images alike (an `uninformative` function: it was never
   run past its first loads). When the stock faults on a D-form load/store `op rt,D(ra)`, the handler looks back in the code for the `lwz ra,D2(rb)` that produced the base register, works out the arena word
   it came from (rb + D2) and reports it; the parent then patches that word to a valid arena pointer (a value that keeps rb+D inside the arena) and runs again, up to 16 patches per trial. The final patch list
   is applied to the arena before the call in all three runs of the trial (stock twice, rebuilt), so the stock decides which fields must be pointers and the images are compared on a path that runs. */
static unsigned g_fix_valid, g_fix_src, g_fix_disp, g_fix_arg, g_fault_pc, g_fault_ra;
static void bc(const char *fmt, ...);
static int bc_child;
static void report(int status, unsigned r3, unsigned r4, unsigned long long f1);
static void on_sig_info(int s, siginfo_t *si, void *ucv) {
    if (s != SIGSEGV && s != SIGBUS) { ucontext_t *u = (ucontext_t *)ucv; unsigned pc = u->uc_mcontext->ss.srr0, w = 0; vm_size_t got = 0; if (vm_read_overwrite(mach_task_self(), pc, 4, (vm_address_t)&w, &got) != KERN_SUCCESS || got != 4) w = 0xdeadbeef; g_fault_pc = pc; g_fault_ra = u->uc_mcontext->ss.lr; bc("W signal %d pc %x lr %x word %x r1 %x", s, pc, u->uc_mcontext->ss.lr, w, u->uc_mcontext->ss.r1); report(s, 0, 0, 0); }
    if (s == SIGSEGV || s == SIGBUS) {
        ucontext_t *u = (ucontext_t *)ucv; unsigned *R = (unsigned *)&u->uc_mcontext->ss.r0; unsigned pc = u->uc_mcontext->ss.srr0;
        if (bc_child) { unsigned sp = u->uc_mcontext->ss.r1, bt[8]; int nb = 0; bt[nb++] = u->uc_mcontext->ss.lr;   /* #273 follow-up: fault backtrace (pc, lr, then the saved LRs up the back chain) */
            for (int k = 0; k < 6 && sp >= 0xbf000000u && sp < 0xc0000000u && !(sp & 3); k++) { unsigned fr[3]; vm_size_t g2 = 0; if (vm_read_overwrite(mach_task_self(), sp, 12, (vm_address_t)fr, &g2) != KERN_SUCCESS || g2 != 12) break; bt[nb++] = fr[2]; sp = fr[0]; }
            bc("W fault %d pc %x ba %x bt %x %x %x %x %x %x %x", s, pc, (unsigned)(uintptr_t)si->si_addr, bt[0], nb > 1 ? bt[1] : 0, nb > 2 ? bt[2] : 0, nb > 3 ? bt[3] : 0, nb > 4 ? bt[4] : 0, nb > 5 ? bt[5] : 0, nb > 6 ? bt[6] : 0); }
        /* Nov 13 (#273): a fetch fault (the function branched to a bad pointer: pc 0x140) made `*(unsigned *)pc` fault AGAIN inside this handler with SIGSEGV blocked; the kernel then re-delivered the
           fault in a loop (a Mach exception storm) until SIGALRM ended the trial (300 ms, sometimes 6 s with 3.4 s of system time). The faulting pc and the 64 words before it are read only after
           vm_read_overwrite says they are readable; a fetch fault has no instruction to decode, so no repair is derived from it. */
        unsigned w = 0, pre[64]; vm_size_t got = 0; int pcok = vm_read_overwrite(mach_task_self(), pc, 4, (vm_address_t)&w, &got) == KERN_SUCCESS && got == 4;
        int preok = pcok && pc >= 0x100 + sizeof pre && (got = 0, vm_read_overwrite(mach_task_self(), pc - sizeof pre, sizeof pre, (vm_address_t)pre, &got) == KERN_SUCCESS && got == sizeof pre);
        unsigned op = w >> 26, ra = (w >> 16) & 31; int D = (short)(w & 0xffff); g_fault_pc = pc; g_fault_ra = pcok ? R[ra] : 0;
        if (pcok && preok && ((op >= 32 && op <= 47) || (op >= 48 && op <= 55)) && ra != 0) {
            for (int k = 1; k <= 64; k++) { unsigned pw = pre[64 - k]; if (pw == 0x4e800020u) break;
                if ((pw >> 26) == 32 && ((pw >> 21) & 31) == ra) { unsigned rb = (pw >> 16) & 31; int D2 = (short)(pw & 0xffff);
                    if (rb != 0) { unsigned src = R[rb] + D2; if (src >= ARENA_BASE && src < ARENA_BASE + ARENA_SIZE - 3 && !(src & 3)) { g_fix_valid = 1; g_fix_src = src; g_fix_disp = (unsigned)D; }
                        else for (int k2 = 0; k2 < 8; k2++) { unsigned delta = R[rb] - cur_args[k2]; if (delta < 0x20000u) { g_fix_valid = 1; g_fix_arg = (unsigned)k2 + 1; g_fix_disp = delta + (unsigned)D2; break; } } }   /* the loaded-from address is not in the arena but is an argument plus a constant (`addi r29,r3,0x4dd0`): the argument must be a pointer */
                    break; }
                if ((pw >> 26) == 14 && ((pw >> 21) & 31) == ra) break;   /* `addi ra,..`: a computed base, not a loaded one */ }
            if (!g_fix_valid) for (int k = 0; k < 8; k++) { unsigned delta = R[ra] - cur_args[k]; if (delta < 0x20000u) { g_fix_valid = 1; g_fix_arg = (unsigned)k + 1; g_fix_disp = delta + (unsigned)D; break; } }   /* the base is an incoming argument itself */ } }
    report(s, 0, 0, 0);
}
/* FNFUZZ_MASKHEAP=SIZE:OFF[,SIZE:OFF..] (hex, Dec 10, #322): in the graph-spec heap (blocks {+0 size word, data at +16}, allocated back to back from GM_LO) the word at byte OFF of every block of exactly SIZE bytes counts as 0 in the arena
   digest and the verbose dump.  For a word that is UNINITIALISED STACK RESIDUE IN THE STOCK TOO (so the two images can only differ there by residue): e.g. 1c:18 = usage word 3 that _AddTempRegister's caller-owned 4-word local
   leaves undefined (stock 0x97c0b4d0 writes frame words 0x40/0x44/0x48 only; _PPStreamAddTempUsage copies four words).  A mask is data, evidenced per use; a run with the mask must be paired with one without. */
static unsigned mh_size[32], mh_off[32]; static int mh_n = -1, mh_hasw;
static int heap_masked(unsigned wi) {   /* wi = word index in the arena */
    if (mh_n < 0) { mh_n = 0; const char *e = getenv("FNFUZZ_MASKHEAP"); while (e && *e && mh_n < 32) { char *end; mh_size[mh_n] = (unsigned)strtoul(e, &end, 16); if (*end != ':') break; mh_off[mh_n] = (unsigned)strtoul(end + 1, &end, 16); mh_n++; e = *end == ',' ? end + 1 : end; } if (!mh_n && getenv("FNFUZZ_MASKWORDS")) mh_n = 0; mh_hasw = getenv("FNFUZZ_MASKWORDS") != NULL; }
    if (!mh_n && !mh_hasw && !getenv("FNFUZZ_MASKRANGE")) return 0;
    /* FNFUZZ_MASKWORDS=OFF[,OFF..] (hex byte offsets from ARENA_BASE, Dec 12, #330): these arena words count as 0 in the digest and the dump. For a word that holds per-process noise the stock itself
       writes (a pid: gld_initContextHardwareState stores the child's getpid() at arena+0xc2c8, so two stock runs of one trial never share a digest and the harness discards the trial as nondeterministic).
       A mask is data, evidenced per use; a run with the mask must be paired with one without (same rule as FNFUZZ_MASKHEAP). */
    { static unsigned mw[8]; static int mw_n = -1; if (mw_n < 0) { mw_n = 0; const char *e = getenv("FNFUZZ_MASKWORDS"); while (e && *e && mw_n < 8) { char *end; mw[mw_n++] = (unsigned)strtoul(e, &end, 16); e = *end == ',' ? end + 1 : end; } }
      for (int k = 0; k < mw_n; k++) if (wi * 4 == mw[k]) return 1; }
    /* FNFUZZ_MASKRANGE=OFF:LEN[,OFF:LEN..] (hex byte offsets from ARENA_BASE, Dec 18): every arena word inside a range counts as 0 in BOTH images. For a heap tail only one image allocates (D08: the stock logs
       the rejection of `#version 120` through a 960-byte block, the head accepts the line and allocates nothing there). The range is data, evidenced per use with FNFUZZ_MALLOCLOG (the extra block's size and address); a run with the range must be paired with one without. */
    { static unsigned mr[8][2]; static int mr_n = -1; if (mr_n < 0) { mr_n = 0; const char *e = getenv("FNFUZZ_MASKRANGE"); while (e && *e && mr_n < 8) { char *end; mr[mr_n][0] = (unsigned)strtoul(e, &end, 16); if (*end != ':') break; mr[mr_n][1] = (unsigned)strtoul(end + 1, &end, 16); mr_n++; e = *end == ',' ? end + 1 : end; } }
      for (int k = 0; k < mr_n; k++) if (wi * 4 >= mr[k][0] && wi * 4 < mr[k][0] + mr[k][1]) return 1; }
    if (!mh_n) return 0;
    unsigned addr = ARENA_BASE + wi * 4; if (addr < GM_LO || addr >= GM_HI) return 0;
    static unsigned cp = 0; if (cp < GM_LO || addr < cp) cp = GM_LO;   /* the digest asks for words in increasing order: continue the block walk instead of restarting it for every word (it was quadratic: a 26-entry mask made the digest outlast the alarm) */
    unsigned p = cp;
    while (p + 16 < GM_HI && p <= addr) { unsigned sz = *(unsigned *)p, need = (sz + 15) & ~15u; if (!sz) break; unsigned b = p + 16;
        cp = p;
        if (addr >= b && addr < b + need) { for (int k = 0; k < mh_n; k++) if (sz == mh_size[k] && addr == b + mh_off[k]) return 1; return 0; }
        if (b + need <= p || b + need > GM_HI) break;   /* a garbage size word (heap overwritten) must not wrap the walk around */
        p = b + need; }
    return 0;
}
/* FNFUZZ_MASKPID=1 (Dec 12, #330/#332 ND classification): every arena word (digest and dump) and r3 that EQUALS the running child's own getpid() reads as 0x1A6E0004. For a function that stores getpid()
   (gld_postDisplayNotification: `pid = _getpid()`, written through an argument-derived address so no fixed FNFUZZ_MASKWORDS offset fits; gld_initContextHardwareState at arena+0xc2c8) the stock's own two runs
   never share a digest. Every run of every trial is a separate forked child, each masks ITS pid; a word that equals the pid by accident is masked the same way in both images. A run with the mask must be
   paired with one without. */
/* #343: report() is the SIGALRM / fault handler. It must not reach dyld: on Tiger the first call of an imported function goes through a lazy stub into dyld's binder, and a SIGALRM that
   arrives while the interrupted code is already inside that binder re-enters it from the handler (gdb on the G5: on_sig -> report -> getenv -> dyld lookup -> hung until killed, rows
   BindingTable__InsertUniformArray and _evaluateImageUnits). So (1) every environment variable report() looks at is read ONCE in report_cfg_init(), before the first fork; (2) report() calls
   libc only through g_sf, whose addresses are static-initialiser data relocations that dyld binds at load time (no lazy stub); (3) the per-child pid for FNFUZZ_MASKPID is read in child() before the
   alarm is armed. The debug dumps (WATCHDUMP, RECDUMP, RETDUMP, VERBOSE) still call stdio / ualarm from the handler: they are opt-in debugging aids, not async-signal-safe. */
static struct { int watchdump, recdump, retdump, verbose; char retdump_path[300]; } g_rcfg;
static struct { ssize_t (*wr)(int, const void *, size_t); void (*ex)(int); void *(*ms)(void *, int, size_t); void *(*mc)(void *, const void *, size_t); } g_sf;   /* set in report_cfg_init from dlsym: the real function addresses, NOT the lazy stubs (gcc folds a static initialiser of function addresses back into direct calls to the stubs: checked with otool on the G5 build) */
static int heap_masked(unsigned wi);
static void report_cfg_init(void) {
    const char *e;
    g_sf.wr = (ssize_t (*)(int, const void *, size_t))dlsym(RTLD_DEFAULT, "write"); g_sf.ex = (void (*)(int))dlsym(RTLD_DEFAULT, "_exit"); g_sf.ms = (void *(*)(void *, int, size_t))dlsym(RTLD_DEFAULT, "memset"); g_sf.mc = (void *(*)(void *, const void *, size_t))dlsym(RTLD_DEFAULT, "memcpy");
    if (!g_sf.wr || !g_sf.ex || !g_sf.ms || !g_sf.mc) { fprintf(stderr, "FATAL report_cfg_init: dlsym failed\n"); _exit(2); }
    g_rcfg.watchdump = getenv("FNFUZZ_WATCHDUMP") != NULL; g_rcfg.recdump = getenv("FNFUZZ_RECDUMP") != NULL; g_rcfg.verbose = getenv("FNFUZZ_VERBOSE") != NULL;
    e = getenv("FNFUZZ_RETDUMP"); g_rcfg.retdump = e != NULL; if (e) { strncpy(g_rcfg.retdump_path, e, sizeof g_rcfg.retdump_path - 1); g_rcfg.retdump_path[sizeof g_rcfg.retdump_path - 1] = 0; }
    (void)heap_masked(0);   /* its FNFUZZ_MASKHEAP / FNFUZZ_MASKWORDS parsing is lazy: run it now, not in the handler */
}
static void report(int status, unsigned r3, unsigned r4, unsigned long long f1) {
    unsigned *w = (unsigned *)ARENA_BASE; unsigned long long h = 1469598103934665603ULL;
    maskpid_init();
    if (g_maskpid && r3 == g_pid) r3 = 0x1A6E0004;
    for (unsigned i = 0; i < ARENA_SIZE / 4; i++) { unsigned v = w[i]; if (in_image(v)) v = 0x1A6E0001; if (g_maskpid && v == g_pid) v = 0x1A6E0004; v = nan_canon_w(v); if ((mh_n != 0 || mh_hasw) && heap_masked(i)) v = 0; h = fnv((unsigned char *)&v, 4, h); }
    for (int q = 0; q < ncur_watch; q++) { int wn; unsigned *wp = watch_words(q, &wn); for (int k = 0; k < wn; k++) { unsigned v = fn_token(wp[k]); if (g_rcfg.watchdump) fprintf(stderr, "  [%s watch%d+%d raw %08x -> %08x]\n", cur_img ? "R" : "S", q, k, wp[k], v); if (!cur_watch[q].nodig) h = fnv((unsigned char *)&v, 4, h); } }
    if (getenv("FNFUZZ_PAGE0DIGEST") && getenv("FNFUZZ_MAPZERO")) { unsigned *z = (unsigned *)0; for (int k = 0; k < 8; k++) { unsigned v = z[k]; if (in_image(v)) v = fn_token(v); h = fnv((unsigned char *)&v, 4, h); } }   /* fork G Dec 18: the first 8 words of the mapped zero page (stores through a NULL this) enter the digest; an image address is replaced by its FNFUZZ_DATA / ledger token */
    if (gs_rec_n && g_rcfg.recdump) fprintf(stderr, "  [%s rec n=%u hash=%08x]\n", cur_img ? "R" : "S", gs_rec_n, gs_rec_hash);
    if (gs_rec_n) { h = fnv((unsigned char *)&gs_rec_hash, 4, h); h = fnv((unsigned char *)&gs_rec_n, 4, h); }
    if (interpose && g_rcfg.retdump) { char fnm[300]; snprintf(fnm, sizeof fnm, "%s.%c", g_rcfg.retdump_path, cur_img ? 'R' : 'S'); FILE *df = fopen(fnm, "wb"); if (df) { fwrite(retblk, 1, sizeof retblk, df); fclose(df); } }   /* debugging: the return-block words that enter the digest */
    if (interpose) for (unsigned i = 0; i < sizeof retblk / 4; i++) { unsigned v = ((unsigned *)retblk)[i]; if (v >= (unsigned)(uintptr_t)retblk && v < (unsigned)(uintptr_t)retblk + sizeof retblk) v = 0x1A6E0003; h = fnv((unsigned char *)&v, 4, h); }
    result_t r; g_sf.ms(&r, 0, sizeof r); r.ncalls = ncalls_c; r.trace = trace_c; g_sf.mc(r.mask, mask_c, sizeof r.mask); r.fix_valid = g_fix_valid; r.fix_src = g_fix_src; r.fix_disp = g_fix_disp; r.fix_arg = g_fix_arg; r.fault_pc = g_fault_pc; r.fault_ra = g_fault_ra; r.status = status; r.r3 = in_image(r3) ? 0x1A6E0002 : r3; r.r4 = r4; if (nancanon && (f1 & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (f1 & 0xfffffffffffffULL)) f1 = 0x7ff8000000000000ULL; r.f1 = f1; r.digest = (unsigned)(h ^ (h >> 32)); memcpy(r.args, cur_args, sizeof r.args); memcpy(r.dargs, cur_dargs, sizeof r.dargs);
    if (bc_child) bc("W status %d", status);
    (void)!g_sf.wr(wfd, &r, sizeof r);
    if (g_rcfg.verbose) { static unsigned dumpbuf[ARENA_MAX / 4]; ualarm(0, 0);   /* Nov 14: 131072 four-byte writes took longer than the 300 ms alarm, so SIGALRM's handler (report) wrote a SECOND result block into the middle of the dump; one buffer, one write, alarm off */
        for (unsigned i = 0; i < ARENA_SIZE / 4; i++) { unsigned v = w[i]; if (in_image(v)) v = 0x1A6E0001; if (g_maskpid && v == g_pid) v = 0x1A6E0004; if ((mh_n != 0 || mh_hasw) && heap_masked(i)) v = 0; dumpbuf[i] = nan_canon_w(v); }
        { const char *pp = (const char *)dumpbuf; size_t left = ARENA_SIZE; while (left) { ssize_t k = g_sf.wr(wfd, pp, left); if (k <= 0) break; pp += k; left -= (size_t)k; } } }
    g_sf.ex(0);
}
static void on_sig(int s) { report(s, 0, 0, 0); }

/* FNFUZZ_STACKFILL=<hex word>: write that word over the 32 KB of stack below the harness's frame right before the call. A function that reads a stack slot it never wrote
   (a descriptor struct with fields it leaves alone, a callee that reads more than its caller sets) sees residue of the harness's earlier calls, which differs between the images' frame
   layouts; filling makes the residue a known value in both, so only a difference in what the function itself writes or reads is left. */
static int stackfill_set, use_fill2; static unsigned stackfill_word;   /* FNFUZZ_STACKFILL2=<hex>: the second stock run of every trial uses this fill word instead of FNFUZZ_STACKFILL: a trial whose stock result changes with it reads uninitialised stack (reported as `nondeterministic in the stock`) */ 
/* FNFUZZ_STACKFILL_SOLO=LO[-HI]:<hex word> (Dec 28, fork G; cov18): in the SECOND-fill runs (use_fill2: the head's RUNINIT run and the lazy second stock run) the stack is filled with FNFUZZ_STACKFILL (the base word) exactly as in the first run, except the words LO..HI (indices counted from the TOP of the 8192-word fill area, 0 = nearest the harness frame) which get <word>. A result that changes only because of those words reads an uninitialised stack slot in that range: bisect LO-HI to one word. FNFUZZ_STACKFILL2 must also be set (it gates the second runs; its value is ignored while SOLO is set). Without FNFUZZ_STACKFILL_SOLO the code path is the old one. Bad syntax or LO>HI or HI>8191 or a missing FNFUZZ_STACKFILL/STACKFILL2: loud exit 3. FNFUZZ_STACKFILL_SOLO_INFO=1 prints once, to stderr, the byte distance below the fill_stack caller's sp (= the called function's entry sp) of word index k=0, so index k is at entry_sp - 16 - 4*k - ... see the SOLO line printed. */
static int solo_parsed, solo_on; static unsigned solo_lo, solo_hi, solo_word;
static void solo_parse(void) { solo_parsed = 1; const char *e = getenv("FNFUZZ_STACKFILL_SOLO"); if (!e) return; unsigned lo, hi, w; char *q; lo = (unsigned)strtoul(e, &q, 10); hi = lo; if (*q == '-') hi = (unsigned)strtoul(q + 1, &q, 10); if (*q != ':' || q == e) { fprintf(stderr, "FNFUZZ_STACKFILL_SOLO: bad syntax '%s' (LO[-HI]:hexword)\n", e); exit(3); } w = (unsigned)strtoul(q + 1, &q, 16); if (*q || lo > hi || hi > 8191 || !getenv("FNFUZZ_STACKFILL") || !getenv("FNFUZZ_STACKFILL2")) { fprintf(stderr, "FNFUZZ_STACKFILL_SOLO: '%s' rejected (need LO<=HI<=8191, a hex word, and FNFUZZ_STACKFILL and FNFUZZ_STACKFILL2 set)\n", e); exit(3); } solo_on = 1; solo_lo = lo; solo_hi = hi; solo_word = w; }
static int solo_active;   /* set by the caller of fill_stack for a second-fill run */
static void __attribute__((noinline)) fill_stack(void) { volatile unsigned buf[8192]; for (int i = 0; i < 8192; i++) buf[i] = stackfill_word; if (solo_active) { for (unsigned k = solo_lo; k <= solo_hi; k++) buf[8191 - k] = solo_word; if (getenv("FNFUZZ_STACKFILL_SOLO_INFO")) { static int once; if (!once) { once = 1; unsigned callersp = *(unsigned *)__builtin_frame_address(0); fprintf(stderr, "SOLO top_below_sp=%d (word k occupies bytes [entry_sp - top_below_sp - 4*k, +4) ; entry_sp = caller sp of fill_stack = the called function entry sp)\n", (int)(callersp - (unsigned)(uintptr_t)&buf[8191])); } } } }

/* FNFUZZ_GRAPHSPEC=<file>: structured object graphs for the functions the random arena cannot reach (a PPStream, a shader/program object, a hash table of machine objects). The spec declares node
   types and per-function roots; for a function it names, child() builds the graph in the arena (zeroed, deterministic from the trial seed, so both images see the same bytes at the same addresses)
   and the declared arguments are replaced by pointers into it. Lines (`#` comments, blank lines ignored):
     type NAME SIZE                       start a node type (SIZE bytes, zero-filled; every field not listed stays 0)
       ptr OFF TYPE [PCT]                 +OFF = pointer to a fresh TYPE node (non-NULL in PCT percent of the nodes, default 100)
       rlist OFF MIN MAX                  +OFF = first of MIN..MAX free-name range nodes {+0 next, +4 first name, +8 length}, ascending, gaps 0..3 (the lists _gleGenHashNames / _gleAddHashName / _gleRemoveHashName keep)
       list OFF TYPE MIN MAX NEXTOFF      +OFF = first of a chain of MIN..MAX fresh TYPE nodes linked through their +NEXTOFF word (NULL-terminated; 0 nodes -> NULL)
       u8|u16|u32 OFF LO HI               +OFF = random value in LO..HI
       rand OFF                           +OFF = random 32-bit word
       set OFF VALUE                      +OFF = VALUE
       pick OFF V1 V2 ...                 +OFF = one of the values
       bits OFF MASK                      +OFF = random word & MASK
       str OFF TEXT                       +OFF = pointer to a NUL-terminated copy of TEXT (one of the `|`-separated alternatives)
       hash OFF TYPE MIN MAX NAMEOFF MASK  +OFF = inline bucket array of MASK+1 words; MIN..MAX fresh TYPE nodes, each given a distinct name (1..) at +NAMEOFF and pushed on the front of bucket
                                          (name & MASK) through its +0 word (the machine-object hash table `_gleLookupHashObject` walks); the names are recorded for `arg N name`
       (`ret`/`retpick` after a `func` line apply to that function only, before any `func` line to all) ret IMPORT TYPE          the stubbed import returns a fresh TYPE graph on every call (parser/stream/list objects: PPParserCreate, PPStreamCreate, ...)
       (top level) retpick IMPORT V1 V2 ..  the stubbed import returns one of the values (an error code, a count)
       dptr OFF NAME                      +OFF = the address of FNFUZZ_DATA symbol NAME in the image under test (a class vtable)
       fnq OFF IDX V1 [V2..]              +OFF = callback IDX (0..15), records r3, returns one of the values (a virtual method returning a qualifier / basic type / count)
       fnqp OFF IDX TYPE [PCT]            same, returns a pointer to a fresh TYPE node (a virtual method returning a child or a type object)
       dval OFF NAME [DELTA]              +OFF = the word held at FNFUZZ_DATA symbol NAME in the image under test, plus DELTA (a class vtable address from a PTR_vtable_* cell)
       fn OFF                             +OFF = the address of a harmless harness function (a callback slot the code under test calls: same address in both images)
       fnd OFF                            same, for a callback that takes (int, double) and returns the double
       fnrecv OFF                         same, for a slot called as (int, int, double, double, double, double): records r3, r4 and f1..f4 (the vertex dispatchers pass the float registers through)
       fnrecw OFF                         same, for a slot called as (int, double x4): records r3 and f1..f4 (no integer argument besides the context)
       fnrec1 OFF                         same, for a slot called as (int): records r3 only
       fnrecp OFF                         same, for a slot called as (int, int): records r3 and r4 (the ColorMat colour entries: ctx, pointer)
       fnrec OFF                          same, for a callback that RECORDS its four integer arguments (folded into the arena digest: a tail call through a slot is compared by what it passes on)
       randfill OFF LEN [MOD]             LEN bytes at +OFF = random words below MOD (default 4096): fields the code only reads (a context's state words)
       (retpick values may be `fn` / `fnd`: the stubbed import returns the address of the harmless function)
       (`out IMPORT ARG V1 V2 ..` after a `func` line: the word the import's ARG-th argument points to is set to one of the values after the call; give the import a `retpick` too)
       parr OFF TYPE COUNTOFF MIN MAX     +OFF = pointer to an array of N (MIN..MAX) pointers to fresh TYPE nodes, N stored at +COUNTOFF
     func NAME                            start a function
       arg N rel M val|deref D1 [D2 ..]   (after the line of argument M) the value of argument M, or the word it points to, plus one of the deltas: a pointer into an object another argument holds
       arg N ptr TYPE [PCT] | arg N int LO HI | arg N pick V1 V2 ... | arg N rand | arg N null | arg N str TEXT (a NUL-terminated copy of one of the `|`-separated alternatives) | arg N name [PCT]   (name: one of the recorded hash names, else a random small one)
   Numbers are decimal or 0x hex. */
/* Issue #340: a graph-spec string (istr/str/env/cfstr/scandir, names) was copied with snprintf into a 96-byte buffer and silently CUT to 95 characters, so every spec string longer than that
   (the 600/1000-character name specs, the 174-character path list of gleng_graph_spec.txt:471) ran as a different input in both images with no message. Strings are now heap copies (no limit) and
   every fixed buffer a string is copied into is checked: a string that does not fit ABORTS the spec load loudly (exit 2) instead of truncating. */
#define GTXT 4096
static char *gdup(const char *s) { char *d = strdup(s); if (!d) { fprintf(stderr, "graph spec: out of memory\n"); exit(2); } return d; }
static char *gdupt(const char *s) { if (strlen(s) >= GTXT) { fprintf(stderr, "graph spec: a string of %u characters exceeds the %u-character limit of a spec string (would have been truncated): `%.60s...` - spec REJECTED\n", (unsigned)strlen(s), GTXT - 1, s); exit(2); } return gdup(s); }
static void gcopy(char *dst, size_t sz, const char *src, const char *what) { if (strlen(src) >= sz) { fprintf(stderr, "graph spec: %s of %u characters does not fit the %u-byte buffer (would have been truncated): `%.60s...` - spec REJECTED\n", what, (unsigned)strlen(src), (unsigned)sz, src); exit(2); } memcpy(dst, src, strlen(src) + 1); }
typedef struct { unsigned off; int kind; unsigned a, b, c; int n; unsigned v[8]; char tname[32]; char *text; } gfield_t;
#define GMAXF 512
typedef struct { char name[32]; unsigned size; int nf; gfield_t f[GMAXF]; int share; unsigned inst; } gtype_t;   /* `type NAME SIZE [share]`: a `share` type is built once per function (every pointer to it, in any object or argument, is the same instance: the one compiler object every block of a graph points to) */
typedef struct { int n; int kind; unsigned a, b; int pct; unsigned v[64]; int nv; char tname[32]; char *text; } garg_t;
typedef struct { char name[96]; int na; garg_t a[16]; } gfunc_t;
enum { GF_PTR = 1, GF_LIST, GF_U8, GF_U16, GF_U32, GF_RAND, GF_SET, GF_PICK, GF_BITS, GF_STR, GF_HASH, GF_PARR, GF_FN, GF_RANDFILL, GF_OBJFILL, GF_FND, GF_ISTR, GF_WARR, GF_RLIST, GF_FNREC, GF_FNRECV, GF_FNRECW, GF_FNRECP, GF_FNREC1, GF_FNREC3, GF_PADD, GF_SELF, GF_FNREC3A, GF_FNRECA, GF_FFILL, GF_DPTR, GF_FNQ, GF_FNQP, GF_DVAL, GF_DADDR, GF_SLOTREC, GF_FNADDR };
enum { GA_PTR = 1, GA_INT, GA_PICK, GA_RAND, GA_NULL, GA_NAME, GA_STR, GA_REL, GA_UTAB, GA_FNQ, GA_CELL };
static unsigned g_names[64]; static int g_nnames;
typedef struct { char name[48]; char tname[32]; unsigned v[8]; int nv; char func[96]; int pct; } gret_t;
typedef struct { char name[48]; char func[96]; int arg; unsigned v[8]; int nv; } gout_t; static gout_t gouts[160]; static int ngouts;   /* `out IMPORT ARG V1 V2 ..`: after the stubbed import the word its ARG-th argument points to holds one of the values (an out-parameter the library fills: a type enum) */
static char gs_curfunc[96]; static unsigned gs_first_cnt, gs_lg_n = 0xffffffffu, gs_lg_c, gs_lg_o;
typedef struct { char func[96]; int kind; char name[48]; char tname[32]; unsigned a, pct; char *text; char *text2; } gglob_t; static gglob_t gglobs[64]; static int nglobs;   /* gcopy NAME TYPE | gptr NAME TYPE PCT | gset NAME VAL | gwatch NAME WORDS | env NAME a|b|- | scandirout a|b MAXN | retcfstr IMPORT a|b|- (all function-scoped) */
enum { GG_COPY = 1, GG_PTR, GG_SET, GG_WATCH, GG_ENV, GG_SCANDIR, GG_CFSTR, GG_CALL, GG_WATCHP, GG_POKE };
static char cfstr_pool[32][96]; static int ncfstr;   /* CF string stand-ins: a CFStringRef is a pointer to the characters here */
static gret_t grets[160]; static int ngrets;
static gtype_t gtypes[160]; static int ngtypes; static gfunc_t gfuncs[1100]; static int ngfuncs; static unsigned gb_next;
static int gs_nop(int a);
static unsigned gs_rec_hash, gs_rec_n;   /* `fnrec`: a callback slot that records its four integer arguments; the record is part of the arena digest (what a tail call through a slot hands on is the whole behaviour of such a function) */
static unsigned rec_c(unsigned v) { return (v >= 0xb0000000u && v < 0xc0000000u) ? 0x1A6E0004u : v; }   /* a stack address handed to a callback (the address of a local) depends on the caller's frame size, which differs between two compilations of the same function: not part of the record */
static int gs_recv(int a, int b, double c, double d, double e, double f) { unsigned long long u[4]; memcpy(&u[0], &c, 8); memcpy(&u[1], &d, 8); memcpy(&u[2], &e, 8); memcpy(&u[3], &f, 8); gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)a); gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)b); for (int i = 0; i < 4; i++) { if ((u[i] & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u[i] & 0xfffffffffffffULL) && nancanon) u[i] = 0x7ff8000000000000ULL; gs_rec_hash = (gs_rec_hash * 1000003u) ^ (unsigned)(u[i] >> 32); gs_rec_hash = (gs_rec_hash * 1000003u) ^ (unsigned)u[i]; } if (getenv("FNFUZZ_RECDUMP")) fprintf(stderr, "  [%s recv r3=%08x r4=%08x f1=%016llx f2=%016llx f3=%016llx f4=%016llx]\n", cur_img ? "R" : "S", (unsigned)a, (unsigned)b, u[0], u[1], u[2], u[3]); gs_rec_n++; return 0; }   /* `fnrecv`: a slot called as (int, int, double x4): the two integer and the four double argument registers */
static int gs_recw(int a, double c, double d, double e, double f) { return gs_recv(a, 0, c, d, e, f); }   /* `fnrecw`: a slot called as (int, double x4): r3 and f1..f4 */
static int gs_recp(int a, int b) { gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)a); gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)b); if (getenv("FNFUZZ_RECDUMP")) fprintf(stderr, "  [%s recp r3=%08x r4=%08x lr=%08x]\n", cur_img ? "R" : "S", (unsigned)a, (unsigned)b, (unsigned)(uintptr_t)__builtin_return_address(0)); gs_rec_n++; return 0; }   /* `fnrecp`: a slot called as (int, int): r3 and r4 */
static int gs_rec1(int a) { return gs_recp(a, 0); }   /* `fnrec1`: a slot called as (int): r3 only */
static unsigned gs_qv[16];   /* return values of the `fnq` / `fnqp` callbacks (set while the graph is built) */
#define GS_Q(N) static int gs_q##N(int a) { return gs_recp(a, 0) + (int)gs_qv[N]; }
GS_Q(0) GS_Q(1) GS_Q(2) GS_Q(3) GS_Q(4) GS_Q(5) GS_Q(6) GS_Q(7) GS_Q(8) GS_Q(9) GS_Q(10) GS_Q(11) GS_Q(12) GS_Q(13) GS_Q(14) GS_Q(15)
static int (*const gs_qtab[16])(int) = { gs_q0, gs_q1, gs_q2, gs_q3, gs_q4, gs_q5, gs_q6, gs_q7, gs_q8, gs_q9, gs_q10, gs_q11, gs_q12, gs_q13, gs_q14, gs_q15 };
static int gs_rec3(int a, int b, int c) { gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)a); gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)b); gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)c); gs_rec_n++; return 0; }   /* fnrec3: r3, r4, r5 */
static int gs_rec3a(int a, int b, int c) { gs_rec3(a, b, c); return a; }   /* fnrec3a: r3, r4, r5 recorded, r3 returned (a slot whose result the function tests: r3 is a field the spec controls) */
static int gs_rec(int a, int b, int c, int d) { gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)a); gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)b); gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)c); gs_rec_hash = (gs_rec_hash * 1000003u) ^ rec_c((unsigned)d); gs_rec_n++; return 0; }
/* Dec 12, #257 libGL imp rung: `slotrec` (spec). Every word j of a fake dispatch table points at a 32-byte trampoline `li r11,j ; lis/ori r12,gs_slotcommon ; mtctr ; bctr` in an RWX block of the harness
   (the same address in every child); gs_slotcommon saves r11 in gs_slot_last and tail-branches to gs_slotrec_c, which folds the slot index, the eight integer argument registers and f1..f13 into the
   recorded hash: a stub that tail-calls through ctx[slot] is compared by WHICH slot it used and by every register it forwards. The block is registered with the indirect-branch guard (guard_prepare). */
#define GS_NSLOT 0x400
unsigned gs_slot_last; static unsigned *gs_slot_tr; static unsigned *gs_shm;
int gs_slotrec_c(int a, int b, int c, int d, int e, int f, int g, int h, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, double d9, double d10, double d11, double d12, double d13) {
    double dd[13] = { d1, d2, d3, d4, d5, d6, d7, d8, d9, d10, d11, d12, d13 }; int ii[8] = { a, b, c, d, e, f, g, h };
    if (getenv("FNFUZZ_RECDUMP")) { fprintf(stderr, "  [%s slotrec slot %u r3..r10 %08x %08x %08x %08x %08x %08x %08x %08x f1 %g f2 %g f3 %g f13 %g | in %08x %08x %08x %08x %08x %08x %08x %08x]\n", cur_img ? "R" : "S", gs_slot_last, a, b, c, d, e, f, g, h, d1, d2, d3, d13, cur_args[0], cur_args[1], cur_args[2], cur_args[3], cur_args[4], cur_args[5], cur_args[6], cur_args[7]); }
    gs_rec_hash = (gs_rec_hash * 1000003u) ^ (0x51000000u + gs_slot_last);
    /* which registers are ARGUMENTS: the spec gives the integer arguments the distinct values 0x1001.., the context word is 0x7a7a7a7a. The STOCK run decides (shared page): a register that holds one of those values
       after the stock stub is a forwarded argument and is recorded by value in both images; a register the stock stub itself overwrote (its thread-marker test result, a scratch) is not an argument and is recorded as a
       constant in both. The mask is rewritten by every stock run of the trial (the stock runs first), the rebuilt run only reads it. */
    unsigned m = 0; for (int k = 0; k < 8; k++) { unsigned v = (unsigned)ii[k]; if (v == 0x7a7a7a7au || (v >= 0x1001 && v <= 0x1008)) m |= 1u << k; }
    if (gs_shm) { if (!cur_img) gs_shm[0] = m; else m = gs_shm[0]; }
    for (int k = 0; k < 8; k++) gs_rec_hash = (gs_rec_hash * 1000003u) ^ ((m >> k) & 1 ? rec_c((unsigned)ii[k]) : 0xdead0000u + (unsigned)k);
    for (int k = 0; k < 13; k++) { unsigned long long u; memcpy(&u, &dd[k], 8); if ((u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u & 0xfffffffffffffULL)) u = 0x7ff8000000000000ULL; gs_rec_hash = (gs_rec_hash * 1000003u) ^ (unsigned)(u >> 32); gs_rec_hash = (gs_rec_hash * 1000003u) ^ (unsigned)u; }
    if (getenv("FNFUZZ_RECDUMP")) { fprintf(stderr, "  [%s slotrec hash=%08x dd:", cur_img ? "R" : "S", gs_rec_hash); for (int k = 0; k < 13; k++) { unsigned long long u; memcpy(&u, &dd[k], 8); fprintf(stderr, " %016llx", u); } fprintf(stderr, "]\n"); }
    gs_rec_n++; return 0; }
static void gs_slot_init(void) {
    if (gs_slot_tr) return;
    gs_shm = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_ANON | MAP_SHARED, -1, 0); if (gs_shm == (unsigned *)MAP_FAILED) gs_shm = NULL;
    gs_slot_tr = mmap(NULL, GS_NSLOT * 32, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_ANON | MAP_PRIVATE, -1, 0); if (gs_slot_tr == (unsigned *)MAP_FAILED) { gs_slot_tr = NULL; return; }
    unsigned tgt = (unsigned)(uintptr_t)gs_slotrec_c, la = (unsigned)(uintptr_t)&gs_slot_last, ha = (la + 0x8000u) >> 16;
    for (unsigned j = 0; j < GS_NSLOT; j++) { unsigned *w = gs_slot_tr + 8 * j; w[0] = 0x39600000u | j; w[1] = 0x3d800000u | ha; w[2] = 0x916c0000u | (la & 0xffff); w[3] = 0x3d800000u | (tgt >> 16); w[4] = 0x618c0000u | (tgt & 0xffff); w[5] = 0x7d8903a6u; w[6] = 0x4e800420u; w[7] = 0x60000000u; }   /* li r11,j ; lis r12,ha(&gs_slot_last) ; stw r11,lo(r12) ; lis r12,hi(rec) ; ori r12,r12,lo(rec) ; mtctr r12 ; bctr (no asm in the harness text: dyld on Tiger rejects ha16/lo16 external relocations) */
    { char *pp = (char *)gs_slot_tr; for (unsigned o = 0; o < GS_NSLOT * 32; o += 32) __asm__ volatile("dcbst 0,%0" : : "r"(pp + o) : "memory"); __asm__ volatile("sync" : : : "memory");
      for (unsigned o = 0; o < GS_NSLOT * 32; o += 32) __asm__ volatile("icbi 0,%0" : : "r"(pp + o) : "memory"); __asm__ volatile("sync\n\tisync" : : : "memory"); }   /* no libkern/OSCacheControl.h on Tiger */
}
/* FNFUZZ_VT=1 (with FNFUZZ_PROFILE=graph): generic virtual-call support for functions that call through `**(obj + K)` on objects of a pointer-dense arena. A read-only page at VT_BASE holds VT_WORDS
   words, each the address of gs_vtcb; about one in four of the pointer words the arena is filled with points into that page, so `*obj` is a "vtable" whose every slot is the callback. gs_vtcb records its object
   argument (r3) into the arena digest (what a function hands to a virtual method is part of its behaviour) and answers from the child's PRNG (0, a small count, or an arena pointer): the answers are the same
   in both images as long as both make the same calls in the same order, so a different call sequence shows up as a different digest/answer stream. The page is outside the arena (the function cannot overwrite a slot). */
#define VT_BASE 0x4f000000u
#define VT_TR 0x4f100000u
#define VT_WORDS 0x800u
static int vtmode;
static unsigned obj_word(void);
static int gs_vtcb(int a, int b, int c, int d) { (void)b; (void)c; (void)d; gs_rec(a, 0, 0, 0);   /* r3 only: a virtual method that takes just `this` is called with whatever the registers held (the stock reloads only r3 on a second call), recording r4..r6 would compare dead registers */ if (objmode) return (int)obj_word(); unsigned k = rnd32() % 8; return k < 3 ? 0 : k < 5 ? (int)(rnd32() % 16) : (int)arena_ptr(); }
static unsigned objp = 40;   /* FNFUZZ_OBJPTR=<percent>: share of object-slot words (and of virtual-method answers) that are object pointers; the rest: 1/3 zero, 1/2 small, 1/6 below 4096 */
static unsigned obj_word(void) { unsigned r = rnd32() % 100; if (r < objp) return arena_ptr(); r = rnd32() % 6; return r < 2 ? 0 : r < 5 ? rnd32() % 16 : rnd32() % 4096; }
static unsigned vt_ptr(void) { return VT_BASE + 4 * (rnd32() % VT_WORDS); }
static int gs_reca(int a, int b, int c, int d) { gs_rec(a, b, c, d); return a; }   /* fnreca: r3..r6 recorded, r3 returned */
static double gs_nopd(int a, double x) { (void)a; return x; }   /* a callback slot that returns a double: the argument back */
/* `fnout3`: a virtual method that returns a small struct through a hidden pointer (r3 = the caller's local: target->getDefaultWords(&out), 3 words). A recording callback leaves the caller's local alone, and then the two
   images read DIFFERENT uninitialised stack slots (frame layouts differ; residue such as a gettimeofday result from the harness shows up as a one-in-hundreds digest difference in Program__appendInst). The callback therefore
   fills three words, only when r3 is a word-aligned stack address (a `this` is never on the stack), with values from the per-trial PRNG, so both images see the same defined words. */
static int gs_out3(int a) { gs_recp(a, 0); if (((unsigned)a & 3) == 0 && (unsigned)a >= 0xbf000000u && (unsigned)a < 0xbffffff0u) { unsigned *p = (unsigned *)(uintptr_t)a; p[0] = rnd32() % 5 ? 0x00010203u : rnd32(); p[1] = rnd32() % 5 ? 0 : rnd32(); p[2] = rnd32() % 5 ? 0 : rnd32(); } return a; }
static unsigned gnum(const char *s) { if (!strcmp(s, "fnout3")) return (unsigned)(uintptr_t)gs_out3; if (!strcmp(s, "fn")) return (unsigned)(uintptr_t)gs_nop; if (!strcmp(s, "fnd")) return (unsigned)(uintptr_t)gs_nopd; if (!strcmp(s, "fnrec")) return (unsigned)(uintptr_t)gs_rec; if (!strcmp(s, "fnrecv")) return (unsigned)(uintptr_t)gs_recv; if (!strcmp(s, "fnrecw")) return (unsigned)(uintptr_t)gs_recw; if (!strcmp(s, "fnrecp")) return (unsigned)(uintptr_t)gs_recp; if (!strcmp(s, "fnrec1")) return (unsigned)(uintptr_t)gs_rec1; if (!strcmp(s, "fnrec3")) return (unsigned)(uintptr_t)gs_rec3; if (!strcmp(s, "fnrec3a")) return (unsigned)(uintptr_t)gs_rec3a; if (!strcmp(s, "fnreca")) return (unsigned)(uintptr_t)gs_reca; return (unsigned)strtoul(s, NULL, 0); }   /* `fn` / `fnd`: the address of the harmless harness function (the same in both images) */
static void load_graphspec(const char *path) {
    FILE *f = fopen(path, "r"); if (!f) { perror(path); exit(2); }
    char line[8192]; gtype_t *ct = NULL; gfunc_t *cf = NULL;
    while (fgets(line, sizeof line, f)) {
        if (!strchr(line, '\n') && !feof(f)) { fprintf(stderr, "graph spec: a line longer than %u bytes would be cut (`%.40s...`) - spec REJECTED\n", (unsigned)sizeof line - 1, line); exit(2); }
        char *tok[80]; int nt = 0; char *h = strchr(line, '#'); if (h) *h = 0;
        for (char *p = strtok(line, " \t\r\n"); p && nt < 80; p = strtok(NULL, " \t\r\n")) tok[nt++] = p;
        if (!nt) continue;
        if (!strcmp(tok[0], "type") && nt >= 3) { if (ngtypes >= (int)(sizeof gtypes / sizeof *gtypes)) { fprintf(stderr, "graph spec: too many types\n"); exit(2); } ct = &gtypes[ngtypes++]; memset(ct, 0, sizeof *ct); gcopy(ct->name, sizeof ct->name, tok[1], "name"); ct->size = gnum(tok[2]); ct->share = nt >= 4 && !strcmp(tok[3], "share"); cf = NULL; continue; }
        if (!strcmp(tok[0], "ret") && nt >= 3 && ngrets < 160) { gret_t *g = &grets[ngrets++]; memset(g, 0, sizeof *g); gcopy(g->name, sizeof g->name, tok[1], "name"); gcopy(g->tname, sizeof g->tname, tok[2], "tname"); g->pct = nt >= 4 ? atoi(tok[3]) : 100; if (cf) snprintf(g->func, sizeof g->func, "%s", cf->name); ct = NULL; continue; }
        if (!strcmp(tok[0], "retpick") && nt >= 3 && ngrets < 160) { gret_t *g = &grets[ngrets++]; memset(g, 0, sizeof *g); gcopy(g->name, sizeof g->name, tok[1], "name"); for (int i = 2; i < nt && g->nv < 8; i++) g->v[g->nv++] = gnum(tok[i]); if (cf) snprintf(g->func, sizeof g->func, "%s", cf->name); ct = NULL; continue; }
        if (!strcmp(tok[0], "out") && nt >= 4 && ngouts < 160) { gout_t *g = &gouts[ngouts++]; memset(g, 0, sizeof *g); gcopy(g->name, sizeof g->name, tok[1], "name"); g->arg = atoi(tok[2]); for (int i = 3; i < nt && g->nv < 8; i++) g->v[g->nv++] = gnum(tok[i]); if (cf) snprintf(g->func, sizeof g->func, "%s", cf->name); ct = NULL; continue; }
        { int gk = !strcmp(tok[0], "gcopy") ? GG_COPY : !strcmp(tok[0], "gptr") ? GG_PTR : !strcmp(tok[0], "gset") ? GG_SET : !strcmp(tok[0], "gwatch") ? GG_WATCH : !strcmp(tok[0], "env") ? GG_ENV : !strcmp(tok[0], "scandirout") ? GG_SCANDIR : !strcmp(tok[0], "retcfstr") ? GG_CFSTR : !strcmp(tok[0], "gcall") ? GG_CALL : !strcmp(tok[0], "gwatchp") ? GG_WATCHP : !strcmp(tok[0], "gpoke") ? GG_POKE : 0;
          if (gk && nt >= 2 && nglobs < 64) { gglob_t *g = &gglobs[nglobs++]; memset(g, 0, sizeof *g); g->kind = gk; g->pct = 100; if (cf) snprintf(g->func, sizeof g->func, "%s", cf->name);   /* Dec 12: a directive before the first `func` line (no cf) has an empty func = applies to every function */
              if (gk == GG_SCANDIR) { g->text = gdupt(tok[1]); g->a = nt >= 3 ? gnum(tok[2]) : 3; }
              else if (gk == GG_CFSTR) { gcopy(g->name, sizeof g->name, tok[1], "name"); g->text = gdupt(nt >= 3 ? tok[2] : "-"); }
              else if (gk == GG_WATCHP && nt >= 5) { gcopy(g->name, sizeof g->name, tok[1], "name"); g->text = gdupt(tok[2]); g->pct = (unsigned)gnum(tok[3]); g->a = gnum(tok[4]); if (nt >= 6 && !strcmp(tok[5], "nodigest")) g->text2 = gdupt("1"); }   /* optional 6th token `nodigest`: the words are printed by FNFUZZ_WATCHDUMP but do not enter the digest (D08: _cpp+0x158 exists only in the rebuilt struct) */   /* gwatchp @CELL|SYM o1,o2,..|- FINALOFF WORDS: after the call follow *(@CELL)->+o1->+o2.., digest WORDS words at the end + FINALOFF */
              else if (gk == GG_POKE && nt >= 4) { gcopy(g->name, sizeof g->name, tok[1], "name"); g->a = gnum(tok[2]); if (tok[3][0] >= '0' && tok[3][0] <= '9') { g->pct = 1; g->text = gdupt(tok[3]); } else { g->pct = 0; gcopy(g->tname, sizeof g->tname, tok[3], "tname"); } }   /* gpoke SYM OFF TYPE|NUMBER: after the graph is built, store a TYPE object pointer (or the number) at +OFF of the object the word SYM (a data symbol, e.g. `_cpp`, or an @cell) points to - state of a structure an init call allocated */
              else if (gk == GG_CALL && nt >= 3) { gcopy(g->name, sizeof g->name, tok[1], "name"); char cb[GTXT]; cb[0] = 0; for (int i = 2; i < nt; i++) { if (strlen(cb) + strlen(tok[i]) + 2 >= sizeof cb) { fprintf(stderr, "graph spec: gcall too long\n"); exit(2); } strcat(cb, tok[i]); strcat(cb, " "); } g->text = gdupt(cb); }
              else { gcopy(g->name, sizeof g->name, tok[1], "name");
                  if (gk == GG_COPY && nt >= 3) gcopy(g->tname, sizeof g->tname, tok[2], "tname");
                  if (gk == GG_PTR && nt >= 3) { gcopy(g->tname, sizeof g->tname, tok[2], "tname"); if (nt >= 4) g->pct = (unsigned)atoi(tok[3]); if (nt >= 5) g->a = gnum(tok[4]); }   /* gptr NAME TYPE [PCT [DELTA]] */
                  if (gk == GG_SET && nt >= 3 && tok[2][0] == '&') { g->kind = GG_PTR; gcopy(g->tname, sizeof g->tname, tok[2] + 1, "tname"); g->pct = 100; g->a = nt >= 4 ? gnum(tok[3]) : 0; }   /* gset NAME &TYPE [DELTA]: the cell (data symbol or @cell) = address of a fresh TYPE node built per trial, translated per image */
                  else if (gk == GG_SET && nt >= 3) g->a = gnum(tok[2]);
                  if (gk == GG_WATCH && nt >= 3) g->a = gnum(tok[2]);
                  if (gk == GG_ENV && nt >= 3) g->text = gdupt(tok[2]); }
              ct = NULL; continue; } }
        if (!strcmp(tok[0], "func") && nt >= 2) { if (ngfuncs >= (int)(sizeof gfuncs / sizeof *gfuncs)) { fprintf(stderr, "graph spec: too many funcs\n"); exit(2); } cf = &gfuncs[ngfuncs++]; memset(cf, 0, sizeof *cf); gcopy(cf->name, sizeof cf->name, tok[1], "name"); ct = NULL; continue; }
        if (cf && !strcmp(tok[0], "arg") && nt >= 3) {
            garg_t *a = &cf->a[cf->na++]; memset(a, 0, sizeof *a); a->n = atoi(tok[1]); a->pct = 100;
            if (!strcmp(tok[2], "ptr") && nt >= 4) { a->kind = GA_PTR; gcopy(a->tname, sizeof a->tname, tok[3], "tname"); if (nt >= 5) a->pct = atoi(tok[4]);  if (nt >= 6) a->a = gnum(tok[5]); /* arg N ptr TYPE [PCT [DELTA]]: DELTA (e.g. +3) is added to the built object's address: an unaligned/interior pointer, same in both images */ }
            else if (!strcmp(tok[2], "int") && nt >= 5) { a->kind = GA_INT; a->a = gnum(tok[3]); a->b = gnum(tok[4]); }
            else if (!strcmp(tok[2], "pick")) { a->kind = GA_PICK; for (int i = 3; i < nt && a->nv < 64; i++) a->v[a->nv++] = gnum(tok[i]); }
            else if (!strcmp(tok[2], "fnq") && nt >= 5) { a->kind = GA_FNQ; a->a = gnum(tok[3]); for (int i = 4; i < nt && a->nv < 64; i++) a->v[a->nv++] = gnum(tok[i]); }   /* arg N fnq IDX V1 [V2..]: argument N is the address of callback IDX (0..15; records r3, returns one of the values): a function pointer passed in an argument register */
            else if (!strcmp(tok[2], "cell") && nt >= 4 && tok[3][0] == '@') { a->kind = GA_CELL; a->text = gdupt(tok[3]); if (nt >= 5) a->a = gnum(tok[4]); }   /* arg N cell @CELL [DELTA]: argument N = the value a `gcall @CELL` stored (r3 of that call in the image under test) plus DELTA (cov13, requested by F: the handle from an earlier gcall passed to the function under test) */
            else if (!strcmp(tok[2], "rand")) a->kind = GA_RAND; else if (!strcmp(tok[2], "null")) a->kind = GA_NULL;
            else if (!strcmp(tok[2], "str") && nt >= 4) { a->kind = GA_STR; a->text = gdupt(tok[3]); }
            else if (!strcmp(tok[2], "rel") && nt >= 6) { a->kind = GA_REL; a->b = (unsigned)atoi(tok[3]); a->a = !strcmp(tok[4], "deref"); for (int i = 5; i < nt && a->nv < 64; i++) a->v[a->nv++] = gnum(tok[i]); }   /* arg N rel M val|deref D1 [D2..]: the value of argument M (val) or the word it points to (deref) plus one of the deltas (an iterator / pointer into an object another argument holds); M must be an earlier line */
            else if (!strcmp(tok[2], "utab") && nt >= 10) { a->kind = GA_UTAB; a->a = gnum(tok[3]); for (int i = 0; i < 4; i++) a->v[i] = gnum(tok[4 + i]); a->pct = atoi(tok[8]); a->text = gdupt(tok[9]); }   /* arg N utab NBUCKETS TABCTOR BINDCTOR SETNAME INSERT PCT name|name..: see apply_graph */
            else if (!strcmp(tok[2], "name")) { a->kind = GA_NAME; if (nt >= 4) a->pct = atoi(tok[3]); }
            continue;
        }
        if (ct && nt >= 2 && ct->nf >= GMAXF) { fprintf(stderr, "graph spec: type %s has more than %d fields (the rest would be silently dropped)\n", ct->name, GMAXF); exit(2); }   /* Nov 13: the cap was 96 and silent - OPFLAGS (268 class words) and the 128-slot vtable types lost their tails */
        if (ct && nt >= 2) {
            gfield_t *g = &ct->f[ct->nf]; memset(g, 0, sizeof *g); g->off = gnum(tok[1]); g->a = 0; g->b = 0; g->c = 100;
            if (!strcmp(tok[0], "ptr") && nt >= 3) { g->kind = GF_PTR; gcopy(g->tname, sizeof g->tname, tok[2], "tname"); if (nt >= 4) g->c = gnum(tok[3]); if (nt >= 5) g->a = gnum(tok[4]); }   /* ptr OFF TYPE [PCT [DELTA]]: DELTA is added to the built object's address (a pointer to the element inside an allocation that has a header word) */
            else if (!strcmp(tok[0], "rlist") && nt >= 4) { g->kind = GF_RLIST; g->a = gnum(tok[2]); g->b = gnum(tok[3]); }
            else if (!strcmp(tok[0], "list") && nt >= 6) { g->kind = GF_LIST; gcopy(g->tname, sizeof g->tname, tok[2], "tname"); g->a = gnum(tok[3]); g->b = gnum(tok[4]); g->c = gnum(tok[5]); }
            else if ((!strcmp(tok[0], "u8") || !strcmp(tok[0], "u16") || !strcmp(tok[0], "u32")) && nt >= 4) { g->kind = tok[0][1] == '8' ? GF_U8 : tok[0][1] == '1' ? GF_U16 : GF_U32; g->a = gnum(tok[2]); g->b = gnum(tok[3]); }
            else if (!strcmp(tok[0], "rand")) g->kind = GF_RAND;
            else if (!strcmp(tok[0], "set") && nt >= 3) { g->kind = GF_SET; g->a = gnum(tok[2]); }
            else if (!strcmp(tok[0], "self") && nt >= 3) { g->kind = GF_SELF; g->a = gnum(tok[2]); }   /* self DST DELTA: word at DST = this object's own address + DELTA (an intrusive list head pointing at its own sentinel) */
            else if (!strcmp(tok[0], "padd") && nt >= 4) { g->kind = GF_PADD; g->a = gnum(tok[2]); for (int i = 3; i < nt && g->n < 8; i++) g->v[g->n++] = gnum(tok[i]); }   /* padd DST SRC D1 [D2..]: word at DST = word at SRC + one of the deltas (a pointer into the same buffer, e.g. an end pointer a whole number of records past the start) */
            else if (!strcmp(tok[0], "pick")) { g->kind = GF_PICK; for (int i = 2; i < nt && g->n < 8; i++) g->v[g->n++] = gnum(tok[i]); }
            else if (!strcmp(tok[0], "hash") && nt >= 7) { g->kind = GF_HASH; gcopy(g->tname, sizeof g->tname, tok[2], "tname"); g->a = gnum(tok[3]); g->b = gnum(tok[4]); g->c = gnum(tok[5]); g->n = (int)gnum(tok[6]); }
            else if (!strcmp(tok[0], "parr") && nt >= 6) { g->kind = GF_PARR; gcopy(g->tname, sizeof g->tname, tok[2], "tname"); g->c = gnum(tok[3]); g->a = gnum(tok[4]); g->b = gnum(tok[5]); }
            else if (!strcmp(tok[0], "dptr") && nt >= 3) { g->kind = GF_DPTR; gcopy(g->tname, sizeof g->tname, tok[2], "tname"); }   /* dptr OFF NAME: +OFF = the address of the FNFUZZ_DATA symbol NAME in the image under test (a vtable pointer: the object's class vtable lives in the image data, at a different address in each image) */
            else if (!strcmp(tok[0], "fn")) g->kind = GF_FN;
            else if (!strcmp(tok[0], "fnd")) g->kind = GF_FND;
            else if (!strcmp(tok[0], "slotrec") && nt >= 4) { g->kind = GF_SLOTREC; g->a = gnum(tok[2]); g->b = gnum(tok[3]); }   /* slotrec OFF FIRST LAST: +OFF+4*j (j = FIRST..LAST) = trampoline j: a call through the word records the slot index j, r3..r10 and f1..f13 (a libGL dispatch table) */
            else if (!strcmp(tok[0], "fnrec")) g->kind = GF_FNREC;
            else if (!strcmp(tok[0], "fnrecv")) g->kind = GF_FNRECV;
            else if (!strcmp(tok[0], "fnrecw")) g->kind = GF_FNRECW;
            else if (!strcmp(tok[0], "fnrecp")) g->kind = GF_FNRECP;
            else if (!strcmp(tok[0], "fnrec1")) g->kind = GF_FNREC1;
            else if (!strcmp(tok[0], "daddr") && nt >= 3) { g->kind = GF_DADDR; gcopy(g->tname, sizeof g->tname, tok[2], "tname"); g->a = nt >= 4 ? gnum(tok[3]) : 0; }   /* daddr OFF NAME [DELTA]: +OFF = the ADDRESS of the FNFUZZ_DATA symbol NAME in the image under test plus DELTA (a vtable that is itself the data symbol, e.g. `*this = &ptrTo_Block__dtor_*`) */
            else if (!strcmp(tok[0], "fnaddr") && nt >= 3) { g->kind = GF_FNADDR; gcopy(g->tname, sizeof g->tname, tok[2], "tname"); g->a = nt >= 4 ? gnum(tok[3]) : 0; }   /* fnaddr OFF NAME [DELTA]: +OFF = the address of the ledger row NAME in the image under test (stock address on the stock side, rebuilt address on the rebuilt side) plus DELTA (cov14, requested by F: hand-built vtables pointing at the image's own implementations) */
            else if (!strcmp(tok[0], "dval") && nt >= 3) { g->kind = GF_DVAL; gcopy(g->tname, sizeof g->tname, tok[2], "tname"); g->a = nt >= 4 ? gnum(tok[3]) : 0; }   /* dval OFF NAME [DELTA]: +OFF = the word stored at the FNFUZZ_DATA symbol NAME of the image under test, plus DELTA (the class vtable address a `PTR_vtable_*` cell holds; an object's +0 is that + 8) */
            else if (!strcmp(tok[0], "fnq") && nt >= 4) { g->kind = GF_FNQ; g->c = gnum(tok[2]); for (int i = 3; i < nt && g->n < 8; i++) g->v[g->n++] = gnum(tok[i]); }   /* fnq OFF IDX V1 [V2..]: +OFF = callback number IDX (0..15; records r3, returns one of the values: a virtual method that returns a qualifier, a basic type, a count) */
            else if (!strcmp(tok[0], "fnqp") && nt >= 4) { g->kind = GF_FNQP; g->c = gnum(tok[2]); gcopy(g->tname, sizeof g->tname, tok[3], "tname"); g->a = nt >= 5 ? gnum(tok[4]) : 100; }   /* fnqp OFF IDX TYPE [PCT]: same, the callback returns a pointer to a fresh TYPE node (a virtual method that returns a child / a type object), NULL in 100-PCT percent */
            else if (!strcmp(tok[0], "fnrec3")) g->kind = GF_FNREC3;
            else if (!strcmp(tok[0], "fnrec3a")) g->kind = GF_FNREC3A;
            else if (!strcmp(tok[0], "fnreca")) g->kind = GF_FNRECA;
            else if (!strcmp(tok[0], "ffill") && nt >= 5) { g->kind = GF_FFILL; g->a = gnum(tok[2]); float lo = (float)atof(tok[3]), hi = (float)atof(tok[4]); memcpy(&g->v[0], &lo, 4); memcpy(&g->v[1], &hi, 4); }   /* ffill OFF LEN LO HI: LEN bytes of random floats in LO..HI (1 in 16 is NaN / +-inf / -0) */
            else if (!strcmp(tok[0], "objfill") && nt >= 3) { g->kind = GF_OBJFILL; g->a = gnum(tok[2]); }   /* objfill OFF LEN: LEN bytes of obj-profile words (pointers to 0x40-aligned arena slots, vtable-page pointers every 16th word, else zero / small): a field block whose pointers must be dereferenceable */
            else if (!strcmp(tok[0], "randfill") && nt >= 3) { g->kind = GF_RANDFILL; g->a = gnum(tok[2]); g->b = nt >= 4 ? gnum(tok[3]) : 4096; }
            else if (!strcmp(tok[0], "istr") && nt >= 3) { g->kind = GF_ISTR; g->text = gdupt(tok[2]); }   /* the characters inline at OFF (one of a|b|c) */
            else if (!strcmp(tok[0], "warr") && nt >= 6) { g->kind = GF_WARR; g->c = gnum(tok[2]); g->a = gnum(tok[3]); g->b = gnum(tok[4]); for (int i = 5; i < nt && g->n < 8; i++) g->v[g->n++] = gnum(tok[i]); }   /* warr OFF COUNTOFF MIN MAX v..: OFF = pointer to an array of count words drawn from v, COUNTOFF = the count word */
            else if (!strcmp(tok[0], "bits") && nt >= 3) { g->kind = GF_BITS; g->a = gnum(tok[2]); }
            else if (!strcmp(tok[0], "str") && nt >= 3) { g->kind = GF_STR; g->text = gdupt(tok[2]); }
            else continue;
            ct->nf++;
        }
    }
    fclose(f);
}
static gtype_t *gfind_type(const char *n) { for (int i = 0; i < ngtypes; i++) if (!strcmp(gtypes[i].name, n)) return &gtypes[i]; fprintf(stderr, "graphspec: no type %s\n", n); exit(2); }
static unsigned gb_build(gtype_t *t, int depth);
static unsigned gb_build_named(const char *tname) { return gb_build(gfind_type(tname), 0); }
static int gs_nop(int a) { return a; }
static unsigned gb_alloc(unsigned size) { unsigned a = gb_next; gb_next += (size + 15) & ~15u; if (gb_next > GM_LO) { static const char m[] = "graph spec: the object pool (0x15000 bytes by default, FNFUZZ_ARENA_KB enlarges it) is exhausted - shrink the types reachable from this function\n"; (void)!write(2, m, sizeof m - 1); _exit(9); } memset((void *)a, 0, size); return a; }
static unsigned grange(unsigned lo, unsigned hi) { return hi <= lo ? lo : lo + rnd32() % (hi - lo + 1); }
static unsigned gb_build(gtype_t *t, int depth) {
    if (t->share && t->inst) return t->inst;
    unsigned a = gb_alloc(t->size); unsigned char *b = (unsigned char *)a; if (t->share) t->inst = a;
    if (getenv("FNFUZZ_GTRACE")) fprintf(stderr, "gb %*s%s +%x @%x\n", depth, "", t->name, t->size, a - ARENA_BASE);   /* debugging: which types a function graph allocates, in order */
    static int maxdepth = -1; if (maxdepth < 0) { const char *e = getenv("FNFUZZ_GDEPTH"); maxdepth = e ? atoi(e) : 6; }   /* FNFUZZ_GDEPTH: nesting limit of the graph builder (default 6; a node deeper than that stays zero-filled) */
    if (depth > maxdepth) return a;
    for (int i = 0; i < t->nf; i++) {
        gfield_t *g = &t->f[i];
        switch (g->kind) {
        case GF_PTR: if (rnd32() % 100 < g->c) *(unsigned *)(b + g->off) = gb_build(gfind_type(g->tname), depth + 1) + g->a; break;
        case GF_RLIST: { unsigned n = grange(g->a, g->b), prev = 0, pos = 1 + rnd32() % 3; for (unsigned k = 0; k < n; k++) { unsigned e = gb_alloc(12), len = 1 + rnd32() % 4; *(unsigned *)(e + 4) = pos; *(unsigned *)(e + 8) = len; pos += len + rnd32() % 4;
                if (prev) *(unsigned *)prev = e; else *(unsigned *)(b + g->off) = e; prev = e; } break; }
        case GF_LIST: { unsigned n = grange(g->a, g->b), prev = 0; for (unsigned k = 0; k < n; k++) { unsigned e = gb_build(gfind_type(g->tname), depth + 1); if (prev) *(unsigned *)((unsigned char *)prev + g->c) = e; else *(unsigned *)(b + g->off) = e; prev = e; } break; }
        case GF_HASH: { unsigned nn = grange(g->a, g->b); unsigned nameoff = g->c; unsigned mask = (unsigned)g->n; unsigned *bk = (unsigned *)(b + g->off);
            for (unsigned k = 0; k < nn; k++) { unsigned e = gb_build(gfind_type(g->tname), depth + 1); unsigned nm = 1 + k * 3 + rnd32() % 3;
                *(unsigned *)(e + nameoff) = nm; *(unsigned *)e = bk[nm & mask]; bk[nm & mask] = e; if (g_nnames < 64) g_names[g_nnames++] = nm; }
            break; }
        case GF_PARR: { unsigned nn = grange(g->a, g->b); unsigned arr = gb_alloc(nn * 4 + 4);
            for (unsigned k = 0; k < nn; k++) *(unsigned *)(arr + k * 4) = gb_build(gfind_type(g->tname), depth + 1);
            *(unsigned *)(b + g->off) = arr; *(unsigned *)(b + g->c) = nn; break; }
        case GF_ISTR: { char txt[GTXT]; gcopy(txt, sizeof txt, g->text, "spec string"); int na = 1; for (char *q = txt; *q; q++) if (*q == '|') na++;
            int pick = rnd32() % na; char *s0 = txt; for (int k = 0; k < pick; k++) s0 = strchr(s0, '|') + 1; char *e = strchr(s0, '|'); if (e) *e = 0; memcpy(b + g->off, s0, strlen(s0) + 1); break; }
        case GF_WARR: { unsigned nn = grange(g->a, g->b); unsigned arr = gb_alloc(nn * 4 + 4); for (unsigned k = 0; k < nn; k++) *(unsigned *)(arr + k * 4) = g->v[rnd32() % g->n];
            *(unsigned *)(b + g->off) = arr; if (g->c != 0xffffffffu) *(unsigned *)(b + g->c) = nn; break; }
        case GF_FN: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_nop; break;
        case GF_DPTR: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gaddr(g->tname); break;
        case GF_FND: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_nopd; break;
        case GF_FNREC: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_rec; break;
        case GF_SLOTREC: for (unsigned j = g->a; j <= g->b && j < GS_NSLOT; j++) *(unsigned *)(b + g->off + 4 * j) = (unsigned)(uintptr_t)gs_slot_tr + 32 * j; break;
        case GF_FNRECV: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_recv; break;
        case GF_FNRECW: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_recw; break;
        case GF_FNRECP: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_recp; break;
        case GF_FNREC1: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_rec1; break;
        case GF_DVAL: *(unsigned *)(b + g->off) = *gaddr(g->tname) + g->a; break;
        case GF_FNADDR: { unsigned long fa = 0; for (int c2 = 0; c2 < g_nc; c2++) if (!strcmp(g_cs[c2].name, g->tname)) { fa = g_ap[cur_img] + ((cur_img ? g_cs[c2].reb_off : g_cs[c2].stock_addr) - (cur_img ? g_areb : g_astock)); break; } if (!fa) { fprintf(stderr, "graph spec: fnaddr %s is not a ledger row\n", g->tname); _exit(9); } *(unsigned *)(b + g->off) = (unsigned)fa + g->a; break; }
        case GF_DADDR: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gaddr(g->tname) + g->a; break;
        case GF_FNQ: if (g->c < 16) { gs_qv[g->c] = g->v[rnd32() % g->n]; *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_qtab[g->c]; } break;
        case GF_FNQP: if (g->c < 16) { gs_qv[g->c] = (rnd32() % 100 < g->a) ? gb_build(gfind_type(g->tname), depth + 1) : 0; *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_qtab[g->c]; } break;
        case GF_FFILL: { float lo, hi; memcpy(&lo, &g->v[0], 4); memcpy(&hi, &g->v[1], 4); for (unsigned k = 0; k + 4 <= g->a; k += 4) { unsigned r = rnd32(), w; if ((r & 15) == 0) { static const unsigned sp[4] = { 0x7fc00000u, 0x7f800000u, 0xff800000u, 0x80000000u }; w = sp[(r >> 4) & 3]; } else { float f = lo + (hi - lo) * ((float)(rnd32() >> 8) / 16777216.0f); memcpy(&w, &f, 4); } *(unsigned *)(b + g->off + k) = w; } break; }
        case GF_OBJFILL: for (unsigned k = 0; k + 4 <= g->a; k += 4) *(unsigned *)(b + g->off + k) = ((k / 4) % 16 == 0) ? vt_ptr() : obj_word(); break;
        case GF_RANDFILL: for (unsigned k = 0; k + 4 <= g->a; k += 4) *(unsigned *)(b + g->off + k) = rnd32() % g->b; break;   /* LEN bytes of small random words: a block of fields the code only reads */
        case GF_U8: b[g->off] = (unsigned char)grange(g->a, g->b); break;
        case GF_U16: *(unsigned short *)(b + g->off) = (unsigned short)grange(g->a, g->b); break;
        case GF_U32: *(unsigned *)(b + g->off) = grange(g->a, g->b); break;
        case GF_RAND: *(unsigned *)(b + g->off) = rnd32(); break;
        case GF_SET: *(unsigned *)(b + g->off) = g->a; break;
        case GF_PICK: *(unsigned *)(b + g->off) = g->v[rnd32() % g->n]; break;
        case GF_SELF: *(unsigned *)(b + g->off) = a + g->a; break;
        case GF_PADD: *(unsigned *)(b + g->off) = *(unsigned *)(b + g->a) + g->v[rnd32() % g->n]; break;
        case GF_FNREC3: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_rec3; break;
        case GF_FNREC3A: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_rec3a; break;
        case GF_FNRECA: *(unsigned *)(b + g->off) = (unsigned)(uintptr_t)gs_reca; break;
        case GF_BITS: *(unsigned *)(b + g->off) = rnd32() & g->a; break;
        case GF_STR: { char txt[GTXT]; gcopy(txt, sizeof txt, g->text, "spec string"); int na = 1; for (char *q = txt; *q; q++) if (*q == '|') na++;
            int pick = rnd32() % na; char *s0 = txt; for (int k = 0; k < pick; k++) { s0 = strchr(s0, '|') + 1; } char *e = strchr(s0, '|'); if (e) *e = 0;
            { char *w = s0; for (char *r = s0; *r; r++) { if (r[0] == '\\' && r[1] == 'r') { *w++ = '\r'; r++; } else if (r[0] == '\\' && r[1] == 'n') { *w++ = '\n'; r++; } else *w++ = *r; } *w = 0; }   /* \r and \n in the text are the control characters */
            unsigned sa = gb_alloc((unsigned)strlen(s0) + 1); memcpy((void *)sa, s0, strlen(s0) + 1); *(unsigned *)(b + g->off) = sa; break; }
        }
    }
    return a;
}
/* build the graph for function `name` and store the declared arguments into ia[]; returns 1 when the function has a spec */
static unsigned gs_seed; static char gs_utab[24][40]; static int ngs_utab, gs_utab_on;
static int apply_graph(const char *name, unsigned *ia, unsigned *sa) {   /* `arg N` with N = 8..15 sets the caller-stack word N-8 (the 9th.. integer parameter) */
    int nalt = 0, alt[16]; for (int i = 0; i < ngfuncs && nalt < 16; i++) if (!strcmp(gfuncs[i].name, name)) alt[nalt++] = i;   /* several `func` blocks of one name are alternatives, one is drawn per trial */
    snprintf(gs_curfunc, sizeof gs_curfunc, "%s", name);
    if (nalt) { int i = alt[nalt > 1 ? rnd32() % nalt : 0];
        gfunc_t *f = &gfuncs[i]; for (int ti = 0; ti < ngtypes; ti++) gtypes[ti].inst = 0; gb_next = ARENA_BASE + 0x1000; g_nnames = 0; gm_next = GM_LO; gs_first_cnt = 0xffffffffu; gs_lg_n = 0xffffffffu;
        ngcell = 0; memset(gcell_val, 0, sizeof gcell_val);   /* the @cells start every trial empty */
        for (int q = 0; q < nglobs; q++) { gglob_t *g = &gglobs[q]; if (g->kind != GG_CALL || (g->func[0] && strcmp(g->func, name))) continue;   /* `gcall @CELL FUNC arg..`: FUNC (a ledger row) is called IN THE IMAGE UNDER TEST with the arguments (numbers or @CELLs); its r3 is stored in @CELL before the graph is built */
            char tb[GTXT]; snprintf(tb, sizeof tb, "%s", g->text); char *sv = NULL, *fn = strtok_r(tb, " ", &sv); unsigned av[8]; int nav = 0; memset(av, 0, sizeof av);
            for (char *t = strtok_r(NULL, " ", &sv); t && nav < 8; t = strtok_r(NULL, " ", &sv)) { if (t[0] == 's' && t[1] == ':') { char tx[GTXT]; snprintf(tx, sizeof tx, "%s", t + 2); int na = 1; for (char *q2 = tx; *q2; q2++) if (*q2 == '|') na++; int pk = na > 1 ? (int)(rnd32() % (unsigned)na) : 0; char *x = tx; for (int k = 0; k < pk; k++) x = strchr(x, '|') + 1; char *xe = strchr(x, '|'); if (xe) *xe = 0; unsigned sa = gb_alloc((unsigned)strlen(x) + 1); char *d = (char *)sa; for (; *x; x++) *d++ = *x == '~' ? ' ' : *x == '^' ? '\n' : *x == '%' ? '#' : *x; *d = 0; av[nav++] = sa; } else av[nav++] = t[0] == '@' ? *gcell(t) : gnum(t); }
            unsigned long fa = 0; for (int c = 0; c < g_nc; c++) if (fn && !strcmp(g_cs[c].name, fn)) fa = g_ap[cur_img] + ((cur_img ? g_cs[c].reb_off : g_cs[c].stock_addr) - (cur_img ? g_areb : g_astock));
            if (!fa) { fprintf(stderr, "graph spec: gcall: function %s is not a ledger row\n", fn ? fn : "?"); _exit(9); }
            const char *gh = getenv("FNFUZZ_GCALL_REALHEAP"); in_gcall = gh && *gh == '1';
            unsigned res = ((unsigned (*)(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned))fa)(av[0], av[1], av[2], av[3], av[4], av[5], av[6], av[7]);
            in_gcall = 0;
            *gaddr(g->name) = res; if (getenv("FNFUZZ_GCALLDUMP")) fprintf(stderr, "  [%s gcall %s(%x %x %x %x) -> %x -> %s]\n", cur_img ? "R" : "S", fn, av[0], av[1], av[2], av[3], res, g->name); }
        for (int k = 0; k < f->na; k++) { garg_t *a = &f->a[k]; if (a->n < 0 || a->n >= 16) continue; unsigned *slot = a->n < 8 ? &ia[a->n] : &sa[a->n - 8];
            switch (a->kind) {
            case GA_PTR: *slot = (rnd32() % 100 < (unsigned)a->pct) ? gb_build(gfind_type(a->tname), 0) + a->a : 0; break;
            case GA_INT: *slot = grange(a->a, a->b); break;
            case GA_PICK: *slot = a->v[rnd32() % a->nv]; break;
            case GA_FNQ: if (a->a < 16) { gs_qv[a->a] = a->v[rnd32() % a->nv]; *slot = (unsigned)(uintptr_t)gs_qtab[a->a]; } break;
            case GA_CELL: *slot = *gcell(a->text) + a->a; break;
            case GA_RAND: *slot = rnd32(); break;
            case GA_NULL: *slot = 0; break;
            case GA_STR: { char txt[GTXT]; gcopy(txt, sizeof txt, a->text, "spec string"); int na = 1; for (char *q = txt; *q; q++) if (*q == '|') na++;
                int pick = rnd32() % na; char *s0 = txt; for (int q = 0; q < pick; q++) s0 = strchr(s0, '|') + 1; char *e = strchr(s0, '|'); if (e) *e = 0;
                unsigned sa = gb_alloc((unsigned)strlen(s0) + 1); memcpy((void *)sa, s0, strlen(s0) + 1); *slot = sa; break; }
            case GA_UTAB: {   /* Dec 13, #264: a BindingTable built by the STOCK's own code (BindingTable ctor, Binding ctor, Binding__SetName, BindingTable__InsertSingleUniform), identically in both images' children: spec `arg N utab NBUCKETS TABCTOR BINDCTOR SETNAME INSERT PCT n1|n2|..` (stock file vaddrs;
                each name is inserted with PCT percent). The stock functions run on the stock image in BOTH children (the rebuilt child installs the stock image's import stubs too, so malloc is the arena heap there as well); their import trace is discarded afterwards. FNFUZZ_UTABCLS=1 prints the lookup class of the first `str` argument. */
                unsigned tab = gb_alloc(0x48); memset((void *)tab, 0, 0x48); if (getenv("FNFUZZ_MALLOCLOG")) fprintf(stderr, "MLOGBEGIN %c\n", cur_img ? 'R' : 'S');
                if (interpose && cur_img == 1) install_stubs(0);
                typedef int (*f2_t)(unsigned, unsigned); typedef int (*f3_t)(unsigned, unsigned, unsigned);
                unsigned long b0 = g_ap[0] - g_astock; f2_t tctor = (f2_t)(b0 + a->v[0]), bctor = (f2_t)(b0 + a->v[1]), setn = (f2_t)(b0 + a->v[2]); f3_t ins = (f3_t)(b0 + a->v[3]);
                tctor(tab, a->a); ngs_utab = 0;
                char txt[GTXT]; gcopy(txt, sizeof txt, a->text, "spec string");
                for (char *s0 = txt; s0 && *s0 && ngs_utab < 24; ) { char *e = strchr(s0, '|'); if (e) *e = 0;
                    if (rnd32() % 100 < (unsigned)a->pct) { unsigned o = gb_alloc(0x40), nb = gb_alloc((unsigned)strlen(s0) + 1); memset((void *)o, 0, 0x40); memcpy((void *)nb, s0, strlen(s0) + 1);
                        bctor(o, 0); setn(o, nb); ins(tab, o, 0); snprintf(gs_utab[ngs_utab++], 40, "%s", s0); }
                    s0 = e ? e + 1 : NULL; }
                *slot = tab;
                if (getenv("FNFUZZ_MALLOCLOG")) fprintf(stderr, "MLOGSTART %c seed %u\n", cur_img ? 'R' : 'S', gs_seed);
                if (interpose) { ncalls_c = 0; trace_c = 0; memset(mask_c, 0, sizeof mask_c); memset(cnt_stub, 0, sizeof cnt_stub); ret_state = (unsigned long long)0x5bd1e995ULL * (unsigned)tab + 1 + ((unsigned long long)replyseed << 33); }   /* same in both children */
                gs_utab_on = 1; break; }
            case GA_REL: { unsigned *ms = a->b < 8 ? &ia[a->b] : &sa[a->b - 8]; unsigned base = a->a ? *(unsigned *)(uintptr_t)*ms : *ms; *slot = base + a->v[rnd32() % a->nv]; break; }
            case GA_NAME: *slot = (g_nnames && rnd32() % 100 < (unsigned)a->pct) ? g_names[rnd32() % g_nnames] : 1 + rnd32() % 40; break;
            } }
        if (gs_utab_on && getenv("FNFUZZ_UTABCLS")) for (int k = 0; k < f->na; k++) if (f->a[k].kind == GA_STR) { const char *nm = (const char *)(uintptr_t)(f->a[k].n < 8 ? ia[f->a[k].n] : sa[f->a[k].n - 8]); char t[64]; const char *cl = "miss"; int sfx = 0, ret = 0, mat = 0;
            for (int q = 0; q < ngs_utab; q++) { if (!strcmp(gs_utab[q], nm)) mat = 1; snprintf(t, sizeof t, "%s[0]", nm); if (!strcmp(gs_utab[q], t)) ret = 1; snprintf(t, sizeof t, "%s._bk", nm); if (!strncmp(gs_utab[q], t, strlen(t))) sfx = 1; snprintf(t, sizeof t, "%s[0]._bk", nm); if (!strncmp(gs_utab[q], t, strlen(t))) sfx = 1; }
            cl = mat ? "match" : ret ? "retry" : sfx ? "suffix" : "miss"; fprintf(stderr, "UTABCLS img %c seed %u name %s class %s n %d\n", cur_img ? 'R' : 'S', gs_seed, nm, cl, ngs_utab); break; }
        gs_utab_on = 0;
        ncur_watch = 0; ncfstr = 0;
        for (int q = 0; q < nglobs; q++) { gglob_t *g = &gglobs[q]; if (g->func[0] && strcmp(g->func, name)) continue;
            switch (g->kind) {
            case GG_COPY: { gtype_t *t = gfind_type(g->tname); unsigned src = gb_build(t, 0); memcpy(gaddr(g->name), (void *)src, t->size); break; }
            case GG_PTR: *gaddr(g->name) = (rnd32() % 100 < g->pct) ? gb_build(gfind_type(g->tname), 0) + g->a : 0; break;
            case GG_SET: *gaddr(g->name) = g->a; break;
            case GG_POKE: { unsigned base = *gaddr(g->name); if (base < 0x1000 || (base & 3)) { fprintf(stderr, "graph spec: gpoke %s: the object it points to is NULL/misaligned (%08x) in %s\n", g->name, base, cur_img ? "rebuilt" : "stock"); _exit(9); } *(unsigned *)(base + g->a) = g->pct ? (unsigned)gnum(g->text) : gb_build(gfind_type(g->tname), 0); break; }
            case GG_WATCHP: if (ncur_watch < 8) { static int chs[8][4]; int *ch = chs[ncur_watch]; int nc = 0; char tb[64]; snprintf(tb, sizeof tb, "%s", g->text); for (char *t = strtok(tb, ","); t && nc < 4; t = strtok(NULL, ",")) { if (!strcmp(t, "-")) continue; ch[nc++] = (int)gnum(t); }   /* "-" = no chain: the words at *(@CELL or data word) + FINALOFF, e.g. the heap struct `_cpp` points at */ cur_watch[ncur_watch].p = gaddr(g->name); cur_watch[ncur_watch].words = (int)g->a; cur_watch[ncur_watch].chain = ch; cur_watch[ncur_watch].nchain = nc; cur_watch[ncur_watch].fin = (int)g->pct; cur_watch[ncur_watch].nodig = g->text2 != NULL; ncur_watch++; } break;
            case GG_WATCH: if (ncur_watch < 8) { cur_watch[ncur_watch].p = gaddr(g->name); cur_watch[ncur_watch].words = (int)g->a; cur_watch[ncur_watch].chain = NULL; cur_watch[ncur_watch].nodig = 0; ncur_watch++; } break;
            case GG_ENV: { char txt[GTXT]; gcopy(txt, sizeof txt, g->text, "spec string"); int na = 1; for (char *c2 = txt; *c2; c2++) if (*c2 == '|') na++;
                int pick = rnd32() % na; char *s0 = txt; for (int k = 0; k < pick; k++) s0 = strchr(s0, '|') + 1; char *e = strchr(s0, '|'); if (e) *e = 0;
                if (!strcmp(s0, "-")) unsetenv(g->name); else setenv(g->name, s0, 1); break; }
            default: break; } }
        return 1;
    }
    return 0;
}

/* semantics of the library imports the graph mocks model (the same for both images): the return objects declared by `ret`/`retpick`, and the list/stream operations whose effect on the arena the
   functions under test read back (PPParserAttachStream, PPStreamChunkListAddChunk, ...CreateFromChunkList, ...CreateFromChunk, ...GetStream). List head: +0 first, +8 count; node: +8 next, 0x40 bytes. */
static int gs_semantic(const char *nm, unsigned *a, unsigned *r) {
    #define INARENA(v) ((v) >= ARENA_BASE + 0x1000 && (v) <= ARENA_BASE + ARENA_SIZE - 0x50)
    int outdone = 0;
    for (int i = 0; i < ngouts; i++) if (!strcmp(gouts[i].name, nm) && (!gouts[i].func[0] || !strcmp(gouts[i].func, gs_curfunc))) { unsigned p = a[gouts[i].arg];
        if ((p & 3) == 0 && ((p >= 0xbf000000u && p < 0xbffffff0u) || INARENA(p))) *(unsigned *)p = gouts[i].v[rnd32() % gouts[i].nv]; outdone = 1; }
    for (int i = 0; i < ngrets; i++) if (!strcmp(grets[i].name, nm) && (!grets[i].func[0] || !strcmp(grets[i].func, gs_curfunc))) {
        if (grets[i].nv) { *r = grets[i].v[rnd32() % grets[i].nv]; return 1; }
        if (gb_next + 0x800 > GM_LO) return 0;
        if (grets[i].pct > 0 && grets[i].pct < 100 && rnd32() % 100 >= (unsigned)grets[i].pct) { *r = 0; return 1; }   /* `ret IMPORT TYPE PCT`: the object only PCT percent of the calls, else NULL */
        *r = gb_build(gfind_type(grets[i].tname), 0); return 1; }
    if (outdone) return 1;
    for (int q = 0; q < nglobs; q++) { gglob_t *g = &gglobs[q]; if (g->func[0] && strcmp(g->func, gs_curfunc)) continue;
        if (g->kind == GG_CFSTR && !strcmp(g->name, nm)) {   /* a CF property whose value is a string: a pointer to the characters in a harness pool (or NULL) */
            char txt[GTXT]; gcopy(txt, sizeof txt, g->text, "spec string"); int na = 1; for (char *c2 = txt; *c2; c2++) if (*c2 == '|') na++;
            int pick = rnd32() % na; char *s0 = txt; for (int k = 0; k < pick; k++) s0 = strchr(s0, '|') + 1; char *e = strchr(s0, '|'); if (e) *e = 0;
            if (!strcmp(s0, "-") || ncfstr >= 32) { *r = 0; return 1; }
            snprintf(cfstr_pool[ncfstr], sizeof cfstr_pool[0], "%s", s0); *r = (unsigned)(uintptr_t)cfstr_pool[ncfstr++]; return 1; }
        if (g->kind == GG_SCANDIR && !strcmp(nm, "scandir")) {   /* scandir(dir, &list, ...): n entries (struct dirent: d_name at +8), the array and the entries allocated on the heap the code frees */
            char txt[GTXT]; gcopy(txt, sizeof txt, g->text, "spec string"); char *nmz[16]; int nn = 0; for (char *p2 = strtok(txt, "|"); p2 && nn < 16; p2 = strtok(NULL, "|")) nmz[nn++] = p2;
            int n = (int)(rnd32() % (g->a + 1)); unsigned *lp = (unsigned *)a[1];
            if (gm_next < GM_LO) gm_next = GM_LO; if (!n || gm_next + 16 + 0x10 * 4 + (unsigned)n * 0x120 > GM_HI) { if (INARENA((unsigned)lp)) *lp = 0; *r = 0; return 1; }
            unsigned arr = gm_next + 16; gm_next += 16 + ((unsigned)n * 4 + 15 & ~15u); *(unsigned *)(arr - 16) = (unsigned)n * 4;
            for (int k = 0; k < n; k++) { unsigned d = gm_next + 16; gm_next += 16 + 0x110; *(unsigned *)(d - 16) = 0x108; memset((void *)d, 0, 0x108); const char *nn2 = nmz[rnd32() % nn]; memcpy((char *)d + 8, nn2, strlen(nn2) + 1); ((unsigned *)arr)[k] = d; }
            if ((((unsigned)lp & 3) == 0) && (((unsigned)lp >= 0xbf000000u && (unsigned)lp < 0xbffffff0u) || INARENA((unsigned)lp))) *lp = arr; *r = (unsigned)n; return 1; } }
    if (!strcmp(nm, "CFStringGetLength") && (const char *)a[0] >= cfstr_pool[0] && (const char *)a[0] <= cfstr_pool[31]) { *r = (unsigned)strlen((const char *)a[0]); return 1; }
    if (!strcmp(nm, "CFStringGetCStringPtr") && (const char *)a[0] >= cfstr_pool[0] && (const char *)a[0] <= cfstr_pool[31]) { *r = (rnd32() % 2) ? a[0] : 0; return 1; }
    if (!strcmp(nm, "CFStringGetCString") && (const char *)a[0] >= cfstr_pool[0] && (const char *)a[0] <= cfstr_pool[31]) { size_t L = strlen((const char *)a[0]); if (a[2] > L && a[1] && rnd32() % 5) { memcpy((void *)a[1], (const void *)a[0], L + 1); *r = 1; } else *r = 0; return 1; }
    if (!strcmp(nm, "CFRelease")) { *r = 0; return 1; }
    if (!strcmp(nm, "PPStreamGetStream")) {   /* (manager, buf, &count): the stream as pairs of words; count pairs (0, or 6..11), pair 5 = (number of entries c, first entry index), entries (type<<16 | small index, word) from pair 6 on: what _gleShaderDataUpdateParams walks */
        if (gs_lg_n == 0xffffffffu) { gs_lg_n = 6 + rnd32() % 6; gs_lg_c = rnd32() % 4; if (gs_lg_n - gs_lg_c < 6) gs_lg_c = 0; gs_lg_o = 6 + rnd32() % (gs_lg_n - gs_lg_c - 6 + 1); }   /* never 0: with an empty stream the code (stock too) hands _gleShaderDataUpdateParams a NULL buffer and faults at +0x28, which would hide everything after it */
        unsigned n = gs_lg_n; if (cur_img == 1 && imp_ctl && !strcmp(imp_ctl, "PPStreamGetStream")) n++;
        unsigned *cp = (unsigned *)a[2]; if (((unsigned)cp & 3) == 0 && (((unsigned)cp >= 0xbf000000u && (unsigned)cp < 0xbffffff0u) || INARENA((unsigned)cp))) *cp = n;
        if (a[1] >= GM_LO && n && a[1] < GM_HI - 8 * n) { unsigned *bf = (unsigned *)a[1]; bf[10] = gs_lg_c; bf[11] = gs_lg_o;
            for (unsigned k = 6; k < n; k++) { bf[2 * k] = (1 + rnd32() % 12) << 16 | rnd32() % 8; bf[2 * k + 1] = rnd32() % 4; } }
        *r = 0; return 1; }
    if (!strcmp(nm, "PPStreamAttachOperationsChunkList")) { if (INARENA(a[0])) *(unsigned *)(a[0] + 0x20) = a[1]; return 1; }
    if (!strcmp(nm, "PPStreamAttachParamBindingsChunkList")) { if (INARENA(a[0])) *(unsigned *)(a[0] + 0x10) = a[1]; return 1; }
    if (!strcmp(nm, "PPStreamAttachParamBindingArraysChunkList")) { if (INARENA(a[0])) *(unsigned *)(a[0] + 0x14) = a[1]; return 1; }
    if (!strcmp(nm, "PPStreamChunkListSort") || !strcmp(nm, "PPStreamAddOperation") || !strcmp(nm, "PPStreamAddParamBinding") || !strcmp(nm, "PPStreamAddOutputBinding") || !strcmp(nm, "PPStreamAddTempUsage")) return 1;   /* records are only handed over: no write through the arguments */
    if (!strcmp(nm, "PPParserAttachStream")) { if (INARENA(a[0])) *(unsigned *)(a[0] + 0x1c) = a[1]; return 1; }
    if (!strcmp(nm, "PPStreamChunkListAddChunk")) { if (INARENA(a[0]) && INARENA(a[1])) { unsigned *hd = (unsigned *)a[0]; *(unsigned *)(a[1] + 8) = 0;
            if (!hd[0]) hd[0] = a[1]; else { unsigned pp = hd[0]; for (int g = 0; g < 64 && INARENA(pp) && *(unsigned *)(pp + 8); g++) pp = *(unsigned *)(pp + 8); if (INARENA(pp)) *(unsigned *)(pp + 8) = a[1]; }
            hd[2]++; } return 1; }
    if (!strcmp(nm, "PPStreamChunkCreateFromChunk")) { if (INARENA(a[0]) && gb_next + 0x100 < GM_LO) { unsigned n = gb_alloc(0x40); memcpy((void *)n, (void *)a[0], 0x40); *(unsigned *)(n + 8) = 0; *r = n; } return 1; }
    if (!strcmp(nm, "PPStreamChunkListCreateFromChunkList")) { if (INARENA(a[0]) && gb_next + 0x1000 < GM_LO) { unsigned h = gb_alloc(0x10); memcpy((void *)h, (void *)a[0], 0x10); unsigned prev = 0, src = *(unsigned *)a[0]; *(unsigned *)h = 0;
            for (int g = 0; g < 16 && INARENA(src); g++, src = *(unsigned *)(src + 8)) { unsigned n = gb_alloc(0x40); memcpy((void *)n, (void *)src, 0x40); *(unsigned *)(n + 8) = 0; if (prev) *(unsigned *)(prev + 8) = n; else *(unsigned *)h = n; prev = n; }
            *r = h; } return 1; }
    if (!strcmp(nm, "PPStreamChunkListGetStream")) {   /* (list, buf, &count, stream): count = nodes in the list; buf (when non-NULL) gets count (first, last) index pairs, each below the first list's count (the params list; the param-array list refers to ranges of it) */
        unsigned n = 0, src = INARENA(a[0]) ? *(unsigned *)a[0] : 0; for (int g = 0; g < 16 && INARENA(src); g++, src = *(unsigned *)(src + 8)) n++;
        if (gs_first_cnt == 0xffffffffu) gs_first_cnt = n;
        if (((a[2] & 3) == 0) && ((a[2] >= 0xbf000000u && a[2] < 0xbffffff0u) || INARENA(a[2]))) *(unsigned *)a[2] = n;   /* the count goes to a stack local or an arena word */
        if (a[1] >= GM_LO && n && a[1] < GM_HI - 8 * n) { unsigned lim = gs_first_cnt ? gs_first_cnt : 1;
            for (unsigned k = 0; k < n; k++) { unsigned lo = k % lim, hi = lo + (rnd32() % 2 && lo + 1 < lim); ((unsigned *)a[1])[2 * k] = lo; ((unsigned *)a[1])[2 * k + 1] = hi; } }
        *r = 0; return 1; }
    #undef INARENA
    return 0;
}
static unsigned alarm_us = 300000;
static unsigned alarm_base(void) { const char *e = getenv("FNFUZZ_ALARM_US"); return e ? (unsigned)strtoul(e, 0, 10) : 300000u; }
static struct { unsigned addr, val; } cur_patch[16]; static int ncur_patch; static unsigned cur_apatch[8];   /* FNFUZZ_REPAIR: arena words the repair loop found must be pointers */
static unsigned tick_n, tick_ms;
/* FNFUZZ_TRAPAT=hexaddr[,hexaddr..] (#273): STOCK-image code addresses (the file vaddr, as in the .dis) are overwritten in the forked child with a `tw 31,0,0` trap before the function runs; the SIGTRAP handler sends all
   registers as UDP breadcrumbs (`G`) and ends the trial, so the instruction is never executed: look at a value (here: the function pointer an indirect call is about to branch to) without running its consequences. */
static void on_trap(int s, siginfo_t *si, void *ucv) {
    (void)si; ucontext_t *u = (ucontext_t *)ucv; unsigned *R = (unsigned *)&u->uc_mcontext->ss.r0;
    bc("G trap pc %x lr %x ctr %x srr1 %x", u->uc_mcontext->ss.srr0, u->uc_mcontext->ss.lr, u->uc_mcontext->ss.ctr, u->uc_mcontext->ss.srr1);
    for (int q = 0; q < 32; q += 8) bc("G r%d %x %x %x %x %x %x %x %x", q, R[q], R[q+1], R[q+2], R[q+3], R[q+4], R[q+5], R[q+6], R[q+7]);
    { const char *tr = getenv("FNFUZZ_TRAPDUMP"); unsigned ra = tr ? (unsigned)strtoul(tr, NULL, 0) : 12; unsigned a0 = R[ra & 31]; if (tr && strchr(tr, '+')) a0 += (unsigned)strtoul(strchr(tr, '+') + 1, NULL, 16);   /* FNFUZZ_TRAPDUMP=REG[+HEXOFFSET] */ unsigned buf[16]; vm_size_t got = 0;
      if (vm_read_overwrite(mach_task_self(), a0, sizeof buf, (vm_address_t)buf, &got) == KERN_SUCCESS && got == sizeof buf) {
          bc("G mem@r%u=%x %x %x %x %x %x %x %x", ra, a0, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7]); bc("G mem+20 %x %x %x %x %x %x %x %x", buf[8], buf[9], buf[10], buf[11], buf[12], buf[13], buf[14], buf[15]); }
      else bc("G mem@r%u=%x unreadable", ra, a0); }
    report(s, 0, 0, 0);
}
/* FNFUZZ_PCSAMPLE=ms (#273): in the forked child a repeating ITIMER_REAL tick (instead of the single ualarm) sends the interrupted pc/lr/sp/ctr as a UDP breadcrumb every ms milliseconds (Tiger rounds to ~10 ms),
   so a trial that takes the machine down leaves the last place it was running; the trial still ends (SIGALRM semantics) after alarm_us. */
static void on_tick(int s, siginfo_t *si, void *ucv) {
    (void)s; (void)si; ucontext_t *u = (ucontext_t *)ucv; tick_n++;
    bc("P %u pc %x lr %x r1 %x ctr %x", tick_n, u->uc_mcontext->ss.srr0, u->uc_mcontext->ss.lr, u->uc_mcontext->ss.r1, u->uc_mcontext->ss.ctr);
    if (tick_n * tick_ms * 1000u >= alarm_us) report(SIGALRM, 0, 0, 0);
}
/* ---- indirect-branch guard (default on; FNFUZZ_GUARD=0 turns it off) -------------------------------------------------------------------------------------------------------
   Nov 13 2026, #273: every G5 hang and kernel panic of the GLDriver fuzz runs was a fuzz child branching through a garbage function pointer into DATA and executing it: a data word with primary opcode 0 and
   extended opcode 256 (0x00000200/0x00000201 modulo 0x800: a small integer like 0x200 or 0xa00, an image pointer like 0x01710a00) is the PPC970 `attn` instruction, and executing it takes the machine down
   (Tools: Tests/userspace/gld_sc/attn_test.c). Tiger/PPC has no no-execute protection (nxtest.c), so a page protection cannot stop it. The guard runs in the HARNESS only, on the in-memory copy of the
   image under test in the forked child (never on a file, never in the rebuilt corpus or the kext): every `bcctr`/`bcctrl` in the image's __text is overwritten by `tw 31,0,0`; the SIGTRAP handler
   decodes the original instruction, evaluates its condition, and either emulates the branch (CTR is the target, LR is set for `bcctrl`) when the target lies in an executable segment of a loaded image
   (the images under test, the harness, the system libraries, the comm page), or ends the trial with status GUARD_STATUS: the wild call is never executed. The same is done to both images, so a
   branch that is wild in one and valid in the other still shows as a difference. Returns (`blr` with a corrupted LR) and branches inside libraries are not guarded. The child also opts out of the
   crash reporter (task exception ports -> none, the host handler turns the exception into the signal as usual): a trap per indirect call would otherwise cost ~260 ms of crashdump each. */
#define GUARD_STATUS 31
typedef struct { unsigned addr, orig; } gsite_t;
static gsite_t *gsites[2]; static int ngsites[2]; static unsigned gtext_lo[2], gtext_hi[2];
static unsigned gcode_lo[2048], gcode_hi[2048]; static char gcode_x[2048]; static int ngcode, guard_state;   /* gcode_x: the harness's own text (dyld image 0): only the exact stub / callback entries are valid targets there */
static void guard_prepare(void) {
    guard_state = getenv("FNFUZZ_GUARD") && !strcmp(getenv("FNFUZZ_GUARD"), "0") ? -1 : 1;
    if (guard_state < 0) return;
    for (unsigned i = 0; i < _dyld_image_count() && ngcode < 2048; i++) {
        const struct mach_header *mh = _dyld_get_image_header(i); intptr_t sl = _dyld_get_image_vmaddr_slide(i);
        const struct load_command *lc = (const struct load_command *)(mh + 1);
        for (unsigned k = 0; k < mh->ncmds; k++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize))
            if (lc->cmd == LC_SEGMENT) { const struct segment_command *sg = (const struct segment_command *)lc;
                if (!strcmp(sg->segname, "__TEXT") && ngcode < 2048) { gcode_lo[ngcode] = sg->vmaddr + (unsigned)sl; gcode_hi[ngcode] = sg->vmaddr + (unsigned)sl + sg->vmsize; gcode_x[ngcode] = i == 0; ngcode++; } }
    }
    /* dyld itself (/usr/lib/dyld, mapped at 0x8fe00000 on Tiger/PPC) is not in the _dyld_image list, yet every image's `__dyld_func_lookup` stub is `bctr` to its _dyld_func_lookup (0x8fe01008) and the
       dyld runtime API (__dyld_call_module_initializers_for_dylib ...) is called through it: without this range the guard ended the rebuilt libGLProgrammability's ___initialize_Cplusplus trials with
       status 31 while the stock (whose text the guard cannot mprotect, see #327) ran them unguarded. #327. */
    { const struct mach_header *dh = (const struct mach_header *)0x8fe00000u;
      if (dh->magic == MH_MAGIC && dh->filetype == MH_DYLINKER && ngcode < 2047) {
        const struct load_command *lc = (const struct load_command *)(dh + 1);
        for (unsigned k = 0; k < dh->ncmds; k++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize))
            if (lc->cmd == LC_SEGMENT) { const struct segment_command *sg = (const struct segment_command *)lc;
                if (!strcmp(sg->segname, "__TEXT")) { gcode_lo[ngcode] = sg->vmaddr; gcode_hi[ngcode] = sg->vmaddr + sg->vmsize; gcode_x[ngcode] = 0; ngcode++; } } } }
    gcode_lo[ngcode] = 0xffff8000u; gcode_hi[ngcode] = 0xffffffffu; ngcode++;   /* the comm page */
    gs_slot_init(); if (gs_slot_tr && ngcode < 2048) { gcode_lo[ngcode] = (unsigned)(uintptr_t)gs_slot_tr; gcode_hi[ngcode] = (unsigned)(uintptr_t)gs_slot_tr + GS_NSLOT * 32; gcode_x[ngcode] = 0; ngcode++; }   /* the slotrec trampolines */
    for (int im = 0; im < 2; im++) {
        const struct mach_header *mh = img_hdr[im]; if (!mh) continue;
        const struct load_command *lc = (const struct load_command *)(mh + 1); unsigned tv = 0; int haveT = 0;
        for (unsigned k = 0; k < mh->ncmds; k++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize))
            if (lc->cmd == LC_SEGMENT) { const struct segment_command *sg = (const struct segment_command *)lc; if (!strcmp(sg->segname, "__TEXT")) { tv = sg->vmaddr; haveT = 1; } }
        unsigned slide = (unsigned)mh - (haveT ? tv : 0); lc = (const struct load_command *)(mh + 1);
        for (unsigned k = 0; k < mh->ncmds; k++, lc = (const struct load_command *)((const char *)lc + lc->cmdsize))
            if (lc->cmd == LC_SEGMENT) { const struct segment_command *sg = (const struct segment_command *)lc;
                if (!strcmp(sg->segname, "__TEXT")) { const struct section *sc = (const struct section *)(sg + 1);
                    for (unsigned q = 0; q < sg->nsects; q++, sc++) if (!strcmp(sc->sectname, "__text")) { gtext_lo[im] = sc->addr + slide; gtext_hi[im] = sc->addr + slide + sc->size; } } }
        unsigned n = 0, cap = (gtext_hi[im] - gtext_lo[im]) / 4 + 1; gsites[im] = malloc(cap * sizeof(gsite_t));
        for (unsigned a = gtext_lo[im]; a + 4 <= gtext_hi[im]; a += 4) { unsigned w = *(unsigned *)a;
            if ((w & 0xfc0007feu) == 0x4c000420u && (((w >> 21) & 31) & 4)) { gsites[im][n].addr = a; gsites[im][n].orig = w; n++; } }
        ngsites[im] = (int)n;
    }
}
/* Nov 13 (#273 follow-up): the harness's own text is NOT code the function may branch to, except the import stubs and the fnq callbacks it hands out: a wild call to a small integer such as 0x5a1f landed mid-function in the
   harness, and the two images then returned through different frames (stock: clean return; rebuilt: LR = a stack address, SIGILL) - a harness artifact that looked like a Scheduler__advanceCycle defect. */
static int guard_code(unsigned t) {
    for (int i = 0; i < ngcode; i++) if (t >= gcode_lo[i] && t < gcode_hi[i]) {
        if (!gcode_x[i]) return 1;
        for (int q = 0; q < MAXSTUB; q++) if (stub_fns[q] && (unsigned)(uintptr_t)stub_fns[q] == t) return 1;
        for (int q = 0; q < 16; q++) if ((unsigned)(uintptr_t)gs_qtab[q] == t) return 1;
        return 0; }
    return 0; }
static void on_guard(int s, siginfo_t *si, void *ucv) {
    ucontext_t *u = (ucontext_t *)ucv; unsigned pc = u->uc_mcontext->ss.srr0; const gsite_t *g = gsites[cur_img]; int lo = 0, hi = ngsites[cur_img] - 1, f = -1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (g[m].addr == pc) { f = m; break; } if (g[m].addr < pc) lo = m + 1; else hi = m - 1; }
    if (f < 0) { on_trap(s, si, ucv); return; }   /* a trap that is not a guarded branch: whatever it was before (FNFUZZ_TRAPAT, or the code's own) */
    unsigned w = g[f].orig, bo = (w >> 21) & 31, bi = (w >> 16) & 31, cr = u->uc_mcontext->ss.cr;
    int taken = (bo & 0x10) || (((cr >> (31 - bi)) & 1) == ((bo >> 3) & 1));
    if (!taken) { u->uc_mcontext->ss.srr0 = pc + 4; return; }
    unsigned tgt = u->uc_mcontext->ss.ctr & ~3u;
    if (!guard_code(tgt)) { if (bc_child) bc("W wild branch to %x at pc %x (cur_img %d)", tgt, pc, cur_img); report(GUARD_STATUS, tgt, 0, 0); }
    if (w & 1) u->uc_mcontext->ss.lr = pc + 4;
    u->uc_mcontext->ss.srr0 = tgt;
}
static void guard_install(int img) {
    if (guard_state <= 0 || !gsites[img]) return;
    struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = on_guard; sa.sa_flags = SA_SIGINFO; sigemptyset(&sa.sa_mask); sigaction(SIGTRAP, &sa, NULL);
    unsigned lo = gtext_lo[img] & ~0xfffu, hi = (gtext_hi[img] + 0xfffu) & ~0xfffu;
    if (mprotect((void *)lo, hi - lo, PROT_READ | PROT_WRITE | PROT_EXEC)) {
        /* #328: the stock dylibs sit at their prebound addresses inside dyld's shared region (0x90000000-0xa0000000, reported r-- / max r--): mprotect gives EACCES and vm_protect(RWX) KERN_PROTECTION_FAILURE.
           vm_protect(VM_PROT_COPY | RW) makes a private copy-on-write mapping (max prot rw-, no x bit; Tiger/PPC does not enforce NX, nxtest.c), which is enough to patch the guard sites in the child. */
        kern_return_t kr = vm_protect(mach_task_self(), lo, hi - lo, 0, VM_PROT_READ | VM_PROT_WRITE | VM_PROT_COPY);
        if (kr != KERN_SUCCESS) { bc("T guard mprotect failed, vm_protect copy kr %d", (int)kr); return; } }
    for (int i = 0; i < ngsites[img]; i++) { unsigned *p = (unsigned *)gsites[img][i].addr; *p = 0x7fe00008u; __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0" : : "r"(p) : "memory"); }
    __asm__ volatile("sync\n\tisync" : : : "memory");
}

/* ---- fnfuzz_cov (fork H, proof ledger): basic-block coverage of the STOCK side by one-shot breakpoints.
   FNFUZZ_COVBLOCKS=file: lines `ID<TAB>hexaddr,hexaddr,...` = stock vaddrs of the reachable basic-block leaders of ledger row ID (computed statically from the stock bytes by Tools/userspace/proof_cov.py).
   FNFUZZ_COVOUT=file: appended `ID seed mode hexaddr` per block first hit. In the forked child, before the call into the stock image, each leader word is replaced by a trap (0x7fe00008),
   SIGTRAP handler: record the hit, put the original word back, flush, return (the original instruction then executes). One hit per block per run, so the overhead is the patching only.
   Never edits the normal F344b path: with FNFUZZ_COVBLOCKS unset this file behaves as fnfuzz_F344b. */
typedef struct { int id; int n; unsigned *va; } covrow_t;
static covrow_t *cov_rows; static int cov_nrows; static int cov_fd = -1;
static unsigned *cov_patched[4096]; static unsigned cov_orig[4096]; static unsigned cov_vaof[4096]; static int cov_np; static int cov_cur_id; static unsigned cov_cur_seed; static int cov_cur_mode;
static void cov_load(void) {
    const char *f = getenv("FNFUZZ_COVBLOCKS"); if (!f) return;
    FILE *fp = fopen(f, "r"); if (!fp) { fprintf(stderr, "FNFUZZ_COVBLOCKS: cannot open %s\n", f); exit(2); }
    char *line = malloc(1 << 20); while (fgets(line, 1 << 20, fp)) {
        int id; char *t = strchr(line, '\t'); if (!t) continue; id = atoi(line); t++;
        int n = 0; for (char *q = t; *q; q++) if (*q == ',') n++; n++;
        cov_rows = realloc(cov_rows, (cov_nrows + 1) * sizeof *cov_rows); covrow_t *r = &cov_rows[cov_nrows++]; r->id = id; r->va = malloc(n * sizeof(unsigned)); r->n = 0;
        char *q = t; while (*q && *q != '\n') { unsigned v = (unsigned)strtoul(q, &q, 16); r->va[r->n++] = v; if (*q == ',') q++; else break; } }
    fclose(fp); free(line);
}
static struct sigaction cov_old;
static void cov_on_trap(int s, siginfo_t *si, void *ucv) {
    ucontext_t *u = (ucontext_t *)ucv; unsigned pc = u->uc_mcontext->ss.srr0;
    for (int i = 0; i < cov_np; i++) if ((unsigned)(uintptr_t)cov_patched[i] == pc) {
        *cov_patched[i] = cov_orig[i]; __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0\n\tsync\n\tisync" : : "r"(cov_patched[i]) : "memory");
        if (cov_fd >= 0) { char b[80]; int n = snprintf(b, sizeof b, "%d %u %d %x\n", cov_cur_id, cov_cur_seed, cov_cur_mode, cov_vaof[i]); write(cov_fd, b, n); }
        return; }
    /* not one of our breakpoints: the harness's own SIGTRAP users (guard sites on indirect calls, FNFUZZ_TRAPAT) installed their handler before ours; chain to it */
    if (cov_old.sa_flags & SA_SIGINFO) { cov_old.sa_sigaction(s, si, ucv); return; }
    if (cov_old.sa_handler != SIG_DFL && cov_old.sa_handler != SIG_IGN) { cov_old.sa_handler(s); return; }
    _exit(88);   /* a trap that is not one of ours: stop, never loop */
}
static void cov_install(const cand_t *c, unsigned seed, int mode) {
    cov_np = 0; static int cov_side = -1; if (cov_side < 0) { const char *cs = getenv("FNFUZZ_COVBLOCKS_SIDE"); cov_side = cs && (cs[0] == 'R' || cs[0] == 'r'); }   /* cov15: FNFUZZ_COVBLOCKS_SIDE=R: the block addresses are REBUILT offsets (ledger column 4 space) and the traps go into the rebuilt image, in the rebuilt-image child only */
    if (!cov_rows || cur_img != cov_side) return;
    covrow_t *r = NULL; for (int i = 0; i < cov_nrows; i++) if (cov_rows[i].id == c->id) { r = &cov_rows[i]; break; } if (!r) return;
    const char *of = getenv("FNFUZZ_COVOUT"); if (!of) return; cov_fd = open(of, O_WRONLY | O_APPEND | O_CREAT, 0644); if (cov_fd < 0) return;
    cov_cur_id = c->id; cov_cur_seed = seed; cov_cur_mode = mode;
    unsigned lo = 0xffffffffu, hi = 0; for (int i = 0; i < r->n; i++) { unsigned a = (unsigned)(g_ap[cov_side] + (r->va[i] - (cov_side ? g_areb : g_astock))); if (a < lo) lo = a; if (a > hi) hi = a; }
    lo &= ~0xfffu; hi = (hi + 0x1000u) & ~0xfffu;
    if (mprotect((void *)lo, hi - lo, PROT_READ | PROT_WRITE | PROT_EXEC)) { if (vm_protect(mach_task_self(), lo, hi - lo, 0, VM_PROT_READ | VM_PROT_WRITE | VM_PROT_COPY) != KERN_SUCCESS) { { char b[64]; int n = snprintf(b, sizeof b, "PROTECTFAIL %u\n", c->id); write(cov_fd, b, n); } _exit(87); } }
    for (int i = 0; i < r->n && cov_np < 4096; i++) { unsigned *p = (unsigned *)(uintptr_t)(g_ap[cov_side] + (r->va[i] - (cov_side ? g_areb : g_astock))); cov_patched[cov_np] = p; cov_orig[cov_np] = *p; cov_vaof[cov_np] = r->va[i]; cov_np++; }
    struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = cov_on_trap; sa.sa_flags = SA_SIGINFO | SA_NODEFER; sigemptyset(&sa.sa_mask); sigaction(SIGTRAP, &sa, &cov_old);
    for (int i = 0; i < cov_np; i++) { *cov_patched[i] = 0x7fe00008u; __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0" : : "r"(cov_patched[i]) : "memory"); }
    __asm__ volatile("sync\n\tisync" : : : "memory");
}

/* FNFUZZ_STUBFN call-count schedule (see child()): stubfn_asm is entered by `bctr` from a per-function trampoline with the function index in r12 and the original caller's lr intact; it calls stubfn_c(idx), whose value is the stubbed function's return. */
static struct { int fn; unsigned n, val; int tix; outst_t outs[4]; int nouts; } *stubfn_sch; static int stubfn_ns; static unsigned *stubfn_cnt;
static void stubfn_set(void *sch, int ns, unsigned *cnt) { stubfn_sch = sch; stubfn_ns = ns; stubfn_cnt = cnt; }
unsigned stubfn_c(unsigned idx, unsigned *regs) { unsigned c = ++stubfn_cnt[idx], last = 0; int any = 0; for (int q = 0; q < stubfn_ns; q++) if ((unsigned)stubfn_sch[q].fn == idx) { last = stubfn_sch[q].val; any = 1; if (stubfn_sch[q].n == c || stubfn_sch[q].n == 0) { apply_outs(stubfn_sch[q].outs, stubfn_sch[q].nouts, regs); return stubfn_sch[q].tix ? gb_build(&gtypes[stubfn_sch[q].tix - 1], 0) : stubfn_sch[q].val; } } return any ? last : 0; }
unsigned pk_tab[1 + 3 * 256]; void *pk_fn;   /* FNFUZZ_STACKPOKE table {count, (off, byte)...} and the function the thunk jumps to */
__asm__(".text\n\t.globl _poke_thunk\n_poke_thunk:\n\tlis r12,ha16(_pk_tab)\n\tla r12,lo16(_pk_tab)(r12)\n\tlwz r11,0(r12)\n\tmtctr r11\n\taddi r12,r12,4\n1:\n\tlwz r11,0(r12)\n\tlwz r0,4(r12)\n\tcmpwi r0,0\n\tlwz r0,8(r12)\n\tadd r11,r11,r1\n\tbeq 2f\n\tsubf r0,r1,r0\n\tstw r0,0(r11)\n\tb 3f\n2:\n\tstb r0,0(r11)\n3:\n\taddi r12,r12,12\n\tbdnz 1b\n\tlis r12,ha16(_pk_fn)\n\tlwz r12,lo16(_pk_fn)(r12)\n\tmtctr r12\n\tbctr\n");
extern char poke_thunk[]; static void *poke_thunk_addr(void) { return (void *)poke_thunk; }
__asm__(".text\n\t.globl _stubfn_asm\n_stubfn_asm:\n\tmflr r0\n\tstw r0,8(r1)\n\tstwu r1,-96(r1)\n\tstw r3,32(r1)\n\tstw r4,36(r1)\n\tstw r5,40(r1)\n\tstw r6,44(r1)\n\tstw r7,48(r1)\n\tstw r8,52(r1)\n\tstw r9,56(r1)\n\tstw r10,60(r1)\n\tmr r3,r12\n\taddi r4,r1,32\n\tbl _stubfn_c\n\taddi r1,r1,96\n\tlwz r0,8(r1)\n\tmtlr r0\n\tblr\n");
extern void stubfn_asm(void);
/* FNFUZZ_ENDAT=SADDR=RADDR[,...] (fork G, Dec 18, cov11, requested by F for noreturn callees such as __cxa_throw): on entry of the function at SADDR (stock address) / RADDR (rebuilt offset) the call is recorded exactly as an interposed call
   (pseudo import "__ENDAT": name hash index, r3..r10 normalised) and the trial ends as a normal return: report(0, 0, 0, 0) (r3 = 0), the function body never runs. Same in both images. */
unsigned endat_c(unsigned *regs) { if (getenv("FNFUZZ_ENDATMASK")) fprintf(stderr, "ENDAT %c raw r3..r10: %08x %08x %08x %08x %08x %08x %08x %08x\n", cur_img ? 'R' : 'S', regs[0], regs[1], regs[2], regs[3], regs[4], regs[5], regs[6], regs[7]); (void)stub_common(endat_idx, regs); report(0, 0, 0, 0); _exit(0); return 0; }
__asm__(".text\n\t.globl _endat_asm\n_endat_asm:\n\tmflr r0\n\tstw r0,8(r1)\n\tstwu r1,-96(r1)\n\tstw r3,32(r1)\n\tstw r4,36(r1)\n\tstw r5,40(r1)\n\tstw r6,44(r1)\n\tstw r7,48(r1)\n\tstw r8,52(r1)\n\tstw r9,56(r1)\n\tstw r10,60(r1)\n\taddi r3,r1,32\n\tbl _endat_c\n\taddi r1,r1,96\n\tlwz r0,8(r1)\n\tmtlr r0\n\tblr\n");
extern void endat_asm(void);
/* FNFUZZ_LAND=SSITE:RSITE:SPAD:RPAD[:SEL][,...] (cov16, forced landing; design by F): a one-shot trap on the CALL instruction at SSITE (stock address) / RSITE (rebuilt offset, ledger space). When it fires the call is recorded as the pseudo import "__LAND"
   (r3..r10 hashed, as an interposed call) and, instead of executing the call, r3 = a zeroed 0x40-byte harness exception node (graph arena if there is one, else the top of the arena), r4 = SEL (signed decimal, default 1 = cleanup selector) and PC = the pad
   SPAD / RPAD. SP and the callee-saved registers are exactly those at the call site, i.e. what the unwinder would restore, so the pad runs in the row's real frame. End the trial with FNFUZZ_ENDON=__Unwind_Resume (or ENDAT on __cxa_call_unexpected). */
static struct { unsigned *p; unsigned orig, pad; int sel; int used; } land_tab[16]; static int land_n; static struct sigaction land_old; static int land_pseudo = -1; static unsigned land_exc;
static void land_on_trap(int s, siginfo_t *si, void *ucv) {
    ucontext_t *u = (ucontext_t *)ucv; unsigned pc = u->uc_mcontext->ss.srr0;
    for (int i = 0; i < land_n; i++) if ((unsigned)(uintptr_t)land_tab[i].p == pc && !land_tab[i].used) {
        land_tab[i].used = 1; *land_tab[i].p = land_tab[i].orig; __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0\n\tsync\n\tisync" : : "r"(land_tab[i].p) : "memory");
        unsigned regs[8] = { u->uc_mcontext->ss.r3, u->uc_mcontext->ss.r4, u->uc_mcontext->ss.r5, u->uc_mcontext->ss.r6, u->uc_mcontext->ss.r7, u->uc_mcontext->ss.r8, u->uc_mcontext->ss.r9, u->uc_mcontext->ss.r10 };
        if (land_pseudo < 0) { land_pseudo = stub_index("__LAND"); nargs_tab[land_pseudo] = 8; }
        (void)stub_common(land_pseudo, regs);
        u->uc_mcontext->ss.r3 = land_exc; u->uc_mcontext->ss.r4 = (unsigned)land_tab[i].sel; u->uc_mcontext->ss.srr0 = land_tab[i].pad;
        return; }
    if (land_old.sa_flags & SA_SIGINFO) { land_old.sa_sigaction(s, si, ucv); return; }
    if (land_old.sa_handler != SIG_DFL && land_old.sa_handler != SIG_IGN) { land_old.sa_handler(s); return; }
    _exit(88);
}
static int nohandlers;
static void child(void *fn, const cand_t *c, unsigned seed, int mode) {
    if (!nohandlers) {
        maskpid_init();   /* #343: the child's getenv / getpid happen here, not in the handler */
        ualarm(alarm_us, 0);   /* a pure function finishes in microseconds; anything longer is a hang (both images are treated alike) */
        if (getenv("FNFUZZ_REPAIR")) { struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = on_sig_info; sa.sa_flags = SA_SIGINFO; sigemptyset(&sa.sa_mask); sigaction(SIGSEGV, &sa, NULL); sigaction(SIGBUS, &sa, NULL); sigaction(SIGILL, &sa, NULL); } else { signal(SIGSEGV, on_sig); signal(SIGBUS, on_sig); signal(SIGILL, on_sig); } signal(SIGFPE, on_sig); signal(SIGTRAP, on_sig); signal(SIGABRT, on_sig); signal(SIGALRM, on_sig); signal(SIGSYS, on_sig);
    }
    if (!nohandlers && getenv(cur_img ? "FNFUZZ_TRAPATR" : "FNFUZZ_TRAPAT")) { struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = on_trap; sa.sa_flags = SA_SIGINFO; sigemptyset(&sa.sa_mask); sigaction(SIGTRAP, &sa, NULL);
        const char *ta = getenv(cur_img ? "FNFUZZ_TRAPATR" : "FNFUZZ_TRAPAT"); unsigned va;   /* FNFUZZ_TRAPATR: the same for the REBUILT image (its file vaddrs) */
        while (ta && *ta && sscanf(ta, "%x", &va) == 1) { unsigned *tp = (unsigned *)(g_ap[cur_img] + (va - (cur_img ? g_areb : g_astock))); unsigned long pg = (unsigned long)tp & ~0xfffUL;
            int pr = mprotect((void *)pg, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC); bc("T trapat %x -> %p mprotect %d old %x", va, (void *)tp, pr, pr == 0 ? *tp : 0);
            if (pr == 0) { *tp = 0x7fe00008u; __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0\n\tsync\n\tisync" : : "r"(tp) : "memory"); }
            while (*ta && *ta != ',') ta++; if (*ta == ',') ta++; } }
    if (!nohandlers && guard_state > 0) {
        if (!getenv("FNFUZZ_CRASHREP")) task_set_exception_ports(mach_task_self(), EXC_MASK_ALL, MACH_PORT_NULL, EXCEPTION_DEFAULT, THREAD_STATE_NONE);
        guard_install(cur_img); }
    if (!nohandlers && getenv("FNFUZZ_PCSAMPLE")) { tick_ms = (unsigned)atoi(getenv("FNFUZZ_PCSAMPLE")); if (tick_ms < 1) tick_ms = 10; struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = on_tick; sa.sa_flags = SA_SIGINFO; sigemptyset(&sa.sa_mask); sigaction(SIGALRM, &sa, NULL);
        struct itimerval it; it.it_interval.tv_sec = 0; it.it_interval.tv_usec = tick_ms * 1000; it.it_value = it.it_interval; setitimer(ITIMER_REAL, &it, NULL); }
    void *m = mmap((void *)ARENA_BASE, ARENA_SIZE, PROT_READ | PROT_WRITE, MAP_FIXED | MAP_ANON | MAP_PRIVATE, -1, 0);
    if (m != (void *)ARENA_BASE) _exit(9);
    cov_install(c, seed, mode);   /* fnfuzz_cov (fork H): after the arena exists, before the call; stock side only */
    /* guard regions: a read or write just past the arena (a loop that walks 0x48-byte records until a count the fuzz made huge) must fault the same way in both images. Without them the outcome depended on where libc/dyld
       happened to place a block after the arena in that child (psnDumpPixelShader: stock SIGSEGV, rebuilt a normal return with the identical arena digest, Nov 12). */
    mmap((void *)(ARENA_BASE + ARENA_SIZE), 0x10000, PROT_NONE, MAP_FIXED | MAP_ANON | MAP_PRIVATE, -1, 0);
    mmap((void *)(ARENA_BASE - 0x10000), 0x10000, PROT_NONE, MAP_FIXED | MAP_ANON | MAP_PRIVATE, -1, 0);
    rng_state = (unsigned long long)seed * 2862933555777941757ULL + c->id; gs_seed = seed;
    if (vtmode) {
        /* the callback is reached through a trampoline whose leading words are data that is harmless if a stray double dereference reads them as a pointer or a function address: word 0 = `b +0x40`
           (0x48000040: unmapped), words 1..15 = 0 (NULL), the code starts at +0x40 (lis/ori/mtctr/bctr to gs_vtcb: the words 0x3d80xxxx, 0x618cxxxx, 0x7d8903a6, 0x4e800420 are unmapped addresses too).
           Without it a vtable-page pointer used as an OBJECT made `*(*obj + 4)` read the callback's own code bytes (`stw r0,8(r1)` = 0x90010008, an address inside libc) and call real libc code (Nov 12, Block__dtor). */
        unsigned *tr = mmap((void *)VT_TR, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_FIXED | MAP_ANON | MAP_PRIVATE, -1, 0); if (tr != (unsigned *)VT_TR) _exit(9);
        unsigned fa = (unsigned)(uintptr_t)gs_vtcb; memset(tr, 0, 0x1000); tr[0] = 0x48000040u; tr[16] = 0x3d800000u | (fa >> 16); tr[17] = 0x618c0000u | (fa & 0xffff); tr[18] = 0x7d8903a6u; tr[19] = 0x4e800420u;
        for (unsigned o = 0; o < 0x100; o += 16) __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0\n\tsync\n\tisync" : : "r"((char *)tr + o) : "memory");   /* the page was written as data: flush it to the instruction cache */
        unsigned *vp = mmap((void *)VT_BASE, VT_WORDS * 4, PROT_READ | PROT_WRITE, MAP_FIXED | MAP_ANON | MAP_PRIVATE, -1, 0); if (vp != (unsigned *)VT_BASE) _exit(9); for (unsigned i = 0; i < VT_WORDS; i++) vp[i] = VT_TR; mprotect(vp, VT_WORDS * 4, PROT_READ);
    }
    /* FNFUZZ_PRECALL=name[,name..]: ledger functions (no arguments) run first, in the image under test, in the trial's child, BEFORE the import stubs are installed (their guard/atexit imports run for real in both images; an interposed run would record 254 calls in the stock and none in the rebuilt image, whose guard/atexit calls go through slots the interposer does not see): the library's own initialisers the harness never reaches (the shader compiler's
       opcode-info table is filled by Compiler__initStaticLocals at the first compile). Their writes to image data are identical in both images; the ledger needs a row for each. */
    { const char *pcs = getenv("FNFUZZ_PRECALL"); while (pcs && *pcs) { char nm[96]; int k = 0; while (*pcs && *pcs != ',' && k < 95) nm[k++] = *pcs++; nm[k] = 0; if (*pcs == ',') pcs++;
        for (int q = 0; q < g_nc; q++) if (!strcmp(g_cs[q].name, nm)) { unsigned long fa = g_ap[cur_img] + ((cur_img ? g_cs[q].reb_off : g_cs[q].stock_addr) - (cur_img ? g_areb : g_astock)); ((void (*)(void))fa)(); break; } } }
    if (interpose) { ncalls_c = 0; trace_c = 0; memset(mask_c, 0, sizeof mask_c); memset(cnt_stub, 0, sizeof cnt_stub); ret_state = (unsigned long long)seed * 0x9E3779B97F4A7C15ULL + c->id + ((unsigned long long)replyseed << 33); install_stubs(cur_img); }
    unsigned *w = (unsigned *)ARENA_BASE;
    for (unsigned i = 0; i < ARENA_SIZE / 4; i++) { unsigned k = rnd32() % 10; w[i] = objmode ? ((i % 16 == 0) ? vt_ptr() : obj_word()) : graph ? (k < 2 ? 0 : k < 4 ? rnd32() % 64 : (vtmode && rnd32() % 4 == 0) ? vt_ptr() : arena_ptr()) : tiny ? (k < 6 ? 0 : k < 9 ? rnd32() % 16 : arena_ptr()) : (k < 3 ? 0 : k < 6 ? rnd32() % 64 : k < 7 ? (narrow ? rnd32() % 256 : rnd32()) : arena_ptr()); }
    if (nanmode) for (unsigned i = 0; i < ARENA_SIZE / 4; i++) if (rnd32() % 24 == 0) w[i] = nan_wrd[rnd32() % (sizeof nan_wrd / sizeof *nan_wrd)];
    unsigned ia[8]; double da[13]; int k = 0, j = 0;
    for (const char *p = c->pc; *p && *p != '-'; p++) {
        switch (*p) {
        case 'p': if (k < 8) ia[k] = arena_ptr(); k++; break;
        case 'i': if (k < 8) ia[k] = (k == 0 && rnd32() % 3 == 0) ? arena_ptr() : gen_int(); k++; break;
        case 'n': if (k < 8) { unsigned v; do v = gen_int(); while (v >= ARENA_BASE && v < ARENA_BASE + ARENA_SIZE); ia[k] = v; } k++; break;   /* a definite integer: no arena pointers (a table index made of an address reads wherever the image's layout puts it) */
        case 'L': if (k < 8) ia[k] = gen_int(); if (k + 1 < 8) ia[k + 1] = gen_int(); k += 2; break;
        case 'f': if (j < 13) da[j] = gen_double(1); j++; k += 1; break;
        case 'd': if (j < 13) da[j] = gen_double(getenv("FNFUZZ_FLOATARGS") != NULL); j++; k += 2; break;   /* FNFUZZ_FLOATARGS=1: only float-valued doubles (an ABI-valid argument of a float parameter the corpus declares double) */
        }
    }
    for (int q = (k < 8 ? k : 8); q < 8; q++) ia[q] = gen_int();
    for (int q = (j < 13 ? j : 13); q < 13; q++) da[q] = gen_double(0);
    /* the 9th..12th integer words of the call are the caller-stack words at SP+0x38..0x44 (Darwin PPC); a function with more than 8 integer parameters (or reading its caller's frame) must see defined values, not the harness's stack residue, which differs between the images */
    unsigned sa[16]; for (int q = 0; q < 16; q++) { unsigned k4 = rnd32() % 4; sa[q] = k4 == 0 ? 0 : k4 < 3 ? arena_ptr() : gen_int(); }
    if (ngfuncs) apply_graph(c->name, ia, sa);
    memcpy(cur_args, ia, sizeof cur_args); memcpy(cur_dargs, da, sizeof cur_dargs);
    if (getenv("FNFUZZ_LISTCTX")) {
        /* FNFUZZ_LISTCTX=1: parameter 0 is a valid display-list context (the shape gleng_mock_listitem.c builds): a zeroed 0x8000-byte ctx at arena+0x1000 whose +0x53e8 points at a list block H
           (+0x10 item count, +0x14 table of item sizes, +0x18 table capacity) with room for ~100 items, ctx+0x5400 = 0x1c bytes used, ctx+0x53fc = the buffer capacity. The _Comp functions
           (glList compilers: _gleAddListItem, then stores of the arguments) then run on a context they can use instead of garbage, where _gleAddListItem's realloc is the divergence. */
        unsigned char *ctx = (unsigned char *)ARENA_BASE + 0x1000, *H = (unsigned char *)ARENA_BASE + 0xa000; unsigned *T = (unsigned *)(ARENA_BASE + 0x12000);
        memset(ctx, 0, 0x8000); memset(H, 0, 0x8000); memset(T, 0, 0x1000);
        *(unsigned char **)(ctx + 0x53e8) = H; *(unsigned *)(ctx + 0x53fc) = 0x8000; *(unsigned *)(ctx + 0x5400) = 0x1c;
        *(unsigned *)(H + 0x10) = 0; *(unsigned **)(H + 0x14) = T; *(unsigned *)(H + 0x18) = 0x400;
        ia[0] = (unsigned)ctx;
    }
    for (int q = 0; q < ncur_patch; q++) *(unsigned *)cur_patch[q].addr = cur_patch[q].val;
    for (int q = 0; q < 8; q++) if (cur_apatch[q]) { ia[q] = cur_apatch[q]; cur_args[q] = ia[q]; }
    /* FNFUZZ_STUBFN="NAME:VALUE,NAME:N:VALUE,SADDR=RADDR:VALUE,SADDR=RADDR:N:VALUE,..." (forced internal callee): the entry of each named function is overwritten, in the image under test, so the call returns VALUE without running.
       NAME is a ledger row (its stock address / rebuilt offset); SADDR=RADDR (hex, ledger address space: the stock address and the rebuilt offset) names an anonymous function; VALUE hex (0x..) or decimal. `NAME:VALUE`: every call returns VALUE
       (`li r3,VALUE ; blr`, lis/ori for a value outside -32768..32767). `NAME:N:VALUE`: the Nth call (1-based, counted per trial in the image under test; N=0 = every call) returns VALUE; several entries for one function make a schedule; a call with
       no entry of its own returns the VALUE of the LAST entry listed for that function. The counting form patches the entry with `lis r12,hi ; ori r12,r12,lo ; mtctr r12 ; bctr` (16 bytes: the function must be at least 16 bytes) to a per-function
       trampoline (`li r12,IDX ; lis r11 ; ori r11 ; mtctr r11 ; bctr` to stubfn_asm, which calls stubfn_c(IDX) with the caller's lr). The page is made private copy-on-write first (as the guard sites do); every trial is a fresh fork. */
    { const char *sp = getenv("FNFUZZ_STUBFN"); static unsigned sfn_ea[32]; static int sfn_nfn; static struct { int fn; unsigned n, val; int tix; outst_t outs[4]; int nouts; } sfn_sch[64]; static int sfn_ns; static unsigned sfn_cnt[32]; sfn_nfn = 0; sfn_ns = 0; memset(sfn_cnt, 0, sizeof sfn_cnt);
      unsigned *tramp = NULL;
      while (sp && *sp) { char sp_[160]; int k = 0; while (*sp && *sp != ',' && k < 159) sp_[k++] = *sp++; sp_[k] = 0; if (*sp == ',') sp++;
        char *col = strrchr(sp_, ':'); if (!col) continue; *col = 0; outst_t souts[4]; int nsouts = 0; { char *sl = strchr(col + 1, '/'); if (sl) { nsouts = parse_outs(sl, souts, 4); *sl = 0; } } unsigned val = col[1] == '*' ? 0 : (unsigned)strtoul(col + 1, NULL, 0); int tix = col[1] == '*' ? (int)(gfind_type(col + 2) - gtypes) + 1 : 0; unsigned cnt = 0; int has_n = 0; char *c2 = strrchr(sp_, ':'); if (c2) { cnt = (unsigned)strtoul(c2 + 1, NULL, 0); *c2 = 0; has_n = 1; }
        unsigned long ea = 0; char *eq = strchr(sp_, '=');
        if (eq) { *eq = 0; unsigned sa = (unsigned)strtoul(sp_, NULL, 16), ra = (unsigned)strtoul(eq + 1, NULL, 16); ea = cur_img ? g_ap[1] + (ra - g_areb) : g_ap[0] + (sa - g_astock); }
        else for (int c = 0; c < g_nc; c++) if (!strcmp(g_cs[c].name, sp_)) { ea = cur_img ? g_ap[1] + (g_cs[c].reb_off - g_areb) : g_ap[0] + (g_cs[c].stock_addr - g_astock); break; }
        if (!ea) { fprintf(stderr, "FNFUZZ_STUBFN: %s not found in the ledger\n", sp_); _exit(2); }
        unsigned long pg = ea & ~0xfffUL; kern_return_t kr = vm_protect(mach_task_self(), pg, 0x2000, 0, VM_PROT_READ | VM_PROT_WRITE | VM_PROT_COPY);
        if (kr != KERN_SUCCESS) { fprintf(stderr, "FNFUZZ_STUBFN: vm_protect copy of %lx failed kr %d\n", pg, (int)kr); _exit(2); }
        unsigned *w = (unsigned *)ea; int n = 0;
        if (!has_n) {
            if ((int)val >= -32768 && (int)val < 32768) w[n++] = 0x38600000u | (val & 0xffff); else { w[n++] = 0x3c600000u | (val >> 16); w[n++] = 0x60630000u | (val & 0xffff); }
            w[n++] = 0x4e800020u;
        } else {
            int fi = -1; for (int q = 0; q < sfn_nfn; q++) if (sfn_ea[q] == (unsigned)ea) fi = q;
            if (fi < 0) { if (sfn_nfn >= 32) { fprintf(stderr, "FNFUZZ_STUBFN: too many counted functions\n"); _exit(2); } fi = sfn_nfn++; sfn_ea[fi] = (unsigned)ea;
                if (!tramp) { tramp = mmap(NULL, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_ANON | MAP_PRIVATE, -1, 0); if (tramp == MAP_FAILED) { fprintf(stderr, "FNFUZZ_STUBFN: trampoline page: mmap failed\n"); _exit(2); } }
                unsigned h = (unsigned)(uintptr_t)stubfn_asm, tr = (unsigned)(uintptr_t)(tramp + fi * 8), *t = tramp + fi * 8;
                t[0] = 0x39800000u | (unsigned)fi; t[1] = 0x3d600000u | (h >> 16); t[2] = 0x616b0000u | (h & 0xffff); t[3] = 0x7d6903a6u; t[4] = 0x4e800420u;
                for (int q = 0; q < 5; q++) __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0" : : "r"(&t[q]) : "memory");
                w[n++] = 0x3d800000u | (tr >> 16); w[n++] = 0x618c0000u | (tr & 0xffff); w[n++] = 0x7d8903a6u; w[n++] = 0x4e800420u; }
            if (sfn_ns >= 64) { fprintf(stderr, "FNFUZZ_STUBFN: too many schedule entries\n"); _exit(2); } sfn_sch[sfn_ns].fn = fi; sfn_sch[sfn_ns].n = cnt; sfn_sch[sfn_ns].val = val; sfn_sch[sfn_ns].tix = tix; sfn_sch[sfn_ns].nouts = nsouts; memcpy(sfn_sch[sfn_ns].outs, souts, sizeof souts); sfn_ns++;
            if (n == 0) continue;
        }
        for (int q = 0; q < n; q++) __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0" : : "r"(&w[q]) : "memory"); __asm__ volatile("sync\n\tisync" : : : "memory"); }
      stubfn_set(sfn_sch, sfn_ns, sfn_cnt); }
    { const char *ea_s = getenv("FNFUZZ_ENDAT");   /* see endat_c: SADDR=RADDR hex list; the entry is overwritten with `lis r12 ; ori r12 ; mtctr r12 ; bctr` to endat_asm (the function must be at least 16 bytes) */
      while (ea_s && *ea_s) { char e_[64]; int k = 0; while (*ea_s && *ea_s != ',' && k < 63) e_[k++] = *ea_s++; e_[k] = 0; if (*ea_s == ',') ea_s++;
        char *eq = strchr(e_, '='); if (!eq) { fprintf(stderr, "FNFUZZ_ENDAT: %s is not SADDR=RADDR\n", e_); _exit(2); } *eq = 0;
        unsigned sa = (unsigned)strtoul(e_, NULL, 16), ra = (unsigned)strtoul(eq + 1, NULL, 16); unsigned long ea = cur_img ? g_ap[1] + (ra - g_areb) : g_ap[0] + (sa - g_astock);
        if (endat_idx < 0) { endat_idx = stub_index("__ENDAT"); nargs_tab[endat_idx] = 8; }
        { const char *em = getenv("FNFUZZ_ENDATMASK"); endat_mask = 0; while (em && *em) { if (*em == 'r' && em[1] == '1' && em[2] == '0') endat_mask |= 1u << 7; else if (*em == 'r' && em[1] >= '3' && em[1] <= '9') endat_mask |= 1u << (em[1] - '3'); em++; } }
        unsigned long pg = ea & ~0xfffUL; kern_return_t kr = vm_protect(mach_task_self(), pg, 0x2000, 0, VM_PROT_READ | VM_PROT_WRITE | VM_PROT_COPY);
        if (kr != KERN_SUCCESS) { fprintf(stderr, "FNFUZZ_ENDAT: vm_protect copy of %lx failed kr %d\n", pg, (int)kr); _exit(2); }
        unsigned *w = (unsigned *)ea, h = (unsigned)(uintptr_t)endat_asm; w[0] = 0x3d800000u | (h >> 16); w[1] = 0x618c0000u | (h & 0xffff); w[2] = 0x7d8903a6u; w[3] = 0x4e800420u;
        for (int q = 0; q < 4; q++) __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0" : : "r"(&w[q]) : "memory"); __asm__ volatile("sync\n\tisync" : : : "memory"); } }
    { const char *ln = getenv("FNFUZZ_LAND");   /* see land_on_trap */
      while (ln && *ln) { char e_[96]; int k = 0; while (*ln && *ln != ',' && k < 95) e_[k++] = *ln++; e_[k] = 0; if (*ln == ',') ln++;
        unsigned ss_, rs_, sp_, rp_; int sel = 1; int got = sscanf(e_, "%x:%x:%x:%x:%d", &ss_, &rs_, &sp_, &rp_, &sel);
        if (got < 4) { fprintf(stderr, "FNFUZZ_LAND: %s is not SSITE:RSITE:SPAD:RPAD[:SEL]\n", e_); _exit(2); }
        if (land_n >= 16) { fprintf(stderr, "FNFUZZ_LAND: too many entries\n"); _exit(2); }
        unsigned long ea = cur_img ? g_ap[1] + (rs_ - g_areb) : g_ap[0] + (ss_ - g_astock); unsigned padv = (unsigned)(cur_img ? g_ap[1] + (rp_ - g_areb) : g_ap[0] + (sp_ - g_astock));
        unsigned long pg = ea & ~0xfffUL; kern_return_t kr = vm_protect(mach_task_self(), pg, 0x2000, 0, VM_PROT_READ | VM_PROT_WRITE | VM_PROT_COPY);
        if (kr != KERN_SUCCESS) { fprintf(stderr, "FNFUZZ_LAND: vm_protect copy of %lx failed kr %d\n", pg, (int)kr); _exit(2); }
        land_tab[land_n].p = (unsigned *)ea; land_tab[land_n].orig = *(unsigned *)ea; land_tab[land_n].pad = padv; land_tab[land_n].sel = sel; land_tab[land_n].used = 0; land_n++; }
      if (land_n) { land_exc = gb_next ? gb_alloc(0x40) : (unsigned)(ARENA_BASE + ARENA_SIZE - 0x100); memset((void *)(uintptr_t)land_exc, 0, 0x40);
        struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = land_on_trap; sa.sa_flags = SA_SIGINFO | SA_NODEFER; sigemptyset(&sa.sa_mask); sigaction(SIGTRAP, &sa, &land_old);
        for (int q = 0; q < land_n; q++) { *land_tab[q].p = 0x7fe00008u; __asm__ volatile("dcbst 0,%0\n\tsync\n\ticbi 0,%0" : : "r"(land_tab[q].p) : "memory"); } __asm__ volatile("sync\n\tisync" : : : "memory"); } }
    { const char *eo = getenv("FNFUZZ_ENDON"); nendon = 0; while (eo && *eo && nendon < 8) { int k = 0; while (*eo && *eo != ',' && k < 47) endon_names[nendon][k++] = *eo++; endon_names[nendon][k] = 0; if (*eo == ',') eo++; if (endon_names[nendon][0] == '_') memmove(endon_names[nendon], endon_names[nendon] + 1, strlen(endon_names[nendon])); nendon++; } }
    { if (!solo_parsed) solo_parse(); const char *sf = getenv("FNFUZZ_STACKFILL"); solo_active = 0; if (use_fill2 && getenv("FNFUZZ_STACKFILL2")) { if (solo_on) solo_active = 1; else sf = getenv("FNFUZZ_STACKFILL2"); } if (sf) { stackfill_word = (unsigned)strtoul(sf, NULL, 16); fill_stack(); solo_active = 0; } }
    if (getenv("FNFUZZ_PREDUMP")) { char fnm[300]; snprintf(fnm, sizeof fnm, "%s.%c.pre", getenv("FNFUZZ_PREDUMP"), cur_img ? 'R' : 'S'); FILE *df = fopen(fnm, "wb"); if (df) { fwrite((void *)ARENA_BASE, 1, ARENA_SIZE, df); fclose(df); } }   /* debugging: the arena as the function is called */
    if (getenv("FNFUZZ_BCIMP")) bc("F fn %p args %x %x %x %x %x %x %x %x npatch %d", fn, ia[0], ia[1], ia[2], ia[3], ia[4], ia[5], ia[6], ia[7], ncur_patch);
    if (getenv("FNFUZZ_BENCH") && mode == 0) { int N = atoi(getenv("FNFUZZ_BENCH")); struct timeval t0, t1; unsigned long long acc = 0; ualarm(0, 0); for (int w = 0; w < 50; w++) acc += ((fi_t)fn)(ia[0], ia[1], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); gettimeofday(&t0, NULL);
        for (int w = 0; w < N; w++) acc += ((fi_t)fn)(ia[0], ia[1], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); gettimeofday(&t1, NULL);
        fprintf(stderr, "BENCH img %c name %s calls %d us/call %.3f r3 %x\n", cur_img ? 'R' : 'S', (const char *)(uintptr_t)ia[1], N, ((t1.tv_sec - t0.tv_sec) * 1e6 + (t1.tv_usec - t0.tv_usec)) / N, (unsigned)acc); _exit(0); }
    if (getenv("FNFUZZ_MAPZERO") && getenv("FNFUZZ_MAPZERO_ALL")) { const char *mz = getenv("FNFUZZ_MAPZERO"); unsigned ma; int nn; while (mz && *mz && sscanf(mz, "%x%n", &ma, &nn) == 1) { mmap((void *)(ma & ~0xfffu), 0x2000, PROT_READ | PROT_WRITE, MAP_FIXED | MAP_ANON | MAP_PRIVATE, -1, 0); mz += nn; if (*mz == ',') mz++; } }   /* fork G Dec 18: FNFUZZ_MAPZERO_ALL=1: in the trial child, right before the call, the zero pages are mapped (the parent stays unmapped: with page zero mapped the parent died of SIGILL) so every trial of the normal batch runs with page zero writable */
    /* FNFUZZ_STACKPOKE=item[,item..] | @FILE (fork G, Dec 18): bytes/words in the CALLER's frame at entry-SP + OFF (OFF 24..0x400; the linkage words 0..23 are refused), applied right before the call, after the fill, in both images, every fill/trial.
       item = +0xOFF:HH (one byte) or +0xOFF:argK+0xD-sp (the 32-bit big-endian word  argK + D - entrySP , K 0..7 = register args, 8..15 = stack args, D signed hex; argK is the value this image's call passes, after graph-spec pointer resolution).
       The call goes through poke_thunk (asm, uses only r0/r11/r12/ctr, no frame): it stores relative to r1 AFTER the compiler's argument setup, then tail-jumps to the function, so r1 there is exactly the entry SP (the word items subtract it there). */
    { static int spk_done, pk_n; static struct { unsigned off, kind, hh; int k; int d; } pk_it[256];
      if (!spk_done) { spk_done = 1; const char *spk = getenv("FNFUZZ_STACKPOKE");
        if (spk) { static char buf[16384]; if (spk[0] == '@') { FILE *pf = fopen(spk + 1, "r"); if (!pf) { fprintf(stderr, "FNFUZZ_STACKPOKE: cannot open %s\n", spk + 1); _exit(2); } size_t pn = fread(buf, 1, sizeof buf - 1, pf); buf[pn] = 0; fclose(pf); for (char *c = buf; *c; c++) if (*c == '\n' || *c == '\r' || *c == ' ' || *c == '\t') *c = ','; } else snprintf(buf, sizeof buf, "%s", spk);
          for (char *t = strtok(buf, ","); t; t = strtok(NULL, ",")) { unsigned off = 0, hh = 0; int k = 0, d = 0; char tail[16]; int ok = 0;
            if (sscanf(t, "+%i:arg%d%15s", (int *)&off, &k, tail) == 3 && k >= 0 && k < 16) { char *q = tail; int sg = 1; if (*q == '+') q++; else if (*q == '-') { sg = -1; q++; } else q = 0; if (q) { char *e; d = sg * (int)strtoul(q, &e, 0); if (!strcmp(e, "-sp")) ok = 2; } }
            else if (sscanf(t, "+%i:%x", (int *)&off, &hh) == 2) ok = 1;
            if (!ok || off < 24 || off > 0x400 || pk_n >= 256) { fprintf(stderr, "FNFUZZ_STACKPOKE: bad item %s (+0xOFF:HH or +0xOFF:argK+0xD-sp; offset positive, >= +24 and <= +0x400, at most 256 items)\n", t); _exit(2); }
            pk_it[pk_n].off = off; pk_it[pk_n].kind = ok - 1; pk_it[pk_n].hh = hh & 0xff; pk_it[pk_n].k = k; pk_it[pk_n].d = d; pk_n++; } } }
      if (pk_n) { for (int q = 0; q < pk_n; q++) { pk_tab[1 + 3 * q] = pk_it[q].off; pk_tab[2 + 3 * q] = pk_it[q].kind; pk_tab[3 + 3 * q] = pk_it[q].kind ? (pk_it[q].k < 8 ? ia[pk_it[q].k] : sa[pk_it[q].k - 8]) + (unsigned)pk_it[q].d : pk_it[q].hh; } pk_tab[0] = pk_n; pk_fn = fn; fn = (void *)poke_thunk_addr(); } }
    if (mode == 0) { unsigned long long r; if (cf_on) { int im = cur_img; unsigned base = g_ap[im] - (im ? g_areb : g_astock); if (cf_dereg[0]) { int ot = 1 - im; unsigned obase = g_ap[ot] - (ot ? g_areb : g_astock); cf_dbegin = (void *)(obase + cf_dereg[ot ? 3 : 2]); cf_dob = ((void *(*)(void *))(base + cf_dereg[im ? 1 : 0]))(cf_dbegin); cf_regfn = (void (*)(void *, void *))(base + cf_dereg[im ? 5 : 4]); } cf_init_p(base + cf_addr[im ? 3 : 0], base + cf_addr[im ? 4 : 1], base + cf_addr[im ? 5 : 2], cf_k, cf_addr[im ? 7 : 6] ? base + cf_addr[im ? 7 : 6] : 0); r = cf_call_p((fi_t)fn, ia[0], ia[1], ia[2], ia[3], ia[4], ia[5], ia[6], ia[7], sa[0], sa[1], sa[2], sa[3], sa[4], sa[5], sa[6], sa[7], sa[8], sa[9], sa[10], sa[11], sa[12], sa[13], sa[14], sa[15], da[0], da[1], da[2], da[3], da[4], da[5], da[6], da[7], da[8], da[9], da[10], da[11], da[12]); if (cf_dereg[0] && cf_dob) cf_regfn(cf_dbegin, cf_dob); if (*cf_caught_p) { report(0, 0x4343, 0, 0); _exit(0); } } else r = ((fi_t)fn)(ia[0], ia[1], ia[2], ia[3], ia[4], ia[5], ia[6], ia[7], sa[0], sa[1], sa[2], sa[3], sa[4], sa[5], sa[6], sa[7], sa[8], sa[9], sa[10], sa[11], sa[12], sa[13], sa[14], sa[15], da[0], da[1], da[2], da[3], da[4], da[5], da[6], da[7], da[8], da[9], da[10], da[11], da[12]); if (getenv("FNFUZZ_PAGE0DUMP") && getenv("FNFUZZ_MAPZERO")) { unsigned *z = (unsigned *)0; fprintf(stderr, "PAGE0 img %c words %08x %08x %08x %08x %08x %08x %08x %08x\n", cur_img ? 'R' : 'S', z[0], z[1], z[2], z[3], z[4], z[5], z[6], z[7]); } /* fork G Dec 18: FNFUZZ_PAGE0DUMP=1 with FNFUZZ_ONERUN+FNFUZZ_MAPZERO: the first 8 words of the mapped zero page after the call (stores through a NULL this); vtable words are image addresses, so compare after subtracting each image base (printed by the script) */ if (getenv("FNFUZZ_RLOG")) fprintf(stderr, "RLOG img %c seed %u r3 %x\n", cur_img ? 'R' : 'S', gs_seed, (unsigned)(r >> 32)); report(0, (unsigned)(r >> 32), (unsigned)r, 0); }
    else { double r = ((fd_t)fn)(ia[0], ia[1], ia[2], ia[3], ia[4], ia[5], ia[6], ia[7], sa[0], sa[1], sa[2], sa[3], sa[4], sa[5], sa[6], sa[7], sa[8], sa[9], sa[10], sa[11], sa[12], sa[13], sa[14], sa[15], da[0], da[1], da[2], da[3], da[4], da[5], da[6], da[7], da[8], da[9], da[10], da[11], da[12]); unsigned long long b; memcpy(&b, &r, 8); report(0, 0, 0, b); }
}

static unsigned *last_arena[3]; static int nd_have_saved; static unsigned *nd_saved_ptr;

/* FNFUZZ_BREADCRUMB=host:port (Nov 13, #273): one small UDP datagram per event - run start, each row, each trial start (`T`), each child's first instruction (`C`, sent by the child), each trial end (`E`: how the child ended, how long it ran, whether the watchdog killed it) - with a microsecond timestamp, a sequence number and the pid. Datagrams that left the machine before a kernel panic survive it, and sending one is ~20 us with no disk I/O, so unlike FNFUZZ_TRIALLOG's fsync per fork (which dropped the fork rate from ~180/s to ~7/s and hid the Nov 12 crash) it does not change the timing of the thing being studied.
   FNFUZZ_BREADCRUMB_NOCHILD=1 leaves out the child's `C` datagram. */
static int bc_fd = -2, bc_child = 1; static struct sockaddr_in bc_dst; static unsigned long bc_seq;
static void bc(const char *fmt, ...) {
    if (bc_fd == -2) {
        const char *e = getenv("FNFUZZ_BREADCRUMB"); bc_fd = -1; char h[64]; int pt;
        if (e && sscanf(e, "%63[^:]:%d", h, &pt) == 2) { bc_fd = socket(AF_INET, SOCK_DGRAM, 0); memset(&bc_dst, 0, sizeof bc_dst); bc_dst.sin_family = AF_INET; bc_dst.sin_port = htons((unsigned short)pt); bc_dst.sin_addr.s_addr = inet_addr(h); }
        if (getenv("FNFUZZ_BREADCRUMB_NOCHILD")) bc_child = 0;
    }
    if (bc_fd < 0) return;
    char b[300]; struct timeval tv; gettimeofday(&tv, NULL);
    int n = snprintf(b, sizeof b, "%lu %ld.%06d p%d ", ++bc_seq, (long)(tv.tv_sec % 100000), (int)tv.tv_usec, (int)getpid());
    va_list ap; va_start(ap, fmt); n += vsnprintf(b + n, sizeof b - n, fmt, ap); va_end(ap);
    if (n > (int)sizeof b - 1) n = (int)sizeof b - 1;
    sendto(bc_fd, b, n, 0, (struct sockaddr *)&bc_dst, sizeof bc_dst);
}
static void trial_log(const cand_t *c, unsigned seed, int mode, int img) {
    { static int last_id = -12345; if (c->id != last_id) { last_id = c->id; bc("ROW id %d %s", c->id, c->name); } bc("T id %d seed %u mode %d img %c", c->id, seed, mode, img ? 'R' : 'S'); }
    /* FNFUZZ_TRIALLOG=file: append (and flush to disk) one line BEFORE each child is forked, so a kernel panic that takes the machine down leaves the trial, image and seed that was running as the last line */
    static int lfd = -2, every = -1; static unsigned long nrun;   /* FNFUZZ_TRIALLOG_EVERY=N: fsync only every Nth trial (default 1: before every fork) */
    if (every < 0) every = triallog_every(getenv("FNFUZZ_TRIALLOG_EVERY"));
    if (lfd == -2) { const char *f = getenv("FNFUZZ_TRIALLOG"); lfd = f ? open(f, O_WRONLY | O_CREAT | O_APPEND, 0644) : -1; }
    if (lfd < 0) return;
    char b[160]; int n = snprintf(b, sizeof b, "RUN %lu id %d seed %u mode %d img %c fill2 %d alarm %u\n", ++nrun, c->id, seed, mode, img ? 'R' : 'S', use_fill2, alarm_us);
    (void)!write(lfd, b, n);
#ifdef F_FULLFSYNC
    if (triallog_sync_now(nrun, every) && getenv("FNFUZZ_TRIALLOG_FULL")) fcntl(lfd, F_FULLFSYNC, 0);   /* the default is plain fsync: cheap, and the line still reaches the disk before the fork */
#endif
    if (triallog_sync_now(nrun, every)) fsync(lfd);
}
static int run_one(void *fn, const cand_t *c, unsigned seed, int mode, int img, result_t *out) {
    trial_log(c, seed, mode, img);
    gs_slot_init();
    if (!guard_state) guard_prepare();
    int fd[2]; if (pipe(fd)) return -1;
    fflush(stdout);   /* a child that calls exit() would flush the parent's pending lines a second time */
    struct timeval bt0; gettimeofday(&bt0, NULL);
    pid_t p = fnf_fork(__FILE__, __LINE__, (long)c->id, (long)seed);
    if (p == 0) { close(fd[0]); wfd = fd[1]; cur_img = img; if (bc_child) bc("C id %d img %c", c->id, img ? 'R' : 'S'); set_image_ranges(); if (getenv("FNFUZZ_RANGES")) { for (int q = 0; q < nrng; q++) fprintf(stderr, "range %08x-%08x\n", rng_lo[q], rng_hi[q]); } child(fn, c, seed, mode); _exit(8); }
    close(fd[1]);
    int st = 0; ssize_t n;
    {   /* watchdog: a child stuck where signals cannot reach it (a mutex the random arena left locked) is killed and counted as a hang */
        fd_set rs; FD_ZERO(&rs); FD_SET(fd[0], &rs); struct timeval tv = { 1 + alarm_us / 1000000, 0 };
        if (select(fd[0] + 1, &rs, NULL, NULL, &tv) <= 0) { fnf_kill(p, SIGKILL); waitpid(p, &st, 0); close(fd[0]); memset(out, 0, sizeof *out); out->status = 14; { struct timeval bt1; gettimeofday(&bt1, NULL); bc("E child %d WATCHDOG-KILL after %ld us", (int)p, (bt1.tv_sec - bt0.tv_sec) * 1000000L + (bt1.tv_usec - bt0.tv_usec)); } return 0; }
    }
    n = read(fd[0], out, sizeof *out);
    { struct timeval bt2; gettimeofday(&bt2, NULL); bc("R got %ld bytes after %ld us", (long)n, (bt2.tv_sec - bt0.tv_sec) * 1000000L + (bt2.tv_usec - bt0.tv_usec)); }
    if (getenv("FNFUZZ_VERBOSE") && n == (ssize_t)sizeof *out) { static unsigned buf[3][ARENA_MAX / 4]; unsigned *dst = buf[img]; size_t got = 0; ssize_t k; while (got < ARENA_SIZE && (k = read(fd[0], (char *)dst + got, ARENA_SIZE - got)) > 0) got += k; last_arena[img] = dst; }
    close(fd[0]); struct rusage ru; memset(&ru, 0, sizeof ru); wait4(p, &st, 0, &ru);
    if (n != (ssize_t)sizeof *out) { memset(out, 0, sizeof *out); out->status = WIFSIGNALED(st) ? WTERMSIG(st) : 99; }
    { struct timeval bt1; gettimeofday(&bt1, NULL); bc("E child %d status %d exit %d sig %d result %s after %ld us utime %ld.%06d stime %ld.%06d maxrss %ld minflt %ld majflt %ld", (int)p, out->status, WIFEXITED(st) ? WEXITSTATUS(st) : -1, WIFSIGNALED(st) ? WTERMSIG(st) : 0, n == (ssize_t)sizeof *out ? "full" : "short", (bt1.tv_sec - bt0.tv_sec) * 1000000L + (bt1.tv_usec - bt0.tv_usec), (long)ru.ru_utime.tv_sec, (int)ru.ru_utime.tv_usec, (long)ru.ru_stime.tv_sec, (int)ru.ru_stime.tv_usec, ru.ru_maxrss, ru.ru_minflt, ru.ru_majflt); }
    return 0;
}

/* FNFUZZ_ADDRDEP=name[,name...]: functions whose arena result is a hash of CODE addresses (_gleOptimizeDisplayListCreateHashTable: bucket = function pointer & 0x7c); the two images' functions
   cannot share low address bits, so the bucket layout differs by construction. For these the arena digest is left out of the comparison: status, call count, call trace (sizes of every
   malloc/calloc, the same imports in the same order) and the return value still have to agree. */
static int cur_addrdep;
static int same(const result_t *a, const result_t *b, char rc) {
    if ((a->status != 0) != (b->status != 0)) return 0;
    if (a->status) return 1;                       /* both died (SIGBUS vs SIGSEGV is only the kind of wild address) */
    if (interpose && (a->ncalls != b->ncalls || a->trace != b->trace || memcmp(a->mask, b->mask, sizeof a->mask))) return 0;
    if (a->digest != b->digest && !cur_addrdep) return 0;
    if (rc == 'i') return a->r3 == b->r3;
    if (rc == 'd') { double x, y; memcpy(&x, &a->f1, 8); memcpy(&y, &b->f1, 8); return a->f1 == b->f1 || (x != x && y != y) || fabs(x - y) <= 1e-5 * fmax(1.0, fmax(fabs(x), fabs(y))); }
    return 1;
}

static unsigned sd2(int t, const cand_t *c) { return 0x9e3779b1u * (t + 1) + c->id * 7919u; }
static void repair_loop(void *fn0, cand_t *c, unsigned seed, int mode) {
    ncur_patch = 0; memset(cur_apatch, 0, sizeof cur_apatch); unsigned last_pc = 0, last_ra = 0;
    for (int it = 0; it < 16; it++) { result_t r0; run_one(fn0, c, seed, mode, 0, &r0);
                    if (getenv("FNFUZZ_REPAIR_DEBUG")) printf("  repair %s trial %d it %d: st=%d fix=%u src=%08x arg=%u disp=%d args %x %x pc %08x word %08x ra-value %08x\n", c->name, 0, it, r0.status, r0.fix_valid, r0.fix_src, r0.fix_arg, (int)r0.fix_disp, r0.args[0], r0.args[1], r0.fault_pc, r0.fault_pc ? 0u : 0u, r0.fault_ra);
                    if ((r0.status != 11 && r0.status != 10) || !r0.fix_valid) break;
                    if (r0.fault_pc == last_pc && r0.fault_ra == last_ra) break;   /* the patch did not move the fault: the base is not what the backward scan found */
                    last_pc = r0.fault_pc; last_ra = r0.fault_ra;
                    int disp = (int)r0.fix_disp; unsigned lo = ARENA_BASE + 0x1000 + (disp < 0 ? -disp : 0), hi = ARENA_BASE + ARENA_SIZE - 0x1000 - (disp > 0 ? disp : 0) - 0x80;
                    if (hi <= lo) break;
                    unsigned h = (seed ^ 0x5bd1e995u) * (unsigned)(it * 2 + 3); h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12;
                    unsigned val = (lo + h % (hi - lo)) & ~15u; if (val < lo) val += 16;
                    if (r0.fix_arg) { cur_apatch[r0.fix_arg - 1] = val; continue; }
                    int q = 0; while (q < ncur_patch && cur_patch[q].addr != r0.fix_src) q++;
                    if (q == ncur_patch) { if (ncur_patch >= 16) break; ncur_patch++; }
                    cur_patch[q].addr = r0.fix_src; cur_patch[q].val = val; }
}

int main(int argc, char **argv) {
    solo_parse();   /* cov18: validate FNFUZZ_STACKFILL_SOLO once in the parent so a bad value exits 3 loudly before any child runs */
    alarm_us = alarm_base();
    { const char *ak = getenv("FNFUZZ_ARENA_KB"); if (ak) { unsigned kb = (unsigned)atoi(ak); if (kb >= 128 && kb * 1024u <= ARENA_MAX) arena_size = kb * 1024u; else { fprintf(stderr, "FNFUZZ_ARENA_KB must be 128..512\n"); return 2; } } }
    if (argc >= 4) bc("START rows %s stock %s image %s trials %s", argv[1], argv[2], argv[3], argc > 4 ? argv[4] : "?");
    if (argc < 4) { fprintf(stderr, "usage: fnfuzz LEDGER.tsv STOCK REBUILT [trials] [filter|@first,count]\n"); return 2; }
    nanmode = getenv("FNFUZZ_NANMODE") != NULL; nancanon = getenv("FNFUZZ_NANCANON") != NULL;
    narrow = getenv("FNFUZZ_PROFILE") && (!strcmp(getenv("FNFUZZ_PROFILE"), "narrow") || !strcmp(getenv("FNFUZZ_PROFILE"), "tiny")); tiny = getenv("FNFUZZ_PROFILE") && !strcmp(getenv("FNFUZZ_PROFILE"), "tiny"); graph = getenv("FNFUZZ_PROFILE") && (!strcmp(getenv("FNFUZZ_PROFILE"), "graph") || !strcmp(getenv("FNFUZZ_PROFILE"), "obj")); objmode = getenv("FNFUZZ_PROFILE") && !strcmp(getenv("FNFUZZ_PROFILE"), "obj"); if (getenv("FNFUZZ_OBJPTR")) objp = (unsigned)atoi(getenv("FNFUZZ_OBJPTR"));
    int trials = argc > 4 ? atoi(argv[4]) : 12; const char *flt = argc > 5 ? argv[5] : NULL;
    FILE *f = fopen(argv[1], "r"); if (!f) { perror(argv[1]); return 2; }
    char line[512], anchor[96]; unsigned a_stock = 0, a_reb = 0;
    cand_t *cs = calloc(8192, sizeof *cs); int nc = 0;
    while (fgets(line, sizeof line, f)) {
        if (line[0] == '#') { sscanf(line, "#anchor\t%95s\t%x\t%x", anchor, &a_stock, &a_reb); continue; }
        cand_t *c = &cs[nc]; char rc[4]; int id;
        if (sscanf(line, "%d\t%95s\t%x\t%x\t%d\t%23s\t%3s", &id, c->name, &c->stock_addr, &c->reb_off, &c->size, c->pc, rc) == 7) { if (nc >= 8191) { fprintf(stderr, "fnfuzz: ledger has more than 8191 rows: REJECTED\n"); exit(2); } c->id = id; c->rc = rc[0]; nc++; }
        else if (line[strspn(line, " \t\r\n")]) { fprintf(stderr, "fnfuzz: ledger row not parsed (a name of 96 or more characters does not fit cand_t.name[96], or a short/garbled row): REJECTED, no row is silently dropped: %.120s\n", line); exit(2); }   /* Dec 17: rows with names >= 96 characters used to be dropped silently (rz 30 rows, ctx 1) */
    }
    fclose(f);
    /* FNFUZZ_SOLO=S|R (Dec 15, UNCOVERED rows): load ONLY the stock (argv[2]) or ONLY the rebuilt/copy (argv[3]) image, so it sits at the address dyld gives a lone image (the same for a stock and its byte copy), and
       run every trial on it in BOTH slots (ledger columns folded onto the one image). Nothing then differs between the slots; the output is the per-trial record (use FNFUZZ_LISTDIFFS=2: one `AT` line per trial with
       status, r3, digest) of one image in a process whose neighbourhood does not depend on the other image. Two solo runs (S and R) are compared offline by Tools/userspace/fnfuzz_solo_compare.py. */
    const char *solo = getenv("FNFUZZ_SOLO");
    g_solo_on = solo && (solo[0] == 'R' || solo[0] == 'S'); g_solo_other = getenv("FNFUZZ_SOLO_OTHER");
    if (solo && (solo[0] == 'R' || solo[0] == 'S')) { if (solo[0] == 'R') { a_stock = a_reb; for (int i = 0; i < nc; i++) cs[i].stock_addr = cs[i].reb_off; } else { a_reb = a_stock; for (int i = 0; i < nc; i++) cs[i].reb_off = cs[i].stock_addr; } }
    void *L[2] = { dlopen(solo && solo[0] == 'R' ? argv[3] : argv[2], RTLD_NOW | RTLD_LOCAL), 0 };
    L[1] = (solo && (solo[0] == 'R' || solo[0] == 'S')) ? L[0] : dlopen(argv[3], RTLD_NOW | RTLD_LOCAL);
    if (!L[0] || !L[1]) { fprintf(stderr, "dlopen: %s\n", dlerror()); return 2; }
    const char *an = anchor[0] == '_' ? anchor + 1 : anchor;
    unsigned long ap[2] = { (unsigned long)dlsym(L[0], an), (unsigned long)dlsym(L[1], an) };
    if (!ap[0] || !ap[1]) { fprintf(stderr, "anchor %s not found\n", an); return 2; }
    Dl_info di; dladdr((void *)ap[0], &di); img_hdr[0] = (const struct mach_header *)di.dli_fbase; dladdr((void *)ap[1], &di); img_hdr[1] = (const struct mach_header *)di.dli_fbase; bc("IMAGES stock mh %08x rebuilt mh %08x", (unsigned)img_hdr[0], (unsigned)img_hdr[1]);
    cov_load();   /* FNFUZZ_COVBLOCKS / FNFUZZ_COVOUT: basic-block coverage of the stock side (unset = no effect) */
    g_cs = cs; g_nc = nc; g_ap[0] = ap[0]; g_ap[1] = ap[1]; g_astock = a_stock; g_areb = a_reb;
    if (getenv("FNFUZZ_DATA")) { FILE *df = fopen(getenv("FNFUZZ_DATA"), "r"); if (!df) { perror("FNFUZZ_DATA"); return 2; } char dl[256]; while (fgets(dl, sizeof dl, df) && ngdat < 512) { if (sscanf(dl, "%47s\t%x\t%x", gdat[ngdat].name, &gdat[ngdat].st, &gdat[ngdat].rb) == 3) ngdat++; } fclose(df); }
    { const char *gk = getenv("FNFUZZ_GMHEAP_KB"); if (gk) { unsigned kb = (unsigned)atoi(gk); if (kb >= 36 && kb * 1024u + 0x1000u + 0x15000u <= arena_size) { gm_extra = kb * 1024u + 0x1000u; gm_blkmax = kb * 512u; } else { fprintf(stderr, "FNFUZZ_GMHEAP_KB=%s: needs 36 <= N and arena >= N KB + 0x16000 (raise FNFUZZ_ARENA_KB)\n", gk); exit(2); } } }
    if (getenv("FNFUZZ_GRAPHSPEC")) { gs_malloc = 1; load_graphspec(getenv("FNFUZZ_GRAPHSPEC")); }
    report_cfg_init();   /* #343: before any fork, so the handler never calls getenv */
    vtmode = getenv("FNFUZZ_VT") != NULL || objmode; interpose = getenv("FNFUZZ_INTERPOSE") != NULL; imp_ctl = getenv("FNFUZZ_IMPORT_CTL");
    cf_load(); if (interpose) { init_retblk(); load_fault(); collect_slots(0, img_hdr[0]); collect_slots(1, img_hdr[1]); load_nargs(); load_stackrec(); fprintf(stderr, "interposer: %d stock slots, %d rebuilt slots, %d distinct imports\n", nslots[0], nslots[1], nstub); }
    int first = 0, count = nc; if (flt && flt[0] == '@') sscanf(flt + 1, "%d,%d", &first, &count);
    if (getenv("FNFUZZ_ONE")) {   /* FNFUZZ_ONE=S|R:trial - run the first matching function in THIS process (no handlers): for gdb. e.g. FNFUZZ_ONE=R:3 gdb --args fnfuzz ... name */
        int img = getenv("FNFUZZ_ONE")[0] == 'R', t = atoi(getenv("FNFUZZ_ONE") + 2);
        for (int i = first; i < nc; i++) { cand_t *c = &cs[i]; if (flt && flt[0] != '@' && !strstr(c->name, flt)) continue;
            void *fnp = (void *)(ap[img] + ((img ? c->reb_off : c->stock_addr) - (img ? a_reb : a_stock)));
            cur_img = img; set_image_ranges();
            { unsigned sd = 0x9e3779b1u * (t + 1) + c->id * 7919u; if (getenv("FNFUZZ_REPAIR") || getenv("FNFUZZ_PATCHES") || getenv("FNFUZZ_APATCHES")) { cur_addrdep = 0; 
                /* under gdb the forked repair children inherit gdb's Mach exception ports (their faults never reach the SIGSEGV handler), so the repair loop finds nothing there: run once WITHOUT gdb to print
                   "patches: a=v,... apatch: ..." and give them back with FNFUZZ_PATCHES / FNFUZZ_APATCHES (hex, a:v,a:v / v,v,..) */
                if (getenv("FNFUZZ_PATCHES") || getenv("FNFUZZ_APATCHES")) { ncur_patch = 0; memset(cur_apatch, 0, sizeof cur_apatch); const char *pp = getenv("FNFUZZ_PATCHES"); unsigned a, v; int nn;
                    while (pp && *pp && ncur_patch < 16 && sscanf(pp, "%x:%x%n", &a, &v, &nn) == 2) { cur_patch[ncur_patch].addr = a; cur_patch[ncur_patch].val = v; ncur_patch++; pp += nn; if (*pp == ',') pp++; }
                    pp = getenv("FNFUZZ_APATCHES"); for (int q = 0; pp && *pp && q < 8 && sscanf(pp, "%x%n", &v, &nn) == 1; q++) { cur_apatch[q] = v; pp += nn; if (*pp == ',') pp++; } }
                else if (getenv("FNFUZZ_REPAIR")) repair_loop((void *)(ap[0] + (c->stock_addr - a_stock)), c, sd, c->rc == 'd');
                fprintf(stderr, "repair: %d patches:", ncur_patch); for (int q = 0; q < ncur_patch; q++) fprintf(stderr, " %x:%x", cur_patch[q].addr, cur_patch[q].val); fprintf(stderr, " apatch:"); for (int q = 0; q < 8; q++) fprintf(stderr, " %x", cur_apatch[q]); fprintf(stderr, "\n"); } }
            if (getenv("FNFUZZ_ONERUN")) {   /* run this one trial through the normal forked path (handlers, repair patches above) after mapping zero pages at the addresses in FNFUZZ_MAPZERO (hex list, page-aligned down): a wild table read that lands in unmapped memory in one image and in a neighbouring library in the other is layout luck - with the same readable bytes behind it both images must give the same result */
                const char *mz = getenv("FNFUZZ_MAPZERO"); unsigned ma; int nn;
                while (mz && *mz && sscanf(mz, "%x%n", &ma, &nn) == 1) { void *m = mmap((void *)(ma & ~0xfffu), 0x2000, PROT_READ | PROT_WRITE, MAP_FIXED | MAP_ANON | MAP_PRIVATE, -1, 0); fprintf(stderr, "mapzero %08x: %s\n", ma & ~0xfffu, m == MAP_FAILED ? "FAILED" : "ok"); mz += nn; if (*mz == ',') mz++; }
                for (int im = 0; im < 2; im++) { if (im && getenv("FNFUZZ_ONERUN_S")) break; if (!im && getenv("FNFUZZ_ONERUN_R")) continue; result_t r; void *fi = (void *)(ap[im] + ((im ? c->reb_off : c->stock_addr) - (im ? a_reb : a_stock))); run_one(fi, c, sd2(t, c), c->rc == 'd', im, &r);
                    printf("%s trial %d: status %d r3 %08x digest %08x fault_pc %08x ra %08x disp %d word@pc %08x\n", im ? "rebuilt" : "stock", t, r.status, r.r3, r.digest, r.fault_pc, r.fault_ra, (int)r.fix_disp, r.fault_pc ? *(unsigned *)r.fault_pc : 0u); }
                return 0; }
            nohandlers = 1; wfd = open("/dev/null", 1);
            printf("%s %s at %p trial %d\n", img ? "rebuilt" : "stock", c->name, fnp, t); fflush(stdout);
            child(fnp, c, 0x9e3779b1u * (t + 1) + c->id * 7919u, c->rc == 'd'); return 0; }
    }
    int nlive = 0, ncomp = 0, ndiff = 0, nuninf = 0, nnondet = 0, nd_total = 0, ntrials = 0, nboth_crash = 0, nlazy_skipped = 0, lazy2 = getenv("FNFUZZ_LAZYSTOCK2") != NULL;
    for (int i = first; i < nc && i < first + count; i++) {
        cand_t *c = &cs[i]; if (flt && flt[0] != '@' && !strstr(c->name, flt)) continue;
        void *fn[2] = { (void *)(ap[0] + (c->stock_addr - a_stock)), (void *)(ap[1] + (c->reb_off - a_reb)) };
        if (ngfuncs) { int nb = 0; for (int q = 0; q < ngfuncs; q++) if (!strcmp(gfuncs[q].name, c->name)) nb++; fprintf(stderr, "SPEC %s: %s\n", c->name, nb ? "graph spec APPLIED" : "NO func block in the graph spec: RANDOM ARENA (not in-domain)"); }   /* Dec 13: a row the spec does not name silently ran with the random arena (glp_binding_spec vs FindAttrib / getActive*) */
        cur_addrdep = 0; { const char *ad = getenv("FNFUZZ_ADDRDEP"); if (ad) { char bb[512]; snprintf(bb, sizeof bb, ",%s,", ad); char nn[160]; snprintf(nn, sizeof nn, ",%s,", c->name); cur_addrdep = strstr(bb, nn) != NULL; } }
        int diffs = 0, good = 0, crash2 = 0, nd = 0, live = 0, nrun_ok = 0, npatched = 0; unsigned lmask[5] = { 0, 0, 0, 0, 0 }, lcalls = 0; char why[360] = "";
        for (int t = 0; t < trials; t++) {
            unsigned seed = 0x9e3779b1u * (t + 1) + c->id * 7919u;
            result_t a, a2, b;
            for (int mode = 0; mode < (c->rc == 'd' ? 2 : 1); mode++) {
                if (c->rc == 'd' && mode == 0) { /* the digest is checked in the integer-return run, f1 in the second */ }
                ncur_patch = 0; memset(cur_apatch, 0, sizeof cur_apatch); unsigned last_pc = 0, last_ra = 0;
                if (getenv("FNFUZZ_REPAIR")) repair_loop(fn[0], c, seed, mode);
                run_one(fn[0], c, seed, mode, 0, &a);
                { if (getenv("FNFUZZ_VERBOSE") && last_arena[0]) { if (!nd_saved_ptr) nd_saved_ptr = malloc(ARENA_MAX);   /* heap, only under VERBOSE: a static array here shifted the default process layout (Dec 12, G: layout-dependent r3-pointer rows flipped) */ if (nd_saved_ptr) { memcpy(nd_saved_ptr, last_arena[0], ARENA_SIZE); nd_have_saved = 1; } } }
                if (!lazy2) { use_fill2 = 1; run_one(fn[0], c, seed, mode, 0, &a2); use_fill2 = 0; }
                if (g_solo_on) { b = a; last_arena[1] = last_arena[0]; } else run_one(fn[1], c, seed, mode, 1, &b);   /* solo: one run per trial is the record; both slots are the same image */
                int ru = 0;   /* FNFUZZ_RUNINIT=1 (with FNFUZZ_STACKFILL2): the rebuilt image runs a second time with the second fill word; a result that changes with the stack fill means the rebuilt code reads an uninitialised stack slot (two locals read across each other, a struct whose neighbour the compiler moved): a defect of the corpus even when the stock happens to agree */
                if (!g_solo_on && getenv("FNFUZZ_RUNINIT") && getenv("FNFUZZ_STACKFILL2")) { result_t b2; use_fill2 = 1; run_one(fn[1], c, seed, mode, 1, &b2); use_fill2 = 0; ru = !same(&b, &b2, mode ? 'd' : (c->rc == 'd' ? 'v' : c->rc));
                    if (ru && !why[0]) snprintf(why, sizeof why, "trial %d mode %d: REBUILT READS UNINITIALISED STACK (result changes with the stack fill word): st %d/%d r3 %08x/%08x dg %08x/%08x | stock st=%d r3=%08x dg=%08x | args %x %x %x %x %x", t, mode, b.status, b2.status, b.r3, b2.r3, b.digest, b2.digest, a.status, a.r3, a.digest, b.args[0], b.args[1], b.args[2], b.args[3], b.args[4]); }
                /* FNFUZZ_LAZYSTOCK2=1 (Nov 14): the second stock run (stack fill word 2: it exposes a stock result that reads uninitialised stack and discards the trial as `nondeterministic in the stock`) only matters for a trial that would otherwise be reported - a differing result, or a result that changes with the rebuilt's own second fill. A trial where stock and rebuilt agree (and, under RUNINIT, the rebuilt is fill-independent) is counted as agreeing without it. Verdicts (DIFF rows, REBUILT READS UNINITIALISED STACK rows, RESULT line) are identical to the default; only the "nondeterministic in the stock" count can be lower and the agree count higher, and one stock run per agreeing trial is saved */
                if (lazy2) { if (ru || !same(&a, &b, mode ? 'd' : (c->rc == 'd' ? 'v' : c->rc))) { use_fill2 = 1; run_one(fn[0], c, seed, mode, 0, &a2); use_fill2 = 0; } else { a2 = a; nlazy_skipped++; } }
                ntrials++; if (!a.status && !b.status) nrun_ok++; if (ncur_patch || cur_apatch[0] || cur_apatch[1] || cur_apatch[2] || cur_apatch[3]) npatched++;
                if (!same(&a, &a2, c->rc)) { nd++;
                    if (getenv("FNFUZZ_LISTDIFFS")) printf("ND %-40s trial %d mode %d: stock run1 st=%d r3=%08x dg=%08x | run2 (second stock run%s) st=%d r3=%08x dg=%08x | rebuilt st=%d r3=%08x dg=%08x | args %x %x %x %x %x | stock run1/run2 calls %u/%u trace %08x/%08x mask %08x%08x/%08x%08x (what `same` also compares when interposed: ncalls, trace, mask; a field that differs here is the reason of the ND when st/r3/dg are equal)\n", c->name, t, mode, a.status, a.r3, a.digest, getenv("FNFUZZ_STACKFILL2") ? " with fill word 2" : "", a2.status, a2.r3, a2.digest, b.status, b.r3, b.digest, a.args[0], a.args[1], a.args[2], a.args[3], a.args[4], a.ncalls, a2.ncalls, a.trace, a2.trace, a.mask[0], a.mask[1], a2.mask[0], a2.mask[1]);
                    if (getenv("FNFUZZ_VERBOSE") && nd_have_saved && nd_saved_ptr && last_arena[0]) { int k = 0; for (unsigned q = 0; q < ARENA_SIZE / 4 && k < 24; q++) if (nd_saved_ptr[q] != last_arena[0][q]) { printf("   ND arena+%05x: stock run1 %08x run2 %08x\n", q * 4, nd_saved_ptr[q], last_arena[0][q]); k++; } if (!k) printf("   ND arena: identical (digest covers more than the arena)\n"); }
                    continue; }
                if ((a.status == 14) != (b.status == 14)) {   /* a hang on one side only: the -O0 rebuild is several times slower than the -O2 stock on a long loop (`_pow_10(0x5000ec80)`), and machine load adds to it - rerun both with a 6 s limit before blaming the code */
                    alarm_us = 6000000; run_one(fn[0], c, seed, mode, 0, &a); run_one(fn[1], c, seed, mode, 1, &b); alarm_us = alarm_base();
                }
                if (a.status && b.status && a.status == b.status) crash2++;
                if (interpose && !a.status && !b.status && a.ncalls) { live++; lcalls += a.ncalls; for (int q = 0; q < 5; q++) lmask[q] |= a.mask[q]; }
                /* FNFUZZ_LISTDIFFS=1 (Nov 15): one `DT` line per differing trial (not only the first) with both results and the five integer args; =2 also one `AT` line per agreeing trial, so a
                   classification (e.g. "differs exactly when the table index is out of range") can be checked on every trial instead of the first differing one. Output only, nothing in the trial changes. */
                { const char *ld = getenv("FNFUZZ_LISTDIFFS");
                  if (ld) { int dif = ru || !same(&a, &b, mode ? 'd' : (c->rc == 'd' ? 'v' : c->rc));
                            if (dif || ld[0] == '2') printf("%s %-40s trial %d mode %d%s: stock st=%d r3=%08x dg=%08x | rebuilt st=%d r3=%08x dg=%08x | args %x %x %x %x %x\n", dif ? "DT" : "AT", c->name, t, mode, ru ? " RUNINIT" : "", a.status, a.r3, a.digest, b.status, b.r3, b.digest, a.args[0], a.args[1], a.args[2], a.args[3], a.args[4]); } }
                /* FNFUZZ_DUMPTRIAL=N (Dec 10, #322) with FNFUZZ_VERBOSE and FNFUZZ_DUMPARENA=prefix: the whole arena (graph pool + digested heap) of trial N of every function as prefix.<func>.S / .R, differing or not
                   (coverage evidence: which heap chunks a graph-spec run really built). */
                { const char *dt = getenv("FNFUZZ_DUMPTRIAL"); if (dt && getenv("FNFUZZ_DUMPARENA") && getenv("FNFUZZ_VERBOSE") && last_arena[0] && last_arena[1] && !mode && t == atoi(dt)) {
                    char fnm[300]; for (int im = 0; im < 2; im++) { snprintf(fnm, sizeof fnm, "%s.%s.%c", getenv("FNFUZZ_DUMPARENA"), c->name, im ? 'R' : 'S'); FILE *df = fopen(fnm, "wb"); if (df) { fwrite(last_arena[im], 1, ARENA_SIZE, df); fclose(df); } } } }
                if (!ru && same(&a, &b, mode ? 'd' : (c->rc == 'd' ? 'v' : c->rc))) good++;
                else { diffs++;
                    /* FNFUZZ_DUMPARENA=prefix (with FNFUZZ_VERBOSE): the whole arena of the FIRST differing trial of each function, as prefix.S / prefix.R (ARENA_BASE-relative, 0x20000 bytes) - the
                       inputs are in it too (the function only changes what it writes), so the differing computation can be replayed by hand / in a script */
                    if (getenv("FNFUZZ_DUMPARENA") && getenv("FNFUZZ_VERBOSE") && last_arena[0] && last_arena[1] && (diffs == 1 || getenv("FNFUZZ_DUMPALL"))) {   /* FNFUZZ_DUMPALL (Nov 14): every differing trial, as prefix.t<N>.S / .R, not only the first */
                        char fnm[300]; for (int im = 0; im < 2; im++) { if (getenv("FNFUZZ_DUMPALL")) snprintf(fnm, sizeof fnm, "%s.t%d.%c", getenv("FNFUZZ_DUMPARENA"), t, im ? 'R' : 'S'); else snprintf(fnm, sizeof fnm, "%s.%c", getenv("FNFUZZ_DUMPARENA"), im ? 'R' : 'S'); FILE *df = fopen(fnm, "wb"); if (df) { fwrite(last_arena[im], 1, ARENA_SIZE, df); fclose(df); } }
                        fprintf(stderr, "arena of trial %d written to %s.S / .R\n", t, getenv("FNFUZZ_DUMPARENA")); }
                    if (getenv("FNFUZZ_VERBOSE") && last_arena[0] && last_arena[1] && diffs <= 2) { int nd2 = 0; for (unsigned q = 0; q < ARENA_SIZE / 4 && nd2 < 10; q++) if (last_arena[0][q] != last_arena[1][q]) { printf("   arena+%05x: stock %08x rebuilt %08x\n", q * 4, last_arena[0][q], last_arena[1][q]); nd2++; if (getenv("FNFUZZ_CONTEXT")) for (int c = (q >= 6 ? -6 : -(int)q); c < 7; c++) printf("      +%d: stock %08x rebuilt %08x\n", c * 4, last_arena[0][q + c], last_arena[1][q + c]); } }
                    if (!why[0]) snprintf(why, sizeof why, "trial %d mode %d: stock st=%d r3=%08x f1=%016llx dg=%08x | rebuilt st=%d r3=%08x f1=%016llx dg=%08x | args %x %x %x %x %x | dargs %016llx %016llx %016llx %016llx | calls %u/%u trace %08x/%08x mask %08x%08x/%08x%08x", t, mode, a.status, a.r3, a.f1, a.digest, b.status, b.r3, b.f1, b.digest, a.args[0], a.args[1], a.args[2], a.args[3], a.args[4], *(unsigned long long *)&a.dargs[0], *(unsigned long long *)&a.dargs[1], *(unsigned long long *)&a.dargs[2], *(unsigned long long *)&a.dargs[3], a.ncalls, b.ncalls, a.trace, b.trace, a.mask[1], a.mask[0], b.mask[1], b.mask[0]); }
            }
        }
        ncomp++;
        if (getenv("FNFUZZ_REPAIR") && getenv("FNFUZZ_LISTUNINF")) printf("RUN %-40s %d/%d trials ran to the end in both images (%d trials needed patches)\n", c->name, nrun_ok, trials * (c->rc == 'd' ? 2 : 1), npatched);
        if (interpose) { char nm[1200] = ""; for (int q = 0; q < nstub; q++) if (lmask[q >> 5] & (1u << (q & 31))) { if (strlen(nm) + 60 < sizeof nm) { strcat(nm, " "); strcat(nm, stub_names[q]); } }
            printf("IMP %-40s live %d/%d trials (%d ended in a fault in both images), %u calls, imports:%s\n", c->name, live, trials, crash2, lcalls, nm[0] ? nm : " -"); if (live) nlive++; }
        if (nd) { nd_total += nd; printf("NDSUM %-40s %d of %d trials discarded: the stock's two runs of the trial disagreed (status, r3 or arena digest); a real DIFF on such a trial is invisible. FNFUZZ_LISTDIFFS=1 lists them, FNFUZZ_VERBOSE adds the differing arena words\n", c->name, nd, trials * (c->rc == 'd' ? 2 : 1)); }
        if (nd == trials * (c->rc == 'd' ? 2 : 1)) { nnondet++; continue; }
        if (diffs) { ndiff++; printf("DIFF %-40s %x (%s->%c, %d trials: %d differ, %d agree) %s\n", c->name, c->stock_addr, c->pc, c->rc, trials, diffs, good, why); }
        else if (crash2 && good == crash2) { nuninf++; if (getenv("FNFUZZ_LISTUNINF")) printf("UNINF %-40s %x (%s->%c) every one of %d trials ended in a signal in both images\n", c->name, c->stock_addr, c->pc, c->rc, trials); }
        nboth_crash += crash2;
    }
    if (lazy2) printf("lazystock2: %d second stock runs skipped (trials where stock and rebuilt agreed)\n", nlazy_skipped);
    if (interpose) printf("interposer: %d of %d functions reached at least one stubbed import in a trial that ended normally in both images\n", nlive, ncomp);
    if (nd_total) printf("WARNING: %d trials were discarded as nondeterministic in the stock (NDSUM lines above): this PASS/FAIL does not cover them\n", nd_total);
    printf("fnfuzz: %d functions, %d trials (each: stock twice + rebuilt); %d differ, %d uninformative (always the same signal), %d nondeterministic in the stock, %d ndtrials discarded (stock disagreed with itself)\nRESULT: %s\n",
           ncomp, ntrials, ndiff, nuninf, nnondet, nd_total, ndiff == 0 ? "PASS" : "FAIL");
    return 0;
}
