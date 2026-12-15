/* gm_clear_all_scissored_depth.c - GL state matrix, category clear. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clear_all_scissored_depth", "none")
    glEnable(GL_SCISSOR_TEST); glScissor(0,0,32,32); glClearDepth(0.1); glClearStencil(3); glClearColor(0,1,0,1); glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);
GM_END(1, 1)
