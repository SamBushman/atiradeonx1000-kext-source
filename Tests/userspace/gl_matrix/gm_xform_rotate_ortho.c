/* gm_xform_rotate_ortho.c - GL state matrix, category xform. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_xform_rotate_ortho", "none")
    glRotatef(25.0f,0,0,1); gm_dst(); gm_src(0.0f);
GM_END(0, 0)
