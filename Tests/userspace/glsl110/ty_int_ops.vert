uniform int ui; uniform ivec4 uv;
void main() {
  int a = ui * 3 + ui / 2 - ui; int b = -a; a++; --b; a += 2; b *= 3; a -= 1; b /= 2;
  bool c = a < b || a > b && a <= b ^^ a >= b; bool d = a == b; bool e = a != b; bool f = !c;
  ivec4 w = uv * 2 + uv; w.x++; ivec4 z = ivec4(ivec2(1), 3, 4) / ivec4(2);
  gl_Position = vec4(float(a), float(b), float(c), float(d)) + vec4(w) + vec4(z) + vec4(float(e), float(f), 0.0, 0.0);
}
