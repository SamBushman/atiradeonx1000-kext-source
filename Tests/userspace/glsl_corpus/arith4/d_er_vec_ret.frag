uniform vec4 u; vec3 f(float x) { if (x < 0.5) return vec3(x, 0.5, 1.0); return vec3(1.0); }
void main(){ gl_FragColor = vec4(f(u.x), f(0.9).y); }
