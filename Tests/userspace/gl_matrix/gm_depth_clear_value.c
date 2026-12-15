/* gm_depth_clear_value.c - GL state matrix, category depth. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_depth_clear_value", "none")
    glClearDepth(0.5); glClear(GL_DEPTH_BUFFER_BIT); glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LESS); gm_quadz(-0.9f,-0.9f,0.9f,0.9f,0.2f,0.8f,0.4f,0.2f,1.0f);
GM_END(1, 0)
