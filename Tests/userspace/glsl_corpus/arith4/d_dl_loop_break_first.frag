uniform vec4 u;
void main(){ for (int i = 0; i < 4; i++) { if (i == 2) break; if (gl_FragCoord.x < 8.0 && i == 1) discard; } gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); }
