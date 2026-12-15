/* gm_colormask_mask_5.c - GL state matrix, category colormask. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_colormask_mask_5", "none")
    glColorMask(1,1,0,1); gm_dst(); gm_src(0.0f); glColorMask(1,1,1,1);
GM_END(0, 0)
