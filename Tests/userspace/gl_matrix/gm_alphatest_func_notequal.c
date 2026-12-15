/* gm_alphatest_func_notequal.c - GL state matrix, category alphatest. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_alphatest_func_notequal", "none")
    glEnable(GL_ALPHA_TEST); glAlphaFunc(GL_NOTEQUAL,0.5f); gm_quad(-0.9f,-0.9f,0.3f,0.3f,0.8f,0.4f,0.2f,0.5f); gm_quad(-0.3f,-0.3f,0.9f,0.9f,0.3f,0.6f,0.9f,0.75f);
GM_END(0, 0)
