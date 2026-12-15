/* gm_colormask_mask_2.c - GL state matrix, category colormask. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_colormask_mask_2", "none")
    glColorMask(0,1,0,0); gm_dst(); gm_src(0.0f); glColorMask(1,1,1,1);
GM_END(0, 0)
