uniform sampler2D tex;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 3; i++) s += texture2DLod(tex, gl_TexCoord[0].st, float(i)); gl_FragColor = s / 3.0; }
