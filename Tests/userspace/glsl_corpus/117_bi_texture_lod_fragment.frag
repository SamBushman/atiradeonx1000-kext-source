uniform sampler2D s; void main(){ gl_FragColor=texture2DLod(s,gl_TexCoord[0].xy,0.0); }
