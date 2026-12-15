/* gm_stencil_mask_write.c - GL state matrix, category stencil. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_stencil_mask_write", "none")
    glEnable(GL_STENCIL_TEST); glStencilFunc(GL_ALWAYS,0xff,0xff); glStencilOp(GL_REPLACE,GL_REPLACE,GL_REPLACE); glStencilMask(0x0f); gm_quad(-0.9f,-0.9f,0.3f,0.3f,0.8f,0.4f,0.2f,1.0f);
GM_END(0, 1)
