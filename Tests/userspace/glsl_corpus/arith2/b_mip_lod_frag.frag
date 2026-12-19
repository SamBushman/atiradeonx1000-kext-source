uniform sampler2D tex;
void main(){ gl_FragColor = texture2DLod(tex, gl_TexCoord[0].st, 2.0); }
