/* gm_blend_separate_func.c - GL state matrix, category blend. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_blend_separate_func", "none")
    gm_dst(); glEnable(GL_BLEND); glBlendFuncSeparate(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA,GL_ONE,GL_ZERO); gm_src(0.0f);
GM_END(0, 0)
