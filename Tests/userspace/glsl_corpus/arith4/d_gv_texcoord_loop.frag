
void main(){ vec2 t = vec2(0.0); for (int i = 0; i < 4; i++) t += gl_TexCoord[0].st * 0.25; gl_FragColor = vec4(t, 0.0, 1.0); }
