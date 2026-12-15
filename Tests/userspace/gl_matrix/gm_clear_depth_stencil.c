/* gm_clear_depth_stencil.c - GL state matrix, category clear. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clear_depth_stencil", "none")
    glClearDepth(0.25); glClearStencil(7); glClear(GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);
GM_END(1, 1)
