struct R { float a; vec2 b; }; R mk(const in float k) { R r; r.a = k; r.b = vec2(k * 2.0, k * 3.0); return r; }
void main(){ R r = mk(0.1); gl_FragColor = vec4(r.a, r.b, 1.0); }
