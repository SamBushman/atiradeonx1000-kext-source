#if (1 | 2) == 3 && (1 ^ 3) == 2 && (7 & 3) == 3 && (1 << 2) == 4 && (8 >> 1) == 4 && (8 / 2) == 4 && (9 % 4) == 1
#define A 1
#endif
#if +1 && -1 && ~0 && !0 && (3 - 1) == 2 && (2 * 3) == 6
#define B 2
#endif
#if (1 || 0) && !(0 && 1) && (2 < 3) && (3 > 2) && (2 <= 2) && (3 >= 3) && (1 != 2) && (2 == 2)
#define C 3
#endif
#if 1 ? 0 : 1
#define D 4
#else
#define D 5
#endif
void main() { gl_Position = vec4(float(A + B + C + D)); }
