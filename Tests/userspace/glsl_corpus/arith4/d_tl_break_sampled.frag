uniform sampler2D tex; uniform vec4 u;
void main(){ float s = 0.0; for (int i = 0; i < 4; i++) { s += texture2D(tex, vec2((float(i) + 0.5) * 0.25, 0.125)).x; if (s > u.x) break; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
