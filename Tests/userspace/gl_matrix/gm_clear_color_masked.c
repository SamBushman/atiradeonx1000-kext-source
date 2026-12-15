/* gm_clear_color_masked.c - GL state matrix, category clear. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clear_color_masked", "none")
    glColorMask(1,0,1,0); glClearColor(0.9f,0.1f,0.5f,0.25f); glClear(GL_COLOR_BUFFER_BIT); glColorMask(1,1,1,1);
GM_END(0, 0)
