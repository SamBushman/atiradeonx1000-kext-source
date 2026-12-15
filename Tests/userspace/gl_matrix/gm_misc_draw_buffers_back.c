/* gm_misc_draw_buffers_back.c - GL state matrix, category misc. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_misc_draw_buffers_back", "none")
    glDrawBuffer(GL_BACK); gm_dst(); gm_src(0.0f);
GM_END(0, 0)
