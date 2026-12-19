uniform sampler2D s; void main(){ gl_FragColor=texture2D(s,gl_TexCoord[0].xy,1.0); }
