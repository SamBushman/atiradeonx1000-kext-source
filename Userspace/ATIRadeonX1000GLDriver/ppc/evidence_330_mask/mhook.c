/* mhook.c - issue #330/#332: log every malloc / calloc / realloc / free of the default zone (size, result, caller) to the file named by $MLOG, one line each, unbuffered.
 *   DYLD_INSERT_LIBRARIES=./mhook.dylib MLOG=file ... ; hooks the default zone's function pointers in a constructor. */
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <malloc/malloc.h>
static malloc_zone_t *Z; static int fd = -1, busy;
static void *(*om)(malloc_zone_t *, size_t), *(*oc)(malloc_zone_t *, size_t, size_t), *(*orr)(malloc_zone_t *, void *, size_t); static void (*of)(malloc_zone_t *, void *);
static void hex(char *p, unsigned long v, int *n) { char t[16]; int k = 0; if (!v) t[k++] = '0'; while (v) { t[k++] = "0123456789abcdef"[v & 15]; v >>= 4; } while (k) p[(*n)++] = t[--k]; }
static void log4(char op, unsigned long a, unsigned long b, unsigned long lr) { char l[96]; int n = 0; if (fd < 0 || busy) return; busy = 1; l[n++] = op; l[n++] = ' '; hex(l, a, &n); l[n++] = ' '; hex(l, b, &n); l[n++] = ' '; hex(l, lr, &n); l[n++] = '\n'; write(fd, l, n); busy = 0; }
static void *hm(malloc_zone_t *z, size_t s) { void *r = om(z, s); log4('m', s, (unsigned long)r, (unsigned long)__builtin_return_address(0)); return r; }
static void *hc(malloc_zone_t *z, size_t n, size_t s) { void *r = oc(z, n, s); log4('c', n * s, (unsigned long)r, (unsigned long)__builtin_return_address(0)); return r; }
static void *hr(malloc_zone_t *z, void *p, size_t s) { void *r = orr(z, p, s); log4('r', s, (unsigned long)r, (unsigned long)p); return r; }
static void hf(malloc_zone_t *z, void *p) { log4('f', 0, (unsigned long)p, (unsigned long)__builtin_return_address(0)); of(z, p); }
__attribute__((constructor)) static void init(void) { const char *f = getenv("MLOG"); if (!f) return; fd = open(f, O_WRONLY | O_CREAT | O_TRUNC, 0644); Z = malloc_default_zone(); om = Z->malloc; oc = Z->calloc; orr = Z->realloc; of = Z->free; Z->malloc = hm; Z->calloc = hc; Z->realloc = hr; Z->free = hf; }
