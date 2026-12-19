uniform sampler2D tex;
void main(){ float c = 0.125; for (int i = 0; i < 3; i++) c = texture2D(tex, vec2(c, 0.125)).x; gl_FragColor = vec4(c, 0.0, 0.0, 1.0); }
