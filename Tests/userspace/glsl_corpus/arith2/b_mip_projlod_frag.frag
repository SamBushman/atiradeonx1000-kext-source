uniform sampler2D tex;
void main(){ gl_FragColor = texture2DProjLod(tex, vec3(gl_TexCoord[0].st*2.0, 2.0), 1.0); }
