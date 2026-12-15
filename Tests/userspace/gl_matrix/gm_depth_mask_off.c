/* gm_depth_mask_off.c - GL state matrix, category depth. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_depth_mask_off", "none")
    glEnable(GL_DEPTH_TEST); gm_quadz(-0.9f,-0.9f,0.3f,0.3f,0.2f,0.8f,0.4f,0.2f,1.0f); glDepthMask(GL_FALSE); gm_quadz(-0.3f,-0.3f,0.9f,0.9f,-0.2f,0.3f,0.6f,0.9f,1.0f); glDepthMask(GL_TRUE); gm_quadz(-0.5f,-0.5f,0.5f,0.5f,0.0f,1,1,0,1);
GM_END(1, 0)
