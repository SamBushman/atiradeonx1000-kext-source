/* gm_blend_separate_eq.c - GL state matrix, category blend. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_blend_separate_eq", "none")
    gm_dst(); glEnable(GL_BLEND); glBlendEquationSeparate(GL_FUNC_ADD,GL_FUNC_REVERSE_SUBTRACT); glBlendFunc(GL_ONE,GL_ONE); gm_src(0.0f);
GM_END(0, 0)
