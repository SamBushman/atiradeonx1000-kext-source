uniform sampler2D tex;
void main(){ float s = 0.0; for (int i = 0; i < 4; i++) { if (i == 1) continue; s += texture2D(tex, vec2((float(i) + 0.5) * 0.25, 0.125)).x; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
