/* gm_stencil_zfail_incr.c - GL state matrix, category stencil. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_stencil_zfail_incr", "none")
    glEnable(GL_DEPTH_TEST); glEnable(GL_STENCIL_TEST); glStencilFunc(GL_ALWAYS,0,0xff); glStencilOp(GL_KEEP,GL_INCR,GL_KEEP); gm_quadz(-0.9f,-0.9f,0.3f,0.3f,-0.5f,0.8f,0.4f,0.2f,1.0f); gm_quadz(-0.3f,-0.3f,0.9f,0.9f,0.5f,0.3f,0.6f,0.9f,1.0f);
GM_END(1, 1)
