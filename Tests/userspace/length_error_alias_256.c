#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <mach-o/dyld.h>
typedef void (*ctor_t)(void *, void *);
static unsigned long slide_of(const char *p) {
    for (unsigned j = 0; j < _dyld_image_count(); j++) if (!strcmp(_dyld_get_image_name(j), p)) return (unsigned long)_dyld_get_image_vmaddr_slide(j);
    return 0;
}
/* reproduce trial 255: text._M_p = this+4, so the rep's refcount word (rep-4 = this+0) is the vptr slot the constructor stores first */
static void run(const char *tag, ctor_t f) {
    static unsigned buf[64] __attribute__((aligned(16)));
    memset(buf, 0, sizeof buf);
    unsigned *this_ = buf + 8; unsigned *text = buf + 24;
    this_[-2] = 0x15; this_[-1] = 0;      /* rep: length, capacity (refcount = this_[0]) */
    this_[0] = 0x13;                       /* refcount before the call (overwritten by the vptr store) */
    this_[1] = (unsigned)(this_ + 1);      /* the string data pointer = this+4 */
    text[0] = (unsigned)(this_ + 1);       /* text._M_p aliases this+4 */
    unsigned before = this_[1];
    f(this_, text);
    printf("%-8s vptr=%08x  this+4 before=%08x after=%08x  -> %s\n", tag, this_[0], before, this_[1], this_[1] == before ? "SHARED (refcount>=0: rep reused)" : "CLONED (refcount<0 = leaked: new heap rep)");
}
static void direct(unsigned rc) {   /* libstdc++ copy ctor alone on the same aliased layout, refcount word preset (no image code involved) */
    static unsigned buf[64] __attribute__((aligned(16))); memset(buf, 0, sizeof buf);
    unsigned *this_ = buf + 8, *text = buf + 24; this_[-2] = 0x15; this_[0] = rc; this_[1] = (unsigned)(this_ + 1); text[0] = (unsigned)(this_ + 1);
    void (*cp)(void *, void *) = (void (*)(void *, void *))dlsym(RTLD_DEFAULT, "_ZNSsC1ERKSs"); unsigned b = this_[1];
    cp(this_ + 1, text); printf("direct   refcount=%08x -> %s\n", rc, this_[1] == b ? "SHARED" : "CLONED");
}
int main(int c, char **v) {
    void *hs = dlopen(v[1], RTLD_NOW | RTLD_LOCAL), *hr = dlopen(v[2], RTLD_NOW | RTLD_LOCAL);
    if (!hs || !hr) { printf("dlopen failed\n"); return 1; }
    run("stock", (ctor_t)(slide_of(v[1]) + 0x97c17d3cUL - 0));      /* stock vmaddr slide 0: absolute 0x97c17d3c */
    run("rebuilt", (ctor_t)(slide_of(v[2]) + strtoul(v[3], 0, 16)));
    direct(0xa7b7dea8); direct(0x006ec2b8); direct(0x13);
    direct(0xa7b7dea8); direct(0x006ec2b8); direct(0x13);
    return 0;
}
