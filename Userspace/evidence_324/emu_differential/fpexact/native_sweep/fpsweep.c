/* fpsweep.c - native fres / frsqrte sweep on the G5 (Fork G, Dec 20). Output: op rm inbits -> outbits fpscr   (inbits/outbits 64-bit hex of the double) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64; typedef unsigned int u32;
static u32 st = 12345;
static u32 rnd(void) { st = st * 1664525u + 1013904223u; return st; }
union D { double d; u64 u; };
static void setrm(int rm) { switch (rm) { case 0: asm volatile("mtfsfi 7,0"); break; case 1: asm volatile("mtfsfi 7,1"); break; case 2: asm volatile("mtfsfi 7,2"); break; default: asm volatile("mtfsfi 7,3"); } }
static u32 getfpscr(void) { union D x; asm volatile("mffs %0" : "=f"(x.d)); return (u32)x.u; }
static void one(int op, int rm, u64 in) {
    union D a, r; a.u = in; double x = a.d, y;
    asm volatile("mtfsb0 24; mtfsb0 25; mtfsb0 26; mtfsb0 27; mtfsb0 28" ::: "memory");   /* clear VE OE UE ZE XE enables: no traps */
    setrm(rm); asm volatile("mtfsfi 0,0; mtfsfi 1,0; mtfsfi 2,0; mtfsfi 3,0; mtfsfi 4,0; mtfsfi 5,0; mtfsfi 6,0");
    if (op == 0) asm volatile("fres %0,%1" : "=f"(y) : "f"(x)); else asm volatile("frsqrte %0,%1" : "=f"(y) : "f"(x));
    u32 f = getfpscr(); r.d = y; setrm(0);
    printf("%s %d %016llx -> %016llx %08x\n", op ? "frsqrte" : "fres", rm, in, r.u, f);
}
int main(void) {
    static const u64 spec[] = { 0x0000000000000000ULL, 0x8000000000000000ULL, 0x7ff0000000000000ULL, 0xfff0000000000000ULL, 0x7ff8000000000000ULL, 0x7ff4000000000000ULL, 0xfff8000000000000ULL,
        0x0000000000000001ULL, 0x000fffffffffffffULL, 0x8000000000000001ULL, 0x0010000000000000ULL, 0x7fefffffffffffffULL, 0xffefffffffffffffULL, 0x3ff0000000000000ULL, 0xbff0000000000000ULL };
    for (int op = 0; op < 2; op++) {
        for (unsigned s = 0; s < sizeof spec / sizeof spec[0]; s++) for (int rm = 0; rm < 4; rm++) one(op, rm, spec[s]);
        static const unsigned ex[] = { 0x3ff, 0x400, 0x001, 0x002, 0x3fd, 0x3fe, 0x401, 0x7fc, 0x7fd, 0x7fe, 0x1fe, 0x1ff, 0x200, 0x7fa };
        for (unsigned ei = 0; ei < sizeof ex / sizeof ex[0]; ei++) {
            unsigned e = ex[ei];
            if (e == 0x3ff || e == 0x400) {
                for (unsigned top = 0; top < 16384; top++) one(op, 0, ((u64)e << 52) | ((u64)top << 38));
                for (unsigned g = 0; g < 64; g++) for (int k = 0; k < 64; k++) { u64 m = ((u64)g << 46) | (((u64)rnd() << 32 | rnd()) & ((1ULL << 46) - 1)); one(op, 0, ((u64)e << 52) | m); }
                for (unsigned top = 0; top < 16384; top += 64) for (int rm = 1; rm < 4; rm++) one(op, rm, ((u64)e << 52) | ((u64)top << 38) | (rnd() & 0x3fffffff));
            } else {
                for (unsigned top = 0; top < 16384; top += 16) one(op, 0, ((u64)e << 52) | ((u64)top << 38));
                for (int k = 0; k < 64; k++) one(op, 0, ((u64)e << 52) | (((u64)rnd() << 32 | rnd()) & 0xfffffffffffffULL));
            }
        }
        /* negative inputs and random doubles */
        for (int k = 0; k < 256; k++) { u64 m = (((u64)rnd() << 32) | rnd()) | 0x8000000000000000ULL; one(op, 0, m); }
        for (int k = 0; k < 2048; k++) { u64 m = (((u64)rnd() << 32) | rnd()) & 0x7fffffffffffffffULL; one(op, 0, m); }
    }
    return 0;
}
