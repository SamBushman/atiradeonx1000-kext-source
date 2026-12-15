/* gm_arbprog_fp_tex.c - GL state matrix, category arbprog. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_arbprog_fp_tex", "none")
    {unsigned char *d=gm_pattern(8,8); const char *fp="!!ARBfp1.0\nTEMP t;\nTEX t, fragment.texcoord[0], texture[0], 2D;\nMUL result.color, t, fragment.color;\nEND"; GLuint p,t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,8,8,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_2D); glGenProgramsARB(1,&p); glBindProgramARB(GL_FRAGMENT_PROGRAM_ARB,p); glProgramStringARB(GL_FRAGMENT_PROGRAM_ARB,GL_PROGRAM_FORMAT_ASCII_ARB,(GLsizei)strlen(fp),fp); glEnable(GL_FRAGMENT_PROGRAM_ARB);} gm_glsl_fullquad();
GM_END(0, 0)
