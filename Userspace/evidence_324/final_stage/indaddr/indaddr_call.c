/* indaddr_call.c (fork G, Dec 19, #374): dlopen a libGLProgrammability image and call
   TPPStreamCompiler::IndirectAddressHandler(ParseOperand**, ParseOperand**, int) with extraOperandCount N = 0..40.
   All operand nodes are zeroed 0x20-byte objects (+0xc == 0), so the n-operand handler only walks the array; the pointers copied into the
   (alloca'd) buffer and written back must equal the originals. The stock moves SP (stwux); a fixed-frame emulation overlaps/lies below SP for large N.
   usage: indaddr_call IMAGE.dylib [N]  (one N only: run each N in its own process, a crash then shows which N)   -> one line per N: ok / MISMATCH ... and a summary line `bad=K of 41` */
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* build: gcc -std=gnu99 */
typedef int (*fn_t)(void *, void **, void **, int);
int main(int argc, char **argv) {
    void *h = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen failed: %s\n", dlerror()); return 2; }
    fn_t f = (fn_t)dlsym(h, "_ZN17TPPStreamCompiler22IndirectAddressHandlerEPP12ParseOperandS2_i");
    if (!f) f = (fn_t)dlsym(h, "__ZN17TPPStreamCompiler22IndirectAddressHandlerEPP12ParseOperandS2_i");
    if (!f) { printf("dlsym failed\n"); return 3; }
    setvbuf(stdout, NULL, _IONBF, 0);
    int bad = 0;
    int lo = argc > 2 ? atoi(argv[2]) : 0, hi = argc > 2 ? lo : 40;
    for (int n = lo; n <= hi; n++) {
        void *thisobj = calloc(1, 0x400);
        void *nodes[64]; void *arr[64]; void *p1;
        for (int i = 0; i < n + 1; i++) nodes[i] = calloc(1, 0x20);
        p1 = nodes[0];
        for (int i = 0; i < n; i++) arr[i] = nodes[i + 1];
        f(thisobj, &p1, arr, n);
        int ok = (p1 == nodes[0]);
        int first = -1;
        for (int i = 0; i < n; i++) if (arr[i] != nodes[i + 1]) { ok = 0; if (first < 0) first = i; }
        if (ok) printf("N=%2d ok\n", n);
        else { bad++; printf("N=%2d MISMATCH p1 %s first_bad_elem %d got %p want %p\n", n, p1 == nodes[0] ? "ok" : "BAD", first, first >= 0 ? arr[first] : 0, first >= 0 ? nodes[first + 1] : 0); }
    }
    printf("bad=%d of %d\n", bad, hi - lo + 1);
    return 0;
}
