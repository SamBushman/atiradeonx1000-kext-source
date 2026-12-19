uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(min(u.x, w.x), max(u.x, w.y), clamp(u.z, 0.2, 0.9), clamp(u.y, w.y, w.z)); }
