#define X 3
#if X == 1
#define R 1
#elif X == 2
#define R 2
#elif X == 3
#define R 3
#else
#define R 4
#endif
#ifdef R
#ifndef Q
#undef R
#define R 9
#endif
#endif
void main() { gl_Position = vec4(float(R)); }
