uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(mix(u.x, u.y, w.x), step(w.y, u.x), smoothstep(0.1, 0.9, u.y), smoothstep(w.w, w.z, u.x)); }
