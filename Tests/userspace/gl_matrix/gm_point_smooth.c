/* gm_point_smooth.c - GL state matrix, category point. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_point_smooth", "none")
    glEnable(GL_POINT_SMOOTH); glPointSize(7.0f); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_POINTS); glVertex2f(-0.5f,-0.5f); glVertex2f(0.5f,0.0f); glEnd();
GM_END(0, 0)
