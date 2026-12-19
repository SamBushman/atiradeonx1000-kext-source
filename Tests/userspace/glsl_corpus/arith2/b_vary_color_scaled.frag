uniform vec4 u;
void main(){ gl_FragColor = gl_Color*u.x + vec4(u.y); }
