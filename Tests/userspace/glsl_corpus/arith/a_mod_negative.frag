uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(mod(u.x, 0.5)*2.0, fract(u.x), mod(-u.y, 0.25)*4.0, floor(u.x)*-0.5); }
