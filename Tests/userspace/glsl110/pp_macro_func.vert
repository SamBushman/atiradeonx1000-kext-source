#define ADD(a, b) ((a) + (b))
#define MUL(a, b) ((a) * (b))
#define SQ(x) MUL(x, x)
#define EMPTY()
#define TWO(a, b) a b
void main() { gl_Position = vec4(ADD(1.0, 2.0), SQ(3.0), ADD(SQ(2.0), MUL(1.0, 5.0)), 1.0 EMPTY()); }
