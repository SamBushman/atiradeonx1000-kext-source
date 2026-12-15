/* gm_clear_stencil_masked.c - GL state matrix, category clear. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clear_stencil_masked", "none")
    glStencilMask(0x0f); glClearStencil(0xff); glClear(GL_STENCIL_BUFFER_BIT);
GM_END(0, 1)
