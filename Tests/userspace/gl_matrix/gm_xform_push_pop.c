/* gm_xform_push_pop.c - GL state matrix, category xform. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_xform_push_pop", "none")
    glPushMatrix(); glTranslatef(0.3f,0,0); gm_dst(); glPopMatrix(); gm_src(0.0f);
GM_END(0, 0)
