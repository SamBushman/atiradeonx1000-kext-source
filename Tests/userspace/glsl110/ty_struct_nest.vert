struct In { vec2 a; float b[2]; };
struct Out { In i; vec3 c; mat2 m; In arr[2]; };
uniform Out uo;
void main() {
  Out o = uo; o.i.a = vec2(1.0); o.i.b[1] = 2.0; o.arr[1].a.y = 3.0; o.c.xz = o.i.a;
  Out p = o; if (p == o) o.c = vec3(0.0); if (p != uo) o.c = vec3(1.0);
  gl_Position = vec4(o.i.a, o.arr[1].b[0], o.m[1][1]) + vec4(o.c, 0.0);
}
