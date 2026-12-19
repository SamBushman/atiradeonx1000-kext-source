void main(){ float s = 0.0; for (int i = 0; i < 8; i++) { if (i == 2) continue; if (i == 6) break; s += 1.0; } gl_FragColor=vec4(s); }
