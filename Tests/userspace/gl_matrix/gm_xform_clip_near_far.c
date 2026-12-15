/* gm_xform_clip_near_far.c - GL state matrix, category xform. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_xform_clip_near_far", "none")
    glMatrixMode(GL_PROJECTION); glOrtho(-1,1,-1,1,0.5,2.0); glMatrixMode(GL_MODELVIEW); glTranslatef(0,0,-1.0f); gm_quadz(-0.9f,-0.9f,0.3f,0.3f,-0.9f,0.8f,0.4f,0.2f,1.0f); gm_quadz(-0.3f,-0.3f,0.9f,0.9f,0.9f,0.3f,0.6f,0.9f,1.0f);
GM_END(0, 0)
