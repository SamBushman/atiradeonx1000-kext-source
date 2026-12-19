uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(pow(u.w, 1.5), pow(u.y, 4.0), pow(u.z, -1.0)*0.5, pow(u.x, 0.3)); }
