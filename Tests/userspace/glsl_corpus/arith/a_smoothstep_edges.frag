uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(smoothstep(w.x, w.y, u.x), smoothstep(w.x, w.y, u.y), smoothstep(w.x, w.y, u.z), smoothstep(w.x, w.y, u.w)); }
