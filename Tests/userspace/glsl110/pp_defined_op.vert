#define FOO
#if defined(FOO) && !defined BAR && defined ( FOO )
#define OK 1
#endif
#if defined
#endif
void main() { gl_Position = vec4(float(OK)); }
