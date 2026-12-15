/* gm_viewport_clear_ignores.c - GL state matrix, category viewport. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_viewport_clear_ignores", "none")
    glViewport(0,0,16,16); glClearColor(1,0,0,1); glClear(GL_COLOR_BUFFER_BIT); gm_src(0.0f);
GM_END(0, 0)
