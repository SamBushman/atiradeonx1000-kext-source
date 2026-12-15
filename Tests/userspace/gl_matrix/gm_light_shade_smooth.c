/* gm_light_shade_smooth.c - GL state matrix, category light. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_light_shade_smooth", "none")
    glShadeModel(GL_SMOOTH); glBegin(GL_TRIANGLES); glColor3f(1,0,0); glVertex2f(-0.8f,-0.8f); glColor3f(0,1,0); glVertex2f(0.8f,-0.8f); glColor3f(0,0,1); glVertex2f(0.0f,0.8f); glEnd();
GM_END(0, 0)
