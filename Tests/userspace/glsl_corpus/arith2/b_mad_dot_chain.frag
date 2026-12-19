uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; s += dot(u, w); s += dot(u.xyz, w.zyx); s = s*s + u.x*w.x - w.y; gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0); }
