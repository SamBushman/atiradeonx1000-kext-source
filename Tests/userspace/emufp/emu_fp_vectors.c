/* emu_fp_vectors.c - native PPC FP ground truth for the EMU-DIFFERENTIAL runner (fork G, Dec 20).
 * For every FP instruction the corpora use, N operand vectors (fixed PRNG, special values mixed in) x 4 FPSCR rounding modes: prints one line
 *   OP RM A B C -> RESULT FPSCR      (all 64-bit hex; unary ops use A or B only; fpscr = low 32 bits of mffs after the op, exceptions cleared before it)
 * build: gcc -O0 -o emu_fp_vectors emu_fp_vectors.c     run: ./emu_fp_vectors [N]  > native_fp.txt
 * The emulator side (emu_fp_replay.py) re-executes the same instruction on the same operands in unicorn and compares result bits and FPSCR. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static u64 st = 0x9e3779b97f4a7c15ULL;
static u64 rnd(void) { st = st * 6364136223846793005ULL + 1442695040888963407ULL; return st >> 11 ^ st << 20; }
static double bits2d(u64 b) { double d; memcpy(&d, &b, 8); return d; }
static u64 d2bits(double d) { u64 b; memcpy(&b, &d, 8); return b; }
static u64 gen(void) {
    static const u64 sp[] = { 0, 0x8000000000000000ULL, 0x3ff0000000000000ULL, 0xbff0000000000000ULL, 0x7ff0000000000000ULL, 0xfff0000000000000ULL, 0x7ff8000000000000ULL, 0xfff8000000000000ULL, 0x7ff4000000000000ULL,
        0x0000000000000001ULL, 0x000fffffffffffffULL, 0x0010000000000000ULL, 0x47efffffe0000000ULL, 0x47f0000000000000ULL, 0x3810000000000000ULL, 0x380fffffe0000000ULL, 0x41dfffffffc00000ULL, 0x41e0000000000000ULL, 0xc1e0000000000000ULL, 0x3fe0000000000000ULL, 0x4330000080000000ULL };
    unsigned k = rnd() % 8; u64 r = rnd();
    if (k == 0) return sp[rnd() % (sizeof sp / sizeof *sp)];
    if (k == 1) { double f = (double)(float)bits2d(r & 0x7fffffffffffffffULL ? r : 1); if (f != f || f > 1e30 || f < -1e30) f = 1.5; return d2bits(f); }   /* single-valued double */
    if (k == 2) return d2bits((double)(long long)(rnd() % 2000001 - 1000000) / 64.0);
    if (k == 3) return (r & 0x800fffffffffffffULL) | ((u64)(1000 + rnd() % 47) << 52);       /* moderate exponents */
    return r;
}
static unsigned long long setrm(int rm) { double d = bits2d((u64)rm); asm volatile("mtfsf 255,%0" :: "f"(d)); return 0; }
static u64 getfpscr(void) { double d; asm volatile("mffs %0" : "=f"(d)); return d2bits(d) & 0xffffffffULL; }
#define OP3(NAME, INS) static u64 NAME(double a, double b, double c, u64 *fp) { double r; asm volatile("mtfsb0 0\n\tmtfsb0 1\n\tmtfsb0 2\n\tmtfsb0 3\n\t" INS " %0,%1,%2,%3" : "=f"(r) : "f"(a), "f"(b), "f"(c)); *fp = getfpscr(); return d2bits(r); }
#define OP2(NAME, INS) static u64 NAME(double a, double b, double c, u64 *fp) { double r; asm volatile("mtfsb0 0\n\tmtfsb0 1\n\tmtfsb0 2\n\tmtfsb0 3\n\t" INS " %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); *fp = getfpscr(); return d2bits(r); }
#define OP1(NAME, INS) static u64 NAME(double a, double b, double c, u64 *fp) { double r; asm volatile("mtfsb0 0\n\tmtfsb0 1\n\tmtfsb0 2\n\tmtfsb0 3\n\t" INS " %0,%1" : "=f"(r) : "f"(b)); *fp = getfpscr(); return d2bits(r); }
OP2(o_fadd, "fadd") OP2(o_fsub, "fsub") OP2(o_fdiv, "fdiv") OP2(o_fadds, "fadds") OP2(o_fsubs, "fsubs") OP2(o_fdivs, "fdivs")
static u64 o_fmul(double a, double b, double c, u64 *fp) { double r; asm volatile("mtfsb0 0\n\tmtfsb0 1\n\tmtfsb0 2\n\tmtfsb0 3\n\tfmul %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); *fp = getfpscr(); return d2bits(r); }
static u64 o_fmuls(double a, double b, double c, u64 *fp) { double r; asm volatile("mtfsb0 0\n\tmtfsb0 1\n\tmtfsb0 2\n\tmtfsb0 3\n\tfmuls %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); *fp = getfpscr(); return d2bits(r); }
OP3(o_fmadd, "fmadd") OP3(o_fmsub, "fmsub") OP3(o_fnmadd, "fnmadd") OP3(o_fnmsub, "fnmsub") OP3(o_fmadds, "fmadds") OP3(o_fmsubs, "fmsubs") OP3(o_fnmadds, "fnmadds") OP3(o_fnmsubs, "fnmsubs")
OP3(o_fsel, "fsel")
OP1(o_frsp, "frsp") OP1(o_fctiw, "fctiw") OP1(o_fctiwz, "fctiwz") OP1(o_fabs, "fabs") OP1(o_fneg, "fneg") OP1(o_fnabs, "fnabs") OP1(o_fmr, "fmr") OP1(o_fres, "fres") OP1(o_frsqrte, "frsqrte") OP1(o_fsqrt, "fsqrt") OP1(o_fsqrts, "fsqrts")
static struct { const char *n; u64 (*f)(double, double, double, u64 *); } ops[] = {
 {"fadd", o_fadd}, {"fsub", o_fsub}, {"fmul", o_fmul}, {"fdiv", o_fdiv}, {"fadds", o_fadds}, {"fsubs", o_fsubs}, {"fmuls", o_fmuls}, {"fdivs", o_fdivs},
 {"fmadd", o_fmadd}, {"fmsub", o_fmsub}, {"fnmadd", o_fnmadd}, {"fnmsub", o_fnmsub}, {"fmadds", o_fmadds}, {"fmsubs", o_fmsubs}, {"fnmadds", o_fnmadds}, {"fnmsubs", o_fnmsubs},
 {"fsel", o_fsel}, {"frsp", o_frsp}, {"fctiw", o_fctiw}, {"fctiwz", o_fctiwz}, {"fabs", o_fabs}, {"fneg", o_fneg}, {"fnabs", o_fnabs}, {"fmr", o_fmr},
 {"fres", o_fres}, {"frsqrte", o_frsqrte}, {"fsqrt", o_fsqrt}, {"fsqrts", o_fsqrts} };
int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 400;
    for (unsigned o = 0; o < sizeof ops / sizeof *ops; o++)
        for (int i = 0; i < n; i++) {
            u64 A = gen(), B = gen(), C = gen();
            for (int rm = 0; rm < 4; rm++) {
                u64 fp, r; setrm(rm); r = ops[o].f(bits2d(A), bits2d(B), bits2d(C), &fp);
                printf("%s %d %016llx %016llx %016llx -> %016llx %08llx\n", ops[o].n, rm, A, B, C, r, fp);
            }
        }
    return 0;
}
