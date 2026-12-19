uniform vec4 u; uniform vec4 w;
void main(){ if (u.x > 0.5) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }
