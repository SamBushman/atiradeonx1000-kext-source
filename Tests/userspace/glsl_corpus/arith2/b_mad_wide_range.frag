uniform vec4 u; uniform vec4 w;
void main(){ float s = u.x*10000.0 + u.y; s = s*0.0001; s = s - u.x; gl_FragColor = vec4(s*10000.0, 0.0, 0.0, 1.0); }
