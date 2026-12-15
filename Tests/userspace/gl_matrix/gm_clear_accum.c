/* gm_clear_accum.c - GL state matrix, category clear. Expected to differ stock vs rebuilt on deviation: #129/#192 (accum 8-bit path) */
#define GM_WANT_ACCUM 1
#include "gm_common.h"
GM_BEGIN("gm_clear_accum", "#129/#192 (accum 8-bit path)")
    glClearAccum(0.5f,0.25f,0.125f,1.0f); glClear(GL_ACCUM_BUFFER_BIT); glAccum(GL_RETURN,1.0f);
GM_END(0, 0)
