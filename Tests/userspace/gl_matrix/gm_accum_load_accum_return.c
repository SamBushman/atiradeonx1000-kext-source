/* gm_accum_load_accum_return.c - GL state matrix, category accum. Expected to differ stock vs rebuilt on deviation: #129/#192 accumulation saturation */
#define GM_WANT_ACCUM 1
#include "gm_common.h"
GM_BEGIN("gm_accum_load_accum_return", "#129/#192 accumulation saturation")
    gm_dst(); glAccum(GL_LOAD,0.5f); glAccum(GL_ACCUM,0.5f); glAccum(GL_RETURN,1.0f);
GM_END(0, 0)
