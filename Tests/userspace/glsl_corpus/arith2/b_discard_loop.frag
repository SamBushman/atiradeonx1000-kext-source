uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 0; i < 4; i++) s += 0.25; if (s > 0.9 && gl_FragCoord.x < 16.0) discard; gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
