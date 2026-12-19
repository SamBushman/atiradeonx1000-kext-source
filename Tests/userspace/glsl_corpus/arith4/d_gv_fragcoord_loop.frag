
void main(){ float s = 0.0; for (int i = 0; i < 4; i++) s += gl_FragCoord.x * 0.25 + float(i); gl_FragColor = vec4(s / 64.0, 0.0, 0.0, 1.0); }
