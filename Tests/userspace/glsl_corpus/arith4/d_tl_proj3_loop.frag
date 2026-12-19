uniform sampler2D tex;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 3; i++) s += texture2DProj(tex, vec3((float(i) + 0.5) * 0.5, 1.25, 2.0)); gl_FragColor = s / 3.0; }
