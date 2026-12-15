/* gm_scissor_rect_2.c - GL state matrix, category scissor. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_scissor_rect_2", "none")
    glEnable(GL_SCISSOR_TEST); glScissor(40,40,64,64); gm_dst(); gm_src(0.0f); glClear(GL_COLOR_BUFFER_BIT); gm_quad(-0.5f,-0.5f,0.5f,0.5f,0.1f,0.9f,0.3f,1.0f);
GM_END(0, 0)
