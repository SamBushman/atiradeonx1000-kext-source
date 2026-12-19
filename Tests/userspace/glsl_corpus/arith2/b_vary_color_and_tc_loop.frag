
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += gl_Color*0.25; gl_FragColor = s*gl_TexCoord[1].x; }
