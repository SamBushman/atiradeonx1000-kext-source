uniform float u;
void main() { float a = 1.0, b = 2.0; float c = (a = 3.0, b = 4.0, a + b); bool t = true; float d = t ? a : b; int e = 1; e = (e++, e + 1); gl_Position = vec4(c, d, float(e), (a, b)); }
