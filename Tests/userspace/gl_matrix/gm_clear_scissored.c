/* gm_clear_scissored.c - GL state matrix, category clear. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clear_scissored", "none")
    glEnable(GL_SCISSOR_TEST); glScissor(10,10,20,30); glClearColor(0.9f,0.1f,0.5f,0.25f); glClear(GL_COLOR_BUFFER_BIT);
GM_END(0, 0)
