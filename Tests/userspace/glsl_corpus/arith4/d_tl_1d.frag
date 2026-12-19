uniform sampler1D tex1;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += texture1D(tex1, (float(i) + 0.5) * 0.25); gl_FragColor = s * 0.25; }
