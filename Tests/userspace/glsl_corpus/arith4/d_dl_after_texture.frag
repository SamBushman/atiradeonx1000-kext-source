uniform sampler2D tex;
void main(){ float a = 0.0; for (int i = 0; i < 4; i++) a += texture2D(tex, vec2((float(i) + 0.5) * 0.25, 0.125)).x; if (a > 0.4) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }
