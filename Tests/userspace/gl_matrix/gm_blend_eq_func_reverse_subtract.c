/* gm_blend_eq_func_reverse_subtract.c - GL state matrix, category blend. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_blend_eq_func_reverse_subtract", "none")
    gm_dst(); glBlendColor(0.25f,0.5f,0.75f,0.4f); glEnable(GL_BLEND); glBlendEquation(GL_FUNC_REVERSE_SUBTRACT); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); gm_dst(); gm_src(0.0f);
GM_END(0, 0)
