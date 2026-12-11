varying float acc; uniform vec4 pal[3];
void main() { vec4 c = vec4(0.0); for (int i = 0; i < 3; i++) { if (acc > float(i)) c += pal[i]; else discard; } gl_FragColor = c; }
