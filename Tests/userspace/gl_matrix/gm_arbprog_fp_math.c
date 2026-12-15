/* gm_arbprog_fp_math.c - GL state matrix, category arbprog. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_arbprog_fp_math", "none")
    {const char *fp="!!ARBfp1.0\nTEMP t;\nMUL t, fragment.texcoord[0], 2.0;\nFRC t, t;\nMAD result.color, t, fragment.color, 0.1;\nEND"; GLuint p; glGenProgramsARB(1,&p); glBindProgramARB(GL_FRAGMENT_PROGRAM_ARB,p); glProgramStringARB(GL_FRAGMENT_PROGRAM_ARB,GL_PROGRAM_FORMAT_ASCII_ARB,(GLsizei)strlen(fp),fp); glEnable(GL_FRAGMENT_PROGRAM_ARB);} gm_glsl_fullquad();
GM_END(0, 0)
