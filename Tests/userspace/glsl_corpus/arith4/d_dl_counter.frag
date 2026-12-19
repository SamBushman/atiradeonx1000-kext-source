
void main(){ int n = 0; for (int i = 0; i < 6; i++) { if (gl_FragCoord.x > float(i) * 6.0) n++; } if (n < 3) discard; gl_FragColor = vec4(float(n) * 0.125, 0.0, 0.0, 1.0); }
