uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; int k = 0; do { s += u.y; k++; } while (k < 4); gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0); }
