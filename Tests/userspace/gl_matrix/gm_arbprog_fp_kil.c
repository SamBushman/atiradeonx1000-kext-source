/* gm_arbprog_fp_kil.c - GL state matrix, category arbprog. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_arbprog_fp_kil", "none")
    {const char *fp="!!ARBfp1.0\nTEMP t;\nSUB t, fragment.texcoord[0], 0.5;\nKIL t;\nMOV result.color, fragment.color;\nEND"; GLuint p; glGenProgramsARB(1,&p); glBindProgramARB(GL_FRAGMENT_PROGRAM_ARB,p); glProgramStringARB(GL_FRAGMENT_PROGRAM_ARB,GL_PROGRAM_FORMAT_ASCII_ARB,(GLsizei)strlen(fp),fp); glEnable(GL_FRAGMENT_PROGRAM_ARB);} gm_glsl_fullquad();
GM_END(0, 0)
