uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (float f = 0.0; f < u.x; f += 1.0) s += u.y; gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0); }
