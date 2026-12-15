/* gm_xform_depth_perspective.c - GL state matrix, category xform. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_xform_depth_perspective", "none")
    glEnable(GL_DEPTH_TEST); glMatrixMode(GL_PROJECTION); glFrustum(-0.5,0.5,-0.5,0.5,1.0,10.0); glMatrixMode(GL_MODELVIEW); glTranslatef(0,0,-3.0f); gm_quadz(-0.9f,-0.9f,0.3f,0.3f,0.5f,0.8f,0.4f,0.2f,1.0f); gm_quadz(-0.3f,-0.3f,0.9f,0.9f,-0.5f,0.3f,0.6f,0.9f,1.0f);
GM_END(1, 0)
