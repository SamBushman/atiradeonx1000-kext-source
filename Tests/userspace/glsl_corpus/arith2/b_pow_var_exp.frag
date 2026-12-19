uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(pow(u.x, w.x), pow(u.y, w.y), pow(u.z, w.z), pow(u.w, w.w)); }
