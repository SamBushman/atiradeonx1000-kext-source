/* gm_point_size_16.c - GL state matrix, category point. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_point_size_16", "none")
    glPointSize(16.0f); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_POINTS); glVertex2f(-0.5f,-0.5f); glVertex2f(0.5f,0.0f); glVertex2f(0.0f,0.7f); glEnd();
GM_END(0, 0)
