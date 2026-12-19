#extension GL_ARB_shader_texture_lod : enable
uniform sampler2D tex;
void main(){ gl_FragColor = texture2DLodARB(tex, gl_TexCoord[0].st, 3.0); }
