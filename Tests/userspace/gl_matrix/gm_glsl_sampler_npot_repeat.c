/* gm_glsl_sampler_npot_repeat.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #9 NPOT */
#include "gm_common.h"
GM_BEGIN("gm_glsl_sampler_npot_repeat", "#9 NPOT")
    {unsigned char *d=gm_pattern(10,6); GLuint t,p; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,10,6,0,GL_RGBA,GL_UNSIGNED_BYTE,d); p=gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","uniform sampler2D s; void main(){ gl_FragColor=texture2D(s,gl_TexCoord[0].xy*2.0); }"); glUniform1i(glGetUniformLocation(p,"s"),0);} gm_glsl_fullquad();
GM_END(0, 0)
