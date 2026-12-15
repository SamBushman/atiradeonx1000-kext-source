/* gm_clear_depth_mask_off.c - GL state matrix, category clear. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clear_depth_mask_off", "none")
    glDepthMask(GL_FALSE); glClearDepth(0.25); glClear(GL_DEPTH_BUFFER_BIT); glDepthMask(GL_TRUE);
GM_END(1, 0)
