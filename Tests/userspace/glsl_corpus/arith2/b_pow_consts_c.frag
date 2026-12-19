uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(pow(u.y, 0.75), pow(u.z, 8.0), pow(u.w, 2.5), pow(u.z, 0.1)); }
