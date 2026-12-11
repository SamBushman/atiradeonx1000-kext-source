// ehdrv.cc - #325 behavioural test of the C++ landing pads of libGLProgrammability's statically linked libstdc++ functions.
// usage: ehdrv LIB TABLE [KEYFILTER]   TABLE: first line "PPParserCreate <hex nm address>", then "<KEY> <hex nm address>" for each function.
// Every function is called inside try/catch with the k-th malloc forced to fail (k = 0, 1, 2 ... until no malloc is left to fail); each (function, k) runs in its own
// forked child so that a crash is a result, not the end of the run.  One line per case: what was thrown (type, what()) or the return value / string contents, or the signal.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <exception>
#include <typeinfo>
#include <stdexcept>
#include <map>
#include <string>
extern "C" void oom_arm(int skip);
static char *base; static std::map<std::string, unsigned long> tab; static unsigned long ppc;
static void *fn(const char *k) { std::map<std::string, unsigned long>::iterator i = tab.find(k); if (i == tab.end()) { printf("no key %s\n", k); exit(3); } return base + (i->second - ppc); }
typedef void (*pstr)(const char *);
typedef struct { char *p; } S;                 // a std::string (one pointer to the representation; the data follows the 12-byte header)
static char alloc_dummy[8];
static void show_str(const char *tag, S *s) { printf("%s[%s] ", tag, s && s->p ? s->p : "(null)"); }
#define ARGS_STR "abcdef"
static S mk(const char *c) { S s; typedef void (*ctor)(S *, const char *, void *); ((ctor)fn("ctor_cstr"))(&s, c, alloc_dummy); return s; }
static int run(const char *key, int k) {
    oom_arm(-1 + 0); // disarm
    // build inputs before arming
    S a = mk(ARGS_STR), b = mk("xyz");
    S r; r.p = 0; char retslot[16]; memset(retslot, 0, sizeof retslot);
    oom_arm(k);
    try {
        if (!strncmp(key, "throw_", 6)) { ((pstr)fn(key))("message"); printf("returned "); }
        else if (!strcmp(key, "mutate")) { typedef void (*f)(S *, unsigned, unsigned, unsigned); ((f)fn(key))(&a, 2, 1, 40); show_str("a", &a); }
        else if (!strcmp(key, "copy")) { typedef void (*f)(S *, S *, void *); S t; f g = (f)fn(key); g(&t, &a, alloc_dummy); show_str("t", &t); }
        else if (!strcmp(key, "copy_sub")) { typedef void (*f)(S *, S *, unsigned, unsigned); S t; ((f)fn(key))(&t, &a, 1, 3); show_str("t", &t); }
        else if (!strcmp(key, "reserve")) { typedef void (*f)(S *, unsigned); ((f)fn(key))(&a, 300); show_str("a", &a); }
        else if (!strcmp(key, "assign")) { typedef S *(*f)(S *, S *); S *x = ((f)fn(key))(&a, &b); show_str("a", x); }
        else if (!strcmp(key, "s_create")) { typedef void *(*f)(unsigned, void *); void *x = ((f)fn(key))(40, alloc_dummy); printf("rep %s ", x ? "ok" : "null"); }
        else if (!strcmp(key, "m_destroy")) { typedef void *(*f)(unsigned, void *); typedef void (*d)(void *, void *); void *x = ((f)fn("s_create"))(40, alloc_dummy); ((d)fn(key))(x, alloc_dummy); printf("destroyed "); }
        else if (!strcmp(key, "plus_pc")) { typedef void (*f)(void *, const char *, S *); ((f)fn(key))(retslot, "pq", &a); show_str("r", (S *)retslot); }
        else if (!strcmp(key, "plus_cs")) { typedef void (*f)(void *, int, S *); ((f)fn(key))(retslot, 'q', &a); show_str("r", (S *)retslot); }
        else if (!strcmp(key, "plus_ss")) { typedef void (*f)(void *, S *, S *); ((f)fn(key))(retslot, &a, &b); show_str("r", (S *)retslot); }
        else if (!strncmp(key, "repl", 4)) { typedef void *(*f)(S *, char *, char *, const char *, const char *); f g = (f)fn(key); g(&a, a.p + 1, a.p + 3, "XYZW", "XYZW" + 4); show_str("a", &a); }
        else if (!strcmp(key, "opnew")) { typedef void *(*f)(unsigned); void *x = ((f)fn(key))(64); printf("p %s ", x ? "ok" : "null"); }
        else if (!strcmp(key, "opnewa")) { typedef void *(*f)(unsigned); void *x = ((f)fn(key))(64); printf("p %s ", x ? "ok" : "null"); }
        else if (!strcmp(key, "dalloc")) { typedef void *(*f)(unsigned); void *x = ((f)fn(key))(40); printf("p %s ", x ? "ok" : "null"); }
        else if (!strcmp(key, "calloc_char")) { typedef void *(*f)(void *, unsigned, const void *); void *x = ((f)fn(key))(alloc_dummy, 40, 0); printf("p %s ", x ? "ok" : "null"); }
        else if (!strcmp(key, "logic_ctor")) { typedef void (*f)(void *, S *); char o[16]; memset(o, 0, 16); ((f)fn(key))(o, &a); printf("constructed "); }
        else if (!strcmp(key, "runtime_ctor")) { typedef void (*f)(void *, S *); char o[16]; memset(o, 0, 16); ((f)fn(key))(o, &a); printf("constructed "); }
        else if (!strcmp(key, "set_new_handler")) { typedef void *(*f)(void *); void *o = ((f)fn(key))((void *)0x1000); ((f)fn(key))(o); printf("old %p ", o); }
        else if (!strcmp(key, "set_terminate")) { typedef void *(*f)(void *); void *o = ((f)fn(key))((void *)0x1000); ((f)fn(key))(o); printf("set "); }
        else if (!strcmp(key, "set_unexpected")) { typedef void *(*f)(void *); void *o = ((f)fn(key))((void *)0x1000); ((f)fn(key))(o); printf("set "); }
        else if (!strcmp(key, "opnew_h")) { typedef void *(*f)(void *); typedef void *(*g)(unsigned); ((f)fn("set_new_handler"))(fn("throw_logic")); void *x = ((g)fn("opnew"))(64); printf("p %s ", x ? "ok" : "null"); }
        else if (!strcmp(key, "opnew_h2")) { typedef void *(*f)(void *); typedef void *(*g)(unsigned); ((f)fn("set_new_handler"))(fn("throw_runtime")); void *x = ((g)fn("opnewa"))(64); printf("p %s ", x ? "ok" : "null"); }
        else if (!strcmp(key, "term_throw")) { typedef void *(*f)(void *); typedef void *(*g)(unsigned); ((f)fn("set_terminate"))(fn("throw_logic")); void *x = ((g)fn("opnew"))(64); printf("p %s ", x ? "ok" : "null"); }
        else if (!strcmp(key, "unexp_throw")) { typedef void *(*f)(void *); typedef void *(*g)(unsigned); ((f)fn("set_unexpected"))(fn("throw_runtime")); ((f)fn("set_new_handler"))(fn("throw_logic")); void *x = ((g)fn("opnew"))(64); printf("p %s ", x ? "ok" : "null"); }
        else { printf("unknown key %s\n", key); return 3; }
    } catch (std::exception &e) { printf("EXC %s '%s'", typeid(e).name(), e.what()); }
    catch (...) { printf("EXC other"); }
    printf("\n");
    return 0;
}
int main(int argc, char **argv) {
    void *h = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); if (!h) { puts(dlerror()); return 2; }
    FILE *t = fopen(argv[2], "r"); char nm[128]; unsigned long ad;
    while (fscanf(t, "%127s %lx", nm, &ad) == 2) { if (!strcmp(nm, "PPParserCreate")) ppc = ad; else tab[nm] = ad; }
    base = (char *)dlsym(h, "PPParserCreate"); if (!base || !ppc) { puts("no base"); return 2; }
    void (*init)(void) = (void (*)(void))dlsym(h, "ShInitialize"); if (init) init();
    const char *only = argc > 3 ? argv[3] : 0;
    if (argc > 4) { int r = run(argv[3], atoi(argv[4])); fflush(stdout); return r; }
    for (std::map<std::string, unsigned long>::iterator i = tab.begin(); i != tab.end(); ++i) {
        const char *key = i->first.c_str();
        if (!strcmp(key, "ctor_cstr") || (only && strcmp(only, key))) continue;
        for (int k = 0; k < 12; k++) {
            printf("%s k=%d: ", key, k); fflush(stdout);
            int p[2]; pipe(p);
            pid_t c = fork();
            if (c == 0) { close(p[0]); dup2(p[1], 1); dup2(p[1], 2); int r = run(key, k); fflush(stdout); _exit(r); }
            close(p[1]); char buf[512]; int n = 0, m; while ((m = read(p[0], buf + n, sizeof buf - 1 - n)) > 0) n += m; buf[n] = 0; close(p[0]);
            int st; waitpid(c, &st, 0);
            // strip addresses that differ between images
            for (char *q = buf; *q; q++) if (*q == '\n' && q[1]) *q = ' ';
            if (WIFSIGNALED(st)) printf("%s SIGNAL %d\n", buf, WTERMSIG(st)); else printf("%s exit %d\n", buf, WEXITSTATUS(st));
            // stop sweeping once the injected failure did not happen (the case ran to completion without OOM message)
            if (!strstr(buf, "OOM injected") && k > 1) { break; }
        }
    }
    return 0;
}
