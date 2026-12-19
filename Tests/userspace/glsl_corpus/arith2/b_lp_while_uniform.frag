uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; float k = 0.0; while (k < u.x) { s += u.y; k += 1.0; } gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0); }
