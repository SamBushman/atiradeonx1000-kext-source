#if 0x1F == 31 && 010 == 8 && 0XaB == 171 && 0 == 00
#define N 1
#endif
#if 4294967295 > 0 || 1
#define M 2
#endif
void main() { gl_Position = vec4(float(N + M)); }
