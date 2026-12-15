/* gm_arbprog_vp_transform.c - GL state matrix, category arbprog. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_arbprog_vp_transform", "none")
    {const char *vp="!!ARBvp1.0\nATTRIB pos=vertex.position;\nATTRIB col=vertex.color;\nPARAM mvp[4]={state.matrix.mvp};\nDP4 result.position.x,mvp[0],pos;\nDP4 result.position.y,mvp[1],pos;\nDP4 result.position.z,mvp[2],pos;\nDP4 result.position.w,mvp[3],pos;\nMOV result.color,col;\nEND"; GLuint p; glGenProgramsARB(1,&p); glBindProgramARB(GL_VERTEX_PROGRAM_ARB,p); glProgramStringARB(GL_VERTEX_PROGRAM_ARB,GL_PROGRAM_FORMAT_ASCII_ARB,(GLsizei)strlen(vp),vp); glEnable(GL_VERTEX_PROGRAM_ARB);} gm_glsl_fullquad();
GM_END(0, 0)
