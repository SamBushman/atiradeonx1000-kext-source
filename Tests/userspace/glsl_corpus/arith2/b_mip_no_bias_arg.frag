uniform sampler2D tex;
void main(){ gl_FragColor = texture2D(tex, gl_TexCoord[0].st*vec2(4.0,4.0)); }
