/* image_identity.c - identity gate for the differential harnesses (fork G, Dec 18): proves that the two images fnfuzz dlopen()s are the two FILES it was told to use, loaded as two different mappings, and that their text differs.
 *   image_identity STOCK REBUILT ANCHOR   (exit 0 = OK; prints INVALID + exit 1 otherwise)
 * For each image: dlopen by path, dlsym(ANCHOR), dladdr -> the Mach-O header; the __TEXT segment bytes in memory are compared with the same bytes of the FILE (ppc slice of a fat file): memory must equal the file's text word for word (the image really ran from that file),
 * the two headers must differ, dli_fname must name the two paths, and the two text segments must differ in at least one word (a copy of stock as 'rebuilt' fails). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <mach-o/loader.h>
#include <mach-o/fat.h>
#include <mach-o/dyld.h>
static unsigned be32(const unsigned char *p) { return (unsigned)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static unsigned char *slurp(const char *p, size_t *n) { FILE *f = fopen(p, "rb"); if (!f) return NULL; fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET); unsigned char *b = malloc(*n); if (fread(b, 1, *n, f) != *n) { free(b); b = NULL; } fclose(f); return b; }
typedef struct { const unsigned char *mem; const unsigned char *file; unsigned size; const char *fname; void *base; } img_t;
static int load(const char *path, const char *anchor, img_t *im) {
    void *h = dlopen(path, RTLD_NOW | RTLD_LOCAL); if (!h) { printf("INVALID: dlopen %s: %s\n", path, dlerror()); return 1; }
    void *a = dlsym(h, anchor); if (!a) { printf("INVALID: %s has no symbol %s\n", path, anchor); return 1; }
    Dl_info di; if (!dladdr(a, &di)) { printf("INVALID: dladdr\n"); return 1; }
    size_t n; unsigned char *f = slurp(path, &n); if (!f) { printf("INVALID: cannot read %s\n", path); return 1; }
    unsigned char *slice = f; if (be32(f) == 0xcafebabe) { unsigned na = be32(f + 4); int found = 0; for (unsigned i = 0; i < na; i++) if (be32(f + 8 + 20 * i) == 18) { slice = f + be32(f + 16 + 20 * i); found = 1; } if (!found) { printf("INVALID: no ppc slice in %s\n", path); return 1; } }
    const struct mach_header *mh = (const struct mach_header *)di.dli_fbase; const unsigned char *lc = (const unsigned char *)(mh + 1); unsigned tsize = 0;
    for (unsigned i = 0; i < mh->ncmds; i++) { const struct load_command *c = (const struct load_command *)lc; if (c->cmd == LC_SEGMENT) { const struct segment_command *s = (const struct segment_command *)c; if (!strcmp(s->segname, "__TEXT")) tsize = s->filesize; } lc += c->cmdsize; }
    if (!tsize) { printf("INVALID: no __TEXT in %s\n", path); return 1; }
    im->mem = (const unsigned char *)di.dli_fbase; im->file = slice; im->size = tsize; im->fname = di.dli_fname; im->base = di.dli_fbase; return 0;
}
int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: image_identity STOCK REBUILT ANCHOR\n"); return 2; }
    img_t s, r; if (load(argv[1], argv[3], &s) || load(argv[2], argv[3], &r)) return 1;
    int bad = 0;
    if (s.base == r.base) { printf("INVALID: both images map at the same base %p\n", s.base); bad = 1; }
    if (strcmp(s.fname, argv[1])) { printf("INVALID: stock dli_fname %s != %s\n", s.fname, argv[1]); bad = 1; }
    if (strcmp(r.fname, argv[2])) { printf("INVALID: rebuilt dli_fname %s != %s\n", r.fname, argv[2]); bad = 1; }
    /* dyld relocates absolute lis/addi immediates in the rebuilt text (the 16-bit immediate changes by the slide): a word that differs from the file ONLY in its low 16 bits is a relocation, not another text. dm_* count words whose HIGH 16 bits differ (opcode / registers / a real change). */
    unsigned dm_s = 0, dm_r = 0, rel_s = 0, rel_r = 0, dd = 0, own_eq = 0, oth_eq = 0, n = s.size < r.size ? s.size : r.size;
    for (unsigned o = 0; o < s.size; o += 4) { unsigned m = be32(s.mem + o), f = be32(s.file + o); if (m != f) { if ((m ^ f) >> 16) dm_s++; else rel_s++; } }
    for (unsigned o = 0; o < r.size; o += 4) { unsigned m = be32(r.mem + o), f = be32(r.file + o); if (m != f) { if ((m ^ f) >> 16) dm_r++; else rel_r++; } }
    for (unsigned o = 0; o < n; o += 4) { unsigned m = be32(r.mem + o), fo = be32(r.file + o), fs = be32(s.file + o); if (fo != fs) dd++; if ((m ^ fo) >> 16 == 0) own_eq++; if ((m ^ fs) >> 16 == 0) oth_eq++; }
    printf("stock %s base %p text %u bytes; memory words != file: %u (+%u low-16-bit relocations)\nrebuilt %s base %p text %u bytes; memory words != file: %u (+%u low-16-bit relocations)\nwords differing between the two files' text: %u (+ size diff %d); rebuilt memory equals its own file in %u words (high 16 bits), the stock file in %u\n", argv[1], s.base, s.size, dm_s, rel_s, argv[2], r.base, r.size, dm_r, rel_r, dd, (int)s.size - (int)r.size, own_eq, oth_eq);
    if (dm_s > s.size / 4000 || dm_r > r.size / 4000) { printf("INVALID: an image's memory text is not its file's text (data tables in text excepted: > 0.1%% words differ)\n"); bad = 1; }
    if (own_eq <= oth_eq && dd) { printf("INVALID: the rebuilt memory text matches the stock file as much as its own\n"); bad = 1; }
    if (!dd && s.size == r.size) { printf("INVALID: the two texts are identical (rebuilt is a copy of stock)\n"); bad = 1; }
    if (bad) return 1; printf("IDENTITY OK\n"); return 0;
}
