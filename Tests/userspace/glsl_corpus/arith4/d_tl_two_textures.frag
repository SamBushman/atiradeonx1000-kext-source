uniform sampler2D t0; uniform sampler2D t1;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 2; i++) { float c = (float(i) + 0.5) * 0.25; s += texture2D(t0, vec2(c, 0.125)) + texture2D(t1, vec2(c, 0.625)); } gl_FragColor = s * 0.25; }
