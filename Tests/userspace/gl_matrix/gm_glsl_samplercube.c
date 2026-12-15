/* gm_glsl_samplercube.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_samplercube", "none")
    {GLuint t,p; int f; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_CUBE_MAP,t); glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MAG_FILTER,GL_NEAREST); for(f=0;f<6;f++){ unsigned char d[4*4*4]; int i; for(i=0;i<64;i++) d[i]=(unsigned char)((i&3)==3?255:(f*40+i)); glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+f,0,GL_RGBA8,4,4,0,GL_RGBA,GL_UNSIGNED_BYTE,d);} p=gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","uniform samplerCube s; void main(){ gl_FragColor=textureCube(s,vec3(gl_TexCoord[0].xy-0.5,0.7)); }"); glUniform1i(glGetUniformLocation(p,"s"),0);} gm_glsl_fullquad();
GM_END(0, 0)
