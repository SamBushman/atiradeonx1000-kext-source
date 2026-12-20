/* wtest.c - D40 glprog: run save_world + eh_rest_world_r10 from (A) the stock libGLProgrammability image and (B) libSystem's copies (what the rebuilt image binds), same register/stack image; compare saved frame and restored registers. Also call the stock dyld_func_lookup_call stub (97b85470) vs the image's __dyld_func_lookup. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <mach-o/dyld.h>
extern void wtest(void *save, void *rest, unsigned char *buf);
static unsigned char *mk(void) { unsigned char *b; unsigned *w; int i; b = (unsigned char *)(((unsigned long)malloc(0x1100) + 15) & ~15UL); memset(b, 0, 0x1000); w = (unsigned *)b;
  for (i = 0; i < 19; i++) w[0x200/4 + i] = 0x13130000u + 0x01010101u * i;
  for (i = 0; i < 18 * 2; i++) w[0x260/4 + i] = 0x40000000u + i * 0x00111111u; /* finite doubles */
  for (i = 0; i < 12 * 4; i++) w[0x300/4 + i] = 0x70000000u + i * 0x01020304u;
  w[0x3c0/4] = 0xfffff00fu; w[0x3c4/4] = 0x5a3c96e1u;
  for (i = 0; i < 0x100/4; i++) w[0xa00/4 + i] = 0xdeadbeefu;
  for (i = 0; i < 4; i++) w[0xb00/4 + i] = 0xdeadbeefu;
  return b; }
static void show(const char *n, unsigned char *b) { printf("%s frame md5-ish: ", n); { unsigned h = 0; int i; for (i = 0x400; i < 0x700; i++) h = h * 131 + b[i]; printf("%08x  regs: ", h); h = 0; for (i = 0x700; i < 0x8c8; i++) h = h * 131 + b[i]; printf("%08x  r3-r6 %08x %08x %08x %08x vrsave %08x cr %08x\n", h, *(unsigned *)(b+0x8c8), *(unsigned *)(b+0x8cc), *(unsigned *)(b+0x8d0), *(unsigned *)(b+0x8d4), *(unsigned *)(b+0x8c0), *(unsigned *)(b+0x8c4)); } }
int main(int argc, char **argv) {
    void *L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); unsigned long base = 0, slide = 0; unsigned i; unsigned char *A, *B; int bad = 0;
    unsigned vm_lo = strtoul(argv[2], 0, 16); /* stock __TEXT vmaddr */
    if (!L) { printf("dlopen failed: %s\n", dlerror()); return 2; }
    for (i = 0; i < _dyld_image_count(); i++) if (strstr(_dyld_get_image_name(i), "libGLProgrammability")) { slide = _dyld_get_image_vmaddr_slide(i); base = (unsigned long)_dyld_get_image_header(i); }
    printf("image header %#lx slide %#lx\n", base, slide);
    { void *sw_s = (void *)(0x97c1dd00 + slide), *er_s = (void *)(0x97c1de10 + slide), *sw_l = 0, *er_l = 0; /* libSystem.B local symbols: linked 0x901925dc / 0x901926ec (nm), plus its slide */
      for (i = 0; i < _dyld_image_count(); i++) if (strstr(_dyld_get_image_name(i), "libSystem.B.dylib")) { unsigned long sl = _dyld_get_image_vmaddr_slide(i); sw_l = (void *)(0x901925dc + sl); er_l = (void *)(0x901926ec + sl); }
      printf("stock save_world %p eh_rest_world_r10 %p; libSystem %p %p\n", sw_s, er_s, sw_l, er_l);
      A = mk(); wtest(sw_s, er_s, A); B = mk(); if (sw_l && er_l) wtest(sw_l, er_l, B);
      show("stock  ", A); if (sw_l && er_l) show("libSys ", B);
      if (sw_l && er_l) { printf("frame %s, restored regs %s, r3-r6/vrsave/cr/r1 %s\n", memcmp(A + 0x400, B + 0x400, 0x300) ? "DIFFER" : "equal", memcmp(A + 0x700, B + 0x700, 0x1c0) ? "DIFFER" : "equal", memcmp(A + 0x8c0, B + 0x8c0, 0x20) ? "DIFFER" : "equal"); bad += memcmp(A + 0x400, B + 0x400, 0x300) || memcmp(A + 0x700, B + 0x700, 0x1e0); }
      /* restored GPR/FPR/VR must equal the pattern image */
      printf("stock restores GPR %s FPR %s VR %s VRsave %s CR %s\n", memcmp(A + 0x700, A + 0x200, 76) ? "NO" : "yes", memcmp(A + 0x760, A + 0x260, 144) ? "NO" : "yes", memcmp(A + 0x800, A + 0x300, 192) ? "NO" : "yes", *(unsigned *)(A + 0x8c0) == *(unsigned *)(A + 0x3c0) ? "yes" : "NO", *(unsigned *)(A + 0x8c4) == *(unsigned *)(A + 0x3c4) ? "yes" : "NO"); }
    { int (*dl)(const char *, void **) = (int (*)(const char *, void **))(0x97b85470 + slide); void *fn = 0; int r = dl("__dyld_image_count", &fn);
      printf("dyld_func_lookup_call stub: rc %d fn %p, calls fn -> %u (dyld_image_count %u)\n", r, fn, fn ? ((unsigned (*)(void))fn)() : 0, _dyld_image_count()); if (!fn || ((unsigned (*)(void))fn)() != _dyld_image_count()) bad++; }
    printf("bad=%d\n", bad); return bad;
}
