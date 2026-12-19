void kill(float v) { if (v > 0.5) discard; }
void main(){ float s = 0.0; for (int i = 0; i < 4; i++) { s += 0.25; kill(s); } gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
