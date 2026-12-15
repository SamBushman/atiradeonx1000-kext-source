/* gm_stencil_sfail_replace.c - GL state matrix, category stencil. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_stencil_sfail_replace", "none")
    glEnable(GL_STENCIL_TEST); glStencilFunc(GL_ALWAYS,5,0xff); glStencilOp(GL_KEEP,GL_KEEP,GL_REPLACE); gm_quad(-0.9f,-0.9f,0.3f,0.3f,0.8f,0.4f,0.2f,1.0f); glStencilFunc(GL_EQUAL,9,0xff); glStencilOp(GL_REPLACE,GL_KEEP,GL_KEEP); gm_quad(-0.3f,-0.3f,0.9f,0.9f,0.3f,0.6f,0.9f,1.0f);
GM_END(0, 1)
