#extension GL_ARB_shader_texture_lod : enable
uniform sampler2D tex;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += texture2DLodARB(tex, gl_TexCoord[0].st, float(i)); gl_FragColor = s * 0.25; }
