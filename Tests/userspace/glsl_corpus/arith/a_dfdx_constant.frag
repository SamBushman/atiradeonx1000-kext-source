uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(dFdx(u.x)+0.25, dFdy(u.x)+0.5, fwidth(u.x)+0.75, 1.0); }
