/* gm_misc_hint_perspective.c - GL state matrix, category misc. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_misc_hint_perspective", "none")
    glHint(GL_PERSPECTIVE_CORRECTION_HINT,GL_NICEST); glMatrixMode(GL_PROJECTION); glFrustum(-0.5,0.5,-0.5,0.5,1.0,10.0); glMatrixMode(GL_MODELVIEW); glTranslatef(0,0,-3.0f); glBegin(GL_QUADS); glColor3f(1,0,0); glVertex3f(-1,-1,0); glColor3f(0,1,0); glVertex3f(1,-1,-1); glColor3f(0,0,1); glVertex3f(1,1,-1); glColor3f(1,1,0); glVertex3f(-1,1,0); glEnd();
GM_END(0, 0)
