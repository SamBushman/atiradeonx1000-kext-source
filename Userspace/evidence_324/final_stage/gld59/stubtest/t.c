int callee(int x) __attribute__((noinline));
int callee(int x){ volatile int y = x*2+1; return y+x*0+0; }
int caller(int a) __attribute__((noinline));
int caller(int a){ int p = callee(a); int q = callee(a+1); return p*100+q; }
