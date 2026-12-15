/* gm_blend_dst_zero.c - GL state matrix, category blend. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_blend_dst_zero", "none")
    gm_dst(); glBlendColor(0.25f,0.5f,0.75f,0.4f); glEnable(GL_BLEND); glBlendEquation(GL_FUNC_ADD); glBlendFunc(GL_ONE, GL_ZERO); gm_dst(); gm_src(0.0f);
GM_END(0, 0)
