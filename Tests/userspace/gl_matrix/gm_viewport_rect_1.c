/* gm_viewport_rect_1.c - GL state matrix, category viewport. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_viewport_rect_1", "none")
    glViewport(16,16,32,32); gm_dst(); gm_src(0.0f);
GM_END(0, 0)
