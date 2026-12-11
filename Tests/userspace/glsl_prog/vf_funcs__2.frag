varying vec3 n;
vec3 xf(vec3 v) { return v * 0.5; }
void side(inout vec3 o) { o = normalize(o); }
void main() { vec3 q = xf(n); side(q); gl_FragColor = vec4(q, 1.0); }
