/* gm_depth_range_half.c - GL state matrix, category depth. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_depth_range_half", "none")
    glEnable(GL_DEPTH_TEST); glDepthRange(0.25,0.5); gm_quadz(-0.9f,-0.9f,0.3f,0.3f,0.0f,0.8f,0.4f,0.2f,1.0f);
GM_END(1, 0)
