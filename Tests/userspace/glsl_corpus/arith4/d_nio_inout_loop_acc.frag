uniform vec4 u; void acc(inout vec3 s, float k) { s += vec3(k, k * 0.5, 0.0); }
void main(){ vec3 s = vec3(0.0); for (int i = 0; i < 4; i++) acc(s, u.x * float(i)); gl_FragColor = vec4(s, 1.0); }
