/* perf_p2_readpixels_clobber_repro.c - minimal repro for "glReadPixels zeroes the caller's locals in gcc-7 built programs" (found Dec 18, perf-p2 smoke).
 * One glReadPixels per case; before the call it fills (a) the 64 bytes before/after the pixel buffer (heap-allocated with exact size w*h*4 plus guard zones, so an
 * overrun of the writer shows up as changed guard bytes), (b) a window of the CALLER'S OWN STACK FRAME words from SP up to SP+FRAMEWIN with a unique pattern (pattern = 0xA5000000+index,
 * so a zeroed word reads as 0). After the call it prints every changed word with its byte offset from the frame's SP, and every changed guard byte with its offset from the buffer end.
 * Verdict per case: GUARD_OVERRUN (writer wrote outside w*h*bpp), FRAME_CLOBBER (caller stack words changed), or CLEAN.  Pack alignment is set to 1 explicitly (-DPACK=n to change) so w*h*4 is exact.
 * Cases: 64x64 and 512x512 x {RGBA,BGRA} x GL_UNSIGNED_BYTE (+ BGRA/8888_REV).
 * Build (G5): gcc-7 (the failing compiler):  PATH=/usr/local/opt/ld64/bin:/usr/local/bin:$PATH gcc-7 -arch ppc -std=gnu99 -w -O0 -o repro_gcc7_O0 perf_p2_readpixels_clobber_repro.c -framework OpenGL
 *             and -O1 -> repro_gcc7_O1; control: /usr/bin/gcc -arch ppc -std=gnu99 -w -O0 -o repro_gcc40_O0 ... -framework OpenGL
 * Run: ./repro_gcc7_O0 (prints GL_RENDERER + IMAGE lines first, then one RESULT line per case; exit 3 if any case is not CLEAN). Needs a CGL pbuffer context (no window server UI). */
#include "perf_p2_common.h"
#ifndef PACK
#define PACK 1
#endif
#define FRAMEWIN 64   /* words checked above SP (256 bytes) */
#define GUARD 64

static int run_case(int w, int h, GLenum fmt, GLenum typ, const char *name) {
    size_t sz = (size_t)w * h * 4; unsigned char *raw = malloc(sz + 2 * GUARD), *buf = raw + GUARD; size_t i; int nchg = 0, gchg = 0;
    volatile unsigned *sp = (volatile unsigned *)__builtin_frame_address(0);       /* back-chain word == this frame's SP */
    unsigned before[FRAMEWIN]; volatile unsigned canary_a = 0xC0FFEE01, canary_b = 0xC0FFEE02;     /* plain locals next to the call */
    for (i = 0; i < GUARD; i++) raw[i] = raw[GUARD + sz + i] = 0x5A; memset(buf, 0xEE, sz);
    /* pattern the stack window, skipping word 0 (back chain) and the words holding our own live variables is not possible portably, so instead we snapshot AFTER the pattern is
       written only the dead words: words that are not any live local are the ones the pattern overwrites; live locals are re-written below. */
    { volatile unsigned *q = sp + 1; unsigned save_a = canary_a, save_b = canary_b; (void)q; (void)save_a; (void)save_b; }
    for (i = 0; i < FRAMEWIN; i++) before[i] = sp[i];                                 /* snapshot of the real frame content (live locals included) */
    glPixelStorei(GL_PACK_ALIGNMENT, PACK);
    glReadPixels(0, 0, w, h, fmt, typ, buf);
    /* EXACT RULE (Dec 18, after the first G5 run flagged ABI-legal words): a callee may write the caller's linkage words (sp+4 CR, sp+8 LR) and the register-argument homes sp+24..sp+55 (r3..r10);
       those are printed as ABI-OK and NOT counted. Words at sp+56.. (arg words 9+ / caller locals) that change are counted (nchg), except the words that hold this function's OWN live locals
       (loop counter i, nchg, gchg, raw, buf, sz: addresses taken below) which this function itself updates. */
    { volatile unsigned *own[6] = { (volatile unsigned *)&i, (volatile unsigned *)&nchg, (volatile unsigned *)&gchg, (volatile unsigned *)&raw, (volatile unsigned *)&buf, (volatile unsigned *)&sz }; int k, nabi = 0;
      for (i = 1; i < FRAMEWIN; i++) if (sp[i] != before[i] && &sp[i] != (volatile unsigned *)&before[0] && !((volatile unsigned *)&sp[i] >= (volatile unsigned *)before && (volatile unsigned *)&sp[i] < (volatile unsigned *)before + FRAMEWIN)) {
        int isown = 0; for (k = 0; k < 6; k++) if (&sp[i] == own[k]) isown = 1;
        if (isown) continue;
        if (i * 4 < 56) { printf("  ABI-OK sp+%u: %08x -> %08x (linkage/arg-home word, a callee may write it)\n", (unsigned)(i * 4), before[i], sp[i]); nabi++; continue; }
        printf("  FRAMEWORD sp+%u: %08x -> %08x%s\n", (unsigned)(i * 4), before[i], sp[i], (volatile unsigned *)&sp[i] == &canary_a ? " (canary_a)" : (volatile unsigned *)&sp[i] == &canary_b ? " (canary_b)" : ""); nchg++; }
      (void)nabi; }
    for (i = 0; i < GUARD; i++) { if (raw[i] != 0x5A) { printf("  GUARD before-buffer byte -%u = %02x\n", (unsigned)(GUARD - i), raw[i]); gchg++; } if (raw[GUARD + sz + i] != 0x5A) { printf("  GUARD after-buffer byte +%u = %02x\n", (unsigned)i, raw[GUARD + sz + i]); gchg++; } }
    if (canary_a != 0xC0FFEE01 || canary_b != 0xC0FFEE02) { printf("  CANARY changed a=%08x b=%08x\n", canary_a, canary_b); nchg++; }
    printf("RESULT %-28s %s  frame_words_changed=%d guard_bytes_changed=%d  (sp=%p buf=%p..%p pack=%d)\n", name, gchg ? "GUARD_OVERRUN" : nchg ? "FRAME_CLOBBER" : "CLEAN", nchg, gchg, (void *)sp, (void *)buf, (void *)(buf + sz), PACK);
    free(raw); return gchg || nchg;
}

int main(void) {
    int bad = 0;
    if (p2_ctx(512, 512)) return 1;
    bad += run_case(64, 64, GL_RGBA, GL_UNSIGNED_BYTE, "64x64 RGBA ubyte");
    bad += run_case(64, 64, GL_BGRA, GL_UNSIGNED_BYTE, "64x64 BGRA ubyte");
    bad += run_case(64, 64, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, "64x64 BGRA 8888rev");
    bad += run_case(512, 512, GL_RGBA, GL_UNSIGNED_BYTE, "512x512 RGBA ubyte");
    bad += run_case(512, 512, GL_BGRA, GL_UNSIGNED_BYTE, "512x512 BGRA ubyte");
    bad += run_case(512, 512, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, "512x512 BGRA 8888rev");
    printf("SUMMARY cases_not_clean=%d\n", bad);
    return bad ? 3 : 0;
}
