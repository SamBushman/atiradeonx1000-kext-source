uniform sampler2D tex;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += texture2D(tex, gl_TexCoord[0].st, float(i) + 2.0); gl_FragColor = s * 0.25; }
