/* gm_misc_draw_buffer_none.c - GL state matrix, category misc. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_misc_draw_buffer_none", "none")
    glDrawBuffer(GL_NONE); gm_dst(); glDrawBuffer(GL_BACK); gm_src(0.0f);
GM_END(0, 0)
