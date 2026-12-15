/* gm_xform_perspective.c - GL state matrix, category xform. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_xform_perspective", "none")
    glMatrixMode(GL_PROJECTION); glFrustum(-0.5,0.5,-0.5,0.5,1.0,10.0); glMatrixMode(GL_MODELVIEW); glTranslatef(0,0,-3.0f); glRotatef(40.0f,0,1,0); gm_dst(); gm_src(0.0f);
GM_END(0, 0)
