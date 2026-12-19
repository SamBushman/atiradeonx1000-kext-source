struct P { vec3 p; float w; }; void setm(out vec3 v) { v = vec3(0.1, 0.2, 0.3); }
void main(){ P a; a.w = 0.5; setm(a.p); gl_FragColor = vec4(a.p.xy, a.p.z + a.w, 1.0); }
