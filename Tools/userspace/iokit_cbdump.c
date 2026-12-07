/* iokit_cbdump.c (issue #315; derived from iokit_timing.c) - additionally dumps the first 0x4000 bytes of the most recently mapped type-1 command buffer at selector-8 submits number $CB_FIRST..$CB_FIRST+$CB_N-1 to $CB_DIR/cb.<submit>.bin. */
/* iokit_timing.c - passive low-overhead IOKit call timer (slow-state investigation, Dec 3): interposes IOConnectMapMemory and the three io_connect_method_* routines,
 * forwards unchanged, records (seq, kind, selector/memType, t_enter, t_exit in timebase ticks, result, addr, size, first scalar-in words) in a static array (no I/O during the run),
 * and dumps a TSV at exit to $IOKIT_TIMING_OUT (default /tmp/iokit_timing.<pid>.tsv).  Build: gcc -arch ppc -dynamiclib -o iokit_timing.dylib iokit_timing.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <mach/mach_types.h>
#include <mach/mach_time.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/iokitmig_c.h>
typedef struct { unsigned kind, sel, cnt, res; unsigned long long t0, t1; unsigned long addr, size; int w[4]; } Rec;
#define MAXREC 400000
static unsigned long g_lastmap = 0; static Rec g_rec[MAXREC]; static long g_n = 0;
static void *rsv(const char *n) { void *p = dlsym(RTLD_NEXT, n); if (!p) { void *h = dlopen("/System/Library/Frameworks/IOKit.framework/IOKit", RTLD_NOW); if (h) p = dlsym(h, n); } if (!p) abort(); return p; }
static void dump(void) {
    char b[256]; const char *o = getenv("IOKIT_TIMING_OUT"); mach_timebase_info_data_t tb; long i; FILE *f;
    if (!o) { snprintf(b, sizeof b, "/tmp/iokit_timing.%d.tsv", (int)getpid()); o = b; }
    mach_timebase_info(&tb); f = fopen(o, "w"); if (!f) return;
    fprintf(f, "# seq kind(0=map,1=sIsO,2=sIstI,3=stIstO) sel/memtype incnt res dur_ns gap_ns addr size w0 w1 w2 w3\n");
    for (i = 0; i < g_n; i++) { Rec *r = &g_rec[i]; double d = (double)(r->t1 - r->t0) * tb.numer / tb.denom, gap = i ? (double)(r->t0 - g_rec[i-1].t1) * tb.numer / tb.denom : 0;
        fprintf(f, "%ld\t%u\t%u\t%u\t%d\t%.0f\t%.0f\t0x%lx\t0x%lx\t%x\t%x\t%x\t%x\n", i, r->kind, r->sel, r->cnt, (int)r->res, d, gap, r->addr, r->size, r->w[0], r->w[1], r->w[2], r->w[3]); }
    fclose(f);
}
__attribute__((constructor)) static void init(void) { atexit(dump); }
static Rec *begin(unsigned kind, unsigned sel, unsigned cnt, const int *w) { Rec *r = g_n < MAXREC ? &g_rec[g_n++] : &g_rec[MAXREC - 1]; int i; memset(r, 0, sizeof *r); r->kind = kind; r->sel = sel; r->cnt = cnt; for (i = 0; w && i < 4 && i < (int)cnt; i++) r->w[i] = w[i]; r->t0 = mach_absolute_time(); return r; }
static long g_sub = 0;
static void cbdump(int sel) {
    static long first = -1, n = 0; static const char *dir; char b[512]; FILE *f;
    if (first < 0) { const char *e = getenv("CB_FIRST"); first = e ? atol(e) : 100; e = getenv("CB_N"); n = e ? atol(e) : 3; dir = getenv("CB_DIR"); if (!dir) dir = "."; }
    if (sel != 8) return;
    if (g_sub >= first && g_sub < first + n && g_lastmap) { snprintf(b, sizeof b, "%s/cb.%ld.bin", dir, g_sub); f = fopen(b, "wb"); if (f) { fwrite((void *)g_lastmap, 1, 0x4000, f); fclose(f); } }
    g_sub++;
}
static kern_return_t my_map(io_connect_t c, uint32_t t, task_port_t task, vm_address_t *a, vm_size_t *s, IOOptionBits o) {
    static kern_return_t (*real)(io_connect_t, uint32_t, task_port_t, vm_address_t *, vm_size_t *, IOOptionBits); Rec *r; kern_return_t k;
    if (!real) real = rsv("IOConnectMapMemory"); r = begin(0, t, 0, 0); k = real(c, t, task, a, s, o); r->t1 = mach_absolute_time(); r->res = k; r->addr = a ? *a : 0; r->size = s ? *s : 0; if (t == 1 && a) g_lastmap = *a; return k; }
static kern_return_t my_sisO(mach_port_t c, int sel, int *in, mach_msg_type_number_t ic, int *out, mach_msg_type_number_t *oc) {
    static kern_return_t (*real)(mach_port_t, int, int *, mach_msg_type_number_t, int *, mach_msg_type_number_t *); Rec *r; kern_return_t k;
    if (!real) real = rsv("io_connect_method_scalarI_scalarO"); r = begin(1, sel, ic, in); k = real(c, sel, in, ic, out, oc); r->t1 = mach_absolute_time(); r->res = k; return k; }
static kern_return_t my_sist(mach_port_t c, int sel, int *in, mach_msg_type_number_t ic, char *st, mach_msg_type_number_t sc) {
    static kern_return_t (*real)(mach_port_t, int, int *, mach_msg_type_number_t, char *, mach_msg_type_number_t); Rec *r; kern_return_t k;
    if (!real) real = rsv("io_connect_method_scalarI_structureI"); cbdump(sel); r = begin(2, sel, ic, in); k = real(c, sel, in, ic, st, sc); r->t1 = mach_absolute_time(); r->res = k; r->size = sc; return k; }
static kern_return_t my_stst(mach_port_t c, int sel, char *in, mach_msg_type_number_t ic, char *out, mach_msg_type_number_t *oc) {
    static kern_return_t (*real)(mach_port_t, int, char *, mach_msg_type_number_t, char *, mach_msg_type_number_t *); Rec *r; kern_return_t k;
    if (!real) real = rsv("io_connect_method_structureI_structureO"); r = begin(3, sel, ic, 0); k = real(c, sel, in, ic, out, oc); r->t1 = mach_absolute_time(); r->res = k; return k; }
typedef struct { void *replacement; void *replacee; } interpose_t;
__attribute__((used)) static const interpose_t ip[] __attribute__((section("__DATA,__interpose"))) = {
    { (void *)my_map, (void *)IOConnectMapMemory }, { (void *)my_sisO, (void *)io_connect_method_scalarI_scalarO },
    { (void *)my_sist, (void *)io_connect_method_scalarI_structureI }, { (void *)my_stst, (void *)io_connect_method_structureI_structureO } };
